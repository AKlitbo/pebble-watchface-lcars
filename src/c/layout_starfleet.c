/**
 * @file layout_starfleet.c
 * @brief The Starfleet layouts: Stardate, Tactical, Engineering, and Transporter. Each one's panel
 * grids, the chrome it draws over its frame, where its text goes, the text slots it builds, and its spec.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_starfleet.h"

#include "draw/fonts.h"
#include "settings_schema.h"
#include "ui/readouts.h"
#include "theme/theme.h"
#include "widgets/widgets.h"
#include "widgets/panels.h"
#include "io/stores/system_store.h"
#include "system/settings/settings.h"

// Tactical's three grids, the most any Starfleet layout has
#define AREAS_MAX 3

// a grid of two columns of two rows from its first bar, as the Stardate layout and each of
// Tactical's frames hold. the columns are placed on each build, since they follow the rail
#define TACTICAL_GRID(y)                                                       \
    {.cols = 2, .rows = 2, .col_x = {OPS_COL_L, OPS_COL_R},                  \
     .col_right = {OPS_R_L, OPS_R_R}, .row_y = {(y), (y) + TACTICAL_ROW_H},    \
     .bottom = (y) + 2 * TACTICAL_ROW_H}

// the Stardate layout's grid sits under the clock where Tactical's bottom frame grid does
static OpsGrid s_stardate_grid = TACTICAL_GRID(TACTICAL_ROW_BOTTOM);

// Engineering's panels: one column of six rows at the right of the screen, a row apart
#define ENGINEERING_ROW(n) (ENGINEERING_ROW_0 + (n) * ENGINEERING_ROW_PITCH)

static OpsGrid s_engineering_grid = {
    .cols = 1,
    .rows = 6,
    .col_x = {ENGINEERING_COL},
    .col_right = {OPS_R_R},
    .row_y = {ENGINEERING_ROW(0), ENGINEERING_ROW(1), ENGINEERING_ROW(2), ENGINEERING_ROW(3), ENGINEERING_ROW(4), ENGINEERING_ROW(5)},
    .bottom = ENGINEERING_ROW(5) + TACTICAL_ROW_H,
};

static OpsGrid s_tactical_grids[AREAS_MAX] = {
    TACTICAL_GRID(TACTICAL_ROW_TOP),
    TACTICAL_GRID(TACTICAL_ROW_MID),
    TACTICAL_GRID(TACTICAL_ROW_BOTTOM),
};

// Transporter's two grids between its rails, one straight under the other. it has no mirrored frame,
// so these stay where they are rather than being placed on each build
#define TRANSPORTER_GRID(y)                                                                  \
    {.cols = 2, .rows = 2, .col_x = {TRANSPORTER_COL_L, TRANSPORTER_COL_R},                  \
     .col_right = {TRANSPORTER_R_L, TRANSPORTER_R_R}, .row_y = {(y), (y) + TRANSPORTER_ROW_PITCH}, \
     .bottom = (y) + 2 * TRANSPORTER_ROW_PITCH}

static OpsGrid s_transporter_grids[2] = {
    TRANSPORTER_GRID(TRANSPORTER_ROW_TOP),
    TRANSPORTER_GRID(TRANSPORTER_ROW_BOTTOM),
};

/** @brief How far what sits inside the frame moves left: the rail's width with the rail down the right. */
static int inside_shift(void)
{
    return layout_rail_right() ? RAIL_W : 0;
}

/**
 * @brief Where something inside the frame sits, given its place with the rail on the left.
 *
 * @param box Its place with the rail on the left.
 * @return Its place on the screen.
 */
static GRect inside(GRect box)
{
    box.origin.x -= inside_shift();
    return box;
}

/**
 * @brief Where something on Transporter's right rail sits, given its place on the left rail.
 *
 * @param box Its place on the left rail.
 * @return The same place on the right rail.
 */
static inline GRect transporter_right(GRect box)
{
    box.origin.x += TRANSPORTER_RAIL_RIGHT;
    return box;
}

