/**
 * The colours the watch draws each theme in, for painting a picture in the open setup's theme.
 *
 * theme-colours.g.ts beside this file holds them, built from the watch's own theme.c, so a colour here is
 * always the one the watch draws.
 */

import { THEME_COLOURS } from './theme-colours.g';
import type { ThemeColours } from './theme-colours.g';

/**
 * One theme's colours. A theme past the last reads as Classic, the same as on the watch.
 *
 * @param theme The theme, 0 to 14.
 * @return Its colours, each as 0xRRGGBB.
 */
export function themeColours(theme: number): ThemeColours {
  return THEME_COLOURS[theme] || THEME_COLOURS[0];
}
