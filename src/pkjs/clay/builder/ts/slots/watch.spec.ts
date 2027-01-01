/**
 * Specs for the heart rate and HRV panels on a watch with no heart rate sensor.
 *
 * The watch and the settings page each swap these panels on their own, so the two lists have to agree
 * or the builder shows one face and the wrist another. A stand-in of another shape would also knock
 * out the panels around it. Both fail quietly.
 */

import { readFileSync } from 'node:fs';
import { describe, test, expect } from 'vitest';
import { ID_HEART, shapeOf } from './geometry';
import { hasHeartSensor, needsHeartSensor, standInFor } from './watch';

/** The swaps in ops_on_this_watch, as the numbers the enum in ops.h gives them. */
function watchSwaps(): Array<[number, number]> {
  const header = readFileSync(new URL('../../../../../c/ops/ops.h', import.meta.url), 'utf8');
  const source = readFileSync(new URL('../../../../../c/ops/ops.c', import.meta.url), 'utf8');
  const body = header.slice(header.indexOf('typedef enum'), header.indexOf('OPS_COUNT'));
  const ids = (body.match(/^\s*OPS_[A-Z0-9_]+,/gm) || []).map((line) => line.trim().replace(',', ''));

  return Array.from(source.matchAll(/case (OPS_[A-Z_]+): return (OPS_[A-Z_]+);/g))
    .map((match) => [ids.indexOf(match[1]), ids.indexOf(match[2])]);
}

describe('standInFor', () => {
  /** A swap made on one side only would have the builder show steps while the wrist shows dashes. */
  test('makes the same swaps as the watch', () => {
    const swaps = watchSwaps();

    const result = swaps.map((pair) => standInFor(pair[0]));

    expect(swaps).toHaveLength(16);
    expect(result).toEqual(swaps.map((pair) => pair[1]));
  });

  /** A stand-in wider or taller than the panel it replaces would cover the wearer's other panels. */
  test('keeps every panel its shape', () => {
    const heart = [0, 30, 32, 69, 71, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107];

    const result = heart.map(standInFor).map(shapeOf);

    expect(result).toEqual(heart.map(shapeOf));
  });

  /** The wearer's other panels are theirs, so only the heart rate ones may move. */
  test('leaves the other panels alone', () => {
    const result = [23, 20, 0, 1, 9, 10].map(standInFor);

    expect(result).toEqual([23, 20, 13, 1, 9, 10]);
  });
});

describe('needsHeartSensor', () => {
  /** Heart rate is catalogue id 0, so a falsy check would leave it in the round watch's palette. */
  test('counts the single heart rate panel', () => {
    const result = needsHeartSensor(ID_HEART);

    expect(result).toBe(true);
  });
});

describe('hasHeartSensor', () => {
  /** A page opened with no watch details must not strip the heart rate panels off a Pebble Time 2. */
  test.each([['emery', true], ['', true], ['gabbro', false]])('answers for %s', (platform, expected) => {
    const result = hasHeartSensor(platform);

    expect(result).toBe(expected);
  });
});
