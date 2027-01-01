/**
 * @file frame_raster.h
 * @brief Draws a frame from a list of shapes in 16 colours, with smooth edges.
 *
 * A frame is a list of rectangles, rounded rectangles, elbow fillets, and polygons, painted in order
 * over black, so a later shape covers an earlier one. Each pixel takes the colour of whatever covers
 * it. A pixel on an edge is split into a grid of points, 8 by 8 on a curve and 4 by 4 on a straight
 * edge, and takes the colour or one of its two darker shades, whichever sits nearest to the average.
 * That gives an edge a soft step that runs through the same few shades all the way along.
 *
 * Everything here is plain C with no Pebble calls, so the same code draws on the watch and in the
 * host tool that draws a frame on the computer.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

/// a shape's lengths are in 1/16ths of a pixel
#define FRAME_SUB 16

/// a rounded corner's radius is in quarters of a pixel
#define FRAME_RADIUS_SUB 4

/// how many colours a drawn frame can come out in, its edge shades among them
#define FRAME_COLOURS 16

/** @brief What kind of shape an entry is. */
typedef enum
{
    FRAME_SHAPE_RECT,   ///< a rectangle, with any of its corners rounded
    FRAME_SHAPE_FILLET, ///< the inside curve of an elbow, a square with a quarter circle cut out
    FRAME_SHAPE_POLY,   ///< a polygon, filled even-odd
    FRAME_SHAPE_MESH,   ///< a grid of equilateral triangles, clipped to the inside of a polygon
    FRAME_SHAPE_GRID,   ///< a grid of squares, clipped to the inside of a polygon
} FrameShapeKind;

/** @brief Which corner a radius or a fillet belongs to. */
typedef enum
{
    FRAME_TOP_LEFT,
    FRAME_TOP_RIGHT,
    FRAME_BOTTOM_RIGHT,
    FRAME_BOTTOM_LEFT,
} FrameCorner;

/** @brief A polygon's point, in 1/16ths of a pixel. */
typedef struct
{
    int16_t x;
    int16_t y;
} FramePoint;

/**
 * @brief One shape of a frame, kept to 16 bytes since a frame has dozens of them.
 *
 * Every shape sits in the box x, y, w, h, which for a polygon, a mesh, or a grid is the box around
 * its points. A fillet's quarter circle is as wide as its box. The draw reads a shape straight from
 * its table, so nothing here gets copied out while a frame draws.
 *
 * A polygon keeps its point count in corner and the index of its first point in radius[0] and
 * radius[1], low byte first. A mesh or a grid keeps its clipping polygon the same way, its lines'
 * spacing in radius[2], and their width in radius[3], both in quarter pixels. A mesh's lines run level
 * and at 60 degrees either way, centred on the screen's top left corner. A grid's run level and
 * upright, with the first of each starting at that corner.
 */
typedef struct
{
    uint8_t kind;      ///< a FrameShapeKind
    uint8_t colour;    ///< an index into the theme's colours, where 0 is always black
    uint8_t corner;    ///< a fillet's filled FrameCorner, or a polygon's point count
    uint8_t radius[4]; ///< a rectangle's corner radii in FrameCorner order, in quarter pixels
    int16_t x, y, w, h;
} FrameShape;

// the packed tables hold shapes byte for byte as the host lays them out, so the watch has to agree
_Static_assert(sizeof(FrameShape) == 16, "a shape is packed as 16 bytes");
_Static_assert(sizeof(FramePoint) == 4, "a point is packed as 4 bytes");

/** @brief A frame's shapes, and the polygon points they use. */
typedef struct
{
    const FrameShape *shapes;
    const FramePoint *points; ///< NULL when the frame has no polygons
    uint8_t count;            ///< how many shapes, at most 255
} FrameArt;

/** @brief Where a frame is drawn to, and the colour table it ends up with. */
typedef struct
{
    /// takes each row as it is drawn, from the top, as a palette index for each pixel
    void (*row)(void *out, int row, const uint8_t *indexes);
    void *out;                      ///< handed to row
    int16_t width;                  ///< in pixels
    int16_t height;                 ///< in pixels
    uint8_t palette[FRAME_COLOURS]; ///< filled in with the colours used, as GColor8 argb values
    uint8_t palette_count;          ///< how many of them are in use, or 0 when the frame didn't draw
} FrameTarget;

/**
 * @brief Draws a frame in 16 colours, a row at a time.
 *
 * It hands over each row as it goes, giving a colour the next free slot in the colour table when it
 * first turns up.
 *
 * It stops with no colour table when the heap is too short, when a colour past the sixteenth turns up,
 * or when one row crosses more than 96 polygon edges. tools/frame-render/pack.c draws every frame this
 * way and refuses one that stops, so only the heap can stop a packed frame.
 *
 * @param art The shapes, in the order they paint.
 * @param colours The colour for each index a shape names, as GColor8 argb values. Index 0 is black.
 * @param mirror Whether to flip the frame left to right.
 * @param target Where to draw, which also receives the colour table.
 */
void frame_raster_draw(const FrameArt *art, const uint8_t *colours, bool mirror, FrameTarget *target);
