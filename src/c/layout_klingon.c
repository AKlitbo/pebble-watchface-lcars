/**
 * @file layout_klingon.c
 * @brief The Klingon layouts: Klingon Transporter, Klingon Engineering, and Klingon Stardate. Each one's
 * panel grid, the chrome it draws over its frame, where its text goes, the text slots it builds, and its
 * spec.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_klingon.h"

#include "draw/fonts.h"
#include "settings_schema.h"
#include "theme/theme.h"
#include "io/stores/system_store.h"

// Klingon Engineering's panels: Engineering's column of six, down the right beside the tall hexagon, or
// down the left when mirrored. layout_klingon_place_grids puts the column on its side
static OpsGrid s_klingon_engineering_grid = {
    .cols = 1,
    .rows = 6,
    .col_x = {KLINGON_ENGINEERING_COL},
    .col_right = {KLINGON_ENGINEERING_R},
    .row_y = {CULTURE_ENGINEERING_ROW(0), CULTURE_ENGINEERING_ROW(1), CULTURE_ENGINEERING_ROW(2), CULTURE_ENGINEERING_ROW(3),
              CULTURE_ENGINEERING_ROW(4), CULTURE_ENGINEERING_ROW(5)},
    .bottom = CULTURE_ENGINEERING_ROW(6),
};

// Klingon Transporter's six panels, two columns of three between its gauges. it has no mirrored frame either
static OpsGrid s_klingon_transporter_grid = {
    .cols = 2,
    .rows = KLINGON_TRANSPORTER_ROWS,
    .col_x = {CULTURE_COL_L, CULTURE_COL_R},
    .col_right = {CULTURE_R_L, CULTURE_R_R},
    .row_y = {KLINGON_TRANSPORTER_ROW_TOP, KLINGON_TRANSPORTER_ROW_TOP + KLINGON_TRANSPORTER_ROW_PITCH, KLINGON_TRANSPORTER_ROW_TOP + 2 * KLINGON_TRANSPORTER_ROW_PITCH},
    .bottom = KLINGON_TRANSPORTER_BOTTOM,
};

// Klingon Stardate's four panels, two columns of two under the clock. they sit in the middle of the face,
// clear of the elbows on either side, so they stay where they are when the frame is mirrored
static OpsGrid s_klingon_stardate_grid = {
    .cols = 2,
    .rows = 2,
    .col_x = {CULTURE_COL_L, CULTURE_COL_R},
    .col_right = {CULTURE_R_L, KLINGON_STARDATE_R_R},
    .row_y = {KLINGON_STARDATE_ROW_TOP, KLINGON_STARDATE_ROW_TOP + KLINGON_STARDATE_ROW_PITCH},
    .bottom = KLINGON_STARDATE_BOTTOM,
};

void layout_klingon_place_grids(void)
{
    layout_place_column(&s_klingon_engineering_grid, KLINGON_ENGINEERING_COL, KLINGON_ENGINEERING_R);
}

/**
 * @brief Draw the Klingon layouts' top row: the date ending beside the crown and the latitude after it.
 * A mirrored frame has its crown left of centre, so the date starts beside it and reads right, with the
 * latitude before the crown.
 *
 * @param ctx The graphics context.
 */
static void draw_klingon_top(GContext *ctx)
{
    layout_culture_draw_date(ctx, layout_on_rail(KLINGON_DATE),
                             layout_rail_right() ? GTextAlignmentLeft : GTextAlignmentRight, layout_colours().reading);
    layout_culture_draw_lat(ctx, false);
}

/**
 * @brief Draw the Klingon layouts' foot: the phone link and Quiet Time in blocks at each end of it, each
 * with the end beside the strip of triangles slanted.
 *
 * @param ctx The graphics context.
 * @param drop How many rows lower than Klingon Transporter's the layout's foot sits.
 */
static void draw_klingon_foot(GContext *ctx, int drop)
{
    GRect link = KLINGON_LINK;
    link.origin.y += drop;

    layout_culture_draw_state(ctx, link, false, true, KLINGON_STATE_DROP, "LINK", system_store_bluetooth());
    layout_culture_draw_state(ctx, layout_mirrored(link), true, false, KLINGON_STATE_DROP, "QUIET",
                              quiet_time_is_active());
}

/**
 * @brief Klingon Transporter's chrome: the top row, a slat gauge down each side, the AM/PM above the
 * colon, and the foot. The frame image carries the rest.
 *
 * @param ctx The graphics context.
 */
static void klingon_transporter_chrome(GContext *ctx)
{
    draw_klingon_top(ctx);
    layout_culture_draw_gauge(ctx, lcars_gauge_left(), KLINGON_TRANSPORTER_WORD, KLINGON_TRANSPORTER_READING,
                              KLINGON_SLAT_TOP, KLINGON_SLAT_BOTTOM, false, KLINGON_SLAT_LEAN);
    layout_culture_draw_gauge(ctx, lcars_gauge_right(), layout_mirrored(KLINGON_TRANSPORTER_WORD),
                              layout_mirrored(KLINGON_TRANSPORTER_READING), KLINGON_SLAT_TOP, KLINGON_SLAT_BOTTOM, true,
                              KLINGON_SLAT_LEAN);
    layout_culture_draw_meridiem_tab(ctx, CULTURE_TRANSPORTER_TIME);
    draw_klingon_foot(ctx, 0);
}

