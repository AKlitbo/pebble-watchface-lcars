/**
 * Paints the Build page's watch and panels from the masks, with no DOM, so the specs paint them as the page does.
 *
 * The watch is two layers. The frame layer is the frame the watch draws, one indexed picture an art with a
 * colour list a theme, and the watch mask names what the watch draws over it: the bars, the clock, the gauges,
 * and the LINK and QUIET blocks, with every cell empty. A panel mask names one panel in one shape and frame
 * style, shot on that watch's own Tactical, since the round watch draws some panels its own way. Each mask
 * pixel is a formula, a theme role, a culture role, a fixed colour, the frame under it, or a blend of two, and
 * paintMask in the thumbnails plugin works each one out with LCARS's own formulas, the same painter the mask
 * check proves against the emulator's shots. Each colour then goes through pebble-tool's screenshot table, so a
 * painted picture matches the Classic shots a plain picture shows beside it.
 *
 * resources/masks/<watch>/masks.json and frames.json say which formula each mask index stands for and which
 * colour each frame index takes in each theme. A picture whose mask would not decode is listed as plain, and
 * the page shows its Classic shot.
 */

import emeryFrames from '../../../resources/masks/emery/frames.json';
import emeryMasks from '../../../resources/masks/emery/masks.json';
import gabbroFrames from '../../../resources/masks/gabbro/frames.json';
import gabbroMasks from '../../../resources/masks/gabbro/masks.json';
import emeryBoxes from '../../../tools/masks/panel-boxes.json';
import gabbroBoxes from '../../../tools/masks/round-panel-boxes.json';
import type { Indexed } from '../../../paf/plugins/settings/app/pictures/indexed';
import { paintIndexed } from '../../../paf/plugins/settings/app/pictures/indexed';
import { paintMask } from '../../../paf/plugins/thumbnails/masks/paint.ts';
import { SHOT_COLOURS } from '../../../paf/plugins/thumbnails/masks/shot-colours.ts';
import { LCARS_FORMULAS, themeLook } from '../../../tools/masks/formulas.ts';
import type { Look as MaskLook } from '../../../tools/masks/formulas.ts';
import type { Style } from '../../../tools/masks/layouts.ts';
import type { Shape } from '../model/geometry';
import type { Box } from './cells';

/** What masks.json holds: every formula once, the formula each index of a mask stands for, and the plain pictures. */
export interface MaskIndex {
  formulas: string[];
  files: Record<string, number[]>;
  plain: string[];
}

/** What frames.json holds: each frame's layer and colour list in each theme, by theme number. */
type FrameIndex = Record<string, Array<{ layer: string; colours: number[] }>>;

/** A watch the masks are shot on. */
type MaskWatch = 'emery' | 'gabbro';

const MASKS: Record<MaskWatch, MaskIndex> = { emery: emeryMasks, gabbro: gabbroMasks };
const FRAMES: Record<MaskWatch, FrameIndex> = { emery: emeryFrames, gabbro: gabbroFrames };

/** The watch whose masks a platform uses. */
function watchOf(platform: string): MaskWatch {
  return platform === 'gabbro' ? 'gabbro' : 'emery';
}

/** Where the shoot cuts each shape's panel from on each watch's Tactical, the same in every style. */
const BOXES: Record<MaskWatch, typeof emeryBoxes.starfleet> = { emery: emeryBoxes.starfleet, gabbro: gabbroBoxes.starfleet };

/**
 * A panel mask's size in a shape on a watch, and its Classic shot's: from a pixel left of the panel's box to
 * the next column, and down to the next row.
 *
 * @param platform The watch.
 * @param shape The panel's shape.
 * @return The size in watch pixels.
 */
export function panelMaskSize(platform: string, shape: Shape): { w: number; h: number } {
  return BOXES[watchOf(platform)][shape];
}

/**
 * Where a tile's panel is laid on a watch's Tactical for its F: the first cell's box, where the shoot cuts it.
 *
 * @param platform The watch.
 * @return The box's top left, in watch pixels.
 */
export function tileSpot(platform: string): { x: number; y: number } {
  const boxes = BOXES[watchOf(platform)];

  return { x: boxes.x[0], y: boxes.y[0] };
}

/** A mask the page can paint: the picture to ask for, and the formula each of its indices stands for. */
export interface MaskFile {
  name: string;
  formulas: string[];
}

/** One frame layer in one theme: the picture to ask for, and the colour each index takes, as 6 bit rgb. */
export interface FrameLayer {
  name: string;
  colours: number[];
}

