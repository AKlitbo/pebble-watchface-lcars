/**
 * @file layout_round_orbit.c
 * @brief The Orbit layouts, which only a round watch has. The minutes fill a ring of sixty cells and the hours
 * one of twelve inside it, and a block carries each number round to where a hand would point. The middle holds
 * the date over Stardate's four panels, with the link, Quiet Time, and the battery under them.
 *
 * The frame has both rings lit all the way round. The watch covers what is still to come with one black
 * piece and draws the thin line over it, which is far fewer shapes than drawing each cell.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_round_orbit.h"

#ifdef PBL_ROUND

#include <stdlib.h>

#include "draw/fonts.h"
#include "draw/text.h"
#include "draw/ring_words.h"
#include "settings_schema.h"
#include "ui/readouts.h"
#include "theme/theme.h"
#include "widgets/widgets.h"
#include "io/stores/system_store.h"

/// a whole turn in tenths of a degree
#define TURN 3600

/// how far apart the corners of Klingon's 16 sided ring are, and where the first one is
#define FACET 225
#define FACET_FIRST 112

/// the most points a piece of the ring takes: its two ends and every corner between, on both edges
#define PIECE_POINTS 36

/// the numbers the dial reads
typedef struct
{
    char hour[8];    ///< the hour block's number, or nothing under .beats, which has no hours
    char minute[8];  ///< the minute block's
    int hour_at;     ///< where the hour block is, in tenths of a degree
    int minute_at;   ///< where the minute block is
    int hours_lit;   ///< how far round the hours are lit
} OrbitTime;

static OpsGrid s_grid = {
    .cols = 2, .rows = 2, .col_x = {ORBIT_X, ORBIT_X + 74}, .col_right = {ORBIT_X + 71, ORBIT_X + 143},
    .row_y = {ORBIT_ROW, ORBIT_ROW + ORBIT_ROW_H}, .bottom = ORBIT_ROW + 2 * ORBIT_ROW_H,
};

// --- The Rings ---

/**
 * @brief How far out a circle is at an angle, or Klingon's 16 sided one, which is nearer the middle of the screen
 * halfway along a side than at a corner.
 *
 * @param radius How far out it is, or its corners are, in any unit.
 * @param tenths The angle, in tenths of a degree clockwise from 12.
 * @param faceted Whether it is Klingon's.
 * @return The distance, in the same unit.
 */
static int32_t ring_reach(int32_t radius, int tenths, bool faceted)
{
    if (!faceted)
    {
        return radius;
    }

    int from_middle = (tenths + FACET / 2) % FACET - FACET / 2;

    return radius * cos_lookup(DEG_TO_TRIGANGLE(FACET) / 20) / cos_lookup(DEG_TO_TRIGANGLE(abs(from_middle)) / 10);
}

/** @brief A point on one of those, to the nearest pixel. */
static GPoint ring_point(int radius, int tenths, bool faceted)
{
    int32_t angle = DEG_TO_TRIGANGLE(tenths) / 10;
    int32_t reach = ring_reach(radius * 16, tenths, faceted);

    // the screen's middle is between two pixels, so half of one comes off before rounding
    int x = PBL_DISPLAY_WIDTH * 8 - 8 + sin_lookup(angle) * reach / TRIG_MAX_RATIO;
    int y = PBL_DISPLAY_HEIGHT * 8 - 8 - cos_lookup(angle) * reach / TRIG_MAX_RATIO;

    return GPoint((x + 8) / 16, (y + 8) / 16);
}

/**
 * @brief Fills a piece of a ring, with straight sides on Klingon's.
 *
 * @param ctx The graphics context.
 * @param inner Its inner edge, from the middle of the screen.
 * @param outer Its outer edge.
 * @param from Where it starts, in tenths of a degree clockwise from 12.
 * @param to Where it ends, past from.
 * @param colour Its colour.
 * @param faceted Whether its edges are Klingon's.
 */
