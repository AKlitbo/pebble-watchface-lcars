/**
 * @file layout.h
 * @brief Spatial map for the LCARS frame (200x228), kept in sync with the background image.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "ui/engine/engine.h"
#include "io/frame_link.h"

/**
 * @defgroup watchface-lcars LCARS Watchface
 * @brief The LCARS Stardate Emery watchface.
 * @{
 */

// --- Ops slot geometry ---
// all four slots are the same shape so it gets described once here and stamped
// out per column and row. every offset is measured from the slot's bar origin
//
// the value box runs to the far edge of its column. catalogue readings get long so
// every pixel of room here is one that keeps a reading on the full-size font
// instead of stepping it down
//
// dy is the nudge a smaller font needs. text sits at the top of its box so a step
// down has to push the box down by the cap height it lost. otherwise the reading
// floats above the line the other rows sit on. same trick the date banner uses
#define OPS_GLYPH_W 3   // gap from the bar's left edge to the glyph
#define OPS_TEXT_GAP 3  // gap from the glyph to the reading so the two do not crowd

// where a reading starts: past the glyph and its gap
#define OPS_TEXT_X(x) ((x) + OPS_GLYPH_W + 14 + OPS_TEXT_GAP)

// a value box is handed its column's right edge rather than a width. that way the
// gap above it can change without dragging the right margin along with it
#define OPS_BAR(x, y)               GRect((x), (y), 69, 11)
#define OPS_LABEL(x, y)             GRect((x) + 8, (y), 54, 11)
#define OPS_GLYPH(x, y)             GRect((x) + OPS_GLYPH_W, (y) + 13, 14, 14)
#define OPS_VALUE(x, y, r, dy)      GRect(OPS_TEXT_X(x), (y) + 11 + (dy), (r) - OPS_TEXT_X(x), 18)
#define OPS_VALUE_WIDE(x, y, r, dy) GRect((x) + OPS_GLYPH_W, (y) + 11 + (dy), \
                                          (r) - ((x) + OPS_GLYPH_W), 18)

// --- Sensors Block ---
// the tall weather block, measured from its column's bar so it sits the same in either column. the
// glyphs are sized 1:1 to their bitmaps
#define SENSORS_WX_ICON(x, y) GRect((x) - 1, (y) + 10, 24, 24)  // the condition glyph, centred above the thermometer
#define SENSORS_COND(x, y)    GRect((x) + 25, (y) + 14, 42, 18) // the condition word beside it (Antonio 16)
#define SENSORS_THERMO(x, y)  GRect((x) + 4, (y) + 38, 13, 17)  // the thermometer, centred below the condition glyph
#define SENSORS_TEMP(x, y)    GRect((x) + 20, (y) + 36, 49, 24) // the temperature beside it (Antonio 20)
// the weather glyphs are not all cut to the same margin. any whose art starts
// higher than this inside its box gets nudged down to it. that keeps the whole
// set clear of the bar overhead
#define WX_MIN_TOP 2

// --- LCARS Header Bars ---
// these get drawn rather than baked into the background art. each one is a pill
// an 8px rounded cap at either end with a square body between them
// a 1px notch of the black field sits between each cap and the body
// the label holder box is painted over the top afterwards
#define BAR_CAP_W 8
#define BAR_NOTCH 1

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

/**
 * @brief Whether the layout on show is one of the Klingon ones.
 *
 * @return True for Klingon Engineering, Klingon Stardate, and Klingon Transporter.
 */
bool layout_is_klingon(void);

/**
 * @brief Where something on a Klingon layout's right side sits, given its place on the left side.
 *
 * @param box Its place on the left side.
 * @return The same place mirrored onto the right side.
 */
static inline GRect klingon_right(GRect box)
{
    box.origin.x = 200 - box.origin.x - box.size.w;
    return box;
}

/**
 * @brief Register fonts, build the baked frame + overlays, and set the background.
 *
 * Call after the window exists and before engine_init, so the frame sits under the slots.
 *
 * @param window The main window.
 */
