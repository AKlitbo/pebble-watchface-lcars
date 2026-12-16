/**
 * @file layout_round.c
 * @brief The Starfleet layouts on a round watch: Stardate, Tactical, Engineering, and Transporter in a
 * ring. Each has the same panels and settings as its emery one, with its own grids, chrome, and places.
 *
 * The Bluetooth and Quiet Time glyphs are not drawn here, since LINK and QUIET say the same on all four.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_round.h"

#ifdef PBL_ROUND

#include "draw/fonts.h"
#include "draw/ring_words.h"
#include "settings_schema.h"
#include "ui/readouts.h"
#include "theme/theme.h"
#include "widgets/widgets.h"
#include "widgets/panels.h"
#include "io/stores/system_store.h"

// --- Grids ---

/// two columns of two rows, row_h apart, from its first bar. the columns are placed on each build, since they follow the rail
#define ROUND_GRID(x, y, row_h)                                                                        \
    {.cols = 2, .rows = 2, .col_x = {(x), (x) + ROUND_COL_PITCH},                                      \
     .col_right = {(x) + ROUND_COL_PITCH - 3, (x) + ROUND_GRID_W}, .row_y = {(y), (y) + (row_h)},      \
     .bottom = (y) + 2 * (row_h)}

static OpsGrid s_stardate_grid = ROUND_GRID(ROUND_STARDATE_X, ROUND_STARDATE_GRID_Y, ROUND_STARDATE_ROW_H);

// Klingon and Romulan Tactical share these
OpsGrid layout_round_tactical_grids[AREAS_MAX] = {
    ROUND_GRID(ROUND_TACTICAL_X, ROUND_TACTICAL_TOP, ROUND_ROW_H),
    ROUND_GRID(ROUND_TACTICAL_X, ROUND_TACTICAL_MID, ROUND_ROW_H),
    ROUND_GRID(ROUND_TACTICAL_X, ROUND_TACTICAL_BOTTOM, ROUND_ROW_H),
};

// Transporter has no mirrored frame, so its grids stay where they are
static OpsGrid s_transporter_grids[2] = {
    ROUND_GRID(ROUND_TRANSPORTER_X, ROUND_TRANSPORTER_TOP, ROUND_TRANSPORTER_TOP_ROW_H),
    ROUND_GRID(ROUND_TRANSPORTER_X, ROUND_TRANSPORTER_BOTTOM, ROUND_ROW_H),
};

#define ENGINEERING_ROW(n) (ROUND_ENGINEERING_ROW_0 + (n) * ROUND_ROW_H)

static OpsGrid s_engineering_grid = {
    .cols = 1,
    .rows = 6,
    .col_x = {ROUND_ENGINEERING_COL},
    .col_right = {ROUND_ENGINEERING_COL + ROUND_BAR_W},
    .row_y = {ENGINEERING_ROW(0), ENGINEERING_ROW(1), ENGINEERING_ROW(2), ENGINEERING_ROW(3), ENGINEERING_ROW(4), ENGINEERING_ROW(5)},
    .bottom = ENGINEERING_ROW(6),
};

/**
 * @brief Where a two column grid starts, on the side the rail leaves it. Its columns keep their order
 * rather than flipping, so a panel stays in the column it was set in.
 *
 * @param x Its left edge with the rail on the left.
 * @return Its left edge on the screen.
 */
static int grid_x(int x)
{
    return layout_on_rail(GRect(x, 0, ROUND_GRID_W, 0)).origin.x;
}

/**
 * @brief Where something that sits with a two column grid goes, such as the clock over it.
 *
 * @param box Its place with the rail on the left.
 * @param x The grid's left edge with the rail on the left.
 * @return Its place on the screen.
 */
static GRect with_grid(GRect box, int x)
{
    box.origin.x += grid_x(x) - x;
    return box;
}

