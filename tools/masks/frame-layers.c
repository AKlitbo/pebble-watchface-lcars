/**
 * @file frame-layers.c
 * @brief Draws every frame in every theme on the computer, with the watch's own frame drawing, and prints
 * each one for tools/masks/frame-layers.ts to join into the frame layers the masks paint over.
 *
 * Build it the way tools/frame-render builds its tools, with -DFRAME_ROUND and the round tables for the round
 * watch. For each frame it prints a line naming it, then for each theme a line with the theme and the art the
 * theme draws, then the width times the height pixels as 6 bit colours, one byte each. A Klingon or Romulan
 * frame comes a second time without the mesh behind its clock, named with `-no-mesh`, since the wearer can
 * turn that mesh off.
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../src/c/frame/frame_draw.h"
#include "../../src/c/frame/frame_looks.h"
#include "../../src/c/frame/frame_runs.h"

#ifdef FRAME_ROUND
#define WIDTH 260
#define HEIGHT 260
#else
#define WIDTH 200
#define HEIGHT 228
#endif

static const char *const LAYOUTS[STARFLEET_LAYOUT_COUNT] = {"stardate", "tactical", "engineering", "transporter"};

/// the Klingon and Romulan layouts in the order of KlingonLayout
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

/**
 * @brief Draws one look and prints its pixels. The look's shapes are copied first, since leaving the mesh out
 * takes it out of the shapes in place.
 *
 * @return 0, or 1 when the watch could not draw it.
 */
static int print_look(const FrameLook *look, bool mirror, bool mesh)
{
    FrameShape *shapes = malloc(sizeof(FrameShape) * look->art->count);

    memcpy(shapes, look->art->shapes, sizeof(FrameShape) * look->art->count);

    FrameArt art = {.shapes = shapes, .points = look->art->points, .count = look->art->count};
    FrameRuns *runs = frame_draw(&art, look->colours, mirror, WIDTH, HEIGHT, mesh);

    free(shapes);

    if (!runs)
    {
        return 1;
    }

    static uint8_t pixels[WIDTH * HEIGHT];

    for (int row = 0; row < HEIGHT; row++)
    {
        for (int column = 0; column < WIDTH; column++)
        {
            pixels[row * WIDTH + column] = frame_runs_colour(runs, column, row) & 0x3f;
        }
    }

    frame_runs_destroy(runs);
    fwrite(pixels, 1, sizeof(pixels), stdout);
    return 0;
}

/**
 * @brief Prints one frame in every theme. A theme's art is named by the first theme that draws the same
 * shapes, so themes that share an art share its number.
 *
 * @return 0, or 1 when any look could not be drawn.
 */
static int print_frame(const char *name, const FrameLook *looks, bool mirror, bool mesh)
{
    int failed = 0;

    printf("frame %s %d %d\n", name, WIDTH, HEIGHT);

    for (int theme = 0; theme < FRAME_THEMES; theme++)
    {
        int art = theme;

        for (int earlier = 0; earlier < theme; earlier++)
        {
            if (looks[earlier].art == looks[theme].art)
            {
                art = earlier;
                break;
            }
        }

        printf("theme %d %d\n", theme, art);
        fflush(stdout);
        failed |= print_look(&looks[theme], mirror, mesh);
        fflush(stdout);
    }

    return failed;
}

/** @brief Prints a Klingon or Romulan frame with its mesh and then without it. */
static int print_culture_frame(const char *culture, int layout, const FrameLook *looks)
{
    char name[96];
    int failed = 0;

    snprintf(name, sizeof(name), "%s-%s", culture, CULTURE_LAYOUTS[layout]);
    failed |= print_frame(name, looks, flips(layout), true);
    snprintf(name, sizeof(name), "%s-%s-no-mesh", culture, CULTURE_LAYOUTS[layout]);
    failed |= print_frame(name, looks, flips(layout), false);
    return failed;
}

int main(void)
{
    char name[96];
    int failed = 0;

    for (int layout = 0; layout < STARFLEET_LAYOUT_COUNT; layout++)
    {
        snprintf(name, sizeof(name), "starfleet-%s", LAYOUTS[layout]);
        failed |= print_frame(name, frame_starfleet_looks[layout], false, true);

        // Transporter has a rail down each side, so it has no mirrored layout
        if (layout != STARFLEET_TRANSPORTER)
        {
            snprintf(name, sizeof(name), "starfleet-%s-mirrored", LAYOUTS[layout]);
            failed |= print_frame(name, frame_starfleet_looks[layout], true, true);
        }
    }

    for (int layout = 0; layout < KLINGON_LAYOUT_COUNT; layout++)
    {
        failed |= print_culture_frame("klingon", layout, frame_klingon_looks[layout]);
        failed |= print_culture_frame("romulan", layout, frame_romulan_looks[layout]);
    }

#ifdef FRAME_ROUND
    failed |= print_frame("starfleet-orbit", frame_orbit_looks[ORBIT_STARFLEET], false, true);
    failed |= print_frame("klingon-orbit", frame_orbit_looks[ORBIT_KLINGON], false, true);
    failed |= print_frame("klingon-orbit-no-mesh", frame_orbit_looks[ORBIT_KLINGON], false, false);
    failed |= print_frame("romulan-orbit", frame_orbit_looks[ORBIT_ROMULAN], false, true);
    failed |= print_frame("romulan-orbit-no-mesh", frame_orbit_looks[ORBIT_ROMULAN], false, false);
#endif

    if (failed)
    {
        fprintf(stderr, "the watch could not draw a frame\n");
    }

    return failed;
}
