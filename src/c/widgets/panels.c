/**
 * @file panels.c
 * @brief The ops panels bigger than one slot, each painted whole under its bar.
 *
 * They are painted here rather than through the engine's text layers. The engine holds a fixed
 * count of those and the face already uses them all, and most of a chart is not text anyway.
 *
 * @ingroup watchface-lcars
 */
#include "widgets/panels.h"

#include "anim/anim.h"

#include "layout.h"
#include "settings_schema.h"
#include "draw/fonts.h"
#include "draw/text.h"
#include "ops/ops.h"
#include "ops/ops_hrv.h"
#include "ops/ops_quotes.h"
#include "ops/ops_text.h"
#include "theme/theme.h"
#include "widgets/widgets.h"
#include "health/goals.h"
#include "health/hr_day.h"
#include "clock/moon.h"
#include "clock/progress.h"
#include "clock/solar.h"
#include "clock/weekday.h"
#include "ui/fonts.h"
#include "ui/icon_cache.h"
#include "ui/weather/icons.h"
#include "ui/readouts.h"
#include "io/stores/health_store.h"
#include "io/stores/time_store.h"
#include "io/stores/weather_store.h"
#include "io/stores/calendar_store.h"
#include "io/stores/music_store.h"
#include "io/stores/system_store.h"
#include "io/stores/phone_store.h"
#include "math/pct.h"
#include "system/settings/settings.h"
#include "system/settings/setting_values.h"
#include "system/units/units.h"
#include "text/text_case.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

#define PANEL_W 142      ///< Both columns, from the left column's bar to a pixel inside the bar's far end, the same inset the charts take on the left
#define PANEL_BAR_GAP 12 ///< From the top of a row's bar to the panel under it
#define TEXT_LIFT 1      ///< A value box starts a pixel above the body, the same line the single readouts use

#define SUN_SEGMENTS 12 ///< The daylight bar's segments
#define SUN_SEG_W 5     ///< One segment's width
#define SUN_BAR_H 9     ///< The daylight bar's height
#define SUN_TEXT_W 36   ///< Room for an HH:MM sun time at Antonio 16

#define PROGRESS_SPAN 96  ///< Room the progress bar's segments and the gaps between them share, which 24 and 12 both divide evenly
#define PROGRESS_BAR_H 9  ///< The progress bar's height, the same as the daylight bar's
#define PROGRESS_RADIUS 3 ///< The bar's rounded ends, for an end segment wide enough to take them

#define HRV_GLYPH UINT32_MAX ///< Stands for the heartbeat line, which is drawn rather than read from a resource

#define TILE_W 5     ///< A Romulan bar's tile, across one row
#define TILE_PITCH 7 ///< From one tile to the next
#define TILE_LEAN 2  ///< How far a tile's top sits right of its foot

#define WEEKDAY_SEG_H 4 ///< A day's segment under its letter on the weekday readout
#ifdef PBL_ROUND
// narrower and nearer their letters on a round watch, so the bottom row's ends clear the ring
#define WEEKDAY_SEG_W 8  ///< A day's segment, seven of them with 1px between
#define WEEKDAY_LEFT 3   ///< Where the first segment starts, in from the bar's left end
#define WEEKDAY_SEG_Y 11 ///< A segment's top, down from the top of its letter's box
#else
#define WEEKDAY_SEG_W 9  ///< A day's segment, seven of them with 1px between filling the 69px bar exactly
#define WEEKDAY_LEFT 0   ///< Where the first segment starts, in from the bar's left end
#define WEEKDAY_SEG_Y 13 ///< A segment's top, down from the top of its letter's box
#endif

#define FORECAST_HOURLY_COLS 6 ///< The hours the hourly forecast across all four shows
#define FORECAST_DAILY_COLS 4  ///< The days the four day forecast across all four shows

#define CHART_HOURS 24 ///< One bar an hour from midnight
#define CHART_PITCH 3  ///< A bar and the gap after it
#define CHART_BAR_W 2  ///< One bar's width
#define WIDE_RIGHT 2   ///< A wide panel's right hand reading or chart stops this far in from the panel's right edge
// on a round watch a full panel keeps further in on both sides, so its last line clears the ring
#ifdef PBL_ROUND
#define CHART_LEFT 7   ///< A full panel's chart starts this far in from the panel's left edge
#define VALUE_RIGHT 5  ///< A full panel's numbers stop this far in from the panel's right edge
#define STATS_X 80     ///< Where a full panel's numbers start, from the panel's left edge, clear of its chart
#define QUOTES_CLEAR 2 ///< The rows a watchlist keeps between its last line and the next bar
#define WIDE_CHART_RIGHT 5 ///< A wide panel's hourly chart stops this far in from the panel's right edge
#else
#define CHART_LEFT 4   ///< A full panel's chart starts this far in from the panel's left edge
#define VALUE_RIGHT 3  ///< A full panel's numbers stop this far in from the panel's right edge
#define STATS_X 78     ///< Where a full panel's numbers start, from the panel's left edge, clear of its chart
#define QUOTES_CLEAR 0 ///< The rows a watchlist keeps between its last line and the next bar
#define WIDE_CHART_RIGHT 2 ///< A wide panel's hourly chart stops this far in from the panel's right edge
#endif

#define MUSIC_ART 48     ///< The album art's square, the size the phone is asked to send it at
#define WHEN_GAP 4       ///< Between when an event is and its title
#define AGENDA_ROWS 3    ///< The events the agenda lists
#define AGENDA_ROW_H 16  ///< One line of the agenda

#define STATS_ROW_H 12 ///< One line of numbers
#define STATS_LABEL_DROP 2 ///< Antonio 10 sits higher in its box than Antonio 12, so its label drops to share the line

// the charts' scales. each top has a floor, so a quiet day keeps a quiet shape rather than being
// stretched to fill the panel the way a busy one does
#define HR_FLOOR 40       ///< Few people's heart rate drops under this, so the bars start here
#define HR_TOP_MIN 100    ///< The heart rate chart's top never sits below this
#define STEPS_TOP_MIN 500 ///< The steps charts' top never sits below this

/**
 * @brief Where a panel's body sits, under its bar.
 *
 * It runs down to the next row's bar under the rows it fills, or to the grid's foot when it fills
 * the last row. A tall panel keeps to its own column, and a wide or full one spans both.
 *
 * @param grid The ops grid.
 * @param slot The slot the panel starts from.
 * @param id The OpsId, for how many rows and columns it fills.
 * @return The body's box.
 */
static GRect body_for(const OpsGrid *grid, int slot, uint8_t id)
{
    OpsShape shape = ops_shape(id);
    int row = ops_cell_row(grid, slot);
    int last = row + (shape == OPS_SHAPE_FULL || shape == OPS_SHAPE_TALL ? 2 : 1);
    int top = grid->row_y[row] + PANEL_BAR_GAP;
    int bottom = last < grid->rows ? grid->row_y[last] : grid->bottom;

    if (shape == OPS_SHAPE_TALL)
    {
        return GRect(ops_cell_x(grid, slot), top, OPS_BAR(0, 0).size.w, bottom - top);
    }

    return GRect(grid->col_x[0], top, PANEL_W, bottom - top);
}

/**
 * @brief The colour a big panel's readings take: white, or the theme's reading colour on the Klingon
 * and Romulan layouts, so they match the readings in their single panels.
 *
 * @return The colour.
 */
static GColor reading_colour(void)
{
    return layout_culture() != CULTURE_STARFLEET ? layout_colours().reading : GColorWhite;
}

/**
 * @brief The colour a panel's small words take: the theme's label colour, or the colour of the panels'
 * names on the Klingon and Romulan layouts, so they stand apart from the readings.
 *
 * @param theme The active theme.
 * @return The colour.
 */
static GColor label_colour(uint8_t theme)
{
    return layout_culture() == CULTURE_STARFLEET ? label_color_for_theme(theme) : layout_colours().word;
}

/**
 * @brief The corner a bar or a block takes. The Klingon and Romulan layouts draw every corner square,
 * since a round end is an LCARS shape.
 *
 * @param radius The LCARS layouts' radius.
 * @return The radius to draw with.
 */
static uint16_t corner(uint16_t radius)
{
    return layout_culture() != CULTURE_STARFLEET ? 0 : radius;
}

/**
 * @brief How many of a bar's triangles or tiles are lit, to the nearest whole one.
 *
 * They are a fixed size, so a bar holds its own number of them rather than one for each segment. The
 * last one waits for a full bar, so a goal never looks met early, and any reading at all lights the first.
 *
 * @param count How many the bar holds.
 * @param segments How many segments the bar's reading counts in.
 * @param lit How far the bar is lit, in hundredths of a segment.
 * @return How many to light.
 */
static int whole_lit(int count, int segments, int lit)
{
    int total = segments * 100;

    if (lit <= 0 || total <= 0)
    {
        return 0;
    }

    if (lit >= total)
    {
        return count;
    }

    int nearest = (count * lit + total / 2) / total;

    return nearest < 1 ? 1 : (nearest >= count ? count - 1 : nearest);
}

/**
 * @brief The Klingon layouts' bar: a strip of triangles pointing up and down in turn, lit from the left
 * as far as the bar is told and dark after that, the same strip as the foot's.
 *
 * The triangles are a fixed size, so a long bar holds more of them than its segments. They light to
 * the nearest whole one, since a part lit triangle would read as a different shape.
 *
 * @param ctx The graphics context.
 * @param x0 The bar's left edge.
 * @param y The bar's top.
 * @param span Room the triangles share.
 * @param segments How many segments the bar's reading counts in.
 * @param lit How far the bar is lit, in hundredths of a segment.
 * @param lit_color The lit part's colour.
 */
static void draw_triangles_in(GContext *ctx, int x0, int y, int span, int segments, int lit, GColor lit_color)
{
    // each triangle is 10 across its base and 9 high, and the next one starts 6 along, so neighbours
    // share a slanted edge with a pixel of black between them
    const int base = 10, step = 6, height = PROGRESS_BAR_H;
    int count = span < base ? 0 : (span - base) / step + 1;
    int lit_count = whole_lit(count, segments, lit);
    int left = x0 + (span - (count - 1) * step - base) / 2;
    GColor unlit = layout_colours().unlit;

    GPoint up_points[] = {{0, height - 1}, {base / 2, 0}, {base - 1, height - 1}};
    GPoint down_points[] = {{0, 0}, {base - 1, 0}, {base / 2, height - 1}};
    GPathInfo up_info = {.num_points = 3, .points = up_points};
    GPathInfo down_info = {.num_points = 3, .points = down_points};
    GPath *up = gpath_create(&up_info);
    GPath *down = gpath_create(&down_info);

    for (int i = 0; i < count; i++)
    {
        GPath *path = i % 2 == 0 ? up : down;

        gpath_move_to(path, GPoint(left + i * step, y));
        graphics_context_set_fill_color(ctx, i < lit_count ? lit_color : unlit);
        gpath_draw_filled(ctx, path);
    }

    gpath_destroy(up);
    gpath_destroy(down);
}

/**
 * @brief The Romulan layouts' bar: a row of slanted tiles, lit from the left as far as the bar is told
 * and dark after that, the way the foot's tiles lean.
 *
 * They light to the nearest whole one, the same as Klingon's triangles.
 *
 * @param ctx The graphics context.
 * @param x0 The bar's left edge.
 * @param y The bar's top.
 * @param span Room the tiles share.
 * @param segments How many segments the bar's reading counts in.
 * @param lit How far the bar is lit, in hundredths of a segment.
 * @param lit_color The lit part's colour.
 */
static void draw_tiles_in(GContext *ctx, int x0, int y, int span, int segments, int lit, GColor lit_color)
{
    const int wide = TILE_W + TILE_LEAN;
    int count = span < wide ? 0 : (span - wide) / TILE_PITCH + 1;
    int lit_count = whole_lit(count, segments, lit);
    int left = x0 + (span - (count - 1) * TILE_PITCH - wide) / 2;
    GColor unlit = layout_colours().unlit;

    for (int i = 0; i < count; i++)
    {
        graphics_context_set_fill_color(ctx, i < lit_count ? lit_color : unlit);

        for (int row = 0; row < PROGRESS_BAR_H; row++)
        {
            // the top rows sit furthest right, and each third of the height steps back a pixel
            int shift = (PROGRESS_BAR_H - 1 - row) * (TILE_LEAN + 1) / PROGRESS_BAR_H;

            graphics_fill_rect(ctx, GRect(left + i * TILE_PITCH + shift, y + row, TILE_W, 1), 0, GCornerNone);
        }
    }
}

/**
 * @brief The colour a lit segment takes. The LCARS layouts take the theme's, and the Klingon and Romulan
 * layouts their culture's, which is the gauges' colour on a culture's own theme.
 *
 * @param theme The active theme.
 * @return The lit colour.
 */
static GColor segment_lit(uint8_t theme)
{
    return layout_culture() == CULTURE_STARFLEET ? segment_lit_for_theme(theme) : layout_colours().segment;
}

/**
 * @brief The colour a lit daylight segment takes after dark. The LCARS layouts take the theme's, and the
 * Klingon and Romulan layouts their culture's, which is the rules' colour on a culture's own theme.
 *
 * @param theme The active theme.
 * @return The lit colour.
 */
static GColor night_lit(uint8_t theme)
{
    return layout_culture() == CULTURE_STARFLEET ? night_lit_for_theme(theme) : layout_colours().night;
}

/**
 * @brief The colour a chart's past hours take. The LCARS layouts take the theme's, and the Klingon and
 * Romulan layouts their culture's, which is the gauges' colour on a culture's own theme.
 *
 * @param theme The active theme.
 * @return The past hours' colour.
 */
static GColor past_hours(uint8_t theme)
{
    return layout_culture() == CULTURE_STARFLEET ? past_hours_for_theme(theme) : layout_colours().past;
}

/** @brief How wide a line of text draws in a font. */
static int line_width(const char *text, FontId font)
{
    // the box is tall enough for the biggest font a panel draws, and for a long title to wrap in
    return text_width(text, font, 40);
}

/**
 * @brief The first of a list of fonts, biggest first, that a reading fits at.
 *
 * @param text The reading.
 * @param width The room it has.
 * @param sizes The fonts to try, biggest first.
 * @param count How many there are.
 * @return The font to draw it in, the last one when none fits.
 */
static FontId fit_from(const char *text, int width, const FontId *sizes, int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        if (line_width(text, sizes[i]) <= width)
        {
            return sizes[i];
        }
    }

    return sizes[count - 1];
}

/**
 * @brief The biggest of Antonio 16, 14, and 12 a reading fits at.
 *
 * @param text The reading.
 * @param width The room it has.
 * @return The font to draw it in.
 */
static FontId fit_font(const char *text, int width)
{
    static const FontId sizes[] = {FONT_ANTONIO_16, FONT_ANTONIO_14, FONT_ANTONIO_12};

    return fit_from(text, width, sizes, ARRAY_LENGTH(sizes));
}

/**
 * @brief Draw a row of hourly bars growing up from a line.
 *
 * Hours from now on get a one pixel stub on the line, so the chart still reads as the whole day. An
 * hour with no reading gets the same stub, and the hour now is drawn in the clock's colour.
 *
 * @param ctx The graphics context.
 * @param left The first bar's left edge.
 * @param base The line the bars stand on.
 * @param tall The tallest a bar may be.
 * @param heights Each hour's height, or -1 for an hour with no reading.
 * @param now The hour now, 0 to 23.
 * @param bar The past hours' colour.
 */
