/**
 * @file layout.c
 * @brief What every LCARS layout shares: the text zones, the panels' picks and cells, the frame on
 * show and its theme, and the overlays draw-slot. Each layout's own grids, chrome, and places are in its
 * family's file, layout_starfleet.c, layout_klingon.c, or layout_romulan.c, and the table here picks the
 * one on show. No
 * shell. The face drives the engine directly from main.
 */
#include "layout.h"
#include "layout_internal.h"
#include "layout_round_culture.h"

#include <string.h>

#include "ui/fonts.h"
#include "ui/engine/engine.h"
#include "anim/anim.h"
#include "ui/zone.h"
#include "dev/dev.h"
#include "draw/fonts.h"
#include "draw/ring_words.h"
#include "ops/ops.h"
#include "ops/ops_text.h"
#include "ops/plugin_slots.h"
#include "settings_schema.h"
#include "look.h"
#include "ui/readouts.h"
#include "ui/icon_cache.h"
#include "theme/theme.h"
#include "frame/draw_log.h"
#include "frame/frame.h"
#include "widgets/widgets.h"
#include "widgets/panels.h"
#include "widgets/panel_plugin.h"
#include "io/stores/system_store.h"
#include "io/stores/weather_store.h"
#include "io/stores/time_store.h"
#include "system/settings/settings.h"
#include "system/settings/setting_values.h"

// --- Zone Table ---
// the clock, the date, the coordinates, and Engineering's minutes and its core's word and reading. readouts are
// white on the black field, and the words on the rail are black like its numerals
//
// only what every layout shares is set here. each layout's place function, in its family's file, puts
// the rest, its places, sizes, and alignments, on every build
Zone layout_zones[ZONE_COUNT] = {
    [ZONE_TIME]     = {.align = GTextAlignmentCenter, .color = GColorWhite},
    [ZONE_MERIDIEM] = {.color = GColorWhite},
    [ZONE_DATE]     = {.align = GTextAlignmentCenter, .color = GColorWhite},
    [ZONE_LAT]      = {.font_id = FONT_ANTONIO_12},
    [ZONE_LON]      = {.font_id = FONT_ANTONIO_12},
    [ZONE_MINUTES]  = {.font_id = FONT_ANTONIO_100, .align = GTextAlignmentCenter},
    [ZONE_POWER]    = {.font_id = FONT_ANTONIO_12},
    [ZONE_CORE_WORD] = {.font_id = FONT_ANTONIO_12},
};

void layout_hours_text(char *out, size_t size)
{
    readout_time(out, size);

    // Engineering's big digits have no @, and its .BEATS word says what the number is
    if (out[0] == '@')
    {
        memmove(out, out + 1, strlen(out));
    }

    char *colon = strchr(out, ':');

    if (colon)
    {
        *colon = '\0';
    }
}

void layout_minutes_text(char *out, size_t size)
{
    char time[16];
    readout_time(time, sizeof(time));

    const char *colon = strchr(time, ':');
    snprintf(out, size, "%s", colon ? colon + 1 : "");
}

bool layout_clock_is_beats(void)
{
    return settings_u8(SETTING_TIME_FORMAT) == TIME_FORMAT_BEATS;
}

/**
 * @brief Engineering's word between the hours and the minutes, AM or PM, or .BEATS under a .beats reading.
 *
 * @param out The buffer.
 * @param size Its size.
 */
static void layout_engineering_meridiem_text(char *out, size_t size)
{
    if (layout_clock_is_beats())
    {
        snprintf(out, size, ".BEATS");
        return;
    }

    readout_meridiem(out, size);
}

// --- Ops cells ---
// the pick is read fresh on every paint rather than cached, so a settings change lands on the
// next rebuild with nothing to invalidate. dev_ops_pick hands back the saved value in any build
// that is not running the screenshot walk
//
// the Stardate layout has one grid of four cells, Tactical three, Engineering one column of six, and
// Transporter two. each grid's cells run down each column in turn, so left top then left bottom then
// right top then right bottom, and a layout's grids follow each other from the top, so Tactical's cells
// run 0 to 11
#define CELLS_MAX LCARS_TACTICAL_CELLS

_Static_assert(LCARS_ENGINEERING_CELLS <= CELLS_MAX, "the cell arrays have to hold Engineering's column");
_Static_assert(LCARS_TRANSPORTER_CELLS <= CELLS_MAX, "the cell arrays have to hold Transporter's two grids");
_Static_assert(LCARS_KLINGON_TRANSPORTER_CELLS <= CELLS_MAX, "the cell arrays have to hold Klingon Transporter's six");

GRect layout_on_rail(GRect box)
{
    if (lcars_rail_right())
    {
        box.origin.x = PBL_DISPLAY_WIDTH - box.origin.x - box.size.w;
    }

    return box;
}

void layout_place_column(OpsGrid *grid, int x, int right)
{
    GRect column = layout_on_rail(GRect(x, 0, right - x, 0));

    grid->col_x[0] = column.origin.x;
    grid->col_right[0] = column.origin.x + column.size.w;
}

/** @brief Puts every grid's columns where the rail of the layout on show leaves them. */
static void place_grids(void)
{
#ifdef PBL_ROUND
    layout_round_place_grids();
    layout_round_culture_place_grids();
    layout_round_klingon_place_grids();
    layout_round_romulan_place_grids();
#else
    layout_starfleet_place_grids();
    layout_klingon_place_grids();
    layout_romulan_place_grids();
#endif
}

static const LayoutSpec *layout(void);

/** @brief How many grids the layout on show has. */
static int area_count(void)
{
    return layout()->areas;
}

