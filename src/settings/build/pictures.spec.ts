/**
 * Specs for the Build page's pictures, which paint from the masks.
 *
 * A name that misses its file leaves a hole in the watch, and a frame read from the wrong spot paints the wrong
 * colours round a panel. What is pinned is where the pictures part from the plain rule. A mirrored frame has a
 * mask and a layer of its own rather than the plain one turned over, the clock mesh off has its own layer, and
 * a square watch draws Orbit as Stardate. Gabbro paints its own panel masks, placed and on their own, over its
 * own frame, a picture with no mask shows its Classic shot, and a watch mask that will not load gives way to the
 * theme preview. A Starfleet look with Bar Labels set to Right paints from the masks shot that way, where the
 * shoot took one. Then the painting: a placed panel reaches a pixel past each side of its cell, reads the frame
 * where it sits, and leaves the frame showing past its foot, and a tile is cut from a pixel in at the spot it
 * was shot. Last, turning Clock Mesh over changes only the mesh, so every box a panel can cover paints the same
 * with it on and off.
 */

import path from 'node:path';
import { describe, expect, test } from 'vitest';
import { readIndexedPng } from '../../../tools/masks/frame-layers.ts';
import { THEME_COUNT } from '../model/codec';
import {
  ID_FULL_HEART,
  ID_HEART,
  ID_HUMIDITY,
  ID_TALL_HEART,
  ID_WIDE_STEPS,
  LAYOUT_KLINGON_ENGINEERING,
  LAYOUT_KLINGON_STARDATE,
  LAYOUT_KLINGON_TACTICAL,
  LAYOUT_KLINGON_TRANSPORTER,
  LAYOUT_ORBIT,
  LAYOUT_ROMULAN_ENGINEERING,
  LAYOUT_ROMULAN_STARDATE,
  LAYOUT_ROMULAN_TRANSPORTER,
  LAYOUT_STARDATE,
  LAYOUT_TACTICAL,
  cellCount,
  cellsFor,
  gridFor,
  panelsOf,
} from '../model/geometry';
import type { Look } from '../model/look';
import { drawsMirrored } from '../model/look';
import { cellBoxes, pieceBox } from './cells';
import type { Box } from './cells';
import { frameLayerOf, maskIn, maskLook, paintPlaced, paintTile, paintUnder } from './masks';
import { MASK_PICTURES, frameName } from './pictures';

/** A look on a layout in a theme. */
function lookOn(layout: number, mirrored = false, theme = 0): Look {
  return { layout, mirrored, theme, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [] };
}

/** A look on a layout with Bar Labels set to Right. */
function rightOn(layout: number): Look {
  return { ...lookOn(layout), labels: 1 };
}

/** An indexed picture of one index everywhere but where it is told. */
function picture(width: number, height: number, fill: number, at: Record<number, number> = {}) {
  const indices = new Uint8Array(width * height).fill(fill);

  Object.entries(at).forEach(([pixel, index]) => {
    indices[Number(pixel)] = index;
  });

  return { width, height, indices };
}

/** A painted pixel's colour as 0xRRGGBB. */
function colourAt(rgba: Uint8ClampedArray, pixel: number): number {
  return (rgba[pixel * 4] << 16) | (rgba[pixel * 4 + 1] << 8) | rgba[pixel * 4 + 2];
}

/** How a screenshot shows white and black, which the painting ends in. */
const SHOT_WHITE = 0xffffff;
const SHOT_BLACK = 0x000000;

