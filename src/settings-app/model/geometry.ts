/**
 * Every fact about the shape of this face's panel layouts lives here, so pointing the builder at a
 * different arrangement is a matter of editing this file rather than chasing constants through the
 * drag and render code.
 *
 * Each layout has its panels in areas, each area a grid two columns wide and two rows tall, but for
 * Engineering's single column and Klingon Transporter's three rows. The Stardate layout has one area
 * under the clock. Tactical has three, one in the top frame, one between the two elbows, and one in
 * the bottom frame. Transporter has two, one under the other between its rails, and Klingon
 * Transporter one of two columns of three between its gauges. The cells are numbered down each column of
 * an area, and the areas follow each other from the top, so on Tactical the cells run 0 to 11.
 * Most readouts fill one cell. The bigger ones fill two cells of a column, a row, or a whole area,
 * and each is saved in the cell it starts from, with the cells it covers saved as empty. A panel
 * never runs from one area into the next. The watch reads the values back the same way.
 */

/** A layout's panels: its areas, each a grid of the same columns and rows. */
export interface Grid {
  cols: number;
  rows: number;
  areas: number;
  /** Whether the clock and the date are panels here, which go on the face once each. */
  placesClock: boolean;
}

/**
 * The layouts, as layoutOfPick returns them. The Layout picker saves the layout times two, and
 * the builder is handed that plus one while the layout's Mirrored switch is on, so read a pick through
 * layoutOfPick rather than comparing it with these.
 */
export const LAYOUT_STARDATE = 0;
export const LAYOUT_TACTICAL = 1;
export const LAYOUT_ENGINEERING = 2;
export const LAYOUT_TRANSPORTER = 3;
export const LAYOUT_KLINGON_TRANSPORTER = 4;
export const LAYOUT_KLINGON_ENGINEERING = 5;
export const LAYOUT_KLINGON_STARDATE = 6;
export const LAYOUT_ROMULAN_TRANSPORTER = 7;
export const LAYOUT_ROMULAN_ENGINEERING = 8;
export const LAYOUT_ROMULAN_STARDATE = 9;
export const LAYOUT_KLINGON_TACTICAL = 10;
export const LAYOUT_ROMULAN_TACTICAL = 11;
export const LAYOUT_ORBIT = 12;
export const LAYOUT_KLINGON_ORBIT = 13;
export const LAYOUT_ROMULAN_ORBIT = 14;

/**
 * How many layouts the Layout picker offers. Each can be mirrored but the three Transporters, whose
 * gauges run down both sides, and the three Orbits, whose rings run all the way round. The Klingon and Romulan Stardate, Tactical, and Engineering layouts share the
 * Mirrored switches of Stardate, Tactical, and Engineering.
 */
export const LAYOUT_COUNT = 15;

/** The Stardate layout's panels: two columns of two under the clock. */
export const STARDATE_GRID: Grid = { cols: 2, rows: 2, areas: 1, placesClock: false };

/** Tactical's panels: three areas of two columns of two, with the clock and the date among them. */
export const TACTICAL_GRID: Grid = { cols: 2, rows: 2, areas: 3, placesClock: true };

/**
 * The layout a Layout pick draws. Each layout saves as twice its number and its mirrored pick as one
 * more, and a mirrored pick's panels are the same as the layout's own.
 *
 * @param pick The saved Layout pick, 0 to 29.
 * @return One of the LAYOUT_ numbers.
 */
export function layoutOfPick(pick: number): number {
  // a pick past the ones the picker offers reads as Stardate, the same as the watch
  return pick >= 0 && pick < LAYOUT_COUNT * 2 ? Math.floor(pick / 2) : LAYOUT_STARDATE;
}

/**
 * Whether a Layout pick runs the rail down the right.
 *
 * @param pick The saved Layout pick, 0 to 29.
 * @return True for a mirrored pick. The Transporters and Orbits are never mirrored, the same as on the watch.
 */
