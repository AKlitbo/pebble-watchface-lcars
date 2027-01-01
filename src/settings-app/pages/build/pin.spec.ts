/**
 * Specs for the watch pin.
 *
 * Pinned, the watch rides under the top bar and everything under it scrolls in the room left. The pin rides a
 * key of its own in the saved settings, so worth pinning is that the wearer's pin comes back after a save.
 */

import { describe, test, expect } from 'vitest';
import { convert } from '../../services/convert';
import { writeFace } from '../../services/write';
import { withPin } from './pin';

describe('the watch pin', () => {
  /** A pin the save forgot would let the watch scroll away the next time the page opens. */
  test('keeps the pin through a save', () => {
    const face = withPin(true)(convert({}).face);
    const values = writeFace(face) || {};

    const result = convert(values).face.pin;

    expect(result).toBe(true);
  });
});
