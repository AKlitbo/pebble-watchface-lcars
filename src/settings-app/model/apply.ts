/**
 * Each change to LCARS's part as a plain function, so a spec runs it with no page.
 *
 * Every edit lands in the setup it names, and an edit to an empty setup is refused. A refused change
 * hands back the same part, so the page adds no undo step for it.
 */

import { deletePanel, duplicatePanel, savePanel, savePlace, secondCopy, tilePanel, tileSize } from '../../../paf/plugins/settings/app/plugins/library-edits';
import { libraryNotes } from '../../../paf/plugins/settings/app/library/library-words';
import { ROLE_NONE, cleanName } from '../../../paf/plugins/settings/app/library/role-library';
import { NUMBERS_FULL, placedLine } from '../../../paf/plugins/settings/app/plugins/model';
import { readoutOf } from '../build/catalogue';
import type { LibraryPanel, PanelTile } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import { LABELS_COUNT, NAME_MAX, SETUP_COUNT, THEME_COUNT, decodeSetup, nameFor } from './codec';
import { KLINGON_THEME, ROMULAN_THEME } from '../data/theme-colours.g';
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
  SHAPE_SINGLE,
  cellCount,
  cellsFor,
  cultureOf,
  gridFor,
  isPluginId,
  owners,
  panelsOf,
} from './geometry';
import type { Grid, Shape } from './geometry';
import type { Look } from './look';
import { FAMILY_LAYOUT, copyLook, familyOf, hasCore, hasGauges, lookOf, mirrorFamilyOf, setupOf } from './look';
import { moveUnique, sanitize } from './panels';
import { tryPlace } from './place';
import { idOfNumber, layoutIds, numbered, offEverywhere, offRemembered, panelOfId, placedIn, shapeOfSize, withoutPlugins } from './plugins';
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

  return culture === 'klingon' ? KLINGON_THEME : culture === 'romulan' ? ROMULAN_THEME : null;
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
 * the setup's own memory. For a family it has not left since the page opened, the Day setup takes the
 * watch's key and any other setup the family's default panels. So going from Stardate to Tactical and back
 * loses nothing, and one setup's move never hands its panels to another. Only the Day setup's move changes
 * what a family's key holds, since the watch reads the keys for the Day setup alone. The Day setup's gauges
 * and power core follow the same rule through the rails.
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
    // the family's key holds what the Day setup wore there, so any other setup starts the family on its
    // default panels rather than the Day setup's
    const fresh = index === face.day ? face.families[to] : presetFor(FAMILY_LAYOUT[to], 'default') || face.families[to];

    left[from] = look.panels.slice();
    moved.panels = (back || fresh).slice();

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
      // a Plugin panel goes on through placePanel, which numbers it, so a bare id would name no panel
      const next = inRange(change.id, ID_COUNT) && !isPluginId(change.id) ? tryPlace(panels, change.id, -1, change.cell, grid) : null;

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

/** The library's shared toast lines, worded for setups, so each names what changed as Gridlock's do. */
export const SETUP_NOTES = libraryNotes({ one: 'Setup', many: 'Setups' });

/**
 * The line the toast shows for a change that takes something away, worked out from the part before it, which
 * still holds the panel or the setup the line names.
 */
function noteFor(face: LcarsFace, change: Exclude<LcarsChange, PanelChange>): string | undefined {
  switch (change.type) {
    case 'clear': {
      const setup = inRange(change.setup, SETUP_COUNT) ? face.setups[change.setup] : null;
      // a cell a bigger panel covers names the panel starting above or beside it
      const start = setup ? owners(setup.look.panels, gridOf(setup.look))[change.cell] : -1;
      const id = setup && start >= 0 ? setup.look.panels[start] : undefined;
      const plugin = id === undefined ? undefined : panelOfId(face.library, id);
      const readout = id === undefined || plugin ? null : readoutOf(id);
      const name = plugin ? plugin.name : readout ? readout.name : null;

      return name ? SETUP_NOTES.removed(name) : undefined;
    }

    case 'preset':
      return 'Preset placed';

    case 'clearAll':
      return 'Panels cleared';

    case 'start': {
      const starter = STARTERS.find((each) => each.id === change.starter);

      return starter ? SETUP_NOTES.started(starter.name + ' Stardate') : undefined;
    }

    case 'copySetup':
      return SETUP_NOTES.copied(setupLabel(face, change.from));

    case 'clearSetup':
      return SETUP_NOTES.cleared;

    case 'importSetup':
      return SETUP_NOTES.took;

    default:
      return undefined;
  }
}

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

  return holds || index === ROLE_NONE ? Object.assign({}, face, { [role]: index }) : null;
}