/**
 * @brief How many cells each of the layout's grids holds. Every grid of a layout is the same shape.
 *
 * @return The cells in one grid.
 */
static int per_area(void);

/** @brief How many cells the layout on show has, across all its grids. */
static int cell_count(void)
{
    return area_count() * per_area();
}

/**
 * @brief One of the layout's grids.
 *
 * @param area 0 for the first, and on Tactical 1 for the band and 2 for the bottom frame.
 * @return The grid.
 */
static const OpsGrid *area_grid(int area)
{
    return &layout()->grids[area];
}

static int per_area(void)
{
    return ops_cell_count(area_grid(0));
}

/**
 * @brief The grid a cell sits in.
 *
 * @param cell The cell, across all the layout's grids.
 * @return The grid.
 */
static const OpsGrid *cell_grid(int cell)
{
    return area_grid(cell / per_area());
}

/**
 * @brief The row of the screen a cell's bar starts on.
 *
 * @param cell The cell, across all the layout's grids.
 * @return The bar's top row.
 */
static int layout_cell_bar_y(int cell)
{
    const OpsGrid *grid = cell_grid(cell);

    return grid->row_y[ops_cell_row(grid, cell % per_area())];
}

/**
 * @brief What a cell is saved as showing, before the shape rules, with a stand-in for a panel this
 * watch has no sensor for.
 *
 * @param cell The cell, across all the layout's grids.
 * @return An OpsId.
 */
static uint8_t stored_pick(int cell)
{
    return ops_on_this_watch(layout()->pick(cell));
}

/**
 * @brief Work out which cell of its own grid fills each cell, from the picks.
 *
 * @param picks The picks, one a cell.
 * @param owner Receives the cell of its own grid that fills each cell, or -1 for one nothing fills.
 */
static void own_cells(const uint8_t picks[CELLS_MAX], int8_t owner[CELLS_MAX])
{
    for (int area = 0; area < area_count(); area++)
    {
        int first = area * per_area();
        ops_owners(area_grid(area), &picks[first], &owner[first]);
    }
}

// the clock and the date in either size: a full one and a compact one are the same clock or date,
// so the face shows one of each at most
#define ONCE_GROUPS 2
enum { ONCE_CLOCK, ONCE_DATE };

/**
 * @brief Which of the clock or the date a pick is, in either size.
 *
 * @param id The OpsId.
 * @return ONCE_CLOCK, ONCE_DATE, or -1 for any other pick.
 */
static int once_group(uint8_t id)
{
    if (id == OPS_CLOCK || id == OPS_CLOCK_COMPACT)
    {
        return ONCE_CLOCK;
    }

    if (id == OPS_STARDATE || id == OPS_STARDATE_COMPACT)
    {
        return ONCE_DATE;
    }

    return -1;
}

/**
 * @brief What every cell is showing, after the shape rules.
 *
 * A cell keeps its pick only when the pick starts there and fits its grid. A cell a bigger panel
 * covers, or one holding a pick that does not fit, reads as empty rather than as a labelled panel
 * with nothing under it.
 *
 * The clock and the date only go on Tactical, and only once each in either size. The Stardate layout
 * draws them in their own places, so there they read as empty, and so does a second copy of either.
 * A copy only counts once the shape rules have kept it, so a first copy that does not fit leaves the
 * next one to be drawn rather than leaving the face without a clock.
 *
 * @param ids Receives each cell's OpsId.
 * @param owner Receives the cell of its own grid that fills each cell, or -1 for one nothing fills.
 */
static void resolve(uint8_t ids[CELLS_MAX], int8_t owner[CELLS_MAX])
{
    uint8_t picks[CELLS_MAX];
    int count = cell_count();

    for (int cell = 0; cell < count; cell++)
    {
        uint8_t id = dev_ops_pick(cell, stored_pick(cell));

        if (once_group(id) >= 0 && !layout()->places_clock)
        {
            id = OPS_EMPTY;
        }

        picks[cell] = id;
    }

    own_cells(picks, owner);

    bool placed_once[ONCE_GROUPS] = {false, false};
    bool cleared = false;

    for (int cell = 0; cell < count; cell++)
    {
        bool kept = owner[cell] == cell % per_area();
        int group = once_group(picks[cell]);

        if (!kept || group < 0)
        {
            continue;
        }

        bool *placed = &placed_once[group];

        if (*placed)
        {
            picks[cell] = OPS_EMPTY;
            cleared = true;
        }
        else
        {
            *placed = true;
        }
    }

    // a second copy cleared frees the cells it filled, so the owners are worked out again
    if (cleared)
    {
        own_cells(picks, owner);
    }

    for (int cell = 0; cell < count; cell++)
    {
        ids[cell] = owner[cell] == cell % per_area() ? picks[cell] : OPS_EMPTY;
    }
}

// what every cell shows and which cell fills it, worked out once a build. a pick only changes on a
// settings save or a dev walk tap, and both rebuild, so the paint path reads these rather than
// parsing the saved lists again for every cell on every repaint
static uint8_t s_ids[CELLS_MAX];
static int8_t s_owner[CELLS_MAX];

/**
 * @brief What a cell is showing, as of the last build.
 *
 * @param cell The cell, across all the layout's grids.
 * @return An OpsId.
 */
static uint8_t layout_pick(int cell)
{
    return s_ids[cell];
}

/**
 * @brief The cell showing a pick.
 *
 * @param ids What every cell shows.
 * @param id The OpsId.
 * @return The cell, or -1 when no cell shows it.
 */
