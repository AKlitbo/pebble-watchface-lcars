/**
 * Specs for LCARS's bar along the foot with the Plugins tab.
 *
 * The plugin editor holds a draft outside the history, so a tab tap that left it open under another page, or
 * that opened Plugins on top of an editor started from Build, would strand the draft. Worth pinning are the
 * actions a tab tap sends with the editor open, and the count the Plugins tab wears.
 */

import { describe, expect, test } from 'vitest';
import { convert } from '../model/convert';
import { loadExport } from '../testing/fixtures';
import { tabActions, waitingPicks } from './tabs';

describe('a tab tap', () => {
  /** The editor from Build closes back to Build, so Plugins has to open after it or the tap lands on Build. */
  test('closes an editor opened from Build and then opens Plugins', () => {
    const result = tabActions({ page: 'plugins', editing: 'p1', editFrom: 'builder', sheet: null }, 'plugins');

    expect(result).toEqual([
      { type: 'edit', id: null },
      { type: 'page', page: 'plugins' },
    ]);
  });

  /** A tap on the tab already showing would close and reopen its page, losing where the wearer scrolled to. */
  test('does nothing on the tab already showing', () => {
    const result = tabActions({ page: 'look', editing: null, editFrom: 'area', sheet: null }, 'look');

    expect(result).toEqual([]);
  });
});

describe('the Plugins tab\'s count', () => {
  /** A setup with no open cell cannot take a complication, so counting one would ask for what the page refuses. */
  test('counts no complication on a setup with no open cell', () => {
    const face = convert(loadExport('synthetic-fresh-install')).face;
    const catalogue = { plugins: [], copy: {}, complications: [{ number: 1, label: 'Complication 1', value: 'Weather: Temperature', reading: '21 C' }] };

    const result = waitingPicks(face, 0, catalogue);

    expect(result).toEqual([]);
  });
});
