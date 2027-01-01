/**
 * Specs for the slot placement rules.
 *
 * The panels are a grid two columns wide and two rows tall, and a readout fills one cell, two cells
 * of a column, a row, or the whole grid. The rules worth pinning are where each shape may start,
 * which cells it then fills, and who owns a cell when two readouts claim it, since the watch makes
 * the same calls from its own copy of the rules and the two must agree. The rest is the lookup
 * tables the builder indexes by slot, where a table one entry short fails silently rather than
 * throwing.
 */

import { describe, test, expect } from 'vitest';
import { readFileSync } from 'node:fs';
import {
  cellsFor, owners, shapeOf, slotAt, STARDATE_GRID, ID_COUNT, ID_PLUGIN_FIRST, isPluginId, pluginId, pluginNumber,
  LAYOUT_STARDATE, LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_KLINGON_STARDATE, LAYOUT_KLINGON_TRANSPORTER, LAYOUT_TACTICAL,
  LAYOUT_ROMULAN_ENGINEERING, LAYOUT_ROMULAN_STARDATE, LAYOUT_ROMULAN_TRANSPORTER, LAYOUT_TRANSPORTER,
  LAYOUT_KLINGON_TACTICAL, LAYOUT_ROMULAN_TACTICAL, LAYOUT_ORBIT, LAYOUT_KLINGON_ORBIT, LAYOUT_ROMULAN_ORBIT,
  cultureOf, layoutOfPick, panelsOf, placeOf, railRightOfPick, gridFor,
  SLOT_LT, SLOT_LB, SLOT_RT, SLOT_RB, SLOT_COUNT,
  SLOT_KEYS,
  ID_HEART, ID_STEPS, ID_EMPTY, ID_SENSORS,
  ID_WIDE_DAYLIGHT, ID_FULL_HEART,
  ID_WIDE_HOUR_PROGRESS, ID_WIDE_DAY_PROGRESS, ID_WIDE_WEEK_PROGRESS, ID_WIDE_YEAR_PROGRESS,
  ID_FULL_FORECAST_HOURLY, ID_FULL_FORECAST_DAILY,
  ID_WIDE_UV, ID_WIDE_MOON, ID_WIDE_ALARM, ID_WIDE_BEATS,
  ID_WIDE_STEP_GOAL, ID_WIDE_DISTANCE_GOAL, ID_WIDE_CALORIE_GOAL, ID_WIDE_ACTIVE_GOAL, ID_WIDE_SLEEP_GOAL,
  ID_WIDE_SUN_NEXT,
  ID_TALL_STEP_GOAL, ID_TALL_DISTANCE_GOAL, ID_TALL_CALORIE_GOAL, ID_TALL_ACTIVE_GOAL, ID_TALL_SLEEP_GOAL,
  ID_TALL_HEART, ID_TALL_STEPS_HOURS, ID_TALL_HEART_HOURS, ID_TALL_BATTERY, ID_TALL_ALARM, ID_TALL_BEATS,
  ID_TALL_SUN_NEXT, ID_TALL_DAYLIGHT, ID_TALL_MOON, ID_TALL_UV,
  ID_TALL_HOUR_PROGRESS, ID_TALL_DAY_PROGRESS, ID_TALL_WEEK_PROGRESS, ID_TALL_YEAR_PROGRESS, ID_TALL_EVENT,
  SHAPE_SINGLE, SHAPE_TALL, SHAPE_WIDE, SHAPE_FULL,
} from './geometry';
import type { Shape } from './geometry';

// every block the watch's catalogue draws down a column, by its OpsId there
const TALL_BLOCKS: Array<[string, number]> = [
  ['the sensors block', ID_SENSORS],
  ['the step goal block', ID_TALL_STEP_GOAL],
  ['the distance goal block', ID_TALL_DISTANCE_GOAL],
  ['the calorie goal block', ID_TALL_CALORIE_GOAL],
  ['the active minutes goal block', ID_TALL_ACTIVE_GOAL],
  ['the sleep goal block', ID_TALL_SLEEP_GOAL],
  ['the heart rate block', ID_TALL_HEART],
  ['the steps by the hour block', ID_TALL_STEPS_HOURS],
  ['the heart rate by the hour block', ID_TALL_HEART_HOURS],
  ['the battery block', ID_TALL_BATTERY],
  ['the alarm block', ID_TALL_ALARM],
  ['the beats block', ID_TALL_BEATS],
  ['the sun countdown block', ID_TALL_SUN_NEXT],
  ['the daylight block', ID_TALL_DAYLIGHT],
  ['the moon block', ID_TALL_MOON],
  ['the uv block', ID_TALL_UV],
  ['the hour progress block', ID_TALL_HOUR_PROGRESS],
  ['the day progress block', ID_TALL_DAY_PROGRESS],
  ['the week progress block', ID_TALL_WEEK_PROGRESS],
  ['the year progress block', ID_TALL_YEAR_PROGRESS],
  ['the next event block', ID_TALL_EVENT],
];