/**
 * @brief Klingon Engineering's chrome: the top row, the power core as a slat gauge down the left, or the
 * right when mirrored, the AM/PM's box, and the foot. The frame image carries the rest.
 *
 * @param ctx The graphics context.
 */
static void klingon_engineering_chrome(GContext *ctx)
{
    draw_klingon_top(ctx);
    layout_culture_draw_gauge(ctx, lcars_engineering_core(), layout_on_rail(KLINGON_ENGINEERING_WORD),
                              layout_on_rail(KLINGON_ENGINEERING_READING), KLINGON_ENGINEERING_SLAT_TOP,
                              KLINGON_ENGINEERING_SLAT_BOTTOM, layout_rail_right(), KLINGON_SLAT_LEAN);
    layout_culture_draw_meridiem_box(ctx);
    draw_klingon_foot(ctx, KLINGON_ENGINEERING_FOOT_DROP);
}

/**
 * @brief Where a row of a battery ladder bar starts, so the bar sits against the strut on that row.
 *
 * The strut's far side leans 16 pixels right for every 36 rows up, and a bar starts 1.5 pixels clear of
 * it, at x=22 on the strut's foot at row 41.5. Taken at the row's middle, that start is
 * 22 + 16 * (41 - row) / 36. Worked in 36ths, adding half of 36 rounds it to the nearest pixel.
 *
 * @param row The bar row.
 * @return Its left edge with the rail on the left.
 */
static int ladder_row_x(int row)
{
    return (22 * 36 + 16 * (41 - row) + 18) / 36;
}

// Klingon Stardate's battery ladder, against the strut in the corner by the date. each row of a bar
// shifts with the strut, so the bars lean the way it does
static const LadderSpec s_klingon_ladder = {
    .top = KLINGON_LADDER_TOP, .count = KLINGON_LADDER_DASHES, .pitch = KLINGON_LADDER_PITCH,
    .w = KLINGON_LADDER_DASH_W, .h = KLINGON_LADDER_DASH_H, .row_x = ladder_row_x,
};

/**
 * @brief Klingon Stardate's chrome: the latitude beside the crown, the battery ladder, the AM/PM's tab
 * over the colon, and the foot. The frame image carries the rest.
 *
 * @param ctx The graphics context.
 */
static void klingon_stardate_chrome(GContext *ctx)
{
    layout_culture_draw_lat(ctx, false);
    layout_culture_draw_ladder(ctx, &s_klingon_ladder);
    layout_culture_draw_meridiem_tab(ctx, KLINGON_STARDATE_TIME);
    draw_klingon_foot(ctx, KLINGON_STARDATE_FOOT_DROP);
}

/**
 * @brief Klingon Transporter's places: the clock inside the hexagon in the theme's clock colour. Any
 * AM/PM is drawn with its chrome, above the colon. Its date, latitude, and gauges are drawn with its
 * chrome too.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn with its chrome.
 */
static void place_klingon_transporter(int clock_cell, int date_cell)
{
    layout_culture_place_clock(CULTURE_TRANSPORTER_TIME, GRectZero);
}

/**
 * @brief Klingon Stardate's places: the date at the top in the theme's reading colour, stepping down for
 * a long format, and the clock inside the hexagon under it the way Klingon Transporter's sits. Its
 * latitude and the battery ladder are drawn with its chrome.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date has its own place.
 */
static void place_klingon_stardate(int clock_cell, int date_cell)
{
    static const FontId fonts[4] = {FONT_ANTONIO_24, FONT_ANTONIO_20, FONT_ANTONIO_16, FONT_ANTONIO_14};
    const GRect dates[4] = {CULTURE_STARDATE_DATE_24, CULTURE_STARDATE_DATE_20, CULTURE_STARDATE_DATE_16,
                            CULTURE_STARDATE_DATE_14};

    layout_culture_place_clock(KLINGON_STARDATE_TIME, GRectZero);
    layout_set_date(fonts, dates);
    layout_zones[ZONE_DATE].color = layout_colours().reading;
}

// Klingon Transporter shares Transporter's two gauges, and its clock and cells build the way
// Transporter's do
const LayoutSpec layout_klingon_transporter = {
    .grids = &s_klingon_transporter_grid, .areas = 1, .pick = lcars_slot_klingon_transporter, .culture = CULTURE_KLINGON, .theme_text = true,
    .shows_gauge = layout_transporter_shows_gauge, .chrome = klingon_transporter_chrome, .place = place_klingon_transporter,
    .build = layout_build_transporter,
};

// Klingon Engineering shares Engineering's six picks and its power core pick
const LayoutSpec layout_klingon_engineering = {
    .grids = &s_klingon_engineering_grid, .areas = 1, .pick = lcars_slot_engineering, .culture = CULTURE_KLINGON,
    .theme_text = true, .big_font = RESOURCE_ID_FONT_ANTONIO_80, .shows_gauge = layout_engineering_shows_gauge,
    .chrome = klingon_engineering_chrome, .place = layout_culture_place_stacked_clock, .build = layout_build_stacked,
};

// Klingon Stardate shares the Stardate layout's four picks
const LayoutSpec layout_klingon_stardate = {
    .grids = &s_klingon_stardate_grid, .areas = 1, .pick = layout_stardate_pick, .culture = CULTURE_KLINGON, .theme_text = true,
    .chrome = klingon_stardate_chrome, .place = place_klingon_stardate, .build = layout_culture_build_stardate,
};
