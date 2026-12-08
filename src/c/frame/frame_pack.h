/**
 * @file frame_pack.h
 * @brief How the packed frame tables are laid out, which tools/frame-render/pack.c writes and the
 * watch reads one look at a time.
 *
 * The tables live as C in src/frames and never get compiled into the watch app, since every frame
 * held in RAM at once leaves too little heap for anything else. npm run gen:frames packs them into
 * resources/data/frames.g.bin instead, and the watch loads only the look it is drawing.
 *
 * Every number is little-endian. The file opens with a header, then one entry for each look, then
 * one for each set of shapes, then the shapes, the points, and the colour lists. A look's colour list
 * starts with how many colours it holds.
 */
#pragma once

#include <stdint.h>

/// the four bytes the file opens with, which change whenever the layout here does
#define FRAME_PACK_MAGIC "LCF1"

/// the magic, the look count and the shape set count as 16 bits each, and where the colour lists start
#define FRAME_PACK_HEADER_BYTES 12

/// a look's shape set as 16 bits, and where its colour list starts among the lists as 16 bits
#define FRAME_PACK_LOOK_BYTES 4

/// where a shape set's shapes and points start, as 32 bits each, then how many of each, as 16 bits
#define FRAME_PACK_ART_BYTES 12

/** @brief Reads a little-endian 16 bit number. */
static inline uint16_t frame_pack_u16(const uint8_t *bytes)
{
    return (uint16_t)(bytes[0] | (bytes[1] << 8));
}

/** @brief Reads a little-endian 32 bit number. */
static inline uint32_t frame_pack_u32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) | ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}