export function railRightOfPick(pick: number): boolean {
  const layout = layoutOfPick(pick);
  const mirrors = layout !== LAYOUT_TRANSPORTER && layout !== LAYOUT_KLINGON_TRANSPORTER &&
    layout !== LAYOUT_ROMULAN_TRANSPORTER && layout < LAYOUT_ORBIT;

  return pick >= 0 && pick < LAYOUT_COUNT * 2 && pick % 2 === 1 && mirrors;
}

/**
 * The layout whose panels a layout shows and edits. Klingon Engineering is Engineering in Klingon shapes,
 * Klingon Stardate is the Stardate layout in them, and Klingon Tactical is Tactical in them, so each edits
 * its LCARS layout's picks rather than keeping a second copy of them. The Romulan layouts do the same,
 * and Romulan Transporter edits Klingon Transporter's six. The Orbits have the Stardate layout's four panels, so
 * they edit its picks as well.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return The layout whose picks it edits.
 */
export function panelsOf(layout: number): number {
  if (layout === LAYOUT_KLINGON_ENGINEERING || layout === LAYOUT_ROMULAN_ENGINEERING) {
    return LAYOUT_ENGINEERING;
  }

  if (layout === LAYOUT_KLINGON_STARDATE || layout === LAYOUT_ROMULAN_STARDATE || layout === LAYOUT_ORBIT ||
    layout === LAYOUT_KLINGON_ORBIT || layout === LAYOUT_ROMULAN_ORBIT) {
    return LAYOUT_STARDATE;
  }

  if (layout === LAYOUT_KLINGON_TACTICAL || layout === LAYOUT_ROMULAN_TACTICAL) {
    return LAYOUT_TACTICAL;
  }

  return layout === LAYOUT_ROMULAN_TRANSPORTER ? LAYOUT_KLINGON_TRANSPORTER : layout;
}

/** A layout's culture, the name its panel pictures are filed under. Starfleet's are the main ones. */
export type Culture = 'klingon' | 'romulan' | null;

/**
 * Which culture's frame a layout draws, Klingon, Romulan, or Starfleet. The theme picker names its
 * own theme after it, and the builder shows the panel pictures drawn in its shapes.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return 'klingon' or 'romulan', or null for a Starfleet layout.
 */
export function cultureOf(layout: number): Culture {
  if (layout === LAYOUT_KLINGON_TRANSPORTER || layout === LAYOUT_KLINGON_ENGINEERING ||
    layout === LAYOUT_KLINGON_STARDATE || layout === LAYOUT_KLINGON_TACTICAL || layout === LAYOUT_KLINGON_ORBIT) {
    return 'klingon';
  }

  if (layout === LAYOUT_ROMULAN_TRANSPORTER || layout === LAYOUT_ROMULAN_ENGINEERING ||
    layout === LAYOUT_ROMULAN_STARDATE || layout === LAYOUT_ROMULAN_TACTICAL || layout === LAYOUT_ROMULAN_ORBIT) {
    return 'romulan';
  }

  return null;
}

/** Engineering's panels: one column of six down the right of the screen. */
export const ENGINEERING_GRID: Grid = { cols: 1, rows: 6, areas: 1, placesClock: false };

/** Transporter's panels: two areas of two columns of two, between its rails and under the clock. */
export const TRANSPORTER_GRID: Grid = { cols: 2, rows: 2, areas: 2, placesClock: false };

/** Klingon Transporter's panels: two columns of three, between its gauges and under the clock. */
export const KLINGON_TRANSPORTER_GRID: Grid = { cols: 2, rows: 3, areas: 1, placesClock: false };

/**
 * A layout's grid. A layout past the known ones reads as the Stardate layout, the same as on the watch.
 *
 * @param layout The saved layout.
 * @return Its grid.
 */
