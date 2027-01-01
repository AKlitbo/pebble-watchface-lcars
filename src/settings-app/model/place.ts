/**
 * Where a panel may land on a layout's grid, and what the grid becomes when it does.
 *
 * A drop off the palette replaces what it lands on. A drag from one panel to another trades places,
 * and a trade that would push a big panel somewhere it does not fit is refused whole.
 */

import { ID_EMPTY, areaOf, cellsFor, colOf, owners, rowOf, slotAt } from './geometry';
import type { Grid } from './geometry';

/**
 * Work out what the panels would become, or null when the move is not allowed.
 *
 * A drop off the palette replaces whatever it lands on, all of it, so a single readout dropped on
 * part of a big panel takes the whole panel out. A drag from one panel to another trades places
 * instead. Each readout it lands on moves by the same step the other way, so swapping two singles,
 * or a wide panel with the row under it, both come out as the eye expects, and so does a trade
 * between two areas, which moves each readout by the same areas too. A readout that would not
 * fit where the trade sends it refuses the whole move rather than being dropped or placed badly, so
 * the whole candidate arrangement is checked rather than just the panel under the pointer.
 *
 * @param slots The current values, one a cell.
 * @param id What is being dragged.
 * @param from The cell it came from, or -1 from the palette.
 * @param to The cell it is being dropped on.
 * @param grid The grid.
 * @return The new values, or null to refuse the drop.
 */
export function tryPlace(slots: number[], id: number, from: number, to: number, grid: Grid): number[] | null {
  const landing = cellsFor(id, to, grid);

  if (!landing) {
    return null;
  }

  if (from === to) {
    return slots.slice();
  }

  const next = slots.slice();

  if (from >= 0) {
    clearPiece(next, from, grid);
  }

  // what sits under the landing cells, by the cell each one starts from
  const under = owners(next, grid);
  const hit: number[] = [];

  landing.forEach((cell) => {
    if (under[cell] >= 0 && hit.indexOf(under[cell]) < 0) {
      hit.push(under[cell]);
    }
  });

  const hitIds = hit.map((slot) => next[slot]);

  hit.forEach((slot) => {
    clearPiece(next, slot, grid);
  });

  next[to] = id;

  if (from < 0) {
    return next;
  }

  const stepArea = areaOf(from, grid) - areaOf(to, grid);
  const stepCol = colOf(from, grid) - colOf(to, grid);
  const stepRow = rowOf(from, grid) - rowOf(to, grid);

  for (let i = 0; i < hit.length; i++) {
    const dest = slotAt(colOf(hit[i], grid) + stepCol, rowOf(hit[i], grid) + stepRow, grid, areaOf(hit[i], grid) + stepArea);
    const cells = dest >= 0 ? cellsFor(hitIds[i], dest, grid) : null;
    const taken = owners(next, grid);

    if (!cells || cells.some((cell) => taken[cell] >= 0)) {
      return null;
    }

    next[dest] = hitIds[i];
  }

  return next;
}

/** Empties every cell the readout starting at a cell fills. */
function clearPiece(slots: number[], slot: number, grid: Grid): void {
  const cells = cellsFor(slots[slot], slot, grid) || [slot];

  cells.forEach((cell) => {
    slots[cell] = ID_EMPTY;
  });
}
