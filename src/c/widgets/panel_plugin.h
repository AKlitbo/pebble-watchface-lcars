/**
 * @file panel_plugin.h
 * @brief The Plugin panel: one to three fields of a plugin the wearer picked on the settings page, or one
 * of the Pebble app's complications, drawn in the frame style of the layout it sits on.
 *
 * Every Plugin panel id draws through here. The id gives the panel's shape and its watch number, and the
 * number picks its record in READINGS_PANELS, which says which reading slots it shows, its style, its
 * header, its colours, and whether it draws its bar.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "ops/ops.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

/** @brief What a Plugin panel's bar shows: its word, its colour, and whether it draws one at all. */
typedef struct
{
    const char *label; ///< The word on the bar: the reading's name, the wearer's own, why there is no reading, or ""
    GColor accent;     ///< The bar's colour, or GColorClear for the theme's
    bool bare;         ///< The wearer took the bar off, so the panel draws no bar or word
} PluginChrome;

/**
 * @brief Fills in a Plugin panel's bar. The word belongs to the readings store and holds until its next
 * strip, which comes after this paint.
 *
 * @param id A Plugin panel id.
 * @param[out] out Receives the word, the colour, and whether there is a bar.
 */
void panel_plugin_chrome(uint8_t id, PluginChrome *out);

/**
 * @brief Paints a Plugin panel under its bar: its value with its unit, a bar for a reading with a range,
 * the caption, and the fields after the first where the shape has room for them.
 *
 * @param ctx The graphics context.
 * @param grid The ops grid.
 * @param id A Plugin panel id.
 * @param slot The slot the panel starts from.
 */
void panel_plugin_draw(GContext *ctx, const OpsGrid *grid, uint8_t id, int slot);

/** @} */
