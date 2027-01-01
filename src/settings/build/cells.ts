/**
 * Where each cell of a layout sits on the watch's screen, in the watch's own pixels, so the Build watch lays
 * a panel's picture over the cell the watch draws it in and a drag knows which cell it is over.
 *
 * The numbers are the panel grids in src/c, read off the layout headers: each column's bar, each row's
 * bar, and where the last row ends. A cell runs from its bar to the next row's bar, and a panel bigger
 * than one cell covers the boxes of every cell it fills. The cells are numbered the way geometry.ts and
 * the watch number them, down each column of an area, the areas from the top.
 */

import {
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
} from '../model/geometry';
import { isRound } from '../model/watch';

/** A box on the watch's screen, in its pixels. */
export interface Box {
  x: number;
  y: number;
  w: number;
  h: number;
}

/** One area of a grid: each column's left edge, the width a column's panel takes, and each row's top. */
interface Area {
  cols: number[];
  w: number;
  /** How far a reading in each column may run from the column's left edge, the grid's col_right less its col_x. */
  reach: number[];
  rows: number[];
  /** Where the last row ends. */
  bottom: number;
  /** How far right each row's panels sit, for a column that follows a slanted frame. */
  step?: number[];
}

/**
 * What a mirrored frame does to the panels. Starfleet's Stardate and Tactical move them left by the rail's
 * width. Engineering and every round grid turn the grid over to the other side and keep its columns in
 * order. Klingon and Romulan Stardate leave them where they are, and a layout with no mirrored frame never
 * moves them.
 */
type Mirror = { shift: number } | 'flip' | 'stay';

interface LayoutGrid {
  areas: Area[];
  mirror: Mirror;
}

/** The watch's screen. */
export interface Screen {
  width: number;
  height: number;
}

const EMERY: Screen = { width: 200, height: 228 };
const GABBRO: Screen = { width: 260, height: 260 };

/** Rows a pitch apart from a first bar. */
function rowsFrom(top: number, pitch: number, count: number): number[] {
  return Array.from({ length: count }, (_, row) => top + row * pitch);
}

// --- Emery ---
// layout_starfleet.h: the Stardate grid and Tactical's three sit at OPS_COL_L and OPS_COL_R, 31 rows apart,
// and move left by RAIL_W when the rail runs down the right
const SQUARE_TWO_BY_TWO = (top: number): Area => ({ cols: [52, 126], w: 69, reach: [71, 72], rows: [top, top + 31], bottom: top + 62 });
const SQUARE_RAIL = { shift: -47 };

// layout_klingon.h and layout_romulan.h: the culture grids sit at CULTURE_COL_L and CULTURE_COL_R
const CULTURE_COLS = [28, 103];

const SQUARE: Record<number, LayoutGrid> = {
  [LAYOUT_STARDATE]: { areas: [SQUARE_TWO_BY_TWO(166)], mirror: SQUARE_RAIL },
  [LAYOUT_TACTICAL]: { areas: [SQUARE_TWO_BY_TWO(4), SQUARE_TWO_BY_TWO(84), SQUARE_TWO_BY_TWO(166)], mirror: SQUARE_RAIL },
  [LAYOUT_ENGINEERING]: { areas: [{ cols: [129], w: 69, reach: [69], rows: rowsFrom(20, 33, 6), bottom: 218 }], mirror: 'flip' },
  [LAYOUT_TRANSPORTER]: {
    areas: [
      { cols: [28, 102], w: 69, reach: [71, 71], rows: [92, 124], bottom: 156 },
      { cols: [28, 102], w: 69, reach: [71, 71], rows: [156, 188], bottom: 220 },
    ],
    mirror: 'stay',
  },
  [LAYOUT_KLINGON_TRANSPORTER]: { areas: [{ cols: CULTURE_COLS, w: 72, reach: [72, 69], rows: rowsFrom(102, 33, 3), bottom: 200 }], mirror: 'stay' },
  [LAYOUT_KLINGON_ENGINEERING]: { areas: [{ cols: [127], w: 68, reach: [68], rows: rowsFrom(20, 30, 6), bottom: 200 }], mirror: 'flip' },
  [LAYOUT_KLINGON_STARDATE]: { areas: [{ cols: CULTURE_COLS, w: 72, reach: [72, 83], rows: [139, 172], bottom: 203 }], mirror: 'stay' },
  [LAYOUT_ROMULAN_TRANSPORTER]: { areas: [{ cols: CULTURE_COLS, w: 72, reach: [72, 69], rows: rowsFrom(104, 32, 3), bottom: 196 }], mirror: 'stay' },
  [LAYOUT_ROMULAN_ENGINEERING]: { areas: [{ cols: [128], w: 68, reach: [68], rows: rowsFrom(20, 30, 6), bottom: 200 }], mirror: 'flip' },
  [LAYOUT_ROMULAN_STARDATE]: { areas: [{ cols: CULTURE_COLS, w: 72, reach: [72, 81], rows: [138, 169], bottom: 197 }], mirror: 'stay' },
};

