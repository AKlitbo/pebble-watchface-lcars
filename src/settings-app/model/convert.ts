/**
 * Reads LCARS's part of the Doc out of the settings the phone keeps, converting a Clay page's saved
 * setups into the settings app's.
 *
 * On the Clay page the day look is whatever the page holds, and the five rows are snapshots saved from
 * it. In the settings app the day look is one of the setups. So the first open finds the row that holds
 * the look the watch wears by day, or makes room for it, and keeps the Night and Quiet Time rows where
 * they are. The watch has to go on wearing exactly what it wore, so the ordinary keys always win: the
 * Day setup is the look they hold, whatever the library says.
 */

import { ROLE_NONE } from '../../../paf/plugins/settings/app/library/role-library';
import { LIBRARY_VERSION_DAY, NO_SETUP, readDay, readLibrary, rebuildFromCodes, setupsOf } from '../../../paf/plugins/settings/app/library/setup-library';
import { LABELS_COUNT, SETUP_COUNT, THEME_COUNT, decodeSetup } from './codec';
import { DEFAULT_CORE, DEFAULT_GAUGE_LEFT, DEFAULT_GAUGE_RIGHT, DEFAULT_LABELS, DEFAULT_PICK, DEFAULT_SLOTS, DEFAULT_THEME, LOOK_DEFAULTS } from './defaults';
import { PIN_KEY } from './doc';
import type { LcarsFace, SavedSetup } from './doc';
import { ID_COUNT, ID_EMPTY, LAYOUT_COUNT, SLOT_KEYS, STARDATE_GRID, gridFor, isPluginId, layoutOfPick } from './geometry';
import type { Family, Look, MirrorFamily } from './look';
import { FAMILY_LAYOUT, MIRROR_KEYS, SETUP_CODES, familyOf, mirrorFamilyOf, sameLook } from './look';
import { parseList, sanitize } from './panels';
import { readChoice, readText, unwrap } from '../../../paf/plugins/settings/app/store/values';
import { readSwitch } from './values';

/**
 * The night schedule a 2.1.1 watch runs when the wearer never set it: At Sunset & Sunrise, with 18:00 and
 * 06:00 standing in until the weather brings the sun's times. The settings app opens on Never with 21:00 and
 * 07:00, and these are the values that keep a wearer moving from the Clay page on the schedule they had.
 */
export const CLAY_NIGHT_SCHEDULE: Record<string, string> = {
  APPEARANCE_NIGHT_MODE: '1',
  APPEARANCE_NIGHT_START: '36',
  APPEARANCE_NIGHT_END: '12',
};

/** Whether the saved library was written by the Clay page, or is not there at all, rather than by the settings app. */
function fromClayPage(values: Record<string, unknown>): boolean {
  try {
    const parsed = JSON.parse(readText(values, 'APPEARANCE_SETUPS', '') || '{}');

    return !parsed || parsed.v !== LIBRARY_VERSION_DAY;
  } catch (error) {
    return true;
  }
}

/**
 * The saved settings with the night schedule as the settings app should open on it, for a phone moving from
 * the Clay page.
 *
 * Swap Day & Night Setups, which 2.1.1 called Night Comes, went from At Sunset & Sunrise to Never. While a
 * Night setup is saved, a key the phone never saved takes the value the watch used for it, so the page opens
 * on the schedule the watch runs and the next save writes it as the wearer's own. Opening on Never there would stop the night look on the first save.
 *
 * With no Night setup the schedule does nothing. The Clay page saved every row whether the wearer touched it
 * or not, so a schedule still on all three of its old defaults was never picked, and it is taken off so the
 * page opens on the new defaults. The first save then writes those, and nothing on the watch changes, since it
 * has no Night setup to swap to. The settings app saves every row too, which is why that only happens while
 * the library is still the Clay page's, and why a Never the wearer kept is never read as missing.
 *
 * @param values The settings the phone keeps, some still wrapped as `{ value }`.
 * @return The same values when there is nothing to do, or a copy with the schedule filled in or taken off.
 */
export function withClayNightSchedule(values: Record<string, unknown>): Record<string, unknown> {
  const keys = Object.keys(CLAY_NIGHT_SCHEDULE);
  const saved = (key: string) => unwrap(values[key]);

  if (!fromClayPage(values)) {
    return values;
  }

  if (!decodeSetup(readText(values, 'APPEARANCE_NIGHT_SETUP', NO_SETUP))) {
    const untouched = keys.every((key) => saved(key) !== undefined && String(saved(key)).trim() === CLAY_NIGHT_SCHEDULE[key]);

    if (!untouched) {
      return values;
    }

    const cleared = { ...values };

    keys.forEach((key) => delete cleared[key]);
    return cleared;
  }

  const missing = keys.filter((key) => saved(key) === undefined);

  if (missing.length === 0) {
    return values;
  }

  const filled = { ...values };

  missing.forEach((key) => {
    filled[key] = CLAY_NIGHT_SCHEDULE[key];
  });

  return filled;
}

