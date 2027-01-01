/**
 * @file dev_show.c
 * @brief The dev harness's layout hook for the walks in paf.dev.config.json.
 *
 * Most walks change only settings, so their steps carry no layout string. The mask walks carry one
 * naming the probe themes, such as `probes:10,9,11`, which dev_probes reads. Any other string, or none,
 * turns the probes off, so each step shows the themes it means whichever step came before it. A release
 * build leaves DEV_MODE off and carries none of it.
 *
 * @ingroup watchface-lcars
 */
#include <pebble.h>

#if DEV_MODE
#include "dev/dev_config.h"
#include "dev/dev_probes.h"

void dev_show_layout(const char *layout)
{
    dev_probes_pick(layout);
}
#endif
