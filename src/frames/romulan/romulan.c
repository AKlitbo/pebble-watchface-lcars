/**
 * @file romulan.c
 * @brief The Romulan frames as shapes, and the colours each theme paints them in.
 *
 * Every point is in watch pixels on the 200 by 228 Emery screen. A line in the art is a ring
 * between two copies of its outline half its width either side, with its corners mitred the way an
 * SVG stroke's are. The funnel's grid is one shape, squares clipped to the funnel's inner line. Most
 * lines here sit on half pixels, so each lands on one whole row or column.
 *
 * A shape names its first point in the table above it, how many points it has, and the box they
 * sit in, then its colour from the theme's list, where 0 is always black. Every theme shares a layout's shapes and only
 * changes the Romulan colours.
 *
 * Each layout's shapes and colours sit in a file of their own, with its mirrored frame beside it,
 * stardate.c and the rest in this folder, and this one gathers them.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "romulan.h"

const FrameLook *const frame_romulan_looks[ROMULAN_LAYOUT_COUNT] = {
    [ROMULAN_TRANSPORTER] = frame_romulan_transporter_looks,
    [ROMULAN_ENGINEERING] = frame_romulan_engineering_looks,
    [ROMULAN_ENGINEERING_MIRRORED] = frame_romulan_engineering_mirrored_looks,
    [ROMULAN_STARDATE] = frame_romulan_stardate_looks,
    [ROMULAN_STARDATE_MIRRORED] = frame_romulan_stardate_mirrored_looks,
    [ROMULAN_TACTICAL] = frame_romulan_tactical_looks,
    [ROMULAN_TACTICAL_MIRRORED] = frame_romulan_tactical_mirrored_looks,
};
