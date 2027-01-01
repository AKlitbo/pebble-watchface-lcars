/**
 * @file frame.c
 * @brief The frames the watch draws, kept as runs of colour and painted from them.
 *
 * Every frame's shapes sit in the packed tables resource rather than in the app, so only the one look
 * being drawn takes any heap, and only while it draws.
 */
#include "frame.h"

#include <string.h>

#include "draw_log.h"
#include "frame_looks.h"
#include "frame_pack.h"
#include "frame_raster.h"
#include "settings_schema.h"
#include "theme/theme.h"

_Static_assert(LCARS_THEME_COUNT == FRAME_THEMES, "a new theme needs a look in each table in src/frames");

#if FRAME_LOG_ON
/** @brief The clock in milliseconds, to time a draw. */
static int32_t now_ms(void)
{
    time_t seconds;
    uint16_t millis = time_ms(&seconds, NULL);

    return (int32_t)(seconds % 100000) * 1000 + millis;
}
#endif

/// how wide a mesh has to be to be the one behind the clock, in a shape's units. a corner's is under 40 pixels
#define CLOCK_MESH_W FRAME_SUBPX(64)

/// the most a star measures, a single pixel with a little over for a round frame's
#define STAR_W FRAME_SUBPX(1.5)

/// where each family's frames start, counted in frames rather than in looks
#define KLINGON_FRAMES (FRAME_LOOKS_KLINGON / FRAME_THEMES)
#define ROMULAN_FRAMES (FRAME_LOOKS_ROMULAN / FRAME_THEMES)
#define ORBIT_FRAMES (FRAME_LOOKS_ORBIT / FRAME_THEMES)

// each layout's frame, by its place among the packed frames. a Klingon or Romulan layout's mirrored frame
// is the one after its plain one
static const uint8_t s_frames[LCARS_LAYOUT_COUNT] = {
    [LCARS_LAYOUT_STARDATE] = STARFLEET_STARDATE,
    [LCARS_LAYOUT_TACTICAL] = STARFLEET_TACTICAL,
    [LCARS_LAYOUT_ENGINEERING] = STARFLEET_ENGINEERING,
    [LCARS_LAYOUT_TRANSPORTER] = STARFLEET_TRANSPORTER,
    [LCARS_LAYOUT_KLINGON_TRANSPORTER] = KLINGON_FRAMES + KLINGON_TRANSPORTER,
    [LCARS_LAYOUT_KLINGON_ENGINEERING] = KLINGON_FRAMES + KLINGON_ENGINEERING,
    [LCARS_LAYOUT_KLINGON_STARDATE] = KLINGON_FRAMES + KLINGON_STARDATE,
    [LCARS_LAYOUT_KLINGON_TACTICAL] = KLINGON_FRAMES + KLINGON_TACTICAL,
    [LCARS_LAYOUT_ROMULAN_TRANSPORTER] = ROMULAN_FRAMES + ROMULAN_TRANSPORTER,
    [LCARS_LAYOUT_ROMULAN_ENGINEERING] = ROMULAN_FRAMES + ROMULAN_ENGINEERING,
    [LCARS_LAYOUT_ROMULAN_STARDATE] = ROMULAN_FRAMES + ROMULAN_STARDATE,
    [LCARS_LAYOUT_ROMULAN_TACTICAL] = ROMULAN_FRAMES + ROMULAN_TACTICAL,
#ifdef PBL_ROUND
    [LCARS_LAYOUT_ORBIT] = ORBIT_FRAMES + ORBIT_STARFLEET,
    [LCARS_LAYOUT_KLINGON_ORBIT] = ORBIT_FRAMES + ORBIT_KLINGON,
    [LCARS_LAYOUT_ROMULAN_ORBIT] = ORBIT_FRAMES + ORBIT_ROMULAN,
#endif
};