static int cell_in(const uint8_t ids[CELLS_MAX], uint8_t id)
{
    for (int cell = 0; cell < cell_count(); cell++)
    {
        if (ids[cell] == id)
        {
            return cell;
        }
    }

    return -1;
}

/**
 * @brief The cell showing the clock or the date in either size.
 *
 * @param ids What every cell shows.
 * @param group ONCE_CLOCK or ONCE_DATE.
 * @return The cell, or -1 when neither size is on the face.
 */
static int once_cell_in(const uint8_t ids[CELLS_MAX], int group)
{
    int full = cell_in(ids, group == ONCE_CLOCK ? OPS_CLOCK : OPS_STARDATE);

    return full >= 0 ? full : cell_in(ids, group == ONCE_CLOCK ? OPS_CLOCK_COMPACT : OPS_STARDATE_COMPACT);
}

// main.c asks the ones below whenever it sets up the clock, which can be before a build, so each
// works the picks out fresh rather than reading the ones the last build kept

bool stardate_ops_shows(uint8_t id)
{
    uint8_t ids[CELLS_MAX];
    int8_t owner[CELLS_MAX];

    resolve(ids, owner);
    return cell_in(ids, id) >= 0;
}

/**
 * @brief Whether the layout on show draws the clock or the date. Only Tactical can leave either off.
 *
 * @param group ONCE_CLOCK or ONCE_DATE.
 * @return True when it is on the face.
 */
static bool shows_once(int group)
{
    if (!layout()->places_clock)
    {
        return true;
    }

    uint8_t ids[CELLS_MAX];
    int8_t owner[CELLS_MAX];

    resolve(ids, owner);
    return once_cell_in(ids, group) >= 0;
}

bool stardate_shows_clock(void)
{
    return shows_once(ONCE_CLOCK);
}

bool stardate_shows_date(void)
{
    return shows_once(ONCE_DATE);
}

/**
 * @brief Whether a rail gauge of the layout on show is set to a pick, such as Engineering's core or
 * either of Transporter's rails.
 *
 * @param id The OpsId.
 * @return True when a gauge shows it.
 */
static bool stardate_gauge_shows(uint8_t id)
{
    return layout()->shows_gauge && layout()->shows_gauge(id);
}

bool stardate_ops_placed(uint8_t id)
{
    return look_any(stardate_ops_shows, id);
}

/** @brief Marks the shapes the look on show places each Plugin panel at. */
static void place_plugins(void *data)
{
    uint8_t ids[CELLS_MAX];
    int8_t owner[CELLS_MAX];

    resolve(ids, owner);
    plugin_slots_place(ids, cell_count(), data);
}

void stardate_plugin_shapes(uint8_t shapes[PLUGIN_IDS_NUMBERS])
{
    look_each(place_plugins, shapes);
}

/** @brief Whether any slot of the look on show holds a panel that reads from a source. */
static bool shows_source(uint8_t source)
{
    uint8_t ids[CELLS_MAX];
    int8_t owner[CELLS_MAX];
    bool found = false;

    resolve(ids, owner);

    for (int cell = 0; cell < cell_count(); cell++)
    {
        found |= ops_entry(ids[cell])->source == source;
    }

    return found;
}

bool stardate_source_placed(uint8_t source)
{
    return look_any(shows_source, source);
}

bool stardate_gauge_placed(uint8_t id)
{
    return look_any(stardate_gauge_shows, id);
}

bool stardate_ops_shows_beats(void)
{
    // the single panel and the wide and tall bars all count beats, and a slot another panel covers
    // reads as empty, so a covered pick never turns the ticker on. a rail gauge set to the beat day
    // counts them too
    return stardate_gauge_shows(OPS_TALL_BEATS) || stardate_ops_shows(OPS_BEATS) ||
           stardate_ops_shows(OPS_WIDE_BEATS) || stardate_ops_shows(OPS_TALL_BEATS);
}

// one ops cell's Zone in its normal and no-glyph widths. a catalogue entry can hand a cell a
// seven-digit julian day or a phase name like WAN CRES. so each one steps down through Antonio 14
// to 12 before it would clip
#define OPS_ZONE(x, y, r)                                                    \
    {.rect = OPS_VALUE((x), (y), (r), 0), .font_id = FONT_ANTONIO_16,        \
     .align = GTextAlignmentLeft, .color = GColorWhite,                      \
     .font_id_fallback = FONT_ANTONIO_14,                                    \
     .rect_fallback = OPS_VALUE((x), (y), (r), OPS_DY_FB),                   \
     .font_id_fallback2 = FONT_ANTONIO_12,                                   \
     .rect_fallback2 = OPS_VALUE((x), (y), (r), OPS_DY_FB2)}

#define OPS_ZONE_WIDE(x, y, r)                                               \
    {.rect = OPS_VALUE_WIDE((x), (y), (r), 0), .font_id = FONT_ANTONIO_16,   \
     .align = GTextAlignmentLeft, .color = GColorWhite,                      \
     .font_id_fallback = FONT_ANTONIO_14,                                    \
     .rect_fallback = OPS_VALUE_WIDE((x), (y), (r), OPS_DY_FB),              \
     .font_id_fallback2 = FONT_ANTONIO_12,                                   \
     .rect_fallback2 = OPS_VALUE_WIDE((x), (y), (r), OPS_DY_FB2)}

// each cell's zone, filled in on each build from the grid the cell sits in
static Zone s_cell_zones[CELLS_MAX];

