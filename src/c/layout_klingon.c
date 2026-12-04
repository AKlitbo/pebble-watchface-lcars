/**
 * @file layout_klingon.c
 * @brief The Klingon layouts: Klingon Transporter, Klingon Engineering, and Klingon Stardate. Each one's
 * panel grid, the chrome it draws over its frame, where its text goes, the text slots it builds, and its
 * spec.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_klingon.h"

#include <string.h>

#include "draw/fonts.h"
#include "settings_schema.h"
#include "ui/readouts.h"
#include "theme/theme.h"
#include "widgets/widgets.h"
#include "widgets/panels.h"
#include "io/stores/system_store.h"

// Klingon Engineering's panels: Engineering's column of six, down the right beside the tall hexagon, or
// down the left when mirrored. layout_klingon_place_grids puts the column on its side
static OpsGrid s_klingon_engineering_grid = {
    .cols = 1,
    .rows = 6,
    .col_x = {KLINGON_ENGINEERING_COL},
    .col_right = {KLINGON_ENGINEERING_R},
    .row_y = {KLINGON_ENGINEERING_ROW_0, KLINGON_ENGINEERING_ROW_0 + KLINGON_ENGINEERING_ROW_PITCH, KLINGON_ENGINEERING_ROW_0 + 2 * KLINGON_ENGINEERING_ROW_PITCH, KLINGON_ENGINEERING_ROW_0 + 3 * KLINGON_ENGINEERING_ROW_PITCH,
              KLINGON_ENGINEERING_ROW_0 + 4 * KLINGON_ENGINEERING_ROW_PITCH, KLINGON_ENGINEERING_ROW_0 + 5 * KLINGON_ENGINEERING_ROW_PITCH},
    .bottom = KLINGON_ENGINEERING_ROW_0 + 6 * KLINGON_ENGINEERING_ROW_PITCH,
};

// Klingon Transporter's six panels, two columns of three between its gauges. it has no mirrored frame either
static OpsGrid s_klingon_transporter_grid = {
    .cols = 2,
    .rows = KLINGON_TRANSPORTER_ROWS,
    .col_x = {KLINGON_TRANSPORTER_COL_L, KLINGON_TRANSPORTER_COL_R},
    .col_right = {KLINGON_TRANSPORTER_R_L, KLINGON_TRANSPORTER_R_R},
    .row_y = {KLINGON_TRANSPORTER_ROW_TOP, KLINGON_TRANSPORTER_ROW_TOP + KLINGON_TRANSPORTER_ROW_PITCH, KLINGON_TRANSPORTER_ROW_TOP + 2 * KLINGON_TRANSPORTER_ROW_PITCH},
    .bottom = KLINGON_TRANSPORTER_BOTTOM,
};

// Klingon Stardate's four panels, two columns of two under the clock. they sit in the middle of the face,
// clear of the elbows on either side, so they stay where they are when the frame is mirrored
static OpsGrid s_klingon_stardate_grid = {
    .cols = 2,
    .rows = 2,
    .col_x = {KLINGON_TRANSPORTER_COL_L, KLINGON_TRANSPORTER_COL_R},
    .col_right = {KLINGON_TRANSPORTER_R_L, KLINGON_STARDATE_R_R},
    .row_y = {KLINGON_STARDATE_ROW_TOP, KLINGON_STARDATE_ROW_TOP + KLINGON_STARDATE_ROW_PITCH},
    .bottom = KLINGON_STARDATE_BOTTOM,
};

/**
 * @brief Where something on a Klingon layout's right side sits, given its place on the left side.
 *
 * @param box Its place on the left side.
 * @return The same place mirrored onto the right side.
 */
static inline GRect klingon_right(GRect box)
{
    box.origin.x = 200 - box.origin.x - box.size.w;
    return box;
}

void layout_klingon_place_grids(void)
{
    GRect klingon_col = layout_on_rail(GRect(KLINGON_ENGINEERING_COL, 0, KLINGON_ENGINEERING_R - KLINGON_ENGINEERING_COL, 0));

    s_klingon_engineering_grid.col_x[0] = klingon_col.origin.x;
    s_klingon_engineering_grid.col_right[0] = klingon_col.origin.x + klingon_col.size.w;
}