// Klingon and Romulan Tactical keep Starfleet Tactical's grids
SQUARE[LAYOUT_KLINGON_TACTICAL] = SQUARE[LAYOUT_TACTICAL];
SQUARE[LAYOUT_ROMULAN_TACTICAL] = SQUARE[LAYOUT_TACTICAL];

// a square watch draws each Orbit as its style's Stardate, as lcars_layout does
SQUARE[LAYOUT_ORBIT] = SQUARE[LAYOUT_STARDATE];
SQUARE[LAYOUT_KLINGON_ORBIT] = SQUARE[LAYOUT_KLINGON_STARDATE];
SQUARE[LAYOUT_ROMULAN_ORBIT] = SQUARE[LAYOUT_ROMULAN_STARDATE];

// --- Gabbro ---
// layout_round.h: a two column grid is ROUND_COL_PITCH apart with ROUND_BAR_W wide bars, and every round
// grid turns over to the other side when mirrored
const ROUND_TWO_BY = (x: number, top: number, pitch: number, count: number): Area => ({
  cols: [x, x + 74],
  w: 69,
  reach: [71, 69],
  rows: rowsFrom(top, pitch, count),
  bottom: top + count * pitch,
});

const ROUND: Record<number, LayoutGrid> = {
  [LAYOUT_STARDATE]: { areas: [ROUND_TWO_BY(60, 157, 33, 2)], mirror: 'flip' },
  [LAYOUT_TACTICAL]: { areas: [ROUND_TWO_BY(58, 31, 30, 2), ROUND_TWO_BY(58, 101, 30, 2), ROUND_TWO_BY(58, 170, 30, 2)], mirror: 'flip' },
  [LAYOUT_ENGINEERING]: { areas: [{ cols: [136], w: 69, reach: [69], rows: rowsFrom(41, 30, 6), bottom: 221 }], mirror: 'flip' },
  [LAYOUT_TRANSPORTER]: { areas: [ROUND_TWO_BY(58, 102, 31, 2), ROUND_TWO_BY(58, 164, 30, 2)], mirror: 'stay' },
  // layout_round_culture.c: both cultures' Transporters share three rows, and both Engineerings one column,
  // whose middle two rows step out toward Klingon's slanted border
  [LAYOUT_KLINGON_TRANSPORTER]: { areas: [ROUND_TWO_BY(58, 114, 31, 3)], mirror: 'stay' },
  [LAYOUT_KLINGON_ENGINEERING]: { areas: [{ cols: [144], w: 69, reach: [69], rows: rowsFrom(41, 30, 6), bottom: 221, step: [0, 0, 10, 10, 0, 0] }], mirror: 'flip' },
  [LAYOUT_KLINGON_STARDATE]: { areas: [ROUND_TWO_BY(58, 145, 30, 2)], mirror: 'flip' },
  [LAYOUT_ROMULAN_ENGINEERING]: { areas: [{ cols: [144], w: 69, reach: [69], rows: rowsFrom(41, 30, 6), bottom: 221 }], mirror: 'flip' },
  [LAYOUT_ROMULAN_STARDATE]: { areas: [ROUND_TWO_BY(58, 143, 30, 2)], mirror: 'flip' },
  // layout_round_orbit.h: every Orbit shares one grid inside its rings, and none has a mirrored frame
  [LAYOUT_ORBIT]: { areas: [ROUND_TWO_BY(58, 100, 30, 2)], mirror: 'stay' },
};

ROUND[LAYOUT_ROMULAN_TRANSPORTER] = ROUND[LAYOUT_KLINGON_TRANSPORTER];
ROUND[LAYOUT_KLINGON_TACTICAL] = ROUND[LAYOUT_TACTICAL];
ROUND[LAYOUT_ROMULAN_TACTICAL] = ROUND[LAYOUT_TACTICAL];
ROUND[LAYOUT_KLINGON_ORBIT] = ROUND[LAYOUT_ORBIT];
ROUND[LAYOUT_ROMULAN_ORBIT] = ROUND[LAYOUT_ORBIT];

/**
 * The watch's screen.
 *
 * @param platform The watch, such as emery.
 * @return Its width and height in pixels.
 */
export function screenOf(platform: string): Screen {
  return isRound(platform) ? GABBRO : EMERY;
}

/** One area's boxes, down each column, before any mirror. */
function areaBoxes(area: Area): Box[] {
  const boxes: Box[] = [];

  area.cols.forEach((x) => {
    area.rows.forEach((y, row) => {
      const next = row + 1 < area.rows.length ? area.rows[row + 1] : area.bottom;

      boxes.push({ x: x + (area.step ? area.step[row] : 0), y, w: area.w, h: next - y });
    });
  });

  return boxes;
}