/** A family that keeps its panels as one list. */
export type ListFamily = Exclude<Family, 'stardate'>;

/** Each list family's message key. */
export const LIST_KEYS = {
  tactical: 'APPEARANCE_SLOTS_TACTICAL',
  engineering: 'APPEARANCE_SLOTS_ENGINEERING',
  transporter: 'APPEARANCE_SLOTS_TRANSPORTER',
  klingonTransporter: 'APPEARANCE_SLOTS_KLINGON_TRANSPORTER',
} as const satisfies Record<ListFamily, string>;

/** What the ordinary keys hold: the day look, and everything the day look does not use. */
export interface DayKeys {
  look: Look;
  families: Record<Family, number[]>;
  mirrors: Record<MirrorFamily, boolean>;
  rails: { gaugeLeft: number; gaugeRight: number; core: number };
}

/** What the first open made of the saved settings. */
export interface Converted {
  face: LcarsFace;
  /** The setup the day look was written over because all five were full, or ROLE_NONE. */
  replaced: number;
}

/**
 * The look the watch wears by day, and the rest of the ordinary keys, read the way the watch reads them.
 *
 * A pick past the layouts reads as Stardate. An odd pick, from before the Mirrored switches, reads as
 * its plain layout mirrored. The panels of every family are read and corrected the way the watch
 * corrects them, so a big panel in a cell it cannot start from reads as empty.
 *
 * @param values The settings the phone keeps.
 * @return The day look and the other families' panels, switches, and rails.
 */
export function readDayKeys(values: Record<string, unknown>): DayKeys {
  const pick = readChoice(values, 'APPEARANCE_LAYOUT', LAYOUT_COUNT * 2, DEFAULT_PICK);
  const layout = layoutOfPick(pick);
  const mirrors: Record<MirrorFamily, boolean> = {
    stardate: readSwitch(values, MIRROR_KEYS.stardate, false),
    tactical: readSwitch(values, MIRROR_KEYS.tactical, false),
    engineering: readSwitch(values, MIRROR_KEYS.engineering, false),
  };
  const mirrorFamily = mirrorFamilyOf(layout);
  const slots = SLOT_KEYS.map((key, slot) => readChoice(values, key, ID_COUNT, DEFAULT_SLOTS[slot]));
  const list = (family: ListFamily): number[] => parseList(readText(values, LIST_KEYS[family], LOOK_DEFAULTS[LIST_KEYS[family]]), gridFor(FAMILY_LAYOUT[family]));
  const families: Record<Family, number[]> = {
    stardate: sanitize(slots, STARDATE_GRID),
    tactical: list('tactical'),
    engineering: list('engineering'),
    transporter: list('transporter'),
    klingonTransporter: list('klingonTransporter'),
  };
  const rails = {
    gaugeLeft: readChoice(values, 'APPEARANCE_GAUGE_LEFT', ID_COUNT, DEFAULT_GAUGE_LEFT),
    gaugeRight: readChoice(values, 'APPEARANCE_GAUGE_RIGHT', ID_COUNT, DEFAULT_GAUGE_RIGHT),
    core: readChoice(values, 'APPEARANCE_ENGINEERING_CORE', ID_COUNT, DEFAULT_CORE),
  };
  const look: Look = {
    layout,
    // the watch draws an odd pick mirrored as well as the family's switch, and a layout with no switch
    // never mirrored
    mirrored: mirrorFamily !== null && (pick % 2 === 1 || mirrors[mirrorFamily]),
    theme: readChoice(values, 'APPEARANCE_THEME', THEME_COUNT, DEFAULT_THEME),
    labels: readChoice(values, 'APPEARANCE_BAR_LABELS', LABELS_COUNT, DEFAULT_LABELS),
    gaugeLeft: rails.gaugeLeft,
    gaugeRight: rails.gaugeRight,
    core: rails.core,
    panels: families[familyOf(layout)].slice(),
  };

  // the day look's own switch is written from the look, so it holds what the watch draws. that keeps a
  // part read back after its first save the same as the part that saved it
  if (mirrorFamily !== null) {
    mirrors[mirrorFamily] = look.mirrored;
  }

  return { look, families, mirrors, rails };
}

