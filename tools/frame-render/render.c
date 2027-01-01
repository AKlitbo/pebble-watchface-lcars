/**
 * @file render.c
 * @brief Draws every C frame on the computer and writes each out as a PPM picture, to look at a
 * design without the emulator.
 *
 * Build it with gcc, frame_raster.c, frame_runs.c, and every table under src/frames, with -Isrc/c/frame and -Isrc/frames,
 * and pass the folder to write the pictures to. Each picture is named the way the frame pages are, such
 * as starfleet-stardate-mirrored-classic.ppm.
 *
 * For the round frames, add -DFRAME_ROUND and the tables under src/frames/round in place of the others.
 */
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../../src/c/frame/frame_raster.h"
#include "../../src/c/frame/frame_runs.h"
#include "../../src/c/frame/frame_looks.h"

#ifdef FRAME_ROUND
#define WIDTH 260
#define HEIGHT 260
#else
#define WIDTH 200
#define HEIGHT 228
#endif

static const char *const THEMES[FRAME_THEMES] = {
    "classic",         "lower-decks",           "lower-decks-padd", "nemesis-blue",    "mono",
    "lower-decks-mono", "lower-decks-padd-mono", "voyager",          "voyager-mono",    "deep-space-nine",
    "defiant",         "borg-replica",          "klingon-replica",  "cardassian-replica", "romulan-replica",
};

static const char *const LAYOUTS[STARFLEET_LAYOUT_COUNT] = {"stardate", "tactical", "engineering", "transporter"};

/// the Klingon and Romulan layouts, in the same order
static const char *const CULTURE_LAYOUTS[KLINGON_LAYOUT_COUNT] = {
    "transporter", "engineering", "engineering-mirrored", "stardate", "stardate-mirrored", "tactical", "tactical-mirrored",
};

/** @brief Whether a Klingon or Romulan layout is its plain one flipped, as the round mirrored ones are. */
static bool flips(int layout)
{
#ifdef FRAME_ROUND
    return layout == KLINGON_ENGINEERING_MIRRORED || layout == KLINGON_STARDATE_MIRRORED || layout == KLINGON_TACTICAL_MIRRORED;
#else
    (void)layout;
    return false;
#endif
}

/** @brief Draws one frame and writes it out. */
static int write_frame(const char *path, const FrameLook *look, bool mirror)
{
    FrameRuns *runs = frame_runs_create(WIDTH, HEIGHT);
    FrameTarget target = {.row = frame_runs_add_row, .out = runs, .width = WIDTH, .height = HEIGHT};

    clock_t started = clock();

    frame_raster_draw(look->art, look->colours, mirror, &target);

    if (target.palette_count == 0 || runs->failed)
    {
        fprintf(stderr, "%s: the watch can't draw this one\n", path);
        frame_runs_destroy(runs);
        return 1;
    }

    memcpy(runs->palette, target.palette, sizeof(runs->palette));

    double took_ms = 1000.0 * (double)(clock() - started) / CLOCKS_PER_SEC;

    FILE *file = fopen(path, "wb");

    if (!file)
    {
        perror(path);
        return 1;
    }

    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int row = 0; row < HEIGHT; row++)
    {
        for (int column = 0; column < WIDTH; column++)
        {
            uint8_t argb = frame_runs_colour(runs, column, row);
            uint8_t rgb[3] = {(uint8_t)(((argb >> 4) & 3) * 85), (uint8_t)(((argb >> 2) & 3) * 85),
                              (uint8_t)((argb & 3) * 85)};

            fwrite(rgb, 1, 3, file);
        }
    }

    fclose(file);
    printf("%s: %d shapes, %d colours, %.2f ms here, %d blocks, %d failed\n", path, look->art->count, target.palette_count, took_ms, runs->block_count, runs->failed);
    frame_runs_destroy(runs);
    return 0;
}

int main(int argc, char **argv)
{
    const char *out = argc > 1 ? argv[1] : ".";
    char path[512];
    int failed = 0;

    for (int layout = 0; layout < STARFLEET_LAYOUT_COUNT; layout++)
    {
        for (int theme = 0; theme < FRAME_THEMES; theme++)
        {
            const FrameLook *look = &frame_starfleet_looks[layout][theme];

            snprintf(path, sizeof(path), "%s/starfleet-%s-%s.ppm", out, LAYOUTS[layout], THEMES[theme]);
            failed |= write_frame(path, look, false);

            // Transporter has a rail down each side, so it has no mirrored layout
            if (layout != STARFLEET_TRANSPORTER)
            {
                snprintf(path, sizeof(path), "%s/starfleet-%s-mirrored-%s.ppm", out, LAYOUTS[layout], THEMES[theme]);
                failed |= write_frame(path, look, true);
            }
        }
    }

    for (int layout = 0; layout < KLINGON_LAYOUT_COUNT; layout++)
    {
        for (int theme = 0; theme < FRAME_THEMES; theme++)
        {
            // each culture's layouts draw its own look where the others draw its replica
            const char *klingon = theme == 12 ? "klingon" : THEMES[theme];

            snprintf(path, sizeof(path), "%s/klingon-%s-%s.ppm", out, CULTURE_LAYOUTS[layout], klingon);
            failed |= write_frame(path, &frame_klingon_looks[layout][theme], flips(layout));
            const char *romulan = theme == 14 ? "romulan" : THEMES[theme];

            snprintf(path, sizeof(path), "%s/romulan-%s-%s.ppm", out, CULTURE_LAYOUTS[layout], romulan);
            failed |= write_frame(path, &frame_romulan_looks[layout][theme], flips(layout));
        }
    }

#ifdef FRAME_ROUND
    static const char *const ORBITS[ORBIT_LAYOUT_COUNT] = {"starfleet", "klingon", "romulan"};

    for (int layout = 0; layout < ORBIT_LAYOUT_COUNT; layout++)
    {
        for (int theme = 0; theme < FRAME_THEMES; theme++)
        {
            snprintf(path, sizeof(path), "%s/%s-orbit-%s.ppm", out, ORBITS[layout], THEMES[theme]);
            failed |= write_frame(path, &frame_orbit_looks[layout][theme], false);
        }
    }
#endif

    return failed;
}