export function gridFor(layout: number): Grid {
  const grids = [
    STARDATE_GRID, TACTICAL_GRID, ENGINEERING_GRID, TRANSPORTER_GRID, KLINGON_TRANSPORTER_GRID, ENGINEERING_GRID, STARDATE_GRID,
    KLINGON_TRANSPORTER_GRID, ENGINEERING_GRID, STARDATE_GRID, TACTICAL_GRID, TACTICAL_GRID,
    STARDATE_GRID, STARDATE_GRID, STARDATE_GRID,
  ];

  return grids[layout] || STARDATE_GRID;
}

/**
 * How many cells one area of a grid holds.
 *
 * @param grid The grid.
 * @return Its columns times its rows.
 */
export function areaCellCount(grid: Grid): number {
  return grid.cols * grid.rows;
}

/**
 * How many cells a grid holds, across all its areas.
 *
 * @param grid The grid.
 * @return Its columns times its rows times its areas.
 */
export function cellCount(grid: Grid): number {
  return areaCellCount(grid) * grid.areas;
}

/** The Stardate layout's four panels, in the order the watch numbers them. */
export const SLOT_LT = 0;
export const SLOT_LB = 1;
export const SLOT_RT = 2;
export const SLOT_RB = 3;
export const SLOT_COUNT = 4;

/** The catalogue ids the builder has to reason about by name. Everything else is just a number. */
export const ID_HEART = 0;
export const ID_STEPS = 1;
export const ID_CALORIES = 3;
export const ID_SLEEP = 4;
export const ID_ACTIVE = 5;
export const ID_HUMIDITY = 13;
export const ID_EMPTY = 20;
export const ID_SENSORS = 23;
export const ID_WIDE_DAYLIGHT = 28;
export const ID_WIDE_STEPS = 29;
export const ID_FULL_HEART = 30;
export const ID_FULL_STEPS = 31;
export const ID_WIDE_HEART = 32;
export const ID_WIDE_MUSIC = 33;
export const ID_FULL_MUSIC = 34;
export const ID_FULL_AGENDA = 35;
export const ID_WIDE_EVENT = 36;
export const ID_WIDE_HOUR_PROGRESS = 41;
export const ID_WIDE_DAY_PROGRESS = 42;
export const ID_WIDE_WEEK_PROGRESS = 43;
export const ID_WIDE_YEAR_PROGRESS = 44;
export const ID_FULL_FORECAST_HOURLY = 52;
export const ID_FULL_FORECAST_DAILY = 53;
export const ID_WIDE_UV = 54;
export const ID_WIDE_MOON = 55;
export const ID_WIDE_ALARM = 56;
export const ID_WIDE_BEATS = 57;
export const ID_WIDE_STEP_GOAL = 58;
export const ID_WIDE_DISTANCE_GOAL = 59;
export const ID_WIDE_CALORIE_GOAL = 60;
export const ID_WIDE_ACTIVE_GOAL = 61;
export const ID_WIDE_SLEEP_GOAL = 62;
export const ID_WIDE_SUN_NEXT = 63;
export const ID_TALL_STEP_GOAL = 64;
export const ID_TALL_DISTANCE_GOAL = 65;
export const ID_TALL_CALORIE_GOAL = 66;
export const ID_TALL_ACTIVE_GOAL = 67;
export const ID_TALL_SLEEP_GOAL = 68;
export const ID_TALL_HEART = 69;
export const ID_TALL_STEPS_HOURS = 70;
export const ID_TALL_HEART_HOURS = 71;
export const ID_TALL_BATTERY = 72;
export const ID_TALL_ALARM = 73;
export const ID_TALL_BEATS = 74;
export const ID_TALL_SUN_NEXT = 75;
export const ID_TALL_DAYLIGHT = 76;
export const ID_TALL_MOON = 77;
export const ID_TALL_UV = 78;
export const ID_TALL_HOUR_PROGRESS = 79;
export const ID_TALL_DAY_PROGRESS = 80;
export const ID_TALL_WEEK_PROGRESS = 81;
export const ID_TALL_YEAR_PROGRESS = 82;
export const ID_TALL_EVENT = 83;
export const ID_CLOCK = 84;
export const ID_STARDATE = 85;
export const ID_CLOCK_COMPACT = 86;
export const ID_STARDATE_COMPACT = 87;
export const ID_TALL_STOCK = 90;
export const ID_WIDE_STOCK = 91;
export const ID_FULL_STOCK = 92;
export const ID_TALL_CRYPTO = 94;
export const ID_WIDE_CRYPTO = 95;
export const ID_FULL_CRYPTO = 96;
export const ID_HRV = 97;
export const ID_HRV_TREND = 98;
export const ID_HRV_NIGHT = 99;
export const ID_TALL_HRV = 100;
export const ID_TALL_HRV_HOURS = 101;
export const ID_TALL_HEART_HRV = 102;
export const ID_TALL_HRV_STATES = 103;
export const ID_WIDE_HRV = 104;
export const ID_WIDE_HRV_RECENT = 105;
export const ID_FULL_HRV = 106;
export const ID_FULL_HRV_TUNING = 107;