_Static_assert(KLINGON_ENGINEERING_MIRRORED == KLINGON_ENGINEERING + 1 &&
                   KLINGON_STARDATE_MIRRORED == KLINGON_STARDATE + 1 &&
                   KLINGON_TACTICAL_MIRRORED == KLINGON_TACTICAL + 1,
               "a mirrored Klingon frame has to follow its plain one");
_Static_assert(ROMULAN_ENGINEERING_MIRRORED == ROMULAN_ENGINEERING + 1 &&
                   ROMULAN_STARDATE_MIRRORED == ROMULAN_STARDATE + 1 &&
                   ROMULAN_TACTICAL_MIRRORED == ROMULAN_TACTICAL + 1,
               "a mirrored Romulan frame has to follow its plain one");

/**
 * @brief Where a layout and theme's look sits in the packed tables, and whether to flip it.
 *
 * @param theme The theme setting value, which the settings keep below FRAME_THEMES.
 * @param layout The LcarsLayout. One past the last reads as Stardate, as everywhere else.
 * @param rail_right Whether the rail runs down the right. A Starfleet frame flips for it, and a Klingon
 * or Romulan one has a mirrored frame of its own, which on a round watch is the plain one flipped. The
 * Transporters and Orbit have no mirrored frame, so lcars_rail_right never says so for them.
 * @param mirror_out Where whether to flip it goes.
 * @return The look's number in the packed tables.
 */
static int look_for(uint8_t theme, uint8_t layout, bool rail_right, bool *mirror_out)
{
    int frame = s_frames[layout < LCARS_LAYOUT_COUNT ? layout : LCARS_LAYOUT_STARDATE];
    bool starfleet = frame < STARFLEET_LAYOUT_COUNT;

    *mirror_out = rail_right && (starfleet || PBL_IF_ROUND_ELSE(true, false));

    if (rail_right && !starfleet)
    {
        frame++;
    }

    return frame * FRAME_THEMES + theme;
}

/** @brief Reads part of the packed tables, and whether all of it arrived. */
static bool read_tables(ResHandle tables, uint32_t at, void *out, size_t length)
{
    return resource_load_byte_range(tables, at, out, length) == length;
}

/**
 * @brief Loads one look's shapes, points, and colours from the packed tables into one block.
 *
 * @param look The look's number in the packed tables.
 * @param art_out Filled in with the shapes and points, which point into the block.
 * @param colours_out Where the look's colours start in the block.
 * @return The block, which the caller frees, or NULL when the tables don't hold the look or the heap
 * is too short.
 */
static uint8_t *load_look(int look, FrameArt *art_out, const uint8_t **colours_out)
{
    ResHandle tables = resource_get_handle(RESOURCE_ID_FRAME_TABLES);
    uint8_t header[FRAME_PACK_HEADER_BYTES];

    if (!read_tables(tables, 0, header, sizeof(header)) || memcmp(header, FRAME_PACK_MAGIC, 4) != 0)
    {
        return NULL;
    }

    uint16_t look_count = frame_pack_u16(&header[4]);
    uint16_t art_count = frame_pack_u16(&header[6]);
    uint32_t colours_at = frame_pack_u32(&header[8]);
    uint8_t entry[FRAME_PACK_LOOK_BYTES];

    if (look >= look_count || !read_tables(tables, FRAME_PACK_HEADER_BYTES + look * FRAME_PACK_LOOK_BYTES, entry, sizeof(entry)))
    {
        return NULL;
    }

    uint16_t art = frame_pack_u16(&entry[0]);
    uint32_t colour_list = colours_at + frame_pack_u16(&entry[2]);
    uint8_t art_entry[FRAME_PACK_ART_BYTES];
    uint32_t arts_at = FRAME_PACK_HEADER_BYTES + look_count * FRAME_PACK_LOOK_BYTES;
    uint8_t colour_count;

    if (art >= art_count || !read_tables(tables, arts_at + art * FRAME_PACK_ART_BYTES, art_entry, sizeof(art_entry)) ||
        !read_tables(tables, colour_list, &colour_count, 1))
    {
        return NULL;
    }

    uint16_t shape_count = frame_pack_u16(&art_entry[8]);
    uint16_t point_count = frame_pack_u16(&art_entry[10]);
    size_t shape_bytes = sizeof(FrameShape) * shape_count;
    size_t point_bytes = sizeof(FramePoint) * point_count;
    uint8_t *block = malloc(shape_bytes + point_bytes + colour_count);

    if (!block)
    {
        return NULL;
    }

    if (!read_tables(tables, frame_pack_u32(&art_entry[0]), block, shape_bytes) ||
        !read_tables(tables, frame_pack_u32(&art_entry[4]), block + shape_bytes, point_bytes) ||
        !read_tables(tables, colour_list + 1, block + shape_bytes + point_bytes, colour_count))
    {
        free(block);
        return NULL;
    }

    *art_out = (FrameArt){
        .shapes = (const FrameShape *)block,
        .points = (const FramePoint *)(block + shape_bytes),
        .count = (uint8_t)shape_count,
    };
    *colours_out = block + shape_bytes + point_bytes;

    return block;
}

