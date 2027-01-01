/**
 * @file frame_draw.c
 * @brief Draws one look into runs, and when the heap runs short, draws it again without the mesh behind
 * the clock.
 */
#include "frame_draw.h"

#include <string.h>

#include "frame_looks.h"

/// how wide a mesh has to be to be the one behind the clock, in a shape's units. a corner's is under 40 pixels
#define CLOCK_MESH_W FRAME_SUBPX(64)

/// the most a star measures, a single pixel with a little over for a round frame's
#define STAR_W FRAME_SUBPX(1.5)

uint8_t frame_drop_clock_mesh(FrameShape *shapes, uint8_t count)
{
    FrameShape mesh = {0};
    uint8_t kept = 0;

    for (uint8_t index = 0; index < count; index++)
    {
        FrameShape shape = shapes[index];
        bool behind_clock = (shape.kind == FRAME_SHAPE_MESH || shape.kind == FRAME_SHAPE_GRID) && shape.w >= CLOCK_MESH_W;

        if (behind_clock)
        {
            mesh = shape;
            continue;
        }

        // a star is a single pixel, and every frame lists them after the mesh they sit on
        bool star = shape.w <= STAR_W && shape.h <= STAR_W && shape.x >= mesh.x && shape.x < mesh.x + mesh.w &&
                    shape.y >= mesh.y && shape.y < mesh.y + mesh.h;

        if (!star)
        {
            shapes[kept++] = shape;
        }
    }

    return kept;
}

/** @brief Draws the shapes once, and hands back the runs only when every row and the colours came out. */
static FrameRuns *draw_once(const FrameArt *art, const uint8_t *colours, bool mirror, int16_t width, int16_t height)
{
    FrameRuns *runs = frame_runs_create(width, height);

    if (!runs)
    {
        return NULL;
    }

    FrameTarget target = {.row = frame_runs_add_row, .out = runs, .width = width, .height = height};

    frame_raster_draw(art, colours, mirror, &target);

    if (target.palette_count == 0 || runs->failed)
    {
        frame_runs_destroy(runs);
        return NULL;
    }

    memcpy(runs->palette, target.palette, sizeof(runs->palette));
    return runs;
}

FrameRuns *frame_draw(FrameArt *art, const uint8_t *colours, bool mirror, int16_t width, int16_t height, bool clock_mesh)
{
    // the art's shapes are the caller's to change, as the doc says, so they can close up over the mesh
    FrameShape *shapes = (FrameShape *)art->shapes;

    if (!clock_mesh)
    {
        art->count = frame_drop_clock_mesh(shapes, art->count);
        return draw_once(art, colours, mirror, width, height);
    }

    FrameRuns *runs = draw_once(art, colours, mirror, width, height);

    if (runs)
    {
        return runs;
    }

    // the failed draw's runs are already freed, so the second one has the same heap the first had
    uint8_t kept = frame_drop_clock_mesh(shapes, art->count);

    if (kept == art->count)
    {
        return NULL;
    }

    art->count = kept;
    return draw_once(art, colours, mirror, width, height);
}
