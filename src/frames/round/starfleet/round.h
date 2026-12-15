/**
 * @file round.h
 * @brief What the round Starfleet frame tables share: the one list of colours for each theme, and how a
 * layout's looks are made from it.
 *
 * Every length is in watch pixels on the 260 by 260 round screen. The shapes run a little past its edge,
 * so the screen cuts the rim and no curve is drawn along it.
 *
 * Only the computer compiles the tables.
 */
#pragma once

#include "starfleet/starfleet.h"

/// black, then the thirteen colours a round Starfleet frame names
#define ROUND_COLOUR_COUNT 14

/** @brief Each theme's colours, in theme setting order. */
extern const uint8_t round_starfleet_colours[FRAME_THEMES][ROUND_COLOUR_COUNT];

/// one theme's look at a layout's shapes
#define ROUND_LOOK(art, theme) {&(art), round_starfleet_colours[theme]}

/// a layout's look in every theme, from the one set of shapes they all share
#define ROUND_LOOKS(art)                                                                               \
    {ROUND_LOOK(art, 0),  ROUND_LOOK(art, 1),  ROUND_LOOK(art, 2),  ROUND_LOOK(art, 3),                \
     ROUND_LOOK(art, 4),  ROUND_LOOK(art, 5),  ROUND_LOOK(art, 6),  ROUND_LOOK(art, 7),                \
     ROUND_LOOK(art, 8),  ROUND_LOOK(art, 9),  ROUND_LOOK(art, 10), ROUND_LOOK(art, 11),               \
     ROUND_LOOK(art, 12), ROUND_LOOK(art, 13), ROUND_LOOK(art, 14)}
