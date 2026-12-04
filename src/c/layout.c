/**
 * @file layout.c
 * @brief stardate-emery face: the zone table bound to shared readouts, the baked LCARS
 * frame, and the overlays draw-slot (battery + labels + glyphs). No shell. The face drives
 * the engine directly from main.
 */
#include "layout.h"

#include <string.h>

#include "ui/fonts.h"
#include "ui/engine/engine.h"
#include "ui/zone.h"
#include "dev/dev.h"
#include "draw/fonts.h"
#include "ops/ops.h"
#include "ops/ops_text.h"
#include "settings_schema.h"
#include "ui/readouts.h"
#include "ui/icon_cache.h"
#include "theme/theme.h"
#include "io/frame_link.h"
#include "io/frame_log.h"
#include "widgets/widgets.h"
#include "widgets/panels.h"
#include "io/stores/system_store.h"
#include "io/stores/weather_store.h"
#include "io/stores/time_store.h"
#include "clock/solar.h"
#include "role/role.h"
#include "system/settings/settings.h"
#include "system/settings/setting_values.h"

// --- Zone Table ---
// the clock, the date, the coordinates, and Engineering's minutes and its core's word and reading. readouts are
// white on the black field, and the words on the rail are black like its numerals
//
// only what every layout shares is set here. each layout's place function below puts the rest, its
// places, sizes, and alignments, on every build
static Zone layout_zones[ZONE_COUNT] = {
    [ZONE_TIME]     = {.align = GTextAlignmentCenter, .color = GColorWhite},
    [ZONE_MERIDIEM] = {.color = GColorWhite},
    [ZONE_DATE]     = {.align = GTextAlignmentCenter, .color = GColorWhite},
    [ZONE_LAT]      = {.font_id = FONT_ANTONIO_12, .color = COORD_TEXT_COLOR},
    [ZONE_LON]      = {.font_id = FONT_ANTONIO_12, .color = COORD_TEXT_COLOR},
    [ZONE_MINUTES]  = {.font_id = FONT_ANTONIO_100, .align = GTextAlignmentCenter},
    [ZONE_POWER]    = {.font_id = FONT_ANTONIO_12, .color = COORD_TEXT_COLOR},
    [ZONE_CORE_WORD] = {.font_id = FONT_ANTONIO_12, .color = COORD_TEXT_COLOR},
};

/**
 * @brief The clock's hours, or the whole reading when it has no colon to split at, as .beats does.
 *
 * @param out The buffer.
 * @param size Its size.
 */
static void layout_hours_text(char *out, size_t size)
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

/**
 * @brief The clock's minutes, or nothing for a reading with no colon.
 *
 * @param out The buffer.
 * @param size Its size.
 */
static void layout_minutes_text(char *out, size_t size)
{
    char time[16];
    readout_time(time, sizeof(time));

    const char *colon = strchr(time, ':');
    snprintf(out, size, "%s", colon ? colon + 1 : "");
}

/**
 * @brief Whether the clock reads .beats rather than the time.
 *
 * @return True when Time Format is .beats.
 */
static bool layout_clock_is_beats(void)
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
#define AREAS_MAX 3

_Static_assert(LCARS_ENGINEERING_CELLS <= CELLS_MAX, "the cell arrays have to hold Engineering's column");
_Static_assert(LCARS_TRANSPORTER_CELLS <= CELLS_MAX, "the cell arrays have to hold Transporter's two grids");
_Static_assert(LCARS_KLINGON_TRANSPORTER_CELLS <= CELLS_MAX, "the cell arrays have to hold Klingon Transporter's six");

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

// Klingon Engineering's panels: Engineering's column of six, down the right beside the tall hexagon, or
// down the left when mirrored. place_grids puts the column on its side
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

// the layout and side on show, which are Stardate's while the frame the settings want is not on the watch
static uint8_t shown_layout(void);
static bool layout_rail_right(void);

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
 * @brief Where something on the rail sits, given its place with the rail on the left. With the rail
 * down the right it flips across the screen.
 *
 * @param box Its place with the rail on the left.
 * @return Its place on the screen.
 */
