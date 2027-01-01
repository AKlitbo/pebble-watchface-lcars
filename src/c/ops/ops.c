/**
 * @file ops.c
 * @brief The ops catalogue: one row per readout a slot can show.
 *
 * Indexed by OpsId so a row can never drift from the number that is persisted for it. The words
 * are the LCARS vocabulary the rest of the frame already speaks (SENSORS, STARDATE), which is why
 * the heart rate reads VITALS rather than "heart rate".
 */
#include "ops/ops.h"

#include "anim/anim.h"
#include "ops/ops_hrv.h"
#include "ops/ops_quotes.h"
#include "ops/ops_text.h"
#include "pebble/io/stores/health_store.h"
#include "ui/readouts.h"

// a word wider than the holder box gets clipped rather than wrapped, so these stay inside the
// nine characters LBL_OPS_A can hold at Antonio 10
static const OpsReadout s_catalog[OPS_PLUGIN_FIRST] = {
    [OPS_HEART]       = {.label = "VITALS",    .icon = RESOURCE_ID_ICON_HEART,       .text = readout_hr},
    [OPS_STEPS]       = {.label = "TRAVERSAL", .icon = RESOURCE_ID_ICON_FEET,        .text = readout_steps},
    [OPS_BATTERY]     = {.label = "POWER",     .icon = RESOURCE_ID_ICON_POWER,       .text = ops_text_battery},
    [OPS_PHONE_BATTERY] = {.label = "PHONE",   .icon = RESOURCE_ID_ICON_PHONE,       .text = ops_text_phone_battery},
    [OPS_CALORIES]    = {.label = "METABOLIC", .icon = RESOURCE_ID_ICON_CALORIES,    .text = ops_text_calories},
    [OPS_SLEEP]       = {.label = "REGEN",     .icon = RESOURCE_ID_ICON_SLEEP,       .text = ops_text_sleep},
    [OPS_ACTIVE]      = {.label = "EXERTION",  .icon = RESOURCE_ID_ICON_ACTIVE,      .text = ops_text_active},

    [OPS_MOON_PCT]    = {.label = "LUNAR",     .icon_for = ops_moon_icon,            .text = ops_text_moon_pct},
    [OPS_MOON_PHASE]  = {.label = "LUNAR",     .icon_for = ops_moon_icon,            .text = ops_text_moon_phase},
    [OPS_MOON_NEXT]   = {.label_for = ops_moon_next_label,
                         .icon_for = ops_moon_icon,                                  .text = ops_text_moon_next},

    [OPS_SUNRISE]     = {.label = "DAWN",      .icon = RESOURCE_ID_ICON_SUNRISE,     .text = ops_text_sunrise},
    [OPS_SUNSET]      = {.label = "DUSK",      .icon = RESOURCE_ID_ICON_SUNSET,      .text = ops_text_sunset},
    [OPS_DAYLIGHT]    = {.label = "DAYLIGHT",  .icon = RESOURCE_ID_ICON_SUN,         .text = ops_text_daylight},
    [OPS_SUN_NEXT]    = {.label_for = ops_sun_next_label,
                         .icon_for = ops_sun_next_icon,                              .text = ops_text_sun_next},

    [OPS_HUMIDITY]    = {.label = "ATMOS",     .icon = RESOURCE_ID_ICON_HUMIDITY,    .text = ops_text_humidity, .source = ANIM_SOURCE_WEATHER},
    [OPS_WIND]        = {.label = "AIRFLOW",   .icon = RESOURCE_ID_ICON_WIND,        .text = ops_text_wind, .source = ANIM_SOURCE_WEATHER},
    [OPS_UV]          = {.label = "UV INDEX",  .icon = RESOURCE_ID_ICON_UV,          .text = ops_text_uv, .source = ANIM_SOURCE_WEATHER},
    // the weather block's thermometer is cut 13x17 for its own taller box, so this row takes a
    // shorter one that fits the 14x14 ops glyph without losing its bulb
    [OPS_HILO]        = {.label = "RANGE",     .icon = RESOURCE_ID_ICON_THERMOMETER_SM, .text = ops_text_hilo, .source = ANIM_SOURCE_WEATHER},

    // the three calendar counts share one glyph. they are all a way of numbering a day
    [OPS_JULIAN]      = {.label = "JULIAN",    .icon = RESOURCE_ID_ICON_CALENDAR,    .text = ops_text_julian},
    [OPS_DAY_OF_YEAR] = {.label = "SOL",       .icon = RESOURCE_ID_ICON_CALENDAR,    .text = ops_text_day_of_year},
    [OPS_WEEK]        = {.label = "CYCLE",     .icon = RESOURCE_ID_ICON_CALENDAR,    .text = ops_text_week},

    // the row stays in the table so the empty pick resolves like any other
    [OPS_EMPTY]       = {0},

    // the same two readings the SENSORS block shows but sized to fit an ops row
    [OPS_WEATHER_TEMP] = {.label = "THERMAL", .icon = RESOURCE_ID_ICON_THERMOMETER_SM,
                          .text = readout_weather_temp, .source = ANIM_SOURCE_WEATHER},
    [OPS_WEATHER_COND] = {.label = "SKY",     .icon_for = ops_wx_icon,
                          .text = readout_weather_cond, .source = ANIM_SOURCE_WEATHER},

    // the tall weather block. one bar over a big condition glyph and a large
    // temperature filling both rows of its column
    // the row here carries only the word, and widgets/panels.c draws the rest
    [OPS_SENSORS]      = {.label = "SENSORS", .shape = OPS_SHAPE_TALL, .source = ANIM_SOURCE_WEATHER},

    // three other ways of saying what time it is
    // epoch takes no glyph on purpose: ten digits only fit once the row hands its icon space
    // back to the value, which layout does for any row with no glyph
    [OPS_EPOCH]        = {.label = "EPOCH",   .text = ops_text_epoch},
    [OPS_BEATS]        = {.label = "BEATS",   .icon = RESOURCE_ID_ICON_GLOBE,
                          .text = ops_text_beats},
    [OPS_ZONE_1]       = {.label_for = ops_zone_1_label, .icon = RESOURCE_ID_ICON_GLOBE,
                          .text = ops_text_zone_1},

    // the watch's own alarm, read straight off the alarm service
    [OPS_NEXT_ALARM]   = {.label = "ALARM",   .icon = RESOURCE_ID_ICON_ALARM,
                          .text = ops_text_next_alarm},

    // the bigger panels carry only the word, and widgets/panels.c draws the rest
    [OPS_WIDE_DAYLIGHT] = {.label = "DAYLIGHT",  .shape = OPS_SHAPE_WIDE},
    [OPS_WIDE_STEPS]    = {.label = "TRAVERSAL", .shape = OPS_SHAPE_WIDE},
    [OPS_FULL_HEART]    = {.label = "VITALS TODAY",    .shape = OPS_SHAPE_FULL},
    [OPS_FULL_STEPS]    = {.label = "TRAVERSAL TODAY", .shape = OPS_SHAPE_FULL},
    [OPS_WIDE_HEART]    = {.label = "VITALS",    .shape = OPS_SHAPE_WIDE},
    [OPS_WIDE_MUSIC]    = {.label = "AUDIO",     .shape = OPS_SHAPE_WIDE},
    [OPS_FULL_MUSIC]    = {.label = "AUDIO",     .shape = OPS_SHAPE_FULL},
    [OPS_FULL_AGENDA]   = {.label = "SCHEDULE",  .shape = OPS_SHAPE_FULL, .source = ANIM_SOURCE_CALENDAR},
    [OPS_WIDE_EVENT]    = {.label = "SCHEDULE",  .shape = OPS_SHAPE_WIDE, .source = ANIM_SOURCE_CALENDAR},

    // how far through each period the clock is. the hour and the day take a clock face, and the week
    // and the year the calendar
    [OPS_HOUR_PROGRESS] = {.label = "HOUR",    .icon = RESOURCE_ID_ICON_CLOCK,
                           .text = ops_text_hour_progress},
    [OPS_DAY_PROGRESS]  = {.label = "DAY",   .icon = RESOURCE_ID_ICON_CLOCK,
                           .text = ops_text_day_progress},
    [OPS_WEEK_PROGRESS] = {.label = "WEEK",     .icon = RESOURCE_ID_ICON_CALENDAR,
                           .text = ops_text_week_progress},
    [OPS_YEAR_PROGRESS] = {.label = "YEAR",    .icon = RESOURCE_ID_ICON_CALENDAR,
                           .text = ops_text_year_progress},
    [OPS_WIDE_HOUR_PROGRESS] = {.label = "HOUR",  .shape = OPS_SHAPE_WIDE},
    [OPS_WIDE_DAY_PROGRESS]  = {.label = "DAY", .shape = OPS_SHAPE_WIDE},
    [OPS_WIDE_WEEK_PROGRESS] = {.label = "WEEK",   .shape = OPS_SHAPE_WIDE},
    [OPS_WIDE_YEAR_PROGRESS] = {.label = "YEAR",  .shape = OPS_SHAPE_WIDE},

    [OPS_PRECIP]        = {.label = "PRECIP",    .icon = RESOURCE_ID_ICON_WX_SM_RAIN,
                           .text = ops_text_precip, .source = ANIM_SOURCE_WEATHER},
    [OPS_FEELS_LIKE]    = {.label = "FEELS LIKE", .icon = RESOURCE_ID_ICON_THERMOMETER_SM,
                           .text = ops_text_feels_like, .source = ANIM_SOURCE_WEATHER},
    // no glyph, so a four digit reading and its unit get the glyph's room
    [OPS_PRESSURE]      = {.label = "PRESSURE",  .text = ops_text_pressure, .source = ANIM_SOURCE_WEATHER},
    [OPS_DEW_POINT]     = {.label = "DEW POINT",  .icon = RESOURCE_ID_ICON_HUMIDITY,
                           .text = ops_text_dew_point, .source = ANIM_SOURCE_WEATHER},
    [OPS_DAYS_LEFT]     = {.label = "DAYS LEFT", .icon = RESOURCE_ID_ICON_CALENDAR,
                           .text = ops_text_days_left},
    [OPS_WEEKS_LEFT]    = {.label = "WEEKS LEFT", .icon = RESOURCE_ID_ICON_CALENDAR,
                           .text = ops_text_weeks_left},
    // a single slot that widgets/panels.c paints, since the days are drawn rather than written
    [OPS_WEEKDAYS]      = {.label = "WEEKDAY"},

    [OPS_FULL_FORECAST_HOURLY] = {.label = "HOURLY", .shape = OPS_SHAPE_FULL, .source = ANIM_SOURCE_WEATHER},
    [OPS_FULL_FORECAST_DAILY]  = {.label = "4-DAY",  .shape = OPS_SHAPE_FULL, .source = ANIM_SOURCE_WEATHER},

    [OPS_WIDE_UV]    = {.label = "UV INDEX", .shape = OPS_SHAPE_WIDE, .source = ANIM_SOURCE_WEATHER},
    [OPS_WIDE_MOON]  = {.label = "LUNAR",    .shape = OPS_SHAPE_WIDE},
    [OPS_WIDE_ALARM] = {.label = "ALARM",    .shape = OPS_SHAPE_WIDE},
    [OPS_WIDE_BEATS] = {.label = "BEATS",    .shape = OPS_SHAPE_WIDE},

    // the goal bars keep the words the single health readouts use, except distance, since RANGE
    // already names the temperature panel
    [OPS_WIDE_STEP_GOAL]     = {.label = "TRAVERSAL GOAL", .shape = OPS_SHAPE_WIDE, .source = ANIM_SOURCE_STEP_GOAL},
    [OPS_WIDE_DISTANCE_GOAL] = {.label = "DISTANCE GOAL",  .shape = OPS_SHAPE_WIDE, .source = ANIM_SOURCE_DISTANCE_GOAL},
    [OPS_WIDE_CALORIE_GOAL]  = {.label = "METABOLIC GOAL", .shape = OPS_SHAPE_WIDE, .source = ANIM_SOURCE_CALORIE_GOAL},
    [OPS_WIDE_ACTIVE_GOAL]   = {.label = "EXERTION GOAL",  .shape = OPS_SHAPE_WIDE, .source = ANIM_SOURCE_ACTIVE_GOAL},
    [OPS_WIDE_SLEEP_GOAL]    = {.label = "REGEN GOAL",     .shape = OPS_SHAPE_WIDE},

    // the word moves with the countdown the way the single one's does, DAWN IN or DUSK IN
    [OPS_WIDE_SUN_NEXT] = {.label_for = ops_sun_next_label, .shape = OPS_SHAPE_WIDE},

    // the tall panels fill a column, and widgets/panels.c draws everything under the word. a goal's
    // word drops the GOAL the wide bars carry, since a column's holder box only takes nine characters
    [OPS_TALL_STEP_GOAL]     = {.label = "TRAVERSAL", .shape = OPS_SHAPE_TALL, .source = ANIM_SOURCE_STEP_GOAL},
    [OPS_TALL_DISTANCE_GOAL] = {.label = "DISTANCE",  .shape = OPS_SHAPE_TALL, .source = ANIM_SOURCE_DISTANCE_GOAL},
    [OPS_TALL_CALORIE_GOAL]  = {.label = "METABOLIC", .shape = OPS_SHAPE_TALL, .source = ANIM_SOURCE_CALORIE_GOAL},
    [OPS_TALL_ACTIVE_GOAL]   = {.label = "EXERTION",  .shape = OPS_SHAPE_TALL, .source = ANIM_SOURCE_ACTIVE_GOAL},
    [OPS_TALL_SLEEP_GOAL]    = {.label = "REGEN",     .shape = OPS_SHAPE_TALL},
    [OPS_TALL_HEART]         = {.label = "VITALS",    .shape = OPS_SHAPE_TALL},
    [OPS_TALL_STEPS_HOURS]   = {.label = "TRAVERSAL", .shape = OPS_SHAPE_TALL},
    [OPS_TALL_HEART_HOURS]   = {.label = "VITALS",    .shape = OPS_SHAPE_TALL},
    [OPS_TALL_BATTERY]       = {.label = "POWER",     .shape = OPS_SHAPE_TALL},
    [OPS_TALL_ALARM]         = {.label = "ALARM",     .shape = OPS_SHAPE_TALL},
    [OPS_TALL_BEATS]         = {.label = "BEATS",     .shape = OPS_SHAPE_TALL},
    [OPS_TALL_SUN_NEXT]      = {.label_for = ops_sun_next_label, .shape = OPS_SHAPE_TALL},
    [OPS_TALL_DAYLIGHT]      = {.label = "DAYLIGHT",  .shape = OPS_SHAPE_TALL},
    [OPS_TALL_MOON]          = {.label = "LUNAR",     .shape = OPS_SHAPE_TALL},
    [OPS_TALL_UV]            = {.label = "UV INDEX",  .shape = OPS_SHAPE_TALL, .source = ANIM_SOURCE_WEATHER},
    [OPS_TALL_HOUR_PROGRESS] = {.label = "HOUR",      .shape = OPS_SHAPE_TALL},
    [OPS_TALL_DAY_PROGRESS]  = {.label = "DAY",       .shape = OPS_SHAPE_TALL},
    [OPS_TALL_WEEK_PROGRESS] = {.label = "WEEK",      .shape = OPS_SHAPE_TALL},
    [OPS_TALL_YEAR_PROGRESS] = {.label = "YEAR",      .shape = OPS_SHAPE_TALL},
    [OPS_TALL_EVENT]         = {.label = "SCHEDULE",  .shape = OPS_SHAPE_TALL, .source = ANIM_SOURCE_CALENDAR},

    // the clock and the date fill a 2x2 block each. layout draws their text in its own zones, so the
    // rows carry no formatter. the clock sits bare on the black, and the date keeps its STARDATE bar
    [OPS_CLOCK]              = {.shape = OPS_SHAPE_FULL, .bare = true},
    [OPS_STARDATE]           = {.label = "STARDATE",  .shape = OPS_SHAPE_FULL},
    [OPS_CLOCK_COMPACT]      = {.shape = OPS_SHAPE_WIDE, .bare = true},
    [OPS_STARDATE_COMPACT]   = {.label = "STARDATE",  .shape = OPS_SHAPE_WIDE},

    // a single's word is its first quote's ticker and its glyph the trend triangle, drawn in code.
    // widgets/panels.c draws the bigger ones under their word, from the same code for both stores
    [OPS_STOCK]       = {.label_for = ops_stock_label,  .glyph = ops_stock_glyph,  .text = ops_text_stock, .source = ANIM_SOURCE_STOCKS},
    [OPS_TALL_STOCK]  = {.label = "STOCK",     .shape = OPS_SHAPE_TALL, .source = ANIM_SOURCE_STOCKS},
    [OPS_WIDE_STOCK]  = {.label = "STOCKS",    .shape = OPS_SHAPE_WIDE, .source = ANIM_SOURCE_STOCKS},
    [OPS_FULL_STOCK]  = {.label = "WATCHLIST", .shape = OPS_SHAPE_FULL, .source = ANIM_SOURCE_STOCKS},
    [OPS_CRYPTO]      = {.label_for = ops_crypto_label, .glyph = ops_crypto_glyph, .text = ops_text_crypto, .source = ANIM_SOURCE_CRYPTO},
    [OPS_TALL_CRYPTO] = {.label = "CRYPTO",    .shape = OPS_SHAPE_TALL, .source = ANIM_SOURCE_CRYPTO},
    [OPS_WIDE_CRYPTO] = {.label = "CRYPTO",    .shape = OPS_SHAPE_WIDE, .source = ANIM_SOURCE_CRYPTO},
    [OPS_FULL_CRYPTO] = {.label = "CRYPTO",    .shape = OPS_SHAPE_FULL, .source = ANIM_SOURCE_CRYPTO},

    [OPS_HRV]             = {.label = "HRV",         .glyph = ops_hrv_glyph,         .text = ops_text_hrv},
    [OPS_HRV_TREND]       = {.label = "HRV TREND",   .glyph = ops_hrv_trend_glyph,   .text = ops_text_hrv},
    [OPS_HRV_NIGHT]       = {.label = "REGEN HRV",   .icon = RESOURCE_ID_ICON_SLEEP, .text = ops_text_hrv_night},
    [OPS_TALL_HRV]        = {.label = "HRV",         .shape = OPS_SHAPE_TALL},
    [OPS_TALL_HRV_HOURS]  = {.label = "HRV",         .shape = OPS_SHAPE_TALL},
    [OPS_TALL_HEART_HRV]  = {.label = "VITALS",      .shape = OPS_SHAPE_TALL},
    [OPS_TALL_HRV_STATES] = {.label = "HRV STATE",   .shape = OPS_SHAPE_TALL},
    [OPS_WIDE_HRV]        = {.label = "HRV",         .shape = OPS_SHAPE_WIDE},
    [OPS_WIDE_HRV_RECENT] = {.label = "HRV 2 HOURS", .shape = OPS_SHAPE_WIDE},
    [OPS_FULL_HRV]        = {.label = "HRV TODAY",   .shape = OPS_SHAPE_FULL},
    [OPS_FULL_HRV_TUNING] = {.label = "HRV TUNING",  .shape = OPS_SHAPE_FULL},
};

