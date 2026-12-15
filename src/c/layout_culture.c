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
    graphics_context_set_text_color(ctx, on ? GColorBlack : colours.off_word);
    // the word is centred on the block's middle, which a slanted left end moves right by half the slant
    // and a slanted right end moves left by the same
    int lean = ((int)slant_left - (int)slant_right) * slant / 2;
    graphics_draw_text(ctx, word, fonts_get(FONT_ANTONIO_10), GRect(x + lean, y + drop, box.size.w, box.size.h),
                       GTextOverflowModeFill, GTextAlignmentCenter, NULL);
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

    graphics_context_set_text_color(ctx, layout_colours().reading);
    layout_culture_coordinate(text, sizeof(text), true);
    graphics_draw_text(ctx, text, fonts_get(FONT_ANTONIO_10), layout_on_rail(CULTURE_LAT), GTextOverflowModeFill,
                       centred ? GTextAlignmentCenter : align, NULL);
}

void layout_culture_draw_date(GContext *ctx, GRect box, GTextAlignment align, GColor colour)
{
    char text[24];
    GFont font = fonts_get(FONT_ANTONIO_10);

    graphics_context_set_text_color(ctx, colour);
    readout_date(text, sizeof(text));

    // a long date is cut to what fits rather than wrapped, so it never reaches past its place. Antonio
    // here carries no ellipsis, so the cut is plain, and a space left at the end goes with it
    size_t len = strlen(text);

    while (len > 0 && (graphics_text_layout_get_content_size(text, font, GRect(0, 0, 200, 20), GTextOverflowModeFill,
                                                             GTextAlignmentLeft).w > box.size.w ||
                       text[len - 1] == ' '))
    {
        text[--len] = '\0';
    }

    graphics_draw_text(ctx, text, font, box, GTextOverflowModeFill, align, NULL);
}

void layout_culture_draw_gauge(GContext *ctx, uint8_t id, GRect word, GRect reading, int top, int bottom, bool right,
                               int lean)
{
    PanelGauge gauge;
    panels_gauge(id, true, &gauge);

    GFont font = fonts_get(FONT_ANTONIO_10);
    int slat_x = right ? PBL_DISPLAY_WIDTH - CULTURE_SLAT_X - CULTURE_SLAT_W - 2 : CULTURE_SLAT_X;
    CultureColours colours = layout_colours();

    // a word wider than its place, such as WEEK beside a Romulan bracket, grows toward the face rather
    // than wrapping to its first letter. black goes behind it, so a frame line it crosses breaks round it
    int word_w = graphics_text_layout_get_content_size(gauge.word, font, GRect(0, 0, 200, 20), GTextOverflowModeFill,
                                                       GTextAlignmentLeft).w;

    if (word_w > word.size.w)
    {
        int grow = word_w - word.size.w;

        word.origin.x -= right ? grow : 0;
        word.size.w += grow;
        graphics_context_set_fill_color(ctx, GColorBlack);
        graphics_fill_rect(ctx, word, 0, GCornerNone);
    }

    graphics_context_set_text_color(ctx, colours.word);
    graphics_draw_text(ctx, gauge.word, font, word, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
    widgets_draw_slats(ctx, slat_x, top, bottom, CULTURE_SLAT_W, right, lean, gauge.pct);
    graphics_context_set_text_color(ctx, colours.reading);
    graphics_draw_text(ctx, gauge.text, font, reading, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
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

    GFont font = fonts_get(FONT_ANTONIO_62);
    GRect room = GRect(0, 0, 200, 80);
    int clock_w = graphics_text_layout_get_content_size(clock, font, room, GTextOverflowModeFill, GTextAlignmentLeft).w;
    int hours_w = graphics_text_layout_get_content_size(hours, font, room, GTextOverflowModeFill, GTextAlignmentLeft).w;
    int colon_w = graphics_text_layout_get_content_size(":", font, room, GTextOverflowModeFill, GTextAlignmentLeft).w;
    int colon_cx = time.origin.x + time.size.w / 2 - clock_w / 2 + hours_w + colon_w / 2;

    GFont small = fonts_get(FONT_ANTONIO_10);
    int word_w = graphics_text_layout_get_content_size(marker, small, room, GTextOverflowModeFill, GTextAlignmentLeft).w;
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

    graphics_context_set_text_color(ctx, colours.clock);
    graphics_draw_text(ctx, marker, small, GRect(left, CULTURE_TRANSPORTER_MERIDIEM_TOP + drop, right - left + 1, 12),
                       GTextOverflowModeFill, GTextAlignmentCenter, NULL);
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
    int word_w = graphics_text_layout_get_content_size(marker, fonts_get(FONT_ANTONIO_10), GRect(0, 0, 200, 20),
                                                       GTextOverflowModeFill, GTextAlignmentLeft).w;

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

void layout_culture_place_stacked_clock(int clock_cell, int date_cell)
{
    CultureColours colours = layout_colours();

    layout_zones[ZONE_TIME].color = colours.clock;
    layout_zones[ZONE_MERIDIEM].color = colours.clock;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;

    if (layout_clock_is_beats())
    {
        layout_set_clock(layout_on_rail(CULTURE_ENGINEERING_BEATS), FONT_ANTONIO_62,
                         layout_on_rail(CULTURE_ENGINEERING_BEATS_WORD));
    }
    else
    {
        layout_set_clock(layout_on_rail(CULTURE_ENGINEERING_HOURS), FONT_ANTONIO_100,
                         layout_on_rail(CULTURE_ENGINEERING_MERIDIEM));
    }

    layout_zones[ZONE_MINUTES].rect = layout_on_rail(CULTURE_ENGINEERING_MINUTES);
    layout_zones[ZONE_MINUTES].color = colours.word;
}

uint8_t layout_culture_build_stardate(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_DATE], .text = readout_date};
    return layout_build_transporter(out, i, clock, date);
}

void layout_culture_place_tactical(int clock_cell, int date_cell)
{
    CultureColours colours = layout_colours();

    layout_place_tactical(clock_cell, date_cell);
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
    GFont font = fonts_get(FONT_ANTONIO_10);

    if (lcars_rail_right() && align != GTextAlignmentCenter)
    {
        align = align == GTextAlignmentRight ? GTextAlignmentLeft : GTextAlignmentRight;
    }

    graphics_context_set_text_color(ctx, layout_colours().reading);
    layout_culture_coordinate(text, sizeof(text), true);
    graphics_draw_text(ctx, text, font, layout_on_rail(lat), GTextOverflowModeFill, align, NULL);
    layout_culture_coordinate(text, sizeof(text), false);
    graphics_draw_text(ctx, text, font, layout_on_rail(lon), GTextOverflowModeFill, align, NULL);
}