/**
 * @brief Takes the mesh or grid behind the clock out of a frame, along with the stars on it. The smaller
 * meshes in the corners stay, since nothing else fills those.
 *
 * @param shapes The frame's shapes, which close up over the ones taken out.
 * @param count How many there are.
 * @return How many are left.
 */
static uint8_t drop_clock_mesh(FrameShape *shapes, uint8_t count)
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

FrameRuns *frame_create(uint8_t theme, uint8_t layout, bool rail_right, bool clock_mesh)
{
    bool mirror;
    int look = look_for(theme, layout, rail_right, &mirror);
    FrameArt art;
    const uint8_t *colours;
    FrameRuns *runs = frame_runs_create(PBL_DISPLAY_WIDTH, PBL_DISPLAY_HEIGHT);
    uint8_t *block = runs ? load_look(look, &art, &colours) : NULL;

    if (!block)
    {
        frame_runs_destroy(runs);
        FRAME_LOG("frames: look %d not loaded, heap %d", look, (int)heap_bytes_free());
        return NULL;
    }

    if (!clock_mesh)
    {
        // the block is ours until it is freed below, so its shapes can move
        art.count = drop_clock_mesh((FrameShape *)block, art.count);
    }

    FrameTarget target = {
        .row = frame_runs_add_row,
        .out = runs,
        .width = PBL_DISPLAY_WIDTH,
        .height = PBL_DISPLAY_HEIGHT,
    };

#if FRAME_LOG_ON
    int32_t started = now_ms();
#endif

    frame_raster_draw(&art, colours, mirror, &target);
    free(block);

    FRAME_LOG("frames: drew look %d in %d ms, %d colours, %d blocks", look, (int)(now_ms() - started),
              (int)target.palette_count, (int)runs->block_count);

    if (target.palette_count == 0 || runs->failed)
    {
        frame_runs_destroy(runs);
        return NULL;
    }

    memcpy(runs->palette, target.palette, sizeof(runs->palette));
    return runs;
}

void frame_paint(GContext *ctx, const FrameRuns *runs)
{
    GBitmap *screen = graphics_capture_frame_buffer(ctx);

    if (!screen)
    {
        return;
    }

    for (int row = 0; row < runs->height; row++)
    {
        // a round screen only has the middle of its first and last rows
        GBitmapDataRowInfo info = gbitmap_get_data_row_info(screen, row);
        FrameRun run = frame_runs_first(runs, row);

        do
        {
            int left = run.left < info.min_x ? info.min_x : run.left;
            int end = run.end > info.max_x + 1 ? info.max_x + 1 : run.end;

            if (left < end)
            {
                memset(&info.data[left], run.argb, (size_t)(end - left));
            }
        } while (frame_runs_next(&run));
    }

    graphics_release_frame_buffer(ctx, screen);
}
