/**
 * One whole look as the settings app edits it, and the facts about a layout a look depends on: which
 * Mirrored switch it shares, whether it draws the gauges or the power core, and which panel family it
 * keeps its panels in.
 *
 * A setup code carries the mirror in its pick. A look keeps the layout and the mirror apart, so the
 * Build page can show the plain layout's card with a Mirrored switch under it. Turning a look back into
 * its code puts the two together again the same way, so a code read and written back comes out as the
 * same text.
 */

import type { SetupCodes } from '../../../paf/plugins/settings/app/library/setup-library';
import { NAME_MAX, SETUP_COUNT, decodeSetup, encodeSetup } from './codec';
import type { Setup } from './codec';
import {
  LAYOUT_ENGINEERING,
  LAYOUT_KLINGON_ENGINEERING,
  LAYOUT_KLINGON_STARDATE,
  LAYOUT_KLINGON_TACTICAL,
  LAYOUT_KLINGON_TRANSPORTER,
  LAYOUT_ROMULAN_ENGINEERING,
  LAYOUT_ROMULAN_STARDATE,
  LAYOUT_ROMULAN_TACTICAL,
  LAYOUT_ROMULAN_TRANSPORTER,
  LAYOUT_STARDATE,
  LAYOUT_TACTICAL,
  LAYOUT_TRANSPORTER,
  layoutOfPick,
  panelsOf,
  railRightOfPick,
} from './geometry';

/** One whole look, the same parts a setup code carries. */
export interface Look {
  /** The layout, 0 to 14, without its mirror. */
  layout: number;
  /** Whether the pick is the layout's mirrored one. A layout with no mirrored frame draws it plain. */
  mirrored: boolean;
  theme: number;
  labels: number;
  gaugeLeft: number;
  gaugeRight: number;
  core: number;
  /** The panels of the layout's own panel family, in cell order. */
  panels: number[];
}

/** The panel families by name, each a layout whose panels other layouts show and edit. */
export type Family = 'stardate' | 'tactical' | 'engineering' | 'transporter' | 'klingonTransporter';

/** The families that have a Mirrored switch of their own. */
export type MirrorFamily = 'stardate' | 'tactical' | 'engineering';

/** Every family, in the order the watch's keys list them. */
export const FAMILIES: Family[] = ['stardate', 'tactical', 'engineering', 'transporter', 'klingonTransporter'];

/** The families with a Mirrored switch. */
export const MIRROR_FAMILIES: MirrorFamily[] = ['stardate', 'tactical', 'engineering'];

/** Each family's own layout, the one geometry.ts gives its grid by. */
export const FAMILY_LAYOUT: Record<Family, number> = {
  stardate: LAYOUT_STARDATE,
  tactical: LAYOUT_TACTICAL,
  engineering: LAYOUT_ENGINEERING,
  transporter: LAYOUT_TRANSPORTER,
  klingonTransporter: LAYOUT_KLINGON_TRANSPORTER,
};

/** Each Mirrored switch's message key. */
export const MIRROR_KEYS: Record<MirrorFamily, string> = {
  stardate: 'APPEARANCE_MIRROR_STARDATE',
  tactical: 'APPEARANCE_MIRROR_TACTICAL',
  engineering: 'APPEARANCE_MIRROR_ENGINEERING',
};

/**
 * The panel family a layout keeps its panels in.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return The family's name.
 */
export function familyOf(layout: number): Family {
  const own = panelsOf(layout);

  return FAMILIES.filter((family) => FAMILY_LAYOUT[family] === own)[0] || 'stardate';
}

/**
 * The Mirrored switch a layout shares, or null for the Transporters and Orbits, which have none. Each
 * Klingon and Romulan layout shares its Starfleet family's.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return The switch's family, or null.
 */
export function mirrorFamilyOf(layout: number): MirrorFamily | null {
  if ([LAYOUT_STARDATE, LAYOUT_KLINGON_STARDATE, LAYOUT_ROMULAN_STARDATE].indexOf(layout) >= 0) {
    return 'stardate';
  }

  if ([LAYOUT_TACTICAL, LAYOUT_KLINGON_TACTICAL, LAYOUT_ROMULAN_TACTICAL].indexOf(layout) >= 0) {
    return 'tactical';
  }

  if ([LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_ROMULAN_ENGINEERING].indexOf(layout) >= 0) {
    return 'engineering';
  }

  return null;
}

