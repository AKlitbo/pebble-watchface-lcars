/**
 * @file plugin_word.c
 * @brief The word on a Plugin panel's bar, from its first field alone.
 *
 * @ingroup watchface-lcars
 */
#include "ops/plugin_word.h"

#include "wire/readings_panels.h"

#include <stddef.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

const char *plugin_word(uint8_t kind, bool complication, const char *label, const char *name)
{
    // an empty complication has nothing picked in the Pebble app, so it says so in the word the plugin pages
    // use for it, rather than the NOT AVAILABLE a missing plugin gets
    if (complication && kind == READINGS_KIND_EMPTY)
    {
        return "UNASSIGNED";
    }

    const char *reason = readings_reason(kind, complication);

    if (reason)
    {
        return reason;
    }

    return (complication || !name[0]) ? label : name;
}

/** @} */
