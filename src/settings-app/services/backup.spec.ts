/**
 * Specs for LCARS's side of the full backup.
 *
 * The Setups group has to hold every key the model writes and the night schedule, since the setups, their
 * jobs, when Night takes over, and the keys the watch wears them from only make sense together. Worth pinning
 * are that no key of the model's files under Settings, where an import of Settings alone would set it over the
 * setups, that the pin stays with the phone it was set on, and that a backup's setups come back through the
 * same conversion a phone moving from the Clay page takes.
 */

import { describe, expect, test } from 'vitest';
import config from '../../pkjs/config';
import { BACKUP_BYTES_MAX, PANELS_NOT_A_BACKUP, applyImport, backupApp, backupWith, exportBackup, makeBackup, planImport, readBackup, SETTINGS_GROUP, startTicked } from '../../../paf/plugins/settings/app/backup/backup';
import { exportPanels } from '../../../paf/ts/readings/plugin-panels';
import { readPage } from '../../../paf/plugins/settings/app/rows/page';
import { writeDoc } from '../../../paf/plugins/settings/app/store/doc';
import { readSettings } from '../../../paf/plugins/settings/app/store/values';
import { LOCAL_KEYS, SETUPS_GROUP, setupsLine } from './backup';
import { MODEL } from '../face';
import { MODEL_KEYS } from './model';
import { KEPT_TYPES } from '../app.sections';
import { hubPanel, loadExport, shown } from '../testing/fixtures';

/** LCARS's backup with the face model's read and write filled in, as the backup card runs it. */
const FULL = backupWith(MODEL.backup, MODEL);

const PAGE = readPage(config, 'emery', KEPT_TYPES);

// the night schedule's rows, which the Setups sheet draws
const NIGHT_KEYS = ['APPEARANCE_NIGHT_MODE', 'APPEARANCE_NIGHT_START', 'APPEARANCE_NIGHT_END'];

const APP = backupApp('LCARS Stardate', 'uuid');

/** A backup's text, from a phone holding these saved settings. */
function backupOf(values: Record<string, unknown>): string {
  return exportBackup(MODEL.backup, { app: APP, page: PAGE, platform: 'emery', values: writeDoc(MODEL, openOn(values)).values });
}

/** A backup's text with one of the Setups group's values changed or taken out. */
function withSetupsValue(text: string, key: string, value: string | undefined): string {
  const file = JSON.parse(text);

  if (value === undefined) {
    delete file.groups[SETUPS_GROUP][key];
  } else {
    file.groups[SETUPS_GROUP][key] = value;
  }

  return JSON.stringify(file);
}

/** The Doc a phone holding these saved settings opens on. */
function openOn(values: Record<string, unknown>) {
  return { settings: readSettings(PAGE, values), face: MODEL.read(values, PAGE, 'emery', null).face };
}

