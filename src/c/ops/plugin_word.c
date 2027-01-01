/**
 * @file plugin_word.c
 * @brief The word on a Plugin panel's bar, from its first field alone.
 *
 * @ingroup watchface-lcars
 */
#include "ops/plugin_word.h"

#include "wire/wire_caps.g.h"

#include <stddef.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

const char *plugin_word_reason(uint8_t kind, bool complication)
{
    switch (kind)
    {
        case READINGS_KIND_WAITING:
            return "NEEDS ACCESS";
        case READINGS_KIND_NO_PLUGIN:
            return "NO SOURCE";
        case READINGS_KIND_UNAVAILABLE:
            return "NOT AVAILABLE";
        case READINGS_KIND_EMPTY:
            return complication ? "NOT AVAILABLE" : NULL;
        default:
            return NULL;
    }
}

const char *plugin_word(uint8_t kind, bool complication, const char *label, const char *name)
{
    const char *reason = plugin_word_reason(kind, complication);

    if (reason)
    {
        return reason;
    }

    return (complication || !name[0]) ? label : name;
}

/** @} */
