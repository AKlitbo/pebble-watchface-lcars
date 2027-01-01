/**
 * @file layout_internal.h
 * @brief What the layout files share: the text zones, the shape of a layout's spec, the helpers both
 * families call, and each layout's spec. Only layout.c and the family files include it.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "ui/zone.h"
#include "ui/fonts.h"
#include "ui/engine/engine.h"
#include "ops/ops.h"
#include "theme/theme.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

// --- Zone (text slot) ids ---
// face-owned slot vocabulary. layout.c holds a Zone table indexed by these, layout_zones, and the engine
// loops it to build the text layers
//
// the ops cells are not in here. what they show comes from the catalogue in ops/, their bar word
// and glyph follow the pick, and layout.c works their zones out from the grid of the layout on show
enum
{
    ZONE_TIME,
    ZONE_MERIDIEM,
    ZONE_DATE,
    ZONE_LAT,
    ZONE_LON,
    ZONE_MINUTES,
    ZONE_POWER,
    ZONE_CORE_WORD,
    ZONE_COUNT
};

// the font step-down nudges in the order the Zone tiers try them
// Antonio 16 then 14 then 12
#define OPS_DY_FB 1
#define OPS_DY_FB2 3

// --- Layouts ---
// what sets each layout apart, read through layout() rather than tested for by name. a layout is a
// LayoutSpec of its own, which layout.c lists in s_layouts: its grids, where its picks are saved, and its
// own functions for the chrome it draws, where its text goes, and which text slots it builds

/** @brief One layout: its panels, and what it draws and places around them. */
typedef struct
{
    OpsGrid *grids;                ///< its panel grids, one an area, from the top
    uint8_t areas;                 ///< how many grids it has
    uint8_t (*pick)(int cell);     ///< where a cell's saved pick is read from
    bool places_clock;             ///< the clock and the date are panels the wearer places once each
    uint32_t big_font;             ///< the stacked clock's font resource, which only loads while it is on show, or 0 for none
    Culture culture;               ///< its look, and for Klingon its own colours and words and rules over the panels in place of bars
    bool (*shows_gauge)(uint8_t id); ///< whether one of its rail gauges is set to a pick, or NULL for a layout with none
    void (*chrome)(GContext *ctx); ///< draws what it adds over its frame besides the panels
    void (*place)(int clock_cell, int date_cell); ///< puts its clock, date, and rail words
    uint8_t (*build)(EngineSlot *out, uint8_t i, bool clock, bool date); ///< adds its text slots after the overlays
} LayoutSpec;

extern const LayoutSpec layout_starfleet_stardate;     ///< the Stardate layout
extern const LayoutSpec layout_starfleet_tactical;     ///< Tactical
extern const LayoutSpec layout_starfleet_engineering;  ///< Engineering
extern const LayoutSpec layout_starfleet_transporter;  ///< Transporter
extern const LayoutSpec layout_klingon_transporter;    ///< Klingon Transporter
extern const LayoutSpec layout_klingon_engineering;    ///< Klingon Engineering
extern const LayoutSpec layout_klingon_stardate;       ///< Klingon Stardate
extern const LayoutSpec layout_romulan_transporter;    ///< Romulan Transporter
extern const LayoutSpec layout_romulan_engineering;    ///< Romulan Engineering
extern const LayoutSpec layout_romulan_stardate;       ///< Romulan Stardate
extern const LayoutSpec layout_klingon_tactical;       ///< Klingon Tactical
extern const LayoutSpec layout_romulan_tactical;       ///< Romulan Tactical

// the round watch's own, which stand in for the twelve above, and then Orbit, which emery has no version of
extern const LayoutSpec layout_round_stardate;     ///< the Stardate layout in a ring
extern const LayoutSpec layout_round_tactical;     ///< Tactical in a ring
extern const LayoutSpec layout_round_engineering;  ///< Engineering, with the core as part of the ring
extern const LayoutSpec layout_round_transporter;  ///< Transporter, with a gauge up each side of the ring
extern const LayoutSpec layout_round_klingon_stardate;     ///< Klingon Stardate
extern const LayoutSpec layout_round_klingon_tactical;     ///< Klingon Tactical
extern const LayoutSpec layout_round_klingon_engineering;  ///< Klingon Engineering
extern const LayoutSpec layout_round_klingon_transporter;  ///< Klingon Transporter
extern const LayoutSpec layout_round_romulan_stardate;     ///< Romulan Stardate
extern const LayoutSpec layout_round_romulan_tactical;     ///< Romulan Tactical
extern const LayoutSpec layout_round_romulan_engineering;  ///< Romulan Engineering
extern const LayoutSpec layout_round_romulan_transporter;  ///< Romulan Transporter
extern const LayoutSpec layout_round_orbit;                ///< Orbit
extern const LayoutSpec layout_round_klingon_orbit;        ///< Klingon Orbit
extern const LayoutSpec layout_round_romulan_orbit;        ///< Romulan Orbit