static void draw_hours(GContext *ctx, int left, int base, int tall, const int heights[CHART_HOURS], int now,
                       GColor bar)
{
    GColor now_color = layout_culture() == CULTURE_STARFLEET ? GColorWhite : layout_colours().clock;

    for (int hour = 0; hour < CHART_HOURS; hour++)
    {
        int x = left + hour * CHART_PITCH;
        int h = hour <= now ? heights[hour] : -1;

        if (h < 0)
        {
            graphics_context_set_fill_color(ctx, GColorDarkGray);
            graphics_fill_rect(ctx, GRect(x, base - 1, CHART_BAR_W, 1), 0, GCornerNone);
            continue;
        }

        if (h > tall)
        {
            h = tall;
        }

        // a wake burst grows each column up from the baseline in a wave from the left
        h = h * anim_chart_grow(hour, CHART_HOURS) / 1000;

        // a reading too small to see still gets a pixel, so it is not mistaken for a gap
        if (h < 1)
        {
            h = 1;
        }

        graphics_context_set_fill_color(ctx, hour == now ? now_color : bar);
        graphics_fill_rect(ctx, GRect(x, base - h, CHART_BAR_W, h), 0, GCornerNone);
    }
}

/**
 * @brief One line of a full panel's numbers: the word on the left, the number on the right.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param row Which line, from the top.
 * @param label The word.
 * @param value The number as text.
 * @param label_color The word's colour.
 */
static void stat_row(GContext *ctx, GRect body, int row, const char *label, const char *value, GColor label_color)
{
    int x = body.origin.x + STATS_X;
    int y = body.origin.y - TEXT_LIFT + row * STATS_ROW_H;
    int w = body.size.w - STATS_X;

    text_put(ctx, label, FONT_ANTONIO_10, GRect(x, y + STATS_LABEL_DROP, w, 14), GTextAlignmentLeft, label_color);
    // Antonio 12 rather than 14, since four lines of the bigger size touch at this spacing
    text_put(ctx, value, FONT_ANTONIO_12, GRect(x, y + 1, w - VALUE_RIGHT, 16), GTextAlignmentRight, reading_colour());
}

/** @brief Write a number, or two dashes for no reading. */
static void write_number(char *out, size_t n, int value)
{
    if (value < 0)
    {
        snprintf(out, n, "--");
        return;
    }

    snprintf(out, n, "%d", value);
}

/** @brief The hour now, 0 to 23. */
static int hour_now(void)
{
    return time_store_tm()->tm_hour;
}

// --- the daylight bar ---

/**
 * @brief How many of a daylight bar's segments are lit, and in which colour.
 *
 * By day the bar fills with how far through the daylight it is, in the bar's body colour. By night
 * it fills in the bar's end colour with how far through the night it is, so it counts towards the
 * next sunrise. With no sun times yet it stays empty.
 *
 * @param theme The active theme.
 * @param segments How many segments the bar has.
 * @param lit_color Receives the lit segments' colour.
 * @return How many whole segments are lit.
 */
static int daylight_lit(uint8_t theme, int segments, GColor *lit_color)
{
    int now = hour_now() * 60 + time_store_tm()->tm_min;
    int day = solar_day_progress(weather_store_sunrise(), weather_store_sunset(), now);
    int night = solar_night_progress(weather_store_sunrise(), weather_store_sunset(), now);
    int pct = day >= 0 ? day : night;

    *lit_color = day >= 0 ? segment_lit(theme) : night_lit(theme);
    return pct < 0 ? 0 : widgets_lit_cells(pct, segments);
}

/** @brief Sunrise on the left, sunset on the right, and the daylight bar between them. */
static void draw_daylight(GContext *ctx, GRect body, uint8_t theme)
{
    char rise[8];
    char set[8];

    ops_text_sunrise(rise, sizeof(rise));
    ops_text_sunset(set, sizeof(set));

    int text_y = body.origin.y - TEXT_LIFT;
    text_put(ctx, rise, FONT_ANTONIO_16, GRect(body.origin.x + 3, text_y, SUN_TEXT_W, 18), GTextAlignmentLeft,
             reading_colour());
    text_put(ctx, set, FONT_ANTONIO_16, GRect(body.origin.x + body.size.w - WIDE_RIGHT - SUN_TEXT_W, text_y, SUN_TEXT_W, 18),
             GTextAlignmentRight, reading_colour());

    GColor lit_color;
    // a wake burst fills the bar from empty out to its reading
    int lit = daylight_lit(theme, SUN_SEGMENTS, &lit_color) * anim_bars_fill() / 1000;

    // the bar is centred in the room between the two times as drawn, not in the body, so it keeps an
    // even gap either side whichever of the two is the wider
    int bar_w = SUN_SEGMENTS * (SUN_SEG_W + 1) - 1;
    int rise_w = text_width(rise, FONT_ANTONIO_16, 20);
    int set_w = text_width(set, FONT_ANTONIO_16, 20);
    int rise_right = body.origin.x + 3 + rise_w;
    int set_left = body.origin.x + body.size.w - WIDE_RIGHT - set_w;
    // the measured widths take in each glyph's side spacing, which leaves more empty room after the
    // sunrise than before the sunset, so the bar sits a pixel right of the measured middle
    int x0 = rise_right + (set_left - rise_right - bar_w) / 2 + 1;
    int y = body.origin.y + 4;

    if (layout_culture() == CULTURE_KLINGON)
    {
        draw_triangles_in(ctx, x0, y, bar_w, SUN_SEGMENTS, lit * 100, lit_color);
        return;
    }

    if (layout_culture() == CULTURE_ROMULAN)
    {
        draw_tiles_in(ctx, x0, y, bar_w, SUN_SEGMENTS, lit * 100, lit_color);
        return;
    }

    for (int i = 0; i < SUN_SEGMENTS; i++)
    {
        GCornerMask corners = i == 0 ? GCornersLeft : (i == SUN_SEGMENTS - 1 ? GCornersRight : GCornerNone);

        graphics_context_set_fill_color(ctx, i < lit ? lit_color : GColorDarkGray);
        graphics_fill_rect(ctx, GRect(x0 + i * (SUN_SEG_W + 1), y, SUN_SEG_W, SUN_BAR_H), corner(3), corners);
    }
}

// --- the progress bars ---

/**
 * @brief A segmented bar lit as far as it is told.
 *
 * A segment that is only part way lit lights that part of its width, the way the bar would read
 * with no gaps in it.
 *
 * @param ctx The graphics context.
 * @param x0 The bar's left edge.
 * @param y The bar's top.
 * @param span Room the segments and the gaps between them share.
 * @param segments How many segments.
 * @param lit How far the bar is lit, in hundredths of a segment, so 250 lights two and a half.
 * @param lit_color The lit part's colour.
 */
static void draw_segments_in(GContext *ctx, int x0, int y, int span, int segments, int lit, GColor lit_color)
{
    // a wake burst fills the bar from empty out to its reading
    lit = lit * anim_bars_fill() / 1000;

    if (layout_culture() == CULTURE_KLINGON)
    {
        draw_triangles_in(ctx, x0, y, span, segments, lit, lit_color);
        return;
    }

    if (layout_culture() == CULTURE_ROMULAN)
    {
        draw_tiles_in(ctx, x0, y, span, segments, lit, lit_color);
        return;
    }

    for (int i = 0; i < segments; i++)
    {
        // the edges are spread over the span, so a count that does not divide it evenly, like the
        // week's seven, gets segments a pixel apart in width rather than a bar that falls short
        int left = x0 + i * span / segments;
        int width = x0 + (i + 1) * span / segments - 1 - left;
        int share = lit - i * 100;

        if (share < 0)
        {
            share = 0;
        }

        if (share > 100)
        {
            share = 100;
        }

        int lit_w = width * share / 100;

        // a three pixel wide end segment on the day bar only has room for a one pixel round. the goal
        // bar's five pixel segments take the full round, the way the daylight bar's do
        int radius = corner(width >= SUN_SEG_W ? PROGRESS_RADIUS : 1);
        GCornerMask corners = i == 0 ? GCornersLeft : (i == segments - 1 ? GCornersRight : GCornerNone);

        graphics_context_set_fill_color(ctx, GColorDarkGray);
        graphics_fill_rect(ctx, GRect(left, y, width, PROGRESS_BAR_H), radius, corners);

        if (lit_w <= 0)
        {
            continue;
        }

        // a part lit segment keeps only the round on its left, and only once it is wide enough to
        // hold it. its right edge sits partway along, where a round would read as the bar's end
        GCornerMask lit_corners = corners;
        if (lit_w < width)
        {
            lit_corners = lit_w >= radius * 2 ? (corners & GCornersLeft) : GCornerNone;
        }

        graphics_context_set_fill_color(ctx, lit_color);
        graphics_fill_rect(ctx, GRect(left, y, lit_w, PROGRESS_BAR_H), radius, lit_corners);
    }
}

/**
 * @brief A segmented bar lit as far as it is told, in the theme's lit colour.
 *
 * @param ctx The graphics context.
 * @param x0 The bar's left edge.
 * @param y The bar's top.
 * @param span Room the segments and the gaps between them share.
 * @param theme The active theme.
 * @param segments How many segments.
 * @param lit How far the bar is lit, in hundredths of a segment.
 */
static void draw_segments(GContext *ctx, int x0, int y, int span, uint8_t theme, int segments, int lit)
{
    draw_segments_in(ctx, x0, y, span, segments, lit, segment_lit(theme));
}

/**
 * @brief A reading on the left, and a segmented bar to its right lit as far as it is told.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param text The reading on the left.
 * @param segments How many segments.
 * @param lit How far the bar is lit, in hundredths of a segment, so 250 lights two and a half.
 */
static void draw_segment_bar(GContext *ctx, GRect body, uint8_t theme, const char *text, int segments, int lit)
{
    int x0 = body.origin.x + body.size.w - WIDE_RIGHT - (PROGRESS_SPAN - 1);
    int text_w = x0 - body.origin.x - 3 - 4;
    text_put(ctx, text, fit_font(text, text_w), GRect(body.origin.x + 3, body.origin.y - TEXT_LIFT, text_w, 18),
             GTextAlignmentLeft, reading_colour());

    draw_segments(ctx, x0, body.origin.y + 4, PROGRESS_SPAN, theme, segments, lit);
}

// each run of progress panels follows OpsPeriod, so a panel's place in its run is its period
_Static_assert(OPS_WIDE_DAY_PROGRESS - OPS_WIDE_HOUR_PROGRESS == OPS_PERIOD_DAY &&
                   OPS_WIDE_WEEK_PROGRESS - OPS_WIDE_HOUR_PROGRESS == OPS_PERIOD_WEEK &&
                   OPS_WIDE_YEAR_PROGRESS - OPS_WIDE_HOUR_PROGRESS == OPS_PERIOD_YEAR,
               "the wide progress panels have to follow OpsPeriod");
_Static_assert(OPS_TALL_DAY_PROGRESS - OPS_TALL_HOUR_PROGRESS == OPS_PERIOD_DAY &&
                   OPS_TALL_WEEK_PROGRESS - OPS_TALL_HOUR_PROGRESS == OPS_PERIOD_WEEK &&
                   OPS_TALL_YEAR_PROGRESS - OPS_TALL_HOUR_PROGRESS == OPS_PERIOD_YEAR,
               "the tall progress panels have to follow OpsPeriod");

/**
 * @brief The percent on the left, and a segmented bar with a segment for each of the period's own
 * units.
 *
 * The bar lights as far as the percent beside it, so the two always agree. That puts a segment edge
 * a little off the real month boundary on the year bar, since the months are not all one length,
 * but a day there is about a quarter of a pixel.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param period Which period.
 */
static void draw_progress(GContext *ctx, GRect body, uint8_t theme, OpsPeriod period)
{
    // each bar takes its period's own units: five minutes, an hour, a day, and a month
    static const uint8_t units[] = {12, 24, 7, 12};
    int segments = units[period];
    int pct = ops_progress_pct(period);

    char text[8];
    snprintf(text, sizeof(text), "%d%%", pct);
    draw_segment_bar(ctx, body, theme, text, segments, pct * segments);
}

// --- the uv bar and the beat bar ---

#define UV_SEGMENTS 11    ///< The UV bar's segments, one for each step of the scale up to 11+
#define BEATS_SEGMENTS 10 ///< The beat bar's segments, a hundred beats each

/**
 * @brief How many steps of the UV scale the index reaches. No reading yet lights nothing, and anything past
 * the scale fills it.
 *
 * @return The steps, 0 to UV_SEGMENTS.
 */
static int uv_steps(void)
{
    int uv = weather_store_uv();

    return uv < 0 ? 0 : (uv > UV_SEGMENTS ? UV_SEGMENTS : uv);
}

/**
 * @brief The UV index and its risk on the left, and a bar with a segment for each step up to 11+.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_uv(GContext *ctx, GRect body, uint8_t theme)
{
    char text[16];
    ops_text_uv(text, sizeof(text));

    draw_segment_bar(ctx, body, theme, text, UV_SEGMENTS, uv_steps() * 100);
}

/**
 * @brief The Swatch beat on the left, and a bar of the beat day, a segment for each hundred beats.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_beats(GContext *ctx, GRect body, uint8_t theme)
{
    char text[8];
    ops_text_beats(text, sizeof(text));

    // a thousand beats over ten segments is a hundred a segment, so the beat is the hundredths lit
    draw_segment_bar(ctx, body, theme, text, BEATS_SEGMENTS, units_swatch_beats());
}

// --- the noted bars: the daily goals, the moon, and the next alarm ---

#define NOTE_SEGMENTS 10 ///< A noted bar's segments when its reading has no units of its own, ten percent each
#define NOTE_SPAN 60     ///< Room a noted bar's segments and gaps share, five pixels a segment like the daylight bar's, which leaves the note room beside the reading
#define NOTE_GAP 3       ///< Between the reading and the note after it
#define NOTE_DROP 3      ///< Antonio 12 sits higher in its box than Antonio 16, so the note drops to share the reading's line

/**
 * @brief A reading, a smaller note after it, and a bar lit as far as it is told.
 *
 * The note is written smaller and in the label colour, so the reading stays the biggest thing on the
 * row. The reading gets the room the note leaves, and steps down a size if that runs short.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param text The reading.
 * @param note The note after it, or "" to leave it off.
 * @param segments How many segments.
 * @param lit How far the bar is lit, in hundredths of a segment.
 */
static void draw_noted_bar(GContext *ctx, GRect body, uint8_t theme, const char *text, const char *note, int segments,
                           int lit)
{
    int x0 = body.origin.x + body.size.w - WIDE_RIGHT - (NOTE_SPAN - 1);
    int text_x = body.origin.x + 3;
    int text_y = body.origin.y - TEXT_LIFT;
    int room = x0 - 4 - text_x;
    int note_w = note[0] != '\0' ? line_width(note, FONT_ANTONIO_12) : 0;

    int text_w = note_w > 0 ? room - note_w - NOTE_GAP : room;
    FontId font = fit_font(text, text_w);
    text_put(ctx, text, font, GRect(text_x, text_y, text_w, 18), GTextAlignmentLeft, reading_colour());

    if (note_w > 0)
    {
        // the note follows the reading as drawn, so a short reading keeps the two together
        int drawn_w = line_width(text, font);
        int note_x = text_x + (drawn_w < text_w ? drawn_w : text_w) + NOTE_GAP;
        text_put(ctx, note, FONT_ANTONIO_12, GRect(note_x, text_y + NOTE_DROP, note_w + 2, 16), GTextAlignmentLeft,
                 label_colour(theme));
    }

    draw_segments(ctx, x0, body.origin.y + 4, NOTE_SPAN, theme, segments, lit);
}

/**
 * @brief Today's reading, the goal after it, and a bar lit as far towards the goal as it has come.
 *
 * A met goal fills the bar and stops there. No reading yet writes two dashes and lights nothing.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param text The reading, already written the way the panel shows it.
 * @param value The reading in the goal's own unit, below zero for none.
 * @param goal_text The goal, already written, or "" to leave it off.
 * @param goal The goal in the reading's unit.
 */
