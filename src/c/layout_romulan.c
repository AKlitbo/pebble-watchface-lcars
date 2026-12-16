/**
 * @file layout_romulan.c
 * @brief The Romulan layouts: Romulan Transporter, Romulan Engineering, and Romulan Stardate. Each one's
 * panel grid, the chrome it draws over its frame, where its text goes, and its spec. What they draw the
 * same way as the Klingon layouts is in layout_culture.c.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_romulan.h"

#include "draw/fonts.h"
#include "settings_schema.h"
#include "theme/theme.h"
#include "io/stores/system_store.h"

// Romulan Transporter's six panels, two columns of three between its gauges, inside the lower console.
// it has no mirrored frame
static OpsGrid s_romulan_transporter_grid = {
    .cols = 2,
    .rows = ROMULAN_TRANSPORTER_ROWS,
    .col_x = {CULTURE_COL_L, CULTURE_COL_R},
    .col_right = {CULTURE_R_L, CULTURE_R_R},
    .row_y = {ROMULAN_TRANSPORTER_ROW_TOP, ROMULAN_TRANSPORTER_ROW_TOP + ROMULAN_TRANSPORTER_ROW_PITCH,
              ROMULAN_TRANSPORTER_ROW_TOP + 2 * ROMULAN_TRANSPORTER_ROW_PITCH},
    .bottom = ROMULAN_TRANSPORTER_BOTTOM,
};

// Romulan Engineering's panels: Engineering's column of six, down the right beside the tall funnel, or
// down the left when mirrored. layout_romulan_place_grids puts the column on its side
static OpsGrid s_romulan_engineering_grid = {
    .cols = 1,
    .rows = 6,
    .col_x = {ROMULAN_ENGINEERING_COL},
    .col_right = {ROMULAN_ENGINEERING_R},
    .row_y = {CULTURE_ENGINEERING_ROW(0), CULTURE_ENGINEERING_ROW(1), CULTURE_ENGINEERING_ROW(2), CULTURE_ENGINEERING_ROW(3),
              CULTURE_ENGINEERING_ROW(4), CULTURE_ENGINEERING_ROW(5)},
    .bottom = CULTURE_ENGINEERING_ROW(6),
};

// Romulan Stardate's four panels, two columns of two in the lower console. they sit in the middle of the
// face, so they stay where they are when the frame is mirrored
static OpsGrid s_romulan_stardate_grid = {
    .cols = 2,
    .rows = 2,
    .col_x = {CULTURE_COL_L, CULTURE_COL_R},
    .col_right = {CULTURE_R_L, ROMULAN_STARDATE_R_R},
    .row_y = {ROMULAN_STARDATE_ROW_TOP, ROMULAN_STARDATE_ROW_TOP + ROMULAN_STARDATE_ROW_PITCH},
    .bottom = ROMULAN_STARDATE_BOTTOM,
};

void layout_romulan_place_grids(void)
{
    layout_place_column(&s_romulan_engineering_grid, ROMULAN_ENGINEERING_COL, ROMULAN_ENGINEERING_R);
}

/**
 * @brief Draw the Romulan top row on Transporter and Engineering: the date in black on its teal tile left
 * of the crown, and the latitude centred right of it. A mirrored frame flips both across the face.
 *
 * @param ctx The graphics context.
 */
static void draw_romulan_top(GContext *ctx)
{
    GRect date = layout_on_rail(ROMULAN_DATE);

    layout_culture_draw_date(ctx, date, GTextAlignmentCenter, stardate_ink_over(date));
    layout_culture_draw_lat(ctx, true);
}

/**
 * @brief Draw the Romulan foot: the phone link and Quiet Time in slanted tiles at each end of it.
 *
 * @param ctx The graphics context.
 * @param drop How many rows lower than Romulan Transporter's the layout's foot sits.
 */
static void draw_romulan_foot(GContext *ctx, int drop)
{
    GRect link = ROMULAN_LINK;
    GRect quiet = ROMULAN_QUIET;
    link.origin.y += drop;
    quiet.origin.y += drop;

    layout_culture_draw_state(ctx, link, true, true, ROMULAN_STATE_DROP, "LINK", system_store_bluetooth());
    layout_culture_draw_state(ctx, quiet, true, true, ROMULAN_STATE_DROP, "QUIET", quiet_time_is_active());
}

/**
 * @brief Romulan Transporter's chrome: the top row, a gauge down each side against its bracket, the AM/PM
 * above the colon, and the foot. The frame image carries the rest.
 *
 * @param ctx The graphics context.
 */
