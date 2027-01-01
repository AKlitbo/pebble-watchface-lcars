/**
 * Specs for reading the look's keys in every form the phone keeps them.
 *
 * The Clay page keeps a select as text and a switch as a boolean, the watch's echo can seed a number,
 * and an older save can still be wrapped as `{ value }`. A form read wrong reads as unset, and the
 * first save then writes the default over the wearer's choice.
 */

import { describe, test, expect } from 'vitest';
import { readChoice, readSwitch, readText, unwrap } from './values';

describe('unwrap', () => {
  /** Clay's wrapped form has to give up its value, or every wrapped select reads as unset. */
  test('takes the value out of the { value } form', () => {
    const result = unwrap({ value: '12' });

    expect(result).toBe('12');
  });
});

describe('readChoice', () => {
  /** A select saved as text and one seeded as a number are the same choice. */
  test.each([['3', 3], [3, 3], [{ value: '3' }, 3], [' 3 ', 3]])('reads %j as %d', (saved, expected) => {
    const values = { APPEARANCE_THEME: saved };

    const result = readChoice(values, 'APPEARANCE_THEME', 15, 0);

    expect(result).toBe(expected);
  });

  /** The watch puts a choice it cannot take back on its default, so the page must show that default too. */
  test.each([['15'], ['-1'], ['abc'], [''], [true], [2.5]])('reads %j as the default', (saved) => {
    const values = { APPEARANCE_THEME: saved };

    const result = readChoice(values, 'APPEARANCE_THEME', 15, 0);

    expect(result).toBe(0);
  });

  /** The heart rate panel is id 0, so a 0 must read as 0 rather than as missing. */
  test('reads a 0 as a real choice', () => {
    const values = { APPEARANCE_SLOT_RIGHT_TOP: '0' };

    const result = readChoice(values, 'APPEARANCE_SLOT_RIGHT_TOP', 108, 1);

    expect(result).toBe(0);
  });
});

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

describe('readText', () => {
  /** An empty list is the wearer's own, so it stays empty rather than taking the default back. */
  test('keeps an empty text as it is', () => {
    const values = { APPEARANCE_SLOTS_TRANSPORTER: '' };

    const result = readText(values, 'APPEARANCE_SLOTS_TRANSPORTER', '23,20,0,1,52,20,20,20');

    expect(result).toBe('');
  });
});
