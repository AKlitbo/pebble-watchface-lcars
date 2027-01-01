/**
 * Specs for each change to LCARS's part.
 *
 * Each change is a plain function, so the panel rules the watch also keeps are pinned here with no
 * page: a big panel empties the cells under it, the clock and the date go on Tactical once each, and a
 * drop the watch could not draw is refused whole. A setup that moves to another panel family and back
 * has to get its panels back, and a refused change has to hand back the same part so it takes no undo
 * step.
 */

import { describe, test, expect } from 'vitest';
import { ALREADY_ON, applyChange } from './apply';
import { convert } from './convert';
import { writeFace } from './write';
import type { Settings } from './values';
import type { LcarsFace } from '../models/doc';
import {
  ID_CALORIES,
  ID_CLOCK,
  ID_CLOCK_COMPACT,
  ID_EMPTY,
  ID_FULL_HEART,
  ID_HEART,
  ID_SENSORS,
  ID_STEPS,
  ID_TALL_HEART,
  LAYOUT_KLINGON_STARDATE,
  LAYOUT_ROMULAN_TACTICAL,
  LAYOUT_STARDATE,
  LAYOUT_TACTICAL,
  LAYOUT_TRANSPORTER,
  SLOT_LB,
  SLOT_LT,
  SLOT_RB,
  SLOT_RT,
} from '../models/geometry';
import { hubPanel, loadExport } from '../testing/fixtures';
import { PANELS } from './plugins';

// Tactical's panels as a wearer arranged them for the weather, as the Tactical key saves them
const WEATHER_TACTICAL = '86,21,20,22,52,20,20,20,87,9,20,10';

/** A fresh install's part: the default look in Setup 1 with Day, and four empty setups. */
function fresh(): LcarsFace {
  return convert(loadExport('synthetic-fresh-install')).face;
}

/** The look of a setup that holds one. */
function lookOf(face: LcarsFace, index: number) {
  const setup = face.setups[index];

  if (!setup) {
    throw new Error('setup ' + index + ' is empty');
  }

  return setup.look;
}

