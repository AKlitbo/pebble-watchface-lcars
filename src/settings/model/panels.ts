/**
 * Each layout's panel values as the text the watch reads, and the corrections the watch makes to them.
 *
 * The Stardate layout keeps its four panels on four message keys, each the catalogue id written as text,
 * which is what the watch's enum settings expect off the wire. Tactical keeps its twelve picks, and
 * Engineering its six, in one key each as a list of ids with commas between, such as
 * "84,20,20,20,23,20,0,1,85,20,20,20", in cell order. The watch reads that list one cell at a time from
 * the front, and the parser here makes the same calls so the page never shows a different face from the
 * watch.
 */

import { ID_COUNT, ID_EMPTY, ONCE_GROUPS, cellCount, onceGroup, owners } from './geometry';
import type { Grid } from './geometry';

/** Read a slot id out of a hidden input's text, falling back to empty. */
export function parseId(text: string | null | undefined): number {
  const n = parseInt(text || '', 10);

  return isNaN(n) || n < 0 ? ID_EMPTY : n;
}

/** An id as text, ready for the input it lives in. */
export function formatId(id: number): string {
  return String(id);
}

/**
 * A layout's picks out of the text the watch reads, a list of ids with commas between.
 *
 * The picks are read in order, the way the watch reads them. A list that runs out, or holds anything
 * but numbers and commas, leaves the rest of the cells empty rather than guessing at them. A list
 * longer than the grid gives its first picks, and the rest are never read.
 *
 * @param text The saved list, such as "84,20,20,20,23,20,0,1,85,20,20,20".
 * @param grid The layout's grid.
 * @return One pick a cell, corrected.
 */
export function parseList(text: string | null | undefined, grid: Grid): number[] {
  const source = text || '';
  const picks: number[] = [];
  let cursor = 0;
  let readable = true;

  for (let cell = 0; cell < cellCount(grid); cell++) {
    const digits = readable ? /^[0-9]+/.exec(source.slice(cursor)) : null;

    if (!digits) {
      readable = false;
      picks.push(ID_EMPTY);
      continue;
    }

    // a number the catalogue has no readout for reads as empty, the same as on the watch
    const id = parseInt(digits[0], 10);

    picks.push(id < ID_COUNT ? id : ID_EMPTY);
    cursor += digits[0].length;

    if (source.charAt(cursor) !== ',') {
      readable = false;
    }

    cursor++;
  }

  return sanitize(picks, grid);
}

/**
 * A list layout's picks as the text the watch reads, every cell written out.
 *
 * @param picks One pick a cell.
 * @return The list, such as "84,20,20,20,23,20,0,1,85,20,20,20".
 */
export function formatList(picks: number[]): string {
  return picks.map(formatId).join(',');
}

/**
 * Keep only the newest clock and the newest date, after a drop.
 *
 * Each goes on the face once, in either size, so dropping the other size of it takes the place of
 * the one already on. The model turns away a drop of the same size, which is already on. The copy in
 * a cell that did not hold it before the drop is the one kept, and any other copy is cleared. A drop
 * that left a copy only where it already was changes nothing.
 *
 * @param before The picks before the drop.
 * @param after The picks after it.
 * @return The picks after it, with one clock and one date at most.
 */
export function moveUnique(before: number[], after: number[]): number[] {
  const out = after.slice();

  ONCE_GROUPS.forEach(function (group) {
    const cells = out.map(function (pick, cell) { return group.indexOf(pick) >= 0 ? cell : -1; }).filter(function (cell) { return cell >= 0; });

    if (cells.length < 2) {
      return;
    }

    const fresh = cells.filter(function (cell) { return before[cell] !== out[cell]; });
    const keep = fresh.length > 0 ? fresh[0] : cells[0];

    cells.forEach(function (cell) {
      if (cell !== keep) {
        out[cell] = ID_EMPTY;
      }
    });
  });

  return out;
}

/**
 * Fix up a set of panel values that came from somewhere untrusted.
 *
 * A stored value or a hand-edited store can hold a big pick in a cell that cannot show one, which
 * would render as a labelled panel with nothing in it, or a pick in a cell a bigger one covers. The
 * firmware makes the same correction, so this is only about the builder showing the truth. Each
 * cell keeps a value only when a readout starts there, and every other cell is saved as empty. The
 * clock and the date are kept once each in either size, the first copy in cell order the shape rules
 * keep, and only where the grid places them.
 *
 * @param slots The values, one a cell.
 * @param grid The grid.
 * @return One value a cell, corrected.
 */
export function sanitize(slots: number[], grid: Grid): number[] {
  const count = cellCount(grid);
  const out = slots.slice(0, count);

  while (out.length < count) {
    out.push(ID_EMPTY);
  }

  // a copy only counts once the shape rules keep it, so a first copy that does not fit leaves the
  // next one standing, the same call the watch makes
  const kept = owners(out, grid);
  const seen: number[] = [];

  for (let slot = 0; slot < count; slot++) {
    const group = onceGroup(out[slot]);

    if (kept[slot] === slot && group >= 0) {
      if (seen.indexOf(group) >= 0) {
        out[slot] = ID_EMPTY;
      } else {
        seen.push(group);
      }
    }
  }

  const owner = owners(out, grid);

  for (let slot = 0; slot < count; slot++) {
    if (owner[slot] !== slot) {
      out[slot] = ID_EMPTY;
    }
  }

  return out;
}
