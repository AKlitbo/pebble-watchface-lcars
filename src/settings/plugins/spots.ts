/**
 * Where a Plugin panel can go on a setup: the setup's look, and the cell a panel of a size starts from, first
 * open or over a cell the wearer tapped.
 */

import type { PanelSize } from '../../../paf/ts/readings/plugin-panels';
import { openAt } from '../model/apply';
import type { LcarsFace } from '../model/doc';
import { cellCount, cellsFor, gridFor, panelsOf } from '../model/geometry';
import type { Look } from '../model/look';
import { idOfNumber, shapeOfSize } from '../model/plugins';

/**
 * A setup's look.
 *
 * @param face The part.
 * @param layout The setup, or a list past the setups.
 * @return The look, or null for an empty setup or a list past the setups.
 */
export function lookAt(face: LcarsFace, layout: number): Look | null {
  const setup = layout >= 0 && layout < face.setups.length ? face.setups[layout] : null;

  return setup ? setup.look : null;
}

/**
 * Any id of the shape a size places at, which only decides the cells it covers.
 *
 * @param size The size.
 * @return The id.
 */
export function shapeId(size: PanelSize): number {
  return idOfNumber(shapeOfSize(size), 1);
}

/**
 * The cell a panel starts from to cover a cell the wearer tapped: the cell itself when it fits there, or else
 * the first start that covers it with every cell open, so a tall panel tapped onto a lower cell lands over it.
 *
 * @param look The setup's look.
 * @param id The panel's id, or any id of its shape.
 * @param at The cell tapped.
 * @return The start cell, or null when it does not fit over that cell.
 */
export function spotOverId(look: Look, id: number, at: number): number | null {
  if (openAt(look, id, at)) {
    return at;
  }

  const grid = gridFor(panelsOf(look.layout));

  for (let start = 0; start < cellCount(grid); start++) {
    const cells = cellsFor(id, start, grid);

    if (cells && cells.includes(at) && openAt(look, id, start)) {
      return start;
    }
  }

  return null;
}

/**
 * The cell a Plugin panel of a size starts from to cover a cell the wearer tapped.
 *
 * @param look The setup's look.
 * @param size The panel's size.
 * @param at The cell tapped.
 * @return The start cell, or null when it does not fit over that cell.
 */
export function spotOver(look: Look, size: PanelSize, at: number): number | null {
  return spotOverId(look, shapeId(size), at);
}
