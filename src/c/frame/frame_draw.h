/**
 * @file frame_draw.h
 * @brief Draws one look into runs, and when the heap runs short, draws it again without the mesh behind
 * the clock.
 *
 * Everything here is plain C with no Pebble calls, so a host spec can run it with a heap made to run out.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "frame_raster.h"
#include "frame_runs.h"

/**
 * @brief Takes the mesh or grid behind the clock out of a frame, along with the stars on it. The smaller
 * meshes in the corners stay, since nothing else fills those.
 *
 * @param shapes The frame's shapes, which close up over the ones taken out.
 * @param count How many there are.
 * @return How many are left.
 */
uint8_t frame_drop_clock_mesh(FrameShape *shapes, uint8_t count);

/**
 * @brief Draws a look into runs of colour.
 *
 * The mesh behind a Klingon or Romulan clock takes over half of the frame's runs. When the heap runs
 * short with it in, the runs drawn so far are freed and the look draws once more without it, so the
 * wearer gets the frame without its mesh rather than black under the panels.
 *
 * @param art The look's shapes. Its shapes have to be writable, since leaving the mesh out takes it out of
 * them in place and lowers the count.
 * @param colours The colour for each index a shape names, as GColor8 argb values.
 * @param mirror Whether to flip the frame left to right.
 * @param width In pixels.
 * @param height In pixels.
 * @param clock_mesh Whether to draw the mesh behind the clock at all.
 * @return The runs, which the caller frees with frame_runs_destroy, or NULL when even the frame without
 * its mesh doesn't fit.
 */
FrameRuns *frame_draw(FrameArt *art, const uint8_t *colours, bool mirror, int16_t width, int16_t height, bool clock_mesh);