describe('the panels', () => {
  /** A tall panel covers the cell under it, so a pick saved there would draw under it on the watch. */
  test('empties the cell under a tall panel dropped on the top row', () => {
    const face = applyChange(fresh(), { type: 'clear', setup: 0, cell: SLOT_LT }).face;
    const filled = applyChange(face, { type: 'place', setup: 0, id: ID_STEPS, cell: SLOT_LB }).face;

    const result = applyChange(filled, { type: 'place', setup: 0, id: ID_TALL_HEART, cell: SLOT_LT });

    expect(lookOf(result.face, 0).panels).toEqual([ID_TALL_HEART, ID_EMPTY, ID_HEART, ID_STEPS]);
  });

  /** Dragging one placed panel onto another trades their places, so neither is lost. */
  test('swaps two panels and keeps both', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'swap', setup: 0, from: SLOT_RT, to: SLOT_RB });

    expect(lookOf(result.face, 0).panels).toEqual([ID_SENSORS, ID_EMPTY, ID_STEPS, ID_HEART]);
  });

  /** The clock goes on Tactical once, so a second clock moves it rather than drawing two. */
  test('keeps one clock on Tactical when another is dropped', () => {
    const face = applyChange(fresh(), { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL }).face;

    const result = applyChange(face, { type: 'place', setup: 0, id: ID_CLOCK_COMPACT, cell: 8 });

    expect(lookOf(result.face, 0).panels.filter((id) => id === ID_CLOCK || id === ID_CLOCK_COMPACT)).toEqual([ID_CLOCK_COMPACT]);
  });

  /**
   * Gridlock takes a built-in panel once a layout, and a tap on a tile marked On already says so. A drag of the
   * same tile went through and put the steps on the setup twice, with no word.
   */
  test('refuses a built-in panel dropped on a setup that already has it', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'place', setup: 0, id: ID_STEPS, cell: SLOT_RT });

    expect(result).toEqual({ face, note: ALREADY_ON });
  });

  /** A full panel has no room in the right column, and the watch would not draw it there, so the drop is refused. */
  test('refuses a full panel dropped on the right column', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'place', setup: 0, id: ID_FULL_HEART, cell: SLOT_RT });

    expect(result.face).toBe(face);
  });

  /** A drag off the watch clears the whole panel, the cells it covers too, and the toast names the panel rather than the cell let go of. */
  test('clears every cell of a big panel', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'clear', setup: 0, cell: SLOT_LB });

    expect(lookOf(result.face, 0).panels).toEqual([ID_EMPTY, ID_EMPTY, ID_HEART, ID_STEPS]);
    expect(result.note).toBe('Removed Sensors Block');
  });

  /**
   * The round watch has no heart rate sensor and shows Humidity in the default Heart Rate cell, so a toast
   * saying Removed Heart Rate names a panel the wearer never saw there.
   */
  test('names the stand-in a watch with no heart rate sensor shows', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'clear', setup: 0, cell: SLOT_RT, noHeartSensor: true });

    expect(result.note).toBe('Removed Humidity');
  });

  /** A preset of another family's size would put panels in cells the layout does not have, so the family's own is used. */
  test('puts on the open layout\'s own preset', () => {
    const face = applyChange(fresh(), { type: 'layout', setup: 0, layout: LAYOUT_TRANSPORTER }).face;

    const result = applyChange(face, { type: 'preset', setup: 0, preset: 'weather' });

    expect(lookOf(result.face, 0).panels).toEqual([23, 20, 46, 45, 53, 20, 20, 20]);
  });

  /** Editing a setup that holds nothing has no look to change, so it is refused rather than making half a setup. */
  test('refuses an edit to an empty setup', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'place', setup: 1, id: ID_HEART, cell: SLOT_LT });

    expect(result.face).toBe(face);
  });
});

