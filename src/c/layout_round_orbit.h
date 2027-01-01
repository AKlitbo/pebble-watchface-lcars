/**
 * @file layout_round_orbit.h
 * @brief Where the Orbit layouts put things, kept in step with their frames in src/frames/round/orbit.
 *
 * The screen is 260 across, and its middle is at 130. Orbit has no mirrored frame, since its rings run all
 * the way round.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

// --- The Rings ---
// the minutes fill 60 cells and the hours 12 inside them. what is still to come is a thin line through the
// middle of each ring, broken where the cells would be, with a mark across the minutes' at every fifth one
// lengths are from the middle of the screen, and angles are tenths of a degree clockwise from 12
#define ORBIT_MINUTE_INNER 109
#define ORBIT_MINUTE_LINE 117
#define ORBIT_HOUR_INNER 89
#define ORBIT_HOUR_OUTER 100
#define ORBIT_HOUR_LINE 93
#define ORBIT_LINE_H 3
#define ORBIT_CELL 60
#define ORBIT_HOUR_CELL 300

/// half of the gap between two cells, and half of a fifth minute's mark
#define ORBIT_MINUTE_SEAM 6
#define ORBIT_HOUR_SEAM 12
#define ORBIT_MARK 10

// --- The Number Blocks ---
// each rides its ring, centred on where a hand would point, with black round it. a minute block and its black run
// two cells either way, so they end in a gap and never leave a sliver of a cell
#define ORBIT_MINUTE_BLOCK_INNER 105
#define ORBIT_HOUR_BLOCK_INNER 82
#define ORBIT_HOUR_BLOCK_OUTER 103
#define ORBIT_MINUTE_BLOCK_HALF 100
#define ORBIT_HOUR_BLOCK_HALF 110
#define ORBIT_BLOCK_EDGE 2
#define ORBIT_BLOCK_EDGE_TENTHS 20

// --- The Middle ---
// the AM or PM, the date, the four panels, the link and Quiet Time, and the battery, from the top. the panels'
// corners come within 2 pixels of the hour block's edge, so the grid can't grow
#define ORBIT_X 58
#define ORBIT_ROW 100
#define ORBIT_ROW_H 30
#define ORBIT_MERIDIEM GRect(110, 57, 40, 12)
#define ORBIT_DATE(y, h) GRect(83, (y), 94, (h))
#define ORBIT_DATE_H 32

// Romulan's brackets either side of the date. past this half width of the date, their outer ends would run
// into the hour block
#define ORBIT_BRACKET_Y 76
#define ORBIT_BRACKET_ROOM 45
#define ORBIT_LINK GRect(96, 168, 32, 14)
#define ORBIT_QUIET GRect(132, 168, 32, 14)
#define ORBIT_STATE_DROP 1
#define ORBIT_BATTERY_X 111
#define ORBIT_BATTERY_Y 189
#define ORBIT_BATTERY_H 7
#define ORBIT_BATTERY_CELLS 8
#define ORBIT_BATTERY_PITCH 5
#define ORBIT_BATTERY_CELL_W 3

/** @} */
