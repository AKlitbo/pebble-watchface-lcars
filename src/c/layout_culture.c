/**
 * @file layout_culture.c
 * @brief What the Klingon and Romulan layouts draw and place the same way: the LINK and QUIET blocks,
 * the latitude and the date on the top row, the slat gauges, the battery ladder, the AM/PM's tab and
 * box, the clock in its shape, the stacked clock, and the text slots of a layout with the date over the
 * clock. Each culture's file puts these together with its own pieces.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_culture.h"
#include "settings_schema.h"

#include <string.h>

#include "draw/fonts.h"
#include "draw/text.h"
#include "ui/readouts.h"
#include "widgets/widgets.h"
#include "widgets/panels.h"
#include "io/stores/system_store.h"

void layout_culture_draw_state(GContext *ctx, GRect box, bool slant_left, bool slant_right, int drop, const char *word,
                               bool on)
{
    int x = box.origin.x;
    int y = box.origin.y;
    int r = x + box.size.w - 1;
    int b = y + box.size.h - 1;
    int slant = CULTURE_STATE_SLANT;
    GPoint points[4] = {GPoint(slant_left ? x + slant : x, y), GPoint(r, y), GPoint(slant_right ? r - slant : r, b),
                        GPoint(x, b)};
    GPathInfo info = {.num_points = 4, .points = points};
    GPath *path = gpath_create(&info);
    CultureColours colours = layout_colours();

    // a heap too full to make the path leaves the block out for this paint, though its word still shows
    if (path && on)
    {
        graphics_context_set_fill_color(ctx, colours.block);
        gpath_draw_filled(ctx, path);
    }
    else if (path)
    {
        graphics_context_set_stroke_color(ctx, colours.off);
        gpath_draw_outline(ctx, path);
    }

    if (path)
    {
        gpath_destroy(path);
    }

    // the word is centred on the block's middle, which a slanted left end moves right by half the slant
    // and a slanted right end moves left by the same
    int lean = ((int)slant_left - (int)slant_right) * slant / 2;
    text_put(ctx, word, FONT_ANTONIO_10, GRect(x + lean, y + drop, box.size.w, box.size.h), GTextAlignmentCenter,
             on ? GColorBlack : colours.off_word);
}

/**
 * @brief Cuts a coordinate to two decimals, so 33-440 reads 33-44. The phone sends three, which the
 * culture readouts have no room for at Antonio 10, and two still place the watch to within a kilometre.
 *
 * @param text The coordinate as the phone sent it, cut in place.
 */
static void two_decimals(char *text)
{
    // the fraction follows the last dash, and a dash at the very start is the minus sign
    char *dash = strrchr(text + 1, '-');

    if (dash && strlen(dash + 1) > 2)
    {
        dash[3] = '\0';
    }
}

void layout_culture_coordinate(char *out, size_t size, bool latitude)
{
    if (latitude)
    {
        readout_lat(out, size);
    }
    else
    {
        readout_lon(out, size);
    }

    two_decimals(out);
}

void layout_culture_draw_lat(GContext *ctx, bool centred)
{
    char text[24];
    GTextAlignment align = lcars_rail_right() ? GTextAlignmentLeft : GTextAlignmentRight;

    layout_culture_coordinate(text, sizeof(text), true);
    text_put(ctx, text, FONT_ANTONIO_10, layout_on_rail(CULTURE_LAT), centred ? GTextAlignmentCenter : align,
             layout_colours().reading);
}

void layout_culture_draw_date(GContext *ctx, GRect box, GTextAlignment align, GColor colour)
{
    char text[24];

    readout_date(text, sizeof(text));

    // a long date is cut to what fits rather than wrapped, so it never reaches past its place. Antonio
    // here carries no ellipsis, so the cut is plain, and a space left at the end goes with it
    size_t len = strlen(text);

    while (len > 0 && (text_width(text, FONT_ANTONIO_10, 20) > box.size.w || text[len - 1] == ' '))
    {
        text[--len] = '\0';
    }

    text_put(ctx, text, FONT_ANTONIO_10, box, align, colour);
}

void layout_culture_draw_foot(GContext *ctx, const SquareCulture *culture, int drop)
{
    GRect link = culture->link;
    GRect quiet = culture->quiet;
    bool outer = culture->foot_slants;

    link.origin.y += drop;
    quiet.origin.y += drop;

    layout_culture_draw_state(ctx, link, outer, true, culture->word_drop, "LINK", system_store_bluetooth());
    layout_culture_draw_state(ctx, quiet, true, outer, culture->word_drop, "QUIET", quiet_time_is_active());
}

