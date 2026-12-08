/**
 * @file frame_shapes.h
 * @brief The macros every frame table writes its shapes with, in watch pixels.
 *
 * The Starfleet frames are rectangles, rounded rectangles, and the fillets inside their elbows. The
 * Klingon and Romulan frames are polygons, meshes, and grids, each naming its points in a table of
 * its own.
 *
 * Only the computer compiles the tables.
 */
#pragma once

#include "frame_looks.h"

#include <stddef.h>

#include "frame_colours.h"

#define ARRAY_LENGTH(array) (sizeof(array) / sizeof((array)[0]))

// --- the Starfleet shapes ---

/// a length in pixels as a shape keeps it
#define FRAME_PX(v) FRAME_SUBPX(v)

/// a radius in pixels as a shape keeps it
#define FRAME_R(v) ((uint8_t)((v) * FRAME_RADIUS_SUB + 0.5))

/// a rectangle
#define RECT(px, py, pw, ph, paint)                                                                    \
    {.kind = FRAME_SHAPE_RECT, .colour = (paint), .x = FRAME_PX(px), .y = FRAME_PX(py), .w = FRAME_PX(pw), \
     .h = FRAME_PX(ph)}

/// a rectangle with rounded corners, top left first and round clockwise
#define ROUND(px, py, pw, ph, top_left, top_right, bottom_right, bottom_left, paint)                   \
    {.kind = FRAME_SHAPE_RECT, .colour = (paint), .x = FRAME_PX(px), .y = FRAME_PX(py), .w = FRAME_PX(pw), \
     .h = FRAME_PX(ph),                                                                                 \
     .radius = {FRAME_R(top_left), FRAME_R(top_right), FRAME_R(bottom_right), FRAME_R(bottom_left)}}

/// the inside curve of an elbow, a size wide square with its filled corner named
#define FILLET(px, py, size, which, paint)                                                             \
    {.kind = FRAME_SHAPE_FILLET, .colour = (paint), .corner = (which), .x = FRAME_PX(px), .y = FRAME_PX(py), \
     .w = FRAME_PX(size), .h = FRAME_PX(size)}

// --- the Klingon and Romulan shapes ---

/// a point in pixels as a shape keeps it
#define PT(px, py) {FRAME_SUBPX(px), FRAME_SUBPX(py)}

/// a length in quarter pixels, for a mesh's or a grid's spacing and line width
#define QUARTER(v) ((uint8_t)((v) * FRAME_RADIUS_SUB + 0.5))

/// the box from left, top to right, bottom that every point of a shape sits inside
#define BOX(left, top, right, bottom)                                                                  \
    .x = FRAME_SUBPX(left), .y = FRAME_SUBPX(top), .w = FRAME_SUBPX(right) - FRAME_SUBPX(left),         \
    .h = FRAME_SUBPX(bottom) - FRAME_SUBPX(top)

/// a polygon from count points starting at first, inside the box left, top, right, bottom
#define POLY(first, count, left, top, right, bottom, paint)                                            \
    {.kind = FRAME_SHAPE_POLY, .colour = (paint), .corner = (count), .radius = {(first) & 0xFF, (first) >> 8}, \
     BOX(left, top, right, bottom)}

/// a mesh of triangles cell pixels apart and line pixels wide, clipped to a polygon like POLY's
#define MESH(first, count, left, top, right, bottom, cell, line, paint)                                \
    {.kind = FRAME_SHAPE_MESH, .colour = (paint), .corner = (count),                                   \
     .radius = {(first) & 0xFF, (first) >> 8, QUARTER(cell), QUARTER(line)}, BOX(left, top, right, bottom)}

/// a grid of squares like a mesh, the first of its lines each way starting at the screen's corner
#define GRID(first, count, left, top, right, bottom, cell, line, paint)                                \
    {.kind = FRAME_SHAPE_GRID, .colour = (paint), .corner = (count),                                   \
     .radius = {(first) & 0xFF, (first) >> 8, QUARTER(cell), QUARTER(line)}, BOX(left, top, right, bottom)}
