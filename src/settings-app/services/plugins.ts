/**
 * The rules for Plugin panels in LCARS's part: how a placed panel's id names its library panel, and which
 * lists the readings budget counts. The settings plugin's numbered panels do the numbering, the taking off,
 * and the stores over the lists named here.
 *
 * A placed Plugin panel is saved as an id, 108 to 171, that holds its shape and its watch number. Inside
 * the page each library panel that sits anywhere keeps its watch number in `number`, 1 to 16, and its cells
 * hold the id for that number, so every rule the face's own panels follow, such as a swap or a big panel
 * covering the cells under it, works on a Plugin panel unchanged.
 */

import { numberedPanels } from '../../../paf/plugins/settings/app/plugins/numbered-panels';
import type { PanelLists } from '../../../paf/plugins/settings/app/plugins/numbered-panels';
import type { PanelControls } from '../../../paf/plugins/settings/app/plugins/ports';
import type { PanelSize } from '../../../paf/ts/readings/plugin-panels';
import type { LcarsFace, SavedSetup } from '../models/doc';
import { ID_EMPTY, SHAPE_FULL, SHAPE_SINGLE, SHAPE_TALL, SHAPE_WIDE, isPluginId, pluginId, pluginNumber, shapeOf } from '../models/geometry';
import type { Shape } from '../models/geometry';
import type { Family } from './setup-look';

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

/** A setup with its look's panels passed through a change. */
function setupWith(setup: SavedSetup, panels: number[]): SavedSetup {
  return { ...setup, look: { ...setup.look, panels } };
}

/** A setup with its look's panels and the families it keeps for the visit passed through a change. */
function setupAllWith(setup: SavedSetup, change: (cells: number[]) => number[]): SavedSetup {
  const moved = setupWith(setup, change(setup.look.panels));
  const before = setup.left;

  if (!before) {
    return moved;
  }

  const left: SavedSetup['left'] = {};

  (Object.keys(before) as Family[]).forEach((family) => {
    left[family] = change(before[family] || []);
  });

  return { ...moved, left };
}

/**
 * Where LCARS's part keeps its lists of cells: the five setups' looks, in the plugin pages' order, then what
 * each setup keeps of the families it left while the page is open. A save writes the looks alone. A panel on a
 * list a setup only keeps holds on to its number, so moving back never brings in another panel. The family keys
 * the Day setup does not write hold no Plugin panels, so they are no list of these.
 */
const LCARS_LISTS: PanelLists<LcarsFace> = {
  numberOf: (cell) => (isPluginId(cell) ? pluginNumber(cell) + 1 : null),
  withNumber: (cell, number) => idOfNumber(shapeOf(cell), number),
  sizeOf: (cell) => SHAPE_SIZES[shapeOf(cell)],
  // a big panel's covered cells are already empty, so emptying the cell it starts from is all it takes
  removed: ID_EMPTY,
  dropped: ID_EMPTY,
  // the watch kept each panel's header, border, and colours, which LCARS draws in its own look, so a rebuilt
  // library comes back at the defaults the editor saves
  controls: LCARS_CONTROLS,
  mapLists: (face, change) => ({ ...face, setups: face.setups.map((setup) => (setup ? setupAllWith(setup, change) : null)) }),
  saved: (face) => ({ looks: face.setups.map((setup) => (setup ? setup.look.panels : [])), more: [] }),
  mapSaved: (face, change) => ({ ...face, setups: face.setups.map((setup) => (setup ? setupWith(setup, change(setup.look.panels)) : null)) }),
};

/** The numbered panel rules over LCARS's lists, which apply, the save, and the plugin pages share. */
export const PANELS = numberedPanels(LCARS_LISTS);