// --- Text Zones ---

/**
 * @brief Every text zone. layout.c sets what every layout shares, and each layout's place function puts
 * the rest on every build.
 */
extern Zone layout_zones[ZONE_COUNT];

/**
 * @brief Set the clock's zones: the time's place and font, and its AM/PM's place.
 *
 * @param time Where the time sits.
 * @param font Its font.
 * @param meridiem Where its AM/PM sits.
 */
void layout_set_clock(GRect time, FontId font, GRect meridiem);

/**
 * @brief Set the date's zone, its place and font at each of its four steps down.
 *
 * @param fonts The font at each step, biggest first.
 * @param rects The place at each step. A zero-sized place skips its step.
 */
void layout_set_date(const FontId fonts[4], const GRect rects[4]);

// --- Rail Side ---


/**
 * @brief Where something on the rail sits, given its place with the rail on the left. With the rail
 * down the right it flips across the screen.
 *
 * @param box Its place with the rail on the left.
 * @return Its place on the screen.
 */
GRect layout_on_rail(GRect box);

/**
 * @brief Where something on the right side of the face sits, given its place on the left side.
 *
 * @param box Its place on the left side.
 * @return The same place mirrored onto the right side.
 */
static inline GRect layout_mirrored(GRect box)
{
    box.origin.x = PBL_DISPLAY_WIDTH - box.origin.x - box.size.w;
    return box;
}

/**
 * @brief Puts a one column grid's column on the side the rail leaves it, so with the rail down the right
 * its panels run down the left, the same way round as its frame.
 *
 * @param grid The grid.
 * @param x The column's left edge with the rail on the left.
 * @param right How far its readings run with the rail on the left.
 */
void layout_place_column(OpsGrid *grid, int x, int right);

/**
 * @brief Puts the Starfleet grids' columns inside the frame, so a panel stays in the column it was set in.
 *
 * Engineering's column turns with the rail instead, so with the rail down the right its panels run down
 * the left edge and the clock sits beside the rail, the same way round as its frame.
 */
void layout_starfleet_place_grids(void);

/** @brief Puts the round Starfleet layouts' columns on the side the rail leaves them. */
void layout_round_place_grids(void);

/** @brief Puts round Klingon Stardate's columns on the side the rail leaves them. */
void layout_round_klingon_place_grids(void);

/** @brief Puts round Romulan Stardate's columns on the side the rail leaves them. */
void layout_round_romulan_place_grids(void);

/**
 * @brief Puts a round grid of two columns on the side the rail leaves it. Its columns keep their order.
 *
 * @param grid The grid.
 * @param x Its left edge with the rail on the left.
 */
void layout_round_place_grid(OpsGrid *grid, int x);

/// Tactical's three grids, the most any layout has
#define AREAS_MAX 3

/// Tactical's three grids, which Klingon and Romulan Tactical share, placed by layout_starfleet_place_grids
extern OpsGrid layout_tactical_grids[AREAS_MAX];

/// the same three on a round watch, placed by layout_round_place_grids
extern OpsGrid layout_round_tactical_grids[AREAS_MAX];

// a full clock's AM/PM and a full date, measured from the left edge and the first bar of the grid they sit
// in. on a round watch the date sits 6 rows nearer its bar, which keeps it clear of the strip under
// Stardate's
#ifdef PBL_ROUND
#define FULL_MERIDIEM_X 96
#define FULL_MERIDIEM_Y 0
#define FULL_DATE_Y 9
#else
#define FULL_MERIDIEM_X 98
#define FULL_MERIDIEM_Y (-3)
#define FULL_DATE_Y 15
#endif

/**
 * @brief Puts the date under its bar in the big banner size, stepping down from Antonio 36 to 24 to fit a
 * long format.
 *
 * @param left The left edge of the grid it sits over, as place_grids put it.
 * @param y The bar's top row.
 */
void layout_place_full_date(int left, int y);

/**
 * @brief Puts Tactical's clock and date in the cells that hold them, at the size each pick asks for.
 *
 * Klingon and Romulan Tactical start from this and then recolour both.
 *
 * @param clock_cell The cell the clock fills, or -1.
 * @param date_cell The cell the date fills, or -1.
 */
