/**
 * Specs for the packed frame tables.
 *
 * The watch draws every frame from resources/data/frames.g.bin, or frames-round.g.bin on a round
 * one, which npm run gen:frames packs from
 * the C tables beside this file. Both are committed, so nothing but this check notices a table edited
 * without packing it again. It builds the packer with the computer's C compiler, as gen:frames does, and the
 * packer draws every look first, so a frame the watch can't draw fails here too.
 */
import fs from 'node:fs';
import { describe, expect, test } from 'vitest';
import { FRAME_PACKS, packFrames } from '../../tools/frame-render/pack-frames.ts';

/** Long enough for a slow machine to compile the tables and draw every look, which takes a few seconds. */
const PACK_TIMEOUT_MS = 30000;

describe('packed frames', () => {
  /** A table edited without gen:frames would ship a watch still drawing the frame from before the edit. */
  test.each(FRAME_PACKS)('a fresh pack of the tables matches $resource', ({ resource, round }) => {
    const committed = fs.readFileSync(resource);

    const result = packFrames(round);

    expect(result.equals(committed)).toBe(true);
  }, PACK_TIMEOUT_MS);
});
