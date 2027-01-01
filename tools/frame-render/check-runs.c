/**
 * @file check-runs.c
 * @brief Checks the runs the watch keeps its frame in, for runs.spec.ts to read.
 *
 * Build it like pack.c, with the watch's frame drawing and every table, and link it with
 * -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=free so it can make the heap run short. Pass what to
 * check, and it prints one line for each thing it finds.
 *
 * - lossless: draws every look both ways round, with the clock mesh and without, and reads each row
 *   back out of its runs. Prints "blocks family layout theme mesh flip count" for each, then
 *   "looks count" and "wrong count", where wrong counts the looks whose runs read back other than the
 *   rows they came from.
 * - fallback: draws Klingon Engineering with only the heap its frame without the mesh needs, then one
 *   byte less. Prints what each draw came out as.
 * - writer: packs made up rows of repeated cells, long runs, and noise, and reads them back. Prints
 *   "rows count" and "wrong count", where wrong counts the frames that read back other than they went in.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../src/c/frame/frame_draw.h"
#include "../../src/c/frame/frame_looks.h"
#include "../../src/c/frame/frame_raster.h"
#include "../../src/c/frame/frame_runs.h"

#ifdef FRAME_ROUND
#define WIDTH 260
#define HEIGHT 260
#else
#define WIDTH 200
#define HEIGHT 228
#endif

/// room for every shape of the busiest look, which frame_draw can change
#define SHAPES_MAX 255

void *__real_malloc(size_t size);
void *__real_calloc(size_t count, size_t size);
void __real_free(void *pointer);

/// the most heap the frame code can have at once, or 0 for as much as it likes
static size_t s_heap_cap;

/// what the frame code holds now, and the most it has held at once
static size_t s_heap_live;
static size_t s_heap_peak;

/// how many asks the cap turned down
static int s_heap_refused;

/// each allocation carries its size in front, padded to keep what follows aligned
#define HEADER 16

void *__wrap_malloc(size_t size)
{
    if (s_heap_cap && s_heap_live + size > s_heap_cap)
    {
        s_heap_refused++;
        return NULL;
    }

    uint8_t *block = __real_malloc(size + HEADER);

    if (!block)
    {
        return NULL;
    }

    memcpy(block, &size, sizeof(size));
    s_heap_live += size;
    s_heap_peak = s_heap_live > s_heap_peak ? s_heap_live : s_heap_peak;
    return block + HEADER;
}

void *__wrap_calloc(size_t count, size_t size)
{
    void *block = __wrap_malloc(count * size);

    if (block)
    {
        memset(block, 0, count * size);
    }

    return block;
}

void __wrap_free(void *pointer)
{
    if (!pointer)
    {
        return;
    }

    uint8_t *block = (uint8_t *)pointer - HEADER;
    size_t size;

    memcpy(&size, block, sizeof(size));
    s_heap_live -= size;
    __real_free(block);
}

/** @brief A look and its name, for the lines this prints. */
typedef struct
{
    const char *family;
    int layout;
    int theme;
    const FrameLook *look;
} Look;

/** @brief Every look in the tables this was built with. */
static int all_looks(Look *out)
{
    int count = 0;

    for (int theme = 0; theme < FRAME_THEMES; theme++)
    {
        for (int layout = 0; layout < STARFLEET_LAYOUT_COUNT; layout++)
        {
            out[count++] = (Look){"starfleet", layout, theme, &frame_starfleet_looks[layout][theme]};
        }

        for (int layout = 0; layout < KLINGON_LAYOUT_COUNT; layout++)
        {
            out[count++] = (Look){"klingon", layout, theme, &frame_klingon_looks[layout][theme]};
        }

        for (int layout = 0; layout < ROMULAN_LAYOUT_COUNT; layout++)
        {
            out[count++] = (Look){"romulan", layout, theme, &frame_romulan_looks[layout][theme]};
        }

#ifdef FRAME_ROUND
        for (int layout = 0; layout < ORBIT_LAYOUT_COUNT; layout++)
        {
            out[count++] = (Look){"orbit", layout, theme, &frame_orbit_looks[layout][theme]};
        }
#endif
    }

    return count;
}

/// the rows the rasterizer handed over, as palette indexes
static uint8_t s_rows[HEIGHT][WIDTH];

