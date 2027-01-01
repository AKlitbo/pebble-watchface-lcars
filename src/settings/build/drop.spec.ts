/**
 * Specs for what a drag or a tap on the Build watch does, run through the model.
 *
 * LCARS's cells are fixed, so a big panel has to snap to the cell the watch starts it from, and a drag from
 * one placed panel onto another has to come out as the model's swap. Both are new to the pointer machine,
 * so each drop and each tap is pinned by the panels it leaves on the open setup, the way the watch reads
 * them.
 */

import { describe, expect, test } from 'vitest';
import { applyChange } from '../model/apply';
import { convert } from '../model/convert';
import type { LcarsChange, LcarsFace } from '../model/doc';
import {
  ID_CLOCK,
  ID_CLOCK_COMPACT,
  ID_EMPTY,
  ID_FULL_STEPS,
  ID_HEART,
  ID_SENSORS,
  ID_STEPS,
  ID_TALL_HEART,
  ID_WIDE_STEPS,
  LAYOUT_ENGINEERING,
  LAYOUT_STARDATE,
  LAYOUT_TACTICAL,
  SLOT_LB,
  SLOT_LT,
  SLOT_RB,
  SLOT_RT,
} from '../model/geometry';
import { lcarsModel } from '../model/model';
import { loadExport } from '../testing/fixtures';
import { cellBoxes } from './cells';
import type { Box } from './cells';
import { dropChange, heldAt, heldPlace, landingAt, landingCell, tapCell, tapTile, visitAt, visitKey } from './drop';

/** A fresh install's part: Stardate with the sensors block, the heart rate, and the steps in Setup 1. */
function fresh(): LcarsFace {
  return convert(loadExport('synthetic-fresh-install')).face;
}

/** Setup 1 moved onto a layout, with that family's default panels. */
function on(layout: number): LcarsFace {
  return applyChange(fresh(), { type: 'layout', setup: 0, layout }).face;
}

/** Setup 1's panels. */
function panels(face: LcarsFace): number[] {
  const setup = face.setups[0];

  return setup ? setup.look.panels : [];
}

/** The emery boxes of a layout, unmirrored. */
function boxes(layout: number): Box[] {
  return cellBoxes(layout, false, 'emery');
}

/** The middle of a cell's box, where a pointer over it sits. */
function middle(layout: number, cell: number): { x: number; y: number } {
  const box = boxes(layout)[cell];

  return { x: box.x + box.w / 2, y: box.y + box.h / 2 };
}

/** The part after a change, or the same part when there is none. */
function after(face: LcarsFace, change: LcarsChange | null): LcarsFace {
  return change ? applyChange(face, change).face : face;
}

/** Setup 1's look. */
function look(face: LcarsFace) {
  const setup = face.setups[0];

  if (!setup) {
    throw new Error('setup 1 is empty');
  }

  return setup.look;
}

describe('a drop off the palette', () => {
  /** A wide panel only starts from the left column, so one let go over the right has to land across that row, not nowhere. */
  test('lands a wide panel let go over the right column across its row', () => {
    const face = fresh();
    const cell = landingCell(look(face), ID_WIDE_STEPS, SLOT_RT, middle(LAYOUT_STARDATE, SLOT_RT), boxes(LAYOUT_STARDATE));

    const result = panels(after(face, dropChange(0, { kind: 'tile', id: ID_WIDE_STEPS }, true, cell)));

    expect(result).toEqual([ID_WIDE_STEPS, ID_EMPTY, ID_EMPTY, ID_STEPS]);
  });

  /** A tall panel only starts from the top row, so one let go over the bottom row lands from the row above it. */
  test('lands a tall panel let go over the bottom row from the top row', () => {
    const face = fresh();
    const cell = landingCell(look(face), ID_TALL_HEART, SLOT_RB, middle(LAYOUT_STARDATE, SLOT_RB), boxes(LAYOUT_STARDATE));

    const result = panels(after(face, dropChange(0, { kind: 'tile', id: ID_TALL_HEART }, true, cell)));

    expect(result).toEqual([ID_SENSORS, ID_EMPTY, ID_TALL_HEART, ID_EMPTY]);
  });

  /** A full panel fills a whole area, so one let go over any cell of Tactical's band starts from the band's first cell. */
  test('lands a full panel let go over the last cell of an area at its first', () => {
    const face = on(LAYOUT_TACTICAL);

    const result = landingCell(look(face), ID_FULL_STEPS, 7, middle(LAYOUT_TACTICAL, 7), boxes(LAYOUT_TACTICAL));

    expect(result).toBe(4);
  });

  /** Engineering's single column has no room for a full panel, so the drop lands nowhere rather than somewhere wrong. */
  test('lands a full panel nowhere on a single column', () => {
    const face = on(LAYOUT_ENGINEERING);

    const result = landingAt(face, 0, { kind: 'tile', id: ID_FULL_STEPS }, 2, middle(LAYOUT_ENGINEERING, 2), boxes(LAYOUT_ENGINEERING));

    expect(result).toBeNull();
  });

  /** The clock is a panel on Tactical alone, so it lands nowhere on Stardate. */
  test('lands the clock nowhere off Tactical', () => {
    const face = fresh();

    const result = landingAt(face, 0, { kind: 'tile', id: ID_CLOCK }, SLOT_RT, middle(LAYOUT_STARDATE, SLOT_RT), boxes(LAYOUT_STARDATE));

    expect(result).toBeNull();
  });

  /** The watch draws the clock once, so a second one dropped on Tactical moves it rather than showing two. */
  test('moves the clock when the compact clock is dropped on Tactical', () => {
    const face = on(LAYOUT_TACTICAL);
    const cell = landingCell(look(face), ID_CLOCK_COMPACT, 9, middle(LAYOUT_TACTICAL, 9), boxes(LAYOUT_TACTICAL));

    const result = panels(after(face, dropChange(0, { kind: 'tile', id: ID_CLOCK_COMPACT }, true, cell)));

    expect(result.filter((id) => id === ID_CLOCK || id === ID_CLOCK_COMPACT)).toEqual([ID_CLOCK_COMPACT]);
  });

  /** A tile let go away from the watch was never meant to land, so nothing changes. */
  test('changes nothing for a tile let go off the watch', () => {
    const result = dropChange(0, { kind: 'tile', id: ID_HEART }, false, -1);

    expect(result).toBeNull();
  });
});

