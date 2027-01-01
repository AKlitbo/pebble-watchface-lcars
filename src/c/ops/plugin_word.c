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
    const char *reason = readings_reason(kind, complication);

    if (reason)
    {
        return reason;
    }

    return (complication || !name[0]) ? label : name;
}

/** @} */