static void fill_ring(GContext *ctx, int inner, int outer, int from, int to, GColor colour, bool faceted)
{
    graphics_context_set_fill_color(ctx, colour);

    if (!faceted)
    {
        GRect circle = grect_inset(GRect(0, 0, PBL_DISPLAY_WIDTH, PBL_DISPLAY_HEIGHT),
                                   GEdgeInsets(PBL_DISPLAY_WIDTH / 2 - outer));

        graphics_fill_radial(ctx, circle, GOvalScaleModeFitCircle, outer - inner, DEG_TO_TRIGANGLE(from) / 10,
                             DEG_TO_TRIGANGLE(to) / 10);
        return;
    }

    GPoint points[PIECE_POINTS];
    int count = 0;

    // out along the outer edge, and back along the inner one
    points[count++] = ring_point(outer, from, true);

    for (int corner = FACET_FIRST - TURN; corner < to; corner += FACET)
    {
        if (corner > from && count < PIECE_POINTS / 2 - 1)
        {
            points[count++] = ring_point(outer, corner + TURN, true);
        }
    }

    points[count++] = ring_point(outer, to, true);

    int edge = count;

    points[count++] = ring_point(inner, to, true);

    for (int corner = FACET_FIRST + 2 * TURN; corner > from; corner -= FACET)
    {
        if (corner < to && count < 2 * edge - 1)
        {
            points[count++] = ring_point(inner, corner, true);
        }
    }

    points[count++] = ring_point(inner, from, true);

    GPathInfo info = {.num_points = count, .points = points};
    GPath *path = gpath_create(&info);

    // a heap too full to make the path leaves the piece out for this paint
    if (path)
    {
        gpath_draw_filled(ctx, path);
        gpath_destroy(path);
    }
}

/**
 * @brief Covers the minutes still to come with black, and draws their thin line and marks over it.
 *
 * @param ctx The graphics context.
 * @param from Where they start, in tenths of a degree.
 * @param outer How far out the marks reach.
 * @param cover How far out the black goes.
 * @param dim The line's colour.
 * @param faceted Whether the ring is Klingon's.
 */
static void draw_minutes_left(GContext *ctx, int from, int outer, int cover, GColor dim, bool faceted)
{
    // the cover ends a little short of 12, so the first cell keeps its edge
    fill_ring(ctx, ORBIT_MINUTE_INNER - 1, cover, from, TURN - 2, GColorBlack, faceted);

    for (int cell = (from + ORBIT_CELL - 1) / ORBIT_CELL; cell < TURN / ORBIT_CELL; cell++)
    {
        int start = cell * ORBIT_CELL;

        fill_ring(ctx, ORBIT_MINUTE_LINE, ORBIT_MINUTE_LINE + ORBIT_LINE_H, start + ORBIT_MINUTE_SEAM + (cell % 5 == 0 ? 10 : 0),
                  start + ORBIT_CELL - ORBIT_MINUTE_SEAM - (cell % 5 == 4 ? 10 : 0), dim, faceted);

        if (cell % 5 == 0 && cell > 0)
        {
            fill_ring(ctx, ORBIT_MINUTE_INNER, outer, start - ORBIT_MARK, start + ORBIT_MARK, dim, faceted);
        }
    }
}

/** @brief Covers the hours still to come, the same way. */
static void draw_hours_left(GContext *ctx, int from, GColor dim, bool faceted)
{
    fill_ring(ctx, ORBIT_HOUR_INNER - 2, ORBIT_HOUR_OUTER + 1, from, TURN - 2, GColorBlack, faceted);

    for (int start = from; start < TURN; start += ORBIT_HOUR_CELL)
    {
        fill_ring(ctx, ORBIT_HOUR_LINE, ORBIT_HOUR_LINE + ORBIT_LINE_H, start + ORBIT_HOUR_SEAM,
                  start + ORBIT_HOUR_CELL - ORBIT_HOUR_SEAM, dim, faceted);
    }
}

/**
 * @brief Draws a block riding a ring, with its number turned along the ring in black.
 *
 * @param ctx The graphics context.
 * @param word Which number it is.
 * @param text The number.
 * @param inner Its inner edge, from the middle of the screen.
 * @param outer Its outer edge.
 * @param cover How far out the black round it goes, which on the minutes' ring stops short of the border.
 * @param at Where its middle is, in tenths of a degree.
 * @param half How far it reaches either side of that.
 * @param colour Its colour.
 * @param faceted Whether its edges are Klingon's.
 */