describe('slotAt', () => {
  /** The slots are numbered down each column, and reading them across instead would send a trade to the wrong cell. */
  test('numbers the slots down each column', () => {
    const result = [slotAt(0, 0, STARDATE_GRID), slotAt(0, 1, STARDATE_GRID), slotAt(1, 0, STARDATE_GRID), slotAt(1, 1, STARDATE_GRID)];

    expect(result).toEqual([SLOT_LT, SLOT_LB, SLOT_RT, SLOT_RB]);
  });

  /** A trade that steps off the grid has to come back as nowhere, not wrap round to a cell on the other side. */
  test('answers -1 off the grid', () => {
    const result = [slotAt(-1, 0, STARDATE_GRID), slotAt(2, 0, STARDATE_GRID), slotAt(0, -1, STARDATE_GRID), slotAt(0, 2, STARDATE_GRID)];

    expect(result).toEqual([-1, -1, -1, -1]);
  });
});

describe('shapeOf', () => {
  /** Treating an ordinary readout as big would blank the panels beside it. */
  test('reports each readout at its own size', () => {
    const result = [shapeOf(ID_HEART), shapeOf(ID_SENSORS), shapeOf(ID_WIDE_DAYLIGHT), shapeOf(ID_FULL_HEART)];

    expect(result).toEqual([SHAPE_SINGLE, SHAPE_TALL, SHAPE_WIDE, SHAPE_FULL]);
  });
});

