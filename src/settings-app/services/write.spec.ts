/**
 * Specs for writing LCARS's part back to the keys the watch reads.
 *
 * The settings app saves only after a change, so the first save after the migration carries the
 * converted part along with whatever the wearer changed. If writing a part read straight from a phone's
 * settings gives back anything else, that first unrelated toggle moves a panel, changes a look, or
 * changes a role's code on the wrist. So every saved settings file goes through read and write, and
 * every key the watch reads has to come back as it was. The role codes are compared as text, with a saved
 * "0" for no setup coming back as the "-" marker, which the watch reads the same.
 *
 * Settings the 2.1.1 Clay page could not have saved, such as a 1.x odd pick or a damaged list, are
 * written in the form the 2.1.1 page would save them in, and those are pinned as literal payloads.
 */

import { describe, test, expect } from 'vitest';
import { convert } from './convert';
import { MODEL_KEYS, lcarsModel } from './model';
import { applyChange } from './apply';
import { writeFace } from './write';
import { PIN_KEY } from '../models/doc';
import type { Settings } from './values';
import { exportNames, loadExport } from '../testing/fixtures';

/** Every key the watch reads from the model. The library and the watch pin ride to the phone only. */
const WATCH_KEYS = MODEL_KEYS.filter((key) => key !== 'APPEARANCE_SETUPS' && key !== PIN_KEY);

/**
 * Saved settings the 2.1.1 Clay page could not have saved as they stand, which come back in the form it
 * saves. Each has its own payload spec below.
 */
const NOT_AS_SAVED = [
  'synthetic-odd-pick',
  'synthetic-wrapped',
  'synthetic-past-layouts',
  'synthetic-never-saved',
  'synthetic-dirty-lists',
  'synthetic-fresh-install',
  'synthetic-role-key-disagrees',
];

/** The keys the watch reads, picked out of a set of values. */
function watchKeys(values: Record<string, unknown>): Record<string, unknown> {
  const picked: Record<string, unknown> = {};

  WATCH_KEYS.forEach((key) => {
    picked[key] = values[key];
  });

  return picked;
}

/**
 * The keys the watch reads, as a save sends them back: a "0" for no setup goes out as the "-" marker, which the
 * watch reads as no setup too.
 */
function asSent(values: Record<string, unknown>): Record<string, unknown> {
  const picked = watchKeys(values);

  ['APPEARANCE_NIGHT_SETUP', 'APPEARANCE_QUIET_SETUP'].forEach((key) => {
    picked[key] = picked[key] === '0' ? '-' : picked[key];
  });

  return picked;
}

/** What a phone saves on its first save after the migration, with no change made. */
function firstSave(values: Record<string, unknown>): Settings {
  return writeFace(convert(values).face) as Settings;
}

/** A value and everything inside it frozen, so a write to any of it throws. */
function deepFreeze<T>(value: T): T {
  if (value && typeof value === 'object') {
    Object.values(value).forEach(deepFreeze);
    Object.freeze(value);
  }

  return value;
}

// what every key the watch reads holds on a watch nobody has set up
const DEFAULTS = {
  APPEARANCE_LAYOUT: '0',
  APPEARANCE_THEME: '0',
  APPEARANCE_BAR_LABELS: '0',
  APPEARANCE_GAUGE_LEFT: '72',
  APPEARANCE_GAUGE_RIGHT: '64',
  APPEARANCE_ENGINEERING_CORE: '72',
  APPEARANCE_MIRROR_STARDATE: false,
  APPEARANCE_MIRROR_TACTICAL: false,
  APPEARANCE_MIRROR_ENGINEERING: false,
  APPEARANCE_SLOT_LEFT_TOP: '23',
  APPEARANCE_SLOT_LEFT_BOTTOM: '20',
  APPEARANCE_SLOT_RIGHT_TOP: '0',
  APPEARANCE_SLOT_RIGHT_BOTTOM: '1',
  APPEARANCE_SLOTS_TACTICAL: '84,20,20,20,23,20,0,1,85,20,20,20',
  APPEARANCE_SLOTS_ENGINEERING: '23,20,0,1,9,10',
  APPEARANCE_SLOTS_TRANSPORTER: '23,20,0,1,52,20,20,20',
  APPEARANCE_SLOTS_KLINGON_TRANSPORTER: '23,20,9,0,1,10',
  APPEARANCE_NIGHT_SETUP: '-',
  APPEARANCE_QUIET_SETUP: '-',
};