void layout_starfleet_place_grids(void)
{
    int shift = inside_shift();
    GRect engineering_col = layout_on_rail(GRect(ENGINEERING_COL, 0, OPS_R_R - ENGINEERING_COL, 0));

    s_engineering_grid.col_x[0] = engineering_col.origin.x;
    s_engineering_grid.col_right[0] = engineering_col.origin.x + engineering_col.size.w;

    for (int index = 0; index <= AREAS_MAX; index++)
    {
        // the Stardate layout's grid first, then each of Tactical's
        OpsGrid *grid = index == 0 ? &s_stardate_grid : &s_tactical_grids[index - 1];

        grid->col_x[0] = OPS_COL_L - shift;
        grid->col_x[1] = OPS_COL_R - shift;
        grid->col_right[0] = OPS_R_L - shift;
        grid->col_right[1] = OPS_R_R - shift;
    }
}

/**
 * @brief Light a LINK and a QUIET box for the phone link and Quiet Time, whatever the show/hide
 * settings say. Quiet Time sends no change event, so its box catches up on the clock tick.
 *
 * @param ctx The graphics context.
 * @param link The LINK box with the rail on the left.
 * @param quiet The QUIET box with the rail on the left.
 * @param drop How far each word sits into its box.
 * @param radius The boxes' corner radius, 0 for a block.
 */
static void draw_link_and_quiet(GContext *ctx, GRect link, GRect quiet, int drop, int radius)
{
    GFont font = fonts_get(FONT_ANTONIO_12);

    widgets_draw_rail_word(ctx, layout_on_rail(link), "LINK", font, drop, radius, system_store_bluetooth());
    widgets_draw_rail_word(ctx, layout_on_rail(quiet), "QUIET", font, drop, radius, quiet_time_is_active());
}

/**
 * @brief The Stardate layout's chrome: the STARDATE bar over the date, the battery gauge, and the
 * glyphs, which honour the show/hide settings. The store owns the connect and disconnect vibe.
 *
 * @param ctx The graphics context.
 */
static void stardate_chrome(GContext *ctx)
{
    bool bt_show = settings_u8(SETTING_BLUETOOTH_ICON);
    bool qt_show = settings_u8(SETTING_QUIET_TIME_ICON);

    widgets_draw_stardate(ctx, inside(BAR_STARDATE), lcars_labels_right());
    widgets_draw_battery(ctx, system_store_battery(), layout_on_rail(BATTERY_GAUGE), layout_rail_right());
    widgets_draw_status(ctx, layout_on_rail(BT_ICON), layout_on_rail(QT_ICON), bt_show, system_store_bluetooth(), qt_show,
                        quiet_time_is_active());
}

/**
 * @brief Tactical's chrome: the battery gauge and the LINK and QUIET pills. The date is a panel
 * there, and its bar comes with it.
 *
 * @param ctx The graphics context.
 */
static void tactical_chrome(GContext *ctx)
{
    widgets_draw_battery(ctx, system_store_battery(), layout_on_rail(BATTERY_GAUGE), layout_rail_right());
    draw_link_and_quiet(ctx, TACTICAL_LINK, TACTICAL_QUIET, TACTICAL_PILL_WORD_DROP, TACTICAL_PILL_RADIUS);
}

/**
 * @brief Draw the date's word on a strip or bar, as STARDATE and the date.
 *
 * @param ctx The graphics context.
 * @param area How far its holder box may run along the strip or bar.
 * @param right Whether the box starts from the area's right end.
 */
static void draw_strip_date(GContext *ctx, GRect area, bool right)
{
    char date[24];
    char word[40];
    readout_date(date, sizeof(date));
    snprintf(word, sizeof(word), "STARDATE %s", date);
    widgets_draw_word(ctx, area, word, fonts_get(FONT_ANTONIO_12), right);
}

