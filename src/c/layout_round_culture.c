/**
 * @file layout_round_culture.c
 * @brief What the Klingon and Romulan layouts draw and place the same way on a round watch: the coordinates
 * on their blocks, the date's plate, the gauges that follow the border, and all of Engineering and
 * Transporter but the few places that differ. Each culture's file puts these together with its own pieces.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_round_culture.h"

#ifdef PBL_ROUND

#include "draw/fonts.h"
#include "settings_schema.h"
#include "ui/readouts.h"
#include "widgets/widgets.h"
#include "widgets/panels.h"
#include "io/stores/system_store.h"

// --- Grids ---

#define ENGINEERING_ROW(n) (ROUND_CULTURE_ENGINEERING_ROW_0 + (n) * ROUND_CULTURE_ROW_H)

OpsGrid layout_round_culture_engineering_grid = {
    .cols = 1,
    .rows = 6,
    .col_x = {ROUND_CULTURE_ENGINEERING_COL},
    .col_right = {ROUND_CULTURE_ENGINEERING_COL + 69},
    .row_y = {ENGINEERING_ROW(0), ENGINEERING_ROW(1), ENGINEERING_ROW(2), ENGINEERING_ROW(3), ENGINEERING_ROW(4), ENGINEERING_ROW(5)},
    .bottom = ENGINEERING_ROW(6),
};

OpsGrid layout_round_culture_transporter_grid = {
    ROUND_CULTURE_GRID(3, ROUND_CULTURE_TRANSPORTER_ROW, ROUND_CULTURE_TRANSPORTER_ROW_H),
    .row_y = {ROUND_CULTURE_TRANSPORTER_ROW, ROUND_CULTURE_TRANSPORTER_ROW + ROUND_CULTURE_TRANSPORTER_ROW_H,
              ROUND_CULTURE_TRANSPORTER_ROW + 2 * ROUND_CULTURE_TRANSPORTER_ROW_H},
};

void layout_round_culture_place_grids(void)
{
    layout_place_column(&layout_round_culture_engineering_grid, ROUND_CULTURE_ENGINEERING_COL,
                        ROUND_CULTURE_ENGINEERING_COL + 69);

    int step = lcars_rail_right() ? -ROUND_CULTURE_ENGINEERING_STEP : ROUND_CULTURE_ENGINEERING_STEP;

    layout_round_culture_engineering_grid.row_step[2] = step;
    layout_round_culture_engineering_grid.row_step[3] = step;
}

// --- Words on the Blocks ---

/** @brief How wide some text is on one line. */
static int text_width(const char *text, GFont font)
{
    return graphics_text_layout_get_content_size(text, font, GRect(0, 0, 200, 20), GTextOverflowModeFill,
                                                 GTextAlignmentLeft).w;
}

/** @brief Draws some text in its box on the screen. */
static void draw_text(GContext *ctx, const char *text, GFont font, GRect box, GTextAlignment align, GColor colour)
{
    graphics_context_set_text_color(ctx, colour);
    graphics_draw_text(ctx, text, font, box, GTextOverflowModeFill, align, NULL);
}

void layout_round_draw_small(GContext *ctx, const char *text, GRect box, GTextAlignment align, GColor colour)
{
    draw_text(ctx, text, fonts_get(FONT_ANTONIO_10), box, align, colour);
}

void layout_round_draw_coordinate(GContext *ctx, bool latitude, GRect box, GTextAlignment align)
{
    char text[24];
    GFont font = fonts_get(FONT_ANTONIO_12);

    layout_culture_coordinate(text, sizeof(text), latitude);

    if (text_width(text, font) > box.size.w)
    {
        // its capitals are 2 rows shorter and sit a row nearer the top of their box
        box.origin.y += 2;
        font = fonts_get(FONT_ANTONIO_10);
    }

    draw_text(ctx, text, font, box, align, stardate_ink_over(box));
}

// --- Tactical ---

void layout_round_culture_place_tactical(int clock_cell, int date_cell)
{
    CultureColours colours = layout_colours();

    layout_round_place_clock_and_date(clock_cell, date_cell);
    layout_zones[ZONE_TIME].color = colours.clock;
    layout_zones[ZONE_MERIDIEM].color = colours.clock;
    layout_zones[ZONE_DATE].color = colours.reading;
}

// --- The Plate and the Gauges ---

