/**
 * Specs for the packed ring letters.
 *
 * A round watch draws the words on its ring from resources/data/ring-letters.g.bin, which npm run
 * gen:ring-letters packs from the font. Both are committed, so nothing but this check notices a font or
 * a layout of the file changed without packing it again.
 */
import fs from 'node:fs';
import { describe, expect, test } from 'vitest';
import { RING_LETTERS_RESOURCE, packRingLetters } from './pack-ring-letters.ts';

describe('ring-letters.g.bin', () => {
  /** A new Antonio without gen:ring-letters would leave the ring's words in the old letters. */
  test('matches a fresh pack of the font', () => {
    const committed = fs.readFileSync(RING_LETTERS_RESOURCE);

    const result = packRingLetters();

    expect(result.equals(committed)).toBe(true);
  });
});