static void draw_block(GContext *ctx, RingWord word, const char *text, int inner, int outer, int cover, int at,
                       int half, GColor colour, bool faceted)
{
    // a block past 12 starts below 0, so the whole of it moves on a turn
    int from = at - half + TURN;
    int to = at + half + TURN;

    fill_ring(ctx, inner - ORBIT_BLOCK_EDGE, cover, from - ORBIT_BLOCK_EDGE_TENTHS,
              to + ORBIT_BLOCK_EDGE_TENTHS, GColorBlack, faceted);
    fill_ring(ctx, inner, outer, from, to, colour, faceted);

    // a digit is 86 hundredths of its size tall, so this leaves about 2 pixels of the block over and under it
    int size = (outer - inner - 4) * 100 / 86;
    RingPlace place = {.degrees = (at / 10 + 270) % 360, .span = half / 5 - 2,
                       .radius = ring_reach((inner + outer) * 5, at, faceted), .size = size, .smallest = 10};

    ring_words_draw(ctx, word, text, place, true);
}

/**
 * @brief Reads the clock as the dial needs it.
 *
 * A .beats reading has no hours, so the outer ring fills with the thousand beats of the day, its block carries
 * the beat, and the inner ring stays empty.
 *
 * @param out Where it goes.
 */
static void read_time(OrbitTime *out)
{
    char hours[16];
    char minutes[16];

    layout_hours_text(hours, sizeof(hours));
    layout_minutes_text(minutes, sizeof(minutes));
    *out = (OrbitTime){0};

    if (layout_clock_is_beats())
    {
        snprintf(out->minute, sizeof(out->minute), "%.3s", hours);
        out->minute_at = atoi(hours) * 36 / 100 * 10;
        return;
    }

    int hour = atoi(hours) % 12;
    int minute = atoi(minutes);

    snprintf(out->hour, sizeof(out->hour), "%.2s", hours);
    snprintf(out->minute, sizeof(out->minute), "%.2s", minutes);
    out->minute_at = minute * ORBIT_CELL;

    // half a degree a minute, kept to whole degrees, since that is how finely a number on the ring is placed
    out->hour_at = hour * ORBIT_HOUR_CELL + minute / 2 * 10;
    out->hours_lit = hour * ORBIT_HOUR_CELL;
}

/**
 * @brief Draws the dial over the frame's lit rings.
 *
 * @param ctx The graphics context.
 * @param outer How far out the minute block and the marks reach.
 * @param cover How far out the black over the minutes goes. It takes in the whole of every cell and stops short of
 * the border.
 * @param dim What is still to come's colour.
 * @param hour The hour block's colour.
 * @param minute The minute block's colour.
 * @param faceted Whether the rings are Klingon's.
 */
static void draw_dial(GContext *ctx, int outer, int cover, GColor dim, GColor hour, GColor minute, bool faceted)
{
    OrbitTime time;

    read_time(&time);
    draw_minutes_left(ctx, time.minute_at, outer, cover, dim, faceted);
    draw_hours_left(ctx, time.hours_lit, dim, faceted);

    // Romulan marks the quarters in its mark colour, lit or not, and a block passing over one covers it
    for (int at = TURN / 4; layout_culture() == CULTURE_ROMULAN && at < TURN; at += TURN / 4)
    {
        fill_ring(ctx, ORBIT_MINUTE_INNER, cover, at - ORBIT_MARK, at + ORBIT_MARK, layout_colours().mark, faceted);
    }

    if (time.hour[0])
    {
        draw_block(ctx, RING_WORD_HOUR, time.hour, ORBIT_HOUR_BLOCK_INNER, ORBIT_HOUR_BLOCK_OUTER,
                   ORBIT_HOUR_BLOCK_OUTER + ORBIT_BLOCK_EDGE, time.hour_at, ORBIT_HOUR_BLOCK_HALF, hour, faceted);
    }

    draw_block(ctx, RING_WORD_MINUTE, time.minute, ORBIT_MINUTE_BLOCK_INNER, outer, cover,
               time.minute_at, ORBIT_MINUTE_BLOCK_HALF, minute, faceted);
}

// --- Starfleet ---