// the Plugin panels share one row for each shape. the word on each one's bar is the reading's, which
// layout.c asks panel_plugin.c for, and panel_plugin.c draws everything under it
static const OpsReadout s_plugin_rows[PLUGIN_IDS_SHAPES] = {
    [OPS_SHAPE_SINGLE] = {.shape = OPS_SHAPE_SINGLE},
    [OPS_SHAPE_TALL] = {.shape = OPS_SHAPE_TALL},
    [OPS_SHAPE_WIDE] = {.shape = OPS_SHAPE_WIDE},
    [OPS_SHAPE_FULL] = {.shape = OPS_SHAPE_FULL},
};

// the Plugin panels' ids are saved on both sides, so the run has to start where plugin_ids.h says, and
// its shapes have to come in OpsShape's order
_Static_assert(OPS_PLUGIN_FIRST == PLUGIN_IDS_FIRST, "the Plugin panel ids have to start at 108");
_Static_assert(OPS_SHAPE_SINGLE == 0 && OPS_SHAPE_TALL == 1 && OPS_SHAPE_WIDE == 2 && OPS_SHAPE_FULL == 3,
               "plugin_id_shape counts the shapes in OpsShape's order");
_Static_assert(OPS_COUNT == OPS_PLUGIN_LAST + 1, "a readout after the Plugin panels needs a table of its own in ops_entry");

