/**
 * What a drag or a tap on the Build page does to the open setup, as plain functions over the model, so a
 * spec runs every drop with no page.
 *
 * A panel lands in the cell it starts from, the cell the watch keeps it in. A big panel let go over any
 * cell it would cover snaps to the start that puts it nearest the pointer, so a wide panel let go over the
 * right column still lands across the row. Every drop becomes one of the model's own changes, place, swap,
 * or clear, and the model decides whether it takes, so the page never shows a drop the watch would refuse.
 */

import type { PanelTile } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import { ALREADY_ON, alreadyOn, applyChange, firstOpenCell, noRoomText, openAt } from '../model/apply';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { ID_EMPTY, ONCE_GROUPS, cellCount, cellsFor, gridFor, owners, panelsOf, shapeOf } from '../model/geometry';
import type { Look } from '../model/look';
import { pieceBox } from './cells';
import type { Box } from './cells';

/**
 * What is being dragged or was tapped: a palette tile by its readout, or the panel starting at a cell. A
 * complication or plugin panel tile also carries what it places, and its id is any id of its shape, which only
 * measures the cells it covers, since the panel takes its own number once it lands.
 */
export type DragSource = { kind: 'tile'; id: number; tile?: PanelTile } | { kind: 'cell'; cell: number };

/** Where a drag would land: the cell the panel would start from, and whether the model takes it there. */
export interface Landing {
  cell: number;
  ok: boolean;
}

/** What a tap on the watch does: the panel whose sheet opens, or the open cell the picker opens on. */
export interface Tapped {
  /** The cell a panel starts from whose sheet opens, or -1 for none. */
  sheet: number;
  /** The open cell the picker opens on, or -1 for none. */
  pick: number;
}

/**
 * The open setup's look, or null for an empty setup, which the Build page has nothing to draw for.
 *
 * @param face LCARS's part of the Doc.
 * @param open The setup open in the builder.
 * @return Its look, or null.
 */
export function openLook(face: LcarsFace, open: number): Look | null {
  const setup = face.setups[open];

  return setup ? setup.look : null;
}

/**
 * The cell a panel would start from when let go over a cell. Of every start whose panel would cover that
 * cell, it takes the one whose panel's middle sits nearest the pointer.
 *
 * @param look The open setup's look.
 * @param id The readout being dropped.
 * @param over The cell under the pointer.
 * @param pointer The pointer, in watch pixels.
 * @param boxes The layout's cell boxes.
 * @return The start cell, or -1 when the panel cannot cover that cell from any start.
 */
export function landingCell(look: Look, id: number, over: number, pointer: { x: number; y: number }, boxes: Box[]): number {
  const grid = gridFor(panelsOf(look.layout));
  let best = -1;
  let bestDistance = Infinity;

  for (let start = 0; start < cellCount(grid); start++) {
    const cells = cellsFor(id, start, grid);
    const box = cells && cells.indexOf(over) >= 0 ? pieceBox(boxes, cells) : null;

    if (!box) {
      continue;
    }

    const distance = Math.hypot(box.x + box.w / 2 - pointer.x, box.y + box.h / 2 - pointer.y);

    if (distance < bestDistance) {
      best = start;
      bestDistance = distance;
    }
  }

  return best;
}

/**
 * The readout a source carries.
 *
 * @param look The open setup's look.
 * @param source The tile or the placed panel.
 * @return Its id, or Empty for a cell with nothing starting there.
 */
export function sourceId(look: Look, source: DragSource): number {
  return source.kind === 'tile' ? source.id : look.panels[source.cell] === undefined ? ID_EMPTY : look.panels[source.cell];
}

/**
 * The change letting go of a source makes.
 *
 * A tile let go over a cell places it there. A placed panel let go over another cell swaps it with what is
 * there, or moves it into an empty spot. A placed panel let go off the watch clears it. Anything else, such
 * as a tile let go off the watch or a panel let go back where it started, changes nothing.
 *
 * @param open The setup open in the builder.
 * @param source What was let go.
 * @param inside Whether it was let go over the watch.
 * @param landing The cell it would start from, or -1 for none.
 * @return The change, or null for none.
 */
export function dropChange(open: number, source: DragSource, inside: boolean, landing: number): LcarsChange | null {
  if (source.kind === 'cell' && !inside) {
    return { type: 'clear', setup: open, cell: source.cell };
  }

  if (!inside || landing < 0) {
    return null;
  }

  if (source.kind === 'tile') {
    return source.tile ? { type: 'placePanel', setup: open, tile: source.tile, cell: landing } : { type: 'place', setup: open, id: source.id, cell: landing };
  }

  return landing === source.cell ? null : { type: 'swap', setup: open, from: source.cell, to: landing };
}

/**
 * Whether the model takes a change. A refused change hands back the same part.
 *
 * @param face LCARS's part of the Doc.
 * @param change The change.
 * @return True when it would change something.
 */
export function takes(face: LcarsFace, change: LcarsChange): boolean {
  return applyChange(face, change).face !== face;
}

/**
 * Where a drag over the watch would land and whether it would take, for the watch to light the cells.
 *
 * @param face LCARS's part of the Doc.
 * @param open The setup open in the builder.
 * @param source What is being dragged.
 * @param over The cell under the pointer, or -1 for the frame.
 * @param pointer The pointer, in watch pixels.
 * @param boxes The layout's cell boxes.
 * @return The landing, or null when the pointer is over no cell the panel can cover.
 */