/**
 * @brief Draw a Klingon slat gauge: its word over the top, its slats, and its reading under them.
 *
 * @param ctx The graphics context.
 * @param id The OpsId the gauge is set to.
 * @param word Where its word goes.
 * @param reading Where its reading goes.
 * @param top The row its slats start on.
 * @param bottom The row they end on.
 * @param right Whether it is down the right side, so its slats lean the other way.
 */
static void draw_slat_gauge(GContext *ctx, uint8_t id, GRect word, GRect reading, int top, int bottom, bool right)
{
    PanelGauge gauge;
    panels_gauge(id, true, &gauge);

    GFont font = fonts_get(FONT_ANTONIO_10);
    int slat_x = right ? 200 - KLINGON_SLAT_X - KLINGON_SLAT_W - 2 : KLINGON_SLAT_X;
    KlingonColours colours = klingon_colours_for_theme(stardate_active_theme());

    graphics_context_set_text_color(ctx, colours.word);
    graphics_draw_text(ctx, gauge.word, font, word, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
    widgets_draw_slats(ctx, slat_x, top, bottom, right ? -KLINGON_SLAT_LEAN : KLINGON_SLAT_LEAN, gauge.pct);
    graphics_context_set_text_color(ctx, colours.reading);
    graphics_draw_text(ctx, gauge.text, font, reading, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
}

/**
 * @brief Draw one of the Klingon layouts' state blocks at the end of the foot: filled in the theme's
 * block colour with a black word while its state is on, and an outline with a dim word while it is off. The end beside the strip is
 * slanted to run the same way as the triangle next to it, rising from bottom left to top right.
 *
 * @param ctx The graphics context.
 * @param box Where the block sits.
 * @param right Whether it is the right end's.
 * @param word LINK or QUIET.
 * @param on Whether that state is on.
 */
static void draw_klingon_state(GContext *ctx, GRect box, bool right, const char *word, bool on)
{
    int x = box.origin.x;
    int y = box.origin.y;
    int r = x + box.size.w - 1;
    int b = y + box.size.h - 1;
    int slant = KLINGON_STATE_SLANT;
    GPoint left_lean[4] = {GPoint(x, y), GPoint(r, y), GPoint(r - slant, b), GPoint(x, b)};
    GPoint right_lean[4] = {GPoint(x + slant, y), GPoint(r, y), GPoint(r, b), GPoint(x, b)};
    GPathInfo info = {.num_points = 4, .points = right ? right_lean : left_lean};
    GPath *path = gpath_create(&info);
    KlingonColours colours = klingon_colours_for_theme(stardate_active_theme());

    if (on)
    {
        graphics_context_set_fill_color(ctx, colours.block);
        gpath_draw_filled(ctx, path);
    }
    else
    {
        graphics_context_set_stroke_color(ctx, colours.off);
        gpath_draw_outline(ctx, path);
    }

    gpath_destroy(path);
    graphics_context_set_text_color(ctx, on ? GColorBlack : colours.off);
    // the word is centred on the block's middle, which the slant moves toward the strip by half itself
    int lean = right ? slant / 2 : -slant / 2;
    graphics_draw_text(ctx, word, fonts_get(FONT_ANTONIO_10),
                       GRect(x + lean, y + KLINGON_STATE_DROP, box.size.w, box.size.h),
                       GTextOverflowModeFill, GTextAlignmentCenter, NULL);
}

/**
 * @brief Draw the AM/PM over the clock's colon, in a black tab that breaks the hexagon's top edge, with
 * its top and sides outlined in the hexagon's colour. The colon moves with the hours, since 08 is wider
 * than 10, so the hours are measured to find it. Klingon Transporter and Klingon Stardate both draw it,
 * and the tab moves down with the clock's box, so it sits the same way on each layout's hexagon.
 *
 * @param ctx The graphics context.
 * @param colours The theme's Klingon colours.
 * @param time The clock's box, which centres the time across it.
 */
static void draw_klingon_meridiem_tab(GContext *ctx, KlingonColours colours, GRect time)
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
    int left = colon_cx - word_w / 2 - KLINGON_TRANSPORTER_TAB_PAD;
    int right = colon_cx + (word_w + 1) / 2 + KLINGON_TRANSPORTER_TAB_PAD;
    int drop = time.origin.y - KLINGON_TRANSPORTER_TIME.origin.y;
    int top = KLINGON_TRANSPORTER_TAB_TOP + drop;
    int bottom = KLINGON_TRANSPORTER_TAB_BOTTOM + drop;

    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, GRect(left, top, right - left + 1, bottom - top + 1), 0, GCornerNone);
    graphics_context_set_stroke_color(ctx, colours.frame);
    graphics_draw_line(ctx, GPoint(left, top), GPoint(right, top));
    graphics_draw_line(ctx, GPoint(left, top), GPoint(left, bottom));
    graphics_draw_line(ctx, GPoint(right, top), GPoint(right, bottom));

    graphics_context_set_text_color(ctx, colours.clock);
    graphics_draw_text(ctx, marker, small, GRect(left, KLINGON_TRANSPORTER_MERIDIEM_TOP + drop, right - left + 1, 12),
                       GTextOverflowModeFill, GTextAlignmentCenter, NULL);
}

