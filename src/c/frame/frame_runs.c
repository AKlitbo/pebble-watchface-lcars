/**
 * @file frame_runs.c
 * @brief A drawn frame kept as runs of colour, which takes a fraction of what its picture would.
 *
 * A run is one byte, its colour in the high half and its length in the low half. A run past 15 pixels
 * leaves the low half 0 and puts its length in the byte after, which is then always 16 or more.
 *
 * That leaves a low half of 0 followed by 1 to 15 free, and it means a repeat. The bytes just before it
 * play again that many times, and how many bytes play sits in the high half, less one. Those bytes are
 * whole runs from the same row with no repeat among them. A mesh row is the same few runs over and over,
 * one set for each cell it crosses, so this keeps a Klingon frame in well under the blocks it would take
 * written out.
 */
#include "frame_runs.h"

#include <stdlib.h>
#include <string.h>

/// the longest run a run's own byte holds
#define SHORT_RUN 15

/// the longest run the byte after one holds
#define LONG_RUN 255

/// the most bytes a repeat plays, which the high half of its first byte holds less one
#define REPEAT_BYTES 16

/// the most times a repeat plays them, kept under the shortest long run so the two can't be confused
#define REPEAT_TIMES SHORT_RUN

/// GColorBlack as a GColor8 argb value
#define BLACK 0xC0

/** @brief The runs packed since a row started or since its last repeat, the newest last. */
typedef struct
{
    uint8_t bytes[REPEAT_BYTES];  ///< how many bytes each run took
    uint8_t pixels[REPEAT_BYTES]; ///< how many pixels each run covers
    int count;                    ///< how many are listed, as only the last REPEAT_BYTES can ever play again
} Tail;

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

