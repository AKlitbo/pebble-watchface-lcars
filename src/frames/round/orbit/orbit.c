/**
 * @file orbit.c
 * @brief The Orbit frames, which this gathers from the files beside it. Orbit has no mirrored frame, since its
 * rings run all the way round.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "orbit.h"

const FrameLook *const frame_orbit_looks[ORBIT_LAYOUT_COUNT] = {
    [ORBIT_STARFLEET] = frame_orbit_starfleet_looks,
    [ORBIT_KLINGON] = frame_orbit_klingon_looks,
    [ORBIT_ROMULAN] = frame_orbit_romulan_looks,
};