export function landingAt(face: LcarsFace, open: number, source: DragSource, over: number, pointer: { x: number; y: number }, boxes: Box[]): Landing | null {
  const look = openLook(face, open);

  if (!look || over < 0) {
    return null;
  }

  const cell = landingCell(look, sourceId(look, source), over, pointer, boxes);

  if (cell < 0) {
    return null;
  }

  // a placed panel still over the cell it came from goes back there, which changes nothing and is no refusal
  if (source.kind === 'cell' && cell === source.cell) {
    return { cell, ok: true };
  }

  const change = dropChange(open, source, true, cell);

  return { cell, ok: change !== null && takes(face, change) };
}

/**
 * The cell a panel covering a cell starts from.
 *
 * @param look The open setup's look.
 * @param cell Any cell the panel covers.
 * @return The cell it starts from, or -1 for an empty cell.
 */
export function ownerOf(look: Look, cell: number): number {
  const owner = owners(look.panels, gridFor(panelsOf(look.layout)));

  return owner[cell] === undefined ? -1 : owner[cell];
}

/** Something the Build page holds for one setup on one layout, such as a waiting swap, with where it was made. */
export interface Held<T> {
  /** The stay it was made on, from visitKey. */
  at: string;
  value: T;
}

/**
 * Where something held was made: the open setup and its layout, as one key.
 *
 * @param open The setup open in the builder.
 * @param look Its look, or null for an empty setup.
 * @return The key.
 */
export function heldPlace(open: number, look: Look | null): string {
  return open + ':' + (look ? look.layout : -1);
}

/** One stay on a setup and layout: where, and how many times the builder has moved since the page opened. */
export interface Visit {
  /** The setup and the layout, from heldPlace. */
  place: string;
  count: number;
}

/**
 * The stay the builder is on now. Coming back to a setup or layout is a new stay, so a swap or a sheet held
 * on an earlier stay there does not come back with it.
 *
 * @param last The stay the builder was on.
 * @param place Where it is now, from heldPlace.
 * @return The same stay while the place has not changed, or the next one.
 */
export function visitAt(last: Visit, place: string): Visit {
  return last.place === place ? last : { place, count: last.count + 1 };
}

/**
 * A stay as the key something held is made under.
 *
 * @param visit The stay.
 * @return The key.
 */
export function visitKey(visit: Visit): string {
  return visit.place + '#' + visit.count;
}

/**
 * What is held, or nothing once the wearer has opened another setup, moved this one to another layout, or come
 * back from either. A swap or a sheet names a cell, and the same cell on another setup or layout is a
 * different panel or none.
 *
 * @param held What is held, and where it was made.
 * @param at The stay the builder is on now, from visitKey.
 * @param none What nothing is, such as null or -1.
 * @return The value, or none.
 */
export function heldAt<T>(held: Held<T>, at: string, none: T): T {
  return held.at === at ? held.value : none;
}

/** What a tapped tile does: the change that puts it down and the cell it starts from, or the line saying why it cannot go on. */
export interface TilePlace {
  change: LcarsChange | null;
  /** The cell the panel starts from, or -1 for none. */
  cell: number;
  note?: string;
}

/** The cell a panel of the same once group as a readout starts from, such as the full clock for the compact one, or -1. */
function sameGroupCell(look: Look, id: number): number {
  const group = ONCE_GROUPS.filter((each) => each.indexOf(id) >= 0)[0];

  return group ? look.panels.findIndex((each) => each !== id && group.indexOf(each) >= 0) : -1;
}

/**
 * What tapping a tile does: it goes in the first open slot its shape fits on the open setup, as a tap on
 * Gridlock's palette does. A drag still puts it on the cell it is let go over.
 *
 * A panel already on the setup is refused, as Gridlock refuses one. The watch draws the clock and the
 * stardate once each, so a tapped compact clock with the full clock on takes the full clock's place when it
 * fits there, and otherwise the first slot that is open once the full clock is off.
 *
 * @param face LCARS's part of the Doc.
 * @param open The setup open in the builder.
 * @param source The tile, by its readout, or for a complication or plugin panel any id of its shape.
 * @return The place and its cell, or the line saying why it cannot go on.
 */
export function tapTile(face: LcarsFace, open: number, source: Extract<DragSource, { kind: 'tile' }>): TilePlace {
  const look = openLook(face, open);

  if (!look) {
    return { change: null, cell: -1 };
  }

  // a panel already on comes before a full setup, as on Gridlock, so a tile marked On never says there is no room
  if (alreadyOn(face, open, source.tile || source.id)) {
    return { change: null, cell: -1, note: ALREADY_ON };
  }

  const member = source.tile ? -1 : sameGroupCell(look, source.id);
  const room = member < 0 ? look : { ...look, panels: look.panels.map((id, cell) => (cell === member ? ID_EMPTY : id)) };
  const cell = member >= 0 && openAt(room, source.id, member) ? member : firstOpenCell(room, source.id);

  if (cell < 0) {
    return { change: null, cell, note: noRoomText(shapeOf(source.id)) };
  }

  return { change: dropChange(open, source, true, cell), cell };
}

/**
 * What tapping a cell on the watch does: a tap on a panel opens its sheet, and a tap on an empty cell opens the
 * picker on it.
 *
 * @param face LCARS's part of the Doc.
 * @param open The setup open in the builder.
 * @param cell The cell tapped.
 * @return The sheet or the picker to open.
 */
export function tapCell(face: LcarsFace, open: number, cell: number): Tapped {
  const look = openLook(face, open);
  const none: Tapped = { sheet: -1, pick: -1 };

  if (!look) {
    return none;
  }

  const owner = ownerOf(look, cell);

  return owner < 0 ? { ...none, pick: cell } : { ...none, sheet: owner };
}