void layout_place_clock_and_date(int clock_cell, int date_cell);

/**
 * @brief The text slots of the Stardate layout and the Tacticals: the clock and the date where they show,
 * the cells, and the coordinates when asked for.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @param clock Whether the clock is on the face.
 * @param date Whether the date is on the face.
 * @param coords Whether the coordinates are text slots, which they are not on a layout that draws them
 * with its chrome.
 * @return The next free slot.
 */
uint8_t layout_build_tactical(EngineSlot *out, uint8_t i, bool clock, bool date, bool coords);

/**
 * @brief Puts Klingon Engineering's column on the side the rail leaves it, so with the rail down the
 * right its panels run down the left, the same way round as its frame.
 */
void layout_klingon_place_grids(void);

/**
 * @brief Puts Romulan Engineering's column on the side the rail leaves it, so with the rail down the
 * right its panels run down the left, the same way round as its frame.
 */
void layout_romulan_place_grids(void);

// --- The Stacked Clock ---

/** @brief Where a layout's stacked clock sits, with the rail on the left. */
typedef struct
{
    GRect hours;      ///< the hours, in the layout's big font
    GRect meridiem;   ///< the AM or PM between the two
    GRect minutes;    ///< the minutes, in the same font
    GRect beats;      ///< a .beats reading, which stands alone in Antonio 62
    GRect beats_word; ///< the .BEATS under it
} StackedClock;

/**
 * @brief Puts the stacked clock in its boxes: the hours over the minutes with the AM or PM between them, or a
 * .beats reading alone across the middle with .BEATS under it.
 *
 * The minutes take the theme's word colour. On a Klingon or Romulan layout the hours and the AM or PM take
 * its clock colour too, where the LCARS ones leave both white.
 *
 * @param boxes Its boxes.
 */
void layout_place_stacked_clock(const StackedClock *boxes);

/**
 * @brief The clock's hours, or the whole reading when it has no colon to split at, as .beats does.
 *
 * @param out The buffer.
 * @param size Its size.
 */
void layout_hours_text(char *out, size_t size);

/**
 * @brief The clock's minutes, or nothing for a reading with no colon.
 *
 * @param out The buffer.
 * @param size Its size.
 */
void layout_minutes_text(char *out, size_t size);

/**
 * @brief Whether the clock reads .beats rather than the time.
 *
 * @return True when Time Format is .beats.
 */
bool layout_clock_is_beats(void);

/**
 * @brief Engineering's word between the hours and the minutes, AM or PM, or .BEATS under a .beats reading.
 *
 * @param out The buffer.
 * @param size Its size.
 */
void layout_engineering_meridiem_text(char *out, size_t size);

// --- Cells and Picks ---

/**
 * @brief The row of the screen a cell's bar starts on.
 *
 * @param cell The cell, across all the layout's grids.
 * @return The bar's top row.
 */
int layout_cell_bar_y(int cell);

/**
 * @brief What a cell is showing, as of the last build.
 *
 * @param cell The cell, across all the layout's grids.
 * @return An OpsId.
 */
uint8_t layout_pick(int cell);

/**
 * @brief Whether Engineering's core is set to a pick.
 *
 * @param id The OpsId.
 * @return True when the core shows it.
 */
bool layout_engineering_shows_gauge(uint8_t id);

/**
 * @brief Whether either of Transporter's gauges is set to a pick.
 *
 * @param id The OpsId.
 * @return True when a gauge shows it.
 */
bool layout_transporter_shows_gauge(uint8_t id);

// --- Text Slots ---

/**
 * @brief Add a text slot for every cell. A cell under a tall, wide, or full panel keeps its text
 * layer and reads as empty, since the panel paints itself over the overlays.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @return The next free slot after the cells.
 */
uint8_t layout_add_cells(EngineSlot *out, uint8_t i);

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
uint8_t layout_build_transporter(EngineSlot *out, uint8_t i, bool clock, bool date);

/**
 * @brief The stacked clock's text slots, the hours, the minutes, and the word between them, then the
 * cells.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @param clock Unused, since the stacked clock always shows.
 * @param date Unused, since a layout with the stacked clock draws its date some other way.
 * @return The next free slot.
 */
uint8_t layout_build_stacked(EngineSlot *out, uint8_t i, bool clock, bool date);

// --- The Klingon and Romulan Layouts ---
// what the two cultures draw the same way, in layout_culture.c. their places are in layout_culture.h