/** The changes to the Plugin panel library and the plugin panels on the setups, which panel changes make. */
type PanelChange = Extract<LcarsChange, { type: 'placePanel' | 'addPanel' | 'replace' | 'takeOff' | 'savePanel' | 'savePlace' | 'deletePanel' | 'duplicatePanel' | 'library' }>;

/** The panel changes by type, for telling one apart from the setup changes. */
const PANEL_CHANGES: PanelChange['type'][] = ['placePanel', 'addPanel', 'replace', 'takeOff', 'savePanel', 'savePlace', 'deletePanel', 'duplicatePanel', 'library'];

/** Why a setup turns away a second copy of a panel, which would only show the same readings twice. */
export const ALREADY_ON = 'Already on this setup.';

/** Why a panel finds no open slot on the setup, in Gridlock's words. */
export const NO_ROOM_ON_WATCH = 'No room on the watch. Swap or remove a panel first.';

/** What the no room line adds for a panel bigger than one cell, since a smaller size might still fit. */
export const PICK_SMALLER = ' Or pick a smaller size.';

/**
 * Why a panel of a shape finds no open slot on the setup.
 *
 * @param shape The panel's shape.
 * @return The line.
 */
export function noRoomText(shape: Shape): string {
  return NO_ROOM_ON_WATCH + (shape === SHAPE_SINGLE ? '' : PICK_SMALLER);
}

/** Why a placed plugin panel keeps its size, since its cells are laid out for it. */
export const KEEPS_SIZE = 'A placed panel keeps its size. Take it off every setup to change it, or duplicate it.';

/**
 * What a setup is called: its own name, or its look's.
 *
 * @param face The part.
 * @param index The setup.
 * @return The name, or Setup N for an empty one.
 */
export function setupLabel(face: LcarsFace, index: number): string {
  const setup = face.setups[index];

  if (!setup) {
    return 'Setup ' + (index + 1);
  }

  return setup.name || nameFor(setupOf(setup.look));
}

/**
 * The first cell of a setup's look a shape can start from with every cell it covers open.
 *
 * @param look The look.
 * @param shapeId Any id of the shape, which only decides the cells it covers.
 * @return The cell, or -1 for none.
 */
export function firstOpenCell(look: Look, shapeId: number): number {
  const grid = gridOf(look);
  const owner = owners(look.panels, grid);

  for (let cell = 0; cell < cellCount(grid); cell++) {
    const cells = cellsFor(shapeId, cell, grid);

    if (cells && cells.every((each) => owner[each] < 0)) {
      return cell;
    }
  }

  return -1;
}

/**
 * Whether a cell is one a shape can start from with every cell it covers open.
 *
 * @param look The look.
 * @param shapeId Any id of the shape.
 * @param cell The cell.
 * @return True when it fits there.
 */
export function openAt(look: Look, shapeId: number, cell: number): boolean {
  const cells = cellsFor(shapeId, cell, gridOf(look));
  const owner = owners(look.panels, gridOf(look));

  return Boolean(cells && cells.every((each) => owner[each] < 0));
}

/**
 * Whether a setup already shows a panel, which a tap and a drop both turn away, as Gridlock does. A built-in
 * readout goes on a setup once, and so does a plugin panel or a complication. The clock's other size is no
 * copy, since placing it takes the place of the one there.
 *
 * @param face LCARS's part.
 * @param index The setup.
 * @param what A built-in readout's id, or a complication or plugin panel's tile.
 * @return True when the setup already has it.
 */
export function alreadyOn(face: LcarsFace, index: number, what: number | PanelTile): boolean {
  const setup = inRange(index, SETUP_COUNT) ? face.setups[index] : null;

  if (!setup) {
    return false;
  }

  if (typeof what === 'number') {
    return what !== ID_EMPTY && !isPluginId(what) && setup.look.panels.indexOf(what) >= 0;
  }

  return secondCopy(face.library, placedIn(face.library, setup.look.panels), what) !== null;
}

/**
 * Puts a tile on a cell of a setup. A plugin tile places its library panel, and a complication tile its
 * variation at the size, made when the library has none. The panel takes a watch number if it has none, and
 * goes on the way a palette tile does, over whatever it lands on.
 */
function placeTile(face: LcarsFace, index: number, tile: PanelTile, cell: number): Applied {
  const setup = inRange(index, SETUP_COUNT) ? face.setups[index] : null;
  const size = tileSize(face.library, tile);

  if (!setup || !size) {
    return { face };
  }

  if (alreadyOn(face, index, tile)) {
    return { face, note: ALREADY_ON };
  }

  const made = tilePanel(face.library, tile);

  if (!('panel' in made)) {
    return { face, note: made.note };
  }

  const held = numbered({ ...face, library: made.library }, made.panel);

  if (!held) {
    return { face, note: NUMBERS_FULL };
  }

  const look = setup.look;
  const grid = gridOf(look);
  const id = idOfNumber(shapeOfSize(size), held.number);
  const next = tryPlace(look.panels, id, -1, cell, grid);

  if (!next) {
    return { face };
  }

  const panels = sanitize(moveUnique(look.panels, next), grid);

  return { face: withLook(held.face, index, Object.assign(copyLook(look), { panels })) };
}

