/**
 * @file layout_klingon.h
 * @brief Where the Klingon layouts put things: Klingon Transporter, Klingon Engineering, and Klingon
 * Stardate, kept in step with the shapes their frames draw.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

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

// the clock inside the hexagon, which runs rows 20 to 96 with its points at x=26 and x=174, a clear row
// under the crown
#define KLINGON_TRANSPORTER_TIME GRect(26, 21, 148, 74)

// the AM/PM sits in a black tab that breaks the hexagon's top edge over the colon, outlined on its top
// and sides in the hexagon's colour. the tab runs rows 17 to 28, a row under the crown and two above
// the digits, and Antonio 10's capitals sit a row into their box, so a word from row 18 lands on rows
// 19 to 26. the colon moves with the hours, so the watch measures where it is on each paint
#define KLINGON_TRANSPORTER_TAB_TOP 17
#define KLINGON_TRANSPORTER_TAB_BOTTOM 28
#define KLINGON_TRANSPORTER_TAB_PAD 4
#define KLINGON_TRANSPORTER_MERIDIEM_TOP 18

// the date ends beside the crown and grows left from it, and the latitude sits to the crown's right,
// small and amber, both clear of the border's cut corners. the crown sits right of centre, from x=100
// to x=160, which leaves a long date 84 wide
#define KLINGON_DATE GRect(14, 4, 84, 11)
#define KLINGON_LAT GRect(162, 4, 24, 11)

// six panels sit in two columns of three between the gauges, 69 wide from x=28 and x=103, on rows 102,
// 135, and 168. that is a row 2 looser than Tactical's, and the last reading ends about row 195, clear
// of the foot on row 204. each panel's header is its word in red, then a thin red rule out
// to a small amber triangle at the column's end
#define KLINGON_TRANSPORTER_COL_L 28
#define KLINGON_TRANSPORTER_COL_R 103
#define KLINGON_TRANSPORTER_ROW_TOP 102
#define KLINGON_TRANSPORTER_ROW_PITCH 33
#define KLINGON_TRANSPORTER_ROWS 3
#define KLINGON_TRANSPORTER_BOTTOM 200
#define KLINGON_TRANSPORTER_R_L (KLINGON_TRANSPORTER_COL_R - 3)
#define KLINGON_TRANSPORTER_R_R 172
#define KLINGON_RULE_H 2
#define KLINGON_MARK_W 12

// each side's gauge: its word over the top, a column of slats lit from the bottom, then its reading,
// all 23 across from x=3, inside the border. a filled path covers one row past its last point, so a slat two rows high fills
// three and leaves a row of black before the next. the slats lean in toward the face, a pixel for
// every thirty rows, and stop short of the hexagon's points
#define KLINGON_TRANSPORTER_WORD GRect(3, 32, 23, 12)
#define KLINGON_SLAT_X 3
#define KLINGON_SLAT_TOP 46
#define KLINGON_SLAT_BOTTOM 182
#define KLINGON_SLAT_W 14
#define KLINGON_SLAT_H 2
#define KLINGON_SLAT_PITCH 4
#define KLINGON_SLAT_LEAN 30
#define KLINGON_TRANSPORTER_READING GRect(3, 185, 23, 12)

// the phone link and Quiet Time in slanted blocks at each end of the foot, rows 204 to 218, with the
// strip of triangles between them from x=50 to x=150. a block is filled with a black word while its
// state is on, and an outline with a dim word while it is off, the way Engineering's and
// Transporter's blocks are. each block's slanted end runs the same way as the triangle beside it,
// rising from bottom left to top right. the border's bottom corners are cut 12 deep, so the left
// block starts at x=14. Antonio 10's capitals sit a row into their box, so the word drops two rows,
// which puts the capitals on rows 207 to 215 and the tail of a Q on 216, a row clear of the edge
#define KLINGON_LINK GRect(14, 204, 34, 15)
#define KLINGON_STATE_SLANT 4
#define KLINGON_STATE_DROP 2

// --- Klingon Engineering ---
// Engineering in Klingon shapes: the stacked clock in a tall hexagon over the mesh, a slat gauge down
// the left for the power core, and Engineering's six panels down the right. the border, the crown, the
// date and latitude, and the foot with its LINK and QUIET blocks are Klingon Transporter's. every place
// here matches the shapes frame/klingon.js draws for its frames, and it has one frame a theme. mirrored,
// everything above the foot flips across the face, so the panels run down the left and the gauge down
// the right, the same as its mirrored frames

// the hexagon runs rows 20 to 200 from x=28 to x=122, its points shallow so the digits keep most of the
// width. the hours stand over the minutes in Antonio 80, centred on its points on row 110 and 17 rows
// apart, with the AM/PM in the gap between them
#define KLINGON_ENGINEERING_HOURS GRect(28, 19, 94, 90)
#define KLINGON_ENGINEERING_MERIDIEM GRect(28, 104, 94, 12)
#define KLINGON_ENGINEERING_MINUTES GRect(28, 106, 94, 90)

// the AM/PM sits in a black box outlined in the word colour, rows 103 to 115, in the 17 open rows between
// the hours and the minutes, so the grid behind it never runs through the word. its capitals land on rows
// 105 to 113, a clear row inside each edge
#define KLINGON_ENGINEERING_BOX_TOP 103
#define KLINGON_ENGINEERING_BOX_BOTTOM 115
#define KLINGON_ENGINEERING_BOX_PAD 4

// a .beats reading has three digits, too wide for Antonio 80 in the hexagon, so it stands alone in
// Antonio 62 across its points with .BEATS under it
#define KLINGON_ENGINEERING_BEATS GRect(28, 72, 94, 76)
#define KLINGON_ENGINEERING_BEATS_WORD GRect(28, 140, 94, 16)

// six panels down one column, 69 wide from x=127, 30 rows apart from row 20, between the hexagon's right
// point and the border
#define KLINGON_ENGINEERING_COL 127
#define KLINGON_ENGINEERING_ROW_0 20
#define KLINGON_ENGINEERING_ROW_PITCH 30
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

// the date between the two triangles, which run rows 21 to 33 from x=42 and x=144. it steps down from
// Antonio 24 through 20 and 16 to 14 for a long format, each box set so the capitals stay level with the
// middle of the triangles. Antonio's capitals end a row short of the font's size into their box
#define KLINGON_STARDATE_DATE(y, h) GRect(57, (y), 86, (h))
#define KLINGON_STARDATE_DATE_24 KLINGON_STARDATE_DATE(14, 30)
#define KLINGON_STARDATE_DATE_20 KLINGON_STARDATE_DATE(16, 26)
#define KLINGON_STARDATE_DATE_16 KLINGON_STARDATE_DATE(18, 22)
#define KLINGON_STARDATE_DATE_14 KLINGON_STARDATE_DATE(19, 20)

// the hexagon runs rows 51 to 123 with its points at x=14 and x=186, two clear rows under the arm below
// the date, which leaves room for the AM/PM's tab between them. the clock sits a row lower in its box
// than the hexagon's top, as on Klingon Transporter, so the digits land on rows 60 to 115, inside the
// hexagon's inner line on rows 55 to 119
#define KLINGON_STARDATE_TIME GRect(14, 52, 172, 74)

// four panels in two columns of two, in Klingon Transporter's columns and its row pitch, so on rows 139
// and 172. the upper row's header sits five rows under the ops elbow's arm, and the last body ends on
// row 203, two rows above the foot. a reading in the right column runs to the hexagon's right point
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

/** @} */