static void romulan_transporter_chrome(GContext *ctx)
{
    draw_romulan_top(ctx);
    layout_culture_draw_gauge(ctx, lcars_gauge_left(), ROMULAN_TRANSPORTER_WORD, ROMULAN_TRANSPORTER_READING,
                              ROMULAN_TRANSPORTER_SLAT_TOP, ROMULAN_TRANSPORTER_SLAT_BOTTOM, false, 0);
    layout_culture_draw_gauge(ctx, lcars_gauge_right(), layout_mirrored(ROMULAN_TRANSPORTER_WORD),
                              layout_mirrored(ROMULAN_TRANSPORTER_READING), ROMULAN_TRANSPORTER_SLAT_TOP,
                              ROMULAN_TRANSPORTER_SLAT_BOTTOM, true, 0);
    layout_culture_draw_meridiem_tab(ctx, CULTURE_TRANSPORTER_TIME);
    draw_romulan_foot(ctx, 0);
}

/**
 * @brief Romulan Engineering's chrome: the top row, the power core as a gauge down the left against its
 * bracket, or the right when mirrored, the AM/PM's box, and the foot. The frame image carries the rest.
 *
 * @param ctx The graphics context.
 */
static void romulan_engineering_chrome(GContext *ctx)
{
    draw_romulan_top(ctx);
    layout_culture_draw_gauge(ctx, lcars_engineering_core(), layout_on_rail(ROMULAN_ENGINEERING_WORD),
                              layout_on_rail(ROMULAN_ENGINEERING_READING), ROMULAN_ENGINEERING_SLAT_TOP,
                              ROMULAN_ENGINEERING_SLAT_BOTTOM, lcars_rail_right(), 0);
    layout_culture_draw_meridiem_box(ctx, CULTURE_ENGINEERING_MERIDIEM, CULTURE_ENGINEERING_BOX_TOP,
                                     CULTURE_ENGINEERING_BOX_BOTTOM);
    draw_romulan_foot(ctx, ROMULAN_ENGINEERING_FOOT_DROP);
}

/**
 * @brief Where a row of a battery tile starts, so the tile sits against the funnel's lower-left slant on
 * that row.
 *
 * The slant runs from x=14 on row 75 to x=38 on row 123, a pixel across for every two rows down, and its
 * outer line is 2 pixels wide. A tile ends before (row - 53) / 2, which leaves 2 clear pixels between it
 * and the line on every row, and starts its width before that.
 *
 * @param row The tile row.
 * @return Its left edge with the rail on the left.
 */
static int battery_row_x(int row)
{
    return (row - 53) / 2 - ROMULAN_BATTERY_TILE_W;
}

// Romulan Stardate's battery, a row of tiles against the funnel's lower-left slant
static const LadderSpec s_romulan_battery = {
    .top = ROMULAN_BATTERY_TOP, .count = ROMULAN_BATTERY_TILES, .pitch = ROMULAN_BATTERY_PITCH,
    .w = ROMULAN_BATTERY_TILE_W, .h = ROMULAN_BATTERY_TILE_H, .row_x = battery_row_x,
};

/**
 * @brief Romulan Stardate's chrome: the latitude beside the crown, the battery tiles, and the foot. The
 * frame image carries the rest, and the AM/PM in the tower is a text zone of its own.
 *
 * @param ctx The graphics context.
 */
static void romulan_stardate_chrome(GContext *ctx)
{
    layout_culture_draw_lat(ctx, true);
    layout_culture_draw_ladder(ctx, &s_romulan_battery);
    draw_romulan_foot(ctx, ROMULAN_STARDATE_FOOT_DROP);
}

/**
 * @brief Romulan Transporter's places: the clock inside the funnel in the theme's clock colour. Any AM/PM
 * is drawn with its chrome, above the colon. Its date, latitude, and gauges are drawn with its chrome too.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn with its chrome.
 */
static void place_romulan_transporter(int clock_cell, int date_cell)
{
    layout_culture_place_clock(CULTURE_TRANSPORTER_TIME, GRectZero);
}

/**
 * @brief Romulan Stardate's places: the date at the top in the theme's reading colour, stepping down for
 * a long format, the clock inside the funnel under it, and the AM/PM in the funnel's tower. Its latitude
 * and the battery are drawn with its chrome.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date has its own place.
 */
static void place_romulan_stardate(int clock_cell, int date_cell)
{
    static const FontId fonts[4] = {FONT_ANTONIO_24, FONT_ANTONIO_20, FONT_ANTONIO_16, FONT_ANTONIO_14};
    GRect dates[4] = {CULTURE_STARDATE_DATE_24, CULTURE_STARDATE_DATE_20, CULTURE_STARDATE_DATE_16,
                      CULTURE_STARDATE_DATE_14};

    for (int step = 0; step < 4; step++)
    {
        dates[step].origin.y += ROMULAN_STARDATE_DATE_DROP;
    }

    layout_culture_place_clock(ROMULAN_STARDATE_TIME, ROMULAN_STARDATE_MERIDIEM);
    layout_set_date(fonts, dates);
    layout_zones[ZONE_DATE].color = layout_colours().reading;
}