/**
 * @brief Draws a culture's top row: the date before the crown and the latitude after it. A mirrored frame
 * has its crown left of centre, so the two change sides.
 *
 * @param ctx The graphics context.
 * @param culture What sets the culture apart.
 */
static void draw_top(GContext *ctx, const SquareCulture *culture)
{
    GRect date = layout_on_rail(culture->date);
    GTextAlignment align = lcars_rail_right() ? GTextAlignmentLeft : GTextAlignmentRight;

    layout_culture_draw_date(ctx, date, culture->date_tile ? GTextAlignmentCenter : align,
                             culture->date_tile ? GColorBlack : layout_colours().reading);
    layout_culture_draw_lat(ctx, culture->date_tile);
}

/**
 * @brief Draws a slat gauge: its word over the top, its slats lit from the bottom, and its reading under
 * them.
 *
 * @param ctx The graphics context.
 * @param culture What sets the culture apart.
 * @param place Where the gauge sits down the left.
 * @param id The OpsId it is set to.
 * @param right Whether it is down the right side instead, where it is flipped and its slats lean the other way.
 */
static void draw_gauge(GContext *ctx, const SquareCulture *culture, const SlatGauge *place, uint8_t id, bool right)
{
    GRect word = right ? layout_mirrored(place->word) : place->word;
    GRect reading = right ? layout_mirrored(place->reading) : place->reading;
    PanelGauge gauge;
    panels_gauge(id, true, &gauge);

    int slat_x = right ? PBL_DISPLAY_WIDTH - CULTURE_SLAT_X - CULTURE_SLAT_W - 2 : CULTURE_SLAT_X;
    CultureColours colours = layout_colours();

    // a word wider than its place, such as WEEK beside a Romulan bracket, grows toward the face rather
    // than wrapping to its first letter. black goes behind it, so a frame line it crosses breaks round it
    int word_w = text_width(gauge.word, FONT_ANTONIO_10, 20);

    if (word_w > word.size.w)
    {
        int grow = word_w - word.size.w;

        word.origin.x -= right ? grow : 0;
        word.size.w += grow;
        graphics_context_set_fill_color(ctx, GColorBlack);
        graphics_fill_rect(ctx, word, 0, GCornerNone);
    }

    text_put(ctx, gauge.word, FONT_ANTONIO_10, word, GTextAlignmentCenter, colours.word);
    widgets_draw_slats(ctx, slat_x, place->top, place->bottom, CULTURE_SLAT_W, right, culture->slat_lean, gauge.pct);
    text_put(ctx, gauge.text, FONT_ANTONIO_10, reading, GTextAlignmentCenter, colours.reading);
}

void layout_culture_draw_meridiem_tab(GContext *ctx, GRect time)
{
    char marker[4];
    char clock[12];
    readout_meridiem(marker, sizeof(marker));
    readout_time(clock, sizeof(clock));
    const char *colon = strchr(clock, ':');

    if (!marker[0] || !colon || (size_t)(colon - clock) >= sizeof(clock))
    {
        return;
    }

    char hours[12];
    size_t len = (size_t)(colon - clock);
    memcpy(hours, clock, len);
    hours[len] = '\0';

    int clock_w = text_width(clock, FONT_ANTONIO_62, 80);
    int hours_w = text_width(hours, FONT_ANTONIO_62, 80);
    int colon_w = text_width(":", FONT_ANTONIO_62, 80);
    int colon_cx = time.origin.x + time.size.w / 2 - clock_w / 2 + hours_w + colon_w / 2;

    int word_w = text_width(marker, FONT_ANTONIO_10, 80);
    int left = colon_cx - word_w / 2 - CULTURE_TRANSPORTER_TAB_PAD;
    int right = colon_cx + (word_w + 1) / 2 + CULTURE_TRANSPORTER_TAB_PAD;
    int drop = time.origin.y - CULTURE_TRANSPORTER_TIME.origin.y;
    int top = CULTURE_TRANSPORTER_TAB_TOP + drop;
    int bottom = CULTURE_TRANSPORTER_TAB_BOTTOM + drop;
    CultureColours colours = layout_colours();

    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, GRect(left, top, right - left + 1, bottom - top + 1), 0, GCornerNone);
    graphics_context_set_stroke_color(ctx, colours.frame);
    graphics_draw_line(ctx, GPoint(left, top), GPoint(right, top));
    graphics_draw_line(ctx, GPoint(left, top), GPoint(left, bottom));
    graphics_draw_line(ctx, GPoint(right, top), GPoint(right, bottom));

    text_put(ctx, marker, FONT_ANTONIO_10, GRect(left, CULTURE_TRANSPORTER_MERIDIEM_TOP + drop, right - left + 1, 12),
             GTextAlignmentCenter, colours.clock);
}

