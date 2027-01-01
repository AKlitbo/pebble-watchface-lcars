/**
 * Where the Build page's pictures come from: the watch's frame layer, each placed panel's layer, each palette
 * tile, and each layout card.
 *
 * The page draws the watch in two layers, the frame and then a picture for each panel over its cell. A
 * picture is asked for by name through the settings shell's picture source. A mask is painted in the open
 * setup's theme from its own picture and a frame layer, as masks.ts explains, so one mask paints in any theme.
 */

import type { Indexed } from '../../../paf/plugins/settings/app/pictures/indexed';
import { LABELS_RIGHT, layoutName } from '../../../tools/masks/layouts.ts';
import { styleOf } from '../model/apply';
import {
  ID_EMPTY,
  LAYOUT_KLINGON_TACTICAL,
  LAYOUT_ROMULAN_TACTICAL,
  LAYOUT_TACTICAL,
  shapeOf,
} from '../model/geometry';
import type { Shape } from '../model/geometry';
import type { Style } from '../model/doc';
import type { Look } from '../model/look';
import { drawsMirrored } from '../model/look';
import { drawnLayout } from '../model/watch';
import { readoutOf } from './catalogue';
import type { Box } from './cells';
import { frameLayerOf, hasNoMeshLayer, maskOf, paintPlaced, paintTile, paintUnder, paintWatch, panelMaskSize, tileSpot } from './masks';
import { themeLook } from '../../../tools/masks/formulas.ts';
import type { MaskFile, Painting } from './masks';
import { themePreview } from '../data/pictures';

/** Where a picture sits in the box it is drawn in, each edge as a share of the box's width or height. */
export interface Place {
  left: number;
  top: number;
  width: number;
  height: number;
}

/** How a mask is painted: the frame layer it paints over, and the painter. */
export interface MaskPaint {
  /** The frame layer's name, the second picture the painting reads. */
  frame: string;
  /** Changes whenever the painting would, so the page paints again only then. */
  key: string;
  /**
   * Paints the picture.
   *
   * @param mask The mask's pixels.
   * @param frame The frame layer's pixels.
   * @return The painting, or null when either reads back wrong.
   */
  paint(mask: Indexed, frame: Indexed): Painting | null;
}

/** One picture the page draws. */
export interface WatchPicture {
  /** Its name, which the shell's picture source turns into an address. */
  name: string;
  /** For a mask, how it is painted. Left out, the picture is drawn as it is. */
  paint?: MaskPaint;
  /** Whether it is drawn turned left to right. */
  flip?: boolean;
  /** Where it sits in its box, for one that reaches a little past it. Left out, it fills the box. */
  place?: Place;
  /** What shows while a mask is on its way, or in its place when it will not read. */
  fallback?: WatchPicture;
}

/** Where a panel sits on the watch: the box it covers, whether the clock mesh shows, and the cell it starts in. */
export interface PanelPlace {
  box: Box;
  mesh: boolean;
  cell?: number;
}

/** Where the Build page's pictures come from. */
export interface BuildPictures {
  /**
   * The frame layer: the whole face for a look on a watch, with the clock, the bars, and the rail, under the
   * panels.
   *
   * @param look The look.
   * @param platform The watch.
   * @param mesh Whether the clock mesh shows, which a Klingon or Romulan frame draws behind its clock.
   * @return The picture.
   */
  frame(look: Look, platform: string, mesh: boolean): WatchPicture;
  /**
   * One panel's layer, in its shape and the look's frame style and theme. Placed, it is laid over the box it
   * covers on the watch, on the frame there. Unplaced, it is the panel's own box, for a palette tile, its sheet,
   * and the drag ghost.
   *
   * @param id The readout the watch draws there, a stand-in already swapped in on a watch with no sensor.
   * @param look The look.
   * @param platform The watch.
   * @param place Where it sits on the watch, or left out for the panel on its own.
   * @return The picture, or null for a readout with none, which the page draws as its tint and emoji.
   */
  panel(id: number, look: Look, platform: string, place?: PanelPlace): WatchPicture | null;
  /**
   * The frame alone under a placed panel the page draws itself, a Plugin panel, which the watch paints straight
   * over the frame.
   *
   * @param look The look.
   * @param platform The watch.
   * @param place Where it sits on the watch.
   * @return The picture, or null for a frame the layers do not hold.
   */
  under(look: Look, platform: string, place: PanelPlace): WatchPicture | null;
  /**
   * A layout card's picture.
   *
   * @param layout One of the LAYOUT_ numbers.
   * @param look The look the card would change.
   * @param platform The watch.
   * @return The picture.
   */
  card(layout: number, look: Look, platform: string): WatchPicture;
}

