/**
 * Specs for LCARS's page state with the plugin pages' half in it.
 *
 * The plugin editor and the picker each hold a cell of the open setup, and the editor works on the open
 * setup, so worth pinning are the moves that would leave either pointing at the wrong setup.
 */

import { describe, expect, test } from 'vitest';
import { convert } from './model/convert';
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
