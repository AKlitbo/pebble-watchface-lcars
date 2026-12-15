/**
 * @file klingon.c
 * @brief The round Klingon frames, which this gathers from the layout files beside it.
 *
 * The frames keep their emery places in the tables, so a mirrored layout has an entry of its own. Round
 * ones are exact flips, so that entry is the same frame and the watch turns it over.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "klingon/klingon.h"

const FrameLook *const frame_klingon_looks[KLINGON_LAYOUT_COUNT] = {
    [KLINGON_TRANSPORTER] = frame_klingon_transporter_looks,
    [KLINGON_ENGINEERING] = frame_klingon_engineering_looks,
    [KLINGON_ENGINEERING_MIRRORED] = frame_klingon_engineering_looks,
    [KLINGON_STARDATE] = frame_klingon_stardate_looks,
    [KLINGON_STARDATE_MIRRORED] = frame_klingon_stardate_looks,
    [KLINGON_TACTICAL] = frame_klingon_tactical_looks,
    [KLINGON_TACTICAL_MIRRORED] = frame_klingon_tactical_looks,
};
