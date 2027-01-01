/**
 * Each change to LCARS's part as a plain function, so a spec runs it with no page.
 *
 * Every edit lands in the setup it names, and an edit to an empty setup is refused. A refused change
 * hands back the same part, so the page adds no undo step for it.
 */

import { LABELS_COUNT, THEME_COUNT, cleanName, decodeSetup } from './codec';
import { DEFAULT_CORE, DEFAULT_GAUGE_LEFT, DEFAULT_GAUGE_RIGHT, DEFAULT_LABELS, DEFAULT_THEME } from './defaults';
import type { LcarsChange, LcarsFace, Role, SavedSetup, Style } from './doc';
import {
  ID_COUNT,
  ID_EMPTY,
  LAYOUT_COUNT,
  LAYOUT_ENGINEERING,
  LAYOUT_KLINGON_ENGINEERING,
  LAYOUT_KLINGON_ORBIT,
  LAYOUT_KLINGON_STARDATE,
  LAYOUT_KLINGON_TACTICAL,
  LAYOUT_KLINGON_TRANSPORTER,
  LAYOUT_ORBIT,
  LAYOUT_ROMULAN_ENGINEERING,
  LAYOUT_ROMULAN_ORBIT,
  LAYOUT_ROMULAN_STARDATE,
  LAYOUT_ROMULAN_TACTICAL,
  LAYOUT_ROMULAN_TRANSPORTER,
  LAYOUT_STARDATE,
  LAYOUT_TACTICAL,
  LAYOUT_TRANSPORTER,
  cellCount,
  cellsFor,
  cultureOf,
  gridFor,
  owners,
  panelsOf,
} from './geometry';
import type { Grid } from './geometry';
import { NONE, SETUP_COUNT } from './library';
import type { Look } from './look';
import { FAMILY_LAYOUT, copyLook, familyOf, hasCore, hasGauges, lookOf, mirrorFamilyOf } from './look';
import { moveUnique, sanitize } from './panels';
import { tryPlace } from './place';
import { presetFor } from './presets';

/** What one change did: the new part, and the toast's line, if any. */
export interface Applied {
  face: LcarsFace;
  note?: string;
}

/** Each frame style's layouts, by the name they share: Stardate, Tactical, Engineering, Transporter, and Orbit. */
export const STYLE_LAYOUTS: Record<Style, number[]> = {
  starfleet: [LAYOUT_STARDATE, LAYOUT_TACTICAL, LAYOUT_ENGINEERING, LAYOUT_TRANSPORTER, LAYOUT_ORBIT],
  klingon: [LAYOUT_KLINGON_STARDATE, LAYOUT_KLINGON_TACTICAL, LAYOUT_KLINGON_ENGINEERING, LAYOUT_KLINGON_TRANSPORTER, LAYOUT_KLINGON_ORBIT],
  romulan: [LAYOUT_ROMULAN_STARDATE, LAYOUT_ROMULAN_TACTICAL, LAYOUT_ROMULAN_ENGINEERING, LAYOUT_ROMULAN_TRANSPORTER, LAYOUT_ROMULAN_ORBIT],
};

/** The starters Replace With offers besides a copy, one for each frame style's Stardate. */
export const STARTERS: { id: Style; name: string }[] = [
  { id: 'starfleet', name: 'Starfleet' },
  { id: 'klingon', name: 'Klingon' },
  { id: 'romulan', name: 'Romulan' },
];

/**
 * A frame style's own theme: Klingon at Klingon Replica's number and Romulan at Romulan Replica's, or
 * null for Starfleet, which has none.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return The theme its frame style leads with, or null.
 */
export function ownTheme(layout: number): number | null {
  const culture = cultureOf(layout);

  return culture === 'klingon' ? 12 : culture === 'romulan' ? 14 : null;
}

