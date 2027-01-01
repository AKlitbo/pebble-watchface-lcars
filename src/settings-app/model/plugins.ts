/**
 * The rules for Plugin panels in LCARS's part: how a placed panel's id names its library panel, which
 * lists the readings budget counts, and how a panel is numbered, taken off, and left out of a code that
 * leaves this phone.
 *
 * A placed Plugin panel is saved as an id, 108 to 171, that holds its shape and its watch number. Inside
 * the page each library panel that sits anywhere keeps its watch number in `number`, 1 to 16, and its cells
 * hold the id for that number, so every rule the face's own panels follow, such as a swap or a big panel
 * covering the cells under it, works on a Plugin panel unchanged. The save hands the numbers out again and
 * writes each cell from what it handed out, so the codes and READINGS_PANELS always name the same panel.
 */

import { PANEL_NUMBERS } from '../../../paf/plugins/settings/app/plugins/model';
import type { LibraryPanel } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PanelControls } from '../../../paf/plugins/settings/app/plugins/ports';
import type { PanelSize } from '../../../paf/ts/readings/plugin-panels';
import type { LcarsFace, SavedSetup } from './doc';
import { ID_EMPTY, SHAPE_FULL, SHAPE_SINGLE, SHAPE_TALL, SHAPE_WIDE, isPluginId, pluginId, pluginNumber, shapeOf } from './geometry';
import type { Shape } from './geometry';
import { FAMILIES, familyOf } from './look';
import type { Family, Look } from './look';

/** The size a Plugin panel takes at each shape, the strings the library and the editor keep. */
export const SHAPE_SIZES: Record<Shape, PanelSize> = {
  [SHAPE_SINGLE]: '1x2',
  [SHAPE_TALL]: '2x2',
  [SHAPE_WIDE]: '1x4',
  [SHAPE_FULL]: '2x4',
};

/**
 * The plugin editor's look controls LCARS leaves out. The watch draws every Plugin panel in the theme, with its
 * bar and the reading's name, so a header, a border, or a colour picked on the page would change nothing.
 */
export const LCARS_CONTROLS: PanelControls = { header: false, border: false, colours: false };

/**
 * How many fields a Plugin panel shows at each shape, the watch's plugin_id_room. A tall panel holds three
 * while a wide one holds two, since a tall one stacks its rows and a wide one only has one row to share.
 */
export const SHAPE_ROOM: Record<Shape, number> = {
  [SHAPE_SINGLE]: 1,
  [SHAPE_TALL]: 3,
  [SHAPE_WIDE]: 2,
  [SHAPE_FULL]: 3,
};

/**
 * The shape a Plugin panel size is placed at.
 *
 * @param size The library panel's size.
 * @return Its shape.
 */
export function shapeOfSize(size: PanelSize): Shape {
  return (Object.keys(SHAPE_SIZES) as Shape[]).find((shape) => SHAPE_SIZES[shape] === size) || SHAPE_SINGLE;
}

/**
 * The library panel a placed id stands for: the one holding the id's watch number.
 *
 * @param library The library.
 * @param id A cell's id.
 * @return The panel, or undefined for an id that is not a Plugin panel's or names a number no panel holds.
 */
export function panelOfId(library: readonly LibraryPanel[], id: number): LibraryPanel | undefined {
  if (!isPluginId(id)) {
    return undefined;
  }

  const number = pluginNumber(id) + 1;

  return library.find((panel) => panel.number === number);
}

/**
 * The id a library panel is saved under at a shape.
 *
 * @param shape The shape it is placed at.
 * @param number Its watch number, 1 to 16.
 * @return The id.
 */
export function idOfNumber(shape: Shape, number: number): number {
  return pluginId(shape, number - 1);
}

/**
 * Any id of a shape, which only decides the cells a panel covers. A dragged tile measures the cells by it, and a
 * panel takes its own number only once it lands.
 *
 * @param shape The shape.
 * @return The id.
 */
export function shapeId(shape: Shape): number {
  return idOfNumber(shape, 1);
}

/** Every list a setup holds while the page is open: its look's panels, then what it left on other families. */
function setupLists(setup: SavedSetup | null): number[][] {
  if (!setup) {
    return [];
  }

  const left = setup.left ? (Object.keys(setup.left) as Family[]).map((family) => setup.left?.[family] || []) : [];

  return [setup.look.panels, ...left];
}

