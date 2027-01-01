/**
 * @file frame.h
 * @brief The frames the watch draws, kept as runs of colour and painted from them.
 */
#pragma once

#include <pebble.h>

#include "frame_runs.h"

/**
 * @brief Draws a frame into runs of colour. When the heap runs short with the clock mesh in, it draws the
 * frame without the mesh instead.
 *
 * @param theme The theme setting value.
 * @param layout The LcarsLayout.
 * @param rail_right Whether the rail runs down the right.
 * @param clock_mesh Whether to draw the mesh or grid behind a Klingon or Romulan clock.
 * @return The runs, which the caller frees with frame_runs_destroy, or NULL when the heap is too short
 * even for the frame without its mesh.
 */
FrameRuns *frame_create(uint8_t theme, uint8_t layout, bool rail_right, bool clock_mesh);

/**
 * @brief Paints a frame over the whole screen.
 *
 * @param ctx The graphics context.
 * @param runs The frame.
 */
void frame_paint(GContext *ctx, const FrameRuns *runs);