void layout_round_place_grid(OpsGrid *grid, int x)
{
    int left = grid_x(x);

    grid->col_x[0] = left;
    grid->col_x[1] = left + ROUND_COL_PITCH;
    grid->col_right[0] = left + ROUND_COL_PITCH - 3;
    grid->col_right[1] = left + ROUND_GRID_W;
}

void layout_round_place_grids(void)
{
    layout_round_place_grid(&s_stardate_grid, ROUND_STARDATE_X);

    for (int area = 0; area < AREAS_MAX; area++)
    {
        layout_round_place_grid(&layout_round_tactical_grids[area], ROUND_TACTICAL_X);
    }

    layout_place_column(&s_engineering_grid, ROUND_ENGINEERING_COL, ROUND_ENGINEERING_COL + ROUND_BAR_W);

    // the middle two rows step out toward whichever side the rim is on
    int step = lcars_rail_right() ? -ROUND_ENGINEERING_STEP : ROUND_ENGINEERING_STEP;

    s_engineering_grid.row_step[2] = step;
    s_engineering_grid.row_step[3] = step;
}

// --- Rail Blocks ---

/**
 * @brief Draws LINK or QUIET on a rail block: black on the frame's own colour while it is on, and grey in
 * an outline while it is off. The outline runs off the edge of the screen, the way the block does.
 *
 * @param ctx The graphics context.
 * @param block The block with the rail on the left.
 * @param word The word.
 * @param on Whether its state is on.
 */
static void draw_state_block(GContext *ctx, GRect block, const char *word, bool on)
{
    if (!on)
    {
        GRect outline = block;

        outline.origin.x -= ROUND_BLOCK_WORD_GAP;
        outline.size.w += ROUND_BLOCK_WORD_GAP;
        graphics_context_set_fill_color(ctx, GColorBlack);
        graphics_fill_rect(ctx, layout_on_rail(block), 0, GCornerNone);
        graphics_context_set_stroke_color(ctx, GColorDarkGray);
        graphics_draw_rect(ctx, layout_on_rail(outline));
    }

    GRect room = GRect(block.origin.x, block.origin.y + ROUND_BLOCK_WORD_DROP, block.size.w - ROUND_BLOCK_WORD_GAP,
                       block.size.h);

    graphics_context_set_text_color(ctx, on ? stardate_ink_over(layout_on_rail(room)) : GColorDarkGray);
    graphics_draw_text(ctx, word, fonts_get(FONT_ANTONIO_12), layout_on_rail(room), GTextOverflowModeFill,
                       lcars_rail_right() ? GTextAlignmentLeft : GTextAlignmentRight, NULL);
}

/** @brief Puts the coordinates on the far rail, set against its inner edge. */
static void place_coordinates(GRect lat, GRect lon)
{
    GTextAlignment align = lcars_rail_right() ? GTextAlignmentRight : GTextAlignmentLeft;

    layout_zones[ZONE_LAT].rect = layout_on_rail(lat);
    layout_zones[ZONE_LAT].align = align;
    layout_zones[ZONE_LON].rect = layout_on_rail(lon);
    layout_zones[ZONE_LON].align = align;
}

// --- The Ring ---

/** @brief An angle in tenths of a degree from three o'clock, as the SDK counts it from twelve. */
static int32_t ring_angle(int tenths)
{
    return DEG_TO_TRIGANGLE(tenths + 900) / 10;
}

/**
 * @brief Paints a piece of the ring as off: black with a grey edge a pixel wide.
 *
 * It fills the piece grey and then black a pixel in from each edge, which keeps the curves as smooth as
 * the frame's. The black under it runs past the rim, so none of the lit piece shows along the edge.
 *
 * @param ctx The graphics context.
 * @param inner How far its inner edge is from the middle of the screen.
 * @param from Where it starts, in tenths of a degree clockwise from three o'clock.
 * @param to Where it ends.
 */