/**
 * @brief Fill in a cell's zone: the narrow one beside a glyph, or the wide one that takes the
 * glyph's space back when the readout has none.
 *
 * stardate_build runs again on every engine_rebuild, and a cell only changes on a settings change,
 * which rebuilds. So working the zone out there is enough and nothing has to swap it later.
 *
 * @param cell The cell, across all the layout's grids.
 * @return The zone to bind.
 */
static const Zone *cell_zone(int cell)
{
    const OpsGrid *grid = cell_grid(cell);
    int slot = cell % per_area();
    int x = ops_cell_x(grid, slot);
    int y = layout_cell_bar_y(cell);
    int right = ops_cell_right(grid, slot);
    bool has_icon = ops_has_glyph(ops_entry(layout_pick(cell)));

    s_cell_zones[cell] = has_icon ? (Zone)OPS_ZONE(x, y, right) : (Zone)OPS_ZONE_WIDE(x, y, right);

    if (layout()->culture != CULTURE_STARFLEET)
    {
        s_cell_zones[cell].color = layout_colours().reading;
    }

    return &s_cell_zones[cell];
}

// one text formatter per cell. the engine's text-slot signature carries no argument, so the cell
// each one reads is baked in rather than passed
#define CELL_TEXT(n) \
    static void cell_text_##n(char *out, size_t size) { ops_text(ops_entry(layout_pick(n)), out, size); }

CELL_TEXT(0)
CELL_TEXT(1)
CELL_TEXT(2)
CELL_TEXT(3)
CELL_TEXT(4)
CELL_TEXT(5)
CELL_TEXT(6)
CELL_TEXT(7)
CELL_TEXT(8)
CELL_TEXT(9)
CELL_TEXT(10)
CELL_TEXT(11)

static void (*const s_cell_text[CELLS_MAX])(char *out, size_t size) = {
    cell_text_0, cell_text_1, cell_text_2, cell_text_3, cell_text_4, cell_text_5,
    cell_text_6, cell_text_7, cell_text_8, cell_text_9, cell_text_10, cell_text_11,
};

/**
 * @brief Antonio at the sizes each slot needs, registered under their category ids.
 */
static void load_fonts(void)
{
    fonts_load(FONT_ANTONIO_62, RESOURCE_ID_FONT_ANTONIO_62);
    fonts_load(FONT_ANTONIO_36, RESOURCE_ID_FONT_ANTONIO_36);
    fonts_load(FONT_ANTONIO_32, RESOURCE_ID_FONT_ANTONIO_32);
    fonts_load(FONT_ANTONIO_28, RESOURCE_ID_FONT_ANTONIO_28);
    fonts_load(FONT_ANTONIO_24, RESOURCE_ID_FONT_ANTONIO_24);
    fonts_load(FONT_ANTONIO_20, RESOURCE_ID_FONT_ANTONIO_20);
    fonts_load(FONT_ANTONIO_16, RESOURCE_ID_FONT_ANTONIO_16);
    fonts_load(FONT_ANTONIO_14, RESOURCE_ID_FONT_ANTONIO_14);
    fonts_load(FONT_ANTONIO_12, RESOURCE_ID_FONT_ANTONIO_12);
    fonts_load(FONT_ANTONIO_10, RESOURCE_ID_FONT_ANTONIO_10);

    // the stacked clock fonts stay loaded for the whole run, a few dozen bytes of heap each, since PebbleOS
    // caches a font's glyph offsets by its address, so freeing one font and loading another that lands at
    // the same address draws the wrong glyphs. every round layout's stacked clock is Antonio 80
#ifndef PBL_ROUND
    fonts_load(FONT_ANTONIO_100, RESOURCE_ID_FONT_ANTONIO_100);
#endif
    fonts_load(FONT_ANTONIO_80, RESOURCE_ID_FONT_ANTONIO_80);
}

// --- LCARS frame ---
static Layer *s_frame_layer;
static FrameRuns *s_frame;

/// no frame loaded yet, which forces the first load
#define FRAME_NONE 0xFFFF

/// the frame on show, its layout, side, clock mesh, and theme packed into one value, so any of them changing reloads
static uint16_t s_loaded_frame = FRAME_NONE;

/**
 * @brief (Re)load the frame for the layout, side, clock mesh, and theme the settings want.
 *
 * The old frame is let go before the new one is drawn, so the two are never both held. A frame that
 * can't be drawn, such as when the heap is short, leaves black under the panels and is tried again on
 * the next load.
 *
 * @return Whether a new frame was drawn.
 */
static bool load_frame(void)
{
    uint8_t theme = stardate_active_theme();
    uint8_t layout = lcars_layout();
    bool rail_right = lcars_rail_right();
    bool clock_mesh = lcars_clock_mesh();
    uint16_t frame = (uint16_t)((layout << 9) | (rail_right << 8) | (clock_mesh << 7) | theme);

    if (frame == s_loaded_frame && s_frame)
    {
        return false;
    }

    s_loaded_frame = frame;

    frame_runs_destroy(s_frame);
    s_frame = NULL;

#if FRAME_LOG_ON
    int heap_before = (int)heap_bytes_free();
#endif

    // a frame drawn without its mesh for a short heap still counts as loaded, so the mesh comes back at
    // the next load rather than on the next tick. trying again each minute would cost a half second draw
    // every tick for as long as the heap stays short
    s_frame = frame_create(theme, layout, rail_right, clock_mesh);

    if (s_frame_layer)
    {
        layer_mark_dirty(s_frame_layer);
    }

    FRAME_LOG("frames: theme %d layout %d rail %d %s, heap %d before and %d after", (int)theme, (int)layout,
              (int)rail_right, s_frame ? "drawn" : "NOT DRAWN", heap_before, (int)heap_bytes_free());

    return s_frame != NULL;
}

