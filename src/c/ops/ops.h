/**
 * @file ops.h
 * @brief The catalogue behind the two pickable ops slots. Each entry pairs an LCARS holder-box
 * word with a glyph and a value formatter, so picking a readout swaps all three together.
 *
 * The face draws its labels and glyphs at runtime rather than baking them into the frame, which
 * is what lets a slot change without new artwork for each theme.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "ops/plugin_ids.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

/**
 * @brief What a slot can show.
 *
 * The pick is persisted as its number, so entries are only ever appended. Reordering these
 * would repoint every watch in the field at a different readout.
 */
typedef enum
{
    OPS_HEART,
    OPS_STEPS,
    OPS_BATTERY,
    OPS_CALORIES,
    OPS_SLEEP,
    OPS_ACTIVE,
    OPS_MOON_PCT,
    OPS_MOON_PHASE,
    OPS_MOON_NEXT,
    OPS_SUNRISE,
    OPS_SUNSET,
    OPS_DAYLIGHT,
    OPS_SUN_NEXT,
    OPS_HUMIDITY,
    OPS_WIND,
    OPS_UV,
    OPS_HILO,
    OPS_JULIAN,
    OPS_DAY_OF_YEAR,
    OPS_WEEK,
    OPS_EMPTY,
    // this sits after the empty row rather than beside the other weather ones
    // the order here is the saved wire value so only the end of it is free
    OPS_WEATHER_TEMP,
    OPS_WEATHER_COND,
    OPS_SENSORS,
    OPS_EPOCH,
    OPS_BEATS,
    OPS_ZONE_1,
    OPS_NEXT_ALARM,
    // the panels bigger than one slot. a wide one fills a row and a full one fills all four
    OPS_WIDE_DAYLIGHT,
    OPS_WIDE_STEPS,
    OPS_FULL_HEART,
    OPS_FULL_STEPS,
    OPS_WIDE_HEART,
    OPS_WIDE_MUSIC,
    OPS_FULL_MUSIC,
    OPS_FULL_AGENDA,
    OPS_WIDE_EVENT,
    // how far through the hour, day, week, and year the clock is, as a reading and as a bar a row wide
    OPS_HOUR_PROGRESS,
    OPS_DAY_PROGRESS,
    OPS_WEEK_PROGRESS,
    OPS_YEAR_PROGRESS,
    OPS_WIDE_HOUR_PROGRESS,
    OPS_WIDE_DAY_PROGRESS,
    OPS_WIDE_WEEK_PROGRESS,
    OPS_WIDE_YEAR_PROGRESS,
    // the chance of rain and the air readings, then the countdowns to the end of the year and the
    // days of the week
    OPS_PRECIP,
    OPS_FEELS_LIKE,
    OPS_PRESSURE,
    OPS_DEW_POINT,
    OPS_DAYS_LEFT,
    OPS_WEEKS_LEFT,
    OPS_WEEKDAYS,
    // the hourly and four day forecasts, each across all four
    OPS_FULL_FORECAST_HOURLY,
    OPS_FULL_FORECAST_DAILY,
    // a row each as segmented bars: the UV index, how much of the moon is lit with its countdown,
    // the next alarm with how long until it, and the beat day
    OPS_WIDE_UV,
    OPS_WIDE_MOON,
    OPS_WIDE_ALARM,
    OPS_WIDE_BEATS,
    // a row each: today's steps, distance, calories, active minutes, and sleep against the daily goals
    OPS_WIDE_STEP_GOAL,
    OPS_WIDE_DISTANCE_GOAL,
    OPS_WIDE_CALORIE_GOAL,
    OPS_WIDE_ACTIVE_GOAL,
    OPS_WIDE_SLEEP_GOAL,
    // a row with the countdown to the next sunrise or sunset, and when it is
    OPS_WIDE_SUN_NEXT,
    // a column each, either column: the daily goals, the heart rate and its charts, the battery, the
    // alarm, .beats, the sun, the moon, UV, the progress of the hour, day, week, and year, and the
    // next event
    OPS_TALL_STEP_GOAL,
    OPS_TALL_DISTANCE_GOAL,
    OPS_TALL_CALORIE_GOAL,
    OPS_TALL_ACTIVE_GOAL,
    OPS_TALL_SLEEP_GOAL,
    OPS_TALL_HEART,
    OPS_TALL_STEPS_HOURS,
    OPS_TALL_HEART_HOURS,
    OPS_TALL_BATTERY,
    OPS_TALL_ALARM,
    OPS_TALL_BEATS,
    OPS_TALL_SUN_NEXT,
    OPS_TALL_DAYLIGHT,
    OPS_TALL_MOON,
    OPS_TALL_UV,
    OPS_TALL_HOUR_PROGRESS,
    OPS_TALL_DAY_PROGRESS,
    OPS_TALL_WEEK_PROGRESS,
    OPS_TALL_YEAR_PROGRESS,
    OPS_TALL_EVENT,
    // the clock and the date as panels a 2x2 block each, which only the Tactical layout places.
    // each goes on the face once at most
    OPS_CLOCK,
    OPS_STARDATE,
    // the same two as compact panels a row wide each. a compact one and a full one count as the same
    // clock or date, so the face only ever shows one of each
    OPS_CLOCK_COMPACT,
    OPS_STARDATE_COMPACT,
    // the phone's battery, as the Pebble app's Phone plugin reports it
    OPS_PHONE_BATTERY,
    // the stock plugin's watchlist and its crypto pairs, each as a single, a block, a bar, and a full
    // panel
    OPS_STOCK,
    OPS_TALL_STOCK,
    OPS_WIDE_STOCK,
    OPS_FULL_STOCK,
    OPS_CRYPTO,
    OPS_TALL_CRYPTO,
    OPS_WIDE_CRYPTO,
    OPS_FULL_CRYPTO,
    // heart rate variability. the reading, its side of today's average, and last night's average are
    // singles. the blocks, bars, and full panels follow
    OPS_HRV,
    OPS_HRV_TREND,
    OPS_HRV_NIGHT,
    OPS_TALL_HRV,
    OPS_TALL_HRV_HOURS,
    OPS_TALL_HEART_HRV,
    OPS_TALL_HRV_STATES,
    OPS_WIDE_HRV,
    OPS_WIDE_HRV_RECENT,
    OPS_FULL_HRV,
    OPS_FULL_HRV_TUNING,
    // the Plugin panels the wearer builds on the settings page, sixteen ids for each shape, as
    // ops/plugin_ids.h numbers them. a readout added later goes after the last of them
    OPS_PLUGIN_FIRST,
    OPS_PLUGIN_LAST = OPS_PLUGIN_FIRST + PLUGIN_IDS_SHAPES * PLUGIN_IDS_NUMBERS - 1,
    OPS_COUNT
} OpsId;