/** @brief Draws the date on the plate at the top, in Antonio 12, or in 10 when it is too long for that. */
static void draw_plate_date(GContext *ctx, const RoundCulture *culture)
{
    char date[24];
    GFont font = fonts_get(FONT_ANTONIO_12);
    GColor colour = culture->plate_filled ? stardate_ink_over(culture->plate) : layout_colours().reading;

    readout_date(date, sizeof(date));

    if (text_width(date, font) > culture->plate.size.w)
    {
        layout_culture_draw_date(ctx, culture->plate_small, GTextAlignmentCenter, colour);
        return;
    }

    draw_text(ctx, date, font, culture->plate, GTextAlignmentCenter, colour);
}

/**
 * @brief How far a circle round the middle of the screen reaches to either side on a row.
 *
 * @param radius The circle's radius, under 182 so its square fits the working.
 * @param row The row of the screen.
 * @return The reach in pixels.
 */
static int circle_reach(int radius, int row)
{
    int from_middle = row - PBL_DISPLAY_HEIGHT / 2;
    int square = radius * radius - from_middle * from_middle;
    int reach = 0;

    // the whole part of the square root, found a bit at a time from the top
    for (int bit = 128; bit > 0; bit /= 2)
    {
        if ((reach + bit) * (reach + bit) <= square)
        {
            reach += bit;
        }
    }

    return reach;
}

/**
 * @brief Draws a gauge's slats up one side, each starting just inside the border on its own row, lit from
 * the bottom.
 *
 * @param ctx The graphics context.
 * @param culture What sets the culture apart.
 * @param count How many slats.
 * @param pct How full it is.
 * @param right Whether it is up the right side.
 */
static void draw_slats(GContext *ctx, const RoundCulture *culture, int count, int pct, bool right)
{
    int lit = widgets_lit_cells(pct, count);

    for (int slat = 0; slat < count; slat++)
    {
        int y = ROUND_CULTURE_GAUGE_SLATS_Y + slat * ROUND_CULTURE_SLAT_PITCH;
        int left = PBL_DISPLAY_WIDTH / 2 - circle_reach(culture->slat_radius, y + 1);

        graphics_context_set_fill_color(ctx, widgets_slat_colour(count - 1 - slat, lit));

        for (int row = 0; row < ROUND_CULTURE_SLAT_H; row++)
        {
            GRect run = GRect(left + 2 - row, y + row, ROUND_CULTURE_SLAT_W, 1);

            graphics_fill_rect(ctx, right ? layout_mirrored(run) : run, 0, GCornerNone);
        }
    }
}

/**
 * @brief Draws a word in the middle of a gauge's block, in the biggest of three sizes that fits.
 *
 * @param ctx The graphics context.
 * @param text The word.
 * @param middle The block's middle column with the gauge on the left.
 * @param y The block's top row.
 * @param room How wide the word may be.
 * @param right Whether the gauge is up the right side.
 */
static void draw_block_word(GContext *ctx, const char *text, int middle, int y, int room, bool right)
{
    static const FontId fonts[3] = {FONT_ANTONIO_14, FONT_ANTONIO_12, FONT_ANTONIO_10};

    // how far down the block each size's box starts, which puts its capitals in the middle of 16 rows
    static const int8_t drops[3] = {0, 1, 2};
    int size = 0;

    while (size < 2 && text_width(text, fonts_get(fonts[size])) > room)
    {
        size++;
    }

    // a word wider than its room even in the smallest size, as MOON is on Engineering, moves toward the border,
    // where the block has a little more
    if (text_width(text, fonts_get(fonts[size])) > room)
    {
        middle--;
    }

    GRect box = GRect(middle - 20, y + drops[size], 40, 18);

    if (right)
    {
        box = layout_mirrored(box);
    }

    draw_text(ctx, text, fonts_get(fonts[size]), box, GTextAlignmentCenter, stardate_ink_over(box));
}

/** @brief Draws LINK and QUIET at the foot, filled while their states are on. */
static void draw_foot(GContext *ctx, const RoundCulture *culture, GRect link, GRect quiet)
{
    bool outer = culture->foot_slants;

    layout_culture_draw_state(ctx, link, outer, true, ROUND_CULTURE_STATE_DROP, "LINK", system_store_bluetooth());
    layout_culture_draw_state(ctx, quiet, true, outer, ROUND_CULTURE_STATE_DROP, "QUIET", quiet_time_is_active());
}

// --- Engineering ---