/**
 * @brief Draw the black box Klingon Engineering's AM/PM sits in, outlined in the word colour, so the
 * grid behind it never runs through the word. The word itself is its text zone, drawn over the box.
 *
 * @param ctx The graphics context.
 * @param colours The theme's Klingon colours.
 */
static void draw_klingon_engineering_meridiem_box(GContext *ctx, KlingonColours colours)
{
    char marker[4];
    readout_meridiem(marker, sizeof(marker));

    if (!marker[0] || layout_clock_is_beats())
    {
        return;
    }

    GRect zone = layout_on_rail(KLINGON_ENGINEERING_MERIDIEM);
    int word_w = graphics_text_layout_get_content_size(marker, fonts_get(FONT_ANTONIO_10), GRect(0, 0, 200, 20),
                                                       GTextOverflowModeFill, GTextAlignmentLeft).w;

    // the word's measured width carries a blank column after its last letter, so the box is fitted to
    // the letters themselves, from where the zone starts the word to that last lit column
    int first = zone.origin.x + (zone.size.w - word_w) / 2;
    int last = first + word_w - 2;
    GRect box = GRect(first - KLINGON_ENGINEERING_BOX_PAD, KLINGON_ENGINEERING_BOX_TOP,
                      last - first + 2 * KLINGON_ENGINEERING_BOX_PAD + 1, KLINGON_ENGINEERING_BOX_BOTTOM - KLINGON_ENGINEERING_BOX_TOP + 1);

    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, box, 0, GCornerNone);
    graphics_context_set_stroke_color(ctx, colours.word);
    graphics_draw_rect(ctx, box);
}

/**
 * @brief Draw the latitude beside the crown, small and in the theme's reading colour, on the side away
 * from the rail. A mirrored frame has its crown left of centre, so the latitude sits before it.
 *
 * @param ctx The graphics context.
 */
static void draw_klingon_lat(GContext *ctx)
{
    char text[24];

    graphics_context_set_text_color(ctx, klingon_colours_for_theme(stardate_active_theme()).reading);
    readout_lat(text, sizeof(text));
    graphics_draw_text(ctx, text, fonts_get(FONT_ANTONIO_10), layout_on_rail(KLINGON_LAT), GTextOverflowModeFill,
                       layout_rail_right() ? GTextAlignmentLeft : GTextAlignmentRight, NULL);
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
    GRect date = layout_on_rail(KLINGON_DATE);
    GTextAlignment align = layout_rail_right() ? GTextAlignmentLeft : GTextAlignmentRight;

    char text[24];
    GFont font = fonts_get(FONT_ANTONIO_10);

    graphics_context_set_text_color(ctx, klingon_colours_for_theme(stardate_active_theme()).reading);
    readout_date(text, sizeof(text));

    // a long date is cut to what fits rather than wrapped, so it never reaches the crown. Antonio here
    // carries no ellipsis, so the cut is plain, and a space left at the end goes with it
    size_t len = strlen(text);

    while (len > 0 && (graphics_text_layout_get_content_size(text, font, GRect(0, 0, 200, 20), GTextOverflowModeFill,
                                                             GTextAlignmentLeft).w > KLINGON_DATE.size.w ||
                       text[len - 1] == ' '))
    {
        text[--len] = '\0';
    }

    graphics_draw_text(ctx, text, font, date, GTextOverflowModeFill, align, NULL);
    draw_klingon_lat(ctx);
}