/**
 * Where a picture is when its mask is plain or missing: the Classic shot to show, or null for no picture.
 *
 * @param platform The watch.
 * @param set `watch` or `panel`.
 * @param file The picture's file, such as `klingon-stardate.png`.
 * @return The mask, the Classic shot's name for a plain picture, or null for a picture the shoot never took.
 */
export function maskOf(platform: string, set: 'watch' | 'panel', file: string): MaskFile | { plain: string } | null {
  const watch = watchOf(platform);

  return maskIn(MASKS[watch], watch, set, file);
}

/**
 * A picture's mask in one watch's masks.json, as maskOf finds it.
 *
 * @param index The watch's masks.json.
 * @param watch The watch whose folders it names.
 * @param set `watch` or `panel`.
 * @param file The picture's file.
 * @return The mask, the Classic shot's name for a plain picture, or null for one the index does not hold.
 */
export function maskIn(index: MaskIndex, watch: string, set: 'watch' | 'panel', file: string): MaskFile | { plain: string } | null {
  const key = set + '/' + file;

  if (index.plain.includes(key)) {
    return { plain: `masks-${watch}-classic-${set}/${file}` };
  }

  const entries = index.files[key];

  return entries ? { name: `masks-${watch}-${set}/${file}`, formulas: entries.map((at) => index.formulas[at]) } : null;
}

/**
 * A frame's layer in a theme. A theme past the last takes Classic's, the same as on the watch.
 *
 * @param platform The watch, which only differs for gabbro.
 * @param frame The frame's name, such as `klingon-stardate-mirrored` or `romulan-tactical-no-mesh`.
 * @param theme The theme.
 * @return The layer, or null for a frame the layers do not hold.
 */
export function frameLayerOf(platform: string, frame: string, theme: number): FrameLayer | null {
  const watch = watchOf(platform);
  const themes = FRAMES[watch][frame];
  const entry = themes ? themes[theme] || themes[0] : undefined;

  return entry ? { name: `masks-${watch}-frames/${entry.layer}`, colours: entry.colours } : null;
}

/**
 * Whether a watch has a layer of a frame with its clock mesh off. A frame with no mesh, or whose mesh-off
 * drawing comes out the same as its own, has none, and draws the same either way.
 *
 * @param platform The watch.
 * @param frame The frame's name.
 * @return True when the frame has its own layer without the mesh.
 */
export function hasNoMeshLayer(platform: string, frame: string): boolean {
  return FRAMES[watchOf(platform)][frame + '-no-mesh'] !== undefined;
}

/**
 * The colours a mask paints in for a theme on a culture's layouts, with no frame yet.
 *
 * @param theme The theme.
 * @param style The culture the layout draws in.
 * @return The look.
 */
export function maskLook(theme: number, style: Style): MaskLook {
  return themeLook(theme, style);
}

/** A frame layer's pixels as 6 bit colours, or null when an index is past its colour list. */
function frameColours(layer: Indexed, colours: number[]): Uint8Array | null {
  const pixels = new Uint8Array(layer.indices.length);

  for (let pixel = 0; pixel < pixels.length; pixel++) {
    const colour = colours[layer.indices[pixel]];

    if (colour === undefined) {
      return null;
    }

    pixels[pixel] = colour;
  }

  return pixels;
}

/** The part of a picture inside a box, black past its edges. */
function cut(pixels: Uint8Array, width: number, height: number, box: Box): Uint8Array {
  const out = new Uint8Array(box.w * box.h);

  for (let y = 0; y < box.h; y++) {
    for (let x = 0; x < box.w; x++) {
      const from = { x: box.x + x, y: box.y + y };

      if (from.x >= 0 && from.y >= 0 && from.x < width && from.y < height) {
        out[y * box.w + x] = pixels[from.y * width + from.x];
      }
    }
  }

  return out;
}

/** A painted picture as RGBA, ready for a canvas. */
export interface Painting {
  width: number;
  height: number;
  rgba: Uint8ClampedArray<ArrayBuffer>;
}

/** 6 bit colours as RGBA in the screenshot's colours, or null for a colour past the 64. */
function shown(rgb: Uint8Array, width: number, height: number): Painting | null {
  const rgba = paintIndexed({ width, height, indices: rgb }, SHOT_COLOURS);

  return rgba ? { width, height, rgba } : null;
}

/** A mask painted over a frame cut to its size, as 6 bit colours, or null when its indices run past its formulas. */
function paintOver(mask: Indexed, formulas: string[], look: MaskLook, frame: Uint8Array): Uint8Array | null {
  if (mask.indices.some((index) => index >= formulas.length)) {
    return null;
  }

  return paintMask(LCARS_FORMULAS, { width: mask.width, height: mask.height, formulas, indices: mask.indices }, { ...look, frame }).rgb;
}