static void draw_goal(GContext *ctx, GRect body, uint8_t theme, const char *text, int value, const char *goal_text,
                      int goal)
{
    char of[20] = "";
    if (goal_text[0] != '\0')
    {
        snprintf(of, sizeof(of), "/%s", goal_text);
    }

    draw_noted_bar(ctx, body, theme, text, of, NOTE_SEGMENTS, pct_of(value, goal) * NOTE_SEGMENTS);
}

/** @brief A daily goal's reading and the wearer's goal, written the way the goal panels show them. */
typedef struct
{
    char text[16];      ///< Today's reading
    char goal_text[16]; ///< The goal, or "" when there is none
    int  value;         ///< Today's reading in the goal's unit, below zero for none
    int  goal;          ///< The goal in the reading's unit
} GoalReading;

/**
 * @brief The reading and goal a goal panel stands for, wide or tall.
 *
 * Each goal is written in its reading's unit, so distance follows the Distance Unit, sleep reads in
 * hours, and active time in minutes.
 *
 * @param id The OpsId, one of the goal panels.
 * @param out Receives the reading and the goal.
 * @return False for a pick that is not a goal panel.
 */
static bool goal_reading(uint8_t id, GoalReading *out)
{
    switch (id)
    {
        case OPS_WIDE_STEP_GOAL:
        case OPS_TALL_STEP_GOAL:
            out->value = health_store_steps();
            out->goal = goals_steps(settings_u8(SETTING_GOAL_STEPS));
            write_number(out->text, sizeof(out->text), out->value);
            snprintf(out->goal_text, sizeof(out->goal_text), "%d", out->goal);
            break;
        case OPS_WIDE_DISTANCE_GOAL:
        case OPS_TALL_DISTANCE_GOAL:
        {
            bool miles = settings_u8(SETTING_DISTANCE_UNIT) == DISTANCE_UNIT_MILES;

            // the distance reads 0 rather than -1 with no reading, so the step count tells the two
            // apart, the way the steps readout does
            out->value = health_store_steps() < 0 ? -1 : health_store_distance_m();
            out->goal = goals_distance_m(settings_u8(SETTING_GOAL_DISTANCE));
            if (out->value < 0)
            {
                snprintf(out->text, sizeof(out->text), "--");
            }
            else
            {
                // the goal carries the unit for both, the way the active minutes' does. with the unit
                // on each, a 25.3 KM walk beside a 20.0 KM goal has no room left at any size
                units_format_distance_value(out->text, sizeof(out->text), out->value, miles);
            }

            units_format_distance(out->goal_text, sizeof(out->goal_text), out->goal, miles);
            break;
        }
        case OPS_WIDE_CALORIE_GOAL:
        case OPS_TALL_CALORIE_GOAL:
            out->value = health_store_calories();
            out->goal = goals_calories(settings_u8(SETTING_GOAL_CALORIES));
            ops_text_calories(out->text, sizeof(out->text));
            snprintf(out->goal_text, sizeof(out->goal_text), "%d", out->goal);
            break;
        case OPS_WIDE_ACTIVE_GOAL:
        case OPS_TALL_ACTIVE_GOAL:
            out->value = health_store_active_min();
            out->goal = goals_active_min(settings_u8(SETTING_GOAL_ACTIVE));
            ops_text_active(out->text, sizeof(out->text));
            // the reading is a bare count, so the goal carries the unit for both
            snprintf(out->goal_text, sizeof(out->goal_text), "%d MIN", out->goal);
            break;
        case OPS_WIDE_SLEEP_GOAL:
        case OPS_TALL_SLEEP_GOAL:
            out->value = health_store_sleep_min();
            out->goal = goals_sleep_min(settings_u8(SETTING_GOAL_SLEEP));
            ops_text_sleep(out->text, sizeof(out->text));
            // the settings page only offers whole hours
            snprintf(out->goal_text, sizeof(out->goal_text), "%dH", out->goal / 60);
            break;
        default:
            return false;
    }

    if (out->goal <= 0)
    {
        out->goal_text[0] = '\0';
    }

    return true;
}

/**
 * @brief The goal bar a pick stands for, with its reading and the wearer's goal.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param id The OpsId, one of the goal bars.
 */
static void draw_goal_for(GContext *ctx, GRect body, uint8_t theme, uint8_t id)
{
    GoalReading reading;
    if (!goal_reading(id, &reading))
    {
        return;
    }

    draw_goal(ctx, body, theme, reading.text, reading.value, reading.goal_text, reading.goal);
}

// --- the days of the week ---

/**
 * @brief Draw the mark under a day's letter: a short bar, a triangle on the Klingon layouts, every other
 * one pointing down, or a slanted tile on the Romulan ones.
 *
 * @param ctx The graphics context.
 * @param left The mark's left edge.
 * @param y Its top.
 * @param place The day's place in the week, from 1.
 * @param color Its colour.
 */
static void draw_weekday_mark(GContext *ctx, int left, int y, int place, GColor color)
{
    Culture culture = layout_culture();

    graphics_context_set_fill_color(ctx, color);

    if (culture == CULTURE_STARFLEET)
    {
        graphics_fill_rect(ctx, GRect(left, y, WEEKDAY_SEG_W, WEEKDAY_SEG_H), 1, GCornersAll);
        return;
    }

    // drawn a row at a time, since a path this small loses its shape
    static const int8_t shift[WEEKDAY_SEG_H] = {2, 1, 1, 0};

    for (int row = 0; row < WEEKDAY_SEG_H; row++)
    {
        int reach = place % 2 == 1 ? row : WEEKDAY_SEG_H - 1 - row;
        GRect run = culture == CULTURE_KLINGON ? GRect(left + WEEKDAY_SEG_W / 2 - reach, y + row, 2 * reach + 1, 1)
                                               : GRect(left + shift[row], y + row, WEEKDAY_SEG_W - 2, 1);

        graphics_fill_rect(ctx, run, 0, GCornerNone);
    }
}

/**
 * @brief The week's seven days in one slot, each a letter over a mark, with today lit.
 *
 * The days run from the same Monday the week's progress counts from.
 *
 * @param ctx The graphics context.
 * @param grid The ops grid.
 * @param slot The cell it sits in.
 * @param theme The active theme.
 */
static void draw_weekdays(GContext *ctx, const OpsGrid *grid, int slot, uint8_t theme)
{
    int x = ops_cell_x(grid, slot);
    GRect box = OPS_VALUE_WIDE(x, grid->row_y[ops_cell_row(grid, slot)], ops_cell_right(grid, slot), 0);
    int start = ops_week_start();
    int today = progress_week_day(time_store_tm()->tm_wday, start);
    Culture culture = layout_culture();
    CultureColours colours = layout_colours();
    // Klingon's today matches the triangle at the end of the panel's header
    GColor lit = culture == CULTURE_KLINGON ? colours.mark : segment_lit(theme);
    GColor unlit = culture == CULTURE_STARFLEET ? GColorDarkGray : colours.unlit;
    // most themes read in their label colour on a Klingon or Romulan layout, so today's letter takes the
    // clock's colour there to stand out from the rest
    GColor label = label_colour(theme);
    GColor today_letter = culture == CULTURE_STARFLEET ? GColorWhite : colours.clock;

    for (int wday = 0; wday < 7; wday++)
    {
        // the framework numbers each weekday by its place in the week, so the letters follow the
        // week start without this working the order out again
        int place = progress_week_day(wday, start);
        // the segments run from the bar's left end to its right end, each letter centred over its own
        int left = x + WEEKDAY_LEFT + (place - 1) * (WEEKDAY_SEG_W + 1);
        bool is_today = place == today;

        char letter[2] = {weekday_short(wday)[0], '\0'};
        text_put(ctx, letter, FONT_ANTONIO_10, GRect(left, box.origin.y, WEEKDAY_SEG_W, 12), GTextAlignmentCenter,
                 is_today ? today_letter : label);

        draw_weekday_mark(ctx, left, box.origin.y + WEEKDAY_SEG_Y, place, is_today ? lit : unlit);
    }
}

// --- the forecasts ---

/** @brief A forecast temperature as a bare number, or two dashes for a column with none. */
static void write_forecast_temp(char *out, size_t n, int temp)
{
    if (temp == WEATHER_NO_TEMP)
    {
        snprintf(out, n, "--");
        return;
    }

    snprintf(out, n, "%d", temp);
}

/** @brief A forecast column's sky glyph, by day or after dark from the bit the phone set on its code. */
static uint32_t forecast_glyph(uint8_t code)
{
    return ops_wx_icon_for((WxCond)(code & ~WX_FORECAST_NIGHT_BIT), (code & WX_FORECAST_NIGHT_BIT) != 0);
}

/**
 * @brief What one forecast column shows: when it is, its sky, and its temperature.
 *
 * The temperature is a bare number, like the high and low readout, since a unit letter would not
 * fit beside the glyph across a row.
 */
typedef struct
{
    char     when[4];   ///< The hour as two digits, or the weekday as two letters
    uint32_t glyph;     ///< The sky glyph
    char     temp[12];  ///< The temperature, or the high and low as "18/9"
} ForecastCol;

/**
 * @brief The hourly forecast's columns, from the hour now.
 *
 * @param cols Receives up to max of them.
 * @param max How many to take.
 * @return How many it took, 0 with no forecast yet.
 */
static int hourly_cols(ForecastCol *cols, int max)
{
    const WeatherHourly *strip = weather_store_forecast_hourly();
    int count = strip->count < max ? strip->count : max;

    for (int i = 0; i < count; i++)
    {
        int hour = (strip->base_hour + i * strip->step_hours) % 24;

        snprintf(cols[i].when, sizeof(cols[i].when), "%02d", hour);
        cols[i].glyph = forecast_glyph(strip->col[i].code);
        write_forecast_temp(cols[i].temp, sizeof(cols[i].temp), strip->col[i].temp);
    }

    return count;
}

/**
 * @brief The daily forecast's columns, from today.
 *
 * @param cols Receives up to max of them.
 * @param max How many to take.
 * @return How many it took, 0 with no forecast yet.
 */
static int daily_cols(ForecastCol *cols, int max)
{
    const WeatherDaily *strip = weather_store_forecast_daily();
    int count = strip->count < max ? strip->count : max;

    for (int i = 0; i < count; i++)
    {
        const WeatherDayCol *day = &strip->col[i];

        snprintf(cols[i].when, sizeof(cols[i].when), "%s", weekday_short((strip->base_weekday + i) % 7));
        cols[i].glyph = forecast_glyph(day->code);
        write_forecast_temp(cols[i].temp, sizeof(cols[i].temp), day->temp_max);

        // each day shows its high over its low as one reading, such as 18/9
        char min[6];
        write_forecast_temp(min, sizeof(min), day->temp_min);

        size_t used = strlen(cols[i].temp);
        snprintf(cols[i].temp + used, sizeof(cols[i].temp) - used, "/%s", min);
    }

    return count;
}

/** @brief The words a forecast panel shows before the first forecast lands. */
static void no_forecast(GContext *ctx, GRect body, FontId font, GColor label)
{
    text_put(ctx, "NO FORECAST", font, GRect(body.origin.x + 3, body.origin.y - TEXT_LIFT + 1, body.size.w - 3, 18),
             GTextAlignmentLeft, label);
}

/**
 * @brief A forecast across all four: a column each, with when it is over its glyph over its temperature.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param cols The columns.
 * @param count How many there are.
 * @param slots How many columns the panel is split into, so a short forecast keeps its spacing.
 * @param temp_font The temperature's font, smaller for a high and a low.
 */
static void draw_forecast_full(GContext *ctx, GRect body, uint8_t theme, const ForecastCol *cols, int count, int slots,
                               FontId temp_font)
{
    GColor label = label_colour(theme);

    if (count == 0)
    {
        no_forecast(ctx, body, FONT_ANTONIO_14, label);
        return;
    }

    // the three lines sit 2px down the body, so the column reads centred between its bar and the foot
    int top = body.origin.y + 2;

    for (int i = 0; i < count; i++)
    {
        int x = body.origin.x + i * body.size.w / slots;
        int col_w = body.origin.x + (i + 1) * body.size.w / slots - x;

        text_put(ctx, cols[i].when, FONT_ANTONIO_12, GRect(x, top - TEXT_LIFT, col_w, 14), GTextAlignmentCenter, label);
        widgets_draw_glyph(ctx, cols[i].glyph, GRect(x, top + 15, col_w, 14));
        text_put(ctx, cols[i].temp, temp_font, GRect(x, top + 30, col_w, 18), GTextAlignmentCenter, reading_colour());
    }
}

// --- steps by the hour ---

/**
 * @brief Each hour's steps as bar heights, scaled so the busiest hour fills the room.
 *
 * @param heights Receives each hour's height.
 * @param tall The tallest a bar may be.
 * @param peak Receives the busiest hour's steps, or -1 with no hours yet.
 * @return How many hours hold a reading.
 */
static int step_heights(int heights[CHART_HOURS], int tall, int *peak)
{
    const uint16_t *hourly = health_store_step_hourly();
    int hours = hourly ? health_store_step_hours() : 0;
    int top = STEPS_TOP_MIN;

    *peak = -1;

    for (int hour = 0; hour < hours && hour < CHART_HOURS; hour++)
    {
        if (hourly[hour] > *peak)
        {
            *peak = hourly[hour];
        }
    }

    if (*peak > top)
    {
        top = *peak;
    }

    for (int hour = 0; hour < CHART_HOURS; hour++)
    {
        heights[hour] = hour < hours ? hourly[hour] * tall / top : -1;
    }

    return hours;
}

/** @brief The steps or distance beside the step glyph, with a small bar a hour to its right. */
static void draw_steps_wide(GContext *ctx, GRect body, uint8_t theme)
{
    widgets_draw_glyph(ctx, RESOURCE_ID_ICON_FEET, GRect(body.origin.x + 3, body.origin.y + 1, 14, 14));

    char steps[16];
    readout_steps(steps, sizeof(steps));

    int text_x = body.origin.x + 20;
    int chart_w = CHART_HOURS * CHART_PITCH;
    int text_w = body.size.w - chart_w - 20 - WIDE_CHART_RIGHT;
    text_put(ctx, steps, fit_font(steps, text_w), GRect(text_x, body.origin.y - TEXT_LIFT, text_w, 18),
             GTextAlignmentLeft, reading_colour());

    int tall = body.size.h - 4;
    int heights[CHART_HOURS];
    int peak;
    int hours = step_heights(heights, tall, &peak);

    draw_hours(ctx, body.origin.x + body.size.w - WIDE_CHART_RIGHT - chart_w, body.origin.y + 1 + tall, tall, heights, hours - 1,
               past_hours(theme));
}

/** @brief Today's steps by the hour, with the total, the busiest hour, this hour, and the active minutes. */
static void draw_steps_full(GContext *ctx, GRect body, uint8_t theme)
{
    int base = body.origin.y + body.size.h - 3;
    int tall = base - body.origin.y - 2;
    int heights[CHART_HOURS];
    int peak;
    int hours = step_heights(heights, tall, &peak);

    draw_hours(ctx, body.origin.x + CHART_LEFT, base, tall, heights, hours - 1, past_hours(theme));

    const uint16_t *hourly = health_store_step_hourly();
    GColor label = label_colour(theme);
    char text[12];

    write_number(text, sizeof(text), health_store_steps());
    stat_row(ctx, body, 0, "TOTAL", text, label);

    write_number(text, sizeof(text), peak);
    stat_row(ctx, body, 1, "PEAK", text, label);

    write_number(text, sizeof(text), hours > 0 ? hourly[hours - 1] : -1);
    stat_row(ctx, body, 2, "THIS HR", text, label);

    ops_text_active(text, sizeof(text));
    stat_row(ctx, body, 3, "ACTIVE", text, label);
}