void frame_runs_destroy(FrameRuns *runs)
{
    if (!runs)
    {
        return;
    }

    for (int block = 0; block < runs->block_count; block++)
    {
        free(runs->blocks[block]);
    }

    free(runs);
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

/** @brief How many bytes a row packs into written out, with no repeats. */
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

/** @brief How many times the pixels just before a column come round again straight after it, up to what a repeat holds. */
static int repeats(const uint8_t *indexes, int column, int pixels, int width)
{
    int times = 0;

    while (times < REPEAT_TIMES && column + (times + 1) * pixels <= width &&
           memcmp(&indexes[column + times * pixels], &indexes[column - pixels], (size_t)pixels) == 0)
    {
        times++;
    }

    return times;
}

/** @brief Lists a run that was just packed, dropping the oldest once the list is full. */
static void note_run(Tail *tail, int bytes, int pixels)
{
    if (tail->count == REPEAT_BYTES)
    {
        memmove(tail->bytes, tail->bytes + 1, REPEAT_BYTES - 1);
        memmove(tail->pixels, tail->pixels + 1, REPEAT_BYTES - 1);
        tail->count--;
    }

    tail->bytes[tail->count] = (uint8_t)bytes;
    tail->pixels[tail->count] = (uint8_t)pixels;
    tail->count++;
}

/**
 * @brief Packs a row into the space given.
 *
 * With repeats on, before each run it tries the last few runs as a repeat, and takes whichever saves the
 * most bytes. A repeat only plays runs from after the last one, so one never plays another.
 *
 * @return How many bytes it took, or -1 when it doesn't fit.
 */
static int pack_row(uint8_t *out, int room, const uint8_t *indexes, int width, bool repeat)
{
    Tail tail = {.count = 0};
    int bytes = 0;

    for (int column = 0; column < width;)
    {
        int span_bytes = 0;
        int span_pixels = 0;
        int best_saving = 0;
        int best_bytes = 0;
        int best_pixels = 0;
        int best_times = 0;

        for (int back = repeat ? tail.count - 1 : -1; back >= 0; back--)
        {
            span_bytes += tail.bytes[back];
            span_pixels += tail.pixels[back];

            if (span_bytes > REPEAT_BYTES || column + span_pixels > width)
            {
                break;
            }

            int times = repeats(indexes, column, span_pixels, width);

            // the repeat itself takes 2 bytes
            int saving = span_bytes * times - 2;

            if (saving > best_saving)
            {
                best_saving = saving;
                best_bytes = span_bytes;
                best_pixels = span_pixels;
                best_times = times;
            }
        }

        if (best_saving > 0)
        {
            if (bytes + 2 > room)
            {
                return -1;
            }

            out[bytes++] = (uint8_t)((best_bytes - 1) << 4);
            out[bytes++] = (uint8_t)best_times;
            column += best_pixels * best_times;
            tail.count = 0;
            continue;
        }

        int length = run_length(indexes, column, width);
        int size = length > SHORT_RUN ? 2 : 1;
        uint8_t colour = (uint8_t)(indexes[column] << 4);

        if (bytes + size > room)
        {
            return -1;
        }

        if (size == 2)
        {
            out[bytes++] = colour;
            out[bytes++] = (uint8_t)length;
        }
        else
        {
            out[bytes++] = (uint8_t)(colour | length);
        }

        note_run(&tail, size, length);
        column += length;
    }

    return bytes;
}

/**
 * @brief Packs a row with repeats, or written out when that comes out no shorter.
 *
 * A repeat can come out a byte longer than the runs written out, where a copy's first run would have
 * joined the one before it. Keeping the shorter means no row takes more than it would with no repeats,
 * so a frame never takes more blocks than that either.
 *
 * @return How many bytes it took, or -1 when neither fits.
 */
static int pack_shorter(uint8_t *out, int room, const uint8_t *indexes, int width)
{
    int plain = packed_length(indexes, width);
    int bytes = pack_row(out, room, indexes, width, true);

    if (bytes < 0 || bytes >= plain)
    {
        bytes = plain <= room ? pack_row(out, room, indexes, width, false) : -1;
    }

    return bytes;
}

void frame_runs_add_row(void *out, int row, const uint8_t *indexes)
{
    FrameRuns *runs = out;

    if (runs->failed || (runs->block_count == 0 && !add_block(runs)))
    {
        return;
    }

    uint8_t *start = runs->blocks[runs->block_count - 1] + runs->used;
    int bytes = pack_shorter(start, FRAME_RUNS_BLOCK - runs->used, indexes, runs->width);

    if (bytes < 0)
    {
        // a row never crosses into the next block, so one that doesn't fit what is left packs again in a new one
        if (!add_block(runs))
        {
            return;
        }

        start = runs->blocks[runs->block_count - 1];
        bytes = pack_shorter(start, FRAME_RUNS_BLOCK, indexes, runs->width);

        if (bytes < 0)
        {
            runs->failed = true;
            return;
        }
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

/** @brief Runs the row on to its end in black, for an entry add_row never writes. */
static void end_row(FrameRun *run)
{
    run->left = run->end;
    run->end = run->runs->width;
    run->argb = BLACK;
}

/**
 * @brief Reads the entry the run points at, and starts it where the last one ended.
 *
 * A repeat turns the read back to the bytes it plays, and reaching the repeat again either plays them
 * once more or steps past it. Every read stays inside the row's block. An entry add_row never writes,
 * such as a repeat reaching back before its row, ends the row there rather than reading on.
 */
static void read_run(FrameRun *run)
{
    for (;;)
    {
        if (run->repeat && run->next >= run->repeat)
        {
            // a played run that reaches into the repeat's own bytes was never packed that way
            if (run->next > run->repeat)
            {
                end_row(run);
                return;
            }

            if (--run->replays > 0)
            {
                run->next = run->replay;
            }
            else
            {
                run->next = run->repeat + 2;
                run->repeat = NULL;
            }
        }

        if (run->next >= run->limit)
        {
            end_row(run);
            return;
        }

        uint8_t entry = *run->next++;
        int length = entry & 0xF;

        if (length == 0)
        {
            if (run->next >= run->limit)
            {
                end_row(run);
                return;
            }

            length = *run->next++;

            if (length <= SHORT_RUN)
            {
                const uint8_t *repeat = run->next - 2;
                int bytes = (entry >> 4) + 1;

                // add_row never packs a repeat of nothing, one among the bytes another plays, or one that
                // reaches back before its row
                if (length == 0 || run->repeat || repeat - run->start < bytes)
                {
                    end_row(run);
                    return;
                }

                run->repeat = repeat;
                run->replay = repeat - bytes;
                run->replays = (uint8_t)length;
                run->next = run->replay;
                continue;
            }
        }

        run->left = run->end;
        run->end += length;
        run->argb = run->runs->palette[entry >> 4];
        return;
    }
}

FrameRun frame_runs_first(const FrameRuns *runs, int row)
{
    uint16_t at = runs->rows[row];
    const uint8_t *block = runs->blocks[at / FRAME_RUNS_BLOCK];
    const uint8_t *start = block + at % FRAME_RUNS_BLOCK;
    FrameRun run = {.next = start, .start = start, .limit = block + FRAME_RUNS_BLOCK, .runs = runs};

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