/** @brief Draws LINK or QUIET on its pill. The frame has it lit, so one that is off is covered with an outline. */
static void draw_pill(GContext *ctx, GRect pill, const char *word, bool on)
{
    if (!on)
    {
        graphics_context_set_fill_color(ctx, GColorBlack);
        graphics_fill_rect(ctx, pill, 0, GCornerNone);
        graphics_context_set_stroke_color(ctx, GColorDarkGray);
        graphics_draw_round_rect(ctx, pill, pill.size.h / 2);
    }

    text_put(ctx, word, FONT_ANTONIO_10, GRect(pill.origin.x, pill.origin.y + ORBIT_STATE_DROP, pill.size.w, 12),
             GTextAlignmentCenter, on ? GColorBlack : GColorDarkGray);
}

/** @brief Orbit's chrome: the dial, the two pills, and the battery's dark cells over the frame's lit ones. */
static void starfleet_chrome(GContext *ctx)
{
    int lit = widgets_lit_cells(system_store_battery(), ORBIT_BATTERY_CELLS);

    draw_dial(ctx, PBL_DISPLAY_WIDTH / 2, PBL_DISPLAY_WIDTH / 2 + 2, GColorDarkGray, label_color_for_theme(stardate_active_theme()), GColorWhite, false);
    draw_pill(ctx, ORBIT_LINK, "LINK", system_store_bluetooth());
    draw_pill(ctx, ORBIT_QUIET, "QUIET", quiet_time_is_active());
    graphics_context_set_fill_color(ctx, GColorDarkGray);

    for (int cell = lit; cell < ORBIT_BATTERY_CELLS; cell++)
    {
        graphics_fill_rect(ctx, GRect(ORBIT_BATTERY_X + cell * ORBIT_BATTERY_PITCH, ORBIT_BATTERY_Y, ORBIT_BATTERY_CELL_W,
                                      ORBIT_BATTERY_H), 0, GCornerNone);
    }
}

// --- Klingon and Romulan ---

/**
 * @brief Draws the dial and what sits under the panels in a culture's colours.
 *
 * @param ctx The graphics context.
 * @param outer How far out the minute block and the marks reach.
 * @param cover How far out the black over the minutes goes.
 * @param klingon Whether it is Klingon, with straight sided rings and triangles for the battery, rather than
 * Romulan, with slanted tiles.
 */
static void culture_chrome(GContext *ctx, int outer, int cover, bool klingon)
{
    CultureColours colours = layout_colours();
    int lit = widgets_lit_cells(system_store_battery(), ORBIT_BATTERY_CELLS);

    // some themes paint the hour ring in the word colour, so there the hour block takes the minute block's
    // colour to stand out from it. the frame has the ring lit all the way round
    GPoint ring = ring_point((ORBIT_HOUR_INNER + ORBIT_HOUR_OUTER) / 2, ORBIT_HOUR_CELL / 2, klingon);
    bool clash = stardate_frame_colour(ring.x, ring.y) == colours.word.argb;

    draw_dial(ctx, outer, cover, colours.unlit, clash ? colours.clock : colours.word, colours.clock, klingon);
    // Klingon slants the ends that face each other, and Romulan all four, as on their other layouts' feet
    layout_culture_draw_state(ctx, ORBIT_LINK, !klingon, true, ORBIT_STATE_DROP, "LINK", system_store_bluetooth());
    layout_culture_draw_state(ctx, ORBIT_QUIET, true, !klingon, ORBIT_STATE_DROP, "QUIET", quiet_time_is_active());

    for (int cell = 0; cell < ORBIT_BATTERY_CELLS; cell++)
    {
        int x = ORBIT_BATTERY_X + cell * ORBIT_BATTERY_PITCH;

        graphics_context_set_fill_color(ctx, widgets_slat_colour(cell, lit));

        for (int row = 0; row < ORBIT_BATTERY_H; row++)
        {
            // a triangle widens a pixel either side for every two rows, and every other one points down
            int reach = (cell % 2 == 0 ? row : ORBIT_BATTERY_H - 1 - row) / 2;
            GRect run = klingon ? GRect(x + 1 - reach, ORBIT_BATTERY_Y + row, 2 * reach + 1, 1)
                                : GRect(x + (ORBIT_BATTERY_H - row) / 3, ORBIT_BATTERY_Y + row, ORBIT_BATTERY_CELL_W, 1);

            graphics_fill_rect(ctx, run, 0, GCornerNone);
        }
    }
}