// --- heart rate by the hour ---

/**
 * @brief Each hour's average heart rate as bar heights, scaled from HR_FLOOR up to the day's high.
 *
 * @param heights Receives each hour's height, or -1 for an hour with no reading.
 * @param tall The tallest a bar may be.
 * @param low Receives the day's lowest reading, or -1 with none yet.
 * @param avg Receives the day's average, or -1 with none yet.
 * @param high Receives the day's highest reading, or -1 with none yet.
 */
static void heart_heights(int heights[CHART_HOURS], int tall, int *low, int *avg, int *high)
{
    const HrDay *day = health_store_hr_day();

    *low = -1;
    *avg = -1;
    *high = -1;

    if (day)
    {
        hr_day_stats(day, low, avg, high);
    }

    int top = *high > HR_TOP_MIN ? *high : HR_TOP_MIN;

    for (int hour = 0; hour < CHART_HOURS; hour++)
    {
        int bpm = day ? hr_day_hour_avg(day, hour) : -1;

        heights[hour] = bpm < 0 ? -1 : (bpm > HR_FLOOR ? bpm - HR_FLOOR : 0) * tall / (top - HR_FLOOR);
    }
}

/** @brief The heart rate now beside the heart glyph, with a small bar an hour to its right. */
static void draw_heart_wide(GContext *ctx, GRect body, uint8_t theme)
{
    // the heart sits a pixel lower than the step glyph, since its point leaves it looking high
    widgets_draw_glyph(ctx, RESOURCE_ID_ICON_HEART, GRect(body.origin.x + 3, body.origin.y + 2, 14, 14));

    char hr[8];
    readout_hr(hr, sizeof(hr));

    int chart_w = CHART_HOURS * CHART_PITCH;
    int text_w = body.size.w - chart_w - 20 - WIDE_CHART_RIGHT;
    text_put(ctx, hr, FONT_ANTONIO_16, GRect(body.origin.x + 20, body.origin.y - TEXT_LIFT + 1, text_w, 18),
             GTextAlignmentLeft, reading_colour());

    int tall = body.size.h - 4;
    int heights[CHART_HOURS];
    int low;
    int avg;
    int high;
    heart_heights(heights, tall, &low, &avg, &high);

    draw_hours(ctx, body.origin.x + body.size.w - WIDE_CHART_RIGHT - chart_w, body.origin.y + 1 + tall, tall, heights, hour_now(),
               past_hours(theme));
}

/** @brief Today's heart rate by the hour, with the day's high, average, and low, and the reading now. */
static void draw_heart_full(GContext *ctx, GRect body, uint8_t theme)
{
    int base = body.origin.y + body.size.h - 3;
    int tall = base - body.origin.y - 2;
    int heights[CHART_HOURS];
    int low;
    int avg;
    int high;
    heart_heights(heights, tall, &low, &avg, &high);

    draw_hours(ctx, body.origin.x + CHART_LEFT, base, tall, heights, hour_now(), past_hours(theme));

    GColor label = label_colour(theme);
    char text[8];

    write_number(text, sizeof(text), high);
    stat_row(ctx, body, 0, "HIGH", text, label);

    write_number(text, sizeof(text), avg);
    stat_row(ctx, body, 1, "AVG", text, label);

    write_number(text, sizeof(text), low);
    stat_row(ctx, body, 2, "LOW", text, label);

    readout_hr(text, sizeof(text));
    stat_row(ctx, body, 3, "NOW", text, label);
}

// --- now playing ---

/**
 * @brief Copies a title in capitals, the only letters the LCARS fonts carry.
 *
 * The phone already folds a title to plain ASCII, so capitals are all that is left to do.
 */
static void shout(char *out, size_t n, const char *in)
{
    snprintf(out, n, "%s", in ? in : "");
    text_to_upper(out);
}

/**
 * @brief Draws a play triangle, or two pause bars, in a box h pixels tall.
 *
 * @param ctx The graphics context.
 * @param at The box's top left.
 * @param h Its height.
 * @param color The mark's colour.
 * @param playing True for the triangle.
 */
static void draw_play_mark(GContext *ctx, GPoint at, int h, GColor color, bool playing)
{
    graphics_context_set_stroke_color(ctx, color);
    graphics_context_set_fill_color(ctx, color);

    if (playing)
    {
        // columns that lose a pixel top and bottom toward the tip
        for (int column = 0; column <= h / 2; column++)
        {
            graphics_draw_line(ctx, GPoint(at.x + column, at.y + column), GPoint(at.x + column, at.y + h - 1 - column));
        }
        return;
    }

    graphics_fill_rect(ctx, GRect(at.x, at.y, 2, h), 0, GCornerNone);
    graphics_fill_rect(ctx, GRect(at.x + 4, at.y, 2, h), 0, GCornerNone);
}

/**
 * @brief The word a music panel shows in place of a track, or NULL when there is a track.
 *
 * Nothing on the phone feeding the panel is said apart from nothing playing, so the wearer knows
 * which one to fix. That is no music plugin serving this face, or the Music permission not allowed.
 */
static const char *music_gap(void)
{
    if (music_store_no_plugin())
    {
        return "NO SOURCE";
    }

    return music_store_has_track() ? NULL : "NO AUDIO";
}

/** @brief A play or pause mark and the song's title, across a row. */
static void draw_music_wide(GContext *ctx, GRect body, uint8_t theme)
{
    GColor label = label_colour(theme);
    int text_y = body.origin.y - TEXT_LIFT + 3;
    const char *gap = music_gap();

    if (gap)
    {
        text_put(ctx, gap, FONT_ANTONIO_16, GRect(body.origin.x + 3, text_y, body.size.w - 3, 18), GTextAlignmentLeft,
                 label);
        return;
    }

    // the mark is the height of the title's capitals and sits level with them
    draw_play_mark(ctx, GPoint(body.origin.x + 4, body.origin.y + 4), 10, label, music_store_playing());

    char title[48];
    shout(title, sizeof(title), music_store_title());

    int text_x = body.origin.x + 16;
    int text_w = body.size.w - 16 - WIDE_RIGHT;
    text_put(ctx, title, fit_font(title, text_w), GRect(text_x, text_y, text_w, 18), GTextAlignmentLeft,
             reading_colour());
}

/**
 * @brief The album art in its square, or a plain grey square with none.
 *
 * The phone sends the art at the size this face asked for, and a plugin can send it smaller, so it
 * is centred rather than stretched.
 */
static void draw_art(GContext *ctx, GRect square)
{
    const GBitmap *art = music_store_artwork();

    if (!art)
    {
        graphics_context_set_fill_color(ctx, GColorDarkGray);
        graphics_fill_rect(ctx, square, corner(3), GCornersAll);
        return;
    }

    GSize size = gbitmap_get_bounds(art).size;
    GRect frame = GRect(square.origin.x + (square.size.w - size.w) / 2, square.origin.y + (square.size.h - size.h) / 2,
                        size.w, size.h);

    // colours the phone left out of the palette are see-through
    graphics_context_set_compositing_mode(ctx, GCompOpSet);
    graphics_draw_bitmap_in_rect(ctx, art, frame);
}

/** @brief The album art, the title over two lines, and the artist beside a play or pause mark. */
static void draw_music_full(GContext *ctx, GRect body, uint8_t theme)
{
    GColor label = label_colour(theme);

    // a row clear of the bar, or right under it in a body only as tall as the art
    int art_y = body.origin.y + (body.size.h > MUSIC_ART ? 1 : 0);

    draw_art(ctx, GRect(body.origin.x + CHART_LEFT, art_y, MUSIC_ART, MUSIC_ART));

    int text_x = body.origin.x + CHART_LEFT + MUSIC_ART + 6;
    int text_w = body.origin.x + body.size.w - VALUE_RIGHT - text_x;
    const char *gap = music_gap();

    // with no track the word sits level with the middle of the empty square. Antonio 14's capitals
    // sit about 8px down their box, so the box starts that far above the middle
    if (gap)
    {
        int art_mid = art_y + MUSIC_ART / 2;
        text_put(ctx, gap, FONT_ANTONIO_14, GRect(text_x, art_mid - 8, text_w, 18), GTextAlignmentLeft, label);
        return;
    }

    char text[48];
    shout(text, sizeof(text), music_store_title());
    text_put(ctx, text, FONT_ANTONIO_14, GRect(text_x, body.origin.y - TEXT_LIFT + 1, text_w, 34), GTextAlignmentLeft,
             reading_colour());

    draw_play_mark(ctx, GPoint(text_x, body.origin.y + 37), 9, label, music_store_playing());

    shout(text, sizeof(text), music_store_artist());
    text_put(ctx, text, FONT_ANTONIO_12, GRect(text_x + 9, body.origin.y + 34, text_w - 9, 16), GTextAlignmentLeft,
             label);
}

// --- the calendar ---

/** @brief Whether two moments fall on the same local day. */
static bool same_day(time_t a, time_t b)
{
    struct tm first = *localtime(&a);
    struct tm second = *localtime(&b);

    return first.tm_year == second.tm_year && first.tm_yday == second.tm_yday;
}

/**
 * @brief When an event is, the way the agenda writes it.
 *
 * NOW while it is on, the start time for one later today, and TODAY for an all-day one today. One on
 * a later day gets its weekday as two letters, and its start time beside it unless it runs all day,
 * so a meeting tomorrow still says when. Times are 24-hour like the face's other readouts.
 */
static void event_when(const CalendarEvent *event, time_t now, char *out, size_t n)
{
    if (!event->all_day && event->start <= now)
    {
        snprintf(out, n, "NOW");
        return;
    }

    if (same_day(event->start, now))
    {
        if (event->all_day)
        {
            snprintf(out, n, "TODAY");
            return;
        }

        strftime(out, n, "%H:%M", localtime(&event->start));
        return;
    }

    // the day goes in as two letters, MO to SU, which leaves the title more room and still never
    // repeats inside the week the phone sends
    struct tm start = *localtime(&event->start);
    char day[4];
    strftime(day, sizeof(day), "%a", &start);
    day[2] = 0;
    text_to_upper(day);

    if (event->all_day)
    {
        snprintf(out, n, "%s", day);
        return;
    }

    snprintf(out, n, "%s %02d:%02d", day, start.tm_hour, start.tm_min);
}

/**
 * @brief The events still to come or still on, in the order the phone sent them.
 *
 * @param events Receives up to max of them.
 * @param max How many to take.
 * @param now The clock.
 * @return How many it took.
 */
static int upcoming(const CalendarEvent **events, int max, time_t now)
{
    const CalendarStrip *strip = calendar_store_strip();
    int count = 0;

    for (uint8_t index = 0; index < strip->count && count < max; index++)
    {
        const CalendarEvent *event = &strip->event[index];

        if (event->end > now)
        {
            events[count++] = event;
        }
    }

    return count;
}

/** @brief The next event across a row: when it is, then its title. */
static void draw_event_wide(GContext *ctx, GRect body, uint8_t theme)
{
    GColor label = label_colour(theme);
    int text_y = body.origin.y - TEXT_LIFT;
    time_t now = time(NULL);
    const CalendarEvent *next[1];

    if (upcoming(next, 1, now) == 0)
    {
        text_put(ctx, "NO EVENTS", FONT_ANTONIO_16, GRect(body.origin.x + 3, text_y, body.size.w - 3, 18),
                 GTextAlignmentLeft, label);
        return;
    }

    char when[12];
    event_when(next[0], now, when, sizeof(when));
    int when_w = line_width(when, FONT_ANTONIO_16);
    text_put(ctx, when, FONT_ANTONIO_16, GRect(body.origin.x + 3, text_y, when_w + 2, 18), GTextAlignmentLeft, label);

    char title[48];
    shout(title, sizeof(title), next[0]->title);

    int text_x = body.origin.x + 3 + when_w + WHEN_GAP;
    int text_w = body.size.w - (text_x - body.origin.x) - WIDE_RIGHT;
    text_put(ctx, title, fit_font(title, text_w), GRect(text_x, text_y, text_w, 18), GTextAlignmentLeft, reading_colour());
}

/** @brief The next few events, a line each: when it is, then its title. */
static void draw_agenda_full(GContext *ctx, GRect body, uint8_t theme)
{
    GColor label = label_colour(theme);
    time_t now = time(NULL);
    const CalendarEvent *events[AGENDA_ROWS];
    int count = upcoming(events, AGENDA_ROWS, now);

    if (count == 0)
    {
        text_put(ctx, "NO EVENTS", FONT_ANTONIO_14, GRect(body.origin.x + CHART_LEFT, body.origin.y - TEXT_LIFT + 1,
                                                          body.size.w - CHART_LEFT, 18), GTextAlignmentLeft, label);
        return;
    }

    // the titles line up after the widest when, so a row with a weekday and a time pushes them all
    char when[AGENDA_ROWS][12];
    int when_w = 0;

    for (int row = 0; row < count; row++)
    {
        event_when(events[row], now, when[row], sizeof(when[row]));

        int width = line_width(when[row], FONT_ANTONIO_14);
        if (width > when_w)
        {
            when_w = width;
        }
    }

    int when_x = body.origin.x + CHART_LEFT;
    int title_x = when_x + when_w + WHEN_GAP;
    int title_w = body.origin.x + body.size.w - VALUE_RIGHT - title_x;

    for (int row = 0; row < count; row++)
    {
        int y = body.origin.y - TEXT_LIFT + 1 + row * AGENDA_ROW_H;
        char text[48];

        text_put(ctx, when[row], FONT_ANTONIO_14, GRect(when_x, y, when_w + 2, 18), GTextAlignmentLeft, label);

        shout(text, sizeof(text), events[row]->title);
        text_put(ctx, text, FONT_ANTONIO_14, GRect(title_x, y, title_w, 18), GTextAlignmentLeft, reading_colour());
    }
}

// --- the moon, the next alarm, and the next sunrise or sunset ---

/**
 * @brief A glyph and a reading on the left, and a second reading set against the right edge.
 *
 * The right reading keeps Antonio 16, and the left one steps down a size when it would run into it.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param glyph The glyph's resource.
 * @param left The reading beside the glyph.
 * @param right The reading against the right edge, in the theme's label colour.
 */
static void draw_pair(GContext *ctx, GRect body, uint8_t theme, uint32_t glyph, const char *left, const char *right)
{
    int right_w = line_width(right, FONT_ANTONIO_16);
    int right_x = body.origin.x + body.size.w - WIDE_RIGHT - right_w;
    int text_x = OPS_TEXT_X(body.origin.x);
    int left_w = right_x - 4 - text_x;

    widgets_draw_glyph(ctx, glyph, GRect(body.origin.x + OPS_GLYPH_W, body.origin.y + 2, 14, 14));
    text_put(ctx, left, fit_font(left, left_w), GRect(text_x, body.origin.y - TEXT_LIFT, left_w, 18),
             GTextAlignmentLeft, reading_colour());
    text_put(ctx, right, FONT_ANTONIO_16, GRect(right_x, body.origin.y - TEXT_LIFT, right_w + 2, 18),
             GTextAlignmentLeft, label_colour(theme));
}

#define ALARM_SEGMENTS 12 ///< The alarm bar's segments, two hours each across the day before it rings

/**
 * @brief How much of the moon is lit, and how far a bar of it is lit, for the moon's bar and block.
 *
 * @param text Receives the percent, such as "74%".
 * @param n Its size.
 * @param segments How many segments the bar has.
 * @return How far the bar is lit, in hundredths of a segment.
 */
static int moon_lit(char *text, size_t n, int segments)
{
    int pct = moon_illumination_pct(time(NULL));

    snprintf(text, n, "%d%%", pct);
    return pct * segments;
}