/**
 * @brief Draws LINK or QUIET the Klingon way: a triangle and its word on one of the frame's blocks.
 *
 * While the state is on, the triangle is lit in the culture's top colour inside a black outline, and the
 * word is black. While it is off, the block dims, the triangle is all black, and the word takes the
 * culture's word colour.
 *
 * @param ctx The graphics context.
 * @param block A box round the block with the rail on the left, holding nothing else of its colour.
 * @param side Where the block starts on a row, for one that follows a slanted border, or NULL for one that
 * starts at its box's edge.
 * @param middle The triangle's middle column with the rail on the left.
 * @param up True for a triangle pointing up, false for one pointing down.
 * @param word The word, which the triangle shares its rows with.
 * @param word_box Where the word goes with the rail on the left, whose middle is on the block.
 * @param on Whether the state is on.
 */
void layout_culture_draw_lamp(GContext *ctx, GRect block, int (*side)(int row), int middle, bool up, const char *word,
                              GRect word_box, bool on);

/**
 * @brief Draw a LINK or QUIET block at the end of the foot: filled in the theme's block colour with a
 * black word while its state is on, and an outline with a dim word while it is off. Either end can be
 * slanted, with its top shifted toward the right, and the word sits in the middle of the block's slanted
 * shape.
 *
 * @param ctx The graphics context.
 * @param box Where the block sits.
 * @param slant_left Whether its left end is slanted.
 * @param slant_right Whether its right end is slanted.
 * @param drop How far the word sits below the block's top.
 * @param word LINK or QUIET.
 * @param on Whether that state is on.
 */
void layout_culture_draw_state(GContext *ctx, GRect box, bool slant_left, bool slant_right, int drop, const char *word,
                               bool on);

/** @brief Where a slat gauge down the left sits. */
typedef struct
{
    GRect word;     ///< its word's place, over the slats
    GRect reading;  ///< its reading's place, under them
    int16_t top;    ///< the row its slats start on
    int16_t bottom; ///< the row they end on
} SlatGauge;

/** @brief What sets one culture's Transporter and Engineering apart from the other's on emery. */
typedef struct
{
    GRect date;             ///< the date's place beside the crown
    bool date_tile;         ///< whether the date is centred on a tile, in black, with the latitude centred too, rather than both set against the crown
    GRect link;             ///< Transporter's LINK block at the foot
    GRect quiet;            ///< its QUIET block
    bool foot_slants;       ///< whether LINK's and QUIET's outer ends slant as well as their inner ones
    uint8_t word_drop;      ///< how far those words sit below the tops of their blocks
    uint8_t slat_lean;      ///< how many rows a gauge takes to move a pixel toward the face, or 0 for a straight one
    SlatGauge transporter;  ///< Transporter's gauges, the right one flipped
    SlatGauge engineering;  ///< Engineering's power core
    uint8_t engineering_foot_drop; ///< how many rows lower than Transporter's its foot sits
} SquareCulture;

/**
 * @brief Draw a culture's foot: the phone link and Quiet Time in blocks at each end of it.
 *
 * @param ctx The graphics context.
 * @param culture What sets the culture apart.
 * @param drop How many rows lower than Transporter's the layout's foot sits.
 */
void layout_culture_draw_foot(GContext *ctx, const SquareCulture *culture, int drop);

/**
 * @brief Transporter's chrome: the date and the latitude either side of the crown, a slat gauge down each
 * side, the AM/PM above the colon, and the foot. The frame image carries the rest.
 *
 * @param ctx The graphics context.
 * @param culture What sets the culture apart.
 */
void layout_culture_transporter_chrome(GContext *ctx, const SquareCulture *culture);

/**
 * @brief Engineering's chrome: the date and the latitude either side of the crown, the power core as a slat
 * gauge down the left, or the right when mirrored, the AM/PM's box, and the foot. The frame image carries the
 * rest.
 *
 * @param ctx The graphics context.
 * @param culture What sets the culture apart.
 */
void layout_culture_engineering_chrome(GContext *ctx, const SquareCulture *culture);

/**
 * @brief Draw the latitude beside the crown, small and in the theme's reading colour. A mirrored frame
 * has its crown left of centre, so the latitude sits before it.
 *
 * @param ctx The graphics context.
 * @param centred Whether it is centred in its place, rather than set against the side away from the
 * crown.
 */
void layout_culture_draw_lat(GContext *ctx, bool centred);

/**
 * @brief Draw the date in Antonio 10, cut to what fits rather than wrapped, so it never reaches past its
 * place.
 *
 * @param ctx The graphics context.
 * @param box Where it sits on the screen.
 * @param align How it sits in that place.
 * @param colour Its colour.
 */
void layout_culture_draw_date(GContext *ctx, GRect box, GTextAlignment align, GColor colour);

