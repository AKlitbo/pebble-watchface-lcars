/**
 * @file layout_round.h
 * @brief Where the round Starfleet layouts put things, kept in step with their frames in
 * src/frames/round/starfleet.
 *
 * The screen is 260 across, and its middle is at 130. Everything here is for the rail on the left. With
 * it on the right the frame flips, and what sits on a rail flips with it.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

// --- Panels ---
// two columns of bars 69 wide with 5 between them, the same as emery's. rows are 30 apart unless
// a layout says otherwise, a row closer than emery's, which keeps a big panel's last line clear of the ring
// and of Tactical's strips
#define ROUND_COL_PITCH 74
#define ROUND_BAR_W 69
#define ROUND_GRID_W (ROUND_COL_PITCH + ROUND_BAR_W)
#define ROUND_ROW_H 30

// --- The Crown ---
// the battery gauge in the crown of Stardate and Tactical, rows 0 to 18 at the middle of the screen. the
// gauge is 32 wide and its nub 3, so this puts the two together in the middle
#define ROUND_BATTERY GRect(112, 3, 32, 12)

// --- Rail Blocks ---
// each block is 20 rows. Antonio 12's capitals are 10 rows and sit 2 into their box, so 3 down puts them in
// the middle. the words keep 5 clear of the block's inner edge, since the rim cuts its outer one
#define ROUND_BLOCK_WORD_DROP 3
#define ROUND_BLOCK_WORD_GAP 5

// --- Stardate ---
// a ring with a rail down each side. the date sits under the crown, the clock under the two strips, and
// the panels under the clock
#define ROUND_STARDATE_X 60
#define ROUND_STARDATE_BAR_Y 32
#define ROUND_STARDATE_TIME GRect(61, 92, 142, 74)
#define ROUND_STARDATE_MERIDIEM GRect(158, 98, 45, 14)
#define ROUND_STARDATE_GRID_Y 157
#define ROUND_STARDATE_ROW_H 33

// the date's bar is shorter than the panels', since the ring is narrower that far up
#define ROUND_STARDATE_BAR GRect(71, ROUND_STARDATE_BAR_Y, 120, 11)

// LINK over QUIET on the rail, and the coordinates level with them on the far one
#define ROUND_STARDATE_LINK GRect(0, 113, 54, 20)
#define ROUND_STARDATE_QUIET GRect(0, 135, 54, 20)
#define ROUND_STARDATE_LAT GRect(217, 116, 43, 16)
#define ROUND_STARDATE_LON GRect(217, 138, 43, 16)

// --- Tactical ---
// three rooms, the top and bottom ones domes, with LINK and QUIET and the coordinates either side of the
// middle one
#define ROUND_TACTICAL_X 58
#define ROUND_TACTICAL_TOP 31
#define ROUND_TACTICAL_MID 101
#define ROUND_TACTICAL_BOTTOM 170
#define ROUND_TACTICAL_LINK GRect(0, 109, 52, 20)
#define ROUND_TACTICAL_QUIET GRect(0, 131, 52, 20)
#define ROUND_TACTICAL_LAT GRect(212, 112, 48, 16)
#define ROUND_TACTICAL_LON GRect(212, 134, 48, 16)

// --- Engineering ---
// the core is the left of the ring, lit from the bottom up, between the block with its word and the one
// with its reading. Antonio 80's digits sit 11 rows into their box, so the hours land on rows 52 to 121
// and the minutes on rows 139 to 208, with the AM or PM between them
#define ROUND_ENGINEERING_HOURS GRect(48, 41, 95, 90)
#define ROUND_ENGINEERING_MERIDIEM GRect(48, 123, 95, 16)
#define ROUND_ENGINEERING_MINUTES GRect(48, 128, 95, 90)
#define ROUND_ENGINEERING_BEATS GRect(44, 92, 98, 76)
#define ROUND_ENGINEERING_BEATS_WORD GRect(48, 160, 95, 16)

// six panels down one column. the middle two step out toward the rim, where there is room
#define ROUND_ENGINEERING_COL 136
#define ROUND_ENGINEERING_ROW_0 41
#define ROUND_ENGINEERING_STEP 10

// --- Transporter ---
// a gauge down each side of the ring, the clock in a frame of its own, and two grids under it. it has no
// mirrored frame
#define ROUND_TRANSPORTER_TIME GRect(64, 32, 142, 74)
#define ROUND_TRANSPORTER_MERIDIEM GRect(56, 59, 16, 12)

// the part of the nub that stands out past the frame's side, which a clock with no AM/PM paints over
#define ROUND_TRANSPORTER_NUB_OVERHANG GRect(56, 58, 10, 12)

// the date on the frame's top bar, rows 24 to 35, just before the round cap
#define ROUND_TRANSPORTER_DATE GRect(78, 23, 108, 13)
#define ROUND_TRANSPORTER_X 58
#define ROUND_TRANSPORTER_TOP 102
#define ROUND_TRANSPORTER_TOP_ROW_H 31
#define ROUND_TRANSPORTER_BOTTOM (ROUND_TRANSPORTER_TOP + 2 * ROUND_TRANSPORTER_TOP_ROW_H)

// --- The Ring ---
// a ring gauge is thirteen cells with seven tenths of a degree clear at each end. angles run clockwise
// from three o'clock, so the left side's bottom cell comes first. they are in tenths of a degree
#define ROUND_CELLS 13
#define ROUND_CELL_INNER 113
#define ROUND_CELL_SEAM 7
#define ROUND_ENGINEERING_CELLS_FROM 1420
#define ROUND_ENGINEERING_CELLS_SPAN 760
#define ROUND_TRANSPORTER_CELLS_FROM 1440
#define ROUND_TRANSPORTER_CELLS_SPAN 720

// LINK and QUIET at the foot of the ring, the inner edge of each and where it runs from and to
#define ROUND_ENGINEERING_FOOT_INNER 112
#define ROUND_ENGINEERING_LINK_FROM 910
#define ROUND_ENGINEERING_LINK_TO 1230
#define ROUND_ENGINEERING_QUIET_FROM 570
#define ROUND_ENGINEERING_QUIET_TO 890
#define ROUND_TRANSPORTER_FOOT_INNER 115
#define ROUND_TRANSPORTER_LINK_FROM 950
#define ROUND_TRANSPORTER_LINK_TO 1270
#define ROUND_TRANSPORTER_QUIET_FROM 530
#define ROUND_TRANSPORTER_QUIET_TO 850

/** @} */