void stardate_setup(Window *window);

/**
 * @brief Fill the engine's slot list: the text readouts plus the overlays draw-slot.
 *
 * @param out The slot array to fill.
 * @param max How many slots out can hold.
 * @param bounds The window's root bounds (for the full-window overlays slot).
 * @return How many slots were written.
 */
uint8_t stardate_build(EngineSlot *out, uint8_t max, GRect bounds);

/**
 * @brief Whether any ops slot is showing a pick, after the shape rules.
 *
 * main asks this to start only the health parts a panel on screen needs.
 *
 * @param id The OpsId.
 * @return True when a slot shows it.
 */
bool stardate_ops_shows(uint8_t id);

/**
 * @brief Whether the clock is on the face.
 *
 * The Stardate layout always draws it. On Tactical it is a panel, and a wearer can leave it off.
 *
 * @return True when the clock is drawn.
 */
bool stardate_shows_clock(void);

/**
 * @brief Whether the date is on the face, the same way as the clock.
 *
 * @return True when the date is drawn.
 */
bool stardate_shows_date(void);

/**
 * @brief Whether a rail gauge of the layout on show is set to a pick, such as Engineering's core or
 * either of Transporter's rails.
 *
 * main asks this, beside stardate_ops_shows, to start only the stores a gauge on screen reads.
 *
 * @param id The OpsId.
 * @return True when a gauge shows it.
 */
bool stardate_gauge_shows(uint8_t id);

/**
 * @brief Whether any drawn ops slot is showing the .beats reading.
 *
 * A beat is 86.4 seconds, so a slot showing one needs its own ticker rather than the minute
 * tick. The pick is independent of the clock's own time format, so this asks the slots.
 *
 * @return True if at least one slot on screen shows .beats.
 */
bool stardate_ops_shows_beats(void);

/**
 * @brief The theme showing right now.
 *
 * In Fixed mode the face wants the picked theme. In Day / Night / Quiet mode it wants the night or
 * Quiet Time theme when those are on and in effect, and the picked one otherwise. While the watch does
 * not have the frame for that theme in the picked layout, the face shows Stardate Classic instead, and
 * this gives Classic. Every paint reads its colours from here, so the whole face stays on one theme.
 *
 * @return A theme setting value.
 */
uint8_t stardate_active_theme(void);

/**
 * @brief Reload the frame if the active theme has changed since the last paint.
 *
 * Call it on the clock tick so Day / Night / Quiet mode swaps the frame when dark falls or Quiet
 * Time starts. It does nothing when the theme has not moved.
 *
 * @return True when the layout on show changed too, such as a night theme whose frame the watch does
 * not have turning the face to Stardate Classic. The caller then applies the whole face again, since
 * the panels and what the stores serve them move with it.
 */
bool stardate_refresh_theme(void);

/**
 * @brief Re-apply the theme by swapping the frame bitmap.
 */
void stardate_apply_theme(void);

/**
 * @brief Loads the frame again after one arrived from the phone, if the face was waiting for it.
 *
 * @return True when the face on show changed, which the caller follows by applying the whole face
 * again, so the layout the wearer picked replaces Stardate Classic.
 */
bool stardate_reload_frame(void);

/**
 * @brief Lists the frames the face needs, for the phone to send. These follow the settings, not the
 * face on show. The frame the face wants on screen comes first, then the picked layout's day theme,
 * then its night and Quiet Time themes when Day / Night / Quiet mode has them on. A repeat is left
 * out. The frame the watch keeps can be listed, and frame_link leaves it out of what it asks for.
 *
 * @param out Where the ids go, FRAME_LINK_NEEDS_MAX long.
 * @return How many it wrote.
 */
int stardate_frames_needed(uint16_t *out);

/**
 * @brief Tear down the frame, overlays, and fonts.
 */
void stardate_teardown(void);

/** @} */
