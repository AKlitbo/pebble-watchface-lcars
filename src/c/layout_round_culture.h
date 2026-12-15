/**
 * @file layout_round_culture.h
 * @brief What the round Klingon and Romulan layouts share: the places both put things, and the pieces both
 * draw the same way.
 *
 * The screen is 260 across, and its middle is at 130. Everything here is for the rail on the left. A
 * mirrored frame is the same one flipped, and what sits on a side flips with it.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "layout_internal.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

// --- Panels ---
// the same two columns as round Starfleet's, 69 wide and 74 apart
#define ROUND_CULTURE_X 58
#define ROUND_CULTURE_COL_PITCH 74
#define ROUND_CULTURE_GRID_W 143
#define ROUND_CULTURE_ROW_H 30

/// two columns of some rows, row_h apart, from its first bar. the columns are placed on each build
#define ROUND_CULTURE_GRID(count, y, row_h)                                                            \
    .cols = 2, .rows = (count), .col_x = {ROUND_CULTURE_X, ROUND_CULTURE_X + ROUND_CULTURE_COL_PITCH}, \
    .col_right = {ROUND_CULTURE_X + ROUND_CULTURE_COL_PITCH - 3, ROUND_CULTURE_X + ROUND_CULTURE_GRID_W}, \
    .bottom = (y) + (count) * (row_h)

// --- The Battery Ladder ---
// Stardate and Tactical rest eight bars against a slant of the frame, four rows apart
#define ROUND_CULTURE_LADDER_BARS 8
#define ROUND_CULTURE_LADDER_PITCH 4
#define ROUND_CULTURE_LADDER_BAR_H 3

// --- Gauges ---
// each gauge is a column of slats that follows the border, between a block with its word and one with its
// reading. a block is 16 rows, and its text takes the biggest of Antonio 14, 12, and 10 that fits it
#define ROUND_CULTURE_SLAT_W 14
#define ROUND_CULTURE_SLAT_H 3
#define ROUND_CULTURE_SLAT_PITCH 4
#define ROUND_CULTURE_GAUGE_WORD_Y 62
#define ROUND_CULTURE_GAUGE_SLATS_Y 81

// --- Engineering ---
// the stacked clock in the tall shape, with the AM or PM in a box between
#define ROUND_CULTURE_ENGINEERING_HOURS GRect(44, 40, 94, 90)
#define ROUND_CULTURE_ENGINEERING_MERIDIEM GRect(44, 124, 94, 12)
#define ROUND_CULTURE_ENGINEERING_MINUTES GRect(44, 127, 94, 90)
#define ROUND_CULTURE_ENGINEERING_BOX_TOP 123
#define ROUND_CULTURE_ENGINEERING_BOX_BOTTOM 135
#define ROUND_CULTURE_ENGINEERING_BEATS GRect(44, 90, 94, 76)
#define ROUND_CULTURE_ENGINEERING_BEATS_WORD GRect(44, 158, 94, 16)

// six panels down one column. the middle two step out toward the border, where there is room
#define ROUND_CULTURE_ENGINEERING_COL 144
#define ROUND_CULTURE_ENGINEERING_ROW_0 41
#define ROUND_CULTURE_ENGINEERING_STEP 10

// the gauge: 23 slats, with its word's and its reading's blocks centred at these columns and this wide
#define ROUND_CULTURE_ENGINEERING_SLATS 23
#define ROUND_CULTURE_ENGINEERING_READING_Y 178
#define ROUND_CULTURE_ENGINEERING_WORD_X 37
#define ROUND_CULTURE_ENGINEERING_READING_X 36
#define ROUND_CULTURE_ENGINEERING_GAUGE_ROOM 20

/// how far the LINK and QUIET words at the foot sit below the tops of their blocks
#define ROUND_CULTURE_STATE_DROP 1

// --- Transporter ---
// the clock in a wide shape whose top bar, rows 28 to 40, holds the coordinates in black, with the AM or PM
// in a black box between them. their capitals land on rows 29 to 38, and the clock's digits start on 47
#define ROUND_CULTURE_TRANSPORTER_TIME GRect(56, 39, 148, 74)
#define ROUND_CULTURE_TRANSPORTER_MERIDIEM_BOX GRect(117, 30, 26, 11)
#define ROUND_CULTURE_TRANSPORTER_ROW 114
#define ROUND_CULTURE_TRANSPORTER_ROW_H 31
#define ROUND_CULTURE_TRANSPORTER_SLATS 26
#define ROUND_CULTURE_TRANSPORTER_READING_Y 186
#define ROUND_CULTURE_TRANSPORTER_WORD_X 39
#define ROUND_CULTURE_TRANSPORTER_READING_X 40
#define ROUND_CULTURE_TRANSPORTER_GAUGE_ROOM 23

/** @brief What sets one culture's Engineering and Transporter apart from the other's. */
typedef struct
{
    GRect plate;            ///< the date's place on its plate, in Antonio 12
    GRect plate_small;      ///< its place in Antonio 10, for a long date
    bool plate_filled;      ///< whether the plate is a solid colour, so the date on it is black
    int16_t slat_radius;    ///< how far from the middle of the screen the gauges' slats reach
    bool slats_lean;        ///< whether each slat leans a pixel a row
    bool foot_slants;       ///< whether LINK's and QUIET's outer ends slant as well as their inner ones
    GRect engineering_lat;  ///< Engineering's latitude, against its left edge
    GRect engineering_lon;  ///< its longitude, against its right edge
    GRect engineering_link;  ///< its LINK block at the foot
    GRect engineering_quiet; ///< its QUIET block
    GRect transporter_lat;   ///< Transporter's latitude, against its left edge
    GRect transporter_lon;   ///< its longitude, against its right edge
    GRect transporter_link;  ///< its LINK block at the foot
    GRect transporter_quiet; ///< its QUIET block
} RoundCulture;