static void draw_ring_off(GContext *ctx, int inner, int from, int to)
{
    GRect screen = GRect(0, 0, PBL_DISPLAY_WIDTH, PBL_DISPLAY_HEIGHT);
    int depth = PBL_DISPLAY_WIDTH / 2 - inner;

    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_radial(ctx, grect_inset(screen, GEdgeInsets(-3)), GOvalScaleModeFitCircle, depth + 4,
                         ring_angle(from - 5), ring_angle(to + 5));
    graphics_context_set_fill_color(ctx, GColorDarkGray);
    graphics_fill_radial(ctx, grect_inset(screen, GEdgeInsets(1)), GOvalScaleModeFitCircle, depth - 1, ring_angle(from),
                         ring_angle(to));

    // a pixel along the ring is about half a degree
    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_radial(ctx, grect_inset(screen, GEdgeInsets(2)), GOvalScaleModeFitCircle, depth - 3,
                         ring_angle(from + 5), ring_angle(to - 5));
}

/**
 * @brief Draws a ring gauge's dark cells over the frame, so the lit ones show the frame's colour.
 *
 * @param ctx The graphics context.
 * @param from Where its bottom cell starts with the gauge on the left, in tenths of a degree.
 * @param span How far round its cells run.
 * @param lit How many are lit, from the bottom.
 * @param right Whether it runs up the right side.
 */
static void draw_ring_cells(GContext *ctx, int from, int span, int lit, bool right)
{
    for (int cell = lit; cell < ROUND_CELLS; cell++)
    {
        int start = from + cell * span / ROUND_CELLS + ROUND_CELL_SEAM;
        int end = from + (cell + 1) * span / ROUND_CELLS - ROUND_CELL_SEAM;

        draw_ring_off(ctx, ROUND_CELL_INNER, right ? 1800 - end : start, right ? 1800 - start : end);
    }
}

/** @brief A place on the ring, moved to the other side of the screen when it is on the right. */
static RingPlace on_side(RingPlace place, bool right)
{
    if (right)
    {
        place.degrees = 180 - place.degrees;
    }

    return place;
}

/**
 * @brief Engineering's chrome: the date in the crown, the core lit by whatever it is set to show, its word
 * and reading, and LINK and QUIET at the foot.
 *
 * LINK stays on the left whichever side the core is on, so the two always read in the same order.
 *
 * @param ctx The graphics context.
 */
static void engineering_chrome(GContext *ctx)
{
    static const RingPlace date_place = {.degrees = 270, .span = 45, .radius = 1186, .size = 13, .smallest = 10};
    static const RingPlace word_place = {.degrees = 227, .span = 13, .radius = 1193, .size = 16, .smallest = 11};
    static const RingPlace reading_place = {.degrees = 133, .span = 13, .radius = 1193, .size = 14, .smallest = 10};
    static const RingPlace link_place = {.degrees = 107, .span = 30, .radius = 1210, .size = 14, .smallest = 14};
    static const RingPlace quiet_place = {.degrees = 73, .span = 30, .radius = 1210, .size = 14, .smallest = 14};

    bool right = lcars_rail_right();
    bool link = system_store_bluetooth();
    bool quiet = quiet_time_is_active();
    PanelGauge gauge;
    char date[24];
    char title[40];

    readout_date(date, sizeof(date));
    snprintf(title, sizeof(title), "STARDATE %s", date);
    ring_words_draw(ctx, RING_WORD_DATE, title, date_place, true);

    panels_gauge(lcars_engineering_core(), true, &gauge);
    draw_ring_cells(ctx, ROUND_ENGINEERING_CELLS_FROM, ROUND_ENGINEERING_CELLS_SPAN,
                    widgets_lit_cells(gauge.pct, ROUND_CELLS), right);
    ring_words_draw(ctx, RING_WORD_LEFT, gauge.word, on_side(word_place, right), true);
    ring_words_draw(ctx, RING_WORD_LEFT_PCT, gauge.text, on_side(reading_place, right), true);

    if (!link)
    {
        draw_ring_off(ctx, ROUND_ENGINEERING_FOOT_INNER, ROUND_ENGINEERING_LINK_FROM, ROUND_ENGINEERING_LINK_TO);
    }

    if (!quiet)
    {
        draw_ring_off(ctx, ROUND_ENGINEERING_FOOT_INNER, ROUND_ENGINEERING_QUIET_FROM, ROUND_ENGINEERING_QUIET_TO);
    }

    ring_words_draw(ctx, RING_WORD_LINK, "LINK", link_place, link);
    ring_words_draw(ctx, RING_WORD_QUIET, "QUIET", quiet_place, quiet);
}