uint8_t stardate_active_theme(void)
{
    return lcars_theme();
}

/**
 * @brief Paint one grid's bars, words, big panels, and glyphs.
 *
 * @param ctx The graphics context.
 * @param area The grid, 0 for the first.
 * @param ids What every cell of the layout shows.
 * @param owner The cell of its own grid that fills each cell.
 */
static void draw_area(GContext *ctx, int area, const uint8_t *ids, const int8_t *owner)
{
    // the bar word and the glyph both follow each slot's pick so they get resolved together here
    // and handed down. widgets stays a painter that is told what to draw
    const OpsGrid *grid = area_grid(area);
    const uint8_t *area_ids = &ids[area * per_area()];
    const int8_t *area_owner = &owner[area * per_area()];
    OpsChrome chrome = {.grid = grid, .labels_right = lcars_labels_right(), .culture = layout()->culture};

    for (int slot = 0; slot < ops_cell_count(grid); slot++)
    {
        const OpsReadout *entry = ops_entry(area_ids[slot]);
        chrome.label[slot] = ops_label(entry);
        chrome.icon[slot] = ops_icon(entry);
        chrome.glyph[slot] = entry->glyph;
        chrome.shape[slot] = ops_shape(area_ids[slot]);
        chrome.covered[slot] = area_owner[slot] >= 0 && area_owner[slot] != slot;
        chrome.bare[slot] = entry->bare;
        chrome.blink[slot] = anim_blink_lit(area_ids[slot]);

        // a Plugin panel's word is its reading's, and the wearer can give its bar a colour or take it off
        if (plugin_id_is(area_ids[slot]))
        {
            PluginChrome plugin;
            panel_plugin_chrome(area_ids[slot], &plugin);
            chrome.label[slot] = plugin.label;
            chrome.accent[slot] = plugin.accent;
            chrome.bare[slot] = plugin.bare;
        }
    }

    // bars first: the label holder boxes are painted over the top of them
    widgets_draw_bars(ctx, &chrome);
    widgets_draw_labels(ctx, &chrome);

    for (int slot = 0; slot < ops_cell_count(grid); slot++)
    {
        if (panels_paints(area_ids[slot]))
        {
            panels_draw(ctx, grid, area_ids[slot], slot);
        }
    }

    widgets_draw_glyphs(ctx, &chrome);
}

bool layout_engineering_shows_gauge(uint8_t id)
{
    return lcars_engineering_core() == id;
}

bool layout_transporter_shows_gauge(uint8_t id)
{
    return lcars_gauge_left() == id || lcars_gauge_right() == id;
}

/**
 * @brief Overlays draw-slot: the bars, words, and big panels of each grid, then the layout's chrome,
 * so the link and Quiet Time stay on top of anything that ever reaches over them.
 *
 * @param ctx The graphics context.
 * @param bounds The slot bounds (the full window).
 * @param data Unused.
 */
static void draw_overlays(GContext *ctx, GRect bounds, const void *data)
{
    for (int area = 0; area < area_count(); area++)
    {
        draw_area(ctx, area, s_ids, s_owner);
    }

    layout()->chrome(ctx);
}

/** @brief The frame layer's update proc. */
static void draw_frame(Layer *layer, GContext *ctx)
{
    (void)layer;

    if (s_frame)
    {
        frame_paint(ctx, s_frame);
    }
}

void stardate_setup(Window *window)
{
    load_fonts();

    Layer *root = window_get_root_layer(window);
    window_set_background_color(window, GColorBlack);

    // the frame sits at the bottom under the engine's slot layers
    s_frame_layer = layer_create(layer_get_bounds(root));
    layer_set_update_proc(s_frame_layer, draw_frame);
    layer_add_child(root, s_frame_layer);
    load_frame();
}

void layout_set_clock(GRect time, FontId font, GRect meridiem)
{
    layout_zones[ZONE_TIME].rect = time;
    layout_zones[ZONE_TIME].font_id = font;
    layout_zones[ZONE_MERIDIEM].rect = meridiem;
}

void layout_set_date(const FontId fonts[4], const GRect rects[4])
{
    Zone *date = &layout_zones[ZONE_DATE];

    date->font_id = fonts[0];
    date->rect = rects[0];
    date->font_id_fallback = fonts[1];
    date->rect_fallback = rects[1];
    date->font_id_fallback2 = fonts[2];
    date->rect_fallback2 = rects[2];
    date->font_id_fallback3 = fonts[3];
    date->rect_fallback3 = rects[3];
}

void layout_place_full_date(int left, int y)
{
    static const FontId fonts[4] = {FONT_ANTONIO_36, FONT_ANTONIO_32, FONT_ANTONIO_28, FONT_ANTONIO_24};
    const GRect dates[4] = {
        GRect(left + 1, y + FULL_DATE_Y, 142, 44),
        GRect(left + 1, y + FULL_DATE_Y + 3, 142, 43),
        GRect(left + 1, y + FULL_DATE_Y + 5, 142, 42),
        GRect(left + 1, y + FULL_DATE_Y + 7, 142, 40),
    };

    layout_set_date(fonts, dates);
}

