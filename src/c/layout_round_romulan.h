/**
 * @file layout_round_romulan.h
 * @brief Where the round Romulan layouts put things, kept in step with their frames in
 * src/frames/round/romulan. What they place the same way as the round Klingon ones is in
 * layout_round_culture.h.
 *
 * The screen is 260 across, and its middle is at 130. Everything here is for the rail on the left. A
 * mirrored frame is the same one flipped, and what sits on a side flips with it.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

// --- The Tiles beside the Panels ---
// LINK over QUIET on one side and the coordinates on the other, on Stardate and Tactical. each is two tiles
// 20 rows high and 22 apart, measured here from the first one's top row. the words are in Antonio 12, whose
// capitals sit two rows into their box
#define ROUND_ROMULAN_TILE_H 20
#define ROUND_ROMULAN_TILE_PITCH 22
#define ROUND_ROMULAN_TILE_W 53
#define ROUND_ROMULAN_TILE_WORD_GAP 5
#define ROUND_ROMULAN_LAT(x, y) GRect((x), (y) + 3, 36, 16)
#define ROUND_ROMULAN_LON(x, y) GRect((x), (y) + 25, 36, 16)

// --- Stardate ---
// the date between two marks under the crown, the clock in a funnel on rows 57 to 129 with a tower on top
// that holds the AM or PM, and the panels between the tiles
#define ROUND_ROMULAN_STARDATE_DATE(y, h) GRect(88, (y), 84, (h))
#define ROUND_ROMULAN_STARDATE_TIME GRect(56, 60, 148, 74)
#define ROUND_ROMULAN_STARDATE_MERIDIEM GRect(118, 46, 24, 12)
#define ROUND_ROMULAN_STARDATE_TOWER_CHIP GRect(124, 50, 12, 3)
#define ROUND_ROMULAN_STARDATE_ROW 143
#define ROUND_ROMULAN_STARDATE_TILES 140

// the border cuts the lower coordinate's tile short, so both start nearer the panels than Tactical's
#define ROUND_ROMULAN_STARDATE_COORDS_X 209

// the battery's tiles against the funnel's lower left slant
#define ROUND_ROMULAN_STARDATE_LADDER_TOP 84
#define ROUND_ROMULAN_STARDATE_LADDER_PITCH 5
#define ROUND_ROMULAN_STARDATE_LADDER_W 9

// --- Tactical ---
#define ROUND_ROMULAN_TACTICAL_TILES 109
#define ROUND_ROMULAN_TACTICAL_COORDS_X 212
#define ROUND_ROMULAN_TACTICAL_LADDER_TOP 58
#define ROUND_ROMULAN_TACTICAL_LADDER_W 8

/** @} */
