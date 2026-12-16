/**
 * @file layout_round_klingon.c
 * @brief The Klingon layouts on a round watch: Stardate, Tactical, Engineering, and Transporter inside a
 * 16 sided border. Each has the same panels and settings as its emery one, with its own grids, chrome, and
 * places. What it draws the same way as the round Romulan ones is in layout_round_culture.c.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_round_culture.h"
#include "layout_round_klingon.h"

#ifdef PBL_ROUND

#include "draw/fonts.h"
#include "settings_schema.h"
#include "theme/theme.h"
#include "io/stores/system_store.h"

static OpsGrid s_stardate_grid = {
    ROUND_CULTURE_GRID(2, ROUND_KLINGON_STARDATE_ROW, ROUND_CULTURE_ROW_H),
    .row_y = {ROUND_KLINGON_STARDATE_ROW, ROUND_KLINGON_STARDATE_ROW + ROUND_CULTURE_ROW_H},
};

void layout_round_klingon_place_grids(void)
{
    layout_round_place_grid(&s_stardate_grid, ROUND_CULTURE_X);
}

// --- The Lamps and the Coordinates ---

/**
 * @brief Lights a lamp inside the black cut the frame leaves for it, a row at a time, so it stays even on
 * either side.
 *
 * @param ctx The graphics context.
 * @param top Its first row.
 * @param up True for one pointing up, false for one pointing down.
 */
static void light_lamp(GContext *ctx, int top, bool up)
{
    graphics_context_set_fill_color(ctx, layout_colours().top);

    for (int row = 0; row < ROUND_KLINGON_LAMP_ROWS; row++)
    {
        int reach = (up ? row : ROUND_KLINGON_LAMP_ROWS - 1 - row) / 2;

        graphics_fill_rect(ctx, layout_on_rail(GRect(ROUND_KLINGON_LAMP_X - reach, top + row, 2 * reach + 1, 1)), 0,
                           GCornerNone);
    }
}

/**
 * @brief Draws the lamps and the coordinates either side of the panels: LINK's lamp over QUIET's, each lit
 * while its state is on, and the latitude over the longitude.
 *
 * @param ctx The graphics context.
 * @param y The first block's top row.
 * @param coords_x Where the coordinates start with the rail on the left.
 */
static void draw_sides(GContext *ctx, int y, int coords_x)
{
    GTextAlignment far = lcars_rail_right() ? GTextAlignmentRight : GTextAlignmentLeft;
    GRect link = layout_on_rail(ROUND_KLINGON_LINK_WORD(y));
    GRect quiet = layout_on_rail(ROUND_KLINGON_QUIET_WORD(y));

    if (system_store_bluetooth())
    {
        light_lamp(ctx, y + ROUND_KLINGON_LINK_LAMP_DROP, true);
    }

    if (quiet_time_is_active())
    {
        light_lamp(ctx, y + ROUND_KLINGON_QUIET_LAMP_DROP, false);
    }

    layout_round_draw_small(ctx, "LINK", link, GTextAlignmentCenter, stardate_ink_over(link));
    layout_round_draw_small(ctx, "QUIET", quiet, GTextAlignmentCenter, stardate_ink_over(quiet));
    layout_round_draw_coordinate(ctx, true, layout_on_rail(ROUND_KLINGON_LAT(coords_x, y)), far);
    layout_round_draw_coordinate(ctx, false, layout_on_rail(ROUND_KLINGON_LON(coords_x, y)), far);
}

// --- Stardate ---

/**
 * @brief Where a row of Stardate's ladder starts, so each bar ends against the hexagon's slant. The slant
 * moves 16 pixels right for every 36 rows down, from x=26 on row 92, and a bar is 12 wide and ends 2 short.
 *
 * @param row The bar row.
 * @return Its left edge with the rail on the left.
 */
static int stardate_ladder_x(int row)
{
    return 12 + (row - 92) * 16 / 36;
}

static const LadderSpec s_stardate_ladder = {
    .top = ROUND_KLINGON_STARDATE_LADDER_TOP, .count = ROUND_CULTURE_LADDER_BARS, .pitch = ROUND_CULTURE_LADDER_PITCH,
    .w = 12, .h = ROUND_CULTURE_LADDER_BAR_H, .row_x = stardate_ladder_x,
};

/** @brief Stardate's chrome: the battery ladder, the AM/PM's tab over the colon, the lamps, and the coordinates. */
static void stardate_chrome(GContext *ctx)
{
    layout_culture_draw_ladder(ctx, &s_stardate_ladder);
    layout_culture_draw_meridiem_tab(ctx, ROUND_KLINGON_STARDATE_TIME);
    draw_sides(ctx, ROUND_KLINGON_STARDATE_LAMPS, ROUND_KLINGON_STARDATE_COORDS_X);
}

