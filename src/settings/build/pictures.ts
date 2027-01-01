/**
 * Where the Build page's pictures come from: the watch's frame layer, each placed panel's layer, and each
 * layout card.
 *
 * The page draws the watch in two layers, the frame and then a picture for each panel over its cell. A
 * picture is asked for by name through the settings shell's picture source. One that carries a colour table
 * is a palette PNG the shell paints with paintIndexed, so one mask paints in any theme. One without is drawn
 * as it is.
 *
 * The page asks through BuildPictures, so the masks and the theme colour table plug in as another source
 * with nothing else on the page changing. Until they do, SHOT_PICTURES hands out the theme previews and the
 * Classic panel shots already in the repo.
 */

import { createContext } from 'preact';
import {
  ID_EMPTY,
  LAYOUT_KLINGON_ORBIT,
  LAYOUT_KLINGON_STARDATE,
  LAYOUT_ORBIT,
  LAYOUT_ROMULAN_ORBIT,
  LAYOUT_ROMULAN_STARDATE,
  LAYOUT_STARDATE,
  cultureOf,
  onceGroup,
  shapeOf,
} from '../model/geometry';
import type { Look } from '../model/look';
import { drawsMirrored } from '../model/look';
import { isRound } from '../model/watch';
import { readoutOf } from './catalogue';
import { layoutCard, themePreview } from '../data/pictures';

/** One picture the page draws. */
export interface WatchPicture {
  /** Its name, which the shell's picture source turns into an address. */
  name: string;
  /** The colour each index paints, as 0xRRGGBB, for a palette PNG. Left out, the picture is drawn as it is. */
  colours?: number[];
  /** Whether it is drawn turned left to right. */
  flip?: boolean;
}

/** Where the Build page's pictures come from. */
export interface BuildPictures {
  /**
   * The frame layer: the whole face for a look on a watch, with the clock, the bars, and the rail, under the
   * panels.
   *
   * @param look The look.
   * @param platform The watch.
   * @return The picture.
   */
  frame(look: Look, platform: string): WatchPicture;
  /**
   * One panel's layer, in its shape and the look's frame style and theme, laid over the box it covers.
   *
   * @param id The readout the watch draws there, a stand-in already swapped in on a watch with no sensor.
   * @param look The look.
   * @param platform The watch.
   * @return The picture, or null for a readout with none, which the page draws as its tint and emoji.
   */
  panel(id: number, look: Look, platform: string): WatchPicture | null;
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

/** The size a panel shot is filed under: slot for one cell, else its shape. */
const SHOT_SIZES = { single: 'slot', tall: 'tall', wide: 'wide', full: 'full' };

/** The layout a square watch draws for one, since it draws each Orbit as its style's Stardate. */
function drawnLayout(layout: number, platform: string): number {
  if (isRound(platform)) {
    return layout;
  }

  const orbits: Record<number, number> = { [LAYOUT_ORBIT]: LAYOUT_STARDATE, [LAYOUT_KLINGON_ORBIT]: LAYOUT_KLINGON_STARDATE, [LAYOUT_ROMULAN_ORBIT]: LAYOUT_ROMULAN_STARDATE };

  return orbits[layout] === undefined ? layout : orbits[layout];
}

/** A theme preview of the layout a watch draws, with a theme past the last read as Classic, as on the watch. */
function previewOf(layout: number, theme: number, platform: string): string {
  const drawn = drawnLayout(layout, platform);

  return themePreview(drawn, theme, platform) || themePreview(drawn, 0, platform) || '';
}

/**
 * The pictures already in the repo: each layout's theme preview for the frame, its card picture for the cards,
 * and the Classic panel shots for the panels, in their Klingon or Romulan shapes on those layouts.
 *
 * A preview shows a layout's default panels, which the page covers with the setup's own panels and open
 * slots. There is no preview of a mirrored frame, so a mirrored look's frame is the plain one turned over,
 * text and all, until the watch masks land. The panel shots are emery's and stand in on gabbro too.
 */
export const SHOT_PICTURES: BuildPictures = {
  frame(look, platform) {
    return { name: previewOf(look.layout, look.theme, platform), flip: drawsMirrored(look) };
  },
  panel(id, look) {
    const readout = id === ID_EMPTY ? null : readoutOf(id);

    if (!readout || !readout.slug) {
      return null;
    }

    // each culture's set holds every panel it draws in its own shapes, which is all but the clock and the
    // date, which every frame draws alike. an asset's name has no slash in it, so each set is served on its own
    const culture = cultureOf(look.layout);
    const folder = culture && onceGroup(id) < 0 ? 'thumbs-' + culture + '/' : 'thumbs/';

    return { name: folder + readout.slug + '-' + SHOT_SIZES[shapeOf(id)] + '.png' };
  },
  card(layout, look, platform) {
    return { name: layoutCard(layout, platform) || previewOf(layout, look.theme, platform) };
  },
};

/** The Build page's picture source, which the masks replace once they land. */
export const BuildPicturesContext = createContext<BuildPictures>(SHOT_PICTURES);
