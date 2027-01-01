/**
 * Specs that draw every frame layout and compare it with its saved picture.
 *
 * A slip in the rasterizer or a table still builds and still packs, and only shows as a notched elbow or
 * a bar out of line on the watch. The frames are drawn here with the watch's own code, so the saved
 * pictures notice it. A change that is meant to move something needs npm run gen:frame-pictures, and a
 * look at what came out.
 */
import path from 'node:path';
import { describe, expect, test } from 'vitest';
import { drawPictures, PICTURE_SETS, readPictures, writePictures } from './frame-pictures.ts';

/** Where the frames that stopped matching are left to look at, which git ignores. */
const CHANGED = path.resolve(import.meta.dirname, '../../.tmp/frame-pictures');

describe('frame pictures', () => {
  /** A shape drawn wrong, or a layout added with no picture kept of it, would reach the watch unseen. */
  test.each(PICTURE_SETS)(
    'every frame matches its picture in $folder',
    { timeout: 60_000 },
    async ({ folder, round }) => {
      const saved = await readPictures(folder);

      const result = drawPictures(round);

      const changed = new Map([...result].filter(([name, picture]) => !saved.get(name)?.pixels.equals(picture.pixels)));
      const left = path.join(CHANGED, path.basename(folder));

      await writePictures(left, changed);
      expect([...changed.keys()], `drawn differently, and left in ${left}`).toEqual([]);
      expect([...saved.keys()].sort()).toEqual([...result.keys()].sort());
    }
  );
});
