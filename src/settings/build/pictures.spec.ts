/**
 * Specs for the pictures the Build page asks for until the masks land.
 *
 * A name that misses its file leaves a hole in the watch, so what is pinned is where the names part from the
 * plain rule: the clock and the date have no Klingon or Romulan shots, a square watch draws Orbit as
 * Stardate, and a mirrored frame is the plain preview turned over.
 */

import { describe, expect, test } from 'vitest';
import { ID_CLOCK, ID_HUMIDITY, LAYOUT_KLINGON_TACTICAL, LAYOUT_ORBIT, LAYOUT_STARDATE } from '../model/geometry';
import type { Look } from '../model/look';
import { SHOT_PICTURES } from './pictures';

/** A look on a layout in Classic. */
function lookOn(layout: number, mirrored = false): Look {
  return { layout, mirrored, theme: 0, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [] };
}

describe('SHOT_PICTURES', () => {
  /** A Klingon layout draws its panels in Klingon shapes, so their shots come from the Klingon set. */
  test('takes a panel on a Klingon layout from the Klingon shots', () => {
    const result = SHOT_PICTURES.panel(ID_HUMIDITY, lookOn(LAYOUT_KLINGON_TACTICAL), 'emery');

    expect(result).toEqual({ name: 'thumbs-klingon/humidity-slot.png' });
  });

  /** Every frame draws the clock alike, so the culture sets hold no clock shot and it comes from Starfleet's. */
  test('takes the clock on a Klingon layout from the Starfleet shots', () => {
    const result = SHOT_PICTURES.panel(ID_CLOCK, lookOn(LAYOUT_KLINGON_TACTICAL), 'emery');

    expect(result).toEqual({ name: 'thumbs/clock-full.png' });
  });

  /** A square watch draws a setup on Orbit as Stardate, so its frame is Stardate's. */
  test('frames an Orbit setup as Stardate on a square watch', () => {
    const result = SHOT_PICTURES.frame(lookOn(LAYOUT_ORBIT), 'emery');

    expect(result.name).toBe('previews-emery-stardate/classic.png');
  });

  /** There is no shot of a mirrored frame, so the plain one is drawn turned over. */
  test('turns the plain frame over for a mirrored look', () => {
    const result = SHOT_PICTURES.frame(lookOn(LAYOUT_STARDATE, true), 'emery');

    expect(result).toEqual({ name: 'previews-emery-stardate/classic.png', flip: true });
  });
});