describe('cellsFor', () => {
  /** A big readout fills the cells after the one it starts from, and naming the wrong ones clears a panel the user kept. */
  test('fills the column, the row, or the grid from the upper left', () => {
    const result = [cellsFor(ID_SENSORS, SLOT_LT, STARDATE_GRID), cellsFor(ID_WIDE_DAYLIGHT, SLOT_LT, STARDATE_GRID), cellsFor(ID_FULL_HEART, SLOT_LT, STARDATE_GRID)];

    expect(result).toEqual([[SLOT_LT, SLOT_LB], [SLOT_LT, SLOT_RT], [SLOT_LT, SLOT_LB, SLOT_RT, SLOT_RB]]);
  });

  /**
   * The watch's catalogue makes these bars and forecasts a row or the whole grid. Missing one here lets
   * the builder drop it in one cell, where the watch reads the save as a different face from the one drawn.
   */
  test.each([
    ['the hour progress bar', ID_WIDE_HOUR_PROGRESS, [SLOT_LT, SLOT_RT]],
    ['the day progress bar', ID_WIDE_DAY_PROGRESS, [SLOT_LT, SLOT_RT]],
    ['the week progress bar', ID_WIDE_WEEK_PROGRESS, [SLOT_LT, SLOT_RT]],
    ['the year progress bar', ID_WIDE_YEAR_PROGRESS, [SLOT_LT, SLOT_RT]],
    ['the uv bar', ID_WIDE_UV, [SLOT_LT, SLOT_RT]],
    ['the moon strip', ID_WIDE_MOON, [SLOT_LT, SLOT_RT]],
    ['the alarm strip', ID_WIDE_ALARM, [SLOT_LT, SLOT_RT]],
    ['the beats bar', ID_WIDE_BEATS, [SLOT_LT, SLOT_RT]],
    ['the step goal bar', ID_WIDE_STEP_GOAL, [SLOT_LT, SLOT_RT]],
    ['the distance goal bar', ID_WIDE_DISTANCE_GOAL, [SLOT_LT, SLOT_RT]],
    ['the calorie goal bar', ID_WIDE_CALORIE_GOAL, [SLOT_LT, SLOT_RT]],
    ['the active minutes goal bar', ID_WIDE_ACTIVE_GOAL, [SLOT_LT, SLOT_RT]],
    ['the sleep goal bar', ID_WIDE_SLEEP_GOAL, [SLOT_LT, SLOT_RT]],
    ['the sun countdown strip', ID_WIDE_SUN_NEXT, [SLOT_LT, SLOT_RT]],
    ['the hourly forecast board', ID_FULL_FORECAST_HOURLY, [SLOT_LT, SLOT_LB, SLOT_RT, SLOT_RB]],
    ['the four day forecast board', ID_FULL_FORECAST_DAILY, [SLOT_LT, SLOT_LB, SLOT_RT, SLOT_RB]],
  ])('fills the cells the watch draws %s across', (_name, id, cells) => {
    const result = cellsFor(id, SLOT_LT, STARDATE_GRID);

    expect(result).toEqual(cells);
  });

  /** A wide panel on the bottom row is a real place the watch draws it, so refusing it would cost half the spots it fits. */
  test('fits a wide panel along the bottom row', () => {
    const result = cellsFor(ID_WIDE_DAYLIGHT, SLOT_LB, STARDATE_GRID);

    expect(result).toEqual([SLOT_LB, SLOT_RB]);
  });

  /** A wide panel started in the right column would run off the screen, so it has to be refused rather than drawn half off. */
  test('refuses a wide panel in the right column', () => {
    const result = [cellsFor(ID_WIDE_DAYLIGHT, SLOT_RT, STARDATE_GRID), cellsFor(ID_WIDE_DAYLIGHT, SLOT_RB, STARDATE_GRID)];

    expect(result).toEqual([null, null]);
  });

  /**
   * The watch paints these blocks under their own bar in either column. Missing one here drops it in
   * one cell, and refusing the right column would turn away a place the watch draws it.
   */
  test.each(TALL_BLOCKS)('fills either column with %s', (_name, id) => {
    const result = [cellsFor(id, SLOT_LT, STARDATE_GRID), cellsFor(id, SLOT_RT, STARDATE_GRID)];

    expect(result).toEqual([[SLOT_LT, SLOT_LB], [SLOT_RT, SLOT_RB]]);
  });

  /** A block started on the bottom row would run off the screen, so it fits from the top of a column only. */
  test('refuses a block on the bottom row', () => {
    const result = [cellsFor(ID_TALL_STEP_GOAL, SLOT_LB, STARDATE_GRID), cellsFor(ID_TALL_STEP_GOAL, SLOT_RB, STARDATE_GRID)];

    expect(result).toEqual([null, null]);
  });

  /** A full panel anywhere but the upper left runs off the 2x2, so it fits one place only. */
  test('fits a full panel in the upper left only', () => {
    const result = [SLOT_LT, SLOT_LB, SLOT_RT, SLOT_RB].map((slot) => cellsFor(ID_FULL_HEART, slot, STARDATE_GRID) !== null);

    expect(result).toEqual([true, false, false, false]);
  });

  /** An ordinary readout fits any panel, and refusing one would make the builder reject a drop the watch accepts. */
  test('fits an ordinary readout in every slot', () => {
    const result = [SLOT_LT, SLOT_LB, SLOT_RT, SLOT_RB].map((slot) => cellsFor(ID_HEART, slot, STARDATE_GRID));

    expect(result).toEqual([[SLOT_LT], [SLOT_LB], [SLOT_RT], [SLOT_RB]]);
  });

});

