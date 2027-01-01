/**
 * @file pack.c
 * @brief Packs the frame tables in src/frames into the resource the watch draws its frames from, and
 * writes it to stdout.
 *
 * frame_pack.h has the layout. A set of shapes that several themes share is written once, and so is
 * a colour list that several looks share. npm run gen:frames builds and runs this, and a spec checks
 * the committed resource still matches what it writes.
 *
 * Built with FRAME_ROUND, it packs the round tables in src/frames/round instead. They name the same
 * looks and then Orbit's, so the two resources are read the same way.
 *
 * It draws every look into runs before it writes anything, and stops with an error on one the watch
 * can't draw or whose runs need more blocks than a frame can take.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../src/c/frame/frame_looks.h"
#include "../../src/c/frame/frame_pack.h"
#include "../../src/c/frame/frame_raster.h"
#include "../../src/c/frame/frame_runs.h"

/// how many looks go in
#define PACK_LOOK_COUNT FRAME_LOOK_COUNT

/// as many bytes as the resource can need, well over what the tables come to
#define OUT_MAX (256 * 1024)

/// the size of the screen the looks draw on, in pixels
#ifdef FRAME_ROUND
#define SCREEN_WIDTH 260
#define SCREEN_HEIGHT 260
#else
#define SCREEN_WIDTH 200
#define SCREEN_HEIGHT 228
#endif

static uint8_t s_out[OUT_MAX];
static size_t s_length;

/** @brief Appends bytes to the resource, stopping the tool rather than running past the end. */
static void put(const void *bytes, size_t length)
{
    if (s_length + length > OUT_MAX)
    {
        fprintf(stderr, "the packed tables come to more than %d bytes\n", OUT_MAX);
        exit(1);
    }

    memcpy(s_out + s_length, bytes, length);
    s_length += length;
}

/** @brief Writes a little-endian 16 bit number at a place already in the resource. */
static void set_u16(size_t at, uint32_t value)
{
    if (value > 0xFFFF)
    {
        fprintf(stderr, "%u doesn't fit 16 bits\n", (unsigned)value);
        exit(1);
    }

    s_out[at] = (uint8_t)value;
    s_out[at + 1] = (uint8_t)(value >> 8);
}

/** @brief Writes a little-endian 32 bit number at a place already in the resource. */
static void set_u32(size_t at, uint32_t value)
{
    for (int byte = 0; byte < 4; byte++)
    {
        s_out[at + byte] = (uint8_t)(value >> (8 * byte));
    }
}

/** @brief How many colours a look's list needs, one past the highest any of its shapes names. */
static int colours_needed(const FrameArt *art)
{
    int most = 0;

    for (int index = 0; index < art->count; index++)
    {
        most = art->shapes[index].colour > most ? art->shapes[index].colour : most;
    }

    return most + 1;
}

/** @brief How many points a set of shapes uses, one past the last any of its polygons reaches. */
static int points_needed(const FrameArt *art)
{
    int last = 0;

    for (int index = 0; index < art->count; index++)
    {
        const FrameShape *shape = &art->shapes[index];

        if (shape->kind == FRAME_SHAPE_POLY || shape->kind == FRAME_SHAPE_MESH || shape->kind == FRAME_SHAPE_GRID)
        {
            int end = (shape->radius[0] | (shape->radius[1] << 8)) + shape->corner;

            last = end > last ? end : last;
        }
    }

    return last;
}

/**
 * @brief Draws a look into runs both ways round and stops the tool when it comes out with no colours,
 * or with more runs than FRAME_RUNS_BLOCKS holds, which is how the watch would find it too. A flipped
 * look has the same colours but packs from the other side, so it can take a different number of blocks.
 */
static void check_draws(int number, const FrameLook *look)
{
    for (int flip = 0; flip < 2; flip++)
    {
        FrameRuns *runs = frame_runs_create(SCREEN_WIDTH, SCREEN_HEIGHT);
        FrameTarget target = {.row = frame_runs_add_row, .out = runs, .width = SCREEN_WIDTH, .height = SCREEN_HEIGHT};

        if (!runs)
        {
            fprintf(stderr, "no memory for look %d\n", number);
            exit(1);
        }

        frame_raster_draw(look->art, look->colours, flip, &target);

        if (target.palette_count == 0)
        {
            fprintf(stderr, "look %d, layout %d in theme %d, needs more than %d colours or more polygon edges in a row than the watch lists\n",
                    number, number / FRAME_THEMES, number % FRAME_THEMES, FRAME_COLOURS);
            exit(1);
        }

        if (runs->failed)
        {
            fprintf(stderr, "look %d, layout %d in theme %d, needs more than %d blocks of runs\n", number,
                    number / FRAME_THEMES, number % FRAME_THEMES, FRAME_RUNS_BLOCKS);
            exit(1);
        }

        frame_runs_destroy(runs);
    }
}

