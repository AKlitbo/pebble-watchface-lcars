/**
 * @file panel_plugin.h
 * @brief The Plugin panel: one to three fields of a plugin the wearer picked on the settings page, or one
 * of the Pebble app's complications, drawn in the frame style of the layout it sits on.
 *
 * Every Plugin panel id draws through here. The id gives the panel's shape and its watch number, and the
 * number picks its record in READINGS_PANELS, which says which reading slots it shows and its style. Every
 * panel draws in the theme with its bar and the reading's name, whatever header, border, and colours the
 * record names.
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

/**
 * @brief The word on a Plugin panel's bar: why there is no reading, or the reading's name, or PLUGIN for a
 * free number. It belongs to the readings store and holds until its next strip, which comes after this paint.
 *
 * @param id A Plugin panel id.
 * @return The word.
 */
const char *panel_plugin_word(uint8_t id);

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
