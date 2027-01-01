/**
 * @file layout_romulan.h
 * @brief Where the Romulan layouts put things: Romulan Transporter, Romulan Engineering, and Romulan
 * Stardate, kept in step with the shapes their frames draw.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "layout_culture.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

// --- Romulan ---
// the Romulan displays' shapes, after the Nemesis Valdore panel and the warbird location console: a thin
// border with stepped shoulders, a stepped crown holding five slanted tiles, the clock in a doubled funnel over a
// square grid, slanted tiles, and brackets for the gauges to rest against. each layout keeps its Klingon
// skeleton, so the clock, the panels, and the latitude sit in the culture places of layout_culture.h, and
// every place here matches the shapes frame/romulan.js draws for its frames
//
// the border runs one row in from each edge and steps in twice at each corner, so between its shoulders
// everything inside starts at x=3 and ends at x=197

// the phone link and Quiet Time in slanted tiles at each end of the foot, with the strip of tiles between
// them from x=54 to x=147. both ends of each block lean the way the tiles beside them do. Antonio 10's
// capitals sit a row into their box, so the word drops a row, which puts the capitals on the block's
// rows 2 to 10. the foot stays put when a frame is mirrored, as the strip does
#define ROMULAN_LINK GRect(12, 205, 37, 13)
#define ROMULAN_QUIET GRect(152, 205, 39, 13)
#define ROMULAN_STATE_DROP 1

// a panel's header is a small slanted tile, its word, and a thin rule out to the column's end, where it
// turns down this many rows. a second line half as long sits inside the turn, where there is room for one
#define ROMULAN_MARK_W 8
#define ROMULAN_RULE_TURN 4
#define ROMULAN_SHORT_RULE_MIN 3

// the date on Transporter and Engineering is printed in black on the slanted teal tile left of the
// crown, which runs rows 3 to 15 from x=17 to x=97, so its digits on rows 5 to 13 sit 2 rows inside
// it. mirrored, Engineering's tile and date flip across the face
#define ROMULAN_DATE GRect(21, 4, 73, 11)

// --- Romulan Transporter ---
// Klingon Transporter in Romulan shapes: the clock in a wide doubled funnel, a gauge down each side
// resting on a bracket, and six panels in the warbird's lower console. it has no mirrored frame

// each side's gauge: its word over the top, a column of slats lit from the bottom, then its reading. the
// funnel's top line runs out over the gauge on row 20 and drops down its inner side at x=20 as a
// bracket, so the word sits beside the bracket's arm, 18 across from x=2, and the slats stand straight
// up against the bracket with a clear pixel between. PWR and STEP fit beside the bracket, and a wider
// word such as WEEK or MOON reaches over it
#define ROMULAN_TRANSPORTER_WORD GRect(2, 25, 18, 12)
#define ROMULAN_TRANSPORTER_SLAT_TOP 38
#define ROMULAN_TRANSPORTER_SLAT_BOTTOM 182
#define ROMULAN_TRANSPORTER_READING GRect(3, 188, 23, 12)

// six panels in the culture columns, three down each on rows 104, 136, and 168. the console's inner line
// runs along rows 102 and 198, so the top header and the last reading each keep clear rows inside it
#define ROMULAN_TRANSPORTER_ROWS 3
#define ROMULAN_TRANSPORTER_ROW_TOP 104
#define ROMULAN_TRANSPORTER_ROW_PITCH 32
#define ROMULAN_TRANSPORTER_BOTTOM 196

// --- Romulan Engineering ---
// Klingon Engineering in Romulan shapes: the stacked clock in a tall doubled funnel, the power core as a
// gauge down the left resting on a bracket, and Engineering's six panels down the right beside a bracket
// of their own. mirrored, everything above the foot flips across the face

// the power core: its word over the bracket's arm on row 33, its slats standing against the bracket, and
// its reading under them
#define ROMULAN_ENGINEERING_WORD GRect(3, 22, 23, 12)
#define ROMULAN_ENGINEERING_SLAT_TOP 38
#define ROMULAN_ENGINEERING_SLAT_BOTTOM 186
#define ROMULAN_ENGINEERING_READING GRect(3, 191, 23, 12)

// the six panels run down one column, 69 wide from x=128, right of the column's bracket at x=125
#define ROMULAN_ENGINEERING_COL 128
#define ROMULAN_ENGINEERING_R 196

// the funnel reaches row 201, so the foot sits 2 rows lower than Romulan Transporter's, rows 207 to 219
#define ROMULAN_ENGINEERING_FOOT_DROP 2

// --- Romulan Stardate ---
// the Stardate layout in Romulan shapes: the date at the top between two slanted tiles, the clock in a
// wide doubled funnel under it, and the Stardate layout's four panels in the warbird's lower console.
// mirrored, the crown, the latitude, the chips, the wing, and the battery flip across the face, and the
// date, the clock, and the panels keep their places, since they sit in the middle

// the date sits between the two slanted tiles in the culture's place for a date over the clock, two rows
// lower than Klingon Stardate's. the tiles run rows 22 to 31 against Klingon's triangles on rows 21 to
// 33, and the funnel's tower rises to row 42 under the date, so two rows down leaves the capitals 4 clear
// rows under the crown and 4 over the tower
#define ROMULAN_STARDATE_DATE_DROP 2

// the funnel runs rows 51 to 123 with its inner line on rows 55 to 118. the clock sits a row lower in
// its box than Klingon Stardate's, so the digits land on rows 61 to 115, 5 clear rows under the funnel's
// top inner line and 2 over its bottom one, and their lower corners keep clear of the lower slants
#define ROMULAN_STARDATE_TIME GRect(14, 53, 172, 74)

// the AM/PM sits in the stepped tower on top of the funnel, whose clear inside runs x=89 to 110 on rows
// 45 to 54. Antonio 10's capitals sit a row into their box, so they land on rows 45 to 53, right under
// the tower's top line with a clear row above the funnel's
#define ROMULAN_STARDATE_MERIDIEM GRect(88, 44, 24, 12)

// the battery: eight slanted tiles three rows high and nine across, five rows apart from row 79, lit from
// the bottom. they sit 2 clear pixels off the funnel's lower-left slant, which runs a pixel across for
// every two rows down, and each row of a tile shifts with it. the top tile starts at x=4, 2 clear pixels
// inside the border
#define ROMULAN_BATTERY_TOP 79
#define ROMULAN_BATTERY_TILES 8
#define ROMULAN_BATTERY_PITCH 5
#define ROMULAN_BATTERY_TILE_W 9
#define ROMULAN_BATTERY_TILE_H 3

// four panels in the culture columns, two down each on rows 138 and 169, inside the console's inner
// line, which runs along rows 135 and 199. a reading in the right column runs to x=184
#define ROMULAN_STARDATE_ROW_TOP 138
#define ROMULAN_STARDATE_ROW_PITCH 31
#define ROMULAN_STARDATE_BOTTOM 197
#define ROMULAN_STARDATE_R_R 184

// the console's notch reaches row 205, so the foot sits 2 rows lower than Romulan Transporter's
#define ROMULAN_STARDATE_FOOT_DROP 2

// --- Romulan Tactical ---
// it keeps Tactical's three grids, so its chrome lives in the strip down the left

// LINK and QUIET, the two big cells in the chip cluster, their flat ends against the bracket's dark
// line at x=45.5
#define ROMULAN_TACTICAL_LINK GRect(14, 91, 32, 13)
#define ROMULAN_TACTICAL_QUIET GRect(14, 105, 32, 13)

// the battery, eight tiles two rows high, four rows apart from row 38. each runs from x=4 out to 3.5
// pixels short of the funnel's lower-left slant, which falls from x=8 on row 28 to x=44 on row 70
#define ROMULAN_TACTICAL_BATTERY_TOP 38
#define ROMULAN_TACTICAL_BATTERY_PITCH 4
#define ROMULAN_TACTICAL_BATTERY_LEFT 4

// the latitude over the longitude, centred in the readout box under the radar. its inside runs x=17
// to 49, clear of the panels from x=52, and rows 190 to 214 before its lower corners step in. Antonio
// 10 draws a row below the top of its box, so these put the readings on rows 193 to 201 and 205 to 213
#define ROMULAN_TACTICAL_LAT GRect(17, 192, 33, 12)
#define ROMULAN_TACTICAL_LON GRect(17, 204, 33, 12)

/** @} */
