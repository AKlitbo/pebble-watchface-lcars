/**
 * The names the page asks for its pictures by: a layout's theme preview in each theme, and the small card
 * pictures the Layout and Frame Style cards show.
 *
 * Each name is a file inside one of the folders settingsPage.assets serves, so it works as an address in
 * Chrome and as a name the phone hands over, through the settings plugin's picture source.
 */

import type { Style } from '../model/doc';
import { LAYOUT_KLINGON_STARDATE, LAYOUT_ROMULAN_STARDATE, LAYOUT_STARDATE } from '../model/geometry';
import data from './settings-data.g';
import type { LayoutPictures, Watch } from './types';

/** The layout each frame style's card shows, its Stardate. */
const STYLE_CARD_LAYOUT: Record<Style, number> = {
  starfleet: LAYOUT_STARDATE,
  klingon: LAYOUT_KLINGON_STARDATE,
  romulan: LAYOUT_ROMULAN_STARDATE,
};

/** A layout's pictures on a watch, or null for a layout or watch the page has none for. */
function picturesOf(layout: number, platform: string): LayoutPictures | null {
  const layouts = data.watches[platform as Watch];

  return layouts && layouts[layout] ? layouts[layout] : null;
}

/**
 * A layout's theme preview, the face as the watch draws it in that theme.
 *
 * @param layout The layout, 0 to 14, without its mirror.
 * @param theme The theme, 0 to 14.
 * @param platform The watch, `emery` or `gabbro`.
 * @return The picture's name, such as `previews-emery-stardate/classic.png`, or null for a layout this
 *   watch never shows, such as Orbit on emery, or a theme past the last.
 */
export function themePreview(layout: number, theme: number, platform: string): string | null {
  const pictures = picturesOf(layout, platform);
  const file = data.themeFiles[theme];

  return pictures && file ? `${pictures.previews}/${file}` : null;
}

/**
 * A layout's card picture, the layout in its culture's own theme, for the Build page's Layout cards.
 *
 * @param layout The layout, 0 to 14, without its mirror.
 * @param platform The watch, `emery` or `gabbro`.
 * @return The picture's name, such as `cards-emery/stardate.png`, or null for a layout this watch never shows.
 */
export function layoutCard(layout: number, platform: string): string | null {
  const pictures = picturesOf(layout, platform);

  return pictures ? pictures.card : null;
}

/**
 * A frame style's card picture, its Stardate layout's card, for the Look page's Frame Style cards.
 *
 * @param style The frame style.
 * @param platform The watch, `emery` or `gabbro`.
 * @return The picture's name, such as `cards-gabbro/klingon-stardate.png`, or null for a watch the page has none for.
 */
export function styleCard(style: Style, platform: string): string | null {
  return layoutCard(STYLE_CARD_LAYOUT[style], platform);
}
