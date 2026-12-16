/**
 * @file layout_round_romulan.c
 * @brief The Romulan layouts on a round watch: Stardate, Tactical, Engineering, and Transporter inside a
 * thin notched border. Each has the same panels and settings as its emery one, with its own grids, chrome,
 * and places. What it draws the same way as the round Klingon ones is in layout_round_culture.c.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_round_culture.h"
#include "layout_round_romulan.h"

#ifdef PBL_ROUND

#include "draw/fonts.h"
#include "settings_schema.h"
#include "ui/readouts.h"
#include "theme/theme.h"
#include "io/stores/system_store.h"

static OpsGrid s_stardate_grid = {
    ROUND_CULTURE_GRID(2, ROUND_ROMULAN_STARDATE_ROW, ROUND_CULTURE_ROW_H),
    .row_y = {ROUND_ROMULAN_STARDATE_ROW, ROUND_ROMULAN_STARDATE_ROW + ROUND_CULTURE_ROW_H},
};

void layout_round_romulan_place_grids(void)
{
    layout_round_place_grid(&s_stardate_grid, ROUND_CULTURE_X);
}

static const RoundCulture s_romulan = {
    .plate = {{95, 11}, {70, 16}}, .plate_small = {{93, 13}, {74, 12}}, .plate_filled = true,
    .slat_radius = 119, .foot_slants = true,
    .engineering_lat = {{69, 25}, {33, 16}}, .engineering_lon = {{156, 25}, {37, 16}},
    .engineering_link = {{69, 223}, {37, 12}}, .engineering_quiet = {{157, 223}, {39, 12}},
    .transporter_lat = {{65, 27}, {50, 16}}, .transporter_lon = {{145, 27}, {50, 16}},
    .transporter_link = {{56, 213}, {40, 13}}, .transporter_quiet = {{167, 213}, {42, 13}},
};

// --- The Tiles beside the Panels ---

/**
 * @brief Where a row of a tile starts, which is the column next to the border. The border's side is straight
 * down to row 153, and then moves 5 pixels right for every 12 rows down.
 *
 * @param row The row of the screen.
 * @return The tile's left edge with the rail on the left.
 */
static int tile_left(int row)
{
    return row <= 153 ? 7 : 7 + (row - 153) * 5 / 12;
}

/**
 * @brief Draws LINK or QUIET on its tile. The frame has the tile lit, so one that is off is painted over as
 * an outline that follows the border, with black inside and a dim word.
 *
 * @param ctx The graphics context.
 * @param y The tile's top row.
 * @param word LINK or QUIET.
 * @param on Whether that state is on.
 */
static void draw_tile(GContext *ctx, int y, const char *word, bool on)
{
    CultureColours colours = layout_colours();

    for (int row = 0; !on && row < ROUND_ROMULAN_TILE_H; row++)
    {
        int left = tile_left(y + row);
        GRect run = GRect(left, y + row, ROUND_ROMULAN_TILE_W - left, 1);

        graphics_context_set_fill_color(ctx, colours.off);
        graphics_fill_rect(ctx, layout_on_rail(run), 0, GCornerNone);

        if (row > 0 && row < ROUND_ROMULAN_TILE_H - 1)
        {
            run.origin.x++;
            run.size.w -= 2;
            graphics_context_set_fill_color(ctx, GColorBlack);
            graphics_fill_rect(ctx, layout_on_rail(run), 0, GCornerNone);
        }
    }

    GRect box = layout_on_rail(GRect(0, y + 3, ROUND_ROMULAN_TILE_W - ROUND_ROMULAN_TILE_WORD_GAP, 16));

    graphics_context_set_text_color(ctx, on ? stardate_ink_over(box) : colours.off_word);
    graphics_draw_text(ctx, word, fonts_get(FONT_ANTONIO_12), box,
                       GTextOverflowModeFill, lcars_rail_right() ? GTextAlignmentLeft : GTextAlignmentRight, NULL);
}

/**
 * @brief Draws what sits either side of the panels: LINK over QUIET, and the latitude over the longitude.
 *
 * @param ctx The graphics context.
 * @param y The first tile's top row.
 * @param coords_x Where the coordinates start with the rail on the left.
 */
static void draw_sides(GContext *ctx, int y, int coords_x)
{
    GTextAlignment far = lcars_rail_right() ? GTextAlignmentRight : GTextAlignmentLeft;

    draw_tile(ctx, y, "LINK", system_store_bluetooth());
    draw_tile(ctx, y + ROUND_ROMULAN_TILE_PITCH, "QUIET", quiet_time_is_active());
    layout_round_draw_coordinate(ctx, true, layout_on_rail(ROUND_ROMULAN_LAT(coords_x, y)), far);
    layout_round_draw_coordinate(ctx, false, layout_on_rail(ROUND_ROMULAN_LON(coords_x, y)), far);
}

// --- Stardate ---

/**
 * @brief Where a row of Stardate's battery starts, so each tile ends against the funnel's slant. The slant
 * moves a pixel right for every two rows down, and a tile starts at x=28 on row 84.
 *
 * @param row The tile row.
 * @return Its left edge with the rail on the left.
 */
static int stardate_battery_x(int row)
{
    return 26 + (row - 80) / 2;
}

