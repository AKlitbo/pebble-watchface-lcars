/**
 * The setup code: one whole look as the short text the watch, the settings page, and the saved library
 * all read.
 *
 * A code is the Layout pick, the Frame Theme, Bar Labels, the two gauges, and the power core, then a
 * bar, then the panels of the layout's own panel family, such as "21,12,0,72,64,72|84,20,20,...". The
 * pick carries the mirror, so 21 is Klingon Tactical mirrored. The watch reads the same text in look.c,
 * and codec.spec.ts pins it with literal codes, so the two sides are checked against the same examples.
 */

import { ID_COUNT, LAYOUT_COUNT, cellCount, gridFor, layoutOfPick, panelsOf, railRightOfPick } from '../slots/geometry';

/** What the stores and the watch hold for "no setup". An empty string would be ignored by the watch. */
export const NO_SETUP = '0';

/** How many Frame Themes there are, so a theme past them is refused. */
export const THEME_COUNT = 15;

/** How many Bar Labels choices there are, left and right. */
export const LABELS_COUNT = 2;

/** The longest name a wearer can give a setup, so a save always fits the watch's inbox. */
export const NAME_MAX = 24;

/** One whole look. */
export interface Setup {
  pick: number;
  theme: number;
  labels: number;
  gaugeLeft: number;
  gaugeRight: number;
  core: number;
  panels: number[];
}

// the layouts by number, as the Layout picker names them
const LAYOUT_NAMES = [
  'Stardate', 'Tactical', 'Engineering', 'Transporter', 'Klingon Transporter', 'Klingon Engineering',
  'Klingon Stardate', 'Romulan Transporter', 'Romulan Engineering', 'Romulan Stardate', 'Klingon Tactical',
  'Romulan Tactical',
];

// the Frame Themes by number, as the theme picker names them
const THEME_NAMES = [
  'Classic', 'Lower Decks', 'Lower Decks PADD', 'Nemesis Blue', 'Classic Mono', 'Lower Decks Mono',
  'Lower Decks PADD Mono', 'Voyager', 'Voyager Mono', 'Deep Space Nine', 'Defiant', 'Borg Replica',
  'Klingon Replica', 'Cardassian Replica', 'Romulan Replica',
];

/**
 * How many panels a pick's layout family keeps: four for Stardate, twelve for Tactical, six for
 * Engineering and Klingon Transporter, and eight for Transporter. The Klingon and Romulan layouts
 * count their Starfleet family's.
 *
 * @param pick The Layout pick.
 * @return The number of panels its code carries.
 */
export function panelCountFor(pick: number): number {
  return cellCount(gridFor(panelsOf(layoutOfPick(pick))));
}

/**
 * A setup as its code.
 *
 * @param setup The look.
 * @return The code, such as "21,12,0,72,64,72|84,20,20,...".
 */
export function encodeSetup(setup: Setup): string {
  const head = [setup.pick, setup.theme, setup.labels, setup.gaugeLeft, setup.gaugeRight, setup.core];

  return head.join(',') + '|' + setup.panels.join(',');
}

/** A list of whole numbers with commas between, or null when it holds anything else. */
function numbers(text: string): number[] | null {
  if (!/^[0-9]+(,[0-9]+)*$/.test(text)) {
    return null;
  }

  return text.split(',').map(function (part) { return parseInt(part, 10); });
}

/**
 * A code read back into a setup. Anything wrong refuses the whole code, so a damaged one means no
 * setup rather than half a look: a missing bar, a number out of range, or a panel count that does not
 * match the pick's layout.
 *
 * @param code The code, such as "21,12,0,72,64,72|84,20,20,...".
 * @return The setup, or null for no setup.
 */
export function decodeSetup(code: string | null | undefined): Setup | null {
  const halves = (code || '').split('|');

  if (halves.length !== 2) {
    return null;
  }

  const head = numbers(halves[0]);
  const panels = numbers(halves[1]);

  if (!head || head.length !== 6 || !panels) {
    return null;
  }

  const [pick, theme, labels, gaugeLeft, gaugeRight, core] = head;
  const inCatalogue = function (id: number): boolean { return id < ID_COUNT; };

  if (pick >= LAYOUT_COUNT * 2 || theme >= THEME_COUNT || labels >= LABELS_COUNT ||
    ![gaugeLeft, gaugeRight, core].every(inCatalogue)) {
    return null;
  }

  if (panels.length !== panelCountFor(pick) || !panels.every(inCatalogue)) {
    return null;
  }

  return { pick, theme, labels, gaugeLeft, gaugeRight, core, panels };
}

// the Klingon and Romulan layouts, by number, which the theme picker names its own theme for
const KLINGON_LAYOUTS = [4, 5, 6, 10];
const ROMULAN_LAYOUTS = [7, 8, 9, 11];

/**
 * A theme's name as the theme picker shows it beside a layout. On a Klingon or Romulan layout the
 * Klingon Replica theme is called Klingon, and on a Romulan one the Romulan Replica theme is called Romulan.
 */
function themeName(theme: number, layout: number): string {
  const culture = KLINGON_LAYOUTS.indexOf(layout) >= 0 || ROMULAN_LAYOUTS.indexOf(layout) >= 0;

  if (theme === 12 && culture) {
    return 'Klingon';
  }

  if (theme === 14 && ROMULAN_LAYOUTS.indexOf(layout) >= 0) {
    return 'Romulan';
  }

  return THEME_NAMES[theme] || THEME_NAMES[0];
}

/**
 * The name a setup goes by until the wearer gives it one: its layout, Mirrored when it is, and its
 * theme, by the names the settings page shows them under.
 *
 * @param setup The look.
 * @return Such as "Klingon Tactical Mirrored, Klingon".
 */
export function nameFor(setup: Setup): string {
  const layout = layoutOfPick(setup.pick);
  const mirrored = railRightOfPick(setup.pick) ? ' Mirrored' : '';

  return LAYOUT_NAMES[layout] + mirrored + ', ' + themeName(setup.theme, layout);
}

/**
 * A name a wearer typed, trimmed and cut to NAME_MAX.
 *
 * @param name What they typed.
 * @return The name to keep, or an empty string to go back to the one nameFor gives.
 */
export function cleanName(name: string | null | undefined): string {
  return (name || '').trim().slice(0, NAME_MAX).trim();
}