describe('the layout', () => {
  /** A wearer who looks at Tactical and goes back to Stardate would otherwise find the Stardate panels they arranged gone. */
  test('gives a setup its panels back when it moves to another family and back', () => {
    const face = applyChange(fresh(), { type: 'swap', setup: 0, from: SLOT_RT, to: SLOT_RB }).face;
    const tactical = applyChange(face, { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL }).face;

    const result = applyChange(tactical, { type: 'layout', setup: 0, layout: LAYOUT_STARDATE });

    expect(lookOf(result.face, 0).panels).toEqual([ID_SENSORS, ID_EMPTY, ID_STEPS, ID_HEART]);
  });

  /**
   * A setup's code holds one family's panels, so what it kept of the family it left is gone once the page
   * reloads. A reload that brought it back would show panels the watch never held.
   */
  test('starts the family it left on the default panels after a reload', () => {
    const face = applyChange(fresh(), { type: 'swap', setup: 0, from: SLOT_RT, to: SLOT_RB }).face;
    const tactical = applyChange(face, { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL }).face;
    const reloaded = convert({ ...loadExport('synthetic-fresh-install'), ...writeFace(tactical) }).face;

    const result = applyChange(reloaded, { type: 'layout', setup: 0, layout: LAYOUT_STARDATE });

    expect(lookOf(result.face, 0).panels).toEqual([ID_SENSORS, ID_EMPTY, ID_HEART, ID_STEPS]);
  });

  /** A setup that empties Tactical and leaves it never hands those panels to the next setup onto Tactical, or to the Tactical key. */
  test('keeps one setup\'s panels away from another that moves after it', () => {
    const values = loadExport('synthetic-tactical-roles');
    const face = convert(values).face;
    const night = applyChange(face, { type: 'layout', setup: 3, layout: LAYOUT_TACTICAL }).face;
    const away = applyChange(applyChange(night, { type: 'clearAll', setup: 3 }).face, { type: 'layout', setup: 3, layout: LAYOUT_STARDATE }).face;

    const result = applyChange(away, { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL });

    expect(lookOf(result.face, 0).panels).toEqual([84, 20, 20, 20, 23, 20, 0, 1, 85, 20, 20, 20]);
    expect(result.face.families.tactical).toEqual([86, 21, 20, 22, 52, 20, 20, 20, 87, 9, 20, 10]);
  });

  /**
   * The Tactical key holds the panels the Day setup wore there, which the wearer never picked for any other
   * setup. So another setup's first move onto Tactical starts on Tactical's default panels.
   */
  test('starts a setup other than Day on a new family\'s default panels', () => {
    const face = applyChange(convert({ APPEARANCE_SLOTS_TACTICAL: WEATHER_TACTICAL }).face, { type: 'start', setup: 1, starter: 'starfleet' }).face;

    const result = applyChange(face, { type: 'layout', setup: 1, layout: LAYOUT_TACTICAL });

    expect(lookOf(result.face, 1).panels).toEqual([84, 20, 20, 20, 23, 20, 0, 1, 85, 20, 20, 20]);
  });

  /**
   * The Day setup follows the same rule as the rest. The Tactical key holds what a Clay page last left there,
   * which the wearer may not have looked at in months, so it is no better a start than the defaults.
   */
  test('starts the Day setup on a new family\'s default panels too', () => {
    const face = convert({ APPEARANCE_SLOTS_TACTICAL: WEATHER_TACTICAL }).face;

    const result = applyChange(face, { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL });

    expect(lookOf(result.face, 0).panels).toEqual([84, 20, 20, 20, 23, 20, 0, 1, 85, 20, 20, 20]);
  });

  /** The watch only draws the Day setup's family, so the key it leaves goes out as it came in rather than as the panels it wore there. */
  test('leaves the key of the family the Day setup leaves as it was read', () => {
    const face = applyChange(fresh(), { type: 'swap', setup: 0, from: SLOT_RT, to: SLOT_RB }).face;

    const result = applyChange(face, { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL });

    expect(result.face.families.stardate).toEqual([ID_SENSORS, ID_EMPTY, ID_HEART, ID_STEPS]);
  });

  /**
   * A Stardate row matches the day look whatever gauges it was saved with, since Stardate draws none. The
   * first save still sends the gauges the watch holds, and a later move to Transporter shows them, as the
   * Clay page would.
   */
  test('keeps the watch\'s gauges for a Day setup matched with other gauges', () => {
    const values = loadExport('synthetic-daily');

    values.APPEARANCE_LAYOUT = '0';
    values.APPEARANCE_THEME = '0';
    values.APPEARANCE_MIRROR_TACTICAL = false;
    values.APPEARANCE_GAUGE_LEFT = '70';
    values.APPEARANCE_GAUGE_RIGHT = '71';
    values.APPEARANCE_SETUPS = JSON.stringify({ v: 1, setups: [{ name: '', code: '0,0,0,1,2,72|23,20,0,1' }, null, null, null, null], night: -1, quiet: -1 });

    const face = convert(values).face;
    const first = writeFace(face) as Settings;
    const result = writeFace(applyChange(face, { type: 'layout', setup: 0, layout: 3 }).face) as Settings;

    expect(face.day).toBe(0);
    expect([first.APPEARANCE_GAUGE_LEFT, first.APPEARANCE_GAUGE_RIGHT]).toEqual(['70', '71']);
    expect([result.APPEARANCE_GAUGE_LEFT, result.APPEARANCE_GAUGE_RIGHT]).toEqual(['70', '71']);
  });

  /** Klingon Stardate shows the Stardate layout's panels, so moving between them keeps the panels on the face. */
  test('keeps the panels when the layout stays in the same family', () => {
    const face = applyChange(fresh(), { type: 'swap', setup: 0, from: SLOT_RT, to: SLOT_RB }).face;

    const result = applyChange(face, { type: 'layout', setup: 0, layout: LAYOUT_KLINGON_STARDATE });

    expect(lookOf(result.face, 0).panels).toEqual([ID_SENSORS, ID_EMPTY, ID_STEPS, ID_HEART]);
  });

  /** A Klingon layout opens in the Klingon theme, as the Clay page's picker does, or it shows in Starfleet colours. */
  test('puts on the Klingon theme for a Klingon layout and Classic on the way back', () => {
    const klingon = applyChange(fresh(), { type: 'style', setup: 0, style: 'klingon' }).face;

    const result = applyChange(klingon, { type: 'style', setup: 0, style: 'starfleet' });

    expect([lookOf(klingon, 0).layout, lookOf(klingon, 0).theme]).toEqual([LAYOUT_KLINGON_STARDATE, 12]);
    expect([lookOf(result.face, 0).layout, lookOf(result.face, 0).theme]).toEqual([LAYOUT_STARDATE, 0]);
  });

  /** A setup that goes Klingon and back gets the theme it wore before, as the Clay page's picker puts it back. */
  test('puts back the theme from before a Klingon layout', () => {
    const tactical = applyChange(applyChange(fresh(), { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL }).face, { type: 'theme', setup: 0, theme: 7 }).face;
    const klingon = applyChange(tactical, { type: 'style', setup: 0, style: 'klingon' }).face;

    const result = applyChange(klingon, { type: 'style', setup: 0, style: 'starfleet' });

    expect([lookOf(klingon, 0).theme, lookOf(result.face, 0).theme]).toEqual([12, 7]);
  });

  /** A theme the wearer picked on a Klingon layout stays through a move to Romulan, since only a style's own theme follows it. */
  test('keeps a theme picked on a Klingon layout when it moves to Romulan', () => {
    const tactical = applyChange(fresh(), { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL }).face;
    const klingon = applyChange(applyChange(tactical, { type: 'style', setup: 0, style: 'klingon' }).face, { type: 'theme', setup: 0, theme: 7 }).face;

    const result = applyChange(klingon, { type: 'style', setup: 0, style: 'romulan' });

    expect([lookOf(result.face, 0).layout, lookOf(result.face, 0).theme]).toEqual([LAYOUT_ROMULAN_TACTICAL, 7]);
  });

  /** The Transporters have no mirrored frame, so a mirror carried onto one would save an odd pick the watch draws plain. */
  test('drops the mirror on a layout with no mirrored frame', () => {
    const face = applyChange(fresh(), { type: 'mirror', setup: 0, on: true }).face;

    const result = applyChange(face, { type: 'layout', setup: 0, layout: LAYOUT_TRANSPORTER });

    expect(lookOf(result.face, 0).mirrored).toBe(false);
  });
});