/**
 * The families whose watch key a save writes from the families list rather than from the Day setup: every
 * family but the Day setup's own, in the order the watch's keys list them.
 *
 * @param face The part.
 * @return The families.
 */
export function sparedFamilies(face: LcarsFace): Family[] {
  const day = face.setups[face.day];
  const own = day ? familyOf(day.look.layout) : null;

  return FAMILIES.filter((family) => family !== own);
}

/**
 * Every list a save writes, in the order the plugin pages count looks: the five setups, an empty one as no
 * panels, then the family lists the Day setup does not write. A list names a Plugin panel only by its
 * number, so each one keeps its panels' numbers and readings, the spare ones too.
 *
 * @param face The part.
 * @return The lists of ids.
 */
export function savedLists(face: LcarsFace): number[][] {
  return [...face.setups.map((setup) => (setup ? setup.look.panels : [])), ...sparedFamilies(face).map((family) => face.families[family])];
}

/**
 * The library ids a list of cells places, each once, in cell order.
 *
 * @param library The library.
 * @param panels The cells.
 * @return The ids.
 */
export function placedIn(library: readonly LibraryPanel[], panels: readonly number[]): string[] {
  const ids: string[] = [];

  panels.forEach((id) => {
    const panel = panelOfId(library, id);

    if (panel && panel.id && !ids.includes(panel.id)) {
      ids.push(panel.id);
    }
  });

  return ids;
}

/**
 * Every saved list's placed Plugin panels by library id, as the plugin pages and the readings budget count them.
 *
 * @param face The part.
 * @return One list of ids for each list savedLists gives.
 */
export function layoutIds(face: LcarsFace): string[][] {
  return savedLists(face).map((panels) => placedIn(face.library, panels));
}

/** The watch numbers some list in the page holds, saved or only remembered, with the panel holding each. */
function numbersInUse(face: LcarsFace): Map<number, string> {
  const used = new Map<number, string>();
  const lists = [...face.setups.flatMap(setupLists), ...Object.values(face.families)];

  lists.forEach((panels) =>
    panels.forEach((id) => {
      const panel = panelOfId(face.library, id);

      if (panel && panel.id && panel.number !== undefined) {
        used.set(panel.number, panel.id);
      }
    })
  );

  return used;
}

/**
 * The part with a library panel holding a watch number, ready to be placed. A panel that sits somewhere
 * keeps its number. One that sits nowhere keeps the number it was read with while no other panel holds it,
 * so a panel placed again on a reopened page reads the slots it had, and otherwise takes the lowest free one.
 * A number a setup only remembers from a family it left counts as held, so moving back never brings in
 * another panel.
 *
 * @param face The part.
 * @param id The library panel's id.
 * @return The part and the panel's number, or null when every number is held by another panel.
 */
export function numbered(face: LcarsFace, id: string): { face: LcarsFace; number: number } | null {
  const panel = face.library.find((each) => each.id === id);

  if (!panel) {
    return null;
  }

  const used = numbersInUse(face);

  if (panel.number !== undefined && (used.get(panel.number) === undefined || used.get(panel.number) === id)) {
    return { face, number: panel.number };
  }

  for (let number = 1; number <= PANEL_NUMBERS; number++) {
    if (!used.has(number)) {
      const library = face.library.map((each) => (each.id === id ? { ...each, number } : each.number === number ? withoutNumber(each) : each));

      return { face: { ...face, library }, number };
    }
  }

  return null;
}

/** A library panel with its number let go, as one that sits nowhere gives it up to the panel taking it. */
function withoutNumber(panel: LibraryPanel): LibraryPanel {
  const rest = { ...panel };

  delete rest.number;
  return rest;
}

/**
 * A list's cells with every Plugin panel emptied. A code going to another phone leaves them out, since its
 * numbers would name that phone's panels, and so does a code pasted in from one.
 *
 * @param panels The cells.
 * @return The cells, each Plugin panel as Empty.
 */
export function withoutPlugins(panels: readonly number[]): number[] {
  return panels.map((id) => (isPluginId(id) ? ID_EMPTY : id));
}

/**
 * A list's cells with every Plugin panel whose number no library panel holds emptied, which is how the page
 * reads a list after the library was lost or a list came in from somewhere else. The watch would find no
 * record to draw for such a number, so it shows nothing there either.
 *
 * @param panels The cells.
 * @param library The library.
 * @return The cells.
 */
