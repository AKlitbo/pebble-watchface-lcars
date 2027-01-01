/**
 * @file dev_probes.c
 * @brief Which themes paint in probe colours on the walk step showing now. A release build leaves
 * DEV_MODE off and carries none of it.
 *
 * @ingroup watchface-lcars
 */
#include <pebble.h>

#if DEV_MODE
#include "dev/dev_probes.h"

#include <string.h>

/// the theme each probe is painted over, read only once a step has named them
static uint8_t s_probe_themes[DEV_PROBES_MOST];

/// how many probes the step showing now names, none until a step names some
static int s_probe_count;

void dev_probes_pick(const char *layout)
{
    static const char prefix[] = "probes:";

    s_probe_count = 0;

    if (!layout || strncmp(layout, prefix, sizeof(prefix) - 1) != 0)
    {
        return;
    }

    // whole numbers with commas between, one a probe in order
    const char *at = layout + sizeof(prefix) - 1;

    for (int probe = 0; probe < DEV_PROBES_MOST && *at; probe++)
    {
        int theme = 0;

        while (*at >= '0' && *at <= '9')
        {
            theme = theme * 10 + (*at++ - '0');
        }

        s_probe_themes[probe] = (uint8_t)theme;
        s_probe_count = probe + 1;

        if (*at == ',')
        {
            at++;
        }
    }
}

int dev_probe_of(uint8_t theme)
{
    for (int probe = 0; probe < s_probe_count; probe++)
    {
        if (s_probe_themes[probe] == theme)
        {
            return probe;
        }
    }

    return -1;
}
#endif