/**
 * @brief Draws one of Transporter's gauges: its cells, its word over them, and its reading under them.
 *
 * @param ctx The graphics context.
 * @param id The OpsId the gauge is set to.
 * @param right Whether it is the right one.
 */
static void draw_transporter_gauge(GContext *ctx, uint8_t id, bool right)
{
    static const RingPlace word_place = {.degrees = 225, .span = 12, .radius = 1200, .size = 15, .smallest = 11};
    static const RingPlace reading_place = {.degrees = 135, .span = 12, .radius = 1200, .size = 13, .smallest = 10};

    PanelGauge gauge;

    panels_gauge(id, true, &gauge);
    draw_ring_cells(ctx, ROUND_TRANSPORTER_CELLS_FROM, ROUND_TRANSPORTER_CELLS_SPAN,
                    widgets_lit_cells(gauge.pct, ROUND_CELLS), right);
    ring_words_draw(ctx, right ? RING_WORD_RIGHT : RING_WORD_LEFT, gauge.word, on_side(word_place, right), true);
    ring_words_draw(ctx, right ? RING_WORD_RIGHT_PCT : RING_WORD_LEFT_PCT, gauge.text, on_side(reading_place, right), true);
}

/**
 * @brief Transporter's chrome: the date as the title on the clock's frame, the nub cut back when there is
 * no AM/PM to hold, a gauge up each side, and LINK and QUIET at the foot.
 *
 * @param ctx The graphics context.
 */
static void transporter_chrome(GContext *ctx)
{
    static const RingPlace link_place = {.degrees = 110, .span = 30, .radius = 1220, .size = 12, .smallest = 12};
    static const RingPlace quiet_place = {.degrees = 70, .span = 30, .radius = 1220, .size = 12, .smallest = 12};

    bool link = system_store_bluetooth();
    bool quiet = quiet_time_is_active();
    char date[24];
    char title[40];
    char meridiem[4];

    // a long date steps down a size, since the bar is shorter than emery's
    readout_date(date, sizeof(date));
    snprintf(title, sizeof(title), "STARDATE %s", date);

    GRect bar = ROUND_TRANSPORTER_DATE;
    GFont font = fonts_get(FONT_ANTONIO_12);
    int width = graphics_text_layout_get_content_size(title, font, GRect(0, 0, 200, 20), GTextOverflowModeFill,
                                                      GTextAlignmentLeft).w;

    widgets_draw_word(ctx, bar, title, width + 6 <= bar.size.w ? font : fonts_get(FONT_ANTONIO_10), true);

    readout_meridiem(meridiem, sizeof(meridiem));

    if (!meridiem[0])
    {
        graphics_context_set_fill_color(ctx, GColorBlack);
        graphics_fill_rect(ctx, ROUND_TRANSPORTER_NUB_OVERHANG, 0, GCornerNone);
    }

    draw_transporter_gauge(ctx, lcars_gauge_left(), false);
    draw_transporter_gauge(ctx, lcars_gauge_right(), true);

    if (!link)
    {
        draw_ring_off(ctx, ROUND_TRANSPORTER_FOOT_INNER, ROUND_TRANSPORTER_LINK_FROM, ROUND_TRANSPORTER_LINK_TO);
    }

    if (!quiet)
    {
        draw_ring_off(ctx, ROUND_TRANSPORTER_FOOT_INNER, ROUND_TRANSPORTER_QUIET_FROM, ROUND_TRANSPORTER_QUIET_TO);
    }

    ring_words_draw(ctx, RING_WORD_LINK, "LINK", link_place, link);
    ring_words_draw(ctx, RING_WORD_QUIET, "QUIET", quiet_place, quiet);
}