describe('the backup', () => {
  /**
   * A key of the model's under Settings would let an import of Settings alone change a look the wearer did not
   * tick. Where each reading sits on this watch stays behind, since another watch's slots mean nothing here.
   */
  test('files every key the model writes but the readings handout under Setups and none under Settings', () => {
    const doc = openOn(loadExport('synthetic-tactical-roles'));
    const file = makeBackup(MODEL.backup, { app: backupApp('LCARS Stardate', 'uuid'), page: PAGE, platform: 'emery', values: writeDoc(MODEL, doc).values });

    const result = { setups: Object.keys(file.groups[SETUPS_GROUP]).sort(), settings: Object.keys(file.groups[SETTINGS_GROUP]).filter((key) => MODEL_KEYS.includes(key)) };

    expect(result).toEqual({ setups: [...MODEL_KEYS.filter((key) => !LOCAL_KEYS.includes(key)), ...NIGHT_KEYS].sort(), settings: [] });
  });

  /**
   * A backup made on the settings site starts with Settings unticked. With the night schedule filed there, a
   * wearer taking only the setups got their Night setup back with Swap Day & Night Setups set to Never.
   */
  test('brings the night schedule back with the setups from a browser backup', () => {
    const made = openOn(loadExport('user-daily-2.1.1'));
    const file = makeBackup(MODEL.backup, { app: backupApp('LCARS Stardate', 'uuid'), page: PAGE, platform: 'emery', values: writeDoc(MODEL, made).values, from: 'browser' });
    const fresh = openOn(loadExport('synthetic-fresh-install'));
    const plan = planImport(FULL, { page: PAGE, platform: 'emery', doc: fresh, values: writeDoc(MODEL, fresh).values }, file);
    const taken = applyImport(FULL, PAGE, fresh, plan, startTicked(plan));

    const result = NIGHT_KEYS.map((key) => writeDoc(MODEL, taken).values[key]);

    expect(result).toEqual(['1', '36', '12']);
  });

  /**
   * The pin keeps the watch in view on the phone it was set on. A backup that carried it, as one made before
   * it stayed behind does, would pin or unpin the watch on a phone that never asked.
   */
  test('keeps this phone\'s pin through an import of a backup that carries one', () => {
    const made = openOn({ ...loadExport('synthetic-tactical-roles'), LAYOUT_PIN: '1' });
    const file = makeBackup(MODEL.backup, { app: backupApp('LCARS Stardate', 'uuid'), page: PAGE, platform: 'emery', values: writeDoc(MODEL, made).values });
    const older = { ...file, groups: { ...file.groups, [SETUPS_GROUP]: { ...file.groups[SETUPS_GROUP], LAYOUT_PIN: '1' } } };
    const fresh = openOn(loadExport('synthetic-fresh-install'));
    const plan = planImport(FULL, { page: PAGE, platform: 'emery', doc: fresh, values: writeDoc(MODEL, fresh).values }, older);

    const result = { exported: 'LAYOUT_PIN' in file.groups[SETUPS_GROUP], pin: applyImport(FULL, PAGE, fresh, plan, [SETUPS_GROUP]).face.pin };

    expect(result).toEqual({ exported: false, pin: false });
  });

  /** A fresh phone's backup, and one from a phone moved over from 2.1.1, hold an empty library, which a check for a broken one must not mistake for one. */
  test.each(['synthetic-fresh-install', 'user-daily-2.1.1'])('reads back a backup from %s', (name) => {
    const result = readBackup(MODEL.backup, backupOf(loadExport(name)), APP, BACKUP_BYTES_MAX).error;

    expect(result).toBeUndefined();
  });

  /** Plugin panels pasted where a backup goes were turned away as not a backup at all, with no word on where they go. */
  test('says where pasted plugin panels go', () => {
    const result = readBackup(MODEL.backup, exportPanels([hubPanel('p1')]), APP, BACKUP_BYTES_MAX).error;

    expect(result).toBe(PANELS_NOT_A_BACKUP);
  });

  /**
   * A setup names its plugin panels by watch number, so setups that came without their library, or with one that
   * does not read, would name this phone's panels. The whole backup is turned away rather than half taken.
   */
  test.each([
    { what: 'no library', library: undefined },
    { what: 'a library that does not read', library: '{"panels": "nope"' },
  ])('turns away setups that came with $what', ({ library }) => {
    const text = withSetupsValue(backupOf(loadExport('synthetic-tactical-roles')), 'READINGS_PANEL_LIBRARY', library);

    const result = readBackup(MODEL.backup, text, APP, BACKUP_BYTES_MAX).error;

    expect(result).toMatch(/so nothing was imported/);
  });

  /** The Setups line has to say the library goes too, or a wearer ticking it loses panels they were never told about. */
  test('names the plugin panels the Setups group brings, leaving the complications out of the count', () => {
    const face = openOn(loadExport('synthetic-tactical-roles')).face;
    const library = [hubPanel('p1'), hubPanel('p2', '2x2'), { ...hubPanel('c1'), complication: 1 }];

    const result = setupsLine({ ...face, library });

    expect(result).toBe('Replaces all five setups with their Day, Night, and Quiet Time jobs, and the plugin panel library. The backup has 5 setups in use and 2 plugin panels.');
  });

  /** A backup's five setups and their jobs come back whole on a fresh phone, or the wearer's Night look is lost. */
  test('brings a backup\'s setups and jobs back on a fresh phone', () => {
    const made = openOn(loadExport('synthetic-tactical-roles'));
    const file = makeBackup(MODEL.backup, { app: backupApp('LCARS Stardate', 'uuid'), page: PAGE, platform: 'emery', values: writeDoc(MODEL, made).values });
    const fresh = openOn(loadExport('synthetic-fresh-install'));
    const plan = planImport(FULL, { page: PAGE, platform: 'emery', doc: fresh, values: writeDoc(MODEL, fresh).values }, file);

    const result = shown(applyImport(FULL, PAGE, fresh, plan, [SETUPS_GROUP]).face);

    expect(result).toEqual(shown(made.face));
  });
});