static GRect layout_on_rail(GRect box)
{
    if (layout_rail_right())
    {
        box.origin.x = PBL_DISPLAY_WIDTH - box.origin.x - box.size.w;
    }

    return box;
}

/**
 * @brief Puts the Starfleet grids' columns inside the frame, so a panel stays in the column it was set in.
 *
 * Engineering's column turns with the rail instead, so with the rail down the right its panels run down
 * the left edge and the clock sits beside the rail, the same way round as its frame.
 */
static void layout_starfleet_place_grids(void)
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
 * @brief Puts Klingon Engineering's column on the side the rail leaves it, so with the rail down the
 * right its panels run down the left, the same way round as its frame.
 */
static void layout_klingon_place_grids(void)
{
    GRect klingon_col = layout_on_rail(GRect(KLINGON_ENGINEERING_COL, 0, KLINGON_ENGINEERING_R - KLINGON_ENGINEERING_COL, 0));

    s_klingon_engineering_grid.col_x[0] = klingon_col.origin.x;
    s_klingon_engineering_grid.col_right[0] = klingon_col.origin.x + klingon_col.size.w;
}

/** @brief Puts every grid's columns where the rail of the layout on show leaves them. */
static void place_grids(void)
{
    layout_starfleet_place_grids();
    layout_klingon_place_grids();
}

// --- Layouts ---
// what sets each layout apart, read through layout() rather than tested for by name. a layout is a
// LayoutSpec of its own, listed in s_layouts at the foot of this file: its grids, where its picks are
// saved, and its own functions for the chrome it draws, where its text goes, and which text slots it
// builds

/** @brief One layout: its panels, and what it draws and places around them. */
typedef struct
{
    OpsGrid *grids;                ///< its panel grids, one an area, from the top
    uint8_t areas;                 ///< how many grids it has
    uint8_t (*pick)(int cell);     ///< where a cell's saved pick is read from
    bool places_clock;             ///< the clock and the date are panels the wearer places once each
    uint32_t big_font;             ///< the stacked clock's font resource, which only loads while it is on show, or 0 for none
    bool theme_text;               ///< a text zone takes the theme's colour, so a theme switch rebuilds
    bool angular;                  ///< the Klingon look: its own colours, and words and rules over the panels in place of bars
    bool (*shows_gauge)(uint8_t id); ///< whether one of its rail gauges is set to a pick, or NULL for a layout with none
    void (*chrome)(GContext *ctx); ///< draws what it adds over its frame besides the panels
    void (*place)(int clock_cell, int date_cell); ///< puts its clock, date, and rail words
    uint8_t (*build)(EngineSlot *out, uint8_t i, bool clock, bool date); ///< adds its text slots after the overlays
} LayoutSpec;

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
 * @brief What a cell is saved as showing, before the shape rules.
 *
 * @param cell The cell, across all the layout's grids.
 * @return An OpsId.
 */
static uint8_t stored_pick(int cell)
{
    return layout()->pick(cell);
}

/**
 * @brief What a Stardate cell is saved as showing. Its four cells each have their own setting.
 *
 * @param cell The cell, 0 to 3.
 * @return An OpsId.
 */