/**
 * @brief Engineering's chrome: the date on its top strip, the power core lit by whatever it is set to
 * show, and the LINK and QUIET blocks in its rail. With the rail down the right everything turns with
 * it, and the date starts from the rail's sweep.
 *
 * @param ctx The graphics context.
 */
static void engineering_chrome(GContext *ctx)
{
    draw_strip_date(ctx, layout_on_rail(ENGINEERING_DATE), layout_rail_right());

    PanelGauge gauge;
    panels_gauge(lcars_engineering_core(), false, &gauge);
    int lit = widgets_lit_cells(gauge.pct, ENGINEERING_CELLS);
    widgets_draw_core(ctx, layout_on_rail(ENGINEERING_CELL), ENGINEERING_CELL_PITCH, ENGINEERING_CELLS, lit);

    draw_link_and_quiet(ctx, ENGINEERING_LINK, ENGINEERING_QUIET, ENGINEERING_RAIL_WORD_DROP, 0);
}

/**
 * @brief Draw one of Transporter's rail gauges: its word, its cells, and its reading.
 *
 * @param ctx The graphics context.
 * @param id The OpsId the gauge is set to.
 * @param right Whether it is the right rail's.
 */
static void draw_transporter_gauge(GContext *ctx, uint8_t id, bool right)
{
    PanelGauge gauge;
    panels_gauge(id, true, &gauge);

    GFont font = fonts_get(FONT_ANTONIO_10);
    GRect word = TRANSPORTER_WORD;
    GRect cell = TRANSPORTER_CELL;
    GRect reading = TRANSPORTER_READING;

    if (right)
    {
        word = transporter_right(word);
        cell = transporter_right(cell);
        reading = transporter_right(reading);
    }

    // the words sit on the rail's own colour, so each is drawn the way a lit block's would be
    widgets_draw_rail_word(ctx, word, gauge.word, font, 0, 0, true);
    widgets_draw_core(ctx, cell, TRANSPORTER_CELL_PITCH, TRANSPORTER_CELLS,
                      widgets_lit_cells(gauge.pct, TRANSPORTER_CELLS));
    widgets_draw_rail_word(ctx, reading, gauge.text, font, TRANSPORTER_BLOCK_DROP, 0, true);
}

/**
 * @brief Transporter's chrome: the date as the title on the clock's frame, the nub cut back when there
 * is no AM/PM to hold, a gauge down each rail, and the phone link and Quiet Time in the rails' last blocks.
 *
 * @param ctx The graphics context.
 */
static void transporter_chrome(GContext *ctx)
{
    draw_strip_date(ctx, TRANSPORTER_DATE, true);

    // the nub only stands out to hold an AM/PM, so with none it is cut back flush with the frame's side
    char meridiem[4];
    readout_meridiem(meridiem, sizeof(meridiem));

    if (!meridiem[0])
    {
        graphics_context_set_fill_color(ctx, GColorBlack);
        graphics_fill_rect(ctx, TRANSPORTER_NUB_OVERHANG, 0, GCornerNone);
    }

    draw_transporter_gauge(ctx, lcars_gauge_left(), false);
    draw_transporter_gauge(ctx, lcars_gauge_right(), true);

    GFont font = fonts_get(FONT_ANTONIO_10);
    widgets_draw_rail_word(ctx, TRANSPORTER_STATE, "LINK", font, TRANSPORTER_BLOCK_DROP, 0, system_store_bluetooth());
    widgets_draw_rail_word(ctx, transporter_right(TRANSPORTER_STATE), "QUIET", font, TRANSPORTER_BLOCK_DROP, 0,
                           quiet_time_is_active());
}

// the full date's fonts, the big banner Antonio stepping down to fit a long format
static const FontId s_date_fonts[4] = {FONT_ANTONIO_36, FONT_ANTONIO_32, FONT_ANTONIO_28, FONT_ANTONIO_24};

/**
 * @brief The Stardate layout's places: the big clock and the date under the STARDATE bar, and the
 * coordinates on the rail.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date has its own place.
 */