/**
 * Each heart rate or HRV panel and the panel that stands in for it on a watch with no heart rate sensor. It
 * sits here rather than in watch.ts so the mask tools can read it under node.
 */
export const HEART_STAND_INS: Array<[number, number]> = [
  [ID_HEART, ID_HUMIDITY],
  [ID_FULL_HEART, ID_FULL_STEPS],
  [ID_WIDE_HEART, ID_WIDE_STEPS],
  [ID_TALL_HEART, ID_TALL_STEP_GOAL],
  [ID_TALL_HEART_HOURS, ID_TALL_STEPS_HOURS],
  [ID_HRV, ID_ACTIVE],
  [ID_HRV_TREND, ID_CALORIES],
  [ID_HRV_NIGHT, ID_SLEEP],
  [ID_TALL_HRV, ID_TALL_ACTIVE_GOAL],
  [ID_TALL_HRV_HOURS, ID_TALL_STEPS_HOURS],
  [ID_TALL_HEART_HRV, ID_TALL_STEP_GOAL],
  [ID_TALL_HRV_STATES, ID_TALL_SLEEP_GOAL],
  [ID_WIDE_HRV, ID_WIDE_STEPS],
  [ID_WIDE_HRV_RECENT, ID_WIDE_ACTIVE_GOAL],
  [ID_FULL_HRV, ID_FULL_STEPS],
  [ID_FULL_HRV_TUNING, ID_FULL_STEPS],
];

/**
 * The first Plugin panel id, the watch's PLUGIN_IDS_FIRST. The Plugin panels take four runs of sixteen
 * ids from here, single, tall, wide, and full, and a panel's place in its run is its watch number, so
 * 108 is a single panel on watch number 0 and 171 a full one on number 15.
 */
export const ID_PLUGIN_FIRST = 108;

/** The Plugin panels' watch numbers, one for each READINGS_PANELS record. */
export const PLUGIN_NUMBERS = 16;

/** The shapes in the order the Plugin panel ids run through them, the order of the watch's OpsShape. */
const PLUGIN_SHAPES: Shape[] = ['single', 'tall', 'wide', 'full'];

/** How many readouts the catalogue has, the watch's OPS_COUNT, the Plugin panels included. A pick at or past it reads as empty. */
export const ID_COUNT = ID_PLUGIN_FIRST + PLUGIN_SHAPES.length * PLUGIN_NUMBERS;

/**
 * Whether an id is a Plugin panel's.
 *
 * @param id The readout.
 * @return True for 108 to 171.
 */
export function isPluginId(id: number): boolean {
  return id >= ID_PLUGIN_FIRST && id < ID_COUNT;
}

/**
 * The watch number a Plugin panel id stands for.
 *
 * @param id A Plugin panel id.
 * @return Its watch number, 0 to 15.
 */
