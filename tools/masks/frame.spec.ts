/**
 * Specs for the frame under the masks: the frame layers, and each watch mask painted over them in every theme.
 *
 * The frame under a mask never comes from the emulator. It comes from the watch's own frame drawing, run on
 * the computer, which is a second witness to the shots. So the frame layers are made again and compared,
 * which stops a frame table edit reaching the watch while the page paints the frame from before it. Then every
 * watch mask is painted over the committed layers in all fifteen themes, the Klingon and Romulan ones with
 * their mesh and without it, and every pixel whose formula reads the frame has to come out as it does over a
 * fresh drawing of that frame in that theme. The masks are only checked against six themes' shots when they are decoded, so this is what
 * covers the frame in the other nine.
 *
 * Orbit's hour block on a Klingon or Romulan layout takes a colour of its own from the theme, which has to stand
 * out from the hour ring the frame draws round it, so that is checked against the round frame layers too.
 *
 * The frame layers build the frame tables with the computer's C compiler, so these run on Linux and in CI, as
 * the frame specs do.
 */
import fs from 'node:fs';
import path from 'node:path';
import { beforeAll, describe, expect, test } from 'vitest';
import { paintMask } from '../../paf/plugins/thumbnails/masks/paint.ts';
import type { Mask } from '../../paf/plugins/thumbnails/masks/scheme.ts';
import type { Watch } from '../../src/settings-app/models/settings-data.models.ts';
import { FRAME_THEMES, drawFrames, frameIndexText, framePixels, joinLayers, layerPng, masksDir, readIndexedPng, type DrawnFrame, type FrameLayers } from './frame-layers.ts';
import { LCARS_FORMULAS, parseFormula, readsFrame, themeLook } from './formulas.ts';
import { LABELS_RIGHT } from './layouts.ts';
import type { Style } from './plan.ts';

/** Long enough for a slow machine to compile the frame tables and draw every frame, which takes a few seconds. */
const BUILD_TIMEOUT_MS = 120000;

const WATCHES: Watch[] = ['emery', 'gabbro'];

/** masks.json as the masks tool writes it. */
type MaskIndex = { formulas: string[]; files: Record<string, number[]>; plain: string[] };

describe.each(WATCHES)('%s', (watch) => {
  let frames: DrawnFrame[];
  let layers: FrameLayers;

  beforeAll(() => {
    frames = drawFrames(watch);
    layers = joinLayers(frames);
  }, BUILD_TIMEOUT_MS);

  /** A frame table edit without gen:masks would leave the page painting the frame from before it. */
  test('frames.json is not stale', async () => {
    const result = await frameIndexText(layers.index);

    expect(result).toBe(fs.readFileSync(path.join(masksDir(watch), 'frames.json'), 'utf8'));
  });

  /** A frame layer that drifted from its table would paint the frame wrong under every mask on it. */
  test('every frame layer is not stale', () => {
    const stale = layers.layers.filter((layer) => {
      const file = path.join(masksDir(watch), 'frames', layer.file);

      return !fs.existsSync(file) || !fs.readFileSync(file).equals(layerPng(layer));
    });

    expect(stale.map((layer) => layer.file)).toEqual([]);
  });

  /**
   * The masks tool lists a picture it could not decode as plain and carries on, and the page has no stand in for
   * one, so a shoot that leaves any shows a hole on the Build watch until it is shot again.
   */
  test('every picture the shoot took decodes', () => {
    const index: MaskIndex = JSON.parse(fs.readFileSync(path.join(masksDir(watch), 'masks.json'), 'utf8'));

    const result = index.plain;

    expect(result).toEqual([]);
  });

  /**
   * The second witness. Painted over the committed frame layers in a theme no shot was taken in, a layer or a
   * colour list that paints that theme wrong shows as a pixel that reads the frame, plain, blended, or dimmed,
   * coming out other than it does over a fresh drawing of the frame.
   */
  test('every watch mask paints the frame in all fifteen themes', () => {
    const index: MaskIndex = JSON.parse(fs.readFileSync(path.join(masksDir(watch), 'masks.json'), 'utf8'));
    const byName = new Map(frames.map((frame) => [frame.name, frame]));
    const wrong: string[] = [];
    const watchMasks = Object.entries(index.files).filter(([file]) => file.startsWith('watch/'));

    for (const [file, at] of watchMasks) {
      // a mask shot with the labels on the right paints over the same frame as the one shot with them on the left
      const shot = path.basename(file, '.png');
      const name = shot.endsWith(LABELS_RIGHT) ? shot.slice(0, -LABELS_RIGHT.length) : shot;
      const style = name.split('-')[0] as Style;
      const mask: Mask = { ...readIndexedPng(path.join(masksDir(watch), file)), formulas: at.map((formula) => index.formulas[formula]) };
      const readers = new Set(mask.formulas.flatMap((text, place) => (readsFrame(parseFormula(text)) ? [place] : [])));

      if (!readers.has(mask.formulas.indexOf('F'))) {
        wrong.push(`${file} names no pixel the frame`);
      }

      for (const frameName of [name, name + '-no-mesh'].filter((each) => layers.index[each])) {
        const drawn = byName.get(frameName) as DrawnFrame;

        for (let theme = 0; theme < FRAME_THEMES; theme++) {
          // painted over the committed layers, the way the page paints it, and over a fresh drawing
          const look = themeLook(theme, style);
          const painted = paintMask(LCARS_FORMULAS, mask, { ...look, frame: framePixels(watch, frameName, theme).pixels });
          const witness = paintMask(LCARS_FORMULAS, mask, { ...look, frame: drawn.pixels[theme] });
          const off = mask.indices.reduce((count, formula, pixel) => count + (readers.has(formula) && painted.rgb[pixel] !== witness.rgb[pixel] ? 1 : 0), 0);

          if (off > 0) {
            wrong.push(`${frameName} in theme ${theme}: ${off} pixels that read the frame`);
          }
        }
      }
    }

    expect(watchMasks.length).toBeGreaterThan(0);
    expect(wrong).toEqual([]);
  });
});

/**
 * A point on Orbit's hour ring under the first hour cell. The ring runs from 89 to 100 out from the middle, and
 * this sits a little inside its middle, since Klingon's straight sided ring comes in between its corners.
 */
const HOUR_RING = { radius: 92, degrees: 15 };

describe('the Orbit hour block', () => {
  /**
   * The hour block sits inside the hour ring, and some themes draw the ring in the word colour. The block
   * there takes the clock's colour, or it would melt into the ring. A colour worked out from the frame as the
   * watch draws has no role a mask can name, which left both Orbits without masks, so the theme table names
   * it. This keeps the table agreeing with the frame in every theme on both cultures.
   */
  test.each(['klingon', 'romulan'] as Style[])('%s Orbit gives the hour block the clock colour only where the ring is the word colour', (style) => {
    const middle = (260 - 1) / 2;
    const angle = (HOUR_RING.degrees * Math.PI) / 180;
    const x = Math.round(middle + Math.sin(angle) * HOUR_RING.radius);
    const y = Math.round(middle - Math.cos(angle) * HOUR_RING.radius);

    const result = Array.from({ length: FRAME_THEMES }, (_unused, theme) => {
      const { culture } = themeLook(theme, style);
      const ring = framePixels('gabbro', style + '-orbit', theme).pixels[y * 260 + x];

      return culture.hour === (ring === culture.word ? culture.clock : culture.word);
    });

    expect(result).toEqual(Array(FRAME_THEMES).fill(true));
  });
});