static void place_stardate(int clock_cell, int date_cell)
{
    const GRect dates[4] = {inside(SLOT_BANNER), inside(SLOT_BANNER_SM), inside(SLOT_BANNER_XS), inside(SLOT_BANNER_XXS)};

    layout_set_clock(inside(SLOT_TIME), FONT_ANTONIO_62, inside(SLOT_MERIDIEM));
    layout_set_date(s_date_fonts, dates);
    layout_zones[ZONE_LAT].rect = layout_on_rail(SLOT_LAT);
    layout_zones[ZONE_LON].rect = layout_on_rail(SLOT_LON);
}

/**
 * @brief Tactical's places: the clock and the date follow the cell each sits in, at the size picked,
 * and the coordinates sit on the bottom frame's rail.
 *
 * @param clock_cell The cell the clock fills, or -1.
 * @param date_cell The cell the date fills, or -1.
 */
static void place_tactical(int clock_cell, int date_cell)
{
    if (clock_cell >= 0)
    {
        int y = layout_cell_bar_y(clock_cell);

        if (layout_pick(clock_cell) == OPS_CLOCK_COMPACT)
        {
            layout_set_clock(inside(TACTICAL_TIME_COMPACT(y)), FONT_ANTONIO_32, inside(TACTICAL_MERIDIEM_COMPACT(y)));
        }
        else
        {
            layout_set_clock(inside(TACTICAL_TIME(y)), FONT_ANTONIO_62, inside(TACTICAL_MERIDIEM(y)));
        }
    }

    if (date_cell >= 0)
    {
        int y = layout_cell_bar_y(date_cell);

        if (layout_pick(date_cell) == OPS_STARDATE_COMPACT)
        {
            // the same three steps down a reading takes. the fourth's place is zero-sized, which skips it
            static const FontId compact_fonts[4] = {FONT_ANTONIO_16, FONT_ANTONIO_14, FONT_ANTONIO_12, FONT_ANTONIO_12};
            const GRect dates[4] = {inside(TACTICAL_DATE_COMPACT(y, 0)), inside(TACTICAL_DATE_COMPACT(y, OPS_DY_FB)),
                                    inside(TACTICAL_DATE_COMPACT(y, OPS_DY_FB2)), GRectZero};

            layout_set_date(compact_fonts, dates);
        }
        else
        {
            const GRect dates[4] = {inside(TACTICAL_DATE(y)), inside(TACTICAL_DATE_SM(y)), inside(TACTICAL_DATE_XS(y)),
                                    inside(TACTICAL_DATE_XXS(y))};

            layout_set_date(s_date_fonts, dates);
        }
    }

    layout_zones[ZONE_LAT].rect = layout_on_rail(TACTICAL_LAT);
    layout_zones[ZONE_LON].rect = layout_on_rail(TACTICAL_LON);
}

/**
 * @brief Engineering's places: the hours over the minutes, the AM or PM between them, and the core's
 * word and reading in the rail. The minutes take the theme's word colour.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn on its strip.
 */
static void place_engineering(int clock_cell, int date_cell)
{
    layout_zones[ZONE_MERIDIEM].font_id = FONT_ANTONIO_12;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;

    if (layout_clock_is_beats())
    {
        layout_set_clock(layout_on_rail(ENGINEERING_BEATS), FONT_ANTONIO_62, layout_on_rail(ENGINEERING_BEATS_WORD));
    }
    else
    {
        layout_set_clock(layout_on_rail(ENGINEERING_HOURS), FONT_ANTONIO_100, layout_on_rail(ENGINEERING_MERIDIEM));
    }

    layout_zones[ZONE_MINUTES].rect = layout_on_rail(ENGINEERING_MINUTES);
    layout_zones[ZONE_MINUTES].color = label_color_for_theme(stardate_active_theme());
    // the core's word and reading are centred across the rail, the way Transporter's rails set theirs
    layout_zones[ZONE_POWER].rect = layout_on_rail(ENGINEERING_POWER);
    layout_zones[ZONE_POWER].align = GTextAlignmentCenter;
    layout_zones[ZONE_CORE_WORD].rect = layout_on_rail(ENGINEERING_CORE_WORD);
    layout_zones[ZONE_CORE_WORD].align = GTextAlignmentCenter;
}