describe('MASK_PICTURES', () => {
  /** A mirrored frame turned over would read its words backwards, so it has its own mask and layer. */
  test('paints a mirrored frame from its own mask and layer, not turned over', () => {
    const result = MASK_PICTURES.frame(lookOn(LAYOUT_KLINGON_STARDATE, true), 'emery', true);

    expect([result.name, result.paint && result.paint.frame.startsWith('masks-emery-frames/klingon-stardate-mirrored-'), result.flip]).toEqual(['masks-emery-watch/klingon-stardate-mirrored.png', true, undefined]);
  });

  /** With Clock Mesh off the watch leaves the lines behind the clock out, so the page has to as well. */
  test('takes the layer without the mesh when Clock Mesh is off', () => {
    const result = MASK_PICTURES.frame(lookOn(LAYOUT_KLINGON_STARDATE), 'emery', false);

    expect(result.paint && result.paint.frame).toMatch(/^masks-emery-frames\/klingon-stardate-no-mesh-\d+\.png$/);
  });

  /** A watch mask the phone fails to hand over would leave the watch black, so the theme preview stands in. */
  test('falls back to the theme preview while the watch mask is missing', () => {
    const result = MASK_PICTURES.frame(lookOn(LAYOUT_STARDATE, false, 1), 'emery', true);

    expect(result.fallback).toEqual({ name: 'previews-emery-stardate/lower-decks.png', flip: false });
  });

  /** A square watch draws a setup on Orbit as Stardate, so its watch is Stardate's. */
  test('paints an Orbit setup as Stardate on a square watch', () => {
    const result = MASK_PICTURES.frame(lookOn(LAYOUT_ORBIT), 'emery', true);

    expect(result.name).toBe('masks-emery-watch/starfleet-stardate.png');
  });

  /** The round watch draws some panels its own way, so emery's mask there would show the square watch's panel. */
  test('places a gabbro panel from gabbro\'s own mask over gabbro\'s frame', () => {
    const result = MASK_PICTURES.panel(ID_HUMIDITY, lookOn(LAYOUT_STARDATE), 'gabbro', { box: { x: 60, y: 157, w: 69, h: 33 }, mesh: true });

    expect([result && result.name, result && result.paint && result.paint.frame.startsWith('masks-gabbro-frames/starfleet-stardate-')]).toEqual(['masks-gabbro-panel/starfleet-humidity-slot.png', true]);
  });

  /** A gabbro tile's F has to read gabbro's Tactical, where its mask was shot, or the colours round it come out wrong. */
  test('paints a gabbro tile over gabbro\'s Tactical', () => {
    const result = MASK_PICTURES.panel(ID_HUMIDITY, lookOn(LAYOUT_KLINGON_TACTICAL), 'gabbro');

    expect([result && result.name, result && result.paint && result.paint.frame.startsWith('masks-gabbro-frames/klingon-tactical-')]).toEqual(['masks-gabbro-panel/klingon-humidity-slot.png', true]);
  });

  /** A picture whose mask would not decode has only its Classic shot, which must still show. */
  test('gives a plain picture its Classic shot', () => {
    const index = { formulas: ['F'], files: { 'panel/starfleet-heart-slot.png': [0] }, plain: ['panel/starfleet-agenda-full.png'] };

    const result = maskIn(index, 'emery', 'panel', 'starfleet-agenda-full.png');

    expect(result).toEqual({ plain: 'masks-emery-classic-panel/starfleet-agenda-full.png' });
  });

  /** The watch moves STARDATE to its bar's right end with the labels on the right, so the page's Stardate has to. */
  test('paints Starfleet\'s Stardate with the labels on the right from its own mask', () => {
    const result = MASK_PICTURES.frame(rightOn(LAYOUT_STARDATE), 'emery', true);

    expect(result.name).toBe('masks-emery-watch/starfleet-stardate-labels-right.png');
  });

  /** A Klingon empty cell's header flips with the labels on the right, so the page's frame has to come from its own mask. */
  test('paints a Klingon frame with the labels on the right from its own mask', () => {
    const result = MASK_PICTURES.frame(rightOn(LAYOUT_KLINGON_STARDATE), 'emery', true);

    expect(result.name).toBe('masks-emery-watch/klingon-stardate-labels-right.png');
  });

  /** Tactical's chrome has no bar word, so it has no picture of its own with the labels on the right and keeps its one. */
  test('keeps a frame with no bar word on its one mask with the labels on the right', () => {
    const result = MASK_PICTURES.frame(rightOn(LAYOUT_TACTICAL), 'emery', true);

    expect(result.name).toBe('masks-emery-watch/starfleet-tactical.png');
  });

  /** A built-in panel's word has to move right with a Plugin panel's beside it, or the page shows them at two ends. */
  test.each(['emery', 'gabbro'])('places a Starfleet panel on %s from its mask with the labels on the right', (platform) => {
    const result = MASK_PICTURES.panel(ID_HUMIDITY, rightOn(LAYOUT_TACTICAL), platform, { box: { x: 52, y: 4, w: 69, h: 31 }, mesh: true });

    expect(result && result.name).toBe(`masks-${platform}-panel/starfleet-humidity-slot-labels-right.png`);
  });

  /** The watch flips a Klingon header with the labels on the right, triangle and all, so the page's panel has to come from its own mask. */
  test.each(['emery', 'gabbro'])('places a Klingon panel on %s from its mask with the labels on the right', (platform) => {
    const result = MASK_PICTURES.panel(ID_HUMIDITY, rightOn(LAYOUT_KLINGON_TACTICAL), platform, { box: { x: 52, y: 4, w: 69, h: 31 }, mesh: true });

    expect(result && result.name).toBe(`masks-${platform}-panel/klingon-humidity-slot-labels-right.png`);
  });

  /** A cell's picture starts a pixel left of the cell and ends a pixel right of it, as the watch draws a panel. */
  test('lays a placed panel a pixel past each side of its cell', () => {
    const result = MASK_PICTURES.panel(ID_HUMIDITY, lookOn(LAYOUT_TACTICAL), 'emery', { box: { x: 52, y: 4, w: 69, h: 31 }, mesh: true });

    expect(result && result.place).toEqual({ left: -1 / 69, top: 0, width: 71 / 69, height: 1 });
  });
});