/**
 * @brief The readout this watch shows for a pick.
 *
 * A watch with no heart rate sensor shows another panel of the same shape for each heart rate one,
 * since those would only ever read dashes. The saved pick is left alone. The settings page makes the
 * same swaps in watch.ts, and watch.spec.ts checks the two lists agree.
 *
 * @param id The saved OpsId.
 * @return The OpsId to show.
 */
uint8_t ops_on_this_watch(uint8_t id);

#define OPS_CELLS_MAX 6 ///< The most cells one ops grid holds, as Engineering's single column of six

/**
 * @brief The ops grid: how many columns and rows it holds, and where each one sits.
 *
 * The cells are numbered down each column, so a cell's column is its number divided by the rows,
 * and its row is what is left over. On a 2x2 grid that runs left top, left bottom, right top,
 * right bottom.
 */
typedef struct
{
    uint8_t cols;          ///< Columns across the grid
    uint8_t rows;          ///< Rows down each column
    int16_t col_x[2];      ///< Each column's bar, from the left of the screen
    int16_t col_right[2];  ///< How far a reading in each column may run
    int16_t row_y[6];      ///< Each row's bar, from the top of the screen, up to six for a single column
    int16_t bottom;        ///< Where the last row ends, so it is as tall as the others
    int8_t row_step[6];    ///< How far right each row's panels sit from their column, for a column that follows a round screen's edge
} OpsGrid;

/**
 * @brief How many cells a grid holds.
 *
 * @param grid The grid.
 * @return Its columns times its rows.
 */
static inline int ops_cell_count(const OpsGrid *grid)
{
    return grid->cols * grid->rows;
}

/**
 * @brief The column a cell of a grid sits in. A grid's cells run down each column in turn.
 *
 * @param grid The grid.
 * @param slot The cell, 0 to the grid's cell count.
 * @return Its column, 0 for the left.
 */
static inline int ops_cell_col(const OpsGrid *grid, int slot)
{
    return slot / grid->rows;
}

/**
 * @brief The row a cell of a grid sits in.
 *
 * @param grid The grid.
 * @param slot The cell, 0 to the grid's cell count.
 * @return Its row, 0 for the top.
 */
static inline int ops_cell_row(const OpsGrid *grid, int slot)
{
    return slot % grid->rows;
}

/**
 * @brief Where a cell's bar starts across the screen.
 *
 * @param grid The grid.
 * @param slot The cell, 0 to the grid's cell count.
 * @return Its left edge.
 */
static inline int ops_cell_x(const OpsGrid *grid, int slot)
{
    return grid->col_x[ops_cell_col(grid, slot)] + grid->row_step[ops_cell_row(grid, slot)];
}