void layout_place_clock_and_date(int clock_cell, int date_cell)
{
    // the clock's digits sit 8 rows into their box, so a full one lands on rows 2 to 57 of its grid. in the
    // top grid that leaves room under them for Voyager's frost line. a compact one has no bar, so Antonio 32
    // has its whole row
    if (clock_cell >= 0)
    {
        int left = cell_grid(clock_cell)->col_x[0];
        int y = layout_cell_bar_y(clock_cell);

        if (layout_pick(clock_cell) == OPS_CLOCK_COMPACT)
        {
            layout_set_clock(GRect(left + 1, y - 3, 142, 36), FONT_ANTONIO_32, GRect(left + 98, y - 1, 45, 14));
        }
        else
        {
            layout_set_clock(GRect(left + 1, y - 6, 142, 74), FONT_ANTONIO_62,
                             GRect(left + FULL_MERIDIEM_X, y + FULL_MERIDIEM_Y, 45, 14));
        }
    }

    if (date_cell >= 0)
    {
        int left = cell_grid(date_cell)->col_x[0];
        int y = layout_cell_bar_y(date_cell);

        if (layout_pick(date_cell) == OPS_STARDATE_COMPACT)
        {
            // the same three steps down a reading takes. the fourth's place is zero-sized, which skips it
            static const FontId fonts[4] = {FONT_ANTONIO_16, FONT_ANTONIO_14, FONT_ANTONIO_12, FONT_ANTONIO_12};
            const GRect dates[4] = {GRect(left + 3, y + 11, 140, 18), GRect(left + 3, y + 11 + OPS_DY_FB, 140, 18),
                                    GRect(left + 3, y + 11 + OPS_DY_FB2, 140, 18), GRectZero};

            layout_set_date(fonts, dates);
        }
        else
        {
            layout_place_full_date(left, y);
        }
    }
}

void layout_place_stacked_clock(const StackedClock *boxes)
{
    if (layout_culture() == CULTURE_STARFLEET)
    {
        layout_zones[ZONE_MERIDIEM].font_id = FONT_ANTONIO_12;
        layout_zones[ZONE_MINUTES].color = label_color_for_theme(stardate_active_theme());
    }
    else
    {
        CultureColours colours = layout_colours();

        layout_zones[ZONE_TIME].color = colours.clock;
        layout_zones[ZONE_MERIDIEM].color = colours.clock;
        layout_zones[ZONE_MINUTES].color = colours.word;
    }

    // the layout names its stacked clock font by resource, and each has its own slot
    FontId big = layout()->big_font == RESOURCE_ID_FONT_ANTONIO_80 ? FONT_ANTONIO_80 : FONT_ANTONIO_100;

    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentCenter;
    layout_zones[ZONE_MINUTES].rect = layout_on_rail(boxes->minutes);
    layout_zones[ZONE_MINUTES].font_id = big;

    if (layout_clock_is_beats())
    {
        layout_set_clock(layout_on_rail(boxes->beats), FONT_ANTONIO_62, layout_on_rail(boxes->beats_word));
    }
    else
    {
        layout_set_clock(layout_on_rail(boxes->hours), big, layout_on_rail(boxes->meridiem));
    }
}

/**
 * @brief Put the text where the layout on show wants it, on the side of the face the rail leaves it.
 *
 * @param clock_cell The cell the clock fills on a layout that places it, or -1.
 * @param date_cell The cell the date fills on a layout that places it, or -1.
 */
static void place_zones(int clock_cell, int date_cell)
{
    // the words on the rail sit against its edge nearest the panels, so they turn with it
    GTextAlignment rail_align = lcars_rail_right() ? GTextAlignmentLeft : GTextAlignmentRight;
    int zones_on_rail[] = {ZONE_LAT, ZONE_LON};

    for (size_t index = 0; index < ARRAY_LENGTH(zones_on_rail); index++)
    {
        layout_zones[zones_on_rail[index]].align = rail_align;
    }

    // the clock and the date are white and the AM or PM a small white word tucked against the clock,
    // unless the layout moves or recolours them. each goes back to white here, since a Klingon or
    // Romulan layout's colour would otherwise stay on the next layout picked
    layout_zones[ZONE_TIME].color = GColorWhite;
    layout_zones[ZONE_DATE].color = GColorWhite;
    layout_zones[ZONE_MERIDIEM].font_id = FONT_ANTONIO_10;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentRight;
    layout_zones[ZONE_MERIDIEM].color = GColorWhite;

    layout()->place(clock_cell, date_cell);

    // the words on the rail's blocks are black like LCARS numerals in every theme
    static const uint8_t on_blocks[] = {ZONE_LAT, ZONE_LON, ZONE_POWER, ZONE_CORE_WORD};

    for (size_t index = 0; index < ARRAY_LENGTH(on_blocks); index++)
    {
        layout_zones[on_blocks[index]].color = GColorBlack;
    }
}

// the build below writes at most the overlays, the clock and its AM/PM, the date, twelve cells, and
// the two coordinates without reading max, so the engine's cap has to hold them. pebble.appinfo.json
// raises it, and a slot added to any layout's build raises this count too
_Static_assert(ENGINE_SLOTS_MAX >= 18, "stardate_build writes up to eighteen slots");

uint8_t layout_add_cells(EngineSlot *out, uint8_t i)
{
    for (int cell = 0; cell < cell_count(); cell++)
    {
        out[i++] = (EngineSlot){.zone = cell_zone(cell), .text = s_cell_text[cell]};
    }

    return i;
}

uint8_t layout_build_transporter(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_TIME],     .text = readout_time};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MERIDIEM], .text = readout_meridiem};
    return layout_add_cells(out, i);
}

uint8_t layout_build_stacked(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_TIME],     .text = layout_hours_text};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MINUTES],  .text = layout_minutes_text};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MERIDIEM], .text = layout_engineering_meridiem_text};
    return layout_add_cells(out, i);
}

