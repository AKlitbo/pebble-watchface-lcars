/**
 * @file look.h
 * @brief Saved setups on the watch: the Night and Quiet Time looks the phone sends as setup codes, and
 * the switch that decides which look is on show.
 *
 * A look is a whole face: the layout and its mirror, the theme, Bar Labels, the gauges and power core,
 * and the panels. By day the watch wears the look on the settings page, read from the ordinary
 * settings. At night and during Quiet Time it can wear a saved setup instead, and while one is on the
 * settings accessors read from it.
 *
 * @ingroup watchface-lcars
 */
#pragma once

#include <pebble.h>

/// The most panels a look carries, Tactical's twelve
#define LOOK_PANELS_MAX 12

/** @brief One whole look, as a setup code describes it. */
typedef struct
{
    uint8_t pick;                    ///< the Layout pick, twice the layout plus one when mirrored
    uint8_t theme;                   ///< the Frame Theme
    uint8_t labels;                  ///< a LcarsSide, which end of each bar its word sits at
    uint8_t gauge_left;              ///< the OpsId Transporter's left gauge shows
    uint8_t gauge_right;             ///< the OpsId its right gauge shows
    uint8_t core;                    ///< the OpsId Engineering's power core shows
    uint8_t panels[LOOK_PANELS_MAX]; ///< the panels of the layout's own panel family, in cell order
    uint8_t panel_count;             ///< how many of panels the layout's family keeps
} LcarsLook;

/**
 * @brief Reads a setup code, such as "21,12,0,72,64,72|84,20,20,...".
 *
 * The whole code is refused when anything in it is wrong, so a damaged one means no setup rather than
 * half a look.
 *
 * @param code The code, or "0" for no setup.
 * @param out Receives the look. Left as it was when the code is refused.
 * @return True when the code held a whole look.
 */
bool look_parse(const char *code, LcarsLook *out);

/**
 * @brief Reads the Night and Quiet Time setups out of the saved settings. Call after the settings load
 * and after every save, before look_switch_sync.
 */
void look_switch_load(void);

/**
 * @brief Puts on the look the hour and Quiet Time call for: the Quiet Time setup during Quiet Time, the
 * Night setup at night, and the day look otherwise. A role with no setup assigned keeps the day look.
 *
 * @return True when the look on show changed.
 */
bool look_switch_sync(void);

/**
 * @brief Whether any look the watch can wear passes a test: the day look, and the Night and Quiet Time
 * setups when they are assigned. The look on show is put back afterwards.
 *
 * The feeds behind a panel run while any of these shows it, so a panel on the Night setup has its
 * readings ready when night comes.
 *
 * @param test The test, asked with each look on show in turn.
 * @param id What to hand the test, such as an OpsId.
 * @return True when any of them passes.
 */
bool look_any(bool (*test)(uint8_t id), uint8_t id);

/**
 * @brief Visits every look the watch can wear, the way look_any does, without stopping at the first. The
 * look on show is put back afterwards.
 *
 * @param visit Called with each look on show in turn.
 * @param data Handed to each call, such as a table the visits fill in.
 */
void look_each(void (*visit)(void *data), void *data);