void layout_culture_draw_meridiem_box(GContext *ctx, GRect word, int top, int bottom)
{
    char marker[4];
    readout_meridiem(marker, sizeof(marker));

    if (!marker[0] || layout_clock_is_beats())
    {
        return;
    }

    GRect zone = layout_on_rail(word);
    int word_w = text_width(marker, FONT_ANTONIO_10, 20);

    // the word's measured width carries a blank column after its last letter, so the box is fitted to
    // the letters themselves, from where the zone starts the word to that last lit column
    int first = zone.origin.x + (zone.size.w - word_w) / 2;
    int last = first + word_w - 2;
    GRect box = GRect(first - CULTURE_ENGINEERING_BOX_PAD, top, last - first + 2 * CULTURE_ENGINEERING_BOX_PAD + 1,
                      bottom - top + 1);

    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, box, 0, GCornerNone);
    graphics_context_set_stroke_color(ctx, layout_colours().word);
    graphics_draw_rect(ctx, box);
}

void layout_culture_transporter_chrome(GContext *ctx, const SquareCulture *culture)
{
    draw_top(ctx, culture);
    draw_gauge(ctx, culture, &culture->transporter, lcars_gauge_left(), false);
    draw_gauge(ctx, culture, &culture->transporter, lcars_gauge_right(), true);
    layout_culture_draw_meridiem_tab(ctx, CULTURE_TRANSPORTER_TIME);
    layout_culture_draw_foot(ctx, culture, 0);
}

void layout_culture_engineering_chrome(GContext *ctx, const SquareCulture *culture)
{
    draw_top(ctx, culture);
    draw_gauge(ctx, culture, &culture->engineering, lcars_engineering_core(), lcars_rail_right());
    layout_culture_draw_meridiem_box(ctx, CULTURE_ENGINEERING_MERIDIEM, CULTURE_ENGINEERING_BOX_TOP,
                                     CULTURE_ENGINEERING_BOX_BOTTOM);
    layout_culture_draw_foot(ctx, culture, culture->engineering_foot_drop);
}

/**
 * @brief Dims one of the frame's blocks, for a state that is off.
 *
 * It goes over what is already on the screen, so it runs before anything is drawn on the block. The
 * block's slanted edges are smoothed with shades of their own, so a pixel right beside it dims with it.
 *
 * @param ctx The graphics context.
 * @param block A box round the block with the rail on the left.
 * @param side Where the block starts on a row, or NULL for its box's edge.
 * @param word A box with the rail on the left whose middle is on the block.
 */
static void dim_block(GContext *ctx, GRect block, int (*side)(int row), GRect word)
{
    GRect on_screen = layout_on_rail(word);
    GPoint middle = grect_center_point(&on_screen);
    uint8_t lit = stardate_frame_colour(middle.x, middle.y);
    uint8_t unlit = layout_colours().unlit.argb;
    GBitmap *screen = graphics_capture_frame_buffer(ctx);

    if (!screen)
    {
        return;
    }

    // the smoothed edges go first, while the block still has the colour they are found by. an edge pixel
    // that touches nothing of the block belongs to the border and stays as it is
    for (int pass = 0; pass < 2; pass++)
    {
        for (int y = block.origin.y; y < block.origin.y + block.size.h; y++)
        {
            GBitmapDataRowInfo over = gbitmap_get_data_row_info(screen, y - 1);
            GBitmapDataRowInfo row = gbitmap_get_data_row_info(screen, y);
            GBitmapDataRowInfo under = gbitmap_get_data_row_info(screen, y + 1);

            int left = side ? side(y) : block.origin.x;
            GRect run = layout_on_rail(GRect(left, y, block.origin.x + block.size.w - left, 1));

            for (int x = run.origin.x; x < run.origin.x + run.size.w; x++)
            {
                if (x <= row.min_x || x >= row.max_x)
                {
                    continue;
                }

                bool on_block = row.data[x] == lit;
                bool beside = row.data[x - 1] == lit || row.data[x + 1] == lit ||
                              (x >= over.min_x && x <= over.max_x && over.data[x] == lit) ||
                              (x >= under.min_x && x <= under.max_x && under.data[x] == lit);
                bool edge = !on_block && beside && row.data[x] != GColorBlackARGB8;

                if (pass == 0 ? edge : on_block)
                {
                    row.data[x] = unlit;
                }
            }
        }
    }

    graphics_release_frame_buffer(ctx, screen);
}

/// a lamp's rows, the same nine as Antonio 10's capitals, which start this far into their box
#define LAMP_ROWS 9
#define LAMP_WORD_DROP 1