describe('a plugin panel tile', () => {
  /** A plugin tile's id only measures its shape, so dropping it as a bare id would place whichever panel holds that number. */
  test('drops as a place of its tile, not of its measuring id', () => {
    const tile = { kind: 'plugin' as const, panel: 'p1' };

    const result = dropChange(0, { kind: 'tile', id: 108, tile }, true, SLOT_RT);

    expect(result).toEqual({ type: 'placePanel', setup: 0, tile, cell: SLOT_RT });
  });

  /** Two plugin panels of one shape share a measuring id, so a tap on the second must arm it, not put the first down. */
  test('tells two plugin panels of one shape apart on a tap', () => {
    const armed = tapTile(null, 108, { kind: 'plugin', panel: 'p1' });

    const result = tapTile(armed, 108, { kind: 'plugin', panel: 'p2' });

    expect(result).toEqual({ kind: 'tile', id: 108, tile: { kind: 'plugin', panel: 'p2' } });
  });
});

describe('a drag from the watch', () => {
  /** Dragging one placed panel onto another trades their places, so neither panel is lost. */
  test('swaps a panel dragged onto another', () => {
    const face = fresh();

    const result = panels(after(face, dropChange(0, { kind: 'cell', cell: SLOT_RT }, true, SLOT_RB)));

    expect(result).toEqual([ID_SENSORS, ID_EMPTY, ID_STEPS, ID_HEART]);
  });

  /** A tall block dragged onto two singles trades with both, so they move across to the column it left. */
  test('swaps a tall block with the two panels it lands on', () => {
    const face = fresh();
    const cell = landingCell(look(face), ID_SENSORS, SLOT_RB, middle(LAYOUT_STARDATE, SLOT_RB), boxes(LAYOUT_STARDATE));

    const result = panels(after(face, dropChange(0, { kind: 'cell', cell: SLOT_LT }, true, cell)));

    expect(result).toEqual([ID_HEART, ID_STEPS, ID_SENSORS, ID_EMPTY]);
  });

  /** A trade that would push a wide panel into the right column is refused, so the watch lights the drop as no room. */
  test('refuses a swap that would leave a wide panel where it cannot start', () => {
    const face = after(fresh(), { type: 'place', setup: 0, id: ID_WIDE_STEPS, cell: SLOT_LT });
    const withSteps = after(face, { type: 'place', setup: 0, id: ID_STEPS, cell: SLOT_RB });

    const result = landingAt(withSteps, 0, { kind: 'cell', cell: SLOT_RB }, SLOT_LT, middle(LAYOUT_STARDATE, SLOT_LT), boxes(LAYOUT_STARDATE));

    expect(result).toEqual({ cell: SLOT_LT, ok: false });
  });

  /**
   * A placed panel picked up and nudged inside its own cell goes back where it was. Read as a refusal, the
   * cell and the ghost lit red with No Room Here for a drop that changes nothing.
   */
  test('lands a placed panel still over its own cell as taken', () => {
    const face = fresh();

    const result = landingAt(face, 0, { kind: 'cell', cell: SLOT_RT }, SLOT_RT, middle(LAYOUT_STARDATE, SLOT_RT), boxes(LAYOUT_STARDATE));

    expect(result).toEqual({ cell: SLOT_RT, ok: true });
  });

  /** A panel dragged off the watch is cleared, and its toast offers Undo so a slip costs nothing. */
  test('clears a panel let go off the watch with Undo on its toast', () => {
    const change = dropChange(0, { kind: 'cell', cell: SLOT_RT }, false, -1);

    const result = change ? { face: applyChange(fresh(), change), undo: lcarsModel().offersUndo(change) } : null;

    expect(result && [panels(result.face.face), result.face.note, result.undo]).toEqual([[ID_SENSORS, ID_EMPTY, ID_EMPTY, ID_STEPS], 'Panel removed', true]);
  });

  /** A panel let go back on its own cell went nowhere, so it makes no change and no undo step. */
  test('changes nothing for a panel let go where it started', () => {
    const result = dropChange(0, { kind: 'cell', cell: SLOT_RT }, true, SLOT_RT);

    expect(result).toBeNull();
  });
});

