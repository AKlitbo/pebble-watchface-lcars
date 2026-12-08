/**
 * @file layout_klingon.h
 * @brief Where the Klingon layouts put things: Klingon Transporter, Klingon Engineering, and Klingon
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

// --- Klingon ---
// the Klingon displays' shapes in place of LCARS elbows and pills: a thin border with cut corners, a
// crown of triangles at the top, the clock in a hexagon over a triangle mesh, six panels under red
// headers, and a slat gauge down each side. every place here matches the shapes frame/klingon.js draws
// for its frames. Klingon Transporter has one frame for every theme and no mirrored version. Klingon
// Engineering shares the border, the top row, and the foot, and its mirror flips the date and the
// latitude across the face
//
// the border runs one row in from each edge with its corners cut 12 deep, so everything inside starts
// at x=3 and ends at x=197, and nothing in the top or bottom 13 rows reaches within 14 of a side

// the date ends beside the crown and grows left from it, clear of the border's cut corner. the crown
// sits right of centre, from x=100 to x=160, which leaves a long date 84 wide
#define KLINGON_DATE GRect(14, 4, 84, 11)

// six panels sit in the two culture columns, three down each between the gauges, on rows 102, 135, and
// 168. that is a row 2 looser than Tactical's, and the last reading ends about row 195, clear of the foot
// on row 204. each panel's header is its word in red, then a thin red rule out to a small amber
// triangle at the column's end
#define KLINGON_TRANSPORTER_ROW_TOP 102
#define KLINGON_TRANSPORTER_ROW_PITCH 33
#define KLINGON_TRANSPORTER_ROWS 3
#define KLINGON_TRANSPORTER_BOTTOM 200
#define KLINGON_RULE_H 2
#define KLINGON_MARK_W 12

// each side's gauge: its word over the top, a column of slats lit from the bottom, then its reading,
// all 23 across from x=3, inside the border. the slats lean in toward the face, a pixel for every
// thirty rows, and stop short of the hexagon's points
#define KLINGON_TRANSPORTER_WORD GRect(3, 32, 23, 12)
#define KLINGON_SLAT_TOP 46
#define KLINGON_SLAT_BOTTOM 182
#define KLINGON_SLAT_LEAN 30
#define KLINGON_TRANSPORTER_READING GRect(3, 185, 23, 12)

// the phone link and Quiet Time in slanted blocks at each end of the foot, rows 204 to 218, with the
// strip of triangles between them from x=50 to x=150. each block's slanted end runs the same way as the
// triangle beside it, rising from bottom left to top right. the border's bottom corners are cut 12 deep,
// so the left block starts at x=14. Antonio 10's capitals sit a row into their box, so the word drops two
// rows, which puts the capitals on rows 207 to 215 and the tail of a Q on 216, a row clear of the edge
#define KLINGON_LINK GRect(14, 204, 34, 15)
#define KLINGON_STATE_DROP 2

// --- Klingon Engineering ---
// Engineering in Klingon shapes: the stacked clock in a tall hexagon over the mesh, a slat gauge down
// the left for the power core, and Engineering's six panels down the right. the border, the crown, the
// date and latitude, and the foot with its LINK and QUIET blocks are Klingon Transporter's. every place
// here matches the shapes frame/klingon.js draws for its frames, and it has one frame a theme. mirrored,
// everything above the foot flips across the face, so the panels run down the left and the gauge down
// the right, the same as its mirrored frames

// the hexagon is the culture's tall shape, its points shallow on row 110 so the digits keep most of the
// width. its six panels run down one column, 69 wide from x=127, between the hexagon's right point and
// the border
#define KLINGON_ENGINEERING_COL 127
#define KLINGON_ENGINEERING_R 195

// the power core: its word over the top, a column of slats lit from the bottom, then its reading, the
// same slats and words as Klingon Transporter's gauges
#define KLINGON_ENGINEERING_WORD GRect(3, 20, 23, 12)
#define KLINGON_ENGINEERING_SLAT_TOP 34
#define KLINGON_ENGINEERING_SLAT_BOTTOM 186
#define KLINGON_ENGINEERING_READING GRect(3, 189, 23, 12)

// the hexagon reaches row 201, so the foot sits 2 rows lower than Klingon Transporter's, rows 206 to 220,
// which leaves it about the same room above as below before the border
#define KLINGON_ENGINEERING_FOOT_DROP 2

// --- Klingon Stardate ---
// the Stardate layout in Klingon shapes: the date at the top between two triangles, the clock in a wide
// hexagon over the mesh under it, and the Stardate layout's four panels. the border, the crown, the
// latitude, and the foot with its LINK and QUIET blocks are Klingon Transporter's. the elbows are drawn
// after Chang's targeting display, with the battery ladder against a strut in the corner by the date.
// every place here matches the shapes frame/klingon.js draws for its frames. mirrored, the upper elbow,
// the strut, the ladder, the crown, and the latitude flip across the face, and the date, the clock, and
// the panels keep their places, since they sit in the middle

// the date sits between two triangles from x=42 and x=144, in the culture's place for a date over the
// clock. the hexagon runs rows 51 to 123 with its points at x=14 and x=186, two clear rows under the arm
// below the date, which leaves room for the AM/PM's tab between them. the clock sits a row lower in its
// box than the hexagon's top, as on Klingon Transporter, so the digits land on rows 60 to 115, inside
// the hexagon's inner line on rows 55 to 119
#define KLINGON_STARDATE_TIME GRect(14, 52, 172, 74)

// four panels in two columns of two, in the culture columns and Klingon Transporter's row pitch, so on
// rows 139 and 172. the upper row's header sits five rows under the ops elbow's arm, and the last body
// ends on row 203, two rows above the foot. a reading in the right column runs to the hexagon's right
// point
#define KLINGON_STARDATE_ROW_TOP 139
#define KLINGON_STARDATE_ROW_PITCH KLINGON_TRANSPORTER_ROW_PITCH
#define KLINGON_STARDATE_BOTTOM 203
#define KLINGON_STARDATE_R_R 186

// the battery ladder: eight bars two rows high and seven across, four rows apart from row 10, lit from
// the bottom for the battery. they sit against the far side of the strut that closes the corner by the
// date, and each row of a bar shifts with the strut, which leans 16 pixels right for every 36 rows up.
// a bar starts 1.5 pixels clear of the strut, at x=22 on the strut's foot at row 41.5
#define KLINGON_LADDER_TOP 10
#define KLINGON_LADDER_DASHES 8
#define KLINGON_LADDER_PITCH 4
#define KLINGON_LADDER_DASH_W 7
#define KLINGON_LADDER_DASH_H 2

// the foot sits a row above Klingon Engineering's, rows 205 to 219, under the panels and between the
// ops elbow's two rails
#define KLINGON_STARDATE_FOOT_DROP 1

// --- Klingon Tactical ---
// it keeps Tactical's three grids, so its chrome lives in the strip down the left

// the battery ladder, the same eight bars as Klingon Stardate's, four rows apart from row 34. they sit
// against the corner strut that closes the loop by the clock bay, which leans the same way, and a bar
// starts 1.5 pixels clear of it, at x=22 on the strut's foot at row 69.5
#define KLINGON_TACTICAL_LADDER_TOP 34

// the two lamps on Chang's lamp block, LINK's pointing up over QUIET's pointing down. each is a triangle
// with a two pixel tip at x=15 and 16, x=12 to 19 at its base, in a black cut a pixel bigger all round.
// its word is centred in black on the block beside it, lined up with the cut's long edge. Antonio 10
// draws a row below the top of its box, so LINK's word sits on row 112 with the bottom of its cut and
// QUIET's starts on row 126 with the top of its cut
#define KLINGON_TACTICAL_LAMP_LEFT 12
#define KLINGON_TACTICAL_LAMP_MIDDLE 15
#define KLINGON_TACTICAL_LINK_TOP 103
#define KLINGON_TACTICAL_LINK_BOTTOM 111
#define KLINGON_TACTICAL_QUIET_TOP 127
#define KLINGON_TACTICAL_QUIET_BOTTOM 135
#define KLINGON_TACTICAL_LINK_WORD GRect(23, 103, 26, 12)
#define KLINGON_TACTICAL_QUIET_WORD GRect(23, 125, 26, 12)

// the latitude over the longitude, right aligned 2.5 pixels clear of the readout band, which leans
// right as it falls, so the longitude's line runs further out than the latitude's
#define KLINGON_TACTICAL_LAT GRect(0, 176, 29, 12)
#define KLINGON_TACTICAL_LON GRect(0, 189, 35, 12)

/** @} */