describe('the round trip', () => {
  const asSaved = exportNames().filter((name) => NOT_AS_SAVED.indexOf(name) < 0);

  /** Opening and saving with no change must send the watch exactly what it holds, or the first unrelated save changes the face. */
  test.each(asSaved)('%s comes back as the watch holds it', (name) => {
    const values = loadExport(name);

    const result = firstSave(values);

    expect(watchKeys(result)).toEqual(asSent(values));
  });

  /** A second open after the first save has to find the same setups and jobs, or each open would move Day again. */
  test.each(exportNames())('%s reads back the same after its first save', (name) => {
    const values = loadExport(name);
    const first = convert(values).face;

    const result = convert(Object.assign({}, values, firstSave(values))).face;

    expect(result).toEqual(first);
  });
});

describe('opening', () => {
  /** The app saves only after a change, so reading must never touch the settings the phone handed over. */
  test.each(exportNames())('%s is read without a change to the settings handed over', (name) => {
    // frozen, so a write to any of it throws
    const values = deepFreeze(loadExport(name));

    lcarsModel().read(values, null, 'emery', null);

    expect(values).toEqual(loadExport(name));
  });

  /** The page opens quietly unless a saved setup was lost, so a wearer is only told when there is something to know. */
  test('opens with no toast when every saved setup came through', () => {
    const values = loadExport('synthetic-tactical-roles');

    const result = lcarsModel().read(values, null, 'emery', null);

    expect(result.toast).toBeNull();
  });

  /** A saved setup the day look had to go over is the one thing the migration can lose, so the wearer is told which. */
  test('tells the wearer which setup the day look went over', () => {
    const values = loadExport('synthetic-five-full');

    const result = lcarsModel().read(values, null, 'emery', null);

    expect(result.toast).toEqual({ text: 'Setup 4 now holds the look on your watch, since all five setups were full.', undo: false });
  });
});

