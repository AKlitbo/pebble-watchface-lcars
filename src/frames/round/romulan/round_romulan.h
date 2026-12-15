/**
 * @file round_romulan.h
 * @brief What the round Romulan frame tables share: the one list of colours for each theme, and how a
 * layout's looks are made from it.
 *
 * Every length is in watch pixels on the 260 by 260 round screen. A mirrored layout is its frame flipped,
 * so each has one set of shapes, but for Engineering, whose mirrored one has its slanted tiles turned over first.
 *
 * Only the computer compiles the tables.
 */
#pragma once

#include "romulan/romulan.h"

/// black, then the eleven colours a round Romulan frame names
#define ROUND_ROMULAN_COLOUR_COUNT 12

/** @brief Each theme's colours, in theme setting order. */
extern const uint8_t round_romulan_colours[FRAME_THEMES][ROUND_ROMULAN_COLOUR_COUNT];

/// one theme's look at a layout's shapes
#define ROUND_ROMULAN_LOOK(art, theme) {&(art), round_romulan_colours[theme]}

/// a layout's look in every theme, from the one set of shapes they all share
#define ROUND_ROMULAN_LOOKS(art)                                                                       \
    {ROUND_ROMULAN_LOOK(art, 0),  ROUND_ROMULAN_LOOK(art, 1),  ROUND_ROMULAN_LOOK(art, 2),              \
     ROUND_ROMULAN_LOOK(art, 3),  ROUND_ROMULAN_LOOK(art, 4),  ROUND_ROMULAN_LOOK(art, 5),              \
     ROUND_ROMULAN_LOOK(art, 6),  ROUND_ROMULAN_LOOK(art, 7),  ROUND_ROMULAN_LOOK(art, 8),              \
     ROUND_ROMULAN_LOOK(art, 9),  ROUND_ROMULAN_LOOK(art, 10), ROUND_ROMULAN_LOOK(art, 11),             \
     ROUND_ROMULAN_LOOK(art, 12), ROUND_ROMULAN_LOOK(art, 13), ROUND_ROMULAN_LOOK(art, 14)}