uint8_t ops_on_this_watch(uint8_t id)
{
#if HEALTH_HR_SENSOR
    return id;
#else
    switch (id)
    {
        case OPS_HEART: return OPS_HUMIDITY;
        case OPS_FULL_HEART: return OPS_FULL_STEPS;
        case OPS_WIDE_HEART: return OPS_WIDE_STEPS;
        case OPS_TALL_HEART: return OPS_TALL_STEP_GOAL;
        case OPS_TALL_HEART_HOURS: return OPS_TALL_STEPS_HOURS;
        case OPS_HRV: return OPS_ACTIVE;
        case OPS_HRV_TREND: return OPS_CALORIES;
        case OPS_HRV_NIGHT: return OPS_SLEEP;
        case OPS_TALL_HRV: return OPS_TALL_ACTIVE_GOAL;
        case OPS_TALL_HRV_HOURS: return OPS_TALL_STEPS_HOURS;
        case OPS_TALL_HEART_HRV: return OPS_TALL_STEP_GOAL;
        case OPS_TALL_HRV_STATES: return OPS_TALL_SLEEP_GOAL;
        case OPS_WIDE_HRV: return OPS_WIDE_STEPS;
        case OPS_WIDE_HRV_RECENT: return OPS_WIDE_ACTIVE_GOAL;
        case OPS_FULL_HRV: return OPS_FULL_STEPS;
        case OPS_FULL_HRV_TUNING: return OPS_FULL_STEPS;
        default: return id;
    }
#endif
}

