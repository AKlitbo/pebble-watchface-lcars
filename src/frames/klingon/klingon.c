/**
 * @file klingon.c
 * @brief The Klingon frames as shapes, and the colours each theme paints them in.
 *
 * Every point is in watch pixels on the 200 by 228 Emery screen. A line in the art is a ring
 * between two copies of its outline half its width either side, with its corners mitred the way an
 * SVG stroke's are. The hexagon's mesh is one shape, a grid of triangles clipped to the hexagon's
 * inner line. A line that sits on a whole pixel coordinate falls across two rows and blends into
 * both, which is what gives the mesh its lighter rows.
 *
 * A shape names its first point in the table above it, how many points it has, and the box they
 * sit in, then its colour from the theme's list, where 0 is always black. Every theme shares a layout's shapes and only
 * changes the seven Klingon colours.
 *
 * Each layout's shapes and colours sit in a file of their own, with its mirrored frame beside it,
 * stardate.c and the rest in this folder, and this one gathers them.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "klingon.h"

const FrameLook *const frame_klingon_looks[KLINGON_LAYOUT_COUNT] = {
    [KLINGON_TRANSPORTER] = frame_klingon_transporter_looks,
    [KLINGON_ENGINEERING] = frame_klingon_engineering_looks,
    [KLINGON_ENGINEERING_MIRRORED] = frame_klingon_engineering_mirrored_looks,
    [KLINGON_STARDATE] = frame_klingon_stardate_looks,
    [KLINGON_STARDATE_MIRRORED] = frame_klingon_stardate_mirrored_looks,
    [KLINGON_TACTICAL] = frame_klingon_tactical_looks,
    [KLINGON_TACTICAL_MIRRORED] = frame_klingon_tactical_mirrored_looks,
};
