/**
 * Specs for LCARS's probe palettes and what is written from them.
 *
 * Every mask is shot under the committed palettes, so the dev build's header and the mask walks have to be
 * made from what is committed, or a shoot paints probes the decoder does not expect. What is worth pinning
 * past that is that the palettes still tell every formula apart, that no probe colour sits on a colour already
 * on screen under it, and that the walks stay inside the steps a dev build's heap holds.
 */
import fs from 'node:fs';
import { describe, expect, test } from 'vitest';
import { collisions } from '../../paf/plugins/thumbnails/masks/probes.ts';
import { DEV_CONFIG, withWalks } from './generate-masks.ts';
import { MOST_STEPS, walks } from './plan.ts';
import { LCARS_PROBES, PROBES_H, PROBE_SHAPE, readPalettes, renderHeader } from './probes.ts';

describe('stale check', () => {
  /** A search without gen:masks would leave the dev build painting the probes the masks were not decoded under. */
  test('mask_probes.g.h is not stale', () => {
    const result = renderHeader(readPalettes());

    expect(result).toBe(fs.readFileSync(PROBES_H, 'utf8'));
  });

  /** A panel added to the catalogue without gen:masks would never be shot, and keep no mask. */
  test('the mask walks in paf.dev.config.json are not stale', async () => {
    const text = fs.readFileSync(DEV_CONFIG, 'utf8');

    const result = await withWalks(text);

    expect(result).toBe(text);
  });
});

describe('palettes', () => {
  /** Two formulas sharing a run of colours decode as one, so a pixel would paint as the wrong one. */
  test('tell every formula apart', () => {
    const result = collisions(LCARS_PROBES, readPalettes());

    expect(result).toEqual([]);
  });

  /**
   * A probe colour that is also a frame colour under that probe, or black, white, or a grey the C draws, reads
   * the same as the frame or that colour wherever the watch draws it there, which leaves the picture plain.
   */
  test('keep every probe colour off what is already on screen', () => {
    const result = readPalettes().flatMap((palette, probe) => palette.filter((colour) => PROBE_SHAPE.ground(probe).includes(colour)));

    expect(result).toEqual([]);
  });
});

describe('walks', () => {
  /** The dev build keeps every step in a table on the heap, and a walk past it fails to start on the watch. */
  test.each(['emery', 'gabbro'] as const)('every %s walk stays inside the steps a dev build holds', (watch) => {
    const result = walks(watch).map((walk) => walk.screens.length);

    expect(Math.max(...result)).toBeLessThanOrEqual(MOST_STEPS);
  });
});