/** Puts one of the face's own readouts on a cell of a setup, as a drop off the palette does. */
function placeReadout(face: LcarsFace, index: number, id: number, cell: number): Applied {
  if (alreadyOn(face, index, id)) {
    return { face, note: ALREADY_ON };
  }

  const next = changed(face, { type: 'place', setup: index, id, cell });

  return { face: next || face };
}

/**
 * What a placed plugin panel's size note says, for a save that would change its size.
 *
 * @return The note.
 */
export function sizeNote(): string {
  return KEEPS_SIZE;
}

/** A panel with the number the library holds for its id, or none for a panel the library does not hold yet. */
function withPageNumber(library: readonly LibraryPanel[], panel: LibraryPanel): LibraryPanel {
  const held = library.find((each) => each.id === panel.id);
  const kept: LibraryPanel = { ...panel };

  delete kept.number;
  return held && held.number !== undefined ? { ...kept, number: held.number } : kept;
}

/**
 * A whole new library with every panel's number as the page holds it. A panel the page already has keeps its
 * number, and one new to it comes in with none, so a number brought in from another library never lands on a
 * number a placed panel holds.
 */
function keptNumbers(before: readonly LibraryPanel[], after: readonly LibraryPanel[]): LibraryPanel[] {
  return after.map((panel) => withPageNumber(before, panel));
}

/** Makes one change to the Plugin panel library or the plugin panels on a setup. */
function applyPanel(face: LcarsFace, change: PanelChange): Applied {
  switch (change.type) {
    case 'placePanel':
      return placeTile(face, change.setup, change.tile, change.cell);

    case 'addPanel': {
      const setup = inRange(change.setup, SETUP_COUNT) ? face.setups[change.setup] : null;
      const size = tileSize(face.library, change.tile);
      const cell = setup && size ? firstOpenCell(setup.look, idOfNumber(shapeOfSize(size), 1)) : -1;

      if (cell < 0) {
        return { face, note: setup && size ? noRoomText(shapeOfSize(size)) : undefined };
      }

      const placed = placeTile(face, change.setup, change.tile, cell);

      return placed.face !== face && change.note ? { ...placed, note: change.note } : placed;
    }

    // the old panel comes off first, so the new one can take its cells and a complication can trade one size
    // for another. a new panel the setup turns away leaves the old one where it was
    case 'replace': {
      const cleared = changed(face, { type: 'clear', setup: change.setup, cell: change.from });

      if (!cleared) {
        return { face };
      }

      const placed = typeof change.what === 'number' ? placeReadout(cleared, change.setup, change.what, change.cell) : placeTile(cleared, change.setup, change.what, change.cell);

      if (placed.face === cleared) {
        return { face, note: placed.note };
      }

      return change.note ? { ...placed, note: change.note } : placed;
    }

    case 'takeOff': {
      const setup = inRange(change.setup, SETUP_COUNT) ? face.setups[change.setup] : null;
      const panel = face.library.find((each) => each.id === change.panel);

      if (!setup || !panel || !setup.look.panels.some((id) => panelOfId(face.library, id) === panel)) {
        return { face };
      }

      const panels = setup.look.panels.map((id) => (panelOfId(face.library, id) === panel ? ID_EMPTY : id));

      return { face: withLook(face, change.setup, Object.assign(copyLook(setup.look), { panels })), note: SETUP_NOTES.removed(panel.name) };
    }

    // the cells find their panel by the number the page holds, so a saved panel keeps the library's number
    // whatever the editor's copy carries. a placed panel keeps its size while a saved list holds it, the same
    // lists the plugin pages call placed, and a resized one comes off the lists the page only remembers, since
    // a move back would give it cells laid out for its old size
    case 'savePanel': {
      const panel = withPageNumber(face.library, change.panel);
      const before = face.library.find((each) => each.id === panel.id);
      const saved = savePanel(face.library, layoutIds(face), panel, sizeNote);

      if (!saved.library) {
        return { face, note: saved.note };
      }

      const resized = before && before.size !== panel.size ? offRemembered(face, panel.id as string) : face;

      return { face: { ...resized, library: saved.library } };
    }

    case 'savePlace': {
      const save = (part: LcarsFace) => applyPanel(part, { type: 'savePanel', panel: change.panel });
      const place = (saved: LcarsFace) => placeTile(saved, change.setup, { kind: 'plugin', panel: change.panel.id as string }, change.cell);

      return savePlace(face, save, place, placedLine(change.panel.name, setupLabel(face, change.setup)));
    }

    // the panel goes off every list while the library still holds its number, so its cells can be found
    case 'deletePanel': {
      const deleted = deletePanel(face.library, change.id);

      if (!deleted.library) {
        return { face };
      }

      return { face: { ...offEverywhere(face, change.id), library: deleted.library as LibraryPanel[] }, note: deleted.note };
    }

    case 'duplicatePanel': {
      const copied = duplicatePanel(face.library, change.id);

      return copied.library ? { face: { ...face, library: copied.library }, note: copied.note } : { face, note: copied.note };
    }

    // a panel the new library leaves out comes off every list first, while its number still finds its cells
    case 'library': {
      const gone = face.library.filter((panel) => panel.id && !change.library.some((each) => each.id === panel.id));
      const off = gone.reduce((part, panel) => offEverywhere(part, panel.id as string), face);

      return { face: { ...off, library: keptNumbers(face.library, change.library) }, note: change.note };
    }

    default:
      return { face };
  }
}

