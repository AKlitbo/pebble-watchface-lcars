/**
 * Specs for LCARS's answers to the plugin pages.
 *
 * The plugin pages place, count, and pick only through these, so a wrong answer puts a panel where the watch
 * draws another, or lets one on past the 16 readings. Worth pinning are the budget across every saved list,
 * where a panel of a size can start, what the picker offers over a cell, and what the theme gives a panel's
 * colours in each frame style.
 */

import { describe, expect, test } from 'vitest';
import { budgetOf } from '../../../paf/plugins/settings/app/plugins/budget';
import type { PanelColours } from '../../../paf/ts/readings/plugin-panels';
import { applyChange } from '../model/apply';
import { convert } from '../model/convert';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { ID_CLOCK, ID_CLOCK_COMPACT, ID_HEART, LAYOUT_ENGINEERING, LAYOUT_KLINGON_TACTICAL, LAYOUT_TACTICAL, SLOT_LB, SLOT_LT, SLOT_RT } from '../model/geometry';
import { hubPanel, loadExport } from '../testing/fixtures';
import { NO_ROOM, PLUGINS } from '../build/palette';
import { panelTilesFor } from '../build/plugin-tiles';
import { panelBox } from './panel-colours';
import { captionRoomOf } from './panel-preview';
import { pickChange, pickList } from './pick-list';
import { lcarsPorts, listName } from './plugin-ports';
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

  /** A panel left on a family the Day setup moved off still holds its record, so the page names where it is. */
  test('names a family list the Day setup left', () => {
    const part = face([{ type: 'layout', setup: 0, layout: LAYOUT_TACTICAL }], '1x2');

    const result = listName(part, 5);

    expect(result).toBe("the watch's Stardate panels");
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

describe('the picker', () => {
  /** A panel the open cell cannot hold would be refused once tapped, so the picker leaves it out. */
  test('leaves out a plugin panel too big for the open cell', () => {
    const part = face([{ type: 'clear', setup: 0, cell: SLOT_RT }], '1x2', '2x4');

    const result = pickList({ face: part, platform: 'emery', catalogue: { plugins: [], copy: {}, complications: [] }, written: { values: {}, refused: null, readings: 0, assignment: null } }, 0, { cell: SLOT_RT }).sections.map((section) => section.rows.filter((row) => row.title.startsWith('Panel')).map((row) => row.title));

    expect(result.flat()).toEqual(['Panel p1']);
  });

  /** Only Tactical draws the clock as a panel, so a clock row over a Stardate cell would place nothing when tapped. */
  test('leaves the clock out over a Stardate cell', () => {
    const part = face([{ type: 'clear', setup: 0, cell: SLOT_RT }, { type: 'clear', setup: 0, cell: SLOT_LT }]);

    const result = pickList({ face: part, platform: 'emery', catalogue: { plugins: [], copy: {}, complications: [] }, written: { values: {}, refused: null, readings: 0, assignment: null } }, 0, { cell: SLOT_RT }).sections.flatMap((section) => section.rows.map((row) => row.readout));

    expect(result.some((id) => id === ID_CLOCK || id === ID_CLOCK_COMPACT)).toBe(false);
  });

  /** A built-in readout row places that readout, and a plugin panel row its tile, or the tap lands the wrong panel. */
  test('turns a tap on a plugin panel row into a place of its tile', () => {
    const row = { key: 'pp1', title: 'Panel p1', line: '', size: '1x2' as const, cell: SLOT_RT, tile: { kind: 'plugin' as const, panel: 'p1' }, draw: () => null };

    const result = [pickChange(0, row), pickChange(0, { ...row, tile: ID_HEART })];

    expect(result).toEqual([
      { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT },
      { type: 'place', setup: 0, id: ID_HEART, cell: SLOT_RT },
    ]);
  });
});

describe('a panel\'s colours', () => {
  /** A Klingon frame draws a plugin's readings in its culture's colour, not white, so the preview has to as well. */
  test('takes the culture\'s reading colour on a Klingon layout', () => {
    const result = [panelBox(0, LAYOUT_TACTICAL, THEME).value, panelBox(0, LAYOUT_KLINGON_TACTICAL, THEME).value];

    expect(result).toEqual(['#ffffff', '#ffaa00']);
  });

  /** The watch draws a panel's whole bar in the wearer's own accent, ends and all, so the preview's bar follows it. */
  test('puts the wearer\'s accent on the whole label bar', () => {
    const result = panelBox(0, LAYOUT_TACTICAL, { ...THEME, accent: '#00AA55' });

    expect([result.accent, result.bar, result.cap]).toEqual(['#00AA55', '#00AA55', '#00AA55']);
  });
});

describe('the caption lines', () => {
  /** A tall panel's bar takes its second caption line on the watch, so the editor must not promise a third field. */
  test('gives a tall panel one caption under a bar and two without', () => {
    const field = (bar: number | null) => ({ label: 'A', value: '1', bar, note: [] });
    const view = (bar: number | null) => ({ header: 'X', named: 'X', fields: [field(bar), field(null), field(null)] });

    const result = [captionRoomOf(view(0.5), 'tall'), captionRoomOf(view(null), 'tall')];

    expect(result).toEqual([1, 2]);
  });

  /** A goal's note takes a wide panel's one caption line, so its second field never shows there. */
  test('gives a wide panel no caption field under a goal\'s note', () => {
    const view = { header: 'X', named: 'X', fields: [{ label: 'A', value: '1', bar: 0.5, note: ['OF 10', 'GOAL'] }, { label: 'B', value: '2', bar: null, note: [] }] };

    const result = captionRoomOf(view, 'wide');

    expect(result).toBe(0);
  });
});

describe('the palette\'s plugin tiles', () => {
  /** Engineering is one column, so a wide plugin panel armed there would find no cell and do nothing when tapped. */
  test('greys a wide plugin panel on Engineering', () => {
    const part = face([{ type: 'layout', setup: 0, layout: LAYOUT_ENGINEERING }], '1x4');
    const look = (part.setups[0] as NonNullable<LcarsFace['setups'][0]>).look;

    const result = panelTilesFor({ face: part, look, catalogue: { plugins: [], copy: {}, complications: [] }, readings: 0 }, 'wide', PLUGINS)[0].reason;

    expect(result).toBe(NO_ROOM);
  });

  /** The watch writes the bar's word in the theme's colour alone, so a panel's own Sub colour must not reach it. */
  test('keeps the theme\'s colour on the bar\'s word', () => {
    const result = panelBox(0, LAYOUT_TACTICAL, { ...THEME, sub: '#00AA55' });

    expect([result.sub, result.word]).toEqual(['#00AA55', '#ffaa00']);
  });
});
