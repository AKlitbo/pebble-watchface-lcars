/**
 * Specs for LCARS's page state with the plugin pages' half in it.
 *
 * The plugin editor and the picker each hold a cell of the open setup, and the editor works on the open
 * setup, so worth pinning are the moves that would leave either pointing at the wrong setup. The app opens on
 * Look, and an undo stays on the page the wearer is on.
 */

import { describe, expect, test } from 'vitest';
import { convert } from './services/convert';
import { LAYOUT_TACTICAL } from './models/geometry';
import { loadExport } from './testing/fixtures';
import { reduce, startState } from './face';

/** A page opened on the everyday phone, Day on Setup 1 and Night on Setup 2. */
function opened() {
  return startState({ settings: {}, face: convert(loadExport('synthetic-daily')).face }, null);
}

describe('opening another setup', () => {
  /** A new panel's spot names a cell of the setup it was started on, so Save & Place would land it on the other one. */
  test('lets go of a new panel\'s spot and the picker\'s cell', () => {
    const state = { ...opened(), editing: 'new:1x2', editAt: 2, pickAt: { cell: 2 } };

    const result = reduce(state, { type: 'openSetup', setup: 1 });

    expect([result.open, result.editAt, result.pickAt]).toEqual([1, null, null]);
  });
});

describe('an undo that opens another setup', () => {
  /** The picker would list and place panels over a cell of a setup the wearer never picked on. */
  test('lets go of the picker\'s cell', () => {
    const themed = reduce(reduce(opened(), { type: 'openSetup', setup: 1 }), { type: 'change', change: { type: 'theme', setup: 1, theme: 9 } });
    const picking = reduce(reduce(themed, { type: 'openSetup', setup: 0 }), { type: 'pick', at: { cell: 2 } });

    const result = reduce(picking, { type: 'undo' });

    expect([result.open, result.pickAt]).toEqual([1, null]);
  });
});

describe('the Swap Panel picker', () => {
  /** Backing out of a swap left the wearer on the bare watch, with no way back to the panel they were swapping but a second tap. */
  test('opens the swapped panel\'s sheet again on backing out', () => {
    const picking = reduce(opened(), { type: 'pick', at: { cell: 2, swap: true } });

    const result = reduce(picking, { type: 'pick', at: null, back: true });

    expect(result.swapBack).toEqual({ cell: 2 });
  });

  /** A pick has already swapped the panel, so opening the sheet again would show the panel that just went in, as if nothing happened. */
  test('opens no sheet once a row is picked', () => {
    const picking = reduce(opened(), { type: 'pick', at: { cell: 2, swap: true } });

    const result = reduce(picking, { type: 'pick', at: null });

    expect(result.swapBack).toBeNull();
  });
});

describe('Look first', () => {
  /** The frame opens on Look too, so a start state on Build would draw Build first and push a page no tap asked for. */
  test('opens on Look', () => {
    const result = opened().page;

    expect(result).toBe('look');
  });

  /** Undo stays on the wearer's tab, as Gridlock's does, so a layout undone from Build shows on the Build watch rather than jumping pages. */
  test('stays on Build for an undo of a layout change made on Look', () => {
    const moved = reduce(opened(), { type: 'change', change: { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL } });
    const onBuild = reduce(moved, { type: 'page', page: null });

    const result = reduce(onBuild, { type: 'undo' }).page;

    expect(result).toBeNull();
  });
});