/** One area's boxes with its frame mirrored, the grid turned over or moved as the watch does it. */
function mirrored(boxes: Box[], area: Area, mirror: Mirror, screen: Screen): Box[] {
  if (mirror === 'stay') {
    return boxes;
  }

  if (mirror !== 'flip') {
    return boxes.map((box) => ({ ...box, x: box.x + mirror.shift }));
  }

  // the grid's box lands on the other side and its columns keep their order, so a panel stays in its column.
  // a row's step out toward the border turns round with it
  const left = area.cols[0];
  const right = area.cols[area.cols.length - 1] + area.w;
  const moved = screen.width - right - left;

  return boxes.map((box, cell) => {
    const step = area.step ? area.step[cell % area.rows.length] : 0;

    return { ...box, x: box.x - step + moved - step };
  });
}

/**
 * Every cell's box on the watch's screen.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @param mirror Whether the watch draws the frame mirrored, which drawsMirrored works out.
 * @param platform The watch, such as emery.
 * @return One box a cell, in cell order.
 */
export function cellBoxes(layout: number, mirror: boolean, platform: string): Box[] {
  const table = isRound(platform) ? ROUND : SQUARE;
  const grid = table[layout] || table[LAYOUT_STARDATE];
  const screen = screenOf(platform);

  return grid.areas.flatMap((area) => {
    const boxes = areaBoxes(area);

    return mirror ? mirrored(boxes, area, grid.mirror, screen) : boxes;
  });
}

/**
 * The box a panel covers: every cell it fills, as one. Its left and right edges are its first row's, since the
 * watch draws a tall panel down from the cell it starts in, so a tall one on round Klingon Engineering that runs
 * from a stepped row into a plain one stays where its first row sits.
 *
 * @param boxes The layout's cell boxes.
 * @param cells The cells the panel fills, the one it starts from first.
 * @return The box around them, or null when it fills none.
 */
export function pieceBox(boxes: Box[], cells: number[]): Box | null {
  const covered = cells.map((cell) => boxes[cell]).filter(Boolean);

  if (covered.length === 0) {
    return null;
  }

  const first = covered.filter((box) => box.y === covered[0].y);
  const x = Math.min(...first.map((box) => box.x));
  const y = Math.min(...covered.map((box) => box.y));
  const right = Math.max(...first.map((box) => box.x + box.w));
  const bottom = Math.max(...covered.map((box) => box.y + box.h));

  return { x, y, w: right - x, h: bottom - y };
}

/** A bar's width, the watch's OPS_BAR, which a wide or full panel stretches from its first column to the end of its last. */
const BAR_W = 69;

/** What a Plugin panel's own drawing needs from where it sits: its bar's width, and how far a single's reading runs. */
export interface PanelFit {
  bar: number;
  reach: number;
}

/** Where a panel sits on its own, for a palette tile, the picker, and the plugin pages: Tactical's first cell on emery. */
export const TILE_FIT: Record<'cell' | 'span', PanelFit> = { cell: { bar: BAR_W, reach: 71 }, span: { bar: 143, reach: 71 } };

/**
 * What a Plugin panel's drawing needs from the cell it starts in: its bar, one cell wide or stretched across both
 * columns, and how far a single panel's reading may run, which is the grid's col_right for that column. Klingon
 * Stardate's right column reaches past its bar, so a reading there gets more room than the bar's width.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @param platform The watch.
 * @param cell The cell the panel starts in.
 * @param spans Whether the panel runs across both columns, as a wide or full one does.
 * @return Its bar's width and its reach, or the tile's for a cell the grid does not hold.
 */
export function panelFit(layout: number, platform: string, cell: number, spans: boolean): PanelFit {
  const table = isRound(platform) ? ROUND : SQUARE;
  const grid = table[layout] || table[LAYOUT_STARDATE];
  let first = 0;

  for (const area of grid.areas) {
    const count = area.cols.length * area.rows.length;

    if (cell < first + count) {
      const column = Math.floor((cell - first) / area.rows.length);

      return { bar: spans ? area.cols[area.cols.length - 1] - area.cols[0] + BAR_W : BAR_W, reach: area.reach[column] };
    }

    first += count;
  }

  return TILE_FIT[spans ? 'span' : 'cell'];
}

/** How far outside every cell a pointer can be and still count as over the nearest one, in watch pixels. */
const NEAR = 6;

/**
 * The cell under a spot on the watch's screen. A spot in the gap between two cells counts as over the
 * nearer one, so a drop between two bars still lands.
 *
 * @param boxes The layout's cell boxes.
 * @param x The spot, in watch pixels from the left.
 * @param y The spot, from the top.
 * @return The cell, or -1 when the spot is over the frame rather than a cell.
 */
export function cellAt(boxes: Box[], x: number, y: number): number {
  let best = -1;
  let bestGap = NEAR;

  boxes.forEach((box, cell) => {
    const dx = Math.max(box.x - x, 0, x - (box.x + box.w));
    const dy = Math.max(box.y - y, 0, y - (box.y + box.h));
    const gap = Math.max(dx, dy);

    if (gap < bestGap) {
      best = cell;
      bestGap = gap;
    }
  });

  return best;
}