export function pluginNumber(id: number): number {
  return (id - ID_PLUGIN_FIRST) % PLUGIN_NUMBERS;
}

/**
 * The id a Plugin panel takes at a shape.
 *
 * @param shape The shape it is placed at.
 * @param number Its watch number, 0 to 15.
 * @return The id the watch reads it by.
 */
export function pluginId(shape: Shape, number: number): number {
  return ID_PLUGIN_FIRST + PLUGIN_SHAPES.indexOf(shape) * PLUGIN_NUMBERS + number;
}

/**
 * The clock and the date, each in its two sizes. A group goes on the face once at most, so a compact
 * clock and a full one are the same clock, and all four only go where the grid places the clock.
 */
export const ONCE_GROUPS = [[ID_CLOCK, ID_CLOCK_COMPACT], [ID_STARDATE, ID_STARDATE_COMPACT]];

/** Every panel in ONCE_GROUPS. */
export const UNIQUE_IDS = ONCE_GROUPS.reduce(function (all, group) {
  return all.concat(group);
}, [] as number[]);

/**
 * Which of the clock or the date a readout is, in either size.
 *
 * @param id The readout.
 * @return Its index in ONCE_GROUPS, or -1 for any other readout.
 */
export function onceGroup(id: number): number {
  for (let group = 0; group < ONCE_GROUPS.length; group++) {
    if (ONCE_GROUPS[group].indexOf(id) >= 0) {
      return group;
    }
  }

  return -1;
}

/** How much of the grid a readout fills. */
export const SHAPE_SINGLE = 'single';
export const SHAPE_TALL = 'tall';
export const SHAPE_WIDE = 'wide';
export const SHAPE_FULL = 'full';
export type Shape = typeof SHAPE_SINGLE | typeof SHAPE_TALL | typeof SHAPE_WIDE | typeof SHAPE_FULL;

/**
 * The readouts bigger than one cell. A readout missing here fills one.
 *
 * It is not a flag on the option list because the watch decides the same thing from its own
 * catalogue, and two sources would be one too many.
 */