/**
 * @brief When the next alarm rings, and how far a bar that fills over the day before it is lit, for
 * the alarm's bar and block.
 *
 * An alarm more than a day off lights nothing, and so does no alarm at all.
 *
 * @param text Receives the time, or two dashes with no alarm set.
 * @param n Its size.
 * @param segments How many segments the bar has.
 * @return How far the bar is lit, in hundredths of a segment.
 */
static int alarm_lit(char *text, size_t n, int segments)
{
    ops_text_next_alarm(text, n);

    int minutes = ops_alarm_minutes();
    return minutes < 0 || minutes > 1440 ? 0 : (1440 - minutes) * segments * 100 / 1440;
}

/**
 * @brief How much of the moon is lit, how long until the next full or new moon, and a bar of the
 * same.
 *
 * The countdown is cut short, as FULL 4D, since FULL IN 4 DAYS leaves the percent no room beside the
 * bar. The row leaves the glyph off the way the goal bars do, since its room is what the two need and
 * the bar's word already says LUNAR.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_moon(GContext *ctx, GRect body, uint8_t theme)
{
    char text[8];
    char next[16];

    int lit = moon_lit(text, sizeof(text), NOTE_SEGMENTS);
    ops_text_moon_countdown_short(next, sizeof(next));
    draw_noted_bar(ctx, body, theme, text, next, NOTE_SEGMENTS, lit);
}

/**
 * @brief The next alarm's time, how long until it rings, and a bar that fills over the day before it.
 *
 * The countdown drops its IN, as 4H 15M, so it fits beside the time and the bar.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_alarm(GContext *ctx, GRect body, uint8_t theme)
{
    char when[12];
    char left[16];

    int lit = alarm_lit(when, sizeof(when), ALARM_SEGMENTS);
    ops_text_alarm_left(left, sizeof(left));
    draw_noted_bar(ctx, body, theme, when, left, ALARM_SEGMENTS, lit);
}

/**
 * @brief The countdown to the next sunrise or sunset beside its glyph, and the time it comes at.
 *
 * The bar's word says which of the two it is, so the row only needs how long and when.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_sun_next(GContext *ctx, GRect body, uint8_t theme)
{
    char until[16];
    char at[8];

    ops_text_sun_next(until, sizeof(until));
    ops_text_sun_next_at(at, sizeof(at));
    draw_pair(ctx, body, theme, ops_sun_next_icon(), until, at);
}

// --- the tall panels ---

/**
 * @brief The Sensors Block: the condition glyph over the thermometer, with the condition and a bigger
 * temperature beside them.
 *
 * Everything is placed from the column's bar, so it sits the same in either column.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 */
static void draw_sensors(GContext *ctx, GRect body)
{
    int x = body.origin.x;
    int y = body.origin.y - PANEL_BAR_GAP;

    // partly-cloudy's sun reaches the very top of its box. every other glyph
    // sits a couple of pixels in so that one alone would touch the bar overhead
    // any glyph sitting too high gets pushed down to the shared minimum
    // the check goes off its measured margin rather than its name
    uint32_t wx = wx_resource_for(weather_store_cond());
    GRect wx_at = SENSORS_WX_ICON(x, y);
    int wx_top = icon_margins(wx).n;
    if (wx_top < WX_MIN_TOP)
    {
        wx_at.origin.y += WX_MIN_TOP - wx_top;
    }

    widgets_draw_glyph(ctx, wx, wx_at);
    widgets_draw_glyph(ctx, RESOURCE_ID_ICON_THERMOMETER, SENSORS_THERMO(x, y));

    char text[16];
    graphics_context_set_text_color(ctx, reading_colour());

    // word wrap, the way a text layer draws, so the two readings land where the face has always drawn them
    readout_weather_cond(text, sizeof(text));
    graphics_draw_text(ctx, text, fonts_get(FONT_ANTONIO_16), SENSORS_COND(x, y), GTextOverflowModeWordWrap,
                       GTextAlignmentLeft, NULL);

    readout_weather_temp(text, sizeof(text));
    graphics_draw_text(ctx, text, fonts_get(FONT_ANTONIO_20), SENSORS_TEMP(x, y), GTextOverflowModeWordWrap,
                       GTextAlignmentLeft, NULL);
}

#define TALL_PAD 3        ///< A tall panel keeps its readings this far in from either end of its bar, the single readouts' gap
#define TALL_BIG_FOOT 21  ///< Where the big reading's capitals end, down from the top of the body
#define TALL_SUB_FOOT 33  ///< Where the line under the big reading ends
#ifdef PBL_ROUND
#define TALL_BAR_Y 35     ///< The bar's top, down from the top of the body, high enough that its ends clear the ring
#else
#define TALL_BAR_Y 38     ///< The bar's top, down from the top of the body
#endif
#define TALL_GLYPH 14     ///< The glyph beside a reading
#define TALL_SEGMENTS 10  ///< The bar's segments when its reading has no units of its own
#define TALL_TOP_FOOT 16  ///< Where a first line of Antonio 16 ends, for a panel that stacks smaller lines
#ifdef PBL_ROUND
// the chart is as wide as its bar, so on a round watch it stands higher to keep its ends off the ring
#define TALL_CHART_BASE 38 ///< The line the hourly bars stand on, down from the top of the body
#define TALL_CHART_H 19   ///< The tallest an hourly bar may be
#define TALL_CHART_LEFT 0 ///< Where the first bar starts, from the panel's left edge
#else
#define TALL_CHART_BASE 47 ///< The line the hourly bars stand on, down from the top of the body
#define TALL_CHART_H 27   ///< The tallest an hourly bar may be
#define TALL_CHART_LEFT -1 ///< Where the first bar starts, from the panel's left edge
#endif

/**
 * @brief How far down its box a font's capitals end.
 *
 * Text sits at the top of its box, so readings in different sizes only share a line when each box
 * is lifted by its own font's amount.
 *
 * @param font The font.
 * @return The rows from the top of the box to the foot of the capitals.
 */
static int cap_foot(FontId font)
{
    switch (font)
    {
        case FONT_ANTONIO_28:
            return 27;
        case FONT_ANTONIO_24:
            return 23;
        case FONT_ANTONIO_20:
            return 19;
        case FONT_ANTONIO_16:
            return 15;
        case FONT_ANTONIO_14:
            return 13;
        case FONT_ANTONIO_12:
            return 11;
        default:
            return 9;
    }
}

/**
 * @brief Drops characters from the end of some text until it fits.
 *
 * @param text The text, cut in place.
 * @param font The font it is drawn in.
 * @param width The room it has.
 */
static void cut_to(char *text, FontId font, int width)
{
    size_t length = strlen(text);

    while (length > 0 && line_width(text, font) > width)
    {
        text[--length] = '\0';
    }
}

/** @brief Draw a line of text with the foot of its capitals on a line, so mixed sizes share it. */
static void put_on_line(GContext *ctx, const char *text, FontId font, GRect span, int foot, GTextAlignment align,
                        GColor color)
{
    text_put(ctx, text, font, GRect(span.origin.x, foot - cap_foot(font), span.size.w, 32), align, color);
}

/**
 * @brief The biggest of Antonio 28, 24, 20, 16, and 14 a big reading fits at.
 *
 * @param text The reading.
 * @param width The room it has.
 * @param most The biggest font it may take, so a panel with a chart under it can keep it smaller.
 * @return The font to draw it in.
 */
static FontId fit_big(const char *text, int width, FontId most)
{
    static const FontId sizes[] = {FONT_ANTONIO_28, FONT_ANTONIO_24, FONT_ANTONIO_20, FONT_ANTONIO_16, FONT_ANTONIO_14};
    int first = 0;

    while (first < (int)ARRAY_LENGTH(sizes) - 1 && sizes[first] != most)
    {
        first++;
    }

    return fit_from(text, width, sizes + first, ARRAY_LENGTH(sizes) - first);
}

/** @brief A tall panel's text room, from its left pad to the same pad short of its right end. */
static GRect tall_span(GRect body)
{
    return GRect(body.origin.x + TALL_PAD, body.origin.y, body.size.w - TALL_PAD * 2, body.size.h);
}

/**
 * @brief A big reading on a line, centred in the panel with its glyph when it has one.
 *
 * The glyph and the reading are centred together as one, so a panel with a glyph and one without
 * share the same middle. A reading stepped down to a smaller font rises to the middle of the room the
 * biggest font would fill, rather than sitting on its foot with a gap above it.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param glyph The glyph's resource, 0 for none.
 * @param text The reading.
 * @param foot Where its capitals end.
 * @param most The biggest font it may take.
 * @param color The reading's colour.
 */
static void tall_big(GContext *ctx, GRect body, uint32_t glyph, const char *text, int foot, FontId most, GColor color)
{
    GRect span = tall_span(body);
    int glyph_room = glyph ? TALL_GLYPH + OPS_TEXT_GAP : 0;
    int room = span.size.w - glyph_room;

    FontId font = fit_big(text, room, most);
    int drawn = line_width(text, font);
    if (drawn > room)
    {
        drawn = room;
    }

    int left = span.origin.x + (room - drawn) / 2;
    foot -= (cap_foot(most) - cap_foot(font)) / 2;

    if (glyph)
    {
        // the glyph sits level with the middle of a capital the size of Antonio 20's
        GRect box = GRect(left, foot - 8 - TALL_GLYPH / 2, TALL_GLYPH, TALL_GLYPH);

        if (glyph == HRV_GLYPH)
        {
            ops_hrv_glyph(ctx, box, color);
        }
        else
        {
            widgets_draw_glyph(ctx, glyph, box);
        }

        left += glyph_room;
    }

    put_on_line(ctx, text, font, GRect(left, 0, drawn + 1, 0), foot, GTextAlignmentLeft, color);
}

/**
 * @brief A line of the theme's label colour, centred under the big reading, stepped down to Antonio 10
 * when it runs long.
 */
static void tall_note(GContext *ctx, GRect body, uint8_t theme, const char *text, int foot)
{
    static const FontId sizes[] = {FONT_ANTONIO_12, FONT_ANTONIO_10};
    GRect span = tall_span(body);

    put_on_line(ctx, text, fit_from(text, span.size.w, sizes, ARRAY_LENGTH(sizes)), span, foot, GTextAlignmentCenter,
                label_colour(theme));
}

/**
 * @brief A segmented bar across the foot of a tall panel.
 *
 * Every segment takes the same whole number of pixels and the bar is centred in what is left, so
 * its two rounded ends always match.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param segments How many segments.
 * @param lit How far the bar is lit, in hundredths of a segment.
 * @param lit_color The lit part's colour.
 */
static void tall_bar(GContext *ctx, GRect body, int segments, int lit, GColor lit_color)
{
    GRect span = tall_span(body);
    int room = span.size.w + 1;
    int bar = room / segments * segments;

    draw_segments_in(ctx, span.origin.x + (room - bar) / 2, body.origin.y + TALL_BAR_Y, bar, segments, lit, lit_color);
}

/**
 * @brief The tall panels' usual layout: a big reading, a line under it, and a segmented bar at the foot.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param glyph A glyph beside the big reading, or 0 for none.
 * @param big The big reading.
 * @param note The line under it, in the theme's label colour, or "" for none.
 * @param segments How many segments the bar has.
 * @param lit How far the bar is lit, in hundredths of a segment.
 */
static void draw_tall(GContext *ctx, GRect body, uint8_t theme, uint32_t glyph, const char *big, const char *note,
                      int segments, int lit)
{
    tall_big(ctx, body, glyph, big, body.origin.y + TALL_BIG_FOOT, FONT_ANTONIO_24, reading_colour());
    tall_note(ctx, body, theme, note, body.origin.y + TALL_SUB_FOOT);
    tall_bar(ctx, body, segments, lit, segment_lit(theme));
}

/**
 * @brief Today's reading, the wearer's goal under it, and a bar of how close it has come.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param id The OpsId, one of the tall goal panels.
 */
static void draw_tall_goal(GContext *ctx, GRect body, uint8_t theme, uint8_t id)
{
    GoalReading reading;
    if (!goal_reading(id, &reading))
    {
        return;
    }

    // the bar's word names the reading, so the line under it only needs the goal
    char note[24] = "";
    if (reading.goal_text[0] != '\0')
    {
        snprintf(note, sizeof(note), "OF %s", reading.goal_text);
    }

    draw_tall(ctx, body, theme, 0, reading.text, note, TALL_SEGMENTS,
              pct_of(reading.value, reading.goal) * TALL_SEGMENTS);
}

/**
 * @brief The heart rate now, today's range under it, and a bar of where the reading sits in that range.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_tall_heart(GContext *ctx, GRect body, uint8_t theme)
{
    // room for two readings of any int, the dash between them, and the unit
    char text[24];
    readout_hr(text, sizeof(text));
    tall_big(ctx, body, RESOURCE_ID_ICON_HEART, text, body.origin.y + TALL_BIG_FOOT, FONT_ANTONIO_24, reading_colour());

    // the chart's day is where the range comes from, so the range and the hourly charts always agree
    int heights[CHART_HOURS];
    int low;
    int avg;
    int high;
    heart_heights(heights, 1, &low, &avg, &high);

    if (low < 0)
    {
        snprintf(text, sizeof(text), "-- BPM");
    }
    else
    {
        snprintf(text, sizeof(text), "%d-%d BPM", low, high);
    }

    tall_note(ctx, body, theme, text, body.origin.y + TALL_SUB_FOOT);

    // a reading at the day's low lights nothing and one at its high fills the bar, and with no range
    // yet the bar stays dark
    int hr = health_store_hr();
    int lit = 0;
    if (low >= 0 && high > low && hr > 0)
    {
        int clamped = hr < low ? low : (hr > high ? high : hr);
        lit = (clamped - low) * TALL_SEGMENTS * 100 / (high - low);
    }

    tall_bar(ctx, body, TALL_SEGMENTS, lit, segment_lit(theme));
}

/**
 * @brief A reading beside its glyph, with a small bar for each hour of the day under it.
 *
 * The 24 bars take 71 pixels, so they run a pixel past the bar's ends either side.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param glyph The reading's glyph.
 * @param text The reading.
 * @param heights Each hour's height, or -1 for an hour with no reading.
 * @param now The last hour to draw a reading for.
 * @param bar The past hours' colour.
 */
static void draw_tall_hours(GContext *ctx, GRect body, uint32_t glyph, const char *text, const int heights[CHART_HOURS],
                            int now, GColor bar)
{
    tall_big(ctx, body, glyph, text, body.origin.y + TALL_TOP_FOOT, FONT_ANTONIO_16, reading_colour());
    draw_hours(ctx, body.origin.x + TALL_CHART_LEFT, body.origin.y + TALL_CHART_BASE, TALL_CHART_H, heights, now, bar);
}

/** @brief Today's steps beside the step glyph, with a small bar for each hour under them. */
static void draw_tall_steps_hours(GContext *ctx, GRect body, uint8_t theme)
{
    char steps[16];
    readout_steps(steps, sizeof(steps));

    int heights[CHART_HOURS];
    int peak;
    int hours = step_heights(heights, TALL_CHART_H, &peak);

    draw_tall_hours(ctx, body, RESOURCE_ID_ICON_FEET, steps, heights, hours - 1, past_hours(theme));
}

/** @brief The heart rate now beside the heart glyph, with a small bar for each hour under it. */
static void draw_tall_heart_hours(GContext *ctx, GRect body, uint8_t theme)
{
    char hr[8];
    readout_hr(hr, sizeof(hr));

    int heights[CHART_HOURS];
    int low;
    int avg;
    int high;
    heart_heights(heights, TALL_CHART_H, &low, &avg, &high);

    draw_tall_hours(ctx, body, RESOURCE_ID_ICON_HEART, hr, heights, hour_now(), past_hours(theme));
}