/** The size a panel's pictures are filed under: slot for one cell, else its shape. */
const SIZES: Record<Shape, string> = { single: 'slot', tall: 'tall', wide: 'wide', full: 'full' };

/**
 * A panel's own box in each shape, a cell's inside, as the palette tiles show it. A round tall or full mask is
 * 60 rows, since the round watch's rows are 30 pixels apart, so its tile takes a black row at the foot.
 */
export const PANEL_SIZES: Record<Shape, { w: number; h: number }> = { single: { w: 69, h: 30 }, tall: { w: 69, h: 61 }, wide: { w: 143, h: 30 }, full: { w: 143, h: 61 } };

/** Each style's Tactical, the layout its panels are shot on. */
const TACTICAL_OF: Record<Style, number> = { starfleet: LAYOUT_TACTICAL, klingon: LAYOUT_KLINGON_TACTICAL, romulan: LAYOUT_ROMULAN_TACTICAL };

/** A theme preview of the layout a watch draws, with a theme past the last read as Classic, as on the watch. */
function previewOf(layout: number, theme: number, platform: string): string {
  const drawn = drawnLayout(layout, platform);

  return themePreview(drawn, theme, platform) || themePreview(drawn, 0, platform) || '';
}

/**
 * The watch picture's name for a look on a watch: its drawn layout, mirrored as the watch draws it.
 *
 * @param look The look.
 * @param platform The watch.
 * @return The name, such as `klingon-stardate-mirrored`.
 */
export function watchName(look: Look, platform: string): string {
  return layoutName(drawnLayout(look.layout, platform), drawsMirrored(look));
}

/**
 * The frame layer a look draws on a watch: its watch picture's frame, without the mesh when it is off and the
 * frame has a layer drawn that way.
 *
 * @param look The look.
 * @param platform The watch.
 * @param mesh Whether the clock mesh shows.
 * @return The frame's name, such as `romulan-stardate-no-mesh`.
 */
export function frameName(look: Look, platform: string, mesh: boolean): string {
  const name = watchName(look, platform);

  return !mesh && hasNoMeshLayer(platform, name) ? name + '-no-mesh' : name;
}

/** The Bar Labels choice that puts each bar's word at its right end. */
const LABELS_ON_RIGHT = 1;

/**
 * A picture's mask for a look, the one shot with Bar Labels set to Right when the look puts its words there.
 * A picture with no word Bar Labels moves, such as Tactical's frame or the clock panel, has no picture of its
 * own that way and keeps the one shot with the labels on the left.
 *
 * @param look The look.
 * @param platform The watch.
 * @param set `watch` or `panel`.
 * @param name The picture's name without its `.png`.
 * @return The mask, as maskOf gives it.
 */
export function lookMask(look: Look, platform: string, set: 'watch' | 'panel', name: string): ReturnType<typeof maskOf> {
  const right = look.labels === LABELS_ON_RIGHT;

  return (right && maskOf(platform, set, name + LABELS_RIGHT + '.png')) || maskOf(platform, set, name + '.png');
}

/** A frame layer's painter key: its name and its colours, so a theme sharing the art but not the colours paints again. */
function layerKey(layer: { name: string; colours: number[] }): string {
  return layer.name + ':' + layer.colours.join(',');
}