/**
 * The theme a look takes when it moves between layouts, as the Clay page's Layout picker does. Moving
 * into a Klingon or Romulan layout puts on its own theme. Moving between the two swaps one's own theme
 * for the other's, and moving back to Starfleet puts back the theme from before, or Classic when there
 * is none, each only while the look still wears the theme it was given. A theme the wearer picked stays.
 */
function themeAfter(before: number, after: number, theme: number, themeBefore: number | undefined): number {
  const was = ownTheme(before);
  const own = ownTheme(after);

  if (own !== null && was === null) {
    return own;
  }

  if (own !== null && own !== was && theme === was) {
    return own;
  }

  if (own === null && was !== null && theme === was) {
    return themeBefore === undefined ? DEFAULT_THEME : themeBefore;
  }

  return theme;
}

/**
 * A layout's frame style.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return Starfleet, Klingon, or Romulan.
 */
export function styleOf(layout: number): Style {
  const culture = cultureOf(layout);

  return culture === null ? 'starfleet' : culture;
}

/** The grid a look's panels sit on. */
function gridOf(look: Look): Grid {
  return gridFor(panelsOf(look.layout));
}

/** The part with one setup swapped for another. */
function withSetup(face: LcarsFace, index: number, setup: SavedSetup | null): LcarsFace {
  const setups = face.setups.slice();

  setups[index] = setup;
  return Object.assign({}, face, { setups });
}

/** The part with one setup's look changed, keeping its name and what it remembers. */
function withLook(face: LcarsFace, index: number, look: Look): LcarsFace {
  const setup = face.setups[index];

  return withSetup(face, index, Object.assign({ name: '' }, setup, { look }));
}

/**
 * Moves a setup's look to another layout. Its theme follows the frame style, and its mirror goes on a
 * layout with no mirrored frame.
 *
 * A move to another panel family keeps the panels it leaves on the setup, and takes the new family's from
 * the setup's own memory, or from the watch's key for a family it has not left since the page opened. So
 * going from Stardate to Tactical and back loses nothing, and one setup's move never hands its panels to
 * another. Only the Day setup's move changes what a family's key holds, since the watch reads the keys for
 * the Day setup alone. The Day setup's gauges and power core follow the same rule through the rails.
 */
function moveTo(face: LcarsFace, index: number, setup: SavedSetup, layout: number): LcarsFace {
  const look = setup.look;
  const from = familyOf(look.layout);
  const to = familyOf(layout);
  const moved = copyLook(look);
  const left = Object.assign({}, setup.left);
  let families = face.families;

  if (from !== to) {
    const back = left[to];

    left[from] = look.panels.slice();
    moved.panels = (back || face.families[to]).slice();

    if (index === face.day) {
      families = Object.assign({}, face.families, { [from]: look.panels.slice() });
    }
  }

  // the Day setup's gauges and core ride the ordinary keys, which hold what the watch shows for them on a
  // layout the Day setup does not draw them on. so it takes them from there on moving onto one that draws
  // them, and leaves its own there on moving off one, as a family's panels do
  let rails = face.rails;

  if (index === face.day) {
    if (hasGauges(layout) && !hasGauges(look.layout)) {
      moved.gaugeLeft = face.rails.gaugeLeft;
      moved.gaugeRight = face.rails.gaugeRight;
    } else if (hasGauges(look.layout) && !hasGauges(layout)) {
      rails = Object.assign({}, rails, { gaugeLeft: look.gaugeLeft, gaugeRight: look.gaugeRight });
    }

    if (hasCore(layout) && !hasCore(look.layout)) {
      moved.core = face.rails.core;
    } else if (hasCore(look.layout) && !hasCore(layout)) {
      rails = Object.assign({}, rails, { core: look.core });
    }
  }

  moved.layout = layout;
  moved.mirrored = mirrorFamilyOf(layout) !== null && look.mirrored;
  moved.theme = themeAfter(look.layout, layout, look.theme, setup.themeBefore);

  // the theme worn before moving onto a culture's layout is kept until the setup leaves the cultures
  const entering = ownTheme(look.layout) === null && ownTheme(layout) !== null;
  const leaving = ownTheme(look.layout) !== null && ownTheme(layout) === null;
  const next: SavedSetup = { name: setup.name, look: moved, left };

  if (entering) {
    next.themeBefore = look.theme;
  } else if (!leaving && setup.themeBefore !== undefined) {
    next.themeBefore = setup.themeBefore;
  }

  return withSetup(Object.assign({}, face, { families, rails }), index, next);
}