/**
 * @brief The battery's charge, whether it is charging, and a bar of the charge.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_tall_battery(GContext *ctx, GRect body, uint8_t theme)
{
    char text[8];
    ops_text_battery(text, sizeof(text));

    int level = system_store_battery();
    draw_tall(ctx, body, theme, 0, text, system_store_charging() ? "CHARGING" : "REMAINING", TALL_SEGMENTS,
              level * TALL_SEGMENTS);
}

/**
 * @brief The next alarm's time, how long until it rings, and a bar that fills over the day before it.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_tall_alarm(GContext *ctx, GRect body, uint8_t theme)
{
    char when[12];
    char until[16];

    int lit = alarm_lit(when, sizeof(when), ALARM_SEGMENTS);
    ops_text_alarm_until(until, sizeof(until));

    draw_tall(ctx, body, theme, RESOURCE_ID_ICON_ALARM, when, until, ALARM_SEGMENTS, lit);
}

/**
 * @brief The Swatch beat, out of the thousand in a day, and a bar of the beat day.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_tall_beats(GContext *ctx, GRect body, uint8_t theme)
{
    char text[8];
    ops_text_beats(text, sizeof(text));

    // a thousand beats over ten segments is a hundred a segment, so the beat is the hundredths lit
    draw_tall(ctx, body, theme, 0, text, "OF 1000", BEATS_SEGMENTS, units_swatch_beats());
}

/**
 * @brief The countdown to the next sunrise or sunset or the day's length, the two times under it, and the
 * daylight bar.
 *
 * The countdown's word on its bar says which of the two is next, so it needs no word of its own.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param countdown True for the countdown beside its glyph, false for the day's length.
 */
static void draw_tall_sun(GContext *ctx, GRect body, uint8_t theme, bool countdown)
{
    char big[16];
    char rise[8];
    char set[8];
    char times[20];

    if (countdown)
    {
        ops_text_sun_next(big, sizeof(big));
    }
    else
    {
        ops_text_daylight(big, sizeof(big));
    }

    ops_text_sunrise(rise, sizeof(rise));
    ops_text_sunset(set, sizeof(set));
    snprintf(times, sizeof(times), "%s - %s", rise, set);

    tall_big(ctx, body, countdown ? ops_sun_next_icon() : 0, big, body.origin.y + TALL_BIG_FOOT, FONT_ANTONIO_24,
             reading_colour());
    tall_note(ctx, body, theme, times, body.origin.y + TALL_SUB_FOOT);

    GColor lit_color;
    int lit = daylight_lit(theme, SUN_SEGMENTS, &lit_color);
    tall_bar(ctx, body, SUN_SEGMENTS, lit * 100, lit_color);
}

/**
 * @brief How much of the moon is lit beside its phase glyph, the countdown to the next full or new
 * moon, and a bar of the same.
 *
 * The percent leads rather than the phase's name, since a name like Waxing Gibbous only fits a column
 * cut short, and the glyph already shows the phase.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_tall_moon(GContext *ctx, GRect body, uint8_t theme)
{
    char lit_text[8];
    char next[24];

    int lit = moon_lit(lit_text, sizeof(lit_text), TALL_SEGMENTS);
    ops_text_moon_countdown(next, sizeof(next));
    draw_tall(ctx, body, theme, ops_moon_icon(), lit_text, next, TALL_SEGMENTS, lit);
}

/**
 * @brief The UV index and its risk, and a bar with a segment for each step up to 11+.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_tall_uv(GContext *ctx, GRect body, uint8_t theme)
{
    char text[16];
    ops_text_uv(text, sizeof(text));

    draw_tall(ctx, body, theme, 0, text, "OF 11+", UV_SEGMENTS, uv_steps() * 100);
}

/**
 * @brief A period's percent, which unit of it the clock is in, and a bar with a segment for each of
 * its own units.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param period Which period.
 */
static void draw_tall_progress(GContext *ctx, GRect body, uint8_t theme, OpsPeriod period)
{
    // the hour, the week, and the year keep their own units. a day's 24 hours would leave a
    // column's segments a pixel or two wide, so its bar takes a segment each two hours
    static const uint8_t units[] = {12, 12, 7, 12};
    int segments = units[period];
    int pct = ops_progress_pct(period);

    char text[8];
    char count[16];
    snprintf(text, sizeof(text), "%d%%", pct);
    ops_text_period_count(period, count, sizeof(count));

    draw_tall(ctx, body, theme, 0, text, count, segments, pct * segments);
}

#define EVENT_TIME_DROP 3  ///< How much lower than the other tall panels' readings the event's bigger time ends
#define EVENT_TITLE_GAP 5  ///< From the foot of the event's time to the top of its title, at the most
#define EVENT_TITLE_FOOT 2 ///< Room left under the event's title, where a font's descenders would go
#define EVENT_TITLE_UNDER_BAR 2 ///< How far under the other tall panels' bars the event title's box ends, which puts its capitals' foot level with theirs

/**
 * @brief When the next event is, big and centred, with its title centred over the two lines under it.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 */
static void draw_tall_event(GContext *ctx, GRect body, uint8_t theme)
{
    GColor label = label_colour(theme);
    int foot = body.origin.y + TALL_BIG_FOOT;
    time_t now = time(NULL);
    const CalendarEvent *next[1];

    if (upcoming(next, 1, now) == 0)
    {
        tall_note(ctx, body, theme, "NO EVENTS", body.origin.y + TALL_SUB_FOOT);
        return;
    }

    char when[12];
    event_when(next[0], now, when, sizeof(when));
    tall_big(ctx, body, 0, when, foot + EVENT_TIME_DROP, FONT_ANTONIO_28, reading_colour());

    char title[48];
    shout(title, sizeof(title), next[0]->title);

    // up to two centred lines of Antonio 12, measured from the foot of the other tall panels' bars so a
    // short title ends on the same row as them. the body runs deeper than the bar, and deeper still on
    // the Klingon layouts, so its own foot would leave the title low. a title longer than two lines is
    // cut at the foot of the body rather than run over the screen's edge
    GRect span = tall_span(body);
    int top = foot + EVENT_TIME_DROP + EVENT_TITLE_GAP;
    int bottom = body.origin.y + body.size.h;
    int sit = body.origin.y + TALL_BAR_Y + PROGRESS_BAR_H + EVENT_TITLE_UNDER_BAR;
    GRect room = GRect(span.origin.x, top, span.size.w, bottom - top);
    GSize used = graphics_text_layout_get_content_size(title, fonts_get(FONT_ANTONIO_12), room,
                                                       GTextOverflowModeFill, GTextAlignmentCenter);

    if (used.h < sit - top)
    {
        room.origin.y = sit - EVENT_TITLE_FOOT - used.h;
        room.size.h = used.h + EVENT_TITLE_FOOT;
    }

    text_put(ctx, title, FONT_ANTONIO_12, room, GTextAlignmentCenter, label);
}

// --- the stock and crypto quotes ---

#define QUOTE_BIG_W 9    ///< The characters a block's or a watchlist's price can take, two places on any price
#define QUOTE_TREND_H 5  ///< A trend triangle beside a line of Antonio 12, 9 wide and as tall as about half its capitals
#define QUOTE_TREND_W (QUOTE_TREND_H * 2 - 1)
#define QUOTE_TREND_GAP 2 ///< From a trend triangle to its percent
#define QUOTE_TREND_LIFT 4 ///< From the foot of Antonio 12's capitals up to their middle, where the triangle centres
#define QUOTE_GAP 3      ///< Between a ticker, its price, and its change
#define QUOTE_ROW_H 13   ///< One line of the watchlist, its rule, and a blank row either side of the rule
#define QUOTE_ROW_H_TIGHT 12 ///< The same without the blank row over the rule, for a body too short for four lines

/**
 * @brief How wide a quote's change draws, its triangle and the gap after it included.
 *
 * @param change The change as text.
 * @return Its width.
 */
static int change_width(const char *change)
{
    return QUOTE_TREND_W + QUOTE_TREND_GAP + line_width(change, FONT_ANTONIO_12);
}

/**
 * @brief A quote's change: its trend triangle, then the signed percent in Antonio 12.
 *
 * A flat quote keeps the triangle's room empty, so its percent lines up with the others. The percent
 * sits against the right of its room, so a flat 0.00% with no sign keeps its digits under the signed
 * percents of a column.
 *
 * @param ctx The graphics context.
 * @param slot The quote.
 * @param change The change as text.
 * @param x Where the triangle starts.
 * @param text_w The room the percent has after the triangle, at least its own width.
 * @param foot Where the capitals end.
 */
static void put_change(GContext *ctx, const StockSlot *slot, const char *change, int x, int text_w, int foot)
{
    GColor color = reading_colour();
    int text_x = x + QUOTE_TREND_W + QUOTE_TREND_GAP;

    ops_quote_draw_trend(ctx, GPoint(x + QUOTE_TREND_H - 1, foot - QUOTE_TREND_LIFT), QUOTE_TREND_H,
                         slot->change_pct, color);
    put_on_line(ctx, change, FONT_ANTONIO_12, GRect(text_x, 0, text_w + 2, 0), foot, GTextAlignmentRight, color);
}

/**
 * @brief The first quote: its price big and centred, its ticker under it, and its change where the other
 * blocks put their bar.
 *
 * A failed quote shows its status word where the ticker goes, under two dashes for the price. A price
 * is not a share of anything, so the block draws no bar.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param quotes Which store it reads.
 */
static void draw_quote_tall(GContext *ctx, GRect body, uint8_t theme, OpsQuotes quotes)
{
    const StockSlot *slot = ops_quote_slot(quotes, 0);
    int foot = body.origin.y + TALL_BIG_FOOT;

    if (!slot)
    {
        tall_big(ctx, body, 0, "--", foot, FONT_ANTONIO_24, reading_colour());
        return;
    }

    char symbol[STOCK_SYMBOL_LEN];
    ops_quote_symbol(slot, symbol, sizeof(symbol));

    if (!slot->ok)
    {
        tall_big(ctx, body, 0, "--", foot, FONT_ANTONIO_24, reading_colour());
        tall_note(ctx, body, theme, symbol, body.origin.y + TALL_SUB_FOOT);
        return;
    }

    char price[OPS_QUOTE_TEXT_LEN];
    ops_quote_price(slot, price, sizeof(price), QUOTE_BIG_W);
    tall_big(ctx, body, 0, price, foot, FONT_ANTONIO_24, reading_colour());
    tall_note(ctx, body, theme, symbol, body.origin.y + TALL_SUB_FOOT);

    // the triangle and the percent are centred as one, with their foot on the foot of the other blocks' bar,
    // or a row clear of the next bar in a short body
    int change_foot = TALL_BAR_Y + PROGRESS_BAR_H;

    change_foot = change_foot > body.size.h - 2 ? body.size.h - 2 : change_foot;

    char change[OPS_QUOTE_TEXT_LEN];
    ops_quote_change(slot, change, sizeof(change));

    GRect span = tall_span(body);
    put_change(ctx, slot, change, span.origin.x + (span.size.w - change_width(change)) / 2,
               line_width(change, FONT_ANTONIO_12),
               body.origin.y + change_foot);
}

/**
 * @brief One quote on a line: its ticker, its price, and its change when there is room, or its status
 * word at the ticker's size for a failed one.
 *
 * The price steps down from Antonio 16 to make room. When even Antonio 14 leaves no room for the
 * percent, the triangle alone follows the price. When Antonio 12 leaves no room for the triangle, a
 * price of a dollar or more drops places from its end, and a coin under a dollar drops the triangle.
 *
 * @param ctx The graphics context.
 * @param slot The quote.
 * @param left Where the line starts.
 * @param right Where it has to end.
 * @param foot Where the capitals end.
 * @param label The theme's label colour, for the ticker and a status word.
 */
static void draw_quote_line(GContext *ctx, const StockSlot *slot, int left, int right, int foot, GColor label)
{
    char symbol[STOCK_SYMBOL_LEN];
    ops_quote_symbol(slot, symbol, sizeof(symbol));

    if (!slot->ok)
    {
        // the word stands where the ticker goes, so it takes the ticker's size
        put_on_line(ctx, symbol, FONT_ANTONIO_12, GRect(left, 0, right - left, 0), foot, GTextAlignmentLeft,
                    label);
        return;
    }

    int symbol_w = line_width(symbol, FONT_ANTONIO_12);
    put_on_line(ctx, symbol, FONT_ANTONIO_12, GRect(left, 0, symbol_w + 2, 0), foot, GTextAlignmentLeft, label);

    char price[OPS_QUOTE_TEXT_LEN];
    char change[OPS_QUOTE_TEXT_LEN];
    ops_quote_price_short(slot, price, sizeof(price));
    ops_quote_change(slot, change, sizeof(change));

    int price_x = left + symbol_w + QUOTE_GAP;
    int room = right - price_x - QUOTE_GAP;

    // a long ticker beside a long price can outgrow half a row even at Antonio 12
    // a price of a dollar or more gives up places from its end until it and the triangle fit
    // a coin under a dollar would cut to zeros that way, so it keeps its digits and gives up the triangle
    bool under_dollar = strncmp(price, "0.", 2) == 0;

    for (size_t width = strlen(price) - 1;
         !under_dollar && width > 0 && line_width(price, FONT_ANTONIO_12) > room - QUOTE_TREND_W; width--)
    {
        ops_quote_price(slot, price, sizeof(price), width);
    }

    bool with_trend = line_width(price, FONT_ANTONIO_12) <= room - QUOTE_TREND_W;
    bool with_percent = line_width(price, FONT_ANTONIO_14) + change_width(change) <= room;
    FontId font = fit_font(price, room - (with_percent ? change_width(change) : (with_trend ? QUOTE_TREND_W : 0)));
    int price_w = line_width(price, font);
    int trend_x = price_x + price_w + QUOTE_GAP;

    put_on_line(ctx, price, font, GRect(price_x, 0, price_w + 2, 0), foot, GTextAlignmentLeft, reading_colour());

    if (with_percent)
    {
        put_change(ctx, slot, change, trend_x, line_width(change, FONT_ANTONIO_12), foot);
        return;
    }

    if (with_trend)
    {
        ops_quote_draw_trend(ctx, GPoint(trend_x + QUOTE_TREND_H - 1, foot - QUOTE_TREND_LIFT), QUOTE_TREND_H,
                             slot->change_pct, reading_colour());
    }
}

/**
 * @brief The first two quotes side by side across a row, each with its ticker, price, and change.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param quotes Which store it reads.
 */
static void draw_quote_wide(GContext *ctx, GRect body, uint8_t theme, OpsQuotes quotes)
{
    GColor label = label_colour(theme);
    int text_y = body.origin.y - TEXT_LIFT;
    int foot = text_y + cap_foot(FONT_ANTONIO_16);
    int half = body.size.w / 2;

    if (!ops_quote_slot(quotes, 0))
    {
        text_put(ctx, "--", FONT_ANTONIO_16, GRect(body.origin.x + 3, text_y, body.size.w - 3, 18), GTextAlignmentLeft,
                 reading_colour());
        return;
    }

    for (uint8_t index = 0; index < 2; index++)
    {
        const StockSlot *slot = ops_quote_slot(quotes, index);

        if (!slot)
        {
            break;
        }

        // the first quote stops a gap short of the middle, and the second a pixel or two inside the panel
        int left = body.origin.x + 3 + index * half;
        int right = index == 0 ? body.origin.x + half - QUOTE_GAP : body.origin.x + body.size.w - WIDE_RIGHT;

        draw_quote_line(ctx, slot, left, right, foot, label);
    }
}

/**
 * @brief Up to four quotes, a line each, with a thin rule between them: the tickers down the left, the
 * changes against the right edge, and the prices lined up on their right ends before them.
 *
 * A failed quote's status word runs across its line.
 *
 * @param ctx The graphics context.
 * @param body The panel's body.
 * @param theme The active theme.
 * @param quotes Which store it reads.
 */