describe('owners', () => {
  /** Every cell a wide panel covers belongs to it, so the builder hides those boxes and the watch skips their chrome. */
  test('gives a wide panel both cells of its row', () => {
    const result = owners([ID_WIDE_DAYLIGHT, ID_HEART, ID_EMPTY, ID_STEPS], STARDATE_GRID);

    expect(result).toEqual([SLOT_LT, SLOT_LB, SLOT_LT, SLOT_RB]);
  });

  /** The earlier slot keeps a cell two readouts claim, and the watch reads it the same way, so the two never disagree on what shows. */
  test('lets the earlier slot keep a cell two readouts claim', () => {
    const result = owners([ID_SENSORS, ID_WIDE_DAYLIGHT, ID_HEART, ID_EMPTY], STARDATE_GRID);

    expect(result).toEqual([SLOT_LT, SLOT_LT, SLOT_RT, -1]);
  });

  /** Two blocks side by side each own their own column, so neither hides the other. */
  test('gives two blocks a column each', () => {
    const result = owners([ID_TALL_HEART, ID_EMPTY, ID_TALL_BATTERY, ID_EMPTY], STARDATE_GRID);

    expect(result).toEqual([SLOT_LT, SLOT_LT, SLOT_RT, SLOT_RT]);
  });

  /** The sensors block on the right owns its whole column, so whatever was saved under it is hidden rather than drawn over. */
  test('gives a sensors block on the right its whole column', () => {
    const result = owners([ID_HEART, ID_STEPS, ID_SENSORS, ID_HEART], STARDATE_GRID);

    expect(result).toEqual([SLOT_LT, SLOT_LB, SLOT_RT, SLOT_RT]);
  });

  /** The layout the face ships with, the sensors block on the left, reads as it always has. */
  test('gives the shipped sensors block the left column', () => {
    const result = owners([ID_SENSORS, ID_EMPTY, ID_HEART, ID_STEPS], STARDATE_GRID);

    expect(result).toEqual([SLOT_LT, SLOT_LT, SLOT_RT, SLOT_RB]);
  });

  /** A big pick where it does not fit owns nothing, rather than spilling over cells it was never meant to cover. */
  test('leaves a big pick that does not fit owning nothing', () => {
    const result = owners([ID_HEART, ID_EMPTY, ID_WIDE_DAYLIGHT, ID_STEPS], STARDATE_GRID);

    expect(result).toEqual([SLOT_LT, -1, -1, SLOT_RB]);
  });

});

describe('the slot keys', () => {
  /**
   * A table one entry short is the quiet failure here. The model reads and writes the Stardate panels by
   * indexing SLOT_KEYS by slot, so a missing key drops that panel from every save without an error.
   */
  test('carry a key for every slot', () => {
    const result = SLOT_KEYS.length;

    expect(result).toBe(SLOT_COUNT);
  });
});