export function keptPlugins(panels: readonly number[], library: readonly LibraryPanel[]): number[] {
  return panels.map((id) => (isPluginId(id) && !panelOfId(library, id) ? ID_EMPTY : id));
}

/** A list's cells with one library panel's cells emptied. */
function emptied(panels: readonly number[], library: readonly LibraryPanel[], id: string): number[] {
  return panels.map((cell) => (panelOfId(library, cell)?.id === id ? ID_EMPTY : cell));
}

/**
 * The part with a library panel taken off every setup, every family list, and every family a setup
 * remembers, so no list names a number the library is about to lose. A big panel's covered cells are already
 * empty, so emptying the cell it starts from is all it takes.
 *
 * @param face The part.
 * @param id The library panel's id.
 * @return The part.
 */
export function offEverywhere(face: LcarsFace, id: string): LcarsFace {
  const off = (panels: readonly number[]) => emptied(panels, face.library, id);
  const setups = face.setups.map((setup) => {
    if (!setup) {
      return null;
    }

    const left: SavedSetup['left'] = {};

    (Object.keys(setup.left || {}) as Family[]).forEach((family) => {
      left[family] = off(setup.left?.[family] || []);
    });

    return { ...setup, look: { ...setup.look, panels: off(setup.look.panels) }, left };
  });
  const families = { ...face.families };

  FAMILIES.forEach((family) => {
    families[family] = off(face.families[family]);
  });

  return { ...face, setups, families };
}

/**
 * The part with a library panel taken off the lists the page only remembers and never saves: each family a
 * setup left, and the Day setup's own family list, which the Day setup's panels stand in for on the watch. A
 * panel whose size changes comes off them, since a move back would give it cells laid out for its old size.
 *
 * @param face The part.
 * @param id The library panel's id.
 * @return The part.
 */
export function offRemembered(face: LcarsFace, id: string): LcarsFace {
  const off = (panels: readonly number[]) => emptied(panels, face.library, id);
  const setups = face.setups.map((setup) => {
    if (!setup || !setup.left) {
      return setup;
    }

    const left: SavedSetup['left'] = {};

    (Object.keys(setup.left) as Family[]).forEach((family) => {
      left[family] = off(setup.left?.[family] || []);
    });

    return { ...setup, left };
  });
  const day = face.setups[face.day];
  const families = { ...face.families };

  if (day) {
    families[familyOf(day.look.layout)] = off(families[familyOf(day.look.layout)]);
  }

  return { ...face, setups, families };
}

/**
 * Each placed Plugin panel's size by its watch number, read off the lists, for rebuilding a library the
 * phone lost from what the watch kept. The first list to place a number decides its size.
 *
 * @param lists The lists of ids.
 * @return The sizes, by watch number.
 */
export function sizesByNumber(lists: readonly (readonly number[])[]): Record<number, PanelSize> {
  const sizes: Record<number, PanelSize> = {};

  lists.forEach((panels) =>
    panels.forEach((id) => {
      const number = isPluginId(id) ? pluginNumber(id) + 1 : 0;

      if (number && sizes[number] === undefined) {
        sizes[number] = SHAPE_SIZES[shapeOf(id)];
      }
    })
  );

  return sizes;
}

/**
 * A look's cells with each Plugin panel written under the number a save handed out, so the code and
 * READINGS_PANELS name the same panel.
 *
 * @param look The look.
 * @param library The library, with the numbers the page holds.
 * @param numbers The numbers the save handed out, by library id.
 * @return The look with its cells rewritten.
 */
export function lookNumbered(look: Look, library: readonly LibraryPanel[], numbers: Record<string, number>): Look {
  return { ...look, panels: listNumbered(look.panels, library, numbers) };
}

/**
 * A list's cells with each Plugin panel written under the number a save handed out. A panel the save handed
 * no number reads as Empty, which only happens to one the save could not fit.
 *
 * @param panels The cells.
 * @param library The library, with the numbers the page holds.
 * @param numbers The numbers the save handed out, by library id.
 * @return The cells.
 */
export function listNumbered(panels: readonly number[], library: readonly LibraryPanel[], numbers: Record<string, number>): number[] {
  return panels.map((id) => {
    const panel = panelOfId(library, id);

    if (!isPluginId(id)) {
      return id;
    }

    const number = panel && panel.id ? numbers[panel.id] : undefined;

    return number === undefined ? ID_EMPTY : idOfNumber(shapeOf(id), number);
  });
}
