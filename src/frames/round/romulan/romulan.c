/**
 * @file romulan.c
 * @brief The round Romulan frames, which this gathers from the layout files beside it.
 *
 * The frames keep their emery places in the tables, so a mirrored layout has an entry of its own. The watch
 * flips a round one, so that entry is the same frame, but for Engineering's. Its slanted tiles lean the
 * same way on both, so the mirrored frame holds them turned over.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "romulan/romulan.h"

const FrameLook *const frame_romulan_looks[ROMULAN_LAYOUT_COUNT] = {
    [ROMULAN_TRANSPORTER] = frame_romulan_transporter_looks,
    [ROMULAN_ENGINEERING] = frame_romulan_engineering_looks,
    [ROMULAN_ENGINEERING_MIRRORED] = frame_romulan_engineering_mirrored_looks,
    [ROMULAN_STARDATE] = frame_romulan_stardate_looks,
    [ROMULAN_STARDATE_MIRRORED] = frame_romulan_stardate_looks,
    [ROMULAN_TACTICAL] = frame_romulan_tactical_looks,
    [ROMULAN_TACTICAL_MIRRORED] = frame_romulan_tactical_looks,
};