const SHAPES: Record<number, Shape> = {
  [ID_SENSORS]: SHAPE_TALL,
  [ID_WIDE_DAYLIGHT]: SHAPE_WIDE,
  [ID_WIDE_STEPS]: SHAPE_WIDE,
  [ID_WIDE_HEART]: SHAPE_WIDE,
  [ID_WIDE_MUSIC]: SHAPE_WIDE,
  [ID_WIDE_EVENT]: SHAPE_WIDE,
  [ID_WIDE_HOUR_PROGRESS]: SHAPE_WIDE,
  [ID_WIDE_DAY_PROGRESS]: SHAPE_WIDE,
  [ID_WIDE_WEEK_PROGRESS]: SHAPE_WIDE,
  [ID_WIDE_YEAR_PROGRESS]: SHAPE_WIDE,
  [ID_FULL_MUSIC]: SHAPE_FULL,
  [ID_FULL_AGENDA]: SHAPE_FULL,
  [ID_FULL_HEART]: SHAPE_FULL,
  [ID_FULL_STEPS]: SHAPE_FULL,
  [ID_WIDE_UV]: SHAPE_WIDE,
  [ID_WIDE_MOON]: SHAPE_WIDE,
  [ID_WIDE_ALARM]: SHAPE_WIDE,
  [ID_WIDE_BEATS]: SHAPE_WIDE,
  [ID_WIDE_STEP_GOAL]: SHAPE_WIDE,
  [ID_WIDE_DISTANCE_GOAL]: SHAPE_WIDE,
  [ID_WIDE_CALORIE_GOAL]: SHAPE_WIDE,
  [ID_WIDE_ACTIVE_GOAL]: SHAPE_WIDE,
  [ID_WIDE_SLEEP_GOAL]: SHAPE_WIDE,
  [ID_WIDE_SUN_NEXT]: SHAPE_WIDE,
  [ID_FULL_FORECAST_HOURLY]: SHAPE_FULL,
  [ID_FULL_FORECAST_DAILY]: SHAPE_FULL,
  [ID_TALL_STEP_GOAL]: SHAPE_TALL,
  [ID_TALL_DISTANCE_GOAL]: SHAPE_TALL,
  [ID_TALL_CALORIE_GOAL]: SHAPE_TALL,
  [ID_TALL_ACTIVE_GOAL]: SHAPE_TALL,
  [ID_TALL_SLEEP_GOAL]: SHAPE_TALL,
  [ID_TALL_HEART]: SHAPE_TALL,
  [ID_TALL_STEPS_HOURS]: SHAPE_TALL,
  [ID_TALL_HEART_HOURS]: SHAPE_TALL,
  [ID_TALL_BATTERY]: SHAPE_TALL,
  [ID_TALL_ALARM]: SHAPE_TALL,
  [ID_TALL_BEATS]: SHAPE_TALL,
  [ID_TALL_SUN_NEXT]: SHAPE_TALL,
  [ID_TALL_DAYLIGHT]: SHAPE_TALL,
  [ID_TALL_MOON]: SHAPE_TALL,
  [ID_TALL_UV]: SHAPE_TALL,
  [ID_TALL_HOUR_PROGRESS]: SHAPE_TALL,
  [ID_TALL_DAY_PROGRESS]: SHAPE_TALL,
  [ID_TALL_WEEK_PROGRESS]: SHAPE_TALL,
  [ID_TALL_YEAR_PROGRESS]: SHAPE_TALL,
  [ID_TALL_EVENT]: SHAPE_TALL,
  [ID_CLOCK]: SHAPE_FULL,
  [ID_STARDATE]: SHAPE_FULL,
  [ID_CLOCK_COMPACT]: SHAPE_WIDE,
  [ID_STARDATE_COMPACT]: SHAPE_WIDE,
  [ID_TALL_STOCK]: SHAPE_TALL,
  [ID_WIDE_STOCK]: SHAPE_WIDE,
  [ID_FULL_STOCK]: SHAPE_FULL,
  [ID_TALL_CRYPTO]: SHAPE_TALL,
  [ID_WIDE_CRYPTO]: SHAPE_WIDE,
  [ID_FULL_CRYPTO]: SHAPE_FULL,
  [ID_TALL_HRV]: SHAPE_TALL,
  [ID_TALL_HRV_HOURS]: SHAPE_TALL,
  [ID_TALL_HEART_HRV]: SHAPE_TALL,
  [ID_TALL_HRV_STATES]: SHAPE_TALL,
  [ID_WIDE_HRV]: SHAPE_WIDE,
  [ID_WIDE_HRV_RECENT]: SHAPE_WIDE,
  [ID_FULL_HRV]: SHAPE_FULL,
  [ID_FULL_HRV_TUNING]: SHAPE_FULL,
};

/** A slot's message key, in slot order. The first is the component's own. */
export const SLOT_KEYS = [
  'APPEARANCE_SLOT_LEFT_TOP',
  'APPEARANCE_SLOT_LEFT_BOTTOM',
  'APPEARANCE_SLOT_RIGHT_TOP',
  'APPEARANCE_SLOT_RIGHT_BOTTOM',
];

/** The area a cell sits in, 0 for the top. */
export function areaOf(slot: number, grid: Grid): number {
  return Math.floor(slot / areaCellCount(grid));
}

/** The column a cell sits in within its area, 0 for the left. */
export function colOf(slot: number, grid: Grid): number {
  return Math.floor((slot % areaCellCount(grid)) / grid.rows);
}

/** The row a cell sits in within its area, 0 for the top. */
export function rowOf(slot: number, grid: Grid): number {
  return (slot % areaCellCount(grid)) % grid.rows;
}

