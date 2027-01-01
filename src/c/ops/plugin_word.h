/**
 * @file plugin_word.h
 * @brief The word on a Plugin panel's bar: why its reading is missing, or the reading's name.
 *
 * LCARS draws every Plugin panel in its own look, so the bar always shows and its word ignores the header the
 * record names. A panel saved by a face that offers a header choice, or by an older page, still reads the
 * same as one of LCARS's own. This is plain C, so plugin_word.spec.c pins it on the computer.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <stdbool.h>
#include <stdint.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

/**
 * @brief Why a panel's first field has no reading to show, in the words its bar says.
 *
 * A complication with nothing picked in the Pebble app reads as unavailable, since only the Pebble app can
 * fix it. A plugin field with nothing in it yet has no reason, and shows its dash under its name.
 *
 * @param kind The field's reading, one of the READINGS_KIND_ values.
 * @param complication Whether the panel follows one of the Pebble app's complications.
 * @return The words, or NULL when the reading can show.
 */
const char *plugin_word_reason(uint8_t kind, bool complication);

/**
 * @brief The word on a Plugin panel's bar.
 *
 * A complication names its reading, since its instance is often a place. A plugin panel names its instance,
 * the name the phone writes into the first field, or the reading when it has none.
 *
 * @param kind The first field's reading, one of the READINGS_KIND_ values.
 * @param complication Whether the panel follows one of the Pebble app's complications.
 * @param label The first field's name, such as BATTERY LEVEL.
 * @param name The name the phone wrote for the first field, or "".
 * @return The word, one of the strings passed in or a reason.
 */
const char *plugin_word(uint8_t kind, bool complication, const char *label, const char *name);

/** @} */