/**
 * @brief Fills a lamp's triangle a row at a time, since a path fill leaves out the pixels on its right edge
 * and would lean it to one side. It widens a pixel either side every two rows from a one pixel tip.
 *
 * @param ctx The graphics context.
 * @param middle Its middle column with the rail on the left.
 * @param top The lamp's first row.
 * @param up Whether it points up.
 * @param inset 0 for the whole triangle, or 1 for the part inside its outline.
 * @param colour Its colour.
 */
static void fill_lamp(GContext *ctx, int middle, int top, bool up, int inset, GColor colour)
{
    graphics_context_set_fill_color(ctx, colour);

    for (int step = inset; step < LAMP_ROWS - inset; step++)
    {
        int reach = inset ? (step - 1) / 2 : (step + 1) / 2;
        int row = up ? top + step : top + LAMP_ROWS - 1 - step;

        graphics_fill_rect(ctx, layout_on_rail(GRect(middle - reach, row, 2 * reach + 1, 1)), 0, GCornerNone);
    }
}

void layout_culture_draw_lamp(GContext *ctx, GRect block, int (*side)(int row), int middle, bool up, const char *word,
                              GRect word_box, bool on)
{
    int top = word_box.origin.y + LAMP_WORD_DROP;

    if (!on)
    {
        dim_block(ctx, block, side, word_box);
    }

    fill_lamp(ctx, middle, top, up, 0, GColorBlack);

    if (on)
    {
        fill_lamp(ctx, middle, top, up, 1, layout_colours().top);
    }

    text_put(ctx, word, FONT_ANTONIO_10, layout_on_rail(word_box), GTextAlignmentCenter,
             on ? GColorBlack : layout_colours().word);
}

void layout_culture_draw_ladder(GContext *ctx, const LadderSpec *ladder)
{
    int lit = widgets_lit_cells(system_store_battery(), ladder->count);

    for (int n = 0; n < ladder->count; n++)
    {
        // n counts from the bottom bar, the way the lit ones fill
        int y = ladder->top + (ladder->count - 1 - n) * ladder->pitch;

        graphics_context_set_fill_color(ctx, widgets_slat_colour(n, lit));

        for (int row = y; row < y + ladder->h; row++)
        {
            int w = ladder->row_w ? ladder->row_w(row) : ladder->w;

            graphics_fill_rect(ctx, layout_on_rail(GRect(ladder->row_x(row), row, w, 1)), 0, GCornerNone);
        }
    }
}

void layout_culture_place_clock(GRect time, GRect meridiem)
{
    GColor clock = layout_colours().clock;

    layout_zones[ZONE_TIME].color = clock;
    layout_zones[ZONE_MERIDIEM].color = clock;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;
    layout_set_clock(time, FONT_ANTONIO_62, meridiem);
}

void layout_culture_place_transporter(int clock_cell, int date_cell)
{
    layout_culture_place_clock(CULTURE_TRANSPORTER_TIME, GRectZero);
}

void layout_culture_place_engineering(int clock_cell, int date_cell)
{
    static const StackedClock boxes = {
        .hours = CULTURE_ENGINEERING_HOURS, .meridiem = CULTURE_ENGINEERING_MERIDIEM, .minutes = CULTURE_ENGINEERING_MINUTES,
        .beats = CULTURE_ENGINEERING_BEATS, .beats_word = CULTURE_ENGINEERING_BEATS_WORD,
    };

    layout_place_stacked_clock(&boxes);
}

uint8_t layout_culture_build_stardate(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_DATE], .text = readout_date};
    return layout_build_transporter(out, i, clock, date);
}

void layout_culture_place_tactical(int clock_cell, int date_cell)
{
    CultureColours colours = layout_colours();

    layout_place_clock_and_date(clock_cell, date_cell);
    layout_zones[ZONE_TIME].color = colours.clock;
    layout_zones[ZONE_MERIDIEM].color = colours.clock;
    layout_zones[ZONE_DATE].color = colours.reading;
}

uint8_t layout_culture_build_tactical(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    return layout_build_tactical(out, i, clock, date, false);
}

void layout_culture_draw_coords(GContext *ctx, GRect lat, GRect lon, GTextAlignment align)
{
    char text[24];
    GColor colour = layout_colours().reading;

    if (lcars_rail_right() && align != GTextAlignmentCenter)
    {
        align = align == GTextAlignmentRight ? GTextAlignmentLeft : GTextAlignmentRight;
    }

    layout_culture_coordinate(text, sizeof(text), true);
    text_put(ctx, text, FONT_ANTONIO_10, layout_on_rail(lat), align, colour);
    layout_culture_coordinate(text, sizeof(text), false);
    text_put(ctx, text, FONT_ANTONIO_10, layout_on_rail(lon), align, colour);
}