describe('the catalogue size', () => {
  /** The builder empties any pick at or past ID_COUNT, so a count behind the watch's would wipe a new readout off the face. */
  test('matches the number of readouts in the OpsId on the watch', () => {
    const header = readFileSync(new URL('../../c/ops/ops.h', import.meta.url), 'utf8');
    const body = header.slice(header.indexOf('typedef enum'), header.indexOf('OPS_PLUGIN_FIRST,'));

    const result = (body.match(/^\s*OPS_[A-Z0-9_]+,/gm) || []).length;

    expect(result).toBe(ID_PLUGIN_FIRST);
    expect(ID_COUNT).toBe(172);
  });

  /** The watch reads a Plugin panel's number and shape from the id the page saves, so the two have to start the run in one place. */
  test('starts the Plugin panel ids where the watch does', () => {
    const header = readFileSync(new URL('../../c/ops/plugin_ids.h', import.meta.url), 'utf8');

    const result = Number(/#define PLUGIN_IDS_FIRST (\d+)/.exec(header)?.[1]);

    expect(result).toBe(ID_PLUGIN_FIRST);
  });
});

describe('the Plugin panel ids', () => {
  /** An id read as the wrong shape would have the builder draw a tall panel where the watch draws a single, over the panel below it. */
  test.each<{ id: number; shape: Shape; number: number }>([
    { id: 108, shape: SHAPE_SINGLE, number: 0 },
    { id: 123, shape: SHAPE_SINGLE, number: 15 },
    { id: 124, shape: SHAPE_TALL, number: 0 },
    { id: 145, shape: SHAPE_WIDE, number: 5 },
    { id: 171, shape: SHAPE_FULL, number: 15 },
  ])('read $id as a $shape panel on watch number $number', ({ id, shape, number }) => {
    const result = { shape: shapeOf(id), number: pluginNumber(id), id: pluginId(shape, number) };

    expect(result).toEqual({ shape, number, id });
  });

  /** The last readout and the first id past the run are not Plugin panels, or the page would hand them a watch number. */
  test.each([107, 172])('leaves %i out of the run', (id) => {
    const result = isPluginId(id);

    expect(result).toBe(false);
  });
});

describe('the Layout pick', () => {
  /**
   * The watch reads the pick as the layout times two plus one for its mirror, so the builder has to
   * read it the same way, or it edits one layout's panels while the watch draws the other's.
   */
  test.each([
    [0, LAYOUT_STARDATE, false],
    [1, LAYOUT_STARDATE, true],
    [2, LAYOUT_TACTICAL, false],
    [3, LAYOUT_TACTICAL, true],
    [4, LAYOUT_ENGINEERING, false],
    [6, LAYOUT_TRANSPORTER, false],
    [8, LAYOUT_KLINGON_TRANSPORTER, false],
    [10, LAYOUT_KLINGON_ENGINEERING, false],
    [11, LAYOUT_KLINGON_ENGINEERING, true],
    [12, LAYOUT_KLINGON_STARDATE, false],
    [13, LAYOUT_KLINGON_STARDATE, true],
    [14, LAYOUT_ROMULAN_TRANSPORTER, false],
    [16, LAYOUT_ROMULAN_ENGINEERING, false],
    [17, LAYOUT_ROMULAN_ENGINEERING, true],
    [18, LAYOUT_ROMULAN_STARDATE, false],
    [19, LAYOUT_ROMULAN_STARDATE, true],
    [20, LAYOUT_KLINGON_TACTICAL, false],
    [21, LAYOUT_KLINGON_TACTICAL, true],
    [22, LAYOUT_ROMULAN_TACTICAL, false],
    [23, LAYOUT_ROMULAN_TACTICAL, true],
    [24, LAYOUT_ORBIT, false],
    [26, LAYOUT_KLINGON_ORBIT, false],
    [28, LAYOUT_ROMULAN_ORBIT, false],
    [30, LAYOUT_STARDATE, false],
  ])('reads pick %i as its layout and rail side', (pick, layout, railRight) => {
    const result = { layout: layoutOfPick(pick), railRight: railRightOfPick(pick) };

    expect(result).toEqual({ layout: layout, railRight: railRight });
  });

  /**
   * Transporter has a rail down each side and no mirrored frame. A 7 saved by hand still draws it
   * unmirrored on the watch, so the sketch has to keep its rails where they are too.
   */
  test('reads a mirrored Transporter pick as plain Transporter', () => {
    const result = { layout: layoutOfPick(7), railRight: railRightOfPick(7) };

    expect(result).toEqual({ layout: LAYOUT_TRANSPORTER, railRight: false });
  });

  /**
   * Klingon Transporter has a gauge down each side and no mirrored frame either. A 9 saved by hand draws
   * it unmirrored on the watch, so the sketch keeps it unmirrored too.
   */
  test('reads a mirrored Klingon Transporter pick as plain Klingon Transporter', () => {
    const result = { layout: layoutOfPick(9), railRight: railRightOfPick(9) };

    expect(result).toEqual({ layout: LAYOUT_KLINGON_TRANSPORTER, railRight: false });
  });

  /**
   * Klingon Engineering draws Engineering's picks on the watch. Editing a copy of its own would leave the
   * builder showing panels the watch never draws.
   */
  test('edits Engineering picks on Klingon Engineering', () => {
    const result = panelsOf(LAYOUT_KLINGON_ENGINEERING);

    expect(result).toBe(LAYOUT_ENGINEERING);
  });

  /**
   * Klingon Stardate draws the Stardate layout's four picks on the watch, so the builder has to edit
   * those, or a change made on it would never reach the face.
   */
  test('edits the Stardate picks on Klingon Stardate', () => {
    const result = panelsOf(LAYOUT_KLINGON_STARDATE);

    expect(result).toBe(LAYOUT_STARDATE);
  });

  /**
   * The Orbits draw the Stardate layout's four picks on the watch, so the builder has to edit those, or a
   * change made on one would never reach the face.
   */
  test.each([
    [LAYOUT_ORBIT],
    [LAYOUT_KLINGON_ORBIT],
    [LAYOUT_ROMULAN_ORBIT],
  ])('edits the Stardate picks on layout %i', (layout) => {
    const result = panelsOf(layout);

    expect(result).toBe(LAYOUT_STARDATE);
  });

  /**
   * Orbit's rings run all the way round, so a 25 saved by hand has no mirrored frame to turn to. It has to
   * read as plain Orbit, as on the watch.
   */
  test('reads a mirrored Orbit pick as plain Orbit', () => {
    const result = { layout: layoutOfPick(25), railRight: railRightOfPick(25) };

    expect(result).toEqual({ layout: LAYOUT_ORBIT, railRight: false });
  });

  /**
   * Klingon and Romulan Tactical draw Tactical's twelve picks on the watch, so the builder has to edit
   * those, or a change made on either would never reach the face.
   */
  test.each([
    [LAYOUT_KLINGON_TACTICAL],
    [LAYOUT_ROMULAN_TACTICAL],
  ])('edits the Tactical picks on layout %i', (layout) => {
    const result = panelsOf(layout);

    expect(result).toBe(LAYOUT_TACTICAL);
  });

  /**
   * Romulan Transporter has a gauge down each side, so a 15 saved by hand has no mirrored frame to turn
   * to. It has to read as plain Romulan Transporter, as on the watch, or the sketch puts its rail down the
   * right while the watch keeps both gauges where they are.
   */
  test('reads a mirrored Romulan Transporter pick as plain Romulan Transporter', () => {
    const result = { layout: layoutOfPick(15), railRight: railRightOfPick(15) };

    expect(result).toEqual({ layout: LAYOUT_ROMULAN_TRANSPORTER, railRight: false });
  });

  /**
   * Each Romulan layout draws another layout's picks on the watch, so the builder has to edit those, or a
   * change made on it would never reach the face.
   */
  test.each([
    [LAYOUT_ROMULAN_TRANSPORTER, LAYOUT_KLINGON_TRANSPORTER],
    [LAYOUT_ROMULAN_ENGINEERING, LAYOUT_ENGINEERING],
    [LAYOUT_ROMULAN_STARDATE, LAYOUT_STARDATE],
  ])('edits the picks layout %i draws in layout %i', (layout, panels) => {
    const result = panelsOf(layout);

    expect(result).toBe(panels);
  });
});

describe('cultureOf', () => {
  /**
   * The builder shows each layout's panels in its own frame's shapes and the theme picker names the
   * culture's theme by it. A layout read as the wrong culture shows Klingon panels on a Romulan face.
   */
  test.each([
    [LAYOUT_STARDATE, null],
    [LAYOUT_TACTICAL, null],
    [LAYOUT_ENGINEERING, null],
    [LAYOUT_TRANSPORTER, null],
    [LAYOUT_KLINGON_TRANSPORTER, 'klingon'],
    [LAYOUT_KLINGON_ENGINEERING, 'klingon'],
    [LAYOUT_KLINGON_STARDATE, 'klingon'],
    [LAYOUT_KLINGON_TACTICAL, 'klingon'],
    [LAYOUT_ROMULAN_TRANSPORTER, 'romulan'],
    [LAYOUT_ROMULAN_ENGINEERING, 'romulan'],
    [LAYOUT_ROMULAN_STARDATE, 'romulan'],
    [LAYOUT_ROMULAN_TACTICAL, 'romulan'],
    [LAYOUT_ORBIT, null],
    [LAYOUT_KLINGON_ORBIT, 'klingon'],
    [LAYOUT_ROMULAN_ORBIT, 'romulan'],
  ])('reads layout %i as culture %s', (layout, culture) => {
    const result = cultureOf(layout);

    expect(result).toBe(culture);
  });
});

describe('placeOf', () => {
  /**
   * An open slot's spoken name is the only way a screen reader tells one from another, so each has to name where
   * it sits. The cells run down each column and the areas follow from the top, so Tactical's middle area starts at
   * row 3, and Engineering's single column has no side.
   */
  test.each([
    [LAYOUT_STARDATE, SLOT_RB, 'row 2 right'],
    [LAYOUT_TACTICAL, 4, 'row 3 left'],
    [LAYOUT_TACTICAL, 11, 'row 6 right'],
    [LAYOUT_ENGINEERING, 3, 'row 4'],
    [LAYOUT_KLINGON_TRANSPORTER, 5, 'row 3 right'],
  ])('names layout %i cell %i as %s', (layout, cell, place) => {
    const result = placeOf(cell, gridFor(panelsOf(layout)));

    expect(result).toBe(place);
  });
});
