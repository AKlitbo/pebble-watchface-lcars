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

// the coordinates and the other words on the rail are black, like its numerals
#define COORD_TEXT_COLOR GColorBlack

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
    bool theme_text;               ///< a text zone takes the theme's colour, so a theme switch rebuilds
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
 * @brief Whether the rail of the layout on show is down the right.
 *
 * @return True when it is down the right.
 */
bool layout_rail_right(void);

/**
 * @brief Where something on the rail sits, given its place with the rail on the left. With the rail
 * down the right it flips across the screen.
 *
 * @param box Its place with the rail on the left.
 * @return Its place on the screen.
 */
GRect layout_on_rail(GRect box);

/**
 * @brief Puts the Starfleet grids' columns inside the frame, so a panel stays in the column it was set in.
 *
 * Engineering's column turns with the rail instead, so with the rail down the right its panels run down
 * the left edge and the clock sits beside the rail, the same way round as its frame.
 */
void layout_starfleet_place_grids(void);

/**
 * @brief Puts Klingon Engineering's column on the side the rail leaves it, so with the rail down the
 * right its panels run down the left, the same way round as its frame.
 */
void layout_klingon_place_grids(void);

// --- The Stacked Clock ---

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
 * @brief What a Stardate cell is saved as showing. Its four cells each have their own setting.
 *
 * @param cell The cell, 0 to 3.
 * @return An OpsId.
 */
uint8_t layout_stardate_pick(int cell);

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

/** @} */
