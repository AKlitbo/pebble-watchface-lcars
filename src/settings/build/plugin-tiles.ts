/**
 * The palette's Complications and Plugins chips: the five complications and the library's plugin panels at the
 * open size tab, each greyed with its reason when it cannot go on, by the same rules the Plugins page and the
 * picker use.
 */

import { budgetOf } from '../../../paf/plugins/settings/app/plugins/budget';
import { showsComplication } from '../../../paf/plugins/settings/app/plugins/library-edits';
import { complicationPanel, complicationReason, newComplicationPanel, tileReason } from '../../../paf/plugins/settings/app/plugins/model';
import { ASSIGN_IT, complicationIs, isAssigned, stampedTile } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { LibraryPanel, PanelTile } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PanelCatalogue, PanelDef } from '../../../paf/ts/readings/plugin-panels';
import type { LcarsFace } from '../model/doc';
import { gridFor, panelsOf, spanOf } from '../model/geometry';
import type { Shape } from '../model/geometry';
import type { Look } from '../model/look';
import { SHAPE_SIZES, idOfNumber, layoutIds, placedIn } from '../model/plugins';
import { ALL, COMPLICATIONS, NO_ROOM, PLUGINS } from './palette';

/** One complication or plugin panel tile. */
export interface PanelTileView {
  key: string;
  title: string;
  /** A second line, such as Plugin panel. */
  line: string;
  /** What a screen reader says for it, when the title is cut short. */
  spoken?: string;
  /** What it places. */
  tile: PanelTile;
  /** The panel its picture draws: the library's own, or a stand in for a complication with none at the size. */
  panel: PanelDef;
  /** Whether the open setup already wears it. */
  placed: boolean;
  /** Why it is greyed, or undefined for a tile that places. */
  reason?: string;
}

/** What the tiles read beside the open setup's look. */
export interface PanelTilesInput {
  face: LcarsFace;
  look: Look;
  catalogue: PanelCatalogue;
  /** How many readings the last write took. */
  readings: number;
}

/**
 * The library's tiles under a chip at a shape: the complications under Complications, the plugin panels under
 * Plugins, and both under All, which shows them after the face's own readouts as Gridlock's does. A
 * complication the Pebble app has nothing assigned to is greyed with where to assign it, since it would place
 * an empty panel.
 *
 * @param input The part, the open setup's look, the phone's picks, and the readings in use.
 * @param shape The size tab's shape.
 * @param chip The chip.
 * @return The tiles, or none for a chip of the face's own readouts.
 */
export function panelTilesFor(input: PanelTilesInput, shape: Shape, chip: string): PanelTileView[] {
  if (chip === ALL) {
    return [...panelTilesFor(input, shape, COMPLICATIONS), ...panelTilesFor(input, shape, PLUGINS)];
  }

  const { face, look, catalogue } = input;
  const size = SHAPE_SIZES[shape];
  const placed = placedIn(face.library, look.panels);
  const budget = budgetOf(face.library, layoutIds(face), input.readings);
  const grid = gridFor(panelsOf(look.layout));
  const span = spanOf(shape);
  // a shape bigger than the layout's grid, such as a wide panel on Engineering's one column, goes nowhere on it
  const noRoom = span.cols > grid.cols || span.rows > grid.rows ? NO_ROOM : undefined;

  if (chip === COMPLICATIONS) {
    return [1, 2, 3, 4, 5].map((number) => {
      const panel = complicationPanel(face.library, number, size) || newComplicationPanel(face.library, number, size, '');
      const on = showsComplication(face.library, placed, number);
      const is = complicationIs(catalogue, number);
      // the tile is narrow, so it shows C1 and the full name is what a screen reader says
      const view: PanelTileView = { key: 'c' + number, title: 'C' + number + ' · ' + is, line: '', spoken: 'Complication ' + number + ', ' + is, tile: stampedTile(catalogue, number, size), panel, placed: on };
      const reason = !isAssigned(catalogue, number) ? ASSIGN_IT : on ? undefined : noRoom || complicationReason(face.library, number, size, budget);

      return reason ? { ...view, reason } : view;
    });
  }

  if (chip === PLUGINS) {
    return face.library
      .filter((panel) => panel.complication === undefined && panel.id && panel.size === size)
      .map((panel) => {
        const on = placed.includes(panel.id as string);
        const view: PanelTileView = { key: 'p' + panel.id, title: panel.name, line: 'Plugin panel', tile: { kind: 'plugin', panel: panel.id as string }, panel, placed: on };
        const reason = on ? undefined : noRoom || tileReason(panel, budget);

        return reason ? { ...view, reason } : view;
      });
  }

  return [];
}

/**
 * An id of a tile's shape, which a drag over the watch measures the cells it would cover by. The panel takes
 * its own number only once it lands.
 *
 * @param shape The tile's shape.
 * @return The id.
 */
export function measureId(shape: Shape): number {
  return idOfNumber(shape, 1);
}

/**
 * The panel a tile's picture draws while it is dragged: its library panel, or for a complication its variation
 * at the size, or a stand in when the library has none yet.
 *
 * @param library The library.
 * @param tile The tile.
 * @return The panel, or null for a plugin tile whose panel the library lacks.
 */
export function tilePicturePanel(library: readonly LibraryPanel[], tile: PanelTile): PanelDef | null {
  if (tile.kind === 'plugin') {
    return library.find((panel) => panel.id === tile.panel) || null;
  }

  return complicationPanel(library, tile.complication, tile.size) || newComplicationPanel(library, tile.complication, tile.size, '');
}
