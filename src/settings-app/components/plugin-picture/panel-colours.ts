/**
 * The colours a Plugin panel draws in on the watch, worked out for the page from the open setup's theme and
 * frame style, so a panel's preview wears what the wrist shows.
 *
 * The watch draws every Plugin panel in the theme, whatever colours its record names, as panel_plugin.c does:
 * the readings white on a Starfleet frame and the culture's reading colour on a Klingon or Romulan one, the
 * words in the theme's label colour or the culture's word colour, the bar lit in the theme's segment colour or
 * the culture's, the icon in the reading's colour, and no fill.
 *
 * Each colour goes through pebble-tool's screenshot table, as the masks' pictures do, so a Plugin panel on the
 * Build watch wears the same colours as the frame and the panels around it.
 */

import type { BoxColours } from '../../../../paf/plugins/settings/app/plugins/ports';
import { SHOT_COLOURS } from '../../../../paf/plugins/thumbnails/masks/shot-colours.ts';
import { themeColours } from '../../data/colours';
import { cultureOf } from '../../models/geometry';

/** A colour from the theme table as css, the way a screenshot shows it. */
export function css(colour: number): string {
  const rgb = ((colour >> 22) & 3) * 16 + ((colour >> 14) & 3) * 4 + ((colour >> 6) & 3);

  return '#' + SHOT_COLOURS[rgb].toString(16).padStart(6, '0');
}

/** What the theme gives each part of a panel, and the bar a panel's name sits in. */
export interface ThemeBox extends BoxColours {
  /** The label bar's body on a Starfleet frame, or the rule on a Klingon or Romulan one. */
  bar: string;
  /** The round ends of a Starfleet label bar, or the mark beside the name on a Klingon or Romulan one. */
  cap: string;
  /** The bar's word: the label colour, or the culture's word colour. */
  word: string;
  /** A gauge's unlit part: dark grey on a Starfleet frame, as panels.c draws it, and the culture's own on the others. */
  unlit: string;
}

/**
 * The colours the theme gives a Plugin panel on a layout.
 *
 * @param theme The setup's theme, 0 to 14.
 * @param layout The setup's layout, one of the LAYOUT_ numbers, for its frame style.
 * @return Each part as css, the background clear.
 */
export function themeBox(theme: number, layout: number): ThemeBox {
  const colours = themeColours(theme);
  const culture = cultureOf(layout);

  if (culture) {
    const own = colours.cultures[culture];

    return { accent: css(own.segment), value: css(own.reading), icon: css(own.reading), sub: css(own.word), background: 'transparent', bar: css(own.rule), cap: css(own.mark), word: css(own.word), unlit: css(own.unlit) };
  }

  return { accent: css(colours.theme.segment_lit), value: css(0xffffff), icon: css(0xffffff), sub: css(colours.theme.label_color), background: 'transparent', bar: css(colours.theme.bar_body), cap: css(colours.theme.bar_cap), word: css(colours.theme.label_color), unlit: css(0x555555) };
}