int main(void)
{
    static const FrameLook *looks[PACK_LOOK_COUNT];
    static const FrameArt *arts[PACK_LOOK_COUNT];
    static int look_art[PACK_LOOK_COUNT];
    static size_t look_colours[PACK_LOOK_COUNT];
    int art_count = 0;

    for (int layout = 0; layout < STARFLEET_LAYOUT_COUNT; layout++)
    {
        for (int theme = 0; theme < FRAME_THEMES; theme++)
        {
            looks[FRAME_LOOKS_STARFLEET + layout * FRAME_THEMES + theme] = &frame_starfleet_looks[layout][theme];
        }
    }

    for (int layout = 0; layout < KLINGON_LAYOUT_COUNT; layout++)
    {
        for (int theme = 0; theme < FRAME_THEMES; theme++)
        {
            looks[FRAME_LOOKS_KLINGON + layout * FRAME_THEMES + theme] = &frame_klingon_looks[layout][theme];
        }
    }

    for (int layout = 0; layout < ROMULAN_LAYOUT_COUNT; layout++)
    {
        for (int theme = 0; theme < FRAME_THEMES; theme++)
        {
            looks[FRAME_LOOKS_ROMULAN + layout * FRAME_THEMES + theme] = &frame_romulan_looks[layout][theme];
        }
    }

#ifdef FRAME_ROUND
    for (int layout = 0; layout < ORBIT_LAYOUT_COUNT; layout++)
    {
        for (int theme = 0; theme < FRAME_THEMES; theme++)
        {
            looks[FRAME_LOOKS_ORBIT + layout * FRAME_THEMES + theme] = &frame_orbit_looks[layout][theme];
        }
    }
#endif

    for (int look = 0; look < PACK_LOOK_COUNT; look++)
    {
        check_draws(look, looks[look]);
    }

    // each set of shapes once, however many themes share it
    for (int look = 0; look < PACK_LOOK_COUNT; look++)
    {
        int found = -1;

        for (int art = 0; art < art_count; art++)
        {
            found = arts[art] == looks[look]->art ? art : found;
        }

        if (found < 0)
        {
            found = art_count;
            arts[art_count++] = looks[look]->art;
        }

        look_art[look] = found;
    }

    // the header and both indexes go first with gaps, filled in once the sections after them land
    uint8_t zero[FRAME_PACK_ART_BYTES] = {0};

    put(FRAME_PACK_MAGIC, 4);
    put(zero, FRAME_PACK_HEADER_BYTES - 4);

    size_t looks_at = s_length;

    for (int look = 0; look < PACK_LOOK_COUNT; look++)
    {
        put(zero, FRAME_PACK_LOOK_BYTES);
    }

    size_t arts_at = s_length;

    for (int art = 0; art < art_count; art++)
    {
        put(zero, FRAME_PACK_ART_BYTES);
    }

    for (int art = 0; art < art_count; art++)
    {
        size_t entry = arts_at + (size_t)art * FRAME_PACK_ART_BYTES;

        set_u32(entry, (uint32_t)s_length);
        set_u16(entry + 8, arts[art]->count);
        put(arts[art]->shapes, sizeof(FrameShape) * arts[art]->count);
    }

    for (int art = 0; art < art_count; art++)
    {
        size_t entry = arts_at + (size_t)art * FRAME_PACK_ART_BYTES;
        int points = points_needed(arts[art]);

        set_u32(entry + 4, (uint32_t)s_length);
        set_u16(entry + 10, (uint32_t)points);

        if (points > 0)
        {
            put(arts[art]->points, sizeof(FramePoint) * (size_t)points);
        }
    }

    // each colour list once, however many looks share it, with its length in front
    size_t colours_at = s_length;

    for (int look = 0; look < PACK_LOOK_COUNT; look++)
    {
        uint8_t count = (uint8_t)colours_needed(looks[look]->art);
        size_t found = 0;
        bool seen = false;

        for (size_t at = colours_at; at < s_length && !seen; at += 1 + s_out[at])
        {
            if (s_out[at] == count && memcmp(&s_out[at + 1], looks[look]->colours, count) == 0)
            {
                found = at;
                seen = true;
            }
        }

        if (!seen)
        {
            found = s_length;
            put(&count, 1);
            put(looks[look]->colours, count);
        }

        look_colours[look] = found - colours_at;
    }

    set_u16(4, PACK_LOOK_COUNT);
    set_u16(6, (uint32_t)art_count);
    set_u32(8, (uint32_t)colours_at);

    for (int look = 0; look < PACK_LOOK_COUNT; look++)
    {
        size_t entry = looks_at + (size_t)look * FRAME_PACK_LOOK_BYTES;

        set_u16(entry, (uint32_t)look_art[look]);
        set_u16(entry + 2, (uint32_t)look_colours[look]);
    }

    fwrite(s_out, 1, s_length, stdout);
    fprintf(stderr, "%d looks, %d shape sets, %zu bytes\n", PACK_LOOK_COUNT, art_count, s_length);
    return 0;
}
