/**
 * The colours a Plugin panel draws in on the watch, worked out for the page from the open setup's theme and
 * frame style, so a panel's preview wears what the wrist shows.
 *
 * Each of a panel's five channels is the wearer's own Pebble colour, or `theme`, which keeps the colour the
 * watch gives that part in panel_plugin.c: the readings white on a Starfleet frame and the culture's reading
 * colour on a Klingon or Romulan one, the words in the theme's label colour or the culture's word colour, the
 * bar lit in the theme's segment colour or the culture's, the icon in the reading's colour, and no fill.
 */

import type { BoxColours } from '../../../paf/plugins/settings/app/plugins/ports';
import type { PanelColours } from '../../../paf/ts/readings/plugin-panels';
import { themeColours } from '../data/colours';
import { cultureOf } from '../model/geometry';

/** A colour from the theme table as css. */
export function css(colour: number): string {
  return '#' + colour.toString(16).padStart(6, '0');
}

/** What the theme gives each channel, and the bar a panel's name sits in, before the wearer's own colours. */
export interface ThemeBox extends BoxColours {
  /** The label bar's body on a Starfleet frame, or the rule on a Klingon or Romulan one. */
  bar: string;
  /** The round ends of a Starfleet label bar, or the mark beside the name on a Klingon or Romulan one. */
  cap: string;
  /** The bar's word, always the theme's: the label colour, or the culture's word colour. */
  word: string;
}

/**
 * The colours the theme gives a Plugin panel on a layout.
 *
 * @param theme The setup's theme, 0 to 14.
 * @param layout The setup's layout, one of the LAYOUT_ numbers, for its frame style.
 * @return Each channel as css, the background clear.
 */
export function themeBox(theme: number, layout: number): ThemeBox {
  const colours = themeColours(theme);
  const culture = cultureOf(layout);

  if (culture) {
    const own = colours.cultures[culture];

    return { accent: css(own.segment), value: css(own.reading), icon: css(own.reading), sub: css(own.word), background: 'transparent', bar: css(own.rule), cap: css(own.mark), word: css(own.word) };
  }

  return { accent: css(colours.theme.segment_lit), value: '#ffffff', icon: '#ffffff', sub: css(colours.theme.label_color), background: 'transparent', bar: css(colours.theme.bar_body), cap: css(colours.theme.bar_cap), word: css(colours.theme.label_color) };
}

/**
 * A panel's channels as it draws them on a layout: the wearer's own colour, or the theme's for `theme`. An
 * icon left on the theme follows the value, as the watch tints it, so a value in the wearer's colour takes its
 * icon with it.
 *
 * @param theme The setup's theme.
 * @param layout The setup's layout.
 * @param colours The panel's five channels.
 * @return The colours as css.
 */
export function panelBox(theme: number, layout: number, colours: PanelColours): ThemeBox {
  const base = themeBox(theme, layout);
  const pick = (channel: keyof PanelColours, fallback: string) => (colours[channel] && colours[channel] !== 'theme' ? colours[channel] : fallback);
  const value = pick('value', base.value);
  // a panel the wearer gave its own accent has its bar in it, ends and all, as widgets.c draws it
  const bar = pick('accent', base.bar);

  return { ...base, accent: pick('accent', base.accent), value, icon: pick('icon', value), sub: pick('sub', base.sub), background: pick('background', base.background), bar, cap: pick('accent', base.cap) };
}
