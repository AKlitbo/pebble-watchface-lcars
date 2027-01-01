// @vitest-environment jsdom
/**
 * Specs for a Plugin panel's Klingon and Romulan header under Bar Labels.
 *
 * The watch flips a Klingon or Romulan header with Bar Labels on the right, as mirrored_x in widgets.c does, and
 * a built-in panel's picture beside it comes from a mask shot that way. A Plugin panel's header is drawn by the
 * page, so worth pinning is that its rule, and Romulan's tile, flip the same way, or the two panels on one setup
 * point opposite ways.
 */

import { h, render } from 'preact';
import { describe, expect, test } from 'vitest';
import type { PanelView } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import { LAYOUT_KLINGON_TACTICAL, LAYOUT_ROMULAN_TACTICAL } from '../model/geometry';
import { themeBox } from './panel-colours';
import { PanelPreview } from './panel-preview';

const VIEW: PanelView = { header: 'ATMOS', fields: [{ label: 'Humidity', value: '41', bar: null, note: [] }], named: 'ATMOS' };
const FIT = { width: 69, height: 30, bar: 69, reach: 69, onFrame: false };

/** Each rect the header draws in its top rows, as its left edge, its row, and its width. */
function headerRects(culture: 'klingon' | 'romulan', layout: number, labelsRight: boolean): string[] {
  const host = document.createElement('div');
  const box = themeBox(0, layout);

  render(h(PanelPreview, { view: VIEW, shape: 'single', rows: false, box, culture, room: 1, word: 'ATMOS', missing: false, labelsRight, round: false, icon: false, fit: FIT }), host);

  return [...host.querySelectorAll('rect')]
    .filter((rect) => Number(rect.getAttribute('y')) < 9 && rect.closest('g')?.getAttribute('fill') !== '#000000')
    .map((rect) => `${rect.getAttribute('x')},${rect.getAttribute('y')},${rect.getAttribute('width')}`);
}

/** Flips a rect across the bar, as the watch's mirrored_x does. */
function flipped(rect: string): string {
  const [x, y, w] = rect.split(',').map(Number);

  return `${FIT.bar - x - w},${y},${w}`;
}

describe('a Plugin panel\'s culture header', () => {
  /** A Klingon rule left where it was while the built-in panels beside it flip would point the two panels opposite ways. */
  test.each([
    ['klingon', LAYOUT_KLINGON_TACTICAL],
    ['romulan', LAYOUT_ROMULAN_TACTICAL],
  ] as const)('flips its %s header across the bar with the labels on the right', (culture, layout) => {
    const left = headerRects(culture, layout, false);

    const result = headerRects(culture, layout, true);

    expect(result.sort()).toEqual(left.map(flipped).sort());
  });
});