/** Whether a number is a whole one from 0 up to the count. */
function inRange(value: number, count: number): boolean {
  return Number.isInteger(value) && value >= 0 && value < count;
}

/** A starter's look: its frame style's Stardate in its own theme, on the default panels. */
function starterLook(style: Style): Look {
  const layout = STYLE_LAYOUTS[style][0];
  const own = ownTheme(layout);

  return {
    layout,
    mirrored: false,
    theme: own === null ? DEFAULT_THEME : own,
    labels: DEFAULT_LABELS,
    gaugeLeft: DEFAULT_GAUGE_LEFT,
    gaugeRight: DEFAULT_GAUGE_RIGHT,
    core: DEFAULT_CORE,
    panels: (presetFor(FAMILY_LAYOUT.stardate, 'default') || []).slice(),
  };
}

/** The panels after a change, corrected as the watch corrects them, or null to refuse it. */
function panelsAfter(look: Look, change: LcarsChange): number[] | null {
  const grid = gridOf(look);
  const panels = look.panels;

  switch (change.type) {
    case 'place': {
      const next = inRange(change.id, ID_COUNT) ? tryPlace(panels, change.id, -1, change.cell, grid) : null;

      return next ? sanitize(moveUnique(panels, next), grid) : null;
    }

    case 'swap': {
      const owner = owners(panels, grid);
      const next = owner[change.from] === change.from ? tryPlace(panels, panels[change.from], change.from, change.to, grid) : null;

      return next ? sanitize(moveUnique(panels, next), grid) : null;
    }

    case 'clear': {
      const start = owners(panels, grid)[change.cell];
      const cells = start >= 0 ? cellsFor(panels[start], start, grid) || [start] : null;

      if (!cells) {
        return null;
      }

      return panels.map((id, cell) => (cells.indexOf(cell) >= 0 ? ID_EMPTY : id));
    }

    case 'preset': {
      const preset = presetFor(panelsOf(look.layout), change.preset);

      return preset ? sanitize(preset.slice(), grid) : null;
    }

    case 'clearAll': {
      const empty: number[] = [];

      while (empty.length < cellCount(grid)) {
        empty.push(ID_EMPTY);
      }

      return empty;
    }

    default:
      return null;
  }
}

/** The lines the toast shows for the changes that take something away. */
const NOTES: Partial<Record<LcarsChange['type'], string>> = {
  clear: 'Panel removed',
  preset: 'Preset placed',
  clearAll: 'Panels cleared',
  start: 'Setup replaced',
  copySetup: 'Setup copied',
  clearSetup: 'Setup cleared',
  importSetup: 'Setup imported',
};

/**
 * Gives a job to a setup. Day always needs a setup that holds a look, so it can only be handed to
 * another one. Night and Quiet Time can be handed to none.
 */
function giveRole(face: LcarsFace, role: Role, index: number): LcarsFace | null {
  const holds = inRange(index, SETUP_COUNT) && face.setups[index] !== null;

  // a job given to the setup that already does it changes nothing, so it takes no undo step
  if (face[role] === index) {
    return null;
  }

  if (role === 'day') {
    return holds ? Object.assign({}, face, { day: index }) : null;
  }

  return holds || index === NONE ? Object.assign({}, face, { [role]: index }) : null;
}

