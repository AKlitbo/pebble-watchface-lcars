/**
 * @file frame_raster.c
 * @brief Draws a frame from a list of shapes into a 16 colour bitmap, with smooth edges.
 *
 * The frame is drawn a row of pixels at a time. Each row starts by gathering the shapes that reach
 * it, and for each polygon the edges that cross it, since a pixel can only be touched by those. The
 * only memory it takes beyond the bitmap is those lists, a few bytes for each shape.
 */
#include "frame_raster.h"

#include <stdlib.h>
#include <string.h>

/// working coordinates are in 1/256ths of a pixel
#define FRAME_Q 8

/// one pixel in working coordinates
#define FRAME_ONE (1 << FRAME_Q)

/// an edge pixel on a curve is split into this many points each way
#define CURVE_SAMPLES 8

/// an edge pixel on straight edges only is split into this many points each way
#define LINE_SAMPLES 4

/// a colour as 2 bits each of red, green, and blue, which is a GColor8 without its alpha
#define KEY_COUNT 64

/// how many polygon edges a row can list. A row with more falls back to every edge of its polygons
#define ACTIVE_MAX 96

/// marks a shape whose edges didn't fit in the row's list, so its every edge gets looked at
#define ACTIVE_ALL 0xFF

/// 1 / sqrt(3) in 1/32768ths, so a y on the screen times it still fits 32 bits
#define INV_ROOT3_Q15 18919

/// sqrt(3) / 2 in 1/32768ths, the height of a mesh triangle for each unit across
#define HALF_ROOT3_Q15 28378

/// 2 / sqrt(3) in 1/32768ths, how much wider a slanted line is along x than across itself
#define TWO_ROOT3_Q15 37837

/** @brief A box, from x0 and y0 up to but not including x1 and y1. */
typedef struct
{
    int32_t x0, y0, x1, y1;
} Box;

/** @brief How a shape sits over one pixel. */
typedef enum
{
    COVER_NONE, ///< it misses the pixel
    COVER_FULL, ///< it covers every bit of the pixel
    COVER_EDGE, ///< it covers some of it, so the pixel has to be sampled
} Cover;

/// an edge that doesn't cross the middle of the row being drawn
#define NO_CROSS INT16_MIN

/**
 * @brief The polygon edges a pixel test looks at: those listed for the row, or all of them.
 *
 * A listed edge also carries the pixel columns it touches in the row, and where it crosses the row's
 * middle, both worked out once for the row rather than at every pixel along it.
 */
typedef struct
{
    const uint8_t *list;  ///< each edge by the index of its first point, or NULL for every edge
    const uint8_t *left;  ///< the first column each edge touches in the row
    const uint8_t *right; ///< the last column each edge touches in the row
    const int16_t *cross; ///< where each crosses the row's middle in 1/16ths of a pixel, or NO_CROSS
    int count;
} Edges;

/** @brief What drawing a frame keeps from one row to the next. */
typedef struct
{
    const FrameArt *art;
    const uint8_t *colours;
    uint8_t *row;          ///< the shapes that reach the row being drawn, in paint order
    uint8_t *edge_from;    ///< for each of those, where its edges start in active
    uint8_t *edge_count;   ///< for each of those, how many edges it has in active, or ACTIVE_ALL
    uint8_t *edges;        ///< scratch for the places in row that only part cover a pixel, top first
    uint8_t *active;       ///< the polygon edges that cross the row, by first point, ACTIVE_MAX long
    uint8_t *active_left;  ///< the first column each of those touches in the row
    uint8_t *active_right; ///< the last column each of those touches in the row
    int16_t *active_cross; ///< where each crosses the row's middle, or NO_CROSS
    int row_count;
    uint8_t shades[KEY_COUNT][2]; ///< each colour a third and two thirds of the way up from black
} Raster;

/** @brief A length in 1/16ths of a pixel, in working coordinates. */
static inline int32_t from_sub(int32_t value)
{
    return value * (FRAME_ONE / FRAME_SUB);
}

/** @brief A length in quarter pixels, in working coordinates. */
static int32_t from_quarter(uint8_t value)
{
    return value * (FRAME_ONE / FRAME_RADIUS_SUB);
}