describe('a panel replaced from its sheet', () => {
  /** Swap Panel puts the new panel in the old one's place, so a tall panel swapped for a single leaves its lower cell open. */
  test('puts a single readout in a tall panel\'s place and opens the cell it no longer covers', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'replace', setup: 0, from: SLOT_LT, cell: SLOT_LT, what: ID_CALORIES, note: 'Swapped in Calories' });

    expect({ panels: lookOf(result.face, 0).panels, note: result.note }).toEqual({ panels: [ID_CALORIES, ID_EMPTY, ID_HEART, ID_STEPS], note: 'Swapped in Calories' });
  });

  /** A readout already elsewhere on the setup would draw twice, so the swap is refused and the old panel stays. */
  test('refuses a readout already on the setup and keeps the old panel', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'replace', setup: 0, from: SLOT_LB, cell: SLOT_LB, what: ID_STEPS });

    expect({ same: result.face === face, note: result.note }).toEqual({ same: true, note: ALREADY_ON });
  });

  /** A plugin panel swapped in takes a watch number like one placed off the palette, or the watch has nothing to draw. */
  test('puts a plugin panel in a readout\'s place', () => {
    const face = applyChange(fresh(), { type: 'savePanel', panel: hubPanel('p1') }).face;

    const result = applyChange(face, { type: 'replace', setup: 0, from: SLOT_LB, cell: SLOT_LB, what: { kind: 'plugin', panel: 'p1' } });

    expect(PANELS.panelOf(result.face.library, lookOf(result.face, 0).panels[SLOT_LB])?.id).toBe('p1');
  });
});

