/**
 * Specs for LCARS's answers to the plugin pages.
 *
 * The plugin pages place, count, and pick only through these, so a wrong answer puts a panel where the watch
 * draws another, or lets one on past the 16 readings. Worth pinning are the budget across every saved list,
 * where a panel of a size can start, what the picker offers over a cell, and what the theme gives a panel's
 * colours in each frame style.
 */

import { describe, expect, test } from 'vitest';
import { budgetOf } from '../../../../paf/plugins/settings/app/plugins/budget';
import { shownControls } from '../../../../paf/plugins/settings/app/plugins/ports';
import { ASSIGN_IT } from '../../../../paf/plugins/settings/app/plugins/plugin-view';
import { IN_SPOT } from '../../../../paf/plugins/settings/app/plugins/pick-sheet/pick-sheet.ts';
import type { PanelColours } from '../../../../paf/ts/readings/plugin-panels';
import { applyChange } from '../../services/apply';
import { convert } from '../../services/convert';
import type { LcarsChange, LcarsFace } from '../../models/doc';
import { ID_CLOCK, ID_CLOCK_COMPACT, ID_HEART, ID_SENSORS, ID_TALL_STEP_GOAL, LAYOUT_ENGINEERING, LAYOUT_KLINGON_TACTICAL, LAYOUT_TACTICAL, SLOT_LB, SLOT_LT, SLOT_RT } from '../../models/geometry';
import { hubPanel, loadExport } from '../../testing/fixtures';
import { ALL, COMPLICATIONS, NO_ROOM, PLUGINS } from '../build/palette';
import { panelTilesFor } from '../build/plugin-tiles';
import { css, themeBox } from '../../components/plugin-picture/panel-colours';
import { captionRoomOf } from '../../components/plugin-picture/plugin-picture.component';
import { pickChange, pickList } from './pick-list';
import { lcarsPorts } from './plugin-ports';
import { spotOver } from './spots';

const PORTS = lcarsPorts('emery');

const THEME: PanelColours = { accent: 'theme', value: 'theme', icon: 'theme', sub: 'theme', background: 'theme' };

/** A fresh install's part with plugin panels in its library, after a run of changes. */
function face(changes: LcarsChange[], ...sizes: ('1x2' | '2x2' | '1x4' | '2x4')[]): LcarsFace {
  const start = { ...convert(loadExport('synthetic-fresh-install')).face, library: sizes.map((size, index) => hubPanel('p' + (index + 1), size)) };

  return changes.reduce((part, change) => applyChange(part, change).face, start);
}

describe('the budget', () => {
  /** A setup with no job still names its panels by number, so leaving it out would let a 17th reading on. */
  test('counts a panel placed on a setup with no job', () => {
    const part = face([{ type: 'copySetup', setup: 3, from: 0 }, { type: 'placePanel', setup: 3, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT }], '1x2');

    const result = [...budgetOf(part.library, PORTS.layouts(part), 0).placed];

    expect(result).toEqual(['p1']);
  });
});

describe('where a panel goes', () => {
  /** Engineering is one column, so a full panel offered a spot there would never draw. */
  test('finds no spot for a full panel on Engineering', () => {
    const part = face([{ type: 'layout', setup: 0, layout: LAYOUT_ENGINEERING }, { type: 'clearAll', setup: 0 }]);

    const result = PORTS.firstSpot(part, 0, '2x4');

    expect(result).toBeNull();
  });

  /** The watch keeps a tall panel in its top cell, so a tap on the lower one has to land it from the top. */
  test('lands a tall panel tapped on a lower cell from the top of its column', () => {
    const part = face([{ type: 'clear', setup: 0, cell: SLOT_LT }]);

    const result = spotOver((part.setups[0] as NonNullable<LcarsFace['setups'][0]>).look, '2x2', SLOT_LB);

    expect(result).toBe(SLOT_LT);
  });
});

/** What the picker reads, for a phone with no plugins and no readings in use. */
function input(part: LcarsFace) {
  return { face: part, platform: 'emery', catalogue: { plugins: [], copy: {}, complications: [] }, written: { values: {}, refused: null, readings: 0, assignment: null }, readingsOf: () => 0 };
}

