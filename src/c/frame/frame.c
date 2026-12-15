/**
 * @file frame.c
 * @brief The frames the watch draws, kept as runs of colour and painted from them.
 *
 * Every frame's shapes sit in the packed tables resource rather than in the app, so only the one look
 * being drawn takes any heap, and only while it draws.
 */
#include "frame.h"

#include <string.h>

#include "frame_looks.h"
#include "frame_pack.h"
#include "frame_raster.h"
#include "io/frame_log.h"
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

/**
 * @brief Where a layout and theme's look sits in the packed tables, and whether to flip it.
 *
 * @param theme The theme setting value. One past the themes reads as Classic on the Starfleet layouts,
 * as Klingon on the Klingon ones, and as Romulan on the Romulan ones, as everywhere else.
 * @param layout The LcarsLayout.
 * @param rail_right Whether the rail runs down the right. A Starfleet frame flips for it, and a Klingon
 * or Romulan one has a mirrored frame of its own, which on a round watch is the plain one flipped. Transporter has a rail down each side, so it never
 * flips.
 * @param mirror_out Where whether to flip it goes.
 * @return The look's number in the packed tables.
 */
static int look_for(uint8_t theme, uint8_t layout, bool rail_right, bool *mirror_out)
{
    int starfleet_theme = theme < FRAME_THEMES ? theme : 0;
    int klingon_theme = theme < FRAME_THEMES ? theme : KLINGON_THEME;
    int romulan_theme = theme < FRAME_THEMES ? theme : ROMULAN_THEME;
    int frame;

#ifdef PBL_ROUND
    bool transporter = layout == LCARS_LAYOUT_KLINGON_TRANSPORTER || layout == LCARS_LAYOUT_ROMULAN_TRANSPORTER;

    *mirror_out = rail_right && !transporter;
#else
    *mirror_out = false;
#endif

    switch (layout)
    {
#ifdef PBL_ROUND
        case LCARS_LAYOUT_ORBIT:
            return FRAME_LOOKS_ORBIT + ORBIT_STARFLEET * FRAME_THEMES + starfleet_theme;
        case LCARS_LAYOUT_KLINGON_ORBIT:
            return FRAME_LOOKS_ORBIT + ORBIT_KLINGON * FRAME_THEMES + klingon_theme;
        case LCARS_LAYOUT_ROMULAN_ORBIT:
            return FRAME_LOOKS_ORBIT + ORBIT_ROMULAN * FRAME_THEMES + romulan_theme;
#endif
        case LCARS_LAYOUT_KLINGON_TRANSPORTER:
            return FRAME_LOOKS_KLINGON + KLINGON_TRANSPORTER * FRAME_THEMES + klingon_theme;
        case LCARS_LAYOUT_KLINGON_ENGINEERING:
            frame = rail_right ? KLINGON_ENGINEERING_MIRRORED : KLINGON_ENGINEERING;
            return FRAME_LOOKS_KLINGON + frame * FRAME_THEMES + klingon_theme;
        case LCARS_LAYOUT_KLINGON_STARDATE:
            frame = rail_right ? KLINGON_STARDATE_MIRRORED : KLINGON_STARDATE;
            return FRAME_LOOKS_KLINGON + frame * FRAME_THEMES + klingon_theme;
        case LCARS_LAYOUT_ROMULAN_TRANSPORTER:
            return FRAME_LOOKS_ROMULAN + ROMULAN_TRANSPORTER * FRAME_THEMES + romulan_theme;
        case LCARS_LAYOUT_ROMULAN_ENGINEERING:
            frame = rail_right ? ROMULAN_ENGINEERING_MIRRORED : ROMULAN_ENGINEERING;
            return FRAME_LOOKS_ROMULAN + frame * FRAME_THEMES + romulan_theme;
        case LCARS_LAYOUT_ROMULAN_STARDATE:
            frame = rail_right ? ROMULAN_STARDATE_MIRRORED : ROMULAN_STARDATE;
            return FRAME_LOOKS_ROMULAN + frame * FRAME_THEMES + romulan_theme;
        case LCARS_LAYOUT_KLINGON_TACTICAL:
            frame = rail_right ? KLINGON_TACTICAL_MIRRORED : KLINGON_TACTICAL;
            return FRAME_LOOKS_KLINGON + frame * FRAME_THEMES + klingon_theme;
        case LCARS_LAYOUT_ROMULAN_TACTICAL:
            frame = rail_right ? ROMULAN_TACTICAL_MIRRORED : ROMULAN_TACTICAL;
            return FRAME_LOOKS_ROMULAN + frame * FRAME_THEMES + romulan_theme;
        case LCARS_LAYOUT_TACTICAL:
            frame = STARFLEET_TACTICAL;
            break;
        case LCARS_LAYOUT_ENGINEERING:
            frame = STARFLEET_ENGINEERING;
            break;
        case LCARS_LAYOUT_TRANSPORTER:
            frame = STARFLEET_TRANSPORTER;
            rail_right = false;
            break;
        default:
            // Stardate, and a layout number past the ones here, which the face reads as Stardate too
            frame = STARFLEET_STARDATE;
            break;
    }

    *mirror_out = rail_right;
    return FRAME_LOOKS_STARFLEET + frame * FRAME_THEMES + starfleet_theme;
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

FrameRuns *frame_create(uint8_t theme, uint8_t layout, bool rail_right)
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
