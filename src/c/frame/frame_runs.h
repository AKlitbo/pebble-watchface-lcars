/**
 * @file frame_runs.h
 * @brief A drawn frame kept as runs of colour, which takes a fraction of what its picture would.
 *
 * Most of a frame is black, and the rest is bars of one colour, so a row is kept as a list of runs,
 * each a colour and how many pixels it goes on for. The runs sit in small blocks taken one at a time as
 * the frame draws, so a frame never needs one large free space, only enough small ones.
 *
 * Everything here is plain C with no Pebble calls, so the host tool checks it against the picture.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

/// the bytes in a block of runs. a row never crosses from one into the next
#define FRAME_RUNS_BLOCK 512

#ifndef FRAME_RUNS_BLOCKS
/// how many blocks a frame can take. the busiest emery frame needs 12, and a host tool builds with fewer to
/// check the packer turns a frame away
#define FRAME_RUNS_BLOCKS 64
#endif

/** @brief A frame's runs, row by row. */
typedef struct
{
    int16_t width;                      ///< in pixels
    int16_t height;                     ///< in pixels
    uint8_t palette[16];                ///< the colours, as GColor8 argb values
    uint8_t *blocks[FRAME_RUNS_BLOCKS]; ///< the runs
    uint8_t block_count;                ///< how many blocks are taken
    uint16_t used;                      ///< how many bytes of the last block are filled
    uint16_t last_length;               ///< how many bytes the last row packed into
    bool failed;                        ///< whether the heap ran short partway
    uint16_t rows[];                    ///< where each row starts, its block times FRAME_RUNS_BLOCK plus its place in it
} FrameRuns;

/** @brief Steps along a row, a run at a time. */
typedef struct
{
    const uint8_t *next;   ///< the entry after this run's
    const uint8_t *start;  ///< where the row's entries start, the furthest back a repeat can reach
    const uint8_t *limit;  ///< the end of the row's block, which no read goes past
    const uint8_t *replay; ///< the first of the entries a repeat plays again
    const uint8_t *repeat; ///< the repeat being played, or NULL
    uint8_t replays;       ///< how many more times it plays them
    uint8_t argb;          ///< the run's colour as a GColor8 argb value
    int left;              ///< the first column of the run
    int end;               ///< one past its last
    const FrameRuns *runs;
} FrameRun;

/**
 * @brief Makes an empty one for a frame of this size.
 *
 * @param width In pixels, at most 270.
 * @param height In pixels.
 * @return The runs, which the caller frees with frame_runs_destroy, or NULL when the heap is too short.
 */
FrameRuns *frame_runs_create(int16_t width, int16_t height);

/**
 * @brief Frees the runs and their blocks.
 *
 * @param runs The runs, or NULL.
 */
void frame_runs_destroy(FrameRuns *runs);

/**
 * @brief Packs one row. Rows go in once each, from the top.
 *
 * A row the same as the one above it shares its runs, and a stretch that comes round again, like the
 * cells of a mesh, is kept once with a count. It has the shape of the rasterizer's row callback.
 *
 * @param runs The FrameRuns.
 * @param row The row.
 * @param indexes The palette index of each pixel.
 */
void frame_runs_add_row(void *runs, int row, const uint8_t *indexes);

/**
 * @brief The first run of a row.
 *
 * @param runs The runs.
 * @param row The row, which has to be on the frame.
 * @return The run.
 */
FrameRun frame_runs_first(const FrameRuns *runs, int row);

/**
 * @brief Moves on to the next run of the row.
 *
 * @param run The run to move.
 * @return False when the row has no more.
 */
bool frame_runs_next(FrameRun *run);

/**
 * @brief The colour of one pixel.
 *
 * @param runs The runs.
 * @param x The column.
 * @param y The row.
 * @return The colour as a GColor8 argb value, or 0 for a spot off the frame.
 */
uint8_t frame_runs_colour(const FrameRuns *runs, int x, int y);
