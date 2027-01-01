/**
 * @file layout_round_klingon.h
 * @brief Where the round Klingon layouts put things, kept in step with their frames in
 * src/frames/round/klingon. What they place the same way as the round Romulan ones is in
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

// --- The Lamps and the Coordinate Blocks ---
// Chang's lamp block on one side and the coordinates on the other, on Stardate and Tactical. each is two
// blocks 20 rows high and 22 apart, measured here from the first one's top row. a lamp is centred on x=20 and
// takes the same rows as its word. the words are in Antonio 10, whose capitals sit a row into their box, and
// the coordinates in 12, whose sit two
#define ROUND_KLINGON_LAMP_X 20
#define ROUND_KLINGON_LINK_WORD(y) GRect(25, (y) + 5, 25, 12)
#define ROUND_KLINGON_QUIET_WORD(y) GRect(25, (y) + 27, 25, 12)

// the blocks themselves, which dim while their lamp is off. their left edge follows the border on Stardate
// and sits on it on Tactical
#define ROUND_KLINGON_LINK_BLOCK(y) GRect(0, (y), 53, 20)
#define ROUND_KLINGON_QUIET_BLOCK(y) GRect(0, (y) + 22, 53, 20)
#define ROUND_KLINGON_LAT(x, y) GRect((x), (y) + 3, 36, 16)
#define ROUND_KLINGON_LON(x, y) GRect((x), (y) + 25, 36, 16)

// --- Stardate ---
// the date between two triangles under the crown, the clock in a hexagon on rows 56 to 128, and the panels
// between the lamps and the coordinates
#define ROUND_KLINGON_STARDATE_DATE(y, h) GRect(88, (y), 84, (h))
#define ROUND_KLINGON_STARDATE_TIME GRect(56, 58, 148, 74)
#define ROUND_KLINGON_STARDATE_ROW 145
#define ROUND_KLINGON_STARDATE_LAMPS 140

// the border cuts the lower coordinate block short, so both start nearer the panels than Tactical's
#define ROUND_KLINGON_STARDATE_COORDS_X 208

// the battery ladder against the hexagon's lower left slant: its first bar's row
#define ROUND_KLINGON_STARDATE_LADDER_TOP 98

// --- Tactical ---
#define ROUND_KLINGON_TACTICAL_LAMPS 109
#define ROUND_KLINGON_TACTICAL_BLOCK_X 5
#define ROUND_KLINGON_TACTICAL_COORDS_X 214
#define ROUND_KLINGON_TACTICAL_LADDER_TOP 58

/** @} */
