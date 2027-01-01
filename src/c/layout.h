/**
 * @file layout.h
 * @brief What the rest of the face uses from the layouts: the ops panel geometry every layout shares,
 * the header bars' shape, and the calls main makes to set up, build, and theme the face. Each family's
 * own places are in layout_starfleet.h, layout_klingon.h, and layout_romulan.h.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "anim/anim.h"
#include "ui/engine/engine.h"
#include "theme/theme.h"
#include "ops/plugin_ids.h"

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

/**
 * @brief The look the layout on show is drawn in.
 *
 * @return CULTURE_KLINGON for Klingon Engineering, Klingon Stardate, and Klingon Transporter,
 * CULTURE_ROMULAN for the three Romulan layouts, and CULTURE_STARFLEET for the LCARS layouts.
 */
Culture layout_culture(void);

/**
 * @brief The colours the layout on show draws in over its frame, for the theme on show.
 *
 * @return Its culture's colours in that theme.
 */
CultureColours layout_colours(void);

/**
 * @brief Register fonts, draw the frame and build the overlays, and set the background.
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
 * @brief Whether any look the watch can wear shows a pick in a slot: the day look, and the Night and
 * Quiet Time setups when they are assigned.
 *
 * main asks this rather than stardate_ops_shows to start a store's feed, so a panel on the Night setup
 * has its readings ready when night comes.
 *
 * @param id The OpsId.
 * @return True when any of them shows it.
 */
bool stardate_ops_placed(uint8_t id);

/**
 * @brief The shapes each Plugin panel is placed at on any look the watch can wear: the day look, and the
 * Night and Quiet Time setups when they are assigned. A cell a bigger panel covers, and a panel that does
 * not fit where it is saved, place nothing.
 *
 * main hands this to plugin_slots for the readings store's mask, so a panel on the Night setup has its
 * readings ready when night comes.
 *
 * @param[out] shapes One entry for each watch number, a bit for each OpsShape it is placed at. Zero it first.
 */
void stardate_plugin_shapes(uint8_t shapes[PLUGIN_IDS_NUMBERS]);

/**
 * @brief Whether any look the watch can wear shows a panel that reads from a source, the same way.
 *
 * @param source The AnimSource, such as ANIM_SOURCE_CALENDAR for the panels that show the calendar.
 * @return True when any of them shows one.
 */
bool stardate_source_placed(uint8_t source);

/**
 * @brief Whether a rail gauge of any look the watch can wear is set to a pick, the same way.
 *
 * @param id The OpsId.
 * @return True when any of them shows it.
 */
bool stardate_gauge_placed(uint8_t id);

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
 * @brief The theme showing right now, the Frame Theme of the look on show. Every paint reads its
 * colours from here, so the whole face stays on one theme.
 *
 * @return A theme setting value.
 */
uint8_t stardate_active_theme(void);

/**
 * @brief Re-apply the theme by swapping the frame.
 *
 * The words on the frame's blocks take their colour from the frame when the face is built, so a face
 * built before this draws a new one has to be built again.
 *
 * @return Whether a new frame was drawn.
 */
bool stardate_apply_theme(void);

/**
 * @brief The boxes the clock's digits sit in on screen, for Transporter Beam.
 *
 * @param boxes Filled with a box for each of the clock's text slots, the hours first on a stacked clock.
 * @return How many, 0 for a layout showing no clock.
 */
uint8_t stardate_clock_boxes(AnimClockBox boxes[ANIM_CLOCK_BOXES]);

/**
 * @brief The boxes of the clock's digits that changed since the last look, for the minute change.
 * Each call notes what the clock reads now, so call it once a tick.
 *
 * @param boxes Filled with a box for each slot whose text changed, from its first changed character.
 * @param measure False to only note the text, which skips measuring boxes nothing will use.
 * @return How many, 0 when nothing changed or with measure off.
 */
uint8_t stardate_clock_changed(AnimClockBox boxes[ANIM_CLOCK_BOXES], bool measure);

/**
 * @brief The frame's own colour at a spot, for the clock effects to tell the frame's pixels from the
 * digits'.
 *
 * @param x The column.
 * @param y The row.
 * @return The colour as an argb value, or 0 when no frame is drawn there.
 */
uint8_t stardate_frame_colour(int x, int y);

/**
 * @brief The theme's accent: the bars' end cap colour on a Starfleet layout, or the mark colour on a
 * Klingon or Romulan one.
 *
 * @return The colour.
 */
GColor stardate_accent(void);

/**
 * @brief Tear down the frame, overlays, and fonts.
 */
void stardate_teardown(void);

/** @} */