describe('a tap', () => {
  /** A second tap on the waiting tile puts it down, so a wearer can change their mind. */
  test('puts down a tile tapped twice', () => {
    const result = tapTile(tapTile(null, ID_HEART), ID_HEART);

    expect(result).toBeNull();
  });

  /** A tile tapped then a cell tapped lands the way a drop there would, snapped to where it starts. */
  test('places a waiting tile on the cell tapped next', () => {
    const face = fresh();

    const result = tapCell(face, 0, { kind: 'tile', id: ID_WIDE_STEPS }, SLOT_RT, boxes(LAYOUT_STARDATE));

    expect([panels(after(face, result.change)), result.armed]).toEqual([[ID_WIDE_STEPS, ID_EMPTY, ID_EMPTY, ID_STEPS], null]);
  });

  /** A tap on the lower half of a tall block opens the block's own sheet, the panel the watch keeps in the top cell. */
  test('opens the sheet of the panel covering the cell tapped', () => {
    const result = tapCell(fresh(), 0, null, SLOT_LB, boxes(LAYOUT_STARDATE));

    expect(result.sheet).toBe(SLOT_LT);
  });

  /** An open slot has no panel to show, so a tap there with nothing waiting opens the picker to fill it, as on Gridlock. */
  test('opens the picker on an empty cell with nothing waiting', () => {
    const face = after(fresh(), { type: 'clear', setup: 0, cell: SLOT_RT });

    const result = tapCell(face, 0, null, SLOT_RT, boxes(LAYOUT_STARDATE));

    expect(result).toEqual({ change: null, armed: null, sheet: -1, pick: SLOT_RT });
  });

  /** Swap on a panel's sheet waits for a second panel, and tapping one trades the two. */
  test('swaps the waiting panel with the panel tapped next', () => {
    const face = fresh();

    const result = tapCell(face, 0, { kind: 'swap', cell: SLOT_RT }, SLOT_RB, boxes(LAYOUT_STARDATE));

    expect(panels(after(face, result.change))).toEqual([ID_SENSORS, ID_EMPTY, ID_STEPS, ID_HEART]);
  });

  /** Tapping the waiting panel itself stops the swap rather than moving it onto itself. */
  test('stops waiting when the waiting panel is tapped again', () => {
    const result = tapCell(fresh(), 0, { kind: 'swap', cell: SLOT_LT }, SLOT_LB, boxes(LAYOUT_STARDATE));

    expect(result).toEqual({ change: null, armed: null, sheet: -1, pick: -1 });
  });
});

describe('heldAt', () => {
  /**
   * A swap waiting from a cell on Setup 1 named that cell on Setup 2 once the wearer opened it, so the next
   * tap moved Setup 2's panel from there. Opening another setup has to let go of it.
   */
  test('lets go of a waiting swap once another setup opens', () => {
    const face = fresh();
    const held = { at: heldPlace(0, look(face)), value: { kind: 'swap' as const, cell: SLOT_RT } };

    const result = heldAt(held, heldPlace(1, look(face)), null);

    expect(result).toBeNull();
  });

  /** Moving the setup from Tactical's twelve cells to Stardate's four left a swap from a cell Stardate has not got. */
  test('lets go of a waiting swap once the setup moves to another layout', () => {
    const tactical = on(LAYOUT_TACTICAL);
    const held = { at: heldPlace(0, look(tactical)), value: { kind: 'swap' as const, cell: 7 } };

    const result = heldAt(held, heldPlace(0, look(fresh())), null);

    expect(result).toBeNull();
  });

  /**
   * A panel's sheet opened on Setup 1 popped open again once the wearer went to Setup 2 and back, and a
   * waiting swap came back with it. Coming back is a new stay, so nothing held on the last one shows.
   */
  test('lets go of a waiting swap once the wearer comes back to the setup it was made on', () => {
    const face = fresh();
    const first = visitAt({ place: '', count: 0 }, heldPlace(0, look(face)));
    const back = visitAt(visitAt(first, heldPlace(1, look(face))), heldPlace(0, look(face)));
    const held = { at: visitKey(first), value: { kind: 'swap' as const, cell: SLOT_RT } };

    const result = heldAt(held, visitKey(back), null);

    expect(result).toBeNull();
  });
});