static void draw_quote_full(GContext *ctx, GRect body, uint8_t theme, OpsQuotes quotes)
{
    GColor label = label_colour(theme);
    const StockSlot *slots[STOCK_SLOTS_MAX];
    int count = 0;

    for (uint8_t index = 0; index < STOCK_SLOTS_MAX; index++)
    {
        const StockSlot *slot = ops_quote_slot(quotes, index);

        if (!slot)
        {
            break;
        }

        slots[count++] = slot;
    }

    if (count == 0)
    {
        text_put(ctx, "--", FONT_ANTONIO_14, GRect(body.origin.x + CHART_LEFT, body.origin.y - TEXT_LIFT + 1,
                                                   body.size.w - CHART_LEFT, 18), GTextAlignmentLeft, reading_colour());
        return;
    }

    // the columns line up across the lines, so each is as wide as its widest entry
    char symbols[STOCK_SLOTS_MAX][STOCK_SYMBOL_LEN];
    char changes[STOCK_SLOTS_MAX][OPS_QUOTE_TEXT_LEN];
    int symbol_w = 0;
    int change_w = 0;
    int short_w = 0;

    for (int row = 0; row < count; row++)
    {
        char price[OPS_QUOTE_TEXT_LEN];

        ops_quote_symbol(slots[row], symbols[row], sizeof(symbols[row]));
        ops_quote_change(slots[row], changes[row], sizeof(changes[row]));

        if (!slots[row]->ok)
        {
            continue;
        }

        int width = line_width(symbols[row], FONT_ANTONIO_12);
        symbol_w = width > symbol_w ? width : symbol_w;
        width = change_width(changes[row]);
        change_w = width > change_w ? width : change_w;
        ops_quote_price_short(slots[row], price, sizeof(price));
        width = line_width(price, FONT_ANTONIO_12);
        short_w = width > short_w ? width : short_w;
    }

    int left = body.origin.x + CHART_LEFT;
    int right = body.origin.x + body.size.w - VALUE_RIGHT;
    int change_x = right - change_w;

    // a long name gives way to the prices, since a name cut short still reads and a price cut short is wrong
    int symbol_most = change_x - left - short_w - 2 * QUOTE_GAP;

    if (symbol_w > symbol_most)
    {
        symbol_w = symbol_most > 0 ? symbol_most : 0;

        for (int row = 0; row < count; row++)
        {
            if (slots[row]->ok)
            {
                cut_to(symbols[row], FONT_ANTONIO_12, symbol_w);
            }
        }
    }

    int price_x = left + symbol_w + QUOTE_GAP;
    int price_w = change_x - QUOTE_GAP - price_x;
    int row_h = count * QUOTE_ROW_H - 2 + QUOTES_CLEAR <= body.size.h ? QUOTE_ROW_H : QUOTE_ROW_H_TIGHT;

    for (int row = 0; row < count; row++)
    {
        const StockSlot *slot = slots[row];
        // four lines at 13 fill the body to its last row, so the first starts a row higher than other panels
        int top = body.origin.y - TEXT_LIFT + row * row_h;
        int foot = top + cap_foot(FONT_ANTONIO_12);

        // the rule sits in the gap between the capitals of the line above and this one's, a blank row
        // clear of each
        if (row > 0)
        {
            graphics_context_set_stroke_color(ctx, GColorDarkGray);
            graphics_draw_line(ctx, GPoint(left, top), GPoint(right, top));
        }

        if (!slot->ok)
        {
            put_on_line(ctx, symbols[row], FONT_ANTONIO_12, GRect(left, 0, right - left, 0), foot, GTextAlignmentLeft,
                        label);
            continue;
        }

        // a price too wide for its column drops its places the way a single readout's does
        char price[OPS_QUOTE_TEXT_LEN];
        ops_quote_price(slot, price, sizeof(price), QUOTE_BIG_W);

        if (line_width(price, FONT_ANTONIO_12) > price_w)
        {
            ops_quote_price_short(slot, price, sizeof(price));
        }

        put_on_line(ctx, symbols[row], FONT_ANTONIO_12, GRect(left, 0, symbol_w + 2, 0), foot, GTextAlignmentLeft,
                    label);
        put_on_line(ctx, price, FONT_ANTONIO_12, GRect(price_x, 0, price_w, 0), foot, GTextAlignmentRight,
                    reading_colour());
        put_change(ctx, slot, changes[row], change_x, change_w - QUOTE_TREND_W - QUOTE_TREND_GAP, foot);
    }
}

// --- the rail gauges ---

/**
 * @brief Write a gauge's percent short enough for its rail, or two dashes for no reading. On a narrow rail a
 * full gauge drops its percent sign, since 100% is wider than the rail.
 *
 * @param out The buffer.
 * @param n Its size.
 * @param pct The percent, 0 to 100, or below zero for no reading.
 * @param narrow Whether the rail is too narrow for 100%.
 */
static void write_gauge_pct(char *out, size_t n, int pct, bool narrow)
{
    if (pct < 0)
    {
        snprintf(out, n, "--");
        return;
    }

    snprintf(out, n, narrow && pct >= 100 ? "%d" : "%d%%", pct);
}

/**
 * @brief How long until the next alarm, cut to its biggest unit, such as 4H or 35M.
 *
 * @param out The buffer.
 * @param n Its size.
 * @param minutes Minutes until it rings, below zero for no alarm.
 */
static void write_gauge_alarm(char *out, size_t n, int minutes)
{
    if (minutes < 0)
    {
        snprintf(out, n, "--");
    }
    else if (minutes < 60)
    {
        snprintf(out, n, "%dM", minutes);
    }
    else
    {
        snprintf(out, n, "%dH", minutes / 60);
    }
}

/**
 * @brief What a rail gauge reads for a pick, before a wake burst has its say.
 *
 * @param id The OpsId the gauge is set to.
 * @param narrow True for a 24 wide rail.
 * @param out Filled with the word, the fill, and the reading.
 */
static void gauge_reading(uint8_t id, bool narrow, PanelGauge *out)
{
    // each gauge fills the way its tall panel's bar does, asked for in hundredths of one segment so
    // the answer comes back as a percent
    char scratch[16];
    GColor unused;
    GoalReading goal;

    switch (id)
    {
        case OPS_TALL_STEP_GOAL:
        case OPS_TALL_DISTANCE_GOAL:
        case OPS_TALL_CALORIE_GOAL:
        case OPS_TALL_ACTIVE_GOAL:
        case OPS_TALL_SLEEP_GOAL:
        {
            static const char *const words[] = {"STEP", "DIST", "KCAL", "ACT", "SLP"};

            goal_reading(id, &goal);
            out->word = words[id - OPS_TALL_STEP_GOAL];
            out->pct = pct_of(goal.value, goal.goal);
            write_gauge_pct(out->text, sizeof(out->text), goal.value < 0 ? -1 : out->pct, narrow);
            return;
        }
        case OPS_TALL_HOUR_PROGRESS:
        case OPS_TALL_DAY_PROGRESS:
        case OPS_TALL_WEEK_PROGRESS:
        case OPS_TALL_YEAR_PROGRESS:
        {
            static const char *const words[] = {"HOUR", "DAY", "WEEK", "YEAR"};
            OpsPeriod period = (OpsPeriod)(id - OPS_TALL_HOUR_PROGRESS);

            out->word = words[period];
            out->pct = ops_progress_pct(period);
            write_gauge_pct(out->text, sizeof(out->text), out->pct, narrow);
            return;
        }
        case OPS_TALL_DAYLIGHT:
        {
            // after sunset the bar counts through the night towards sunrise, so the word says so
            // with no sun times yet the word stays SUN, over the two dashes below
            int now = hour_now() * 60 + time_store_tm()->tm_min;
            int rise = weather_store_sunrise();
            int set = weather_store_sunset();
            bool known = rise >= 0 && set >= 0;
            bool day = !known || solar_day_progress(rise, set, now) >= 0;

            out->word = day ? "SUN" : "DARK";
            out->pct = daylight_lit(stardate_active_theme(), 100, &unused);
            write_gauge_pct(out->text, sizeof(out->text), known ? out->pct : -1, narrow);
            return;
        }
        case OPS_TALL_MOON:
            out->word = "MOON";
            out->pct = moon_lit(scratch, sizeof(scratch), 1);
            write_gauge_pct(out->text, sizeof(out->text), out->pct, narrow);
            return;
        case OPS_TALL_UV:
            out->word = "UV";
            out->pct = uv_steps() * 100 / UV_SEGMENTS;
            write_number(out->text, sizeof(out->text), weather_store_uv());
            return;
        case OPS_TALL_BEATS:
        {
            // a thousand beats to the day, so ten beats is a percent. read once, so the fill and the
            // number never land either side of a beat
            int beats = units_swatch_beats();

            out->word = "BEAT";
            out->pct = beats / 10;
            snprintf(out->text, sizeof(out->text), "%03d", beats);
            return;
        }
        case OPS_TALL_ALARM:
            out->word = "ALRM";
            out->pct = alarm_lit(scratch, sizeof(scratch), 1);
            write_gauge_alarm(out->text, sizeof(out->text), ops_alarm_minutes());
            return;
        case OPS_PHONE_BATTERY:
        {
            // PHONE is a pixel short of the narrow rail, so the word there is PHN
            int level = phone_store_battery();

            out->word = narrow ? "PHN" : "PHONE";
            out->pct = level < 0 ? 0 : level;

            if (phone_store_no_plugin())
            {
                snprintf(out->text, sizeof(out->text), "OFF");
            }
            else
            {
                write_gauge_pct(out->text, sizeof(out->text), level, narrow);
            }

            return;
        }
        default:
            // the battery, and anything else a saved value holds, since a stray number still reads as
            // a working gauge
            out->word = "PWR";
            out->pct = system_store_battery();
            write_gauge_pct(out->text, sizeof(out->text), out->pct, narrow);
            return;
    }
}

void panels_gauge(uint8_t id, bool narrow, PanelGauge *out)
{
    gauge_reading(id, narrow, out);

    // a wake burst lights the cells from the bottom up to the reading. the reading itself stays put
    out->pct = out->pct * anim_bars_fill() / 1000;
}

// --- heart rate variability ---

// left out on a watch with no sensor, which shows another panel for each of these
#if HEALTH_HRV_BUILT

#define HRV_RECENT_MIN 120 ///< The two hour chart's minutes, five to a column
#define TUNING_PITCH 12    ///< One line of the tuning table
#define TUNING_BURSTS 2    ///< The finished bursts it lists under the live one

static const char *const s_hrv_states[HRV_STATE_COUNT] = {"STILL", "BUSY", "WALK"};

/**
 * @brief How tall a reading's bar is. The charts stand on half the day's low, since a person's readings sit
 * within a narrow band of their own and bars from nothing would all look the same height.
 */
static int hrv_height(int ms, int tall, int low, int high)
{
    int floor = low / 2;
    int h = high > floor ? (ms - floor) * tall / (high - floor) : tall;

    return h < 1 ? 1 : (h > tall ? tall : h);
}

/** @brief Each hour's average resting reading as bar heights, with the day's low, average, and high. */
static void hrv_heights(int heights[CHART_HOURS], int tall, int *low, int *avg, int *high)
{
    const HrvLog *log = health_store_hrv_log();

    *low = -1;
    *avg = -1;
    *high = -1;
    hrv_log_today(log, low, avg, high);

    for (int hour = 0; hour < CHART_HOURS; hour++)
    {
        int ms = hrv_log_hour_avg(log, hour);

        heights[hour] = ms < 0 ? -1 : hrv_height(ms, tall, *low, *high);
    }
}

/** @brief Draws the reading now beside its glyph on a wide panel, and gives back where its chart starts. */
static int hrv_wide_reading(GContext *ctx, GRect body)
{
    ops_hrv_glyph(ctx, GRect(body.origin.x + 3, body.origin.y + 1, 14, 14), reading_colour());

    char text[16];
    ops_text_hrv(text, sizeof(text));

    int chart_w = CHART_HOURS * CHART_PITCH;
    int text_w = body.size.w - chart_w - 20 - WIDE_CHART_RIGHT;
    text_put(ctx, text, fit_font(text, text_w), GRect(body.origin.x + 20, body.origin.y - TEXT_LIFT + 1, text_w, 18),
             GTextAlignmentLeft, reading_colour());

    return body.origin.x + body.size.w - WIDE_CHART_RIGHT - chart_w;
}

/** @brief The reading beside a bar for each of today's hours. */
static void draw_hrv_wide(GContext *ctx, GRect body, uint8_t theme)
{
    int left = hrv_wide_reading(ctx, body);
    int tall = body.size.h - 4;
    int heights[CHART_HOURS];
    int low;
    int avg;
    int high;
    hrv_heights(heights, tall, &low, &avg, &high);

    draw_hours(ctx, left, body.origin.y + 1 + tall, tall, heights, hour_now(), past_hours(theme));
}

/** @brief Which column of the two hour chart a reading falls in, or -1 for one from before it. */
static int hrv_recent_column(uint32_t at_min)
{
    uint32_t now_min = (uint32_t)time(NULL) / 60;
    int ago = now_min > at_min ? (int)(now_min - at_min) : 0;

    return ago < HRV_RECENT_MIN ? CHART_HOURS - 1 - ago * CHART_HOURS / HRV_RECENT_MIN : -1;
}

/**
 * @brief The low and high of the resting readings on the two hour chart, or of the walking ones when it has
 * no others. Today's own low and high would not do, since just after midnight the chart is all yesterday's.
 */
static void hrv_recent_range(const HrvLog *log, int *low, int *high)
{
    int ms = 0;
    uint32_t at = 0;
    uint8_t flags = 0;
    bool resting = false;

    *low = -1;
    *high = -1;

    for (int back = 0; hrv_log_get(log, back, &ms, &at, &flags); back++)
    {
        bool walking = (flags & HRV_LOG_STATE_MASK) == HRV_STATE_WALKING;

        if (hrv_recent_column(at) < 0 || (walking && resting))
        {
            continue;
        }

        // the first resting reading starts the range over, dropping any walking ones before it
        bool first = *low < 0 || (!walking && !resting);

        *low = first || ms < *low ? ms : *low;
        *high = first || ms > *high ? ms : *high;
        resting |= !walking;
    }
}

/** @brief The last two hours, a column every five minutes, resting readings lit and walking ones grey. */
static void draw_hrv_recent(GContext *ctx, GRect body, uint8_t theme)
{
    int left = hrv_wide_reading(ctx, body);
    int tall = body.size.h - 4;
    int base = body.origin.y + 1 + tall;
    const HrvLog *log = health_store_hrv_log();
    int ms = 0;
    uint32_t at = 0;
    uint8_t flags = 0;
    int low;
    int high;

    hrv_recent_range(log, &low, &high);
    graphics_context_set_fill_color(ctx, GColorDarkGray);
    for (int column = 0; column < CHART_HOURS; column++)
    {
        graphics_fill_rect(ctx, GRect(left + column * CHART_PITCH, base - 1, CHART_BAR_W, 1), 0, GCornerNone);
    }

    // oldest first, so the newest of two that share a column is the one on top
    for (int back = hrv_log_count(log) - 1; back >= 0; back--)
    {
        hrv_log_get(log, back, &ms, &at, &flags);

        int column = hrv_recent_column(at);

        if (column < 0)
        {
            continue;
        }

        int h = hrv_height(ms, tall, low, high) * anim_chart_grow(column, CHART_HOURS) / 1000;
        GColor resting = back == 0 ? reading_colour() : past_hours(theme);
        bool walking = (flags & HRV_LOG_STATE_MASK) == HRV_STATE_WALKING;

        // a reading too small to see still gets a pixel, so it is not mistaken for a gap
        h = h < 1 ? 1 : h;
        graphics_context_set_fill_color(ctx, walking ? GColorDarkGray : resting);
        graphics_fill_rect(ctx, GRect(left + column * CHART_PITCH, base - h, CHART_BAR_W, h), 0, GCornerNone);
    }
}