describe('the picker', () => {
  /** A panel the open cell cannot hold would be refused once tapped, so the picker leaves it out. */
  test('leaves out a plugin panel too big for the open cell', () => {
    const part = face([{ type: 'clear', setup: 0, cell: SLOT_RT }], '1x2', '2x4');

    const result = pickList(input(part), 0, { cell: SLOT_RT }).sections.map((section) => section.rows.filter((row) => row.title.startsWith('Panel')).map((row) => row.title));

    expect(result.flat()).toEqual(['Panel p1']);
  });

  /** Only Tactical draws the clock as a panel, so a clock row over a Stardate cell would place nothing when tapped. */
  test('leaves the clock out over a Stardate cell', () => {
    const part = face([{ type: 'clear', setup: 0, cell: SLOT_RT }, { type: 'clear', setup: 0, cell: SLOT_LT }]);

    const result = pickList(input(part), 0, { cell: SLOT_RT }).sections.flatMap((section) => section.rows.map((row) => row.readout));

    expect(result.some((id) => id === ID_CLOCK || id === ID_CLOCK_COMPACT)).toBe(false);
  });

  /** A setup takes a readout once, so a row for one already on that still went on would only say it was already on. */
  test('holds back a readout already on the setup as on this setup', () => {
    const part = face([{ type: 'clear', setup: 0, cell: SLOT_RT }]);
    const panels = (part.setups[0] as NonNullable<LcarsFace['setups'][0]>).look.panels;
    const rows = pickList(input(part), 0, { cell: SLOT_RT }).sections.flatMap((section) => section.rows);

    const result = rows.filter((row) => row.readout !== undefined && panels.includes(row.readout));

    expect(result.length).toBeGreaterThan(0);
    expect(result.every((row) => row.reason === 'on this setup' && row.tile === null)).toBe(true);
  });

  /**
   * Heart Rate's id is 0, so a row handing the sheet the bare id read as held back. The sheet greyed Heart Rate
   * with no reason in both pickers, even with it off the setup.
   */
  test('offers Heart Rate once it is off the setup and places it when tapped', () => {
    const rows = pickList(input(face([{ type: 'clear', setup: 0, cell: SLOT_RT }])), 0, { cell: SLOT_RT }).sections.flatMap((section) => section.rows);
    const heart = rows.find((row) => row.readout === ID_HEART && row.size === '1x2');

    const result = heart && pickChange({ cell: SLOT_RT }, 0, heart);

    expect(heart && [Boolean(heart.tile), heart.reason]).toEqual([true, undefined]);
    expect(result).toEqual({ type: 'place', setup: 0, id: ID_HEART, cell: SLOT_RT });
  });

  /** Swapping a panel for itself changes nothing, so its own row is held back as in this slot now rather than placing. */
  test('holds back the panel being swapped as in this slot now', () => {
    const rows = pickList(input(face([])), 0, { cell: SLOT_LT, swap: true }).sections.flatMap((section) => section.rows);

    const result = rows.filter((row) => row.readout === ID_SENSORS).map((row) => [row.reason, row.tile]);

    expect(result).toEqual([[IN_SPOT, null]]);
  });

  /** The swapped panel's cells are free for its replacement, or a tall panel could only be swapped for a single. */
  test('offers a tall readout in a tall panel\'s place', () => {
    const rows = pickList(input(face([])), 0, { cell: SLOT_LT, swap: true }).sections.flatMap((section) => section.rows);

    const result = rows.find((row) => row.readout === ID_TALL_STEP_GOAL);

    expect(result && result.cell).toBe(SLOT_LT);
  });

  /** A row picked from Swap Panel trades the old panel for it as one step, so one Undo puts the old panel back. */
  test('turns a tap in a swap into one replace of the old panel', () => {
    const row = { key: 'r0', title: 'Heart Rate', line: '', size: '1x2' as const, cell: SLOT_LT, tile: { kind: 'readout' as const, id: ID_HEART }, draw: () => null };

    const result = pickChange({ cell: SLOT_LT, swap: true }, 0, row);

    expect(result).toEqual({ type: 'replace', setup: 0, from: SLOT_LT, cell: SLOT_LT, what: ID_HEART, note: 'Swapped in Heart Rate' });
  });

  /** A built-in readout row places that readout, and a plugin panel row its tile, or the tap lands the wrong panel. */
  test('turns a tap on a plugin panel row into a place of its tile', () => {
    const row = { key: 'pp1', title: 'Panel p1', line: '', size: '1x2' as const, cell: SLOT_RT, tile: { kind: 'plugin' as const, panel: 'p1' }, draw: () => null };

    const result = [pickChange({ cell: SLOT_RT }, 0, row), pickChange({ cell: SLOT_RT }, 0, { ...row, tile: { kind: 'readout' as const, id: ID_HEART } })];

    expect(result).toEqual([
      { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT },
      { type: 'place', setup: 0, id: ID_HEART, cell: SLOT_RT },
    ]);
  });
});