describe('writeFace', () => {
  /** A 1.x phone keeps the mirror in the pick, and the 2.1.1 page saves it as the plain pick with the switch on. */
  test('writes an odd pick as its plain layout with the family\'s switch on', () => {
    const values = loadExport('synthetic-odd-pick');

    const result = firstSave(values);

    expect(watchKeys(result)).toEqual(Object.assign({}, DEFAULTS, { APPEARANCE_LAYOUT: '2', APPEARANCE_THEME: '7', APPEARANCE_MIRROR_TACTICAL: true }));
  });

  /** A wrapped value or a number has to go back as the text a select saves, or a downgrade reads the select as unset. */
  test('writes wrapped values and numbers as the Clay page saves them', () => {
    const values = loadExport('synthetic-wrapped');

    const result = firstSave(values);

    expect(watchKeys(result)).toEqual(Object.assign({}, DEFAULTS, {
      APPEARANCE_LAYOUT: '6',
      APPEARANCE_THEME: '9',
      APPEARANCE_BAR_LABELS: '1',
      APPEARANCE_GAUGE_LEFT: '69',
      APPEARANCE_GAUGE_RIGHT: '65',
      APPEARANCE_MIRROR_STARDATE: true,
      APPEARANCE_SLOTS_TRANSPORTER: '23,20,0,1,53,20,20,20',
    }));
  });

  /** A choice past the watch's range goes out as what the watch shows for it, so the page and the watch agree. */
  test('writes a pick, theme, and labels past their choices as the watch reads them', () => {
    const values = loadExport('synthetic-past-layouts');

    const result = firstSave(values);

    expect(watchKeys(result)).toEqual(DEFAULTS);
  });

  /** A key never saved goes out as the watch's default, the face it already draws for it. */
  test('writes keys never saved as the watch\'s defaults', () => {
    const values = loadExport('synthetic-never-saved');

    const result = firstSave(values);

    expect(watchKeys(result)).toEqual(Object.assign({}, DEFAULTS, { APPEARANCE_LAYOUT: '6', APPEARANCE_THEME: '1' }));
  });

  /** A damaged list goes out as the watch reads it, every cell written, so the next read cannot shift a panel. */
  test('writes damaged panel lists as the watch reads them', () => {
    const values = loadExport('synthetic-dirty-lists');

    const result = firstSave(values);

    expect(watchKeys(result)).toEqual(Object.assign({}, DEFAULTS, {
      APPEARANCE_LAYOUT: '2',
      APPEARANCE_SLOTS_TACTICAL: '84,20,20,20,20,20,20,20,20,20,20,20',
      APPEARANCE_SLOTS_TRANSPORTER: '20,20,20,20,20,20,20,20',
      APPEARANCE_SLOTS_KLINGON_TRANSPORTER: '20,20,20,20,20,20',
    }));
  });

  /** A fresh install sends the defaults, the face the watch already draws. */
  test('writes a fresh install as the watch\'s defaults', () => {
    const values = loadExport('synthetic-fresh-install');

    const result = firstSave(values);

    expect(watchKeys(result)).toEqual(DEFAULTS);
  });

  /** The page shows the library's Night row, so the watch is sent that row's code rather than a stale one. */
  test('writes the Night code from the library\'s row', () => {
    const values = loadExport('synthetic-role-key-disagrees');

    const result = firstSave(values);

    expect(result.APPEARANCE_NIGHT_SETUP).toBe('0,1,0,72,64,72|23,20,0,1');
  });

  /** Tactical's own panels go out as one list with every cell, the text the watch reads a cell at a time. */
  test('writes a Day setup on Tactical as its list', () => {
    const values = loadExport('synthetic-fresh-install');
    const face = applyChange(convert(values).face, { type: 'layout', setup: 0, layout: 1 }).face;

    const result = writeFace(face) as Settings;

    expect(result.APPEARANCE_SLOTS_TACTICAL).toBe('84,20,20,20,23,20,0,1,85,20,20,20');
  });

  /** A Day setup on Tactical leaves the Stardate keys as they were, so going back to Stardate finds its panels. */
  test('leaves the other families\' keys alone for a Day setup on Tactical', () => {
    const values = loadExport('synthetic-daily');

    const result = firstSave(values);

    expect([result.APPEARANCE_SLOT_LEFT_TOP, result.APPEARANCE_SLOT_LEFT_BOTTOM, result.APPEARANCE_SLOT_RIGHT_TOP, result.APPEARANCE_SLOT_RIGHT_BOTTOM]).toEqual(['23', '20', '0', '1']);
  });

  /** The library is version 2 with the Day setup named, which a 2.1.1 page still reads its rows and roles from. */
  test('writes the library as version 2 with the Day setup', () => {
    const values = loadExport('synthetic-daily');

    const result = firstSave(values);

    expect(JSON.parse(result.APPEARANCE_SETUPS as string)).toEqual({
      v: 2,
      setups: [
        { name: 'Bridge', code: '21,12,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20' },
        { name: '', code: '0,0,0,72,64,72|23,20,0,1' },
        null,
        null,
        null,
      ],
      day: 0,
      night: 1,
      quiet: -1,
    });
  });

  /** A part with no Day setup has no look to send, so the save is refused rather than sending an empty face. */
  test('refuses a part whose Day setup is empty', () => {
    const face = convert(loadExport('synthetic-fresh-install')).face;
    const broken = Object.assign({}, face, { day: 1 });

    const result = lcarsModel().write(broken, {}, null);

    expect(result.refused).not.toBeNull();
  });
});
