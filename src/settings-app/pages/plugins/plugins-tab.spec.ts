/**
 * Specs for the count on LCARS's Plugins tab.
 *
 * The settings plugin counts the picked complications a setup lacks from LCARS's ports. Worth pinning is that
 * LCARS's answers for the open setup's free cells and its panels give the count the page can act on, since a
 * count on a full setup asks for what the page refuses.
 */

import { describe, expect, test } from 'vitest';
import { waitingPicks } from '../../../../paf/plugins/settings/app/plugins/tabs';
import { applyChange } from '../../services/apply';
import { convert } from '../../services/convert';
import { SLOT_RT } from '../../models/geometry';
import { loadExport } from '../../testing/fixtures';
import { lcarsPorts } from './plugin-ports';

/** One complication picked in the Pebble app. */
const CATALOGUE = { plugins: [], copy: {}, complications: [{ number: 1, label: 'Complication 1', value: 'Weather: Temperature', reading: '21 C' }] };

describe('the Plugins tab\'s count', () => {
  /** A setup with no open cell cannot take a complication, so counting one would ask for what the page refuses. */
  test('counts no complication on a setup with no open cell', () => {
    const face = convert(loadExport('synthetic-fresh-install')).face;

    const result = waitingPicks(lcarsPorts('emery'), face, 0, CATALOGUE);

    expect(result).toEqual([]);
  });

  /** A setup with a cell free counts a picked complication it lacks, which also opens the palette on Complications. */
  test('counts a picked complication the setup lacks once a cell is free', () => {
    const fresh = convert(loadExport('synthetic-fresh-install')).face;
    const face = applyChange(fresh, { type: 'clear', setup: 0, cell: SLOT_RT }).face;

    const result = waitingPicks(lcarsPorts('emery'), face, 0, CATALOGUE);

    expect(result).toEqual([1]);
  });
});