// every layout's spec, in LcarsLayout order
static const LayoutSpec *const s_layouts[LCARS_LAYOUT_COUNT] = {
#ifdef PBL_ROUND
    [LCARS_LAYOUT_STARDATE] = &layout_round_stardate,
    [LCARS_LAYOUT_TACTICAL] = &layout_round_tactical,
    [LCARS_LAYOUT_ENGINEERING] = &layout_round_engineering,
    [LCARS_LAYOUT_TRANSPORTER] = &layout_round_transporter,
    [LCARS_LAYOUT_KLINGON_STARDATE] = &layout_round_klingon_stardate,
    [LCARS_LAYOUT_KLINGON_TACTICAL] = &layout_round_klingon_tactical,
    [LCARS_LAYOUT_KLINGON_ENGINEERING] = &layout_round_klingon_engineering,
    [LCARS_LAYOUT_KLINGON_TRANSPORTER] = &layout_round_klingon_transporter,
    [LCARS_LAYOUT_ROMULAN_STARDATE] = &layout_round_romulan_stardate,
    [LCARS_LAYOUT_ROMULAN_TACTICAL] = &layout_round_romulan_tactical,
    [LCARS_LAYOUT_ROMULAN_ENGINEERING] = &layout_round_romulan_engineering,
    [LCARS_LAYOUT_ROMULAN_TRANSPORTER] = &layout_round_romulan_transporter,
    [LCARS_LAYOUT_ORBIT] = &layout_round_orbit,
    [LCARS_LAYOUT_KLINGON_ORBIT] = &layout_round_klingon_orbit,
    [LCARS_LAYOUT_ROMULAN_ORBIT] = &layout_round_romulan_orbit,
#else
    [LCARS_LAYOUT_STARDATE] = &layout_starfleet_stardate,
    [LCARS_LAYOUT_TACTICAL] = &layout_starfleet_tactical,
    [LCARS_LAYOUT_ENGINEERING] = &layout_starfleet_engineering,
    [LCARS_LAYOUT_TRANSPORTER] = &layout_starfleet_transporter,
    [LCARS_LAYOUT_KLINGON_TRANSPORTER] = &layout_klingon_transporter,
    [LCARS_LAYOUT_KLINGON_ENGINEERING] = &layout_klingon_engineering,
    [LCARS_LAYOUT_KLINGON_STARDATE] = &layout_klingon_stardate,
    [LCARS_LAYOUT_ROMULAN_TRANSPORTER] = &layout_romulan_transporter,
    [LCARS_LAYOUT_ROMULAN_ENGINEERING] = &layout_romulan_engineering,
    [LCARS_LAYOUT_ROMULAN_STARDATE] = &layout_romulan_stardate,
    [LCARS_LAYOUT_KLINGON_TACTICAL] = &layout_klingon_tactical,
    [LCARS_LAYOUT_ROMULAN_TACTICAL] = &layout_romulan_tactical,
#endif
};

/**
 * @brief The layout on show.
 *
 * @return Its spec.
 */
static const LayoutSpec *layout(void)
{
    // the settings clamp the pick, and an unknown layout still draws Stardate rather than reading
    // past the table, as the frame lookup does
    uint8_t index = lcars_layout();

    return s_layouts[index < LCARS_LAYOUT_COUNT && s_layouts[index] ? index : LCARS_LAYOUT_STARDATE];
}

Culture layout_culture(void)
{
    return layout()->culture;
}

CultureColours layout_colours(void)
{
    return culture_colours_for_theme(layout()->culture, stardate_active_theme());
}

/// the clock's text slots as the last build placed them, the hours first on a stacked clock
static const Zone *s_clock_zones[ANIM_CLOCK_BOXES];
static void (*s_clock_texts[ANIM_CLOCK_BOXES])(char *out, size_t size);
static uint8_t s_clock_count;

/// what each clock slot read at the last look, so the minute change can tell which digits moved
static char s_clock_seen[ANIM_CLOCK_BOXES][16];

/**
 * @brief The width a piece of text takes in a font.
 *
 * @param text The text.
 * @param font The font.
 * @return Its width in pixels.
 */
static int text_width(const char *text, GFont font)
{
    return graphics_text_layout_get_content_size(text, font, GRect(0, 0, 1000, 200), GTextOverflowModeTrailingEllipsis,
                                                 GTextAlignmentLeft).w;
}

/**
 * @brief The box on screen that a clock slot's text takes, from one character to the end.
 *
 * The engine fits a slot's text with the largest of its zone's font tiers that holds it, with 2px to
 * spare, so the same pick is made here. The box runs the zone's full height and a pixel past the text
 * on each side, since the effects only touch the pixels in it that are not black.
 *
 * @param zone The slot's zone.
 * @param text The text it shows.
 * @param from The first character the box covers.
 * @return The box.
 */
static GRect clock_box(const Zone *zone, const char *text, int from)
{
    const FontId fonts[4] = {zone->font_id, zone->font_id_fallback, zone->font_id_fallback2, zone->font_id_fallback3};
    const GRect rects[4] = {zone->rect, zone->rect_fallback, zone->rect_fallback2, zone->rect_fallback3};
    int chosen = 0;

    for (int tier = 0; tier < 4; tier++)
    {
        if (tier > 0 && (rects[tier].size.w == 0 || rects[tier].size.h == 0))
        {
            break;
        }

        chosen = tier;

        if (text_width(text, fonts_get(fonts[tier])) <= rects[tier].size.w - 2)
        {
            break;
        }
    }

    GFont font = fonts_get(fonts[chosen]);
    GRect rect = rects[chosen];
    int whole = text_width(text, font);
    char head[16];

    snprintf(head, sizeof(head), "%.*s", from, text);

    int lead = from > 0 ? text_width(head, font) : 0;
    int left = zone->align == GTextAlignmentCenter ? rect.origin.x + (rect.size.w - whole) / 2
             : zone->align == GTextAlignmentRight  ? rect.origin.x + rect.size.w - whole
             : rect.origin.x;

    return GRect(left + lead - 1, rect.origin.y, whole - lead + 2, rect.size.h);
}