const OpsReadout *ops_entry(uint8_t id)
{
    // a blob written by a later build can carry a number this one has no row for, so fall back
    // to the empty row rather than reading off the end of the table
    if (id >= OPS_COUNT)
    {
        return &s_catalog[OPS_EMPTY];
    }

    if (plugin_id_is(id))
    {
        return &s_plugin_rows[plugin_id_shape(id)];
    }

    return &s_catalog[id];
}

const char *ops_label(const OpsReadout *entry)
{
    if (entry->label_for)
    {
        return entry->label_for();
    }

    return entry->label ? entry->label : "";
}

uint32_t ops_icon(const OpsReadout *entry)
{
    if (entry->icon_for)
    {
        return entry->icon_for();
    }

    return entry->icon;
}

bool ops_has_glyph(const OpsReadout *entry)
{
    return entry->glyph || ops_icon(entry) != 0;
}

void ops_text(const OpsReadout *entry, char *out, size_t n)
{
    if (!entry->text)
    {
        out[0] = '\0';
        return;
    }

    entry->text(out, n);
}

OpsShape ops_shape(uint8_t id)
{
    return ops_entry(id)->shape;
}

/**
 * @brief The cells a pick fills when it starts from a cell.
 *
 * A big pick fills the cells after the one it starts from, so the cells it covers always come later
 * in cell order than the one it is saved in.
 *
 * @param grid The ops grid.
 * @param id The pick.
 * @param slot The cell it starts from.
 * @param cells Receives the cells it fills.
 * @return How many it fills, or 0 when it does not fit there.
 */
