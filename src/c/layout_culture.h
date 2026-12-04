/**
 * @file layout_culture.h
 * @brief Where the places the Klingon and Romulan layouts share sit: the coordinates beside the crown,
 * the clock in its wide shape, the stacked clock in its tall one, the panel columns, the gauge slats,
 * and the date over the clock. Each culture's frames keep these places, so the watch draws the same
 * pieces into both.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

// --- The Top Row ---
// the latitude sits to the crown's right, small, clear of the border's corner. the crown runs from x=100
// to x=160 on both cultures' frames, and a mirrored frame flips the latitude across with it
#define CULTURE_LAT GRect(162, 4, 24, 11)

// the LINK and QUIET blocks at each end of the foot each have a slanted end or two, 4 pixels across
// from the top row to the bottom one
#define CULTURE_STATE_SLANT 4

// --- The Wide Clock ---
// the clock inside a wide shape that runs rows 20 to 96 with its points at x=26 and x=174, a clear row
// under the crown
#define CULTURE_TRANSPORTER_TIME GRect(26, 21, 148, 74)

// the AM/PM sits in a black tab that breaks the shape's top edge over the colon, outlined on its top and
// sides in the frame's colour. the tab runs rows 17 to 28, a row under the crown and two above the
// digits, and Antonio 10's capitals sit a row into their box, so a word from row 18 lands on rows 19 to
// 26. the colon moves with the hours, so the watch measures where it is on each paint
#define CULTURE_TRANSPORTER_TAB_TOP 17
#define CULTURE_TRANSPORTER_TAB_BOTTOM 28
#define CULTURE_TRANSPORTER_TAB_PAD 4
#define CULTURE_TRANSPORTER_MERIDIEM_TOP 18

// --- The Panel Columns ---
// two columns of panels between the gauges, 69 wide from x=28 and x=103. a reading in the left column
// stops 3 short of the right column's word, and one in the right column runs to x=172
#define CULTURE_COL_L 28
#define CULTURE_COL_R 103
#define CULTURE_R_L (CULTURE_COL_R - 3)
#define CULTURE_R_R 172

// --- The Gauge Slats ---
// a gauge's slats sit in a column 14 across from x=3, inside the border. a filled path covers one row
// past its last point, so a slat two rows high fills three and leaves a row of black before the next
#define CULTURE_SLAT_X 3
#define CULTURE_SLAT_W 14
#define CULTURE_SLAT_H 2
#define CULTURE_SLAT_PITCH 4

// --- The Stacked Clock ---
// a tall shape runs rows 20 to 200 from x=28 to x=122. the hours stand over the minutes in Antonio 80,
// centred on row 110 and 17 rows apart, with the AM/PM in the gap between them
#define CULTURE_ENGINEERING_HOURS GRect(28, 19, 94, 90)
#define CULTURE_ENGINEERING_MERIDIEM GRect(28, 104, 94, 12)
#define CULTURE_ENGINEERING_MINUTES GRect(28, 106, 94, 90)

// the AM/PM sits in a black box outlined in the word colour, rows 103 to 115, in the 17 open rows between
// the hours and the minutes, so the grid behind it never runs through the word. its capitals land on rows
// 105 to 113, a clear row inside each edge
#define CULTURE_ENGINEERING_BOX_TOP 103
#define CULTURE_ENGINEERING_BOX_BOTTOM 115
#define CULTURE_ENGINEERING_BOX_PAD 4

// a .beats reading has three digits, too wide for Antonio 80 in the tall shape, so it stands alone in
// Antonio 62 across the middle with .BEATS under it
#define CULTURE_ENGINEERING_BEATS GRect(28, 72, 94, 76)
#define CULTURE_ENGINEERING_BEATS_WORD GRect(28, 140, 94, 16)

// six panels down one column beside the tall shape, 30 rows apart from row 20
#define CULTURE_ENGINEERING_ROW_0 20
#define CULTURE_ENGINEERING_ROW_PITCH 30
#define CULTURE_ENGINEERING_ROW(n) (CULTURE_ENGINEERING_ROW_0 + (n) * CULTURE_ENGINEERING_ROW_PITCH)

// --- The Date over the Clock ---
// the date between two marks under the crown, which run rows 21 to 33. it steps down from Antonio 24
// through 20 and 16 to 14 for a long format, each box set so the capitals stay level with the middle of
// the marks. Antonio's capitals end a row short of the font's size into their box
#define CULTURE_STARDATE_DATE(y, h) GRect(57, (y), 86, (h))
#define CULTURE_STARDATE_DATE_24 CULTURE_STARDATE_DATE(14, 30)
#define CULTURE_STARDATE_DATE_20 CULTURE_STARDATE_DATE(16, 26)
#define CULTURE_STARDATE_DATE_16 CULTURE_STARDATE_DATE(18, 22)
#define CULTURE_STARDATE_DATE_14 CULTURE_STARDATE_DATE(19, 20)

/** @} */