describe('the setups', () => {
  /** A starter is a whole look, so an empty setup can be filled without copying another. */
  test('fills a setup with a frame style\'s starter', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'start', setup: 1, starter: 'romulan' });

    expect(lookOf(result.face, 1)).toEqual({ layout: 9, mirrored: false, theme: 14, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [23, 20, 0, 1] });
  });

  /** An imported code is a whole look, and one that does not read must leave the setup as it was. */
  test('imports a setup code and refuses one that does not read', () => {
    const face = applyChange(fresh(), { type: 'importSetup', setup: 1, code: ' 21,12,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20 ' }).face;

    const result = applyChange(face, { type: 'importSetup', setup: 1, code: '21,12,0|84' });

    expect(result.face).toBe(face);
    expect(lookOf(face, 1).layout).toBe(10);
  });

  /** A pasted code with a big panel where the watch would not draw it shows as the watch would draw it. */
  test('corrects the panels of an imported code', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'importSetup', setup: 1, code: '0,0,0,72,64,72|0,30,1,0' });

    expect(lookOf(result.face, 1).panels).toEqual([ID_HEART, ID_EMPTY, ID_STEPS, ID_HEART]);
  });

  /** A copy is its own look, so an edit to the copy must not reach the setup it came from. */
  test('copies a setup without sharing its panels', () => {
    const face = applyChange(fresh(), { type: 'copySetup', setup: 1, from: 0 }).face;

    const result = applyChange(face, { type: 'clearAll', setup: 1 });

    expect(lookOf(result.face, 0).panels).toEqual([ID_SENSORS, ID_EMPTY, ID_HEART, ID_STEPS]);
  });

  /** A new look in a named setup must keep the name, or the wearer finds Bridge renamed after a starter, a copy, or a paste. */
  test.each([
    { type: 'start', setup: 1, starter: 'klingon' },
    { type: 'copySetup', setup: 1, from: 0 },
    { type: 'importSetup', setup: 1, code: '21,12,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20' },
  ] as const)('keeps the setup\'s own name through $type', (change) => {
    const started = applyChange(fresh(), { type: 'start', setup: 1, starter: 'starfleet' }).face;
    const face = applyChange(started, { type: 'rename', setup: 1, name: 'Bridge' }).face;

    const result = applyChange(face, change);

    expect(result.face.setups[1]?.name).toBe('Bridge');
  });

  /** A toast that only says the setup changed leaves the wearer guessing what Undo would bring back, so each names it, as Gridlock's do. */
  test.each([
    { change: { type: 'start', setup: 1, starter: 'klingon' }, note: 'Started from Klingon Stardate' },
    { change: { type: 'copySetup', setup: 1, from: 0 }, note: 'Copied from Stardate, Classic' },
    { change: { type: 'importSetup', setup: 1, code: '21,12,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20' }, note: 'Took the setup' },
    { change: { type: 'clearSetup', setup: 1 }, note: 'Cleared the setup' },
  ] as const)('names what $change.type changed in its toast', ({ change, note }) => {
    const face = applyChange(fresh(), { type: 'start', setup: 1, starter: 'starfleet' }).face;

    const result = applyChange(face, change).note;

    expect(result).toBe(note);
  });

  /** A name is cut to what fits the watch's inbox, and a blank one goes back to the name the look gives. */
  test('trims a name and cuts it to the longest a setup takes', () => {
    const face = fresh();

    const result = applyChange(face, { type: 'rename', setup: 0, name: '  Lower Decks Night Shift Edition' });

    expect(result.face.setups[0]?.name).toBe('Lower Decks Night Shift');
  });
});