/**
 * @brief Transporter's places: the clock inside its frame, with any AM/PM on the nub on its side. Its
 * date and the gauges are drawn with its chrome, and it has no rail blocks for the coordinates.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn on its strip.
 */
static void place_transporter(int clock_cell, int date_cell)
{
    // the AM/PM sits on the nub on the frame's side, so it is black and centred like the rails' words
    layout_zones[ZONE_MERIDIEM].color = GColorBlack;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;
    layout_set_clock(TRANSPORTER_TIME, FONT_ANTONIO_62, TRANSPORTER_MERIDIEM);
}

/**
 * @brief The text slots of the Stardate layout and Tactical: the clock and the date where they show,
 * the cells, and the coordinates.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @param clock Whether the clock is on the face.
 * @param date Whether the date is on the face.
 * @return The next free slot.
 */
static uint8_t build_framed(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    if (clock)
    {
        out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_TIME],     .text = readout_time};
        out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MERIDIEM], .text = readout_meridiem};
    }

    if (date)
    {
        out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_DATE],     .text = readout_date};
    }

    i = layout_add_cells(out, i);
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_LAT],          .text = readout_lat};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_LON],          .text = readout_lon};
    return i;
}

/**
 * @brief What Engineering's core reads, such as 64%.
 *
 * @param out The buffer.
 * @param size Its size.
 */
static void core_text(char *out, size_t size)
{
    PanelGauge gauge;
    panels_gauge(lcars_engineering_core(), false, &gauge);
    snprintf(out, size, "%s", gauge.text);
}

/**
 * @brief The word over Engineering's core reading, such as PWR, which says what the core shows.
 *
 * @param out The buffer.
 * @param size Its size.
 */
static void core_word_text(char *out, size_t size)
{
    PanelGauge gauge;
    panels_gauge(lcars_engineering_core(), false, &gauge);
    snprintf(out, size, "%s", gauge.word);
}

/**
 * @brief Engineering's text slots: the stacked clock, the cells, and the core's word and reading. Its
 * date is drawn on its strip, and it has no rail blocks for the coordinates.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @param clock Unused, since its clock always shows.
 * @param date Unused, since its date is part of its chrome.
 * @return The next free slot.
 */
static uint8_t build_engineering(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_TIME],     .text = layout_hours_text};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MINUTES],  .text = layout_minutes_text};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MERIDIEM], .text = layout_engineering_meridiem_text};
    i = layout_add_cells(out, i);
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_CORE_WORD], .text = core_word_text};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_POWER],    .text = core_text};
    return i;
}

const LayoutSpec layout_starfleet_stardate = {
    .grids = &s_stardate_grid, .areas = 1, .pick = layout_stardate_pick,
    .chrome = stardate_chrome, .place = place_stardate, .build = build_framed,
};

const LayoutSpec layout_starfleet_tactical = {
    .grids = s_tactical_grids, .areas = AREAS_MAX, .pick = lcars_slot_tactical, .places_clock = true,
    .chrome = tactical_chrome, .place = place_tactical, .build = build_framed,
};

const LayoutSpec layout_starfleet_engineering = {
    .grids = &s_engineering_grid, .areas = 1, .pick = lcars_slot_engineering, .big_font = RESOURCE_ID_FONT_ANTONIO_100,
    .theme_text = true, .shows_gauge = layout_engineering_shows_gauge, .chrome = engineering_chrome,
    .place = place_engineering, .build = build_engineering,
};

const LayoutSpec layout_starfleet_transporter = {
    .grids = s_transporter_grids, .areas = 2, .pick = lcars_slot_transporter,
    .shows_gauge = layout_transporter_shows_gauge, .chrome = transporter_chrome, .place = place_transporter,
    .build = layout_build_transporter,
};