/**
 * @brief Draw the AM/PM over the clock's colon, in a black tab that breaks the clock shape's top edge,
 * with its top and sides outlined in the frame's colour. The colon moves with the hours, since 08 is
 * wider than 10, so the hours are measured to find it. The tab moves down with the clock's box, so it
 * sits the same way on each layout's shape.
 *
 * @param ctx The graphics context.
 * @param time The clock's box, which centres the time across it.
 */
void layout_culture_draw_meridiem_tab(GContext *ctx, GRect time);

/**
 * @brief Draw the black box the stacked clock's AM/PM sits in, outlined in the word colour, so the grid
 * behind it never runs through the word. The word itself is its text zone, drawn over the box.
 *
 * @param ctx The graphics context.
 * @param word The word's zone with the rail on the left, which centres it.
 * @param top The box's first row.
 * @param bottom Its last row.
 */
void layout_culture_draw_meridiem_box(GContext *ctx, GRect word, int top, int bottom);

/**
 * @brief A coordinate as the culture layouts write it, cut to two decimals.
 *
 * @param out The buffer.
 * @param size Its size.
 * @param latitude True for the latitude, false for the longitude.
 */
void layout_culture_coordinate(char *out, size_t size, bool latitude);

/** @brief A gauge of bars in a column, each row of a bar set against a line beside it. */
typedef struct
{
    int top;             ///< the top bar's first row
    int count;           ///< how many bars
    int pitch;           ///< how far apart the bars start
    int w;               ///< each bar's width
    int h;               ///< each bar's height in rows
    int (*row_x)(int row); ///< where a row of a bar starts with the rail on the left
    int (*row_w)(int row); ///< how wide a row of a bar is, for bars that end on a slant, or NULL to take w
} LadderSpec;

/**
 * @brief Draw a battery gauge of bars, lit from the bottom for the battery and dark above it. With the
 * rail down the right the gauge is flipped across the face.
 *
 * @param ctx The graphics context.
 * @param ladder Its bars.
 */
void layout_culture_draw_ladder(GContext *ctx, const LadderSpec *ladder);

/**
 * @brief Put the clock in the clock shape in Antonio 62 and the theme's clock colour.
 *
 * @param time The clock's box.
 * @param meridiem Where its AM/PM sits, or GRectZero when the chrome draws it.
 */
void layout_culture_place_clock(GRect time, GRect meridiem);

/**
 * @brief Transporter's places: the clock in the wide shape. The AM or PM, the date, the latitude, and the
 * gauges are drawn with its chrome.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn with its chrome.
 */
void layout_culture_place_transporter(int clock_cell, int date_cell);

/**
 * @brief Engineering's places: the stacked clock in the tall shape.
 *
 * @param clock_cell Unused, since the stacked clock has its own place.
 * @param date_cell Unused, since its date is drawn with the chrome.
 */
void layout_culture_place_engineering(int clock_cell, int date_cell);

/**
 * @brief The text slots of a layout with the date over the clock: the date, then the clock and the cells
 * the way Transporter builds them.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @param clock Unused, since its clock always shows.
 * @param date Unused, since its date always shows.
 * @return The next free slot.
 */
uint8_t layout_culture_build_stardate(EngineSlot *out, uint8_t i, bool clock, bool date);

/**
 * @brief Klingon and Romulan Tactical's places, on either watch: Tactical's clock and date, in the cells that
 * hold them, in the culture's clock and reading colours.
 *
 * @param clock_cell The cell the clock fills, or -1.
 * @param date_cell The cell the date fills, or -1.
 */
void layout_culture_place_tactical(int clock_cell, int date_cell);

/**
 * @brief Klingon and Romulan Tactical's text slots: Tactical's, less the coordinates, which their chrome
 * draws in its own readout.
 *
 * @param out The slots.
 * @param i The next free slot.
 * @param clock Whether the clock is on the face.
 * @param date Whether the date is on the face.
 * @return The next free slot.
 */
uint8_t layout_culture_build_tactical(EngineSlot *out, uint8_t i, bool clock, bool date);

/**
 * @brief Draw the latitude over the longitude in a culture's readout, in its reading colour.
 *
 * @param ctx The graphics context.
 * @param lat The latitude's box with the rail on the left.
 * @param lon The longitude's box with the rail on the left.
 * @param align How each line sits in its box with the rail on the left. A right alignment turns left when
 * the rail is on the right, so the lines keep to the side nearest the readout's band.
 */
void layout_culture_draw_coords(GContext *ctx, GRect lat, GRect lon, GTextAlignment align);

/** @} */
