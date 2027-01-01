/**
 * Specs for the panel values as the text the watch reads.
 *
 * The ids are catalogue numbers off the wire, and one of them is 0, so a read that treats 0 as missing
 * loses the heart rate panel. The corrections have to match the watch's, or the page shows a panel the
 * watch does not draw.
 */

import { describe, test, expect } from 'vitest';
import { formatId, parseId, sanitize } from './panels';
import {
  STARDATE_GRID,
  ID_HEART, ID_STEPS,
  ID_EMPTY, ID_SENSORS, ID_WIDE_DAYLIGHT, ID_FULL_HEART,
  ID_TALL_HEART, ID_TALL_BATTERY,
} from './geometry';

describe('parseId', () => {
  /**
   * Heart rate is catalogue id 0, so a falsy check would swap it for Empty.
   *
   * Every other id is truthy, which is what makes this the one that slips through review and
   * turns a configured heart rate panel blank on the next settings open.
   */
  test('keeps id 0 rather than reading it as nothing', () => {
    const result = parseId('0');

    expect(result).toBe(ID_HEART);
  });

  /** An ordinary id must survive the trip through the input's text. */
  test('reads a plain id', () => {
    const result = parseId('23');

    expect(result).toBe(ID_SENSORS);
  });

  /** A store the page never filled reads as empty text, and NaN would index the catalogue off its end. */
  test('falls back to empty for text that is not a number', () => {
    const result = [parseId(''), parseId('banana'), parseId(null), parseId(undefined)];

    expect(result).toEqual([ID_EMPTY, ID_EMPTY, ID_EMPTY, ID_EMPTY]);
  });

  /** A negative id is not in the catalogue, so passing it through would draw a panel from nowhere. */
  test('falls back to empty for a negative id', () => {
    const result = parseId('-1');

    expect(result).toBe(ID_EMPTY);
  });
});

describe('formatId', () => {
  /** The store text is what the next read parses, so a format the parser cannot read back loses the panel. */
  test('round trips every id back through parseId', () => {
    const ids = [ID_HEART, ID_STEPS, ID_EMPTY, ID_SENSORS];

    const result = ids.map((id) => parseId(formatId(id)));

    expect(result).toEqual(ids);
  });
});

describe('sanitize', () => {
  /** A valid arrangement must come back untouched, or every read would quietly rewrite the user's face. */
  test('leaves a placeable arrangement as it is', () => {
    const result = sanitize([ID_SENSORS, ID_EMPTY, ID_HEART, ID_STEPS], STARDATE_GRID);

    expect(result).toEqual([ID_SENSORS, ID_EMPTY, ID_HEART, ID_STEPS]);
  });

  /** A tall pick on the bottom row would run off the screen, so it is cleared rather than shown. */
  test('empties a tall pick on the bottom row', () => {
    const result = sanitize([ID_HEART, ID_SENSORS, ID_STEPS, ID_EMPTY], STARDATE_GRID);

    expect(result).toEqual([ID_HEART, ID_EMPTY, ID_STEPS, ID_EMPTY]);
  });

  /** Two blocks side by side are a real face, so neither one is cleared and their lower cells read as empty. */
  test('keeps a block in each column', () => {
    const result = sanitize([ID_TALL_HEART, ID_HEART, ID_TALL_BATTERY, ID_STEPS], STARDATE_GRID);

    expect(result).toEqual([ID_TALL_HEART, ID_EMPTY, ID_TALL_BATTERY, ID_EMPTY]);
  });

  /** The sensors block saved on the right is a real face, so it stays and the pick saved under it is cleared. */
  test('keeps a sensors block saved in the right column', () => {
    const result = sanitize([ID_HEART, ID_STEPS, ID_SENSORS, ID_HEART], STARDATE_GRID);

    expect(result).toEqual([ID_HEART, ID_STEPS, ID_SENSORS, ID_EMPTY]);
  });

  /** A pick saved in a cell a wide panel covers would draw underneath it on a face that read it, so it is cleared. */
  test('empties a pick in a cell a wide panel covers', () => {
    const result = sanitize([ID_WIDE_DAYLIGHT, ID_HEART, ID_STEPS, ID_STEPS], STARDATE_GRID);

    expect(result).toEqual([ID_WIDE_DAYLIGHT, ID_HEART, ID_EMPTY, ID_STEPS]);
  });

  /** A wide panel saved in the right column has nowhere to draw, so it is cleared rather than shown half off the screen. */
  test('empties a wide panel saved in the right column', () => {
    const result = sanitize([ID_HEART, ID_STEPS, ID_WIDE_DAYLIGHT, ID_EMPTY], STARDATE_GRID);

    expect(result).toEqual([ID_HEART, ID_STEPS, ID_EMPTY, ID_EMPTY]);
  });

  /** A full panel covers the grid, so anything saved beside it is cleared. */
  test('empties every other cell under a full panel', () => {
    const result = sanitize([ID_FULL_HEART, ID_HEART, ID_SENSORS, ID_STEPS], STARDATE_GRID);

    expect(result).toEqual([ID_FULL_HEART, ID_EMPTY, ID_EMPTY, ID_EMPTY]);
  });

  /** A short blob would leave the later slots undefined, and the builder would index a panel that is not there. */
  test('pads a short arrangement out to four', () => {
    const result = sanitize([ID_HEART], STARDATE_GRID);

    expect(result).toEqual([ID_HEART, ID_EMPTY, ID_EMPTY, ID_EMPTY]);
  });

  /** A blob from a face with more panels must be cut down, not carried into a loop that only draws four. */
  test('cuts a long arrangement down to four', () => {
    const result = sanitize([ID_HEART, ID_STEPS, ID_HEART, ID_STEPS, ID_HEART, ID_STEPS], STARDATE_GRID);

    expect(result).toEqual([ID_HEART, ID_STEPS, ID_HEART, ID_STEPS]);
  });
});