/**
 * The Mirrored switch a layout shares, by its message key.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return The switch's message key, or null for a layout with none.
 */
export function mirrorKeyFor(layout: number): string | null {
  const family = mirrorFamilyOf(layout);

  return family ? MIRROR_KEYS[family] : null;
}

/**
 * Whether a layout draws the two rail gauges.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return True for the three Transporters.
 */
export function hasGauges(layout: number): boolean {
  return [LAYOUT_TRANSPORTER, LAYOUT_KLINGON_TRANSPORTER, LAYOUT_ROMULAN_TRANSPORTER].indexOf(layout) >= 0;
}

/**
 * Whether a layout draws the power core.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return True for the three Engineerings.
 */
export function hasCore(layout: number): boolean {
  return [LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_ROMULAN_ENGINEERING].indexOf(layout) >= 0;
}

/**
 * The pick a look saves as, the layout times two and one more for its mirror.
 *
 * @param look The look.
 * @return The pick, 0 to 29.
 */
export function pickOf(look: Look): number {
  return look.layout * 2 + (look.mirrored ? 1 : 0);
}

/**
 * Whether the watch draws a look with its rail on the right. A layout with no mirrored frame never does.
 *
 * @param look The look.
 * @return True when the watch draws it mirrored.
 */
export function drawsMirrored(look: Look): boolean {
  return railRightOfPick(pickOf(look));
}

/**
 * A setup code's parts as a look.
 *
 * @param setup The parts, as decodeSetup gives them.
 * @return The look.
 */
export function lookOf(setup: Setup): Look {
  return {
    layout: layoutOfPick(setup.pick),
    mirrored: setup.pick % 2 === 1,
    theme: setup.theme,
    labels: setup.labels,
    gaugeLeft: setup.gaugeLeft,
    gaugeRight: setup.gaugeRight,
    core: setup.core,
    panels: setup.panels.slice(),
  };
}

/**
 * A look as a setup code's parts.
 *
 * @param look The look.
 * @return The parts, ready for encodeSetup.
 */
export function setupOf(look: Look): Setup {
  return {
    pick: pickOf(look),
    theme: look.theme,
    labels: look.labels,
    gaugeLeft: look.gaugeLeft,
    gaugeRight: look.gaugeRight,
    core: look.core,
    panels: look.panels.slice(),
  };
}

/**
 * A look as its setup code.
 *
 * @param look The look.
 * @return The code, such as "21,12,0,72,64,72|84,20,20,...".
 */
export function codeOf(look: Look): string {
  return encodeSetup(setupOf(look));
}

/** LCARS's setups as the framework's library reads and writes them. */
export const SETUP_CODES: SetupCodes<Look> = {
  count: SETUP_COUNT,
  nameMax: NAME_MAX,
  decode: (code) => {
    const setup = decodeSetup(code);

    return setup ? lookOf(setup) : null;
  },
  encode: codeOf,
};

/**
 * Whether two looks show the same on the watch. Only the parts the layout draws count, so a Stardate
 * look saved with one pair of gauges matches the same look with another pair, and a mirror saved as a
 * switch matches one saved in the pick.
 *
 * @param one A look.
 * @param other Another look.
 * @return True when the watch would draw them the same.
 */
export function sameLook(one: Look, other: Look): boolean {
  if (one.layout !== other.layout || drawsMirrored(one) !== drawsMirrored(other)) {
    return false;
  }

  if (one.theme !== other.theme || one.labels !== other.labels) {
    return false;
  }

  if (hasGauges(one.layout) && (one.gaugeLeft !== other.gaugeLeft || one.gaugeRight !== other.gaugeRight)) {
    return false;
  }

  if (hasCore(one.layout) && one.core !== other.core) {
    return false;
  }

  return one.panels.length === other.panels.length && one.panels.every((id, cell) => id === other.panels[cell]);
}

/**
 * A copy of a look, so a change to one never reaches another through a shared list.
 *
 * @param look The look.
 * @return Its copy.
 */
export function copyLook(look: Look): Look {
  return Object.assign({}, look, { panels: look.panels.slice() });
}