/**
 * @brief Note the clock's text slots from a fresh build.
 *
 * A slot that reads the same way as before keeps what it last read, so a rebuild on a tick, such as
 * a theme swap at sunset, still shows that minute's change. A new slot notes what it reads now.
 *
 * @param slots The slots the build made.
 * @param count How many.
 */
static void note_clock(const EngineSlot *slots, uint8_t count)
{
    uint8_t found = 0;

    for (uint8_t i = 0; i < count && found < ANIM_CLOCK_BOXES; i++)
    {
        bool clock = slots[i].zone == &layout_zones[ZONE_TIME] || slots[i].zone == &layout_zones[ZONE_MINUTES];

        if (!clock || !slots[i].text)
        {
            continue;
        }

        if (found >= s_clock_count || s_clock_texts[found] != slots[i].text)
        {
            slots[i].text(s_clock_seen[found], sizeof(s_clock_seen[0]));
        }

        s_clock_zones[found] = slots[i].zone;
        s_clock_texts[found] = slots[i].text;
        found++;
    }

    s_clock_count = found;
}

uint8_t stardate_frame_colour(int x, int y)
{
    return s_frame ? frame_runs_colour(s_frame, x, y) : 0;
}

uint8_t stardate_clock_boxes(AnimClockBox boxes[ANIM_CLOCK_BOXES])
{
    uint8_t count = 0;

    for (uint8_t i = 0; i < s_clock_count; i++)
    {
        char now[16];
        s_clock_texts[i](now, sizeof(now));

        if (now[0])
        {
            boxes[count++] = (AnimClockBox){.box = clock_box(s_clock_zones[i], now, 0), .colour = s_clock_zones[i]->color};
        }
    }

    return count;
}

uint8_t stardate_clock_changed(AnimClockBox boxes[ANIM_CLOCK_BOXES], bool measure)
{
    uint8_t count = 0;

    for (uint8_t i = 0; i < s_clock_count; i++)
    {
        char now[16];
        s_clock_texts[i](now, sizeof(now));

        // the box starts at the first character that differs and runs to the end, so 14:29 to 14:30
        // takes the 30, and text that changed length, such as 9:59 to 10:00, takes all of it
        int from = 0;

        while (now[from] && now[from] == s_clock_seen[i][from])
        {
            from++;
        }

        bool moved = strcmp(now, s_clock_seen[i]) != 0;
        bool same_length = strlen(now) == strlen(s_clock_seen[i]);

        if (measure && moved && now[from])
        {
            boxes[count++] = (AnimClockBox){.box = clock_box(s_clock_zones[i], now, same_length ? from : 0),
                                            .colour = s_clock_zones[i]->color};
        }

        snprintf(s_clock_seen[i], sizeof(s_clock_seen[i]), "%s", now);
    }

    return count;
}

GColor stardate_accent(void)
{
    return layout()->culture == CULTURE_STARFLEET ? bar_cap_for_theme(stardate_active_theme()) : layout_colours().mark;
}

uint8_t stardate_build(EngineSlot *out, uint8_t max, GRect bounds)
{
    const LayoutSpec *spec = layout();

    // the Klingon and Romulan layouts tint the cached glyphs in place, so leaving one empties the cache and the next
    // paint loads the white masters again
    static Culture s_was_culture;

    if (s_was_culture != CULTURE_STARFLEET && spec->culture == CULTURE_STARFLEET)
    {
        icons_cleanup();
    }

    s_was_culture = spec->culture;

#ifdef PBL_ROUND
    // each layout has its own words on the ring, and Stardate and Tactical have none, so another layout
    // lets go of the last one's
    static const LayoutSpec *s_was_spec;

    if (s_was_spec != spec)
    {
        ring_words_clear();
        s_was_spec = spec;
    }
#endif

    // the grids go first, since the cells' zones and the clock's place are read off them. then the
    // picks, which the cells' zones, the clock's place, and every paint read
    place_grids();
    resolve(s_ids, s_owner);

    // a layout that places the clock and the date only draws them where a cell holds them
    int clock_cell = spec->places_clock ? once_cell_in(s_ids, ONCE_CLOCK) : -1;
    int date_cell = spec->places_clock ? once_cell_in(s_ids, ONCE_DATE) : -1;
    place_zones(clock_cell, date_cell);

    // overlays first so they sit under the text readouts
    out[0] = (EngineSlot){.frame = bounds, .draw = draw_overlays};

    uint8_t count = spec->build(out, 1, !spec->places_clock || clock_cell >= 0, !spec->places_clock || date_cell >= 0);

    note_clock(out, count);
    return count;
}

bool stardate_apply_theme(void)
{
    return load_frame();
}

void stardate_teardown(void)
{
    icons_cleanup();
    layer_destroy(s_frame_layer);
    s_frame_layer = NULL;

    frame_runs_destroy(s_frame);
    s_frame = NULL;

#ifdef PBL_ROUND
    ring_words_clear();
#endif
    fonts_unload_all();
    s_loaded_frame = FRAME_NONE;  // force a reload if the window is recreated
}
