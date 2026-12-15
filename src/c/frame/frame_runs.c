/**
 * @file frame_runs.c
 * @brief A drawn frame kept as runs of colour, which takes a fraction of what its picture would.
 *
 * A run is one byte, its colour in the high half and its length in the low half. A run past 15 pixels
 * leaves the low half 0 and puts its length in the byte after.
 */
#include "frame_runs.h"

#include <stdlib.h>
#include <string.h>

/// the longest run a run's own byte holds
#define SHORT_RUN 15

/// the longest run the byte after one holds
#define LONG_RUN 255

FrameRuns *frame_runs_create(int16_t width, int16_t height)
{
    FrameRuns *runs = calloc(1, sizeof(FrameRuns) + sizeof(uint16_t) * (size_t)height);

    if (runs)
    {
        runs->width = width;
        runs->height = height;
    }

    return runs;
}

/** @brief Frees the blocks and forgets every row. */
static void empty(FrameRuns *runs)
{
    for (int block = 0; block < runs->block_count; block++)
    {
        free(runs->blocks[block]);
        runs->blocks[block] = NULL;
    }

    runs->block_count = 0;
    runs->used = 0;
    runs->last_length = 0;
    runs->failed = false;
}

void frame_runs_destroy(FrameRuns *runs)
{
    if (runs)
    {
        empty(runs);
        free(runs);
    }
}

/** @brief How long the run starting at a column is, up to what one entry can hold. */
static int run_length(const uint8_t *indexes, int column, int width)
{
    int end = column + 1;

    while (end < width && end - column < LONG_RUN && indexes[end] == indexes[column])
    {
        end++;
    }

    return end - column;
}

/** @brief How many bytes a row packs into. */
static int packed_length(const uint8_t *indexes, int width)
{
    int bytes = 0;

    for (int column = 0; column < width;)
    {
        int length = run_length(indexes, column, width);

        bytes += length > SHORT_RUN ? 2 : 1;
        column += length;
    }

    return bytes;
}

/** @brief Takes another block, or marks the runs as failed when there is none to be had. */
static bool add_block(FrameRuns *runs)
{
    uint8_t *block = runs->block_count < FRAME_RUNS_BLOCKS ? malloc(FRAME_RUNS_BLOCK) : NULL;

    if (!block)
    {
        runs->failed = true;
        return false;
    }

    runs->blocks[runs->block_count++] = block;
    runs->used = 0;
    return true;
}

void frame_runs_add_row(void *out, int row, const uint8_t *indexes)
{
    FrameRuns *runs = out;

    if (row == 0)
    {
        empty(runs);
    }

    if (runs->failed)
    {
        return;
    }

    int bytes = packed_length(indexes, runs->width);

    if (bytes > FRAME_RUNS_BLOCK)
    {
        runs->failed = true;
        return;
    }

    if ((runs->block_count == 0 || runs->used + bytes > FRAME_RUNS_BLOCK) && !add_block(runs))
    {
        return;
    }

    uint8_t *start = runs->blocks[runs->block_count - 1] + runs->used;
    uint8_t *next = start;

    for (int column = 0; column < runs->width;)
    {
        int length = run_length(indexes, column, runs->width);
        uint8_t colour = (uint8_t)(indexes[column] << 4);

        if (length > SHORT_RUN)
        {
            *next++ = colour;
            *next++ = (uint8_t)length;
        }
        else
        {
            *next++ = (uint8_t)(colour | length);
        }

        column += length;
    }

    // a row the same as the last shares its runs. the two only compare inside one block, so a repeat that
    // opens a new block is kept twice, which costs a row's bytes once a block
    if (runs->used >= runs->last_length && runs->last_length == bytes && memcmp(start - bytes, start, (size_t)bytes) == 0)
    {
        runs->rows[row] = runs->rows[row - 1];
        return;
    }

    runs->rows[row] = (uint16_t)((runs->block_count - 1) * FRAME_RUNS_BLOCK + runs->used);
    runs->used = (uint16_t)(runs->used + bytes);
    runs->last_length = (uint16_t)bytes;
}

/** @brief Reads the entry the run points at, and starts it where the last one ended. */
static void read_run(FrameRun *run)
{
    uint8_t entry = *run->next++;
    int length = entry & 0xF;

    if (length == 0)
    {
        length = *run->next++;
    }

    run->left = run->end;
    run->end += length;
    run->argb = run->runs->palette[entry >> 4];
}

FrameRun frame_runs_first(const FrameRuns *runs, int row)
{
    uint16_t at = runs->rows[row];
    FrameRun run = {.next = runs->blocks[at / FRAME_RUNS_BLOCK] + at % FRAME_RUNS_BLOCK, .runs = runs};

    read_run(&run);
    return run;
}

bool frame_runs_next(FrameRun *run)
{
    if (run->end >= run->runs->width)
    {
        return false;
    }

    read_run(run);
    return true;
}

uint8_t frame_runs_colour(const FrameRuns *runs, int x, int y)
{
    if (x < 0 || y < 0 || x >= runs->width || y >= runs->height)
    {
        return 0;
    }

    FrameRun run = frame_runs_first(runs, y);

    while (x >= run.end && frame_runs_next(&run))
    {
    }

    return run.argb;
}
