/**
 * Specs for reading the look's switches in every form the phone keeps them.
 *
 * The Clay page keeps a switch as a boolean, the watch's echo can seed a number, and an older save can still
 * be wrapped as `{ value }`. A form read wrong reads as unset, and the first save then writes the default
 * over the wearer's choice.
 */

import { describe, test, expect } from 'vitest';
import { readSwitch } from './values';

describe('readSwitch', () => {
  /** A switch can be kept as a boolean, its text, or the 1 the watch echoes, and all of them are on. */
  test.each([[true, true], ['true', true], [1, true], ['1', true], [false, false], ['false', false], [0, false], [{ value: true }, true]])('reads %j as %s', (saved, expected) => {
    const values = { APPEARANCE_MIRROR_TACTICAL: saved };

    const result = readSwitch(values, 'APPEARANCE_MIRROR_TACTICAL', false);

    expect(result).toBe(expected);
  });

  /** A switch never saved keeps the watch's default rather than being read as off. */
  test('reads a switch never saved as its default', () => {
    const values = {};

    const result = readSwitch(values, 'APPEARANCE_CLOCK_MESH', true);

    expect(result).toBe(true);
  });
});