void layout_round_culture_engineering_chrome(GContext *ctx, const RoundCulture *culture)
{
    bool right = lcars_rail_right();
    GTextAlignment near = right ? GTextAlignmentRight : GTextAlignmentLeft;
    GTextAlignment far = right ? GTextAlignmentLeft : GTextAlignmentRight;
    PanelGauge gauge;

    draw_plate_date(ctx, culture);
    layout_round_draw_coordinate(ctx, true, layout_on_rail(culture->engineering_lat), near);
    layout_round_draw_coordinate(ctx, false, layout_on_rail(culture->engineering_lon), far);

    panels_gauge(lcars_engineering_core(), true, &gauge);
    draw_slats(ctx, culture, ROUND_CULTURE_ENGINEERING_SLATS, gauge.pct, right);
    draw_block_word(ctx, gauge.word, ROUND_CULTURE_ENGINEERING_WORD_X, ROUND_CULTURE_GAUGE_WORD_Y,
                    ROUND_CULTURE_ENGINEERING_GAUGE_ROOM, right);
    draw_block_word(ctx, gauge.text, ROUND_CULTURE_ENGINEERING_READING_X, ROUND_CULTURE_ENGINEERING_READING_Y,
                    ROUND_CULTURE_ENGINEERING_GAUGE_ROOM, right);

    layout_culture_draw_meridiem_box(ctx, ROUND_CULTURE_ENGINEERING_MERIDIEM, ROUND_CULTURE_ENGINEERING_BOX_TOP,
                                     ROUND_CULTURE_ENGINEERING_BOX_BOTTOM);
    draw_foot(ctx, culture, culture->engineering_link, culture->engineering_quiet);
}

void layout_round_culture_place_engineering(int clock_cell, int date_cell)
{
    CultureColours colours = layout_colours();

    layout_zones[ZONE_TIME].color = colours.clock;
    layout_zones[ZONE_MERIDIEM].color = colours.clock;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;

    if (layout_clock_is_beats())
    {
        layout_set_clock(layout_on_rail(ROUND_CULTURE_ENGINEERING_BEATS), FONT_ANTONIO_62,
                         layout_on_rail(ROUND_CULTURE_ENGINEERING_BEATS_WORD));
    }
    else
    {
        layout_set_clock(layout_on_rail(ROUND_CULTURE_ENGINEERING_HOURS), FONT_ANTONIO_100,
                         layout_on_rail(ROUND_CULTURE_ENGINEERING_MERIDIEM));
    }

    layout_zones[ZONE_MINUTES].rect = layout_on_rail(ROUND_CULTURE_ENGINEERING_MINUTES);
    layout_zones[ZONE_MINUTES].color = colours.word;
}

// --- Transporter ---

/** @brief Draws one of Transporter's gauges: its slats, between its word and its reading. */
static void draw_transporter_gauge(GContext *ctx, const RoundCulture *culture, uint8_t id, bool right)
{
    PanelGauge gauge;

    panels_gauge(id, true, &gauge);
    draw_slats(ctx, culture, ROUND_CULTURE_TRANSPORTER_SLATS, gauge.pct, right);
    draw_block_word(ctx, gauge.word, ROUND_CULTURE_TRANSPORTER_WORD_X, ROUND_CULTURE_GAUGE_WORD_Y,
                    ROUND_CULTURE_TRANSPORTER_GAUGE_ROOM, right);
    draw_block_word(ctx, gauge.text, ROUND_CULTURE_TRANSPORTER_READING_X, ROUND_CULTURE_TRANSPORTER_READING_Y,
                    ROUND_CULTURE_TRANSPORTER_GAUGE_ROOM, right);
}

void layout_round_culture_transporter_chrome(GContext *ctx, const RoundCulture *culture)
{
    char meridiem[4];

    draw_plate_date(ctx, culture);
    layout_round_draw_coordinate(ctx, true, culture->transporter_lat, GTextAlignmentLeft);
    layout_round_draw_coordinate(ctx, false, culture->transporter_lon, GTextAlignmentRight);

    readout_meridiem(meridiem, sizeof(meridiem));

    if (meridiem[0])
    {
        GRect box = ROUND_CULTURE_TRANSPORTER_MERIDIEM_BOX;

        graphics_context_set_fill_color(ctx, GColorBlack);
        graphics_fill_rect(ctx, box, 0, GCornerNone);
        layout_round_draw_small(ctx, meridiem, box, GTextAlignmentCenter, layout_colours().clock);
    }

    draw_transporter_gauge(ctx, culture, lcars_gauge_left(), false);
    draw_transporter_gauge(ctx, culture, lcars_gauge_right(), true);
    draw_foot(ctx, culture, culture->transporter_link, culture->transporter_quiet);
}

void layout_round_culture_place_transporter(int clock_cell, int date_cell)
{
    layout_culture_place_clock(ROUND_CULTURE_TRANSPORTER_TIME, GRectZero);
}

#endif