describe('a panel\'s colours', () => {
  /** A Klingon frame draws a plugin's readings in its culture's colour, not white, so the preview has to as well. */
  test('takes the culture\'s reading colour on a Klingon layout', () => {
    const result = [themeBox(0, LAYOUT_TACTICAL).value, themeBox(0, LAYOUT_KLINGON_TACTICAL).value];

    expect(result).toEqual([css(0xffffff), css(0xffaa00)]);
  });

  /** The watch draws every plugin panel in the theme, so a panel saved with its own colours must not show them on the page. */
  test('draws a panel with its own colours in the theme', () => {
    const result = PORTS.boxColours(face([]), 0, { ...THEME, accent: '#00AA55', value: '#FF0000' });

    expect([result.accent, result.value]).toEqual([themeBox(0, LAYOUT_TACTICAL).accent, '#ffffff']);
  });
});

describe('the editor\'s look controls', () => {
  /**
   * The watch draws every plugin panel in the theme, so a Header, Border, or Colours control on the page would
   * change nothing. It does draw Rows and each field's gauge, so losing Style or Gauges would leave every panel
   * at Big Value with the plugin's own bars.
   */
  test('leaves the header, border, and colours out of the editor and keeps its style and gauges', () => {
    const result = shownControls(PORTS.controls);

    expect(result).toEqual({ header: false, border: false, colours: false, style: true, gauges: true });
  });
});

describe('the caption lines', () => {
  /** A tall panel's bar takes its second caption line on the watch, so the editor must not promise a third field. */
  test('gives a tall panel one caption under a bar and two without', () => {
    const field = (bar: number | null) => ({ label: 'A', value: '1', bar, note: [] });
    const view = (bar: number | null) => ({ header: 'X', named: 'X', fields: [field(bar), field(null), field(null)] });

    const result = [captionRoomOf(view(0.5), 'tall', false), captionRoomOf(view(null), 'tall', false)];

    expect(result).toEqual([1, 2]);
  });

  /** A goal's note takes a wide panel's one caption line, so its second field never shows there. */
  test('gives a wide panel no caption field under a goal\'s note', () => {
    const view = { header: 'X', named: 'X', fields: [{ label: 'A', value: '1', bar: 0.5, note: ['OF 10', 'GOAL'] }, { label: 'B', value: '2', bar: null, note: [] }] };

    const result = captionRoomOf(view, 'wide', false);

    expect(result).toBe(0);
  });

  /** Rows gives a tall panel's every field a line even under a bar, so the editor must not mark the third Not Shown. */
  test('gives a tall Rows panel a line for each field, bar or not', () => {
    const view = { header: 'X', named: 'X', fields: [{ label: 'A', value: '1', bar: 0.5, note: [] }, { label: 'B', value: '2', bar: null, note: [] }, { label: 'C', value: '3', bar: null, note: [] }] };

    const result = PORTS.captionRoom(view, { ...hubPanel('p1', '2x2'), style: 'rows' });

    expect(result).toBe(2);
  });
});

describe('the palette\'s plugin tiles', () => {
  /** Engineering is one column, so a wide plugin panel tapped there would find no cell and only say there is no room. */
  test('greys a wide plugin panel on Engineering', () => {
    const part = face([{ type: 'layout', setup: 0, layout: LAYOUT_ENGINEERING }], '1x4');
    const look = (part.setups[0] as NonNullable<LcarsFace['setups'][0]>).look;

    const result = panelTilesFor({ face: part, look, catalogue: { plugins: [], copy: {}, complications: [] }, readings: 0 }, 'wide', PLUGINS)[0].reason;

    expect(result).toBe(NO_ROOM);
  });

  /** All left the library out, so a wearer browsing every panel never met their own plugin panels or complications there. */
  test('offers the complications and the plugin panels under All', () => {
    const part = face([], '1x2', '2x2');
    const look = (part.setups[0] as NonNullable<LcarsFace['setups'][0]>).look;
    const catalogue = { plugins: [], copy: {}, complications: [{ number: 1, label: 'Temperature', value: 'Weather: Temperature' }] };

    const result = panelTilesFor({ face: part, look, catalogue, readings: 0 }, 'single', ALL).map((tile) => tile.key);

    expect(result).toEqual(['c1', 'c2', 'c3', 'c4', 'c5', 'pp1']);
  });

  /** An unassigned complication would place an empty panel, so its tile stays in view, greyed with where to assign it, as on Gridlock. */
  test('greys an unassigned complication with where to assign it', () => {
    const part = face([], '1x2');
    const look = (part.setups[0] as NonNullable<LcarsFace['setups'][0]>).look;
    const catalogue = { plugins: [], copy: {}, complications: [{ number: 1, label: 'Temperature', value: 'Weather: Temperature' }] };

    const result = panelTilesFor({ face: part, look, catalogue, readings: 0 }, 'single', COMPLICATIONS).slice(0, 2).map((tile) => [tile.title, tile.reason]);

    expect(result).toEqual([
      ['C1 · Weather: Temperature', undefined],
      ['C2 · Unassigned', ASSIGN_IT],
    ]);
  });

});