/** @brief The box a shape sits in, in working coordinates. */
static Box box_of(const FrameShape *shape)
{
    return (Box){from_sub(shape->x), from_sub(shape->y), from_sub(shape->x + shape->w), from_sub(shape->y + shape->h)};
}

/** @brief Whether a shape is a polygon, or keeps a clipping polygon of its own. */
static bool has_points(const FrameShape *shape)
{
    return shape->kind == FRAME_SHAPE_POLY || shape->kind == FRAME_SHAPE_MESH || shape->kind == FRAME_SHAPE_GRID;
}

/** @brief A polygon's first point. */
static const FramePoint *points_of(const Raster *raster, const FrameShape *shape)
{
    return &raster->art->points[shape->radius[0] | (shape->radius[1] << 8)];
}

/** @brief Whether two boxes overlap at all. */
static bool overlaps(Box a, Box b)
{
    return a.x0 < b.x1 && b.x0 < a.x1 && a.y0 < b.y1 && b.y0 < a.y1;
}

/** @brief The square a rectangle's rounded corner sits in. */
static Box corner_box(Box box, int32_t radius, int corner)
{
    switch (corner)
    {
        case FRAME_TOP_LEFT:
            return (Box){box.x0, box.y0, box.x0 + radius, box.y0 + radius};
        case FRAME_TOP_RIGHT:
            return (Box){box.x1 - radius, box.y0, box.x1, box.y0 + radius};
        case FRAME_BOTTOM_RIGHT:
            return (Box){box.x1 - radius, box.y1 - radius, box.x1, box.y1};
        default:
            return (Box){box.x0, box.y1 - radius, box.x0 + radius, box.y1};
    }
}

/** @brief Whether a point sits outside a circle, measured from its centre. */
static bool outside_circle(int32_t x, int32_t y, int32_t centre_x, int32_t centre_y, int32_t radius)
{
    int64_t dx = x - centre_x;
    int64_t dy = y - centre_y;

    return dx * dx + dy * dy > (int64_t)radius * radius;
}

/** @brief Whether a point sits inside a box. */
static bool in_box(Box box, int32_t x, int32_t y)
{
    return x >= box.x0 && x < box.x1 && y >= box.y0 && y < box.y1;
}