// --- Stardate and Tactical ---

/** @brief Stardate's chrome: the battery in the crown, the date's bar, and LINK and QUIET on the rail. */
static void stardate_chrome(GContext *ctx)
{
    widgets_draw_stardate(ctx, with_grid(ROUND_STARDATE_BAR, ROUND_STARDATE_X), lcars_labels_right());
    widgets_draw_battery(ctx, system_store_battery(), ROUND_BATTERY, false);
    draw_state_block(ctx, ROUND_STARDATE_LINK, "LINK", system_store_bluetooth());
    draw_state_block(ctx, ROUND_STARDATE_QUIET, "QUIET", quiet_time_is_active());
}

/** @brief Tactical's chrome: the battery in the crown, and LINK and QUIET on the rail. */
static void tactical_chrome(GContext *ctx)
{
    widgets_draw_battery(ctx, system_store_battery(), ROUND_BATTERY, false);
    draw_state_block(ctx, ROUND_TACTICAL_LINK, "LINK", system_store_bluetooth());
    draw_state_block(ctx, ROUND_TACTICAL_QUIET, "QUIET", quiet_time_is_active());
}

/**
 * @brief Puts a full date under its bar, stepping down for a long format the way emery's does. It sits 6
 * rows nearer its bar than emery's, which keeps it clear of the strip under Stardate's.
 */
static void place_full_date(int x, int y)
{
    static const FontId fonts[4] = {FONT_ANTONIO_36, FONT_ANTONIO_32, FONT_ANTONIO_28, FONT_ANTONIO_24};
    const GRect dates[4] = {
        with_grid(GRect(x + 1, y + 9, 142, 44), x),
        with_grid(GRect(x + 1, y + 12, 142, 43), x),
        with_grid(GRect(x + 1, y + 14, 142, 42), x),
        with_grid(GRect(x + 1, y + 16, 142, 40), x),
    };

    layout_set_date(fonts, dates);
}

/**
 * @brief Stardate's places.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date has its own place.
 */
static void place_stardate(int clock_cell, int date_cell)
{
    layout_set_clock(with_grid(ROUND_STARDATE_TIME, ROUND_STARDATE_X), FONT_ANTONIO_62,
                     with_grid(ROUND_STARDATE_MERIDIEM, ROUND_STARDATE_X));
    place_full_date(ROUND_STARDATE_X, ROUND_STARDATE_BAR_Y);
    place_coordinates(ROUND_STARDATE_LAT, ROUND_STARDATE_LON);
}

void layout_round_place_clock_and_date(int clock_cell, int date_cell)
{
    int x = ROUND_TACTICAL_X;

    // each box sits where emery's does from the first bar of its row
    if (clock_cell >= 0)
    {
        int y = layout_cell_bar_y(clock_cell);

        if (layout_pick(clock_cell) == OPS_CLOCK_COMPACT)
        {
            layout_set_clock(with_grid(GRect(x + 1, y - 3, 142, 36), x), FONT_ANTONIO_32,
                             with_grid(GRect(x + 98, y - 1, 45, 14), x));
        }
        else
        {
            layout_set_clock(with_grid(GRect(x + 1, y - 6, 142, 74), x), FONT_ANTONIO_62,
                             with_grid(GRect(x + 96, y, 45, 14), x));
        }
    }

    if (date_cell >= 0)
    {
        int y = layout_cell_bar_y(date_cell);

        if (layout_pick(date_cell) == OPS_STARDATE_COMPACT)
        {
            // the same three steps down a reading takes. the fourth's place is zero-sized, which skips it
            static const FontId compact_fonts[4] = {FONT_ANTONIO_16, FONT_ANTONIO_14, FONT_ANTONIO_12, FONT_ANTONIO_12};
            const GRect dates[4] = {
                with_grid(GRect(x + 3, y + 11, 140, 18), x),
                with_grid(GRect(x + 3, y + 11 + OPS_DY_FB, 140, 18), x),
                with_grid(GRect(x + 3, y + 11 + OPS_DY_FB2, 140, 18), x),
                GRectZero,
            };

            layout_set_date(compact_fonts, dates);
        }
        else
        {
            place_full_date(x, y);
        }
    }
}

