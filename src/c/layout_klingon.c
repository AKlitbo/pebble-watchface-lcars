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
#include "draw/text.h"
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

// what sets the Klingon layouts' top row, gauges, and foot apart
static const SquareCulture s_klingon = {
    .date = KLINGON_DATE, .date_tile = false,
    .link = KLINGON_LINK, .quiet = KLINGON_QUIET, .foot_slants = false,
    .word_drop = KLINGON_STATE_DROP, .slat_lean = KLINGON_SLAT_LEAN,
    .transporter = {KLINGON_TRANSPORTER_WORD, KLINGON_TRANSPORTER_READING,
                    KLINGON_SLAT_TOP, KLINGON_SLAT_BOTTOM},
    .engineering = {KLINGON_ENGINEERING_WORD, KLINGON_ENGINEERING_READING,
                    KLINGON_ENGINEERING_SLAT_TOP, KLINGON_ENGINEERING_SLAT_BOTTOM},
    .engineering_foot_drop = KLINGON_ENGINEERING_FOOT_DROP,
};

/** @brief Transporter's chrome, as Klingon has it. */
static void transporter_chrome(GContext *ctx)
{
    layout_culture_transporter_chrome(ctx, &s_klingon);
}

/** @brief Engineering's chrome, as Klingon has it. */
static void engineering_chrome(GContext *ctx)
{
    layout_culture_engineering_chrome(ctx, &s_klingon);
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
    layout_culture_draw_foot(ctx, &s_klingon, KLINGON_STARDATE_FOOT_DROP);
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

/**
 * @brief Where a row of Klingon Tactical's ladder bar starts, against the corner strut on that row. It
 * works the same way as ladder_row_x, from the strut's foot at row 69.5.
 *
 * @param row The bar row.
 * @return Its left edge with the rail on the left.
 */
static int tactical_ladder_row_x(int row)
{
    return (22 * 36 + 16 * (69 - row) + 18) / 36;
}

// Klingon Tactical's battery ladder, against the corner strut by the clock bay
static const LadderSpec s_klingon_tactical_ladder = {
    .top = KLINGON_TACTICAL_LADDER_TOP, .count = KLINGON_LADDER_DASHES, .pitch = KLINGON_LADDER_PITCH,
    .w = KLINGON_LADDER_DASH_W, .h = KLINGON_LADDER_DASH_H, .row_x = tactical_ladder_row_x,
};

/**
 * @brief A column of the strip, flipped across the face when the rail is on the right.
 *
 * @param x The column with the rail on the left.
 * @return The column on the screen.
 */
static int on_rail_x(int x)
{
    return lcars_rail_right() ? PBL_DISPLAY_WIDTH - 1 - x : x;
}

/**
 * @brief Klingon Tactical's chrome: the battery ladder by the corner strut, the LINK and QUIET lamps in
 * Chang's lamp block, and the coordinates in the readout against the band. The frame image carries the
 * rest, and the panels, the clock, and the date are Tactical's.
 *
 * @param ctx The graphics context.
 */
static void klingon_tactical_chrome(GContext *ctx)
{
    layout_culture_draw_ladder(ctx, &s_klingon_tactical_ladder);
    layout_culture_draw_lamp(ctx, KLINGON_TACTICAL_LINK_BLOCK, NULL, KLINGON_TACTICAL_LAMP_X, true, "LINK",
                             KLINGON_TACTICAL_LINK_WORD, system_store_bluetooth());
    layout_culture_draw_lamp(ctx, KLINGON_TACTICAL_QUIET_BLOCK, NULL, KLINGON_TACTICAL_LAMP_X, false, "QUIET",
                             KLINGON_TACTICAL_QUIET_WORD, quiet_time_is_active());
    layout_culture_draw_coords(ctx, KLINGON_TACTICAL_LAT, KLINGON_TACTICAL_LON, GTextAlignmentRight);
}

// Klingon Transporter shares Transporter's two gauges, and its clock and cells build the way
// Transporter's do
const LayoutSpec layout_klingon_transporter = {
    .grids = &s_klingon_transporter_grid, .areas = 1, .pick = lcars_slot_klingon_transporter, .culture = CULTURE_KLINGON,
    .shows_gauge = layout_transporter_shows_gauge, .chrome = transporter_chrome, .place = layout_culture_place_transporter,
    .build = layout_build_transporter,
};

// Klingon Engineering shares Engineering's six picks and its power core pick
const LayoutSpec layout_klingon_engineering = {
    .grids = &s_klingon_engineering_grid, .areas = 1, .pick = lcars_slot_engineering, .culture = CULTURE_KLINGON,
    .big_font = RESOURCE_ID_FONT_ANTONIO_80, .shows_gauge = layout_engineering_shows_gauge,
    .chrome = engineering_chrome, .place = layout_culture_place_engineering, .build = layout_build_stacked,
};

// Klingon Tactical shares Tactical's twelve picks, its three grids, and its clock and date placed as
// panels, so its panels sit where Tactical's do and move with them when mirrored
const LayoutSpec layout_klingon_tactical = {
    .grids = layout_tactical_grids, .areas = AREAS_MAX, .pick = lcars_slot_tactical, .places_clock = true,
    .culture = CULTURE_KLINGON, .chrome = klingon_tactical_chrome,
    .place = layout_culture_place_tactical, .build = layout_culture_build_tactical,
};

// Klingon Stardate shares the Stardate layout's four picks
const LayoutSpec layout_klingon_stardate = {
    .grids = &s_klingon_stardate_grid, .areas = 1, .pick = lcars_slot_stardate, .culture = CULTURE_KLINGON,
    .chrome = klingon_stardate_chrome, .place = place_klingon_stardate, .build = layout_culture_build_stardate,
};
