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

#include "ui/engine/engine.h"
#include "io/frame_link.h"
#include "theme/theme.h"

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