/**
 * @brief How far right a cell's reading may run.
 *
 * @param grid The grid.
 * @param slot The cell, 0 to the grid's cell count.
 * @return Its right edge.
 */
static inline int ops_cell_right(const OpsGrid *grid, int slot)
{
    return grid->col_right[ops_cell_col(grid, slot)] + grid->row_step[ops_cell_row(grid, slot)];
}

/**
 * @brief How much of the ops grid a readout fills.
 *
 * A big readout is saved in the slot it starts from, and the slots it covers are saved as empty.
 */
typedef enum
{
    OPS_SHAPE_SINGLE, ///< One slot
    OPS_SHAPE_TALL,   ///< A column, starting from its top slot
    OPS_SHAPE_WIDE,   ///< A row, starting from its left slot
    OPS_SHAPE_FULL,   ///< All four, starting upper left
} OpsShape;

/**
 * @brief A glyph drawn in code rather than read from a resource, such as the trend triangle.
 *
 * @param ctx The graphics context.
 * @param box The glyph's box.
 * @param color The colour the readings beside it take.
 */
typedef void (*OpsGlyph)(GContext *ctx, GRect box, GColor color);

/**
 * @brief One catalogue entry: the holder-box word, the glyph, and the value formatter.
 *
 * The two _for hooks are for readouts whose word or glyph moves with the reading, like the sun
 * countdown flipping between DAWN IN and DUSK IN. An entry sets the plain field or the hook,
 * never both. A glyph drawn in code takes the place of both icon fields.
 *
 * The small fields sit together at the end, which keeps a row to 24 bytes on the watch.
 */
typedef struct
{
    const char *label;                      ///< Fixed holder-box word, or NULL when label_for supplies it
    const char *(*label_for)(void);         ///< Word that moves with the reading, or NULL
    uint32_t  (*icon_for)(void);            ///< Glyph that moves with the reading, or NULL
    OpsGlyph    glyph;                      ///< Glyph drawn in code, or NULL for one from a resource or none
    void      (*text)(char *out, size_t n); ///< Value formatter, or NULL to leave the slot blank
    uint16_t    icon;                       ///< Fixed resource id, 0 for no glyph
    uint8_t     source;                     ///< The AnimSource whose news blinks its bar, and whose feed it needs, or 0 for none
    uint8_t     shape : 2;                  ///< An OpsShape, how much of the grid it fills. Anything past one slot is drawn by the face, not the table
    uint8_t     bare : 1;                   ///< Draws no bar of its own, as the clock has none
} OpsReadout;

/**
 * @brief The catalogue entry for a stored pick.
 *
 * A number past the end of the catalogue falls back to the empty entry, so a blob saved by a later
 * version can never point the face at nothing.
 *
 * @param id The stored OpsId.
 * @return The entry, never NULL.
 */
const OpsReadout *ops_entry(uint8_t id);

/**
 * @brief The holder-box word for an entry, resolved through label_for when it has one.
 *
 * @param entry The catalogue entry.
 * @return The word, or "" when the slot draws no label.
 */
const char *ops_label(const OpsReadout *entry);

/**
 * @brief The glyph for an entry, resolved through icon_for when it has one.
 *
 * @param entry The catalogue entry.
 * @return The resource id, or 0 when the slot draws no glyph.
 */
uint32_t ops_icon(const OpsReadout *entry);

/**
 * @brief Whether an entry has a glyph of either kind, so its reading keeps to the room beside it.
 *
 * @param entry The catalogue entry.
 * @return True for a resource glyph or one drawn in code.
 */
bool ops_has_glyph(const OpsReadout *entry);

/**
 * @brief Format an entry's value into a buffer, writing "" for a slot that shows nothing.
 *
 * @param entry The catalogue entry.
 * @param out Output buffer.
 * @param n Buffer size.
 */
void ops_text(const OpsReadout *entry, char *out, size_t n);

/**
 * @brief How much of the grid a pick fills.
 *
 * @param id The stored OpsId.
 * @return Its shape, OPS_SHAPE_SINGLE for an ordinary readout.
 */
OpsShape ops_shape(uint8_t id);

/**
 * @brief Which cell fills each cell of a grid, from the saved picks.
 *
 * A big pick only counts in a cell where the face draws it: a tall panel from the top of either
 * column, a full panel from the left column, and a wide panel from the left of its row. When two picks claim a
 * cell the earlier one keeps it, and a big pick that does not fit owns nothing. The settings page's
 * slot builder makes the same calls, so the watch never shows a different face from the one the
 * builder drew.
 *
 * @param grid The ops grid.
 * @param picks The saved picks, one a cell in cell order.
 * @param owner Receives the cell that fills each cell, or -1 for one nothing fills.
 */
void ops_owners(const OpsGrid *grid, const uint8_t *picks, int8_t *owner);

/** @} */