/**
 * @brief Draw the Klingon layouts' foot: the phone link and Quiet Time in blocks at each end of it.
 *
 * @param ctx The graphics context.
 * @param drop How many rows lower than Klingon Transporter's the layout's foot sits.
 */
static void draw_klingon_foot(GContext *ctx, int drop)
{
    GRect link = KLINGON_LINK;
    link.origin.y += drop;

    draw_klingon_state(ctx, link, false, "LINK", system_store_bluetooth());
    draw_klingon_state(ctx, klingon_right(link), true, "QUIET", quiet_time_is_active());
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
    draw_slat_gauge(ctx, lcars_gauge_left(), KLINGON_TRANSPORTER_WORD, KLINGON_TRANSPORTER_READING, KLINGON_SLAT_TOP, KLINGON_SLAT_BOTTOM, false);
    draw_slat_gauge(ctx, lcars_gauge_right(), klingon_right(KLINGON_TRANSPORTER_WORD), klingon_right(KLINGON_TRANSPORTER_READING),
                    KLINGON_SLAT_TOP, KLINGON_SLAT_BOTTOM, true);
    draw_klingon_meridiem_tab(ctx, klingon_colours_for_theme(stardate_active_theme()), KLINGON_TRANSPORTER_TIME);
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
    draw_slat_gauge(ctx, lcars_engineering_core(), layout_on_rail(KLINGON_ENGINEERING_WORD), layout_on_rail(KLINGON_ENGINEERING_READING),
                    KLINGON_ENGINEERING_SLAT_TOP, KLINGON_ENGINEERING_SLAT_BOTTOM, layout_rail_right());
    draw_klingon_engineering_meridiem_box(ctx, klingon_colours_for_theme(stardate_active_theme()));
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

/**
 * @brief Draw Klingon Stardate's battery ladder: its bars, lit from the bottom for the battery and dark
 * above it, against the strut in the corner by the date. Each row of a bar shifts with the strut, so the
 * bars lean the way it does. With the rail down the right the strut is flipped across the face, and so
 * are the bars.
 *
 * @param ctx The graphics context.
 */
static void draw_klingon_ladder(GContext *ctx)
{
    int lit = widgets_lit_cells(system_store_battery(), KLINGON_LADDER_DASHES);

    for (int n = 0; n < KLINGON_LADDER_DASHES; n++)
    {
        // n counts from the bottom bar, the way the lit ones fill
        int y = KLINGON_LADDER_TOP + (KLINGON_LADDER_DASHES - 1 - n) * KLINGON_LADDER_PITCH;

        graphics_context_set_fill_color(ctx, widgets_slat_colour(n, lit));

        for (int row = y; row < y + KLINGON_LADDER_DASH_H; row++)
        {
            graphics_fill_rect(ctx, layout_on_rail(GRect(ladder_row_x(row), row, KLINGON_LADDER_DASH_W, 1)), 0, GCornerNone);
        }
    }
}

/**
 * @brief Klingon Stardate's chrome: the latitude beside the crown, the battery ladder, the AM/PM's tab
 * over the colon, and the foot. The frame image carries the rest.
 *
 * @param ctx The graphics context.
 */
static void klingon_stardate_chrome(GContext *ctx)
{
    draw_klingon_lat(ctx);
    draw_klingon_ladder(ctx);
    draw_klingon_meridiem_tab(ctx, klingon_colours_for_theme(stardate_active_theme()), KLINGON_STARDATE_TIME);
    draw_klingon_foot(ctx, KLINGON_STARDATE_FOOT_DROP);
}

/**
 * @brief Put the clock in a Klingon hexagon in Antonio 62 and the theme's clock colour. Any AM/PM is
 * drawn with the chrome, above the colon, so its own zone takes no room.
 *
 * @param time The clock's box.
 */
static void place_klingon_hexagon_clock(GRect time)
{
    GColor clock = klingon_colours_for_theme(stardate_active_theme()).clock;

    layout_zones[ZONE_TIME].color = clock;
    layout_zones[ZONE_MERIDIEM].color = clock;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;
    layout_set_clock(time, FONT_ANTONIO_62, GRectZero);
}

/**
 * @brief Klingon Transporter's places: the clock inside the hexagon in the theme's clock colour. Any
 * AM/PM is drawn with its chrome, above the colon.
 * Its date, latitude, and gauges are drawn with its chrome.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn with its chrome.
 */
static void place_klingon_transporter(int clock_cell, int date_cell)
{
    place_klingon_hexagon_clock(KLINGON_TRANSPORTER_TIME);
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
    const GRect dates[4] = {KLINGON_STARDATE_DATE_24, KLINGON_STARDATE_DATE_20, KLINGON_STARDATE_DATE_16,
                            KLINGON_STARDATE_DATE_14};

    place_klingon_hexagon_clock(KLINGON_STARDATE_TIME);
    layout_set_date(fonts, dates);
    layout_zones[ZONE_DATE].color = klingon_colours_for_theme(stardate_active_theme()).reading;
}

/**
 * @brief Klingon Engineering's places: the hours over the minutes in the tall hexagon with the AM or PM
 * between them, the hours in the theme's clock colour and the minutes in its word colour.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn with its chrome.
 */
static void place_klingon_engineering(int clock_cell, int date_cell)
{
    KlingonColours colours = klingon_colours_for_theme(stardate_active_theme());

    layout_zones[ZONE_TIME].color = colours.clock;
    layout_zones[ZONE_MERIDIEM].color = colours.clock;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;

    if (layout_clock_is_beats())
    {
        layout_set_clock(layout_on_rail(KLINGON_ENGINEERING_BEATS), FONT_ANTONIO_62, layout_on_rail(KLINGON_ENGINEERING_BEATS_WORD));
    }
    else
    {
        layout_set_clock(layout_on_rail(KLINGON_ENGINEERING_HOURS), FONT_ANTONIO_100, layout_on_rail(KLINGON_ENGINEERING_MERIDIEM));
    }

    layout_zones[ZONE_MINUTES].rect = layout_on_rail(KLINGON_ENGINEERING_MINUTES);
    layout_zones[ZONE_MINUTES].color = colours.word;
}

/**
 * @brief Klingon Stardate's text slots: the date at the top, then the clock and the cells the way
 * Transporter builds them. Its latitude is part of its chrome.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @param clock Unused, since its clock always shows.
 * @param date Unused, since its date always shows.
 * @return The next free slot.
 */
static uint8_t build_klingon_stardate(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_DATE], .text = readout_date};
    return layout_build_transporter(out, i, clock, date);
}