/** @brief Klingon Orbit's chrome. */
static void klingon_chrome(GContext *ctx)
{
    // a path's corners land on whole pixels, so the black goes a pixel past the cells to be sure of their edge
    culture_chrome(ctx, 124, 126, true);
}

/**
 * @brief Draws a bracket either side of Romulan Orbit's date, one corner inside another. A date too wide
 * to leave them room inside the hour block's ring goes without.
 *
 * @param ctx The graphics context.
 */
static void draw_date_brackets(GContext *ctx)
{
    char date[24];

    readout_date(date, sizeof(date));

    int half = text_width(date, FONT_ANTONIO_24, ORBIT_DATE_H) / 2;

    if (half > ORBIT_BRACKET_ROOM)
    {
        return;
    }

    CultureColours colours = layout_colours();

    for (int side = -1; side <= 1; side += 2)
    {
        int x = PBL_DISPLAY_WIDTH / 2 + side * (half + 5);

        graphics_context_set_fill_color(ctx, colours.rule);
        graphics_fill_rect(ctx, GRect(side < 0 ? x - 9 : x, ORBIT_BRACKET_Y, 10, 1), 0, GCornerNone);
        graphics_fill_rect(ctx, GRect(x, ORBIT_BRACKET_Y, 1, 12), 0, GCornerNone);
        graphics_context_set_fill_color(ctx, colours.word);
        graphics_fill_rect(ctx, GRect(side < 0 ? x - 6 : x + 3, ORBIT_BRACKET_Y + 3, 4, 1), 0, GCornerNone);
        graphics_fill_rect(ctx, GRect(x + side * 3, ORBIT_BRACKET_Y + 3, 1, 6), 0, GCornerNone);
    }
}

/** @brief Romulan Orbit's chrome. */
static void romulan_chrome(GContext *ctx)
{
    // the border steps in to 123 at its notches
    culture_chrome(ctx, 122, 122, false);
    draw_date_brackets(ctx);
}

// --- The Middle ---

/**
 * @brief Orbit's places: the date over the panels, stepping down for a long format, and any AM or PM over it.
 *
 * @param clock_cell Unused, since the dial is its clock.
 * @param date_cell Unused, since its date has its own place.
 */
static void place(int clock_cell, int date_cell)
{
    static const FontId fonts[4] = {FONT_ANTONIO_24, FONT_ANTONIO_20, FONT_ANTONIO_16, FONT_ANTONIO_14};
    const GRect dates[4] = {ORBIT_DATE(67, ORBIT_DATE_H), ORBIT_DATE(70, 27), ORBIT_DATE(72, 22), ORBIT_DATE(73, 20)};

    layout_set_date(fonts, dates);
    layout_zones[ZONE_MERIDIEM].rect = ORBIT_MERIDIEM;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;

    if (layout_culture() != CULTURE_STARFLEET)
    {
        layout_zones[ZONE_DATE].color = layout_colours().reading;
        layout_zones[ZONE_MERIDIEM].color = layout_colours().clock;
    }
}

/** @brief Orbit's text slots: the date, the AM or PM, and the cells. The dial draws its own numbers. */
static uint8_t build(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_DATE],     .text = readout_date};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MERIDIEM], .text = readout_meridiem};
    return layout_add_cells(out, i);
}

const LayoutSpec layout_round_orbit = {
    .grids = &s_grid, .areas = 1, .pick = lcars_slot_stardate,
    .chrome = starfleet_chrome, .place = place, .build = build,
};

const LayoutSpec layout_round_klingon_orbit = {
    .grids = &s_grid, .areas = 1, .pick = lcars_slot_stardate, .culture = CULTURE_KLINGON,
    .chrome = klingon_chrome, .place = place, .build = build,
};

const LayoutSpec layout_round_romulan_orbit = {
    .grids = &s_grid, .areas = 1, .pick = lcars_slot_stardate, .culture = CULTURE_ROMULAN,
    .chrome = romulan_chrome, .place = place, .build = build,
};

#endif