/**
 * @brief Stardate's places: the clock in the hexagon, and the date between the triangles over it, stepping
 * down for a long format.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date has its own place.
 */
static void place_stardate(int clock_cell, int date_cell)
{
    static const FontId fonts[4] = {FONT_ANTONIO_20, FONT_ANTONIO_16, FONT_ANTONIO_14, FONT_ANTONIO_12};
    const GRect dates[4] = {ROUND_KLINGON_STARDATE_DATE(23, 26), ROUND_KLINGON_STARDATE_DATE(25, 22),
                            ROUND_KLINGON_STARDATE_DATE(26, 20), ROUND_KLINGON_STARDATE_DATE(27, 18)};

    layout_culture_place_clock(ROUND_KLINGON_STARDATE_TIME, GRectZero);
    layout_set_date(fonts, dates);
    layout_zones[ZONE_DATE].color = layout_colours().reading;
}

// --- Tactical ---

/**
 * @brief Where a row of Tactical's ladder starts, against the strut that closes the corner. The strut moves
 * 7 pixels left for every 16 rows down, and a bar starts 2 clear of it, at x=31 on row 93.
 *
 * @param row The bar row.
 * @return Its left edge with the rail on the left.
 */
static int tactical_ladder_x(int row)
{
    return 31 + (93 - row) * 7 / 16;
}

static const LadderSpec s_tactical_ladder = {
    .top = ROUND_KLINGON_TACTICAL_LADDER_TOP, .count = ROUND_CULTURE_LADDER_BARS, .pitch = ROUND_CULTURE_LADDER_PITCH,
    .w = 8, .h = ROUND_CULTURE_LADDER_BAR_H, .row_x = tactical_ladder_x,
};

/** @brief Tactical's chrome: the battery ladder in the corner, the lamps, and the coordinates. */
static void tactical_chrome(GContext *ctx)
{
    layout_culture_draw_ladder(ctx, &s_tactical_ladder);
    draw_sides(ctx, ROUND_KLINGON_TACTICAL_LAMPS, ROUND_KLINGON_TACTICAL_COORDS_X);
}

// --- Engineering and Transporter ---

static const RoundCulture s_klingon = {
    .plate = {{95, 9}, {70, 16}}, .plate_small = {{92, 12}, {76, 12}}, .slat_radius = 122,
    .engineering_lat = {{66, 23}, {33, 16}}, .engineering_lon = {{160, 23}, {36, 16}},
    .engineering_link = {{72, 223}, {32, 13}}, .engineering_quiet = {{156, 223}, {34, 13}},
    .transporter_lat = {{78, 27}, {39, 16}}, .transporter_lon = {{143, 27}, {40, 16}},
    .transporter_link = {{60, 212}, {36, 14}}, .transporter_quiet = {{164, 212}, {39, 14}},
};

/** @brief Engineering's chrome, as Klingon has it. */
static void engineering_chrome(GContext *ctx)
{
    layout_round_culture_engineering_chrome(ctx, &s_klingon);
}

/** @brief Transporter's chrome, as Klingon has it. */
static void transporter_chrome(GContext *ctx)
{
    layout_round_culture_transporter_chrome(ctx, &s_klingon);
}

const LayoutSpec layout_round_klingon_stardate = {
    .grids = &s_stardate_grid, .areas = 1, .pick = layout_stardate_pick, .culture = CULTURE_KLINGON,
    .chrome = stardate_chrome, .place = place_stardate, .build = layout_culture_build_stardate,
};

const LayoutSpec layout_round_klingon_tactical = {
    .grids = layout_round_tactical_grids, .areas = AREAS_MAX, .pick = lcars_slot_tactical, .places_clock = true,
    .culture = CULTURE_KLINGON, .chrome = tactical_chrome, .place = layout_round_culture_place_tactical,
    .build = layout_culture_build_tactical,
};

const LayoutSpec layout_round_klingon_engineering = {
    .grids = &layout_round_culture_engineering_grid, .areas = 1, .pick = lcars_slot_engineering, .culture = CULTURE_KLINGON,
    .big_font = RESOURCE_ID_FONT_ANTONIO_80, .shows_gauge = layout_engineering_shows_gauge,
    .chrome = engineering_chrome, .place = layout_round_culture_place_engineering, .build = layout_build_stacked,
};

const LayoutSpec layout_round_klingon_transporter = {
    .grids = &layout_round_culture_transporter_grid, .areas = 1, .pick = lcars_slot_klingon_transporter, .culture = CULTURE_KLINGON,
    .shows_gauge = layout_transporter_shows_gauge, .chrome = transporter_chrome, .place = layout_round_culture_place_transporter,
    .build = layout_build_transporter,
};

#endif