static const LadderSpec s_stardate_battery = {
    .top = ROUND_ROMULAN_STARDATE_LADDER_TOP, .count = ROUND_CULTURE_LADDER_BARS,
    .pitch = ROUND_ROMULAN_STARDATE_LADDER_PITCH, .w = ROUND_ROMULAN_STARDATE_LADDER_W, .h = ROUND_CULTURE_LADDER_BAR_H,
    .row_x = stardate_battery_x,
};

/**
 * @brief Stardate's chrome: the battery's tiles, a lit chip in the tower when there is no AM or PM for it,
 * LINK and QUIET, and the coordinates.
 *
 * @param ctx The graphics context.
 */
static void stardate_chrome(GContext *ctx)
{
    char meridiem[4];

    layout_culture_draw_ladder(ctx, &s_stardate_battery);
    readout_meridiem(meridiem, sizeof(meridiem));

    if (!meridiem[0])
    {
        graphics_context_set_fill_color(ctx, layout_colours().lit);
        graphics_fill_rect(ctx, ROUND_ROMULAN_STARDATE_TOWER_CHIP, 0, GCornerNone);
    }

    draw_sides(ctx, ROUND_ROMULAN_STARDATE_TILES, ROUND_ROMULAN_STARDATE_COORDS_X);
}

/**
 * @brief Stardate's places: the clock in the funnel with its AM or PM in the tower, and the date between the
 * marks over them, stepping down for a long format.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date has its own place.
 */
static void place_stardate(int clock_cell, int date_cell)
{
    static const FontId fonts[4] = {FONT_ANTONIO_20, FONT_ANTONIO_16, FONT_ANTONIO_14, FONT_ANTONIO_12};
    const GRect dates[4] = {ROUND_ROMULAN_STARDATE_DATE(21, 26), ROUND_ROMULAN_STARDATE_DATE(23, 22),
                            ROUND_ROMULAN_STARDATE_DATE(24, 20), ROUND_ROMULAN_STARDATE_DATE(25, 18)};

    layout_culture_place_clock(ROUND_ROMULAN_STARDATE_TIME, ROUND_ROMULAN_STARDATE_MERIDIEM);
    layout_set_date(fonts, dates);
    layout_zones[ZONE_DATE].color = layout_colours().reading;
}

// --- Tactical ---

/**
 * @brief Where a row of Tactical's battery starts, against the line that closes the corner. The line moves 4
 * pixels left for every 9 rows down, and a bar starts 2 clear of it, at x=31 on row 92.
 *
 * @param row The bar row.
 * @return Its left edge with the rail on the left.
 */
static int tactical_battery_x(int row)
{
    return 31 + (92 - row) * 4 / 9;
}

static const LadderSpec s_tactical_battery = {
    .top = ROUND_ROMULAN_TACTICAL_LADDER_TOP, .count = ROUND_CULTURE_LADDER_BARS, .pitch = ROUND_CULTURE_LADDER_PITCH,
    .w = ROUND_ROMULAN_TACTICAL_LADDER_W, .h = ROUND_CULTURE_LADDER_BAR_H, .row_x = tactical_battery_x,
};

/** @brief Tactical's chrome: the battery in the corner, LINK and QUIET, and the coordinates. */
static void tactical_chrome(GContext *ctx)
{
    layout_culture_draw_ladder(ctx, &s_tactical_battery);
    draw_sides(ctx, ROUND_ROMULAN_TACTICAL_TILES, ROUND_ROMULAN_TACTICAL_COORDS_X);
}

// --- Engineering and Transporter ---

/** @brief Engineering's chrome, as Romulan has it. */
static void engineering_chrome(GContext *ctx)
{
    layout_round_culture_engineering_chrome(ctx, &s_romulan);
}

/** @brief Transporter's chrome, as Romulan has it. */
static void transporter_chrome(GContext *ctx)
{
    layout_round_culture_transporter_chrome(ctx, &s_romulan);
}

const LayoutSpec layout_round_romulan_stardate = {
    .grids = &s_stardate_grid, .areas = 1, .pick = layout_stardate_pick, .culture = CULTURE_ROMULAN,
    .chrome = stardate_chrome, .place = place_stardate, .build = layout_culture_build_stardate,
};

const LayoutSpec layout_round_romulan_tactical = {
    .grids = layout_round_tactical_grids, .areas = AREAS_MAX, .pick = lcars_slot_tactical, .places_clock = true,
    .culture = CULTURE_ROMULAN, .chrome = tactical_chrome, .place = layout_round_culture_place_tactical,
    .build = layout_culture_build_tactical,
};

const LayoutSpec layout_round_romulan_engineering = {
    .grids = &layout_round_culture_engineering_grid, .areas = 1, .pick = lcars_slot_engineering,
    .culture = CULTURE_ROMULAN, .big_font = RESOURCE_ID_FONT_ANTONIO_80, .shows_gauge = layout_engineering_shows_gauge,
    .chrome = engineering_chrome, .place = layout_round_culture_place_engineering, .build = layout_build_stacked,
};

const LayoutSpec layout_round_romulan_transporter = {
    .grids = &layout_round_culture_transporter_grid, .areas = 1, .pick = lcars_slot_klingon_transporter,
    .culture = CULTURE_ROMULAN, .shows_gauge = layout_transporter_shows_gauge, .chrome = transporter_chrome,
    .place = layout_round_culture_place_transporter, .build = layout_build_transporter,
};

#endif