/// Engineering's column of six panels, placed by layout_round_culture_place_grids
extern OpsGrid layout_round_culture_engineering_grid;

/// Transporter's two columns of three. it has no mirrored frame, so they stay where they are
extern OpsGrid layout_round_culture_transporter_grid;

/** @brief Puts Engineering's column on the side the rail leaves it. */
void layout_round_culture_place_grids(void);

/**
 * @brief Draws a word in Antonio 10.
 *
 * @param ctx The graphics context.
 * @param text The word.
 * @param box Its place on the screen.
 * @param align How it sits in that place.
 * @param colour Its colour.
 */
void layout_round_draw_small(GContext *ctx, const char *text, GRect box, GTextAlignment align, GColor colour);

/**
 * @brief Draws one of the coordinates in black on its block, in Antonio 12, or in 10 when it is too long for
 * its room. 10 runs some digits together, but a digit off the end of the block would not show at all.
 *
 * @param ctx The graphics context.
 * @param latitude True for the latitude, false for the longitude.
 * @param box Its place on the screen, as wide as the block has room for.
 * @param align How it sits in that place.
 */
void layout_round_draw_coordinate(GContext *ctx, bool latitude, GRect box, GTextAlignment align);

/**
 * @brief Tactical's places: round Tactical's clock and date, in the culture's colours.
 *
 * @param clock_cell The cell the clock fills, or -1.
 * @param date_cell The cell the date fills, or -1.
 */
void layout_round_culture_place_tactical(int clock_cell, int date_cell);

/**
 * @brief Engineering's chrome: the date on its plate, the coordinates under it, the core's slats between its
 * word and its reading, the AM/PM's box, and LINK and QUIET at the foot.
 *
 * @param ctx The graphics context.
 * @param culture What sets the culture apart.
 */
void layout_round_culture_engineering_chrome(GContext *ctx, const RoundCulture *culture);

/**
 * @brief Engineering's places: the hours over the minutes in the tall shape, with the AM or PM between.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn on its plate.
 */
void layout_round_culture_place_engineering(int clock_cell, int date_cell);

/**
 * @brief Transporter's chrome: the date on its plate, the coordinates and the AM or PM on the clock's top
 * bar, a gauge up each side, and LINK and QUIET at the foot.
 *
 * @param ctx The graphics context.
 * @param culture What sets the culture apart.
 */
void layout_round_culture_transporter_chrome(GContext *ctx, const RoundCulture *culture);

/**
 * @brief Transporter's places: the clock in the wide shape. The AM or PM is drawn with its chrome.
 *
 * @param clock_cell Unused, since its clock has its own place.
 * @param date_cell Unused, since its date is drawn on its plate.
 */
void layout_round_culture_place_transporter(int clock_cell, int date_cell);

/** @} */