/**
 * The whole watch: the frame layer with the watch mask painted over it.
 *
 * @param mask The watch mask's pixels.
 * @param formulas The formula each of its indices stands for.
 * @param layer The frame layer's pixels, the size of the screen.
 * @param colours Each frame index's colour in the theme.
 * @param look The theme's colours on the layout's culture.
 * @return The painting, or null when either picture reads back with an index its table lacks, or the two
 *   differ in size.
 */
export function paintWatch(mask: Indexed, formulas: string[], layer: Indexed, colours: number[], look: MaskLook): Painting | null {
  const frame = frameColours(layer, colours);

  if (!frame || mask.width !== layer.width || mask.height !== layer.height) {
    return null;
  }

  const painted = paintOver(mask, formulas, look, frame);

  return painted && shown(painted, mask.width, mask.height);
}

/**
 * A panel over the cells it covers on the watch, a pixel wider each side than its box, since the watch draws a
 * panel from a pixel left of its column. A mask wider than that, such as a round tall chart whose last bar ends
 * a pixel past its column, reaches as far as the mask does. The panel's box first takes the frame under it, which wipes the bar
 * the watch mask draws in an empty cell, and the mask goes over it from the box's top left, cut at the box's
 * foot. A cell a little bigger than the mask keeps the frame round it, and F in the mask reads the frame of
 * this layout at this spot.
 *
 * @param mask The panel mask's pixels.
 * @param formulas The formula each of its indices stands for.
 * @param layer The layout's frame layer, the size of the screen.
 * @param colours Each frame index's colour in the theme.
 * @param box The box the panel covers, in watch pixels.
 * @param look The theme's colours on the layout's culture.
 * @return The painting, box.w + 2 or the mask's width by box.h, or null when a picture reads back wrong.
 */
export function paintPlaced(mask: Indexed, formulas: string[], layer: Indexed, colours: number[], box: Box, look: MaskLook): Painting | null {
  const frame = frameColours(layer, colours);

  if (!frame) {
    return null;
  }

  const area: Box = { x: box.x - 1, y: box.y, w: Math.max(box.w + 2, mask.width), h: box.h };
  const out = cut(frame, layer.width, layer.height, area);
  const painted = paintOver(mask, formulas, look, cut(frame, layer.width, layer.height, { x: area.x, y: area.y, w: mask.width, h: mask.height }));

  if (!painted) {
    return null;
  }

  for (let y = 0; y < Math.min(area.h, mask.height); y++) {
    for (let x = 0; x < Math.min(area.w, mask.width); x++) {
      out[y * area.w + x] = painted[y * mask.width + x];
    }
  }

  return shown(out, area.w, area.h);
}

/**
 * The frame alone under a box on the watch, for a panel the page draws itself rather than from a mask. The watch
 * paints a Plugin panel's words and bars straight over the frame, so the frame's lines inside the cell show
 * through, as they do on the wrist.
 *
 * @param layer The layout's frame layer, the size of the screen.
 * @param colours Each frame index's colour in the theme.
 * @param box The box the panel covers, in watch pixels.
 * @return The painting, box.w by box.h, or null when the layer reads back wrong.
 */
export function paintUnder(layer: Indexed, colours: number[], box: Box): Painting | null {
  const frame = frameColours(layer, colours);

  return frame && shown(cut(frame, layer.width, layer.height, box), box.w, box.h);
}

/**
 * A panel on its own, for a palette tile, its sheet, and the drag ghost: the mask over its style's Tactical
 * frame at the first cell, as the shoot shot it, cut to the panel's own box from a pixel in.
 *
 * @param mask The panel mask's pixels.
 * @param formulas The formula each of its indices stands for.
 * @param layer The style's Tactical frame layer on the watch the mask was shot on.
 * @param colours Each frame index's colour in the theme.
 * @param spot Where the shoot cut the mask from that Tactical, which tileSpot gives.
 * @param size The panel's box, such as 69 by 30 for one cell.
 * @param look The theme's colours on the style.
 * @return The painting, the size given, or null when a picture reads back wrong.
 */
export function paintTile(
  mask: Indexed,
  formulas: string[],
  layer: Indexed,
  colours: number[],
  spot: { x: number; y: number },
  size: { w: number; h: number },
  look: MaskLook
): Painting | null {
  const frame = frameColours(layer, colours);

  if (!frame) {
    return null;
  }

  const under = cut(frame, layer.width, layer.height, { x: spot.x, y: spot.y, w: mask.width, h: mask.height });
  const painted = paintOver(mask, formulas, look, under);

  return painted && shown(cut(painted, mask.width, mask.height, { x: 1, y: 0, w: size.w, h: size.h }), size.w, size.h);
}