/** @brief Keeps each row as it is drawn, then packs it as the watch does. */
static void keep_row(void *out, int row, const uint8_t *indexes)
{
    memcpy(s_rows[row], indexes, WIDTH);
    frame_runs_add_row(out, row, indexes);
}

/** @brief Copies a look's shapes somewhere frame_draw can change them. */
static FrameArt copy_art(const FrameLook *look, FrameShape *shapes)
{
    memcpy(shapes, look->art->shapes, sizeof(FrameShape) * look->art->count);
    return (FrameArt){.shapes = shapes, .points = look->art->points, .count = look->art->count};
}

/** @brief Whether every row of the runs reads back as the colours of the rows they were packed from. */
static bool reads_back(const FrameRuns *runs, const uint8_t *palette, uint8_t rows[HEIGHT][WIDTH])
{
    for (int row = 0; row < HEIGHT; row++)
    {
        FrameRun run = frame_runs_first(runs, row);
        int column = 0;

        do
        {
            if (run.left != column || run.end <= run.left || run.end > WIDTH)
            {
                return false;
            }

            for (; column < run.end; column++)
            {
                if (run.argb != palette[rows[row][column]])
                {
                    return false;
                }
            }
        } while (frame_runs_next(&run));

        if (column != WIDTH)
        {
            return false;
        }
    }

    return true;
}

static int check_lossless(void)
{
    static Look looks[FRAME_LOOK_COUNT];
    static FrameShape shapes[SHAPES_MAX];
    int look_count = all_looks(looks);
    int checked = 0;
    int wrong = 0;

    for (int index = 0; index < look_count; index++)
    {
        for (int mesh = 1; mesh >= 0; mesh--)
        {
            for (int flip = 0; flip < 2; flip++)
            {
                FrameArt art = copy_art(looks[index].look, shapes);

                if (!mesh)
                {
                    art.count = frame_drop_clock_mesh(shapes, art.count);
                }

                FrameRuns *runs = frame_runs_create(WIDTH, HEIGHT);
                FrameTarget target = {.row = keep_row, .out = runs, .width = WIDTH, .height = HEIGHT};

                frame_raster_draw(&art, looks[index].look->colours, flip, &target);
                memcpy(runs->palette, target.palette, sizeof(runs->palette));

                bool good = target.palette_count > 0 && !runs->failed && reads_back(runs, target.palette, s_rows);

                printf("blocks %s %d %d %s %s %d\n", looks[index].family, looks[index].layout, looks[index].theme,
                       mesh ? "mesh" : "nomesh", flip ? "flip" : "plain", runs->block_count);
                wrong += !good;
                checked++;
                frame_runs_destroy(runs);
            }
        }
    }

    printf("looks %d\nwrong %d\n", checked, wrong);
    return 0;
}

/** @brief A small random number, the same run after run so the check never changes. */
static uint32_t next_random(uint32_t *state)
{
    *state ^= *state << 13;
    *state ^= *state >> 17;
    *state ^= *state << 5;
    return *state;
}

/// how many made up frames the writer check packs
#define WRITER_FRAMES 400

/** @brief Fills a row with stretches of the shapes a frame has, and some it doesn't yet. */
static void make_row(uint8_t *row, uint32_t *state)
{
    for (int column = 0; column < WIDTH;)
    {
        uint32_t roll = next_random(state);
        int left = WIDTH - column;

        if (roll % 3 == 0)
        {
            // a cell of up to 20 pixels in a few colours, over and over, as a mesh row is
            int cell = 1 + (int)(next_random(state) % 20);
            int times = 1 + (int)(next_random(state) % 30);
            uint8_t pattern[20];

            for (int at = 0; at < cell; at++)
            {
                pattern[at] = (uint8_t)(next_random(state) % 4);
            }

            for (int at = 0; at < cell * times && column < WIDTH; at++)
            {
                row[column++] = pattern[at % cell];
            }
        }
        else if (roll % 3 == 1)
        {
            // one colour for anything up to past what one long run holds
            int length = 1 + (int)(next_random(state) % 300);
            uint8_t colour = (uint8_t)(next_random(state) % 16);

            for (int at = 0; at < length && at < left; at++)
            {
                row[column++] = colour;
            }
        }
        else
        {
            int length = 1 + (int)(next_random(state) % 20);

            for (int at = 0; at < length && at < left; at++)
            {
                row[column++] = (uint8_t)(next_random(state) % 16);
            }
        }
    }
}