static uint8_t layout_stardate_pick(int cell)
{
    static uint8_t (*const slots[])(void) = {
        lcars_slot_lt, lcars_slot_lb, lcars_slot_rt, lcars_slot_rb,
    };

    return slots[cell]();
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

// main.c asks the three below whenever it sets up the clock, which can be before a build, so each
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

bool stardate_gauge_shows(uint8_t id)
{
    return layout()->shows_gauge && layout()->shows_gauge(id);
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
    int x = grid->col_x[ops_cell_col(grid, slot)];
    int y = layout_cell_bar_y(cell);
    int right = grid->col_right[ops_cell_col(grid, slot)];
    bool has_icon = ops_icon(ops_entry(layout_pick(cell))) != 0;

    s_cell_zones[cell] = has_icon ? (Zone)OPS_ZONE(x, y, right) : (Zone)OPS_ZONE_WIDE(x, y, right);

    if (layout()->angular)
    {
        s_cell_zones[cell].color = klingon_colours_for_theme(stardate_active_theme()).reading;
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
    fonts_register(FONT_ANTONIO_62, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_62)));
    fonts_register(FONT_ANTONIO_36, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_36)));
    fonts_register(FONT_ANTONIO_32, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_32)));
    fonts_register(FONT_ANTONIO_28, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_28)));
    fonts_register(FONT_ANTONIO_24, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_24)));
    fonts_register(FONT_ANTONIO_20, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_20)));
    fonts_register(FONT_ANTONIO_16, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_16)));
    fonts_register(FONT_ANTONIO_14, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_14)));
    fonts_register(FONT_ANTONIO_12, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_12)));
    fonts_register(FONT_ANTONIO_10, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_ANTONIO_10)));
}

// --- LCARS frame ---
static BitmapLayer *s_frame_layer;
static GBitmap *s_frame_bitmap;

/** @brief What a frame load changed. */
typedef enum
{
    FRAME_SAME,     ///< nothing, since the frame on show was already right
    FRAME_NEW,      ///< the frame, in the same layout and side
    FRAME_NEW_FACE, ///< the layout or its side too, so every panel and rail moves
} FrameChange;

/**
 * The face on show. While the watch has the frame the settings want, it is the layout, side, and
 * theme they want. While it does not, it stays the face already on show for a few seconds if the
 * phone is there to send the frame, and otherwise it is Stardate, unmirrored, in Classic, whose frame
 * the watch keeps, so the whole face draws as one Stardate Classic face. The settings keep what the wearer picked
 * either way, and the wanted face comes back as soon as its frame arrives.
 */
static struct
{
    bool set;        ///< false until it is first worked out, and again after teardown
    uint8_t layout;  ///< the LcarsLayout on show
    bool rail_right; ///< whether its rail is down the right
    uint8_t theme;   ///< the theme on show, which every paint reads its colours from
    uint16_t id;     ///< its frame's id
    uint8_t from;    ///< a FrameSource
} s_shown;

static uint8_t wanted_theme(void);

/** @brief Puts the face on show back to Stardate Classic, unmirrored, with the frame the watch keeps. */
static void show_fallback(void)
{
    uint16_t id = frame_id_for(0, LCARS_LAYOUT_STARDATE, false);

    s_shown.layout = LCARS_LAYOUT_STARDATE;
    s_shown.rail_right = false;
    s_shown.theme = 0;
    s_shown.id = id;
    s_shown.from = frame_link_source(id);
}

/**
 * @brief Works out the face to show from the settings and the frames the watch has.
 *
 * frame_link_pick asks for a frame the watch doesn't have. While the phone is there, the face on show
 * stays up so the new pick replaces it in one step. With the phone away, with nothing on show yet, or
 * once the hold runs out, the face shows Stardate Classic until the frame comes.
 */
static void decide_shown(void)
{
    uint8_t theme = wanted_theme();
    uint8_t layout = lcars_layout();
    bool rail_right = lcars_rail_right();
    uint16_t id = frame_id_for(theme, layout, rail_right);
    FrameShow show = frame_link_pick(id, s_shown.set);

    s_shown.set = true;

    if (show == FRAME_SHOW_KEEP)
    {
        return;
    }

    if (show == FRAME_SHOW_FALLBACK)
    {
        show_fallback();
        return;
    }

    s_shown.layout = layout;
    s_shown.rail_right = rail_right;
    s_shown.theme = theme;
    s_shown.id = id;
    s_shown.from = frame_link_source(id);
}