static int cells_for(const OpsGrid *grid, uint8_t id, int slot, int cells[OPS_CELLS_MAX])
{
    OpsShape shape = ops_shape(id);
    int cols = (shape == OPS_SHAPE_WIDE || shape == OPS_SHAPE_FULL) ? 2 : 1;
    int rows = (shape == OPS_SHAPE_TALL || shape == OPS_SHAPE_FULL) ? 2 : 1;
    int col0 = ops_cell_col(grid, slot);
    int row0 = ops_cell_row(grid, slot);

    if (col0 + cols > grid->cols || row0 + rows > grid->rows)
    {
        return 0;
    }

    int count = 0;

    for (int col = col0; col < col0 + cols; col++)
    {
        for (int row = row0; row < row0 + rows; row++)
        {
            cells[count++] = col * grid->rows + row;
        }
    }

    return count;
}

void ops_owners(const OpsGrid *grid, const uint8_t *picks, int8_t *owner)
{
    int cell_count = ops_cell_count(grid);

    for (int slot = 0; slot < cell_count; slot++)
    {
        owner[slot] = -1;
    }

    for (int slot = 0; slot < cell_count; slot++)
    {
        if (picks[slot] == OPS_EMPTY || picks[slot] >= OPS_COUNT || owner[slot] >= 0)
        {
            continue;
        }

        int cells[OPS_CELLS_MAX];
        int count = cells_for(grid, picks[slot], slot, cells);
        bool free = count > 0;

        for (int i = 0; i < count; i++)
        {
            if (owner[cells[i]] >= 0)
            {
                free = false;
            }
        }

        if (!free)
        {
            continue;
        }

        for (int i = 0; i < count; i++)
        {
            owner[cells[i]] = (int8_t)slot;
        }
    }
}
