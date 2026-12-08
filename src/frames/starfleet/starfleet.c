/**
 * @file starfleet.c
 * @brief The Starfleet frames as shapes, and the colours each theme paints them in.
 *
 * Every length is in watch pixels on the 200 by 228 Emery screen. Straight edges land on whole
 * pixels so they stay crisp, and only the curves blend into the black. Each layout keeps one list of
 * shapes for the themes that share its shapes. The Lower Decks, Lower Decks PADD, and Voyager themes
 * reshape the bars and the rail, so they have lists of their own.
 *
 * A shape's last number picks its colour from the theme's list beside it, and 0 is always black.
 * The comment on each line names the part of the frame it draws.
 *
 * Each layout's shapes and colours sit in a file of their own, stardate.c and the rest in this folder,
 * and this one gathers them.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "starfleet.h"

const FrameLook *const frame_starfleet_looks[STARFLEET_LAYOUT_COUNT] = {
    [STARFLEET_STARDATE] = frame_starfleet_stardate_looks,
    [STARFLEET_TACTICAL] = frame_starfleet_tactical_looks,
    [STARFLEET_ENGINEERING] = frame_starfleet_engineering_looks,
    [STARFLEET_TRANSPORTER] = frame_starfleet_transporter_looks,
};