/** The change made, or null when it is refused. */
function changed(face: LcarsFace, change: Exclude<LcarsChange, PanelChange>): LcarsFace | null {
  if (change.type === 'role') {
    return giveRole(face, change.role, change.setup);
  }

  if (!inRange(change.setup, SETUP_COUNT)) {
    return null;
  }

  const setup = face.setups[change.setup];

  // a new look keeps the setup's own name, so a wearer who named it does not have to type it again
  const kept = setup ? setup.name : '';

  switch (change.type) {
    case 'start':
      return STARTERS.some((starter) => starter.id === change.starter) ? withSetup(face, change.setup, { name: kept, look: starterLook(change.starter as Style) }) : null;

    case 'copySetup': {
      const from = inRange(change.from, SETUP_COUNT) && change.from !== change.setup ? face.setups[change.from] : null;

      return from ? withSetup(face, change.setup, { name: kept, look: copyLook(from.look) }) : null;
    }

    case 'importSetup': {
      const decoded = decodeSetup(change.code.trim());

      if (!decoded) {
        return null;
      }

      // a pasted code can hold a big panel where the watch would not draw it, or a mirror on a layout
      // with no mirrored frame, so it is corrected the way the watch would draw it
      const imported = lookOf(decoded);

      // a pasted code's Plugin panels name another phone's numbers, so they read as empty here, and a rail
      // can only hold the face's own readouts
      imported.panels = sanitize(withoutPlugins(imported.panels), gridOf(imported));
      imported.gaugeLeft = isPluginId(imported.gaugeLeft) ? DEFAULT_GAUGE_LEFT : imported.gaugeLeft;
      imported.gaugeRight = isPluginId(imported.gaugeRight) ? DEFAULT_GAUGE_RIGHT : imported.gaugeRight;
      imported.core = isPluginId(imported.core) ? DEFAULT_CORE : imported.core;
      imported.mirrored = imported.mirrored && mirrorFamilyOf(imported.layout) !== null;
      return withSetup(face, change.setup, { name: kept, look: imported });
    }

    case 'clearSetup': {
      // the watch always wears a Day setup, so it has to go to another one first
      if (!setup || change.setup === face.day) {
        return null;
      }

      const cleared = withSetup(face, change.setup, null);

      cleared.night = face.night === change.setup ? ROLE_NONE : face.night;
      cleared.quiet = face.quiet === change.setup ? ROLE_NONE : face.quiet;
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
      const name = cleanName(change.name, NAME_MAX);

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

    // the rails draw the face's own readouts, so a Plugin panel id is no gauge
    case 'gauge':
      return inRange(change.id, ID_COUNT) && !isPluginId(change.id) ? withLook(face, change.setup, Object.assign(copyLook(look), change.side === 'left' ? { gaugeLeft: change.id } : { gaugeRight: change.id })) : null;

    case 'core':
      return inRange(change.id, ID_COUNT) && !isPluginId(change.id) ? withLook(face, change.setup, Object.assign(copyLook(look), { core: change.id })) : null;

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
  if ((PANEL_CHANGES as string[]).includes(change.type)) {
    return applyPanel(face, change as PanelChange);
  }

  if (change.type === 'place' && alreadyOn(face, change.setup, change.id)) {
    return { face, note: ALREADY_ON };
  }

  const next = changed(face, change as Exclude<LcarsChange, PanelChange>);

  if (!next) {
    return { face };
  }

  const note = noteFor(face, change as Exclude<LcarsChange, PanelChange>);

  return note ? { face: next, note } : { face: next };
}
