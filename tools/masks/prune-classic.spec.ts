/**
 * Specs for the Classic shots kept beside the masks.
 *
 * The page shows a Classic shot only for a plain picture, one whose mask would not decode. A shot kept for a
 * picture with a mask rides in the phone code for nothing, and a plain picture with no shot leaves a hole in
 * the Build watch, so both are pinned against masks.json.
 */
import fs from 'node:fs';
import path from 'node:path';
import { describe, expect, test } from 'vitest';
import type { Watch } from '../../src/settings/data/types.ts';
import { masksDir } from './frame-layers.ts';
import { unshownShots } from './prune-classic.ts';

describe.each(['emery', 'gabbro'] as Watch[])('%s', (watch) => {
  /** A masks tool run without masks:prune would carry every Classic shot in the phone code. */
  test('keeps no Classic shot the page never shows', () => {
    const result = unshownShots(watch);

    expect(result).toEqual([]);
  });

  /** A plain picture whose shot went missing would show its tint and emoji on the Build watch. */
  test('keeps a Classic shot for every plain picture', () => {
    const dir = masksDir(watch);
    const plain: string[] = JSON.parse(fs.readFileSync(path.join(dir, 'masks.json'), 'utf8')).plain;

    const result = plain.filter((file) => !fs.existsSync(path.join(dir, 'classic', file)));

    expect(result).toEqual([]);
  });
});
