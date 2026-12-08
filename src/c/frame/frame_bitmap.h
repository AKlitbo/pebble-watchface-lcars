/**
 * @file frame_bitmap.h
 * @brief The frames the watch draws, as bitmaps ready for the frame layer.
 */
#pragma once

#include <pebble.h>

/**
 * @brief Draws a frame into a new bitmap.
 *
 * @param theme The theme setting value.
 * @param layout The LcarsLayout.
 * @param rail_right Whether the rail runs down the right.
 * @return The bitmap, which the caller destroys, or NULL when the heap is too short to hold one.
 */
GBitmap *frame_bitmap_create(uint8_t theme, uint8_t layout, bool rail_right);
