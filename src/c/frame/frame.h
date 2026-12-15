/**
 * @file frame.h
 * @brief The frames the watch draws, kept as runs of colour and painted from them.
 */
#pragma once

#include <pebble.h>

#include "frame_runs.h"

/**
 * @brief Draws a frame into runs of colour.
 *
 * @param theme The theme setting value.
 * @param layout The LcarsLayout.
 * @param rail_right Whether the rail runs down the right.
 * @return The runs, which the caller frees with frame_runs_destroy, or NULL when the heap is too short.
 */
FrameRuns *frame_create(uint8_t theme, uint8_t layout, bool rail_right);

/**
 * @brief Paints a frame over the whole screen.
 *
 * @param ctx The graphics context.
 * @param runs The frame.
 */
void frame_paint(GContext *ctx, const FrameRuns *runs);
