/**
 * Specs for the packed frame tables.
 *
 * The watch draws every frame from resources/data/frames.g.bin, which npm run gen:frames packs from
 * the C tables beside this file. Both are committed, so nothing but this check notices a table edited
 * without packing it again. It builds the packer with the computer's C compiler, as gen:frames does.
 */
import fs from 'node:fs';
import { describe, expect, test } from 'vitest';
import { FRAMES_RESOURCE, packFrames } from '../../tools/frame-render/pack-frames.ts';

describe('frames.g.bin', () => {
  /** A table edited without gen:frames would ship a watch still drawing the frame from before the edit. */
  test('matches a fresh pack of the tables', () => {
    const committed = fs.readFileSync(FRAMES_RESOURCE);

    const result = packFrames();

    expect(result.equals(committed)).toBe(true);
  });
});
