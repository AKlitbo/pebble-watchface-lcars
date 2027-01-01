/**
 * @file block_dim.h
 * @brief Which pixels a dark Klingon or Romulan lamp dims: its block as the frame draws it, and the soft edge
 * round it.
 *
 * Plain C with no Pebble calls, so a host spec checks it.
 *
 * @ingroup watchface-lcars
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

/// GColorBlack as a GColor8 argb byte, which the frame leaves wherever it draws nothing
#define BLOCK_DIM_BLACK 0xC0

/** @brief The frame's colour at one pixel and at the four pixels beside it, as GColor8 argb bytes. */
typedef struct
{
    uint8_t here;  ///< the pixel itself
    uint8_t left;  ///< the pixel to its left
    uint8_t right; ///< the pixel to its right
    uint8_t over;  ///< the pixel above
    uint8_t under; ///< the pixel below
} BlockAround;

/**
 * @brief Whether dimming a block repaints one pixel in the block's dark colour.
 *
 * The block is what the frame draws in the lit colour, and its edge is a frame pixel of any other colour but
 * black that touches it. Both are read off the frame, not the screen, so a panel's mark or anything else
 * drawn the same colour as the block beside it is never taken for part of it. A pixel where the screen no
 * longer shows the frame has something drawn over it, so it stays too.
 *
 * @param screen What the screen shows there now.
 * @param frame The frame's colours there and beside it.
 * @param lit The block's lit colour.
 * @return True when the pixel dims.
 */
bool block_dim_takes(uint8_t screen, BlockAround frame, uint8_t lit);

/** @} */