describe('paintPlaced', () => {
  // a frame of black, with index 1 white at the spot (10, 2) on a 20 by 6 screen
  const frame = picture(20, 6, 0, { [2 * 20 + 10]: 1 });
  const colours = [0x00, 0x3f];
  const look = maskLook(0, 'starfleet');

  /** The watch draws a panel from a pixel left of its column, so that column has to come from the mask. */
  test('paints the column left of the box from the mask', () => {
    const mask = picture(4, 2, 0);

    const result = paintPlaced(mask, ['#3f'], frame, colours, { x: 5, y: 0, w: 2, h: 2 }, look);

    expect(result && [result.width, colourAt(result.rgba, 0)]).toEqual([4, SHOT_WHITE]);
  });

  /** F reads the frame of the layout under the panel, at the spot the panel sits, not where it was shot. */
  test('reads F from the frame where the panel sits', () => {
    const mask = picture(3, 3, 0);

    const result = paintPlaced(mask, ['F'], frame, colours, { x: 10, y: 1, w: 1, h: 3 }, look);

    expect(result && [colourAt(result.rgba, 1 * 3 + 1), colourAt(result.rgba, 0)]).toEqual([SHOT_WHITE, SHOT_BLACK]);
  });

  /** A cell taller than the mask keeps the frame under its foot, wiping the bar an empty cell draws. */
  test('leaves the frame showing past the foot of a short mask', () => {
    const mask = picture(3, 1, 0);

    const result = paintPlaced(mask, ['#15'], frame, colours, { x: 10, y: 1, w: 1, h: 2 }, look);

    expect(result && colourAt(result.rgba, 1 * 3 + 1)).toBe(SHOT_WHITE);
  });
});

describe('paintTile', () => {
  /** A tile shows the panel's own box, so the mask's first column, a pixel left of the panel, is cut off. */
  test('cuts a tile from a pixel in', () => {
    const mask = picture(3, 1, 1, { 0: 0 });
    const frame = picture(200, 228, 0);

    const result = paintTile(mask, ['#00', '#3f'], frame, [0x00], { x: 51, y: 4 }, { w: 2, h: 1 }, maskLook(0, 'starfleet'));

    expect(result && [colourAt(result.rgba, 0), colourAt(result.rgba, 1)]).toEqual([SHOT_WHITE, SHOT_WHITE]);
  });

  /** A round tall mask is a row shorter than the tile, and a stretched picture would double one of its rows. */
  test('pads a mask shorter than its tile with black at the foot', () => {
    const mask = picture(3, 1, 1);
    const frame = picture(260, 260, 0);

    const result = paintTile(mask, ['#00', '#3f'], frame, [0x00], { x: 57, y: 31 }, { w: 2, h: 2 }, maskLook(0, 'starfleet'));

    expect(result && [result.height, colourAt(result.rgba, 0), colourAt(result.rgba, 2)]).toEqual([2, SHOT_WHITE, SHOT_BLACK]);
  });
});

