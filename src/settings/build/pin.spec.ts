/**
 * Specs for the watch pin.
 *
 * Pinned, the watch rides under the top bar and everything under it scrolls in the room left. A watch pinned
 * at its full size leaves a phone almost no room, so nothing under it can be reached. Worth pinning are the
 * rules that keep the room: the watch starts unpinned, a wide screen never pins, a pinned watch draws smaller,
 * and the wearer's pin comes back after a save.
 */

import { describe, test, expect } from 'vitest';
import { convert } from '../model/convert';
import { writeFace } from '../model/write';
import { screenOf } from './cells';
import { pinnedNow, watchWidth, withPin } from './pin';

describe('the watch pin', () => {
  /** A watch that started pinned filled a phone's screen above the tab bar, and nothing under it could be reached. */
  test('starts unpinned on a phone that never saved one', () => {
    const face = convert({}).face;

    const result = pinnedNow(face.pin, false);

    expect(result).toBe(false);
  });

  /** Wide, the watch already sits beside the page, so a pinned one would only ride over the page's top. */
  test('never pins on a wide screen', () => {
    const result = pinnedNow(true, true);

    expect(result).toBe(false);
  });

  /** A pinned watch at its unpinned size leaves the palette under it too little room to scroll. */
  test('draws the pinned watch smaller on both watches', () => {
    const result = [watchWidth(screenOf('emery'), false), watchWidth(screenOf('emery'), true), watchWidth(screenOf('gabbro'), false), watchWidth(screenOf('gabbro'), true)];

    expect(result).toEqual([300, 220, 325, 273]);
  });

  /** A pin the save forgot would let the watch scroll away the next time the page opens. */
  test('keeps the pin through a save', () => {
    const face = withPin(true)(convert({}).face);
    const values = writeFace(face) || {};

    const result = convert(values).face.pin;

    expect(result).toBe(true);
  });
});