/** The change made, or null when it is refused. */
function changed(face: LcarsFace, change: LcarsChange): LcarsFace | null {
  if (change.type === 'role') {
    return giveRole(face, change.role, change.setup);
  }

  if (!inRange(change.setup, SETUP_COUNT)) {
    return null;
  }

  const setup = face.setups[change.setup];

  switch (change.type) {
    case 'start':
      return STARTERS.some((starter) => starter.id === change.starter) ? withSetup(face, change.setup, { name: '', look: starterLook(change.starter as Style) }) : null;

    case 'copySetup': {
      const from = inRange(change.from, SETUP_COUNT) && change.from !== change.setup ? face.setups[change.from] : null;

      return from ? withSetup(face, change.setup, { name: '', look: copyLook(from.look) }) : null;
    }

    case 'importSetup': {
      const decoded = decodeSetup(change.code.trim());

      if (!decoded) {
        return null;
      }

      // a pasted code can hold a big panel where the watch would not draw it, or a mirror on a layout
      // with no mirrored frame, so it is corrected the way the watch would draw it
      const imported = lookOf(decoded);

      imported.panels = sanitize(imported.panels, gridOf(imported));
      imported.mirrored = imported.mirrored && mirrorFamilyOf(imported.layout) !== null;
      return withSetup(face, change.setup, { name: '', look: imported });
    }

    case 'clearSetup': {
      // the watch always wears a Day setup, so it has to go to another one first
      if (!setup || change.setup === face.day) {
        return null;
      }

      const cleared = withSetup(face, change.setup, null);

      cleared.night = face.night === change.setup ? NONE : face.night;
      cleared.quiet = face.quiet === change.setup ? NONE : face.quiet;
      return cleared;
    }

    default:
      break;
  }

  if (!setup) {
    return null;
  }

  const look = setup.look;

  switch (change.type) {
    case 'rename': {
      const name = cleanName(change.name);

      // a name that trims back to the one it has, such as a space typed on the end, takes no undo step
      return name === setup.name ? null : withSetup(face, change.setup, Object.assign({}, setup, { name }));
    }

    case 'layout':
      return inRange(change.layout, LAYOUT_COUNT) ? moveTo(face, change.setup, setup, change.layout) : null;

    case 'style':
      return STYLE_LAYOUTS[change.style] ? moveTo(face, change.setup, setup, STYLE_LAYOUTS[change.style][STYLE_LAYOUTS[styleOf(look.layout)].indexOf(look.layout)]) : null;

    case 'mirror':
      return mirrorFamilyOf(look.layout) !== null ? withLook(face, change.setup, Object.assign(copyLook(look), { mirrored: change.on })) : null;

    case 'theme':
      return inRange(change.theme, THEME_COUNT) ? withLook(face, change.setup, Object.assign(copyLook(look), { theme: change.theme })) : null;

    case 'labels':
      return inRange(change.labels, LABELS_COUNT) ? withLook(face, change.setup, Object.assign(copyLook(look), { labels: change.labels })) : null;

    case 'gauge':
      return inRange(change.id, ID_COUNT) ? withLook(face, change.setup, Object.assign(copyLook(look), change.side === 'left' ? { gaugeLeft: change.id } : { gaugeRight: change.id })) : null;

    case 'core':
      return inRange(change.id, ID_COUNT) ? withLook(face, change.setup, Object.assign(copyLook(look), { core: change.id })) : null;

    default: {
      const panels = panelsAfter(look, change);
      const moved = panels !== null && panels.some((id, cell) => id !== look.panels[cell]);

      // a drop that leaves every panel where it was is refused, so it takes no undo step
      return moved ? withLook(face, change.setup, Object.assign(copyLook(look), { panels })) : null;
    }
  }
}

/**
 * Makes one change to LCARS's part.
 *
 * @param face The part as it stands.
 * @param change The change.
 * @return The new part, or the same one for a change that was refused, with the toast's line.
 */
export function applyChange(face: LcarsFace, change: LcarsChange): Applied {
  const next = changed(face, change);

  if (!next) {
    return { face };
  }

  const note = NOTES[change.type];

  return note ? { face: next, note } : { face: next };
}