/** Every box a panel of any shape covers on a look's layout, a pixel wider each side, as paintPlaced reads the frame. */
function panelBoxes(look: Look, platform: string): Box[] {
  const boxes = cellBoxes(look.layout, drawsMirrored(look), platform);
  const grid = gridFor(panelsOf(look.layout));
  const covers: Box[] = [];

  for (let start = 0; start < cellCount(grid); start++) {
    [ID_HEART, ID_TALL_HEART, ID_WIDE_STEPS, ID_FULL_HEART].forEach((id) => {
      const cells = cellsFor(id, start, grid);
      const box = cells && pieceBox(boxes, cells);

      if (box) {
        covers.push({ x: box.x - 1, y: box.y, w: box.w + 2, h: box.h });
      }
    });
  }

  return covers;
}

/** A frame layer's pixels as the page reads them, from the file its picture name stands for. */
function layerPixels(name: string) {
  const [folder, file] = name.split('/');
  const watch = folder.replace('masks-', '').replace('-frames', '');

  return readIndexedPng(path.resolve(import.meta.dirname, '../../../resources/masks', watch, 'frames', file));
}

describe('the clock mesh', () => {
  const layouts = [LAYOUT_KLINGON_STARDATE, LAYOUT_KLINGON_ENGINEERING, LAYOUT_KLINGON_TRANSPORTER, LAYOUT_ROMULAN_STARDATE, LAYOUT_ROMULAN_ENGINEERING, LAYOUT_ROMULAN_TRANSPORTER];
  const cases = ['emery', 'gabbro'].flatMap((platform) => layouts.flatMap((layout) => [false, true].map((mirrored) => ({ platform, look: lookOn(layout, mirrored) }))));

  /** A placed panel reading F from the frame with the mesh while the watch shows it without would paint the mesh's colours into the panel. */
  test.each(cases)('reads a placed panel\'s frame from the watch\'s own layer on $platform, layout $look.layout, mirrored $look.mirrored', ({ platform, look }) => {
    const box = panelBoxes(look, platform)[0];

    const result = [true, false].map((mesh) => {
      const panel = MASK_PICTURES.panel(ID_HUMIDITY, look, platform, { box, mesh });
      const watch = MASK_PICTURES.frame(look, platform, mesh);

      return Boolean(panel && panel.paint && watch.paint && panel.paint.frame === watch.paint.frame);
    });

    expect(result).toEqual([true, true]);
  });

  /**
   * Turning Clock Mesh over should take out only the mesh behind the clock. A frame without the mesh that also
   * moved a line or a colour under a cell would change the panels round the clock, since every panel paints its
   * F from the frame where it sits.
   */
  test.each(cases)('paints every panel box the same with the mesh on and off on $platform, layout $look.layout, mirrored $look.mirrored', ({ platform, look }) => {
    const covers = panelBoxes(look, platform);
    const changed: string[] = [];

    for (let theme = 0; theme < THEME_COUNT; theme++) {
      const themed = { ...look, theme };
      const [on, off] = [true, false].map((mesh) => frameLayerOf(platform, frameName(themed, platform, mesh), theme));

      if (!on || !off) {
        changed.push('theme ' + theme + ' has no layer');
        continue;
      }

      const [onPixels, offPixels] = [layerPixels(on.name), layerPixels(off.name)];

      covers.forEach((box) => {
        const [withMesh, without] = [paintUnder(onPixels, on.colours, box), paintUnder(offPixels, off.colours, box)];

        if (!withMesh || !without || withMesh.rgba.some((value, at) => value !== without.rgba[at])) {
          changed.push('theme ' + theme + ' box ' + [box.x, box.y, box.w, box.h].join(','));
        }
      });
    }

    expect(changed).toEqual([]);
  });
});
