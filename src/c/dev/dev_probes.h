/**
 * @file dev_probes.h
 * @brief The probe themes a dev build shoots the settings page's masks under.
 *
 * A probe is a real theme that a walk step's layout string names, such as `probes:10,9,11`. While that step
 * shows, theme.c paints each named theme in its probe's colours from mask_probes.g.h, every role its own
 * colour, over the theme's own frame. So the walk steps the theme setting through the probes like any other
 * themes, and a step without the string shows every theme as it ships. tools/masks says how the shots are
 * read back.
 *
 * Only a dev build has any of it. A release build never includes this header.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

/// the most probes a step can name. theme.c paints only those mask_probes.g.h has colours for
#define DEV_PROBES_MOST 4

/**
 * @brief Reads which themes are probes from a walk step's layout string, or turns the probes off for
 * any other string.
 *
 * @param layout The step's layout string, such as `probes:10,9,11` for probes A, B, and C.
 */
void dev_probes_pick(const char *layout);

/**
 * @brief Which probe a theme paints in on the step showing now.
 *
 * @param theme The theme setting value.
 * @return The probe, from 0, or -1 for a theme that paints in its own colours.
 */
int dev_probe_of(uint8_t theme);

/** @} */
