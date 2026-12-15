/**
 * @file starfleet.c
 * @brief The round Starfleet frames, which this gathers from the layout files beside it.
 *
 * A round frame is a ring, so nearly every shape is a polygon with the curve in its points. The colours
 * are in colours.c, one list a theme.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "starfleet/starfleet.h"

const FrameLook *const frame_starfleet_looks[STARFLEET_LAYOUT_COUNT] = {
    [STARFLEET_STARDATE] = frame_starfleet_stardate_looks,
    [STARFLEET_TACTICAL] = frame_starfleet_tactical_looks,
    [STARFLEET_ENGINEERING] = frame_starfleet_engineering_looks,
    [STARFLEET_TRANSPORTER] = frame_starfleet_transporter_looks,
};