/**
 * @brief Tactical's places: the clock and the date follow the cell each sits in, and the coordinates sit on
 * the far rail.
 *
 * @param clock_cell The cell the clock fills, or -1.
 * @param date_cell The cell the date fills, or -1.
 */
static void place_tactical(int clock_cell, int date_cell)
{
    layout_round_place_clock_and_date(clock_cell, date_cell);
    place_coordinates(ROUND_TACTICAL_LAT, ROUND_TACTICAL_LON);
}

/** @brief Stardate and Tactical's text slots: the clock and the date where they show, the cells, and the coordinates. */
static uint8_t build_framed(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    return layout_build_tactical(out, i, clock, date, true);
}

// --- Engineering and Transporter ---

/**
 * @brief Engineering's places: the hours over the minutes with the AM or PM between them. The minutes take
 * the theme's word colour.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn in the crown.
 */
static void place_engineering(int clock_cell, int date_cell)
{
    layout_zones[ZONE_MERIDIEM].font_id = FONT_ANTONIO_12;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;

    if (layout_clock_is_beats())
    {
        layout_set_clock(layout_on_rail(ROUND_ENGINEERING_BEATS), FONT_ANTONIO_62,
                         layout_on_rail(ROUND_ENGINEERING_BEATS_WORD));
    }
    else
    {
        layout_set_clock(layout_on_rail(ROUND_ENGINEERING_HOURS), FONT_ANTONIO_100,
                         layout_on_rail(ROUND_ENGINEERING_MERIDIEM));
    }

    layout_zones[ZONE_MINUTES].rect = layout_on_rail(ROUND_ENGINEERING_MINUTES);
    layout_zones[ZONE_MINUTES].color = label_color_for_theme(stardate_active_theme());
}

/**
 * @brief Transporter's places: the clock inside its frame, with any AM/PM on the nub on its side.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn on its frame.
 */
static void place_transporter(int clock_cell, int date_cell)
{
    layout_zones[ZONE_MERIDIEM].color = stardate_ink_over(ROUND_TRANSPORTER_MERIDIEM);
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;
    layout_set_clock(ROUND_TRANSPORTER_TIME, FONT_ANTONIO_62, ROUND_TRANSPORTER_MERIDIEM);
}

const LayoutSpec layout_round_stardate = {
    .grids = &s_stardate_grid, .areas = 1, .pick = layout_stardate_pick,
    .chrome = stardate_chrome, .place = place_stardate, .build = build_framed,
};

const LayoutSpec layout_round_tactical = {
    .grids = layout_round_tactical_grids, .areas = AREAS_MAX, .pick = lcars_slot_tactical, .places_clock = true,
    .chrome = tactical_chrome, .place = place_tactical, .build = build_framed,
};

// the digits are in Antonio 80, since the ring leaves the clock less room than emery's rail does
const LayoutSpec layout_round_engineering = {
    .grids = &s_engineering_grid, .areas = 1, .pick = lcars_slot_engineering, .big_font = RESOURCE_ID_FONT_ANTONIO_80,
    .shows_gauge = layout_engineering_shows_gauge, .chrome = engineering_chrome,
    .place = place_engineering, .build = layout_build_stacked,
};

const LayoutSpec layout_round_transporter = {
    .grids = s_transporter_grids, .areas = 2, .pick = lcars_slot_transporter,
    .shows_gauge = layout_transporter_shows_gauge, .chrome = transporter_chrome, .place = place_transporter,
    .build = layout_build_transporter,
};

#endif