/** @brief Whether a point sits inside a rectangle, its rounded corners taken into account. */
static bool rect_holds(const FrameShape *shape, int32_t x, int32_t y)
{
    Box box = box_of(shape);

    if (!in_box(box, x, y))
    {
        return false;
    }

    for (int corner = 0; corner < 4; corner++)
    {
        int32_t radius = from_quarter(shape->radius[corner]);

        if (radius <= 0)
        {
            continue;
        }

        bool left = corner == FRAME_TOP_LEFT || corner == FRAME_BOTTOM_LEFT;
        bool top = corner == FRAME_TOP_LEFT || corner == FRAME_TOP_RIGHT;
        int32_t centre_x = left ? box.x0 + radius : box.x1 - radius;
        int32_t centre_y = top ? box.y0 + radius : box.y1 - radius;
        bool in_corner = (left ? x < centre_x : x >= centre_x) && (top ? y < centre_y : y >= centre_y);

        if (in_corner && outside_circle(x, y, centre_x, centre_y, radius))
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Whether a point sits in a fillet's filled corner.
 *
 * The quarter circle is centred on the corner across from the filled one, so what is left is the
 * curved wedge that rounds the inside of an elbow.
 */
static bool fillet_holds(const FrameShape *shape, int32_t x, int32_t y)
{
    Box box = box_of(shape);

    if (!in_box(box, x, y))
    {
        return false;
    }

    bool left = shape->corner == FRAME_TOP_LEFT || shape->corner == FRAME_BOTTOM_LEFT;
    bool top = shape->corner == FRAME_TOP_LEFT || shape->corner == FRAME_TOP_RIGHT;
    int32_t centre_x = left ? box.x1 : box.x0;
    int32_t centre_y = top ? box.y1 : box.y0;

    return outside_circle(x, y, centre_x, centre_y, from_sub(shape->w));
}

/** @brief An edge's two ends in working coordinates, from its first point and the next round. */
static inline void edge_ends(const FramePoint *points, int count, int first, int32_t *ends)
{
    const FramePoint *a = &points[first];
    const FramePoint *b = &points[first + 1 < count ? first + 1 : 0];

    ends[0] = from_sub(a->x);
    ends[1] = from_sub(a->y);
    ends[2] = from_sub(b->x);
    ends[3] = from_sub(b->y);
}

/** @brief Whether a point sits inside a polygon, counting how many of its edges a ray crosses. */
static bool poly_holds(const FramePoint *points, int count, Edges edges, int32_t x, int32_t y)
{
    bool inside = false;
    int total = edges.list ? edges.count : count;

    for (int at = 0; at < total; at++)
    {
        int32_t end[4];

        edge_ends(points, count, edges.list ? edges.list[at] : at, end);

        if ((end[1] > y) != (end[3] > y))
        {
            // whether the point sits left of where the edge crosses its row, compared by multiplying
            // across rather than dividing, since the watch has no 64 bit divide of its own
            int64_t point = (int64_t)(x - end[0]) * (end[3] - end[1]);
            int64_t edge = (int64_t)(end[2] - end[0]) * (y - end[1]);

            if (end[3] > end[1] ? point < edge : point > edge)
            {
                inside = !inside;
            }
        }
    }

    return inside;
}

/** @brief Which side of an edge's line a point falls, as the sign of their cross product. */
static int side_of(const int32_t *end, int32_t x, int32_t y)
{
    int64_t cross = (int64_t)(end[2] - end[0]) * (y - end[1]) - (int64_t)(end[3] - end[1]) * (x - end[0]);

    return (cross > 0) - (cross < 0);
}

/** @brief Whether an edge passes through a pixel, rather than only near it. */
static bool edge_crosses(const int32_t *end, Box pixel)
{
    Box edge = {end[0] < end[2] ? end[0] : end[2], end[1] < end[3] ? end[1] : end[3],
                end[0] > end[2] ? end[0] : end[2], end[1] > end[3] ? end[1] : end[3]};

    // a level or upright edge has an empty box, so widen it by one so the overlap test still sees it
    edge.x1++;
    edge.y1++;

    if (!overlaps(edge, pixel))
    {
        return false;
    }

    int sides = side_of(end, pixel.x0, pixel.y0) + side_of(end, pixel.x1, pixel.y0) + side_of(end, pixel.x1, pixel.y1) +
                side_of(end, pixel.x0, pixel.y1);

    // all four corners on one side means the line misses the pixel
    return sides > -4 && sides < 4;
}

/**
 * @brief How a polygon sits over a pixel.
 *
 * Only a pixel an edge passes through needs sampling. Any other pixel is all in or all out, so one
 * test at its centre settles it, which keeps the empty middle of a ring or a long outline cheap.
 */
static Cover poly_cover(const FramePoint *points, int count, Edges edges, Box pixel)
{
    if (edges.list)
    {
        int column = pixel.x0 >> FRAME_Q;
        int32_t middle = (pixel.x0 + FRAME_ONE / 2) >> (FRAME_Q - 4);
        bool inside = false;

        // an edge that touches the pixel's column in this row passes through the pixel, and the
        // crossings to the right of the middle say whether the rest of it is in or out
        for (int at = 0; at < edges.count; at++)
        {
            if (column >= edges.left[at] && column <= edges.right[at])
            {
                return COVER_EDGE;
            }

            if (edges.cross[at] != NO_CROSS && middle < edges.cross[at])
            {
                inside = !inside;
            }
        }

        return inside ? COVER_FULL : COVER_NONE;
    }

    int total = count;

    for (int at = 0; at < total; at++)
    {
        int32_t end[4];

        edge_ends(points, count, at, end);

        if (edge_crosses(end, pixel))
        {
            return COVER_EDGE;
        }
    }

    return poly_holds(points, count, edges, pixel.x0 + FRAME_ONE / 2, pixel.y0 + FRAME_ONE / 2) ? COVER_FULL : COVER_NONE;
}

/**
 * @brief Whether a distance along a family of evenly spaced lines lands within reach of one of them.
 *
 * @param offset How far along, measured across the lines from one of them.
 * @param spacing How far apart the lines sit along the same measure.
 * @param reach How close counts as on a line, along the same measure.
 * @return True when it sits on a line.
 */
static bool near_line(int32_t offset, int32_t spacing, int32_t reach)
{
    int32_t along = offset % spacing;

    if (along < 0)
    {
        along += spacing;
    }

    return along < reach || spacing - along <= reach;
}

/**
 * @brief Whether a point comes within reach of a mesh's or a grid's lines, leaving the clipping
 * polygon aside.
 *
 * A mesh's level lines sit a triangle's height apart, sqrt(3) / 2 of the spacing. A slanted line
 * moves x by y / sqrt(3), so a point is measured along x after taking that off, and its reach widens
 * by 2 / sqrt(3) since x crosses a slanted line at an angle. A grid's lines are level and upright,
 * the spacing apart both ways, each with its near edge on a multiple of the spacing.
 *
 * @param shape The mesh or grid.
 * @param x The point, in working coordinates.
 * @param y The point, in working coordinates.
 * @param level_reach How close counts as on a level or upright line, measured across it.
 * @param slant_reach How close counts as on a slanted line, measured across it.
 * @return True when it is on a line.
 */
static bool on_lines(const FrameShape *shape, int32_t x, int32_t y, int32_t level_reach, int32_t slant_reach)
{
    int32_t spacing = from_quarter(shape->radius[2]);

    if (shape->kind == FRAME_SHAPE_GRID)
    {
        int32_t half = from_quarter(shape->radius[3]) / 2;

        return near_line(y - half, spacing, level_reach) || near_line(x - half, spacing, level_reach);
    }

    int32_t slant = (y * INV_ROOT3_Q15) >> 15;
    int32_t along_x = (slant_reach * TWO_ROOT3_Q15) >> 15;

    return near_line(y, (spacing * HALF_ROOT3_Q15) >> 15, level_reach) || near_line(x - slant, spacing, along_x) ||
           near_line(x + slant, spacing, along_x);
}

/**
 * @brief How a mesh or a grid sits over a pixel.
 *
 * Inside its clipping polygon, a pixel no line reaches is empty. A line reaches a pixel when it comes
 * within half its width plus half the pixel's own reach across the line, which is half a pixel for
 * a level or upright line and 0.683 of one for a slanted line.
 */
static Cover mesh_cover(const Raster *raster, const FrameShape *shape, Edges edges, Box pixel)
{
    // a mesh finer than a pixel is a mistake in the table, and its spacing would divide by zero below
    if (from_quarter(shape->radius[2]) < FRAME_ONE)
    {
        return COVER_NONE;
    }

    Cover clip = poly_cover(points_of(raster, shape), shape->corner, edges, pixel);

    if (clip != COVER_FULL)
    {
        return clip;
    }

    int32_t half = from_quarter(shape->radius[3]) / 2;
    bool near = on_lines(shape, pixel.x0 + FRAME_ONE / 2, pixel.y0 + FRAME_ONE / 2, half + FRAME_ONE / 2,
                         half + FRAME_ONE * 683 / 1000);

    return near ? COVER_EDGE : COVER_NONE;
}

/**
 * @brief How a shape sits over a pixel.
 *
 * It only promises full cover where that is cheap to be sure of. A pixel near a curve comes back as
 * an edge and gets sampled, which is slower but never wrong.
 */
static Cover cover_of(const Raster *raster, const FrameShape *shape, Edges edges, Box pixel)
{
    Box box = box_of(shape);

    if (!overlaps(box, pixel))
    {
        return COVER_NONE;
    }

    switch (shape->kind)
    {
        case FRAME_SHAPE_POLY:
            return poly_cover(points_of(raster, shape), shape->corner, edges, pixel);
        case FRAME_SHAPE_MESH:
        case FRAME_SHAPE_GRID:
            return mesh_cover(raster, shape, edges, pixel);
        case FRAME_SHAPE_FILLET:
            return COVER_EDGE;
        default:
            break;
    }

    if (pixel.x0 < box.x0 || pixel.x1 > box.x1 || pixel.y0 < box.y0 || pixel.y1 > box.y1)
    {
        return COVER_EDGE;
    }

    for (int corner = 0; corner < 4; corner++)
    {
        int32_t radius = from_quarter(shape->radius[corner]);

        if (radius > 0 && overlaps(corner_box(box, radius, corner), pixel))
        {
            return COVER_EDGE;
        }
    }

    return COVER_FULL;
}

/** @brief Whether a point sits inside a shape. */
static bool holds(const Raster *raster, const FrameShape *shape, Edges edges, int32_t x, int32_t y)
{
    switch (shape->kind)
    {
        case FRAME_SHAPE_RECT:
            return rect_holds(shape, x, y);
        case FRAME_SHAPE_FILLET:
            return fillet_holds(shape, x, y);
        case FRAME_SHAPE_MESH:
        case FRAME_SHAPE_GRID:
        {
            int32_t half = from_quarter(shape->radius[3]) / 2;

            return on_lines(shape, x, y, half, half) && poly_holds(points_of(raster, shape), shape->corner, edges, x, y);
        }
        default:
            return poly_holds(points_of(raster, shape), shape->corner, edges, x, y);
    }
}

/** @brief Whether a shape has a curve, which gets the finer grid of points on its edge pixels. */
static bool is_curved(const FrameShape *shape)
{
    if (shape->kind == FRAME_SHAPE_FILLET)
    {
        return true;
    }

    return shape->kind == FRAME_SHAPE_RECT && (shape->radius[0] | shape->radius[1] | shape->radius[2] | shape->radius[3]);
}

/** @brief The edges listed for the shape at a place in the row. */
static Edges edges_at(const Raster *raster, int place)
{
    if (raster->edge_count[place] == ACTIVE_ALL)
    {
        return (Edges){NULL, NULL, NULL, NULL, 0};
    }

    int from = raster->edge_from[place];

    return (Edges){&raster->active[from], &raster->active_left[from], &raster->active_right[from],
                   &raster->active_cross[from], raster->edge_count[place]};
}

/** @brief A GColor8 argb value as its 6 colour bits. */
static uint8_t key_of(uint8_t argb)
{
    return argb & 0x3F;
}

/** @brief One channel of a colour's 6 colour bits, 0 to 3, with red as 0 and blue as 2. */
static int channel(uint8_t key, int which)
{
    return (key >> (4 - 2 * which)) & 3;
}

/**
 * @brief The watch colour nearest to part of the way up from black to a colour.
 *
 * It never goes brighter than the colour in any channel, so a shade of a blue can't pick up red.
 *
 * @param key The colour.
 * @param thirds How far up from black, 1 or 2 thirds.
 * @return The shade, as its 6 colour bits.
 */
static uint8_t shade_of(uint8_t key, int thirds)
{
    uint8_t best = 0;
    int best_distance = -1;

    for (int shade = 0; shade < KEY_COUNT; shade++)
    {
        int distance = 0;
        bool brighter = false;

        for (int which = 0; which < 3; which++)
        {
            // both sides in ninths of a level, so a third of the way stays a whole number
            int want = channel(key, which) * thirds;
            int have = channel((uint8_t)shade, which) * 3;

            brighter |= channel((uint8_t)shade, which) > channel(key, which);
            distance += (have - want) * (have - want);
        }

        if (!brighter && (best_distance < 0 || distance < best_distance))
        {
            best = (uint8_t)shade;
            best_distance = distance;
        }
    }

    return best;
}

/**
 * @brief The colour one screen pixel comes out, as its 6 colour bits.
 *
 * It walks the shapes from the top down. The first one that covers the whole pixel ends the walk,
 * since nothing under it can show. When no shape on top of that only part covers the pixel, the
 * pixel is that one flat colour.
 *
 * Otherwise each point of the pixel's grid takes the top shape it lands in, and the pixel is
 * whichever of those colours, or their two shades, sits nearest to the average. Rounding each channel
 * on its own would land neighbouring pixels on unrelated colours, since each channel steps at a
 * different point, and an edge would come out speckled. Keeping to a colour's own shades gives every
 * pixel along an edge one of the same few steps.
 */
static uint8_t pixel_key(Raster *raster, int column, int row)
{
    const FrameShape *shapes = raster->art->shapes;
    Box pixel = {column << FRAME_Q, row << FRAME_Q, (column + 1) << FRAME_Q, (row + 1) << FRAME_Q};
    uint8_t floor_key = 0;
    int edge_count = 0;
    bool curved = false;

    for (int place = raster->row_count - 1; place >= 0; place--)
    {
        const FrameShape *shape = &shapes[raster->row[place]];
        Cover cover = cover_of(raster, shape, edges_at(raster, place), pixel);

        if (cover == COVER_NONE)
        {
            continue;
        }

        if (cover == COVER_FULL)
        {
            floor_key = key_of(raster->colours[shape->colour]);
            break;
        }

        raster->edges[edge_count++] = (uint8_t)place;
        curved |= is_curved(shape);
    }

    if (edge_count == 0)
    {
        return floor_key;
    }

    // a straight edge's blend is right at a quarter pixel, and a curve wants the finer steps
    int samples = curved ? CURVE_SAMPLES : LINE_SAMPLES;
    uint64_t seen = 0;
    int sums[3] = {0, 0, 0};

    for (int sample_y = 0; sample_y < samples; sample_y++)
    {
        int32_t y = pixel.y0 + (2 * sample_y + 1) * FRAME_ONE / (2 * samples);

        for (int sample_x = 0; sample_x < samples; sample_x++)
        {
            int32_t x = pixel.x0 + (2 * sample_x + 1) * FRAME_ONE / (2 * samples);
            uint8_t key = floor_key;

            for (int edge = 0; edge < edge_count; edge++)
            {
                int place = raster->edges[edge];
                const FrameShape *shape = &shapes[raster->row[place]];

                if (holds(raster, shape, edges_at(raster, place), x, y))
                {
                    key = key_of(raster->colours[shape->colour]);
                    break;
                }
            }

            seen |= (uint64_t)1 << key;

            for (int which = 0; which < 3; which++)
            {
                sums[which] += channel(key, which);
            }
        }
    }

    int points = samples * samples;
    uint8_t best = 0;
    int best_distance = -1;

    for (int key = 0; key < KEY_COUNT; key++)
    {
        if (!(seen & ((uint64_t)1 << key)))
        {
            continue;
        }

        uint8_t choices[3] = {(uint8_t)key, raster->shades[key][0], raster->shades[key][1]};

        for (int choice = 0; choice < 3; choice++)
        {
            int distance = 0;

            for (int which = 0; which < 3; which++)
            {
                int gap = channel(choices[choice], which) * points - sums[which];

                distance += gap * gap;
            }

            // ties go to the lower colour, so the same frame always draws the same way
            if (best_distance < 0 || distance < best_distance || (distance == best_distance && choices[choice] < best))
            {
                best = choices[choice];
                best_distance = distance;
            }
        }
    }

    return best;
}

/** @brief Where an edge's line sits at a given y, in working coordinates. */
static int32_t x_at(const int32_t *end, int32_t y)
{
    if (end[3] == end[1])
    {
        return end[0];
    }

    return end[0] + (int32_t)((int64_t)(end[2] - end[0]) * (y - end[1]) / (end[3] - end[1]));
}

/**
 * @brief Notes the columns an edge touches in a row, and where it crosses the row's middle.
 *
 * The edge is cut to the row's band of y first, so a steep edge touches a column or two and a level
 * one runs its whole length. This is the only place a row divides, once for each edge.
 */
static void note_edge(Raster *raster, int at, const int32_t *end, int32_t top, int32_t bottom)
{
    int32_t low = end[1] < end[3] ? end[1] : end[3];
    int32_t high = end[1] > end[3] ? end[1] : end[3];
    // a level edge has no slope to cut by, so it touches every column along it
    bool level = end[1] == end[3];
    int32_t a = level ? end[0] : x_at(end, low > top ? low : top);
    int32_t b = level ? end[2] : x_at(end, high < bottom ? high : bottom);
    int32_t least = a < b ? a : b;
    int32_t most = a > b ? a : b;
    int left = least >> FRAME_Q;
    int right = (most - 1) >> FRAME_Q;
    int32_t middle = top + FRAME_ONE / 2;

    raster->active_left[at] = (uint8_t)(left < 0 ? 0 : left > 255 ? 255 : left);
    raster->active_right[at] = (uint8_t)(right < left ? (left < 0 ? 0 : left > 255 ? 255 : left) : right > 255 ? 255 : right);
    raster->active_cross[at] =
        (end[1] > middle) != (end[3] > middle) ? (int16_t)(x_at(end, middle) >> (FRAME_Q - 4)) : NO_CROSS;
}

/**
 * @brief Gathers the shapes that reach one row of pixels, keeping their paint order, and each
 * polygon's edges that cross the row.
 *
 * An edge that doesn't reach the row's band of y can't change any pixel in it, so a test anywhere
 * in the row only needs the edges listed here. When a row has more than ACTIVE_MAX of them, the
 * shapes past the limit fall back to looking at every edge, which is slower but still right.
 */
static void gather_row(Raster *raster, int row)
{
    const FrameArt *art = raster->art;
    int32_t top = row << FRAME_Q;
    int32_t bottom = (row + 1) << FRAME_Q;
    int used = 0;

    raster->row_count = 0;

    for (int index = 0; index < art->count; index++)
    {
        const FrameShape *shape = &art->shapes[index];
        Box box = box_of(shape);

        if (box.y0 >= bottom || top >= box.y1)
        {
            continue;
        }

        int place = raster->row_count++;

        raster->row[place] = (uint8_t)index;

        if (!has_points(shape))
        {
            continue;
        }

        const FramePoint *points = points_of(raster, shape);
        int count = shape->corner;
        int from = used;

        for (int first = 0; first < count; first++)
        {
            int32_t end[4];

            edge_ends(points, count, first, end);

            int32_t low = end[1] < end[3] ? end[1] : end[3];
            int32_t high = end[1] > end[3] ? end[1] : end[3];

            if (low > bottom || high < top)
            {
                continue;
            }

            // a level edge on the row's top or bottom line passes through no pixel in the row, and a
            // level edge never counts as a crossing, so it can be left out
            if (low == high && (low <= top || low >= bottom))
            {
                continue;
            }

            if (used == ACTIVE_MAX)
            {
                used = from;
                from = -1;
                break;
            }

            raster->active[used] = (uint8_t)first;
            note_edge(raster, used++, end, top, bottom);
        }

        raster->edge_from[place] = (uint8_t)(from < 0 ? 0 : from);
        raster->edge_count[place] = from < 0 ? ACTIVE_ALL : (uint8_t)(used - from);
    }
}

/** @brief How far apart two colours are, as the sum of the squared steps in each channel. */
static int key_distance(uint8_t a, uint8_t b)
{
    int distance = 0;

    for (int which = 0; which < 3; which++)
    {
        int gap = channel(a, which) - channel(b, which);

        distance += gap * gap;
    }

    return distance;
}

/**
 * @brief Folds the rarest colours into their nearest neighbour until 16 are left.
 *
 * Ties go to the lower colour, so the same frame always folds the same way.
 *
 * @param counts How many pixels landed on each colour. Folded colours end up at 0.
 * @param remap Filled in with the colour each colour ends up as.
 */
static void fold_colours(uint16_t *counts, uint8_t *remap)
{
    int used = 0;

    for (int key = 0; key < KEY_COUNT; key++)
    {
        remap[key] = (uint8_t)key;
        used += counts[key] > 0;
    }

    while (used > 16)
    {
        int rarest = -1;

        for (int key = 0; key < KEY_COUNT; key++)
        {
            if (counts[key] > 0 && (rarest < 0 || counts[key] < counts[rarest]))
            {
                rarest = key;
            }
        }

        int nearest = -1;

        for (int key = 0; key < KEY_COUNT; key++)
        {
            if (key == rarest || counts[key] == 0)
            {
                continue;
            }

            if (nearest < 0 || key_distance((uint8_t)key, (uint8_t)rarest) < key_distance((uint8_t)nearest, (uint8_t)rarest))
            {
                nearest = key;
            }
        }

        counts[nearest] = (uint16_t)(counts[nearest] + counts[rarest]);
        counts[rarest] = 0;

        for (int key = 0; key < KEY_COUNT; key++)
        {
            if (remap[key] == rarest)
            {
                remap[key] = (uint8_t)nearest;
            }
        }

        used--;
    }
}

void frame_raster_draw(const FrameArt *art, const uint8_t *colours, bool mirror, FrameTarget *target)
{
    int count = art->count;

    target->palette_count = 0;

    // the row's edge cache, then four small lists with a byte for each shape, in one block so there
    // is only the one thing to free. it lives on the heap rather than the stack, since a watch can give
    // an app as little as 2 KB of stack and the draw runs a few calls deep
    size_t cache_bytes = ACTIVE_MAX * (sizeof(int16_t) + 3);
    uint8_t *block = malloc(cache_bytes + 4 * (size_t)count);

    if (!block)
    {
        return;
    }

    uint8_t *lists = block + cache_bytes;
    Raster raster = {
        .art = art,
        .colours = colours,
        .active_cross = (int16_t *)block,
        .active = block + ACTIVE_MAX * sizeof(int16_t),
        .active_left = block + ACTIVE_MAX * sizeof(int16_t) + ACTIVE_MAX,
        .active_right = block + ACTIVE_MAX * sizeof(int16_t) + 2 * ACTIVE_MAX,
        .row = lists,
        .edge_from = lists + count,
        .edge_count = lists + 2 * count,
        .edges = lists + 3 * count,
    };

    for (int key = 0; key < KEY_COUNT; key++)
    {
        raster.shades[key][0] = shade_of((uint8_t)key, 1);
        raster.shades[key][1] = shade_of((uint8_t)key, 2);
    }

    // the first pass writes each pixel as it goes, giving a colour the next free slot when it first
    // turns up. that settles nearly every frame in one pass
    // a screen has fewer than 65536 pixels, so a colour's count fits 16 bits
    uint16_t counts[KEY_COUNT] = {0};
    uint8_t slot[KEY_COUNT];
    int used = 0;

    for (int row = 0; row < target->height; row++)
    {
        uint8_t *line = target->data + row * target->stride;

        gather_row(&raster, row);
        memset(line, 0, target->stride);

        for (int column = 0; column < target->width; column++)
        {
            // a mirrored frame reads each pixel from across the screen
            int from = mirror ? target->width - 1 - column : column;
            uint8_t key = pixel_key(&raster, from, row);

            if (counts[key]++ == 0)
            {
                slot[key] = (uint8_t)used++;
            }

            if (used <= 16)
            {
                line[column >> 1] |= (uint8_t)(slot[key] << (column & 1 ? 0 : 4));
            }
        }
    }

    if (used <= 16)
    {
        for (int key = 0; key < KEY_COUNT; key++)
        {
            if (counts[key] > 0)
            {
                target->palette[slot[key]] = (uint8_t)(0xC0 | key);
            }
        }

        target->palette_count = (uint8_t)used;
        free(block);
        return;
    }

    // more than 16 colours turned up, so fold the rarest away and write every pixel again
    uint8_t remap[KEY_COUNT];

    fold_colours(counts, remap);

    for (int key = 0; key < KEY_COUNT; key++)
    {
        if (counts[key] > 0)
        {
            slot[key] = target->palette_count;
            target->palette[target->palette_count++] = (uint8_t)(0xC0 | key);
        }
    }

    for (int row = 0; row < target->height; row++)
    {
        uint8_t *line = target->data + row * target->stride;

        gather_row(&raster, row);
        memset(line, 0, target->stride);

        for (int column = 0; column < target->width; column++)
        {
            int from = mirror ? target->width - 1 - column : column;
            uint8_t index = slot[remap[pixel_key(&raster, from, row)]];

            line[column >> 1] |= (uint8_t)(index << (column & 1 ? 0 : 4));
        }
    }

    free(block);
}
