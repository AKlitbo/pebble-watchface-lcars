/**
 * Specs for where the Build watch puts each cell.
 *
 * A cell box in the wrong place lays a panel's picture over the frame and sends a drop to the wrong cell.
 * The boxes themselves are read off the C headers, so what is pinned here is what the page works out from
 * them: where a mirrored frame moves the panels, which differs by layout, and which cell a pointer is over.
 */

import { describe, expect, test } from 'vitest';
import { LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_KLINGON_STARDATE, LAYOUT_ORBIT, LAYOUT_STARDATE, LAYOUT_TRANSPORTER } from '../../models/geometry';
import { cellAt, cellBoxes, pieceBox } from './cells';

describe('cellBoxes', () => {
  /** Starfleet Stardate's rail moves to the right when mirrored, so its panels move left by the rail's width. */
  test('moves Stardate panels left by the rail when mirrored', () => {
    const result = cellBoxes(LAYOUT_STARDATE, true, 'emery')[2];

    expect(result).toEqual({ x: 79, y: 166, w: 69, h: 31 });
  });

  /** Engineering's column crosses to the left edge when mirrored, as layout_on_rail puts it. */
  test('turns the Engineering column over to the left when mirrored', () => {
    const result = cellBoxes(LAYOUT_ENGINEERING, true, 'emery')[0];

    expect(result).toEqual({ x: 2, y: 20, w: 69, h: 33 });
  });

  /** Klingon Stardate's panels sit clear of both elbows, so a mirrored frame leaves them where they are. */
  test('leaves Klingon Stardate panels in place when mirrored', () => {
    const result = cellBoxes(LAYOUT_KLINGON_STARDATE, true, 'emery')[0];

    expect(result.x).toBe(28);
  });

  /** Klingon's round Engineering rows step out toward its slanted border, so a mirrored frame steps them the other way. */
  test('steps the round Klingon Engineering middle rows toward the border on either side', () => {
    const result = [cellBoxes(LAYOUT_KLINGON_ENGINEERING, false, 'gabbro')[2].x, cellBoxes(LAYOUT_KLINGON_ENGINEERING, true, 'gabbro')[2].x];

    expect(result).toEqual([154, 37]);
  });

  /** A square watch draws Orbit as Stardate, so a setup on Orbit opened there shows Stardate's cells. */
  test('gives Orbit the Stardate cells on a square watch', () => {
    const result = cellBoxes(LAYOUT_ORBIT, false, 'emery');

    expect(result).toEqual(cellBoxes(LAYOUT_STARDATE, false, 'emery'));
  });

  /** Transporter's two areas sit one under the other, so the second area's cells start under the first's. */
  test('numbers Transporter cells down each column of the top area first', () => {
    const result = cellBoxes(LAYOUT_TRANSPORTER, false, 'emery').map((box) => [box.x, box.y]);

    expect(result).toEqual([[28, 92], [28, 124], [102, 92], [102, 124], [28, 156], [28, 188], [102, 156], [102, 188]]);
  });
});

describe('pieceBox', () => {
  /** A wide panel's picture spans both columns, gap and all, as the watch draws it. */
  test('spans both columns for a wide panel', () => {
    const result = pieceBox(cellBoxes(LAYOUT_STARDATE, false, 'emery'), [0, 2]);

    expect(result).toEqual({ x: 52, y: 166, w: 143, h: 31 });
  });

  /**
   * The watch draws a tall panel down from the cell it starts in. One on round Klingon Engineering that runs from
   * a stepped row into a plain one painted 10 px left of the watch, on either side of the frame.
   */
  test('keeps a tall panel on the column of the row it starts in', () => {
    const result = [pieceBox(cellBoxes(LAYOUT_KLINGON_ENGINEERING, false, 'gabbro'), [3, 4]), pieceBox(cellBoxes(LAYOUT_KLINGON_ENGINEERING, true, 'gabbro'), [1, 2])];

    expect(result).toEqual([
      { x: 154, y: 131, w: 69, h: 60 },
      { x: 47, y: 71, w: 69, h: 60 },
    ]);
  });
});

describe('cellAt', () => {
  /** A pointer in the gap between two columns still lands on the nearer cell rather than nowhere. */
  test('takes the nearer cell for a spot between two columns', () => {
    const result = cellAt(cellBoxes(LAYOUT_STARDATE, false, 'emery'), 123, 170);

    expect(result).toBe(0);
  });

  /** A pointer over the frame is over no cell, so a drop there lands nowhere. */
  test('finds no cell over the frame', () => {
    const result = cellAt(cellBoxes(LAYOUT_STARDATE, false, 'emery'), 10, 10);

    expect(result).toBe(-1);
  });
});
