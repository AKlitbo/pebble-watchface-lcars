/**
 * The Look page's Layout section for the open setup: a card for each layout of its frame style, the line
 * under them about Orbit, and the rows that belong to the layout picked, Mirrored, Power Core, and the two
 * gauges.
 *
 * The frame style is picked just above it, so the cards only ever offer the open setup's own style. Orbit is a
 * round watch's layout. The phone keeps one set of settings for both watches, so a setup on Orbit opened
 * from a square watch keeps its pick, lights no card, and the line says what this watch draws for it.
 */

import { STYLE_LAYOUTS, styleOf } from '../model/apply';
import type { LcarsChange } from '../model/doc';
import { LAYOUT_KLINGON_ORBIT, LAYOUT_ORBIT, LAYOUT_ROMULAN_ORBIT } from '../model/geometry';
import type { Look } from '../model/look';
import { hasCore, hasGauges, mirrorFamilyOf } from '../model/look';
import { isRound } from '../model/watch';
import { GAUGE_OPTIONS } from './readouts';

/** The name each style's layouts share, in the order STYLE_LAYOUTS lists them. */
const LAYOUT_NAMES = ['Stardate', 'Tactical', 'Engineering', 'Transporter', 'Orbit'];

/** One layout card. */
export interface LayoutCard {
  layout: number;
  name: string;
  /** Whether the open setup is on it. */
  picked: boolean;
}

/** The line under the cards on a square watch. */
export const ORBIT_LATER = 'Orbit joins these on the Pebble Round 2.';

/** The line under the cards on a square watch while the open setup is on Orbit. */
export const ORBIT_AWAY = 'Orbit is only on the Pebble Round 2. This watch shows Stardate in its place.';

/**
 * Whether a layout is one of the three Orbits.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return True for an Orbit.
 */
export function isOrbit(layout: number): boolean {
  return layout === LAYOUT_ORBIT || layout === LAYOUT_KLINGON_ORBIT || layout === LAYOUT_ROMULAN_ORBIT;
}

/**
 * A layout's name, the one it shares with its frame style's other versions, such as Engineering for the
 * Klingon one.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return The name.
 */
export function layoutName(layout: number): string {
  return LAYOUT_NAMES[STYLE_LAYOUTS[styleOf(layout)].indexOf(layout)] || LAYOUT_NAMES[0];
}

/**
 * The layout cards for the open setup's frame style, with Orbit on a round watch only.
 *
 * @param look The open setup's look.
 * @param platform The watch the page opened from.
 * @return The cards, in order.
 */
export function cardsFor(look: Look, platform: string): LayoutCard[] {
  const round = isRound(platform);

  return STYLE_LAYOUTS[styleOf(look.layout)]
    .map((layout) => ({ layout, name: layoutName(layout), picked: layout === look.layout }))
    .filter((card) => round || !isOrbit(card.layout));
}

/**
 * The line under the cards: on a square watch, where Orbit is, and on a round watch none.
 *
 * @param look The open setup's look.
 * @param platform The watch the page opened from.
 * @return The line, or null for none.
 */
export function orbitLine(look: Look, platform: string): string | null {
  if (isRound(platform)) {
    return null;
  }

  return isOrbit(look.layout) ? ORBIT_AWAY : ORBIT_LATER;
}

/** Which of the layout's own rows the Layout section shows. */
export interface OwnRows {
  mirror: boolean;
  core: boolean;
  gauges: boolean;
}

/**
 * The rows the open setup's layout has: Mirrored on Stardate, Tactical, and Engineering in every style, the
 * Power Core on the Engineerings, and the two gauges on the Transporters.
 *
 * @param look The open setup's look.
 * @return Which rows show.
 */
export function ownRows(look: Look): OwnRows {
  return { mirror: mirrorFamilyOf(look.layout) !== null, core: hasCore(look.layout), gauges: hasGauges(look.layout) };
}

/** What a rail gauge or the power core can show, by its OpsId. */
export const GAUGES: { label: string; value: number }[] = GAUGE_OPTIONS;

/**
 * The change a pick on one of the layout's own rows makes.
 *
 * @param open The setup open in the builder.
 * @param row Which row.
 * @param value The switch's state, or the gauge's OpsId.
 * @return The change.
 */
export function rowChange(open: number, row: 'mirror' | 'core' | 'gaugeLeft' | 'gaugeRight', value: boolean | number): LcarsChange {
  switch (row) {
    case 'mirror':
      return { type: 'mirror', setup: open, on: Boolean(value) };
    case 'core':
      return { type: 'core', setup: open, id: Number(value) };
    case 'gaugeLeft':
      return { type: 'gauge', setup: open, side: 'left', id: Number(value) };
    default:
      return { type: 'gauge', setup: open, side: 'right', id: Number(value) };
  }
}