/**
 * @brief Klingon Engineering's text slots: the stacked clock and the cells. Its date and power core are
 * part of its chrome.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @param clock Unused, since its clock always shows.
 * @param date Unused, since its date is part of its chrome.
 * @return The next free slot.
 */
static uint8_t build_klingon_engineering(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_TIME],     .text = layout_hours_text};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MINUTES],  .text = layout_minutes_text};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MERIDIEM], .text = layout_engineering_meridiem_text};
    return layout_add_cells(out, i);
}

// Klingon Transporter shares Transporter's two gauges, and its clock and cells build the way
// Transporter's do
const LayoutSpec layout_klingon_transporter = {
    .grids = &s_klingon_transporter_grid, .areas = 1, .pick = lcars_slot_klingon_transporter, .angular = true, .theme_text = true,
    .shows_gauge = layout_transporter_shows_gauge, .chrome = klingon_transporter_chrome, .place = place_klingon_transporter,
    .build = layout_build_transporter,
};

// Klingon Engineering shares Engineering's six picks and its power core pick
const LayoutSpec layout_klingon_engineering = {
    .grids = &s_klingon_engineering_grid, .areas = 1, .pick = lcars_slot_engineering, .angular = true,
    .theme_text = true, .big_font = RESOURCE_ID_FONT_ANTONIO_80, .shows_gauge = layout_engineering_shows_gauge,
    .chrome = klingon_engineering_chrome, .place = place_klingon_engineering, .build = build_klingon_engineering,
};

// Klingon Stardate shares the Stardate layout's four picks
const LayoutSpec layout_klingon_stardate = {
    .grids = &s_klingon_stardate_grid, .areas = 1, .pick = layout_stardate_pick, .angular = true, .theme_text = true,
    .chrome = klingon_stardate_chrome, .place = place_klingon_stardate, .build = build_klingon_stardate,
};