static int check_writer(void)
{
    static uint8_t rows[HEIGHT][WIDTH];
    uint8_t palette[FRAME_COLOURS];
    uint32_t state = 0x9E3779B9;
    int wrong = 0;

    for (int colour = 0; colour < FRAME_COLOURS; colour++)
    {
        palette[colour] = (uint8_t)(0xD0 + colour);
    }

    for (int frame = 0; frame < WRITER_FRAMES; frame++)
    {
        FrameRuns *runs = frame_runs_create(WIDTH, HEIGHT);

        memcpy(runs->palette, palette, sizeof(palette));

        for (int row = 0; row < HEIGHT; row++)
        {
            // a row the same as the one above now and then, as most of a frame's rows are
            if (row > 0 && next_random(&state) % 5 == 0)
            {
                memcpy(rows[row], rows[row - 1], WIDTH);
            }
            else
            {
                make_row(rows[row], &state);
            }

            frame_runs_add_row(runs, row, rows[row]);
        }

        wrong += runs->failed || !reads_back(runs, palette, rows);
        frame_runs_destroy(runs);
    }

    printf("rows %d\nwrong %d\n", WRITER_FRAMES * HEIGHT, wrong);
    return 0;
}

/** @brief Draws Klingon Engineering on Klingon Replica through frame_draw, and says how it came out. */
static FrameRuns *draw_klingon_engineering(bool clock_mesh)
{
    static FrameShape shapes[SHAPES_MAX];
    const FrameLook *look = &frame_klingon_looks[KLINGON_ENGINEERING][12];
    FrameArt art = copy_art(look, shapes);

    return frame_draw(&art, look->colours, false, WIDTH, HEIGHT, clock_mesh);
}

/** @brief Reads a frame's every pixel out into rows of colours. */
static void read_out(const FrameRuns *runs, uint8_t out[HEIGHT][WIDTH])
{
    for (int row = 0; row < HEIGHT; row++)
    {
        for (int column = 0; column < WIDTH; column++)
        {
            out[row][column] = frame_runs_colour(runs, column, row);
        }
    }
}

static int check_fallback(void)
{
    static uint8_t without[HEIGHT][WIDTH];
    static uint8_t fallback[HEIGHT][WIDTH];

    // what the frame takes at its most, with its mesh and without, given all the heap it likes
    s_heap_peak = 0;
    FrameRuns *full = draw_klingon_engineering(true);
    size_t mesh_peak = s_heap_peak;

    frame_runs_destroy(full);
    s_heap_peak = 0;

    FrameRuns *plain = draw_klingon_engineering(false);
    size_t plain_peak = s_heap_peak;

    read_out(plain, without);
    printf("plain blocks %d\n", plain->block_count);
    frame_runs_destroy(plain);
    printf("mesh peak %zu\nplain peak %zu\n", mesh_peak, plain_peak);

    // just the heap the frame without its mesh needs, so the full one runs short partway
    s_heap_cap = plain_peak;
    s_heap_refused = 0;

    FrameRuns *runs = draw_klingon_engineering(true);

    printf("short refused %d\n", s_heap_refused);
    printf("short drawn %d\n", runs != NULL);

    if (runs)
    {
        read_out(runs, fallback);
        printf("short blocks %d\n", runs->block_count);
        printf("short matches %d\n", memcmp(without, fallback, sizeof(without)) == 0);
        frame_runs_destroy(runs);
    }

    // a byte less, and not even that fits
    s_heap_cap = plain_peak - 1;
    runs = draw_klingon_engineering(true);
    printf("shorter drawn %d\n", runs != NULL);
    frame_runs_destroy(runs);
    s_heap_cap = 0;

    printf("left held %zu\n", s_heap_live);
    return 0;
}

int main(int argc, char **argv)
{
    const char *check = argc > 1 ? argv[1] : "";

    if (strcmp(check, "lossless") == 0)
    {
        return check_lossless();
    }

    if (strcmp(check, "fallback") == 0)
    {
        return check_fallback();
    }

    if (strcmp(check, "writer") == 0)
    {
        return check_writer();
    }

    fprintf(stderr, "pass lossless, writer, or fallback\n");
    return 1;
}