// Romulan Transporter shares Klingon Transporter's six picks and Transporter's two gauges
const LayoutSpec layout_romulan_transporter = {
    .grids = &s_romulan_transporter_grid, .areas = 1, .pick = lcars_slot_klingon_transporter, .culture = CULTURE_ROMULAN,
    .shows_gauge = layout_transporter_shows_gauge, .chrome = romulan_transporter_chrome,
    .place = place_romulan_transporter, .build = layout_build_transporter,
};

// Romulan Engineering shares Engineering's six picks and its power core pick
const LayoutSpec layout_romulan_engineering = {
    .grids = &s_romulan_engineering_grid, .areas = 1, .pick = lcars_slot_engineering, .culture = CULTURE_ROMULAN,
    .big_font = RESOURCE_ID_FONT_ANTONIO_80, .shows_gauge = layout_engineering_shows_gauge,
    .chrome = romulan_engineering_chrome, .place = layout_culture_place_stacked_clock, .build = layout_build_stacked,
};

/**
 * @brief Where a row of Romulan Tactical's battery tile starts: at the strip's edge on every row.
 *
 * @param row Unused, since the tiles start square at the left.
 * @return Their left edge with the rail on the left.
 */
static int tactical_battery_row_x(int row)
{
    (void)row;
    return ROMULAN_TACTICAL_BATTERY_LEFT;
}

/**
 * @brief How wide a row of Romulan Tactical's battery tile is, so it ends 3.5 pixels short of the
 * funnel's lower-left slant on that row.
 *
 * The slant falls 36 pixels across for every 42 rows down, from x=8 on row 28. A tile ends at
 * 8 + (row - 28) * 6 / 7 - 3.5 and starts at x=4, so its width is half a pixel plus six sevenths of a
 * pixel a row. Worked in fourteenths, adding 7 rounds it to the nearest pixel.
 *
 * @param row The tile row.
 * @return Its width.
 */
static int tactical_battery_row_w(int row)
{
    return (7 + 12 * (row - 28) + 7) / 14;
}

// Romulan Tactical's battery, a column of tiles in the funnel's corner, each ending on its slant
static const LadderSpec s_romulan_tactical_battery = {
    .top = ROMULAN_TACTICAL_BATTERY_TOP, .count = ROMULAN_BATTERY_TILES, .pitch = ROMULAN_TACTICAL_BATTERY_PITCH,
    .w = 0, .h = 2, .row_x = tactical_battery_row_x, .row_w = tactical_battery_row_w,
};

/**
 * @brief Romulan Tactical's chrome: the battery tiles in the funnel's corner, the LINK and QUIET cells in
 * the chip cluster, and the coordinates in the readout box under the radar. The frame image carries the
 * rest, and the panels, the clock, and the date are Tactical's.
 *
 * @param ctx The graphics context.
 */
static void romulan_tactical_chrome(GContext *ctx)
{
    layout_culture_draw_ladder(ctx, &s_romulan_tactical_battery);
    layout_culture_draw_state(ctx, layout_on_rail(ROMULAN_TACTICAL_LINK), false, false, ROMULAN_STATE_DROP, "LINK",
                              system_store_bluetooth());
    layout_culture_draw_state(ctx, layout_on_rail(ROMULAN_TACTICAL_QUIET), false, false, ROMULAN_STATE_DROP, "QUIET",
                              quiet_time_is_active());
    layout_culture_draw_coords(ctx, ROMULAN_TACTICAL_LAT, ROMULAN_TACTICAL_LON, GTextAlignmentCenter);
}

// Romulan Tactical shares Tactical's twelve picks, its three grids, and its clock and date placed as
// panels, the same way Klingon Tactical does
const LayoutSpec layout_romulan_tactical = {
    .grids = layout_tactical_grids, .areas = AREAS_MAX, .pick = lcars_slot_tactical, .places_clock = true,
    .culture = CULTURE_ROMULAN, .chrome = romulan_tactical_chrome,
    .place = layout_culture_place_tactical, .build = layout_culture_build_tactical,
};

// Romulan Stardate shares the Stardate layout's four picks
const LayoutSpec layout_romulan_stardate = {
    .grids = &s_romulan_stardate_grid, .areas = 1, .pick = layout_stardate_pick, .culture = CULTURE_ROMULAN,
    .chrome = romulan_stardate_chrome, .place = place_romulan_stardate,
    .build = layout_culture_build_stardate,
};