/** @brief Today's hours with the high, the average, the low, and the reading now. */
static void draw_hrv_full(GContext *ctx, GRect body, uint8_t theme)
{
    int base = body.origin.y + body.size.h - 3;
    int tall = base - body.origin.y - 2;
    int heights[CHART_HOURS];
    int low;
    int avg;
    int high;
    hrv_heights(heights, tall, &low, &avg, &high);

    draw_hours(ctx, body.origin.x + CHART_LEFT, base, tall, heights, hour_now(), past_hours(theme));

    GColor label = label_colour(theme);
    char text[8];
    char after[8];

    write_number(text, sizeof(text), high);
    stat_row(ctx, body, 0, "HIGH", text, label);

    write_number(text, sizeof(text), avg);
    stat_row(ctx, body, 1, "AVG", text, label);

    write_number(text, sizeof(text), low);
    stat_row(ctx, body, 2, "LOW", text, label);

    write_number(text, sizeof(text), ops_hrv_shown(after, sizeof(after)));
    stat_row(ctx, body, 3, strcmp(after, "MS") == 0 ? "NOW" : after, text, label);
}

/** @brief One line of the tuning table, a word a column. The headings take the smaller font. */
static void tuning_row(GContext *ctx, GRect body, int row, const char *const cells[6], GColor color)
{
    static const uint8_t lefts[6] = {3, 20, 53, 82, 101, 119};
    static const uint8_t widths[6] = {26, 33, 26, 24, 16, 21};
    uint8_t font = row == 0 ? FONT_ANTONIO_10 : FONT_ANTONIO_12;
    int y = body.origin.y + (row == 0 ? 1 : row * TUNING_PITCH);

    for (int cell = 0; cell < 6; cell++)
    {
        bool left = cell == 0 || cell == 3;

        text_put(ctx, cells[cell], font, GRect(body.origin.x + lefts[cell], y, widths[cell], 16),
                 left ? GTextAlignmentLeft : GTextAlignmentRight, color);
    }
}

/** @brief One burst as a line of the tuning table. */
static void tuning_burst(GContext *ctx, GRect body, int row, const char *when, const HrvBurst *burst, GColor color)
{
    char score[8];
    char steps[8];
    char ms[8];
    char kept[8];

    write_number(score, sizeof(score), burst->score);
    write_number(steps, sizeof(steps), burst->steps);
    write_number(ms, sizeof(ms), burst->ms);
    // the share of the burst's beats that went into its reading, out of 100
    write_number(kept, sizeof(kept), burst->gaps > 0 ? (burst->kept * 100 + burst->gaps / 2) / burst->gaps : -1);

    const char *cells[6] = {when, score, steps, s_hrv_states[burst->state % HRV_STATE_COUNT], ms, kept};
    tuning_row(ctx, body, row, cells, color);
}

/**
 * @brief The numbers a wearer tunes the HRV settings from: the burst being measured, then the latest ones,
 * with each limit in the heading of the column it is checked against. A burst that counted is bright.
 */
static void draw_hrv_tuning(GContext *ctx, GRect body, uint8_t theme)
{
    int still = health_store_hrv_still_mg();
    int walk = health_store_hrv_walk_steps();
    GColor label = label_colour(theme);
    char move[12];
    char step[12];
    char when[8];

    snprintf(move, sizeof(move), "MOV %d", still);
    snprintf(step, sizeof(step), "STP %d", walk);

    const char *heads[6] = {"TIME", move, step, "KIND", "HRV", "KEPT"};
    tuning_row(ctx, body, 0, heads, label);

    int score = -1;
    int steps = -1;
    int held = 0;

    if (health_store_hrv_live(&score, &steps, &held))
    {
        HrvBurst live = {.ms = -1, .score = (int16_t)score, .steps = (int16_t)steps};

        live.state = hrv_log_state_of(score, steps, still, walk);
        snprintf(when, sizeof(when), "%dS", held);
        tuning_burst(ctx, body, 1, when, &live, label);
    }
    else
    {
        static const char *const waiting[6] = {"WAIT", "--", "--", "--", "--", "--"};
        tuning_row(ctx, body, 1, waiting, GColorDarkGray);
    }

    HrvBurst burst;

    for (int back = 0; back < TUNING_BURSTS && health_store_hrv_recent(back, &burst); back++)
    {
        time_t at = (time_t)burst.at_sec;
        struct tm *local = localtime(&at);

        snprintf(when, sizeof(when), "%02d:%02d", local->tm_hour, local->tm_min);
        tuning_burst(ctx, body, 2 + back, when, &burst, burst.counted ? reading_colour() : GColorLightGray);
    }
}

/** @brief The reading over today's low and high, with a bar for where it sits between them. */
static void draw_tall_hrv(GContext *ctx, GRect body, uint8_t theme)
{
    char after[8];
    char text[24];
    int heights[CHART_HOURS];
    int low;
    int avg;
    int high;
    int ms = ops_hrv_shown(after, sizeof(after));

    write_number(text, sizeof(text), ms);
    tall_big(ctx, body, HRV_GLYPH, text, body.origin.y + TALL_BIG_FOOT, FONT_ANTONIO_24, reading_colour());
    hrv_heights(heights, 1, &low, &avg, &high);

    if (low < 0)
    {
        snprintf(text, sizeof(text), "-- MS");
    }
    else
    {
        snprintf(text, sizeof(text), "%d-%d MS", low, high);
    }

    tall_note(ctx, body, theme, text, body.origin.y + TALL_SUB_FOOT);

    int lit = 0;
    if (low >= 0 && high > low && ms > 0)
    {
        int clamped = ms < low ? low : (ms > high ? high : ms);
        lit = (clamped - low) * TALL_SEGMENTS * 100 / (high - low);
    }

    tall_bar(ctx, body, TALL_SEGMENTS, lit, segment_lit(theme));
}

/** @brief The reading over a bar for each of today's hours. */
static void draw_tall_hrv_hours(GContext *ctx, GRect body, uint8_t theme)
{
    char text[16];
    int heights[CHART_HOURS];
    int low;
    int avg;
    int high;

    ops_text_hrv(text, sizeof(text));
    hrv_heights(heights, TALL_CHART_H, &low, &avg, &high);
    draw_tall_hours(ctx, body, HRV_GLYPH, text, heights, hour_now(), past_hours(theme));
}

/** @brief The heart rate over HRV, each word beside its reading. An older HRV shows its age as its word. */
static void draw_tall_heart_hrv(GContext *ctx, GRect body, uint8_t theme)
{
    GRect span = tall_span(body);
    char bpm[8];
    char hrv[8];
    char after[8];

    readout_hr(bpm, sizeof(bpm));
    write_number(hrv, sizeof(hrv), ops_hrv_shown(after, sizeof(after)));

    const char *values[2] = {bpm, hrv};

    for (int row = 0; row < 2; row++)
    {
        int foot = body.origin.y + (row == 0 ? 20 : 43);
        GRect box = GRect(span.origin.x + 2, foot - 9 - TALL_GLYPH / 2, TALL_GLYPH, TALL_GLYPH);

        if (row == 0)
        {
            widgets_draw_glyph(ctx, RESOURCE_ID_ICON_HEART, box);
        }
        else
        {
            ops_hrv_glyph(ctx, box, reading_colour());
        }

        put_on_line(ctx, values[row], FONT_ANTONIO_20, GRect(span.origin.x, 0, 41, 0), foot, GTextAlignmentRight, reading_colour());
        put_on_line(ctx, row == 0 ? "BPM" : after, FONT_ANTONIO_10, GRect(span.origin.x + 45, 0, 20, 0), foot, GTextAlignmentLeft, label_colour(theme));
    }
}

/** @brief The latest reading of each kind with its age. */
static void draw_tall_hrv_states(GContext *ctx, GRect body, uint8_t theme)
{
    GRect span = tall_span(body);

    for (int state = 0; state < HRV_STATE_COUNT; state++)
    {
        int foot = body.origin.y + 14 + state * 15;
        int ms = -1;
        uint32_t at = 0;
        char age[8] = "";
        char text[8];

        if (hrv_log_last(health_store_hrv_log(), (HrvState)state, &ms, &at))
        {
            ops_hrv_age(age, sizeof(age), at);
        }

        write_number(text, sizeof(text), ms);
        put_on_line(ctx, s_hrv_states[state], FONT_ANTONIO_10, span, foot, GTextAlignmentLeft, label_colour(theme));
        put_on_line(ctx, text, FONT_ANTONIO_14, GRect(span.origin.x, 0, 42, 0), foot, GTextAlignmentRight, reading_colour());
        put_on_line(ctx, age, FONT_ANTONIO_10, span, foot, GTextAlignmentRight, label_colour(theme));
    }
}

#endif

bool panels_paints(uint8_t id)
{
    OpsShape shape = ops_shape(id);

    return shape == OPS_SHAPE_TALL || shape == OPS_SHAPE_WIDE || shape == OPS_SHAPE_FULL || id == OPS_WEEKDAYS;
}

void panels_draw(GContext *ctx, const OpsGrid *grid, uint8_t id, int slot)
{
    uint8_t theme = stardate_active_theme();

    // the weekday readout fills one slot rather than a body under a bar that spans the row
    if (id == OPS_WEEKDAYS)
    {
        draw_weekdays(ctx, grid, slot, theme);
        return;
    }

    GRect body = body_for(grid, slot, id);
    ForecastCol cols[FORECAST_HOURLY_COLS];

    switch (id)
    {
        case OPS_WIDE_DAYLIGHT:
            draw_daylight(ctx, body, theme);
            break;
        case OPS_WIDE_STEPS:
            draw_steps_wide(ctx, body, theme);
            break;
        case OPS_WIDE_HEART:
            draw_heart_wide(ctx, body, theme);
            break;
        case OPS_FULL_HEART:
            draw_heart_full(ctx, body, theme);
            break;
        case OPS_FULL_STEPS:
            draw_steps_full(ctx, body, theme);
            break;
        case OPS_WIDE_MUSIC:
            draw_music_wide(ctx, body, theme);
            break;
        case OPS_FULL_MUSIC:
            draw_music_full(ctx, body, theme);
            break;
        case OPS_WIDE_EVENT:
            draw_event_wide(ctx, body, theme);
            break;
        case OPS_FULL_AGENDA:
            draw_agenda_full(ctx, body, theme);
            break;
        case OPS_WIDE_HOUR_PROGRESS:
        case OPS_WIDE_DAY_PROGRESS:
        case OPS_WIDE_WEEK_PROGRESS:
        case OPS_WIDE_YEAR_PROGRESS:
            draw_progress(ctx, body, theme, (OpsPeriod)(id - OPS_WIDE_HOUR_PROGRESS));
            break;
        case OPS_FULL_FORECAST_HOURLY:
            draw_forecast_full(ctx, body, theme, cols, hourly_cols(cols, FORECAST_HOURLY_COLS), FORECAST_HOURLY_COLS,
                               FONT_ANTONIO_14);
            break;
        case OPS_FULL_FORECAST_DAILY:
            draw_forecast_full(ctx, body, theme, cols, daily_cols(cols, FORECAST_DAILY_COLS), FORECAST_DAILY_COLS,
                               FONT_ANTONIO_12);
            break;
        case OPS_WIDE_UV:
            draw_uv(ctx, body, theme);
            break;
        case OPS_WIDE_MOON:
            draw_moon(ctx, body, theme);
            break;
        case OPS_WIDE_ALARM:
            draw_alarm(ctx, body, theme);
            break;
        case OPS_WIDE_BEATS:
            draw_beats(ctx, body, theme);
            break;
        case OPS_WIDE_STEP_GOAL:
        case OPS_WIDE_DISTANCE_GOAL:
        case OPS_WIDE_CALORIE_GOAL:
        case OPS_WIDE_ACTIVE_GOAL:
        case OPS_WIDE_SLEEP_GOAL:
            draw_goal_for(ctx, body, theme, id);
            break;
        case OPS_WIDE_SUN_NEXT:
            draw_sun_next(ctx, body, theme);
            break;
        case OPS_SENSORS:
            draw_sensors(ctx, body);
            break;
        case OPS_TALL_STEP_GOAL:
        case OPS_TALL_DISTANCE_GOAL:
        case OPS_TALL_CALORIE_GOAL:
        case OPS_TALL_ACTIVE_GOAL:
        case OPS_TALL_SLEEP_GOAL:
            draw_tall_goal(ctx, body, theme, id);
            break;
        case OPS_TALL_HEART:
            draw_tall_heart(ctx, body, theme);
            break;
        case OPS_TALL_STEPS_HOURS:
            draw_tall_steps_hours(ctx, body, theme);
            break;
        case OPS_TALL_HEART_HOURS:
            draw_tall_heart_hours(ctx, body, theme);
            break;
        case OPS_TALL_BATTERY:
            draw_tall_battery(ctx, body, theme);
            break;
        case OPS_TALL_ALARM:
            draw_tall_alarm(ctx, body, theme);
            break;
        case OPS_TALL_BEATS:
            draw_tall_beats(ctx, body, theme);
            break;
        case OPS_TALL_SUN_NEXT:
            draw_tall_sun(ctx, body, theme, true);
            break;
        case OPS_TALL_DAYLIGHT:
            draw_tall_sun(ctx, body, theme, false);
            break;
        case OPS_TALL_MOON:
            draw_tall_moon(ctx, body, theme);
            break;
        case OPS_TALL_UV:
            draw_tall_uv(ctx, body, theme);
            break;
        case OPS_TALL_HOUR_PROGRESS:
        case OPS_TALL_DAY_PROGRESS:
        case OPS_TALL_WEEK_PROGRESS:
        case OPS_TALL_YEAR_PROGRESS:
            draw_tall_progress(ctx, body, theme, (OpsPeriod)(id - OPS_TALL_HOUR_PROGRESS));
            break;
        case OPS_TALL_EVENT:
            draw_tall_event(ctx, body, theme);
            break;
        case OPS_TALL_STOCK:
            draw_quote_tall(ctx, body, theme, OPS_QUOTES_STOCK);
            break;
        case OPS_WIDE_STOCK:
            draw_quote_wide(ctx, body, theme, OPS_QUOTES_STOCK);
            break;
        case OPS_FULL_STOCK:
            draw_quote_full(ctx, body, theme, OPS_QUOTES_STOCK);
            break;
        case OPS_TALL_CRYPTO:
            draw_quote_tall(ctx, body, theme, OPS_QUOTES_CRYPTO);
            break;
        case OPS_WIDE_CRYPTO:
            draw_quote_wide(ctx, body, theme, OPS_QUOTES_CRYPTO);
            break;
        case OPS_FULL_CRYPTO:
            draw_quote_full(ctx, body, theme, OPS_QUOTES_CRYPTO);
            break;
#if HEALTH_HRV_BUILT
        case OPS_WIDE_HRV:
            draw_hrv_wide(ctx, body, theme);
            break;
        case OPS_WIDE_HRV_RECENT:
            draw_hrv_recent(ctx, body, theme);
            break;
        case OPS_FULL_HRV:
            draw_hrv_full(ctx, body, theme);
            break;
        case OPS_FULL_HRV_TUNING:
            draw_hrv_tuning(ctx, body, theme);
            break;
        case OPS_TALL_HRV:
            draw_tall_hrv(ctx, body, theme);
            break;
        case OPS_TALL_HRV_HOURS:
            draw_tall_hrv_hours(ctx, body, theme);
            break;
        case OPS_TALL_HEART_HRV:
            draw_tall_heart_hrv(ctx, body, theme);
            break;
        case OPS_TALL_HRV_STATES:
            draw_tall_hrv_states(ctx, body, theme);
            break;
#endif
        default:
            break;
    }
}

/** @} */