/** @brief The layout on show, which is what the engine builds and every paint draws. */
static uint8_t shown_layout(void)
{
    if (!s_shown.set)
    {
        decide_shown();
    }

    return s_shown.layout;
}

/** @brief Whether the rail of the layout on show is down the right. */
static bool layout_rail_right(void)
{
    if (!s_shown.set)
    {
        decide_shown();
    }

    return s_shown.rail_right;
}

/**
 * @brief (Re)load the frame for the face the settings want, or for Stardate Classic while the watch
 * does not have that frame yet.
 *
 * Where the frame comes from is settled before the old one is let go, so the two are never both held.
 *
 * @return What changed.
 */
static FrameChange load_frame(void)
{
    bool had = s_shown.set && s_frame_bitmap;
    uint8_t old_layout = s_shown.layout;
    bool old_rail_right = s_shown.rail_right;
    uint8_t old_theme = s_shown.theme;
    uint16_t old_id = s_shown.id;
    uint8_t old_from = s_shown.from;

    decide_shown();

    if (had && s_shown.id == old_id && s_shown.theme == old_theme && s_shown.from == old_from &&
        s_shown.layout == old_layout && s_shown.rail_right == old_rail_right)
    {
        return FRAME_SAME;
    }

    if (s_frame_bitmap)
    {
        gbitmap_destroy(s_frame_bitmap);
        s_frame_bitmap = NULL;
    }

    s_frame_bitmap = frame_link_load(s_shown.id);

    // a kept frame that won't decode, such as when the heap is short, shows Stardate Classic rather
    // than a black screen under the panels
    if (!s_frame_bitmap && s_shown.from == FRAME_SOURCE_CACHE)
    {
        show_fallback();
        s_frame_bitmap = frame_link_load(s_shown.id);
    }

    if (s_frame_layer)
    {
        bitmap_layer_set_bitmap(s_frame_layer, s_frame_bitmap);
    }

    FRAME_LOG("frames: show %d src=%s theme %d layout %d, heap %d", (int)s_shown.id,
              s_shown.from == FRAME_SOURCE_CACHE ? "cache" : s_shown.from == FRAME_SOURCE_RESOURCE ? "res" : "none",
              (int)s_shown.theme, (int)s_shown.layout, (int)heap_bytes_free());

    return had && s_shown.layout == old_layout && s_shown.rail_right == old_rail_right ? FRAME_NEW : FRAME_NEW_FACE;
}

/**
 * @brief Whether the sun is down right now, from the sunrise and sunset the phone sent.
 *
 * Before the phone has sent either, it falls back to a plain six-to-eighteen day, so night still
 * means night rather than reading as day all the time.
 *
 * @return True while it is dark.
 */
static bool is_night(void)
{
    int rise = weather_store_sunrise();
    int set = weather_store_sunset();

    // the two readings arrive together, so a missing one means neither is known. fall back to the
    // whole plain day rather than pairing a real time with a made-up one
    if (rise < 0 || set < 0)
    {
        rise = 6 * 60;
        set = 18 * 60;
    }

    const struct tm *now = time_store_tm();
    int now_min = now->tm_hour * 60 + now->tm_min;

    return solar_day_progress(rise, set, now_min) < 0;
}

/**
 * @brief The theme the face wants right now, whether or not the watch has its frame yet.
 *
 * In Fixed mode this is the picked theme. In Day / Night / Quiet mode it is the night or Quiet Time
 * theme when those are on and in effect, and the picked one otherwise.
 *
 * @return A theme setting value.
 */
static uint8_t wanted_theme(void)
{
    uint8_t day = settings_u8(SETTING_THEME);

    if (lcars_theme_mode() != THEME_MODE_DAYNIGHT)
    {
        return day;
    }

    // Quiet Time wins over night, and each override only counts when its own toggle is on
    Role role = role_pick(quiet_time_is_active(), lcars_use_quiet_theme(),
                          is_night(), lcars_use_night_theme());

    switch (role)
    {
        case ROLE_QUIET:
            return lcars_quiet_theme();
        case ROLE_NIGHT:
            return lcars_night_theme();
        default:
            return day;
    }
}