/**
 * The pictures painted from the masks: each look's frame layer and watch mask for the watch, each panel's mask
 * over the frame under it, and the theme previews for the layout cards.
 *
 * Each watch has its own panel masks, shot on each style's Tactical on that watch, with F read from the
 * frame where the panel sits.
 */
export const MASK_PICTURES: BuildPictures = {
  frame(look, platform, mesh) {
    const name = watchName(look, platform);
    const mask = lookMask(look, platform, 'watch', name);
    const layer = frameLayerOf(platform, frameName(look, platform, mesh), look.theme);

    if (!mask || !layer) {
      return { name: previewOf(look.layout, look.theme, platform), flip: drawsMirrored(look) };
    }

    const paint = themeLook(look.theme, styleOf(look.layout));
    const formulas = mask.formulas;

    return {
      name: mask.name,
      // the theme preview is the same face with its default panels, so a watch mask the phone could not hand
      // over still shows the frame in the right theme
      fallback: { name: previewOf(look.layout, look.theme, platform), flip: drawsMirrored(look) },
      paint: {
        frame: layer.name,
        key: layerKey(layer) + ' ' + look.theme,
        paint: (pixels, frame) => paintWatch(pixels, formulas, frame, layer.colours, paint),
      },
    };
  },
  panel(id, look, platform, place) {
    const readout = id === ID_EMPTY ? null : readoutOf(id);

    if (!readout || !readout.slug) {
      return null;
    }

    const style = styleOf(look.layout);
    const shape = shapeOf(id);
    const mask = lookMask(look, platform, 'panel', `${style}-${readout.slug}-${SIZES[shape]}`);

    if (!mask) {
      return null;
    }

    return place ? placedMask(mask, look, platform, place, shape) : tileMask(mask, look, style, shape, platform);
  },
  under(look, platform, place) {
    const layer = frameLayerOf(platform, frameName(look, platform, place.mesh), look.theme);
    const { box } = place;

    // the frame layer is both pictures the painter reads, since there is no mask over it
    return layer
      ? {
        name: layer.name,
        paint: { frame: layer.name, key: [layerKey(layer), 'under', box.x, box.y, box.w, box.h].join(' '), paint: (_pixels, frame) => paintUnder(frame, layer.colours, box) },
      }
      : null;
  },
  card(layout, look, platform) {
    return { name: previewOf(layout, look.theme, platform) };
  },
};

/** A panel's mask over the cells it covers, on the frame there, a pixel wider each side than its box or as wide as the mask. */
function placedMask(mask: MaskFile, look: Look, platform: string, place: PanelPlace, shape: Shape): WatchPicture | null {
  const layer = frameLayerOf(platform, frameName(look, platform, place.mesh), look.theme);

  if (!layer) {
    return null;
  }

  const { box } = place;
  const paint = themeLook(look.theme, styleOf(look.layout));

  return {
    name: mask.name,
    place: { left: -1 / box.w, top: 0, width: Math.max(box.w + 2, panelMaskSize(platform, shape).w) / box.w, height: 1 },
    paint: {
      frame: layer.name,
      key: [layerKey(layer), look.theme, box.x, box.y, box.w, box.h].join(' '),
      paint: (pixels, frame) => paintPlaced(pixels, mask.formulas, frame, layer.colours, box, paint),
    },
  };
}

/** A panel's mask on its own, over its style's Tactical on the watch it was shot on. */
function tileMask(mask: MaskFile, look: Look, style: Style, shape: Shape, platform: string): WatchPicture | null {
  const layer = frameLayerOf(platform, layoutName(TACTICAL_OF[style], false), look.theme);

  if (!layer) {
    return null;
  }

  const paint = themeLook(look.theme, style);
  const spot = tileSpot(platform);
  const size = PANEL_SIZES[shape];

  return {
    name: mask.name,
    paint: {
      frame: layer.name,
      key: layerKey(layer) + ' ' + look.theme + ' ' + shape,
      paint: (pixels, frame) => paintTile(pixels, mask.formulas, frame, layer.colours, spot, size, paint),
    },
  };
}