/**
 * Every family's panels with the Plugin panels taken off. The page keeps the family keys only to write them
 * back, and a Plugin panel there would hold a watch number and count against the readings for a list the watch
 * never draws. A big Plugin panel's covered cells are already empty, so emptying the cell it starts from is
 * all it takes.
 *
 * @param families The panels as read.
 * @return A copy holding the face's own readouts only.
 */
function withoutPluginPanels(families: Record<Family, number[]>): Record<Family, number[]> {
  const out = { ...families };

  (Object.keys(out) as Family[]).forEach((family) => {
    out[family] = out[family].map((id) => (isPluginId(id) ? ID_EMPTY : id));
  });

  return out;
}

/**
 * The setup the day look goes into when no setup holds it: the first empty one, or else the last one
 * with no job.
 *
 * Five setups and two other jobs always leave one with no job, so the last setup is only the answer
 * when every setup holds one.
 *
 * @param setups The setups.
 * @param night The Night setup.
 * @param quiet The Quiet Time setup.
 * @return The setup to use, and whether it held a look the day look goes over.
 */
function roomFor(setups: (SavedSetup | null)[], night: number, quiet: number): { index: number; over: boolean } {
  const empty = setups.indexOf(null);

  if (empty >= 0) {
    return { index: empty, over: false };
  }

  for (let index = SETUP_COUNT - 1; index >= 0; index--) {
    if (index !== night && index !== quiet) {
      return { index, over: true };
    }
  }

  return { index: SETUP_COUNT - 1, over: true };
}

/**
 * Reads LCARS's part of the Doc from the saved settings, converting a Clay page's library on the way.
 *
 * The Day setup is found by comparing each setup with the day look as looks, so a mirror saved as a
 * switch matches one saved in the pick. The first that matches takes Day, and a setup can hold Day and
 * Night at once. A version 2 library keeps its Day setup while that setup still matches. When nothing
 * matches, the day look goes into the first empty setup. A version 2 Day setup with no other job takes
 * the day look in its own place, since the ordinary keys are what the watch is wearing. With every setup
 * full, it goes over the last one with no job, so a saved look is the one thing that can be lost and
 * the watch's day look never is.
 *
 * Night and Quiet Time stay on the setups the library names, and each keeps its code, so the role keys
 * the next save writes are the text the watch already holds.
 *
 * @param values The settings the phone keeps, some still wrapped as `{ value }`.
 * @return The part, and which setup the day look had to replace.
 */
export function convert(values: Record<string, unknown>): Converted {
  const keys = readDayKeys(values);
  const raw = readText(values, 'APPEARANCE_SETUPS', '');
  const read = readLibrary(raw, SETUP_CODES);
  const savedDay = readDay(raw, read);
  const library = rebuildFromCodes(read, readText(values, 'APPEARANCE_NIGHT_SETUP', NO_SETUP), readText(values, 'APPEARANCE_QUIET_SETUP', NO_SETUP), SETUP_CODES);
  const setups: (SavedSetup | null)[] = setupsOf(library, SETUP_CODES);
  const holdsDay = (index: number): boolean => {
    const setup = index === ROLE_NONE ? null : setups[index];

    return Boolean(setup && sameLook(setup.look, keys.look));
  };
  // a library brought back from the role codes was empty, so it never names a Day setup
  let day = holdsDay(savedDay) ? savedDay : ROLE_NONE;
  let replaced = ROLE_NONE;

  if (day === ROLE_NONE) {
    day = setups.findIndex((setup, index) => holdsDay(index));
  }

  if (day === ROLE_NONE && savedDay !== ROLE_NONE && savedDay !== library.night && savedDay !== library.quiet) {
    // a version 2 Day setup that went out of step with the ordinary keys, as after a backup that brought
    // only some of them, takes their look in its own place
    const kept = setups[savedDay];

    setups[savedDay] = { name: kept ? kept.name : '', look: keys.look };
    day = savedDay;
  }

  if (day === ROLE_NONE) {
    const room = roomFor(setups, library.night, library.quiet);

    setups[room.index] = { name: '', look: keys.look };
    day = room.index;
    replaced = room.over ? room.index : ROLE_NONE;
  }

  return {
    face: { setups, day, night: library.night, quiet: library.quiet, families: withoutPluginPanels(keys.families), mirrors: keys.mirrors, rails: keys.rails, library: [], pin: readText(values, PIN_KEY, '0') === '1' },
    replaced,
  };
}