uint8_t stardate_active_theme(void)
{
    if (!s_shown.set)
    {
        decide_shown();
    }

    return s_shown.theme;
}

bool stardate_refresh_theme(void)
{
    FrameChange change = load_frame();

    // Engineering's minutes take the theme's word colour when the engine makes their layer, so a
    // Day / Night or Quiet switch that loads another frame rebuilds to repaint them in the new one.
    // that is a rebuild a few times a day at most, against keeping the colour on every tick
    if (change == FRAME_NEW && layout()->theme_text)
    {
        engine_rebuild();
    }

    return change == FRAME_NEW_FACE;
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
    OpsChrome chrome = {.grid = grid, .labels_right = lcars_labels_right(), .angular = layout()->angular};

    for (int slot = 0; slot < ops_cell_count(grid); slot++)
    {
        const OpsReadout *entry = ops_entry(area_ids[slot]);
        chrome.label[slot] = ops_label(entry);
        chrome.icon[slot] = ops_icon(entry);
        chrome.shape[slot] = ops_shape(area_ids[slot]);
        chrome.covered[slot] = area_owner[slot] >= 0 && area_owner[slot] != slot;
        chrome.bare[slot] = entry->bare;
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

/** @brief Whether Engineering's core is set to a pick. */
static bool layout_engineering_shows_gauge(uint8_t id)
{
    return lcars_engineering_core() == id;
}

/** @brief Whether either of Transporter's gauges is set to a pick. */
static bool layout_transporter_shows_gauge(uint8_t id)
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

void stardate_setup(Window *window)
{
    load_fonts();

    Layer *root = window_get_root_layer(window);
    window_set_background_color(window, GColorBlack);

    // the frame bitmap sits at the bottom under the engine's slot layers
    s_frame_layer = bitmap_layer_create(layer_get_bounds(root));
    layer_add_child(root, bitmap_layer_get_layer(s_frame_layer));
    load_frame();

    widgets_load();
}

/**
 * @brief Set the clock's zones: the time's place and font, and its AM/PM's place.
 *
 * @param time Where the time sits.
 * @param font Its font.
 * @param meridiem Where its AM/PM sits.
 */
static void layout_set_clock(GRect time, FontId font, GRect meridiem)
{
    layout_zones[ZONE_TIME].rect = time;
    layout_zones[ZONE_TIME].font_id = font;
    layout_zones[ZONE_MERIDIEM].rect = meridiem;
}

/**
 * @brief Set the date's zone, its place and font at each of its four steps down.
 *
 * @param fonts The font at each step, biggest first.
 * @param rects The place at each step. A zero-sized place skips its step.
 */
static void layout_set_date(const FontId fonts[4], const GRect rects[4])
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
 * @brief Put the text where the layout on show wants it, on the side of the face the rail leaves it.
 *
 * @param clock_cell The cell the clock fills on a layout that places it, or -1.
 * @param date_cell The cell the date fills on a layout that places it, or -1.
 */
static void place_zones(int clock_cell, int date_cell)
{
    // the words on the rail sit against its edge nearest the panels, so they turn with it
    GTextAlignment rail_align = layout_rail_right() ? GTextAlignmentLeft : GTextAlignmentRight;
    int zones_on_rail[] = {ZONE_LAT, ZONE_LON};

    for (size_t index = 0; index < ARRAY_LENGTH(zones_on_rail); index++)
    {
        layout_zones[zones_on_rail[index]].align = rail_align;
    }

    // the clock is white and the AM or PM a small white word tucked against it, unless the layout
    // moves or recolours them
    layout_zones[ZONE_TIME].color = GColorWhite;
    layout_zones[ZONE_MERIDIEM].font_id = FONT_ANTONIO_10;
    layout_zones[ZONE_MERIDIEM].align = GTextAlignmentRight;
    layout_zones[ZONE_MERIDIEM].color = GColorWhite;

    layout()->place(clock_cell, date_cell);
}

// the build below writes at most the overlays, the clock and its AM/PM, the date, twelve cells, and
// the two coordinates without reading max, so the engine's cap has to hold them. pebble.appinfo.json
// raises it, and a slot added below raises this count too
_Static_assert(ENGINE_SLOTS_MAX >= 18, "stardate_build writes up to eighteen slots");

/**
 * @brief Add a text slot for every cell. A cell under a tall, wide, or full panel keeps its text
 * layer and reads as empty, since the panel paints itself over the overlays.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @return The next free slot after the cells.
 */
static uint8_t layout_add_cells(EngineSlot *out, uint8_t i)
{
    for (int cell = 0; cell < cell_count(); cell++)
    {
        out[i++] = (EngineSlot){.zone = cell_zone(cell), .text = s_cell_text[cell]};
    }

    return i;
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

/**
 * @brief Transporter's text slots: the clock and the cells. Its date and the gauges are part of its
 * chrome.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @param clock Unused, since its clock always shows.
 * @param date Unused, since its date is part of its chrome.
 * @return The next free slot.
 */
static uint8_t layout_build_transporter(EngineSlot *out, uint8_t i, bool clock, bool date)
{
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_TIME],     .text = readout_time};
    out[i++] = (EngineSlot){.zone = &layout_zones[ZONE_MERIDIEM], .text = readout_meridiem};
    return layout_add_cells(out, i);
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

static const LayoutSpec layout_starfleet_stardate = {
    .grids = &s_stardate_grid, .areas = 1, .pick = layout_stardate_pick,
    .chrome = stardate_chrome, .place = place_stardate, .build = build_framed,
};

static const LayoutSpec layout_starfleet_tactical = {
    .grids = s_tactical_grids, .areas = AREAS_MAX, .pick = lcars_slot_tactical, .places_clock = true,
    .chrome = tactical_chrome, .place = place_tactical, .build = build_framed,
};

static const LayoutSpec layout_starfleet_engineering = {
    .grids = &s_engineering_grid, .areas = 1, .pick = lcars_slot_engineering, .big_font = RESOURCE_ID_FONT_ANTONIO_100,
    .theme_text = true, .shows_gauge = layout_engineering_shows_gauge, .chrome = engineering_chrome,
    .place = place_engineering, .build = build_engineering,
};

static const LayoutSpec layout_starfleet_transporter = {
    .grids = s_transporter_grids, .areas = 2, .pick = lcars_slot_transporter,
    .shows_gauge = layout_transporter_shows_gauge, .chrome = transporter_chrome, .place = place_transporter,
    .build = layout_build_transporter,
};

// Klingon Transporter shares Transporter's two gauges, and its clock and cells build the way
// Transporter's do
static const LayoutSpec layout_klingon_transporter = {
    .grids = &s_klingon_transporter_grid, .areas = 1, .pick = lcars_slot_klingon_transporter, .angular = true, .theme_text = true,
    .shows_gauge = layout_transporter_shows_gauge, .chrome = klingon_transporter_chrome, .place = place_klingon_transporter,
    .build = layout_build_transporter,
};

// Klingon Engineering shares Engineering's six picks and its power core pick
static const LayoutSpec layout_klingon_engineering = {
    .grids = &s_klingon_engineering_grid, .areas = 1, .pick = lcars_slot_engineering, .angular = true,
    .theme_text = true, .big_font = RESOURCE_ID_FONT_ANTONIO_80, .shows_gauge = layout_engineering_shows_gauge,
    .chrome = klingon_engineering_chrome, .place = place_klingon_engineering, .build = build_klingon_engineering,
};

// Klingon Stardate shares the Stardate layout's four picks
static const LayoutSpec layout_klingon_stardate = {
    .grids = &s_klingon_stardate_grid, .areas = 1, .pick = layout_stardate_pick, .angular = true, .theme_text = true,
    .chrome = klingon_stardate_chrome, .place = place_klingon_stardate, .build = build_klingon_stardate,
};

// every layout's spec, in LcarsLayout order
static const LayoutSpec *const s_layouts[LCARS_LAYOUT_COUNT] = {
    [LCARS_LAYOUT_STARDATE] = &layout_starfleet_stardate,
    [LCARS_LAYOUT_TACTICAL] = &layout_starfleet_tactical,
    [LCARS_LAYOUT_ENGINEERING] = &layout_starfleet_engineering,
    [LCARS_LAYOUT_TRANSPORTER] = &layout_starfleet_transporter,
    [LCARS_LAYOUT_KLINGON_TRANSPORTER] = &layout_klingon_transporter,
    [LCARS_LAYOUT_KLINGON_ENGINEERING] = &layout_klingon_engineering,
    [LCARS_LAYOUT_KLINGON_STARDATE] = &layout_klingon_stardate,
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
    uint8_t index = shown_layout();

    return s_layouts[index < LCARS_LAYOUT_COUNT ? index : LCARS_LAYOUT_STARDATE];
}

bool layout_is_klingon(void)
{
    return layout()->angular;
}

uint8_t stardate_build(EngineSlot *out, uint8_t max, GRect bounds)
{
    const LayoutSpec *spec = layout();

    // the Klingon layouts tint the cached glyphs in place, so leaving one empties the cache and the next
    // paint loads the white masters again
    static bool s_was_klingon;

    if (s_was_klingon && !spec->angular)
    {
        icons_cleanup();
    }

    s_was_klingon = spec->angular;

    // the stacked clock's font is several KB of heap, so it is only loaded for a layout that draws with
    // it. the registry has no way to empty one slot, so any other layout parks the small Antonio 10 there
    // instead, which frees the big one. the engine has already pulled down the old layers
    fonts_swap(FONT_ANTONIO_100, spec->big_font ? spec->big_font : RESOURCE_ID_FONT_ANTONIO_10);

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

    return spec->build(out, 1, !spec->places_clock || clock_cell >= 0, !spec->places_clock || date_cell >= 0);
}

void stardate_apply_theme(void)
{
    load_frame();
}

bool stardate_reload_frame(void)
{
    return load_frame() != FRAME_SAME;
}

int stardate_frames_needed(uint16_t *out)
{
    uint8_t layout = lcars_layout();
    bool rail_right = lcars_rail_right();
    uint8_t themes[FRAME_LINK_NEEDS_MAX] = {wanted_theme(), settings_u8(SETTING_THEME)};
    int theme_count = 2;

    // the night and Quiet Time frames come ahead of time, so the swap at dusk or at Quiet Time has them
    // whether or not the phone is there then
    if (lcars_theme_mode() == THEME_MODE_DAYNIGHT)
    {
        if (lcars_use_night_theme())
        {
            themes[theme_count++] = lcars_night_theme();
        }

        if (lcars_use_quiet_theme())
        {
            themes[theme_count++] = lcars_quiet_theme();
        }
    }

    int count = 0;

    for (int at = 0; at < theme_count; at++)
    {
        uint16_t id = frame_id_for(themes[at], layout, rail_right);
        bool repeat = false;

        for (int seen = 0; seen < count; seen++)
        {
            repeat = repeat || out[seen] == id;
        }

        if (!repeat)
        {
            out[count++] = id;
        }
    }

    return count;
}

void stardate_teardown(void)
{
    widgets_unload();
    icons_cleanup();
    bitmap_layer_destroy(s_frame_layer);
    s_frame_layer = NULL;

    if (s_frame_bitmap)
    {
        gbitmap_destroy(s_frame_bitmap);
        s_frame_bitmap = NULL;
    }

    fonts_unload_all();
    frame_link_end_hold();
    s_shown.set = false;  // force a reload if the window is recreated
}