/**
 * Where a cell sits on the watch, as a screen reader says it: its row counted down the whole watch, through every
 * area, and its side when the grid has two columns, as in "row 2 right".
 *
 * @param slot The cell.
 * @param grid The layout's grid.
 * @return The place, such as "row 2 right", or "row 3" in a single column.
 */
export function placeOf(slot: number, grid: Grid): string {
  const row = areaOf(slot, grid) * grid.rows + rowOf(slot, grid) + 1;
  const side = grid.cols > 1 ? (colOf(slot, grid) === 0 ? ' left' : ' right') : '';

  return 'row ' + row + side;
}

/** The cell at a column and row of an area, or -1 off the area. */
export function slotAt(col: number, row: number, grid: Grid, area = 0): number {
  if (col < 0 || col >= grid.cols || row < 0 || row >= grid.rows || area < 0 || area >= grid.areas) {
    return -1;
  }

  return area * areaCellCount(grid) + col * grid.rows + row;
}

/** How much of the grid a readout fills. */
export function shapeOf(id: number): Shape {
  if (isPluginId(id)) {
    return PLUGIN_SHAPES[Math.floor((id - ID_PLUGIN_FIRST) / PLUGIN_NUMBERS)];
  }

  return SHAPES[id] || SHAPE_SINGLE;
}

/** How many columns and rows a shape spans. */
export function spanOf(shape: Shape): { cols: number; rows: number } {
  return {
    cols: shape === SHAPE_WIDE || shape === SHAPE_FULL ? 2 : 1,
    rows: shape === SHAPE_TALL || shape === SHAPE_FULL ? 2 : 1,
  };
}

/**
 * The cells a readout fills when it starts from a cell, or null when it does not fit there.
 *
 * The first cell is always the one it starts from. A big readout only starts from a cell where the
 * watch draws it: a tall panel from the top of either column, a full panel from the left column,
 * and a wide panel from the left of its row, all within one area. The clock and the date only go
 * where the grid places them. The firmware makes the same check, so a hand-edited setting cannot
 * put one anywhere else.
 *
 * @param id The readout.
 * @param slot The cell it starts from.
 * @param grid The grid.
 * @return The cells it fills, or null.
 */
export function cellsFor(id: number, slot: number, grid: Grid): number[] | null {
  // the clock and the date are panels only where the grid places them
  if (!grid.placesClock && UNIQUE_IDS.indexOf(id) >= 0) {
    return null;
  }

  const span = spanOf(shapeOf(id));
  const area = areaOf(slot, grid);
  const col0 = colOf(slot, grid);
  const row0 = rowOf(slot, grid);
  const cells = [];

  for (let col = 0; col < span.cols; col++) {
    for (let row = 0; row < span.rows; row++) {
      const cell = slotAt(col0 + col, row0 + row, grid, area);

      if (cell < 0) {
        return null;
      }

      cells.push(cell);
    }
  }

  return cells.sort((a, b) => a - b);
}

/**
 * Which cell fills each cell: the cell a readout starts from, or -1 for a cell nothing fills.
 *
 * Read in cell order, so when two readouts claim the same cell the earlier one keeps it. A big
 * readout only ever covers cells after the one it starts from, so that order is also the order
 * the watch draws them in.
 *
 * @param slots The values, one a cell.
 * @param grid The grid.
 * @return The owning cell of each cell.
 */
export function owners(slots: number[], grid: Grid): number[] {
  const count = cellCount(grid);
  const owner: number[] = [];

  for (let slot = 0; slot < count; slot++) {
    owner.push(-1);
  }

  for (let slot = 0; slot < count; slot++) {
    const id = slots[slot];

    if (id === ID_EMPTY || owner[slot] >= 0) {
      continue;
    }

    const cells = cellsFor(id, slot, grid);

    if (!cells || cells.some((cell) => owner[cell] >= 0)) {
      continue;
    }

    cells.forEach((cell) => {
      owner[cell] = slot;
    });
  }

  return owner;
}
