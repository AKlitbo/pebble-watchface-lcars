/**
 * @file round_klingon.h
 * @brief What the round Klingon frame tables share: the one list of colours for each theme, and how a
 * layout's looks are made from it.
 *
 * Every length is in watch pixels on the 260 by 260 round screen. A mirrored layout is its frame flipped,
 * so each has one set of shapes.
 *
 * Only the computer compiles the tables.
 */
#pragma once

#include "klingon/klingon.h"

/// black, then the nine colours a round Klingon frame names
#define ROUND_KLINGON_COLOUR_COUNT 10

/** @brief Each theme's colours, in theme setting order. */
extern const uint8_t round_klingon_colours[FRAME_THEMES][ROUND_KLINGON_COLOUR_COUNT];

/// one theme's look at a layout's shapes
#define ROUND_KLINGON_LOOK(art, theme) {&(art), round_klingon_colours[theme]}

/// a layout's look in every theme, from the one set of shapes they all share
#define ROUND_KLINGON_LOOKS(art)                                                                       \
    {ROUND_KLINGON_LOOK(art, 0),  ROUND_KLINGON_LOOK(art, 1),  ROUND_KLINGON_LOOK(art, 2),              \
     ROUND_KLINGON_LOOK(art, 3),  ROUND_KLINGON_LOOK(art, 4),  ROUND_KLINGON_LOOK(art, 5),              \
     ROUND_KLINGON_LOOK(art, 6),  ROUND_KLINGON_LOOK(art, 7),  ROUND_KLINGON_LOOK(art, 8),              \
     ROUND_KLINGON_LOOK(art, 9),  ROUND_KLINGON_LOOK(art, 10), ROUND_KLINGON_LOOK(art, 11),             \
     ROUND_KLINGON_LOOK(art, 12), ROUND_KLINGON_LOOK(art, 13), ROUND_KLINGON_LOOK(art, 14)}
