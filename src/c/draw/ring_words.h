/**
 * @file ring_words.h
 * @brief Words that turn with the ring of a round frame.
 *
 * The SDK only draws text level, so these come from Antonio's letter outlines in a resource of their own.
 * Each word is worked out once into a small picture of how much of each pixel it covers, and kept until
 * its text, size, or place changes, so most repaints only copy it to the screen.
 *
 * @ingroup watchface-lcars
 */
#pragma once

#include <pebble.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

/** @brief The words a ring can hold. Each keeps the picture of what it last drew. */
typedef enum
{
    RING_WORD_DATE,
    RING_WORD_LEFT,      ///< what the left gauge shows, such as PWR
    RING_WORD_LEFT_PCT,  ///< the left gauge's reading
    RING_WORD_RIGHT,     ///< what the right gauge shows
    RING_WORD_RIGHT_PCT, ///< the right gauge's reading
    RING_WORD_LINK,
    RING_WORD_QUIET,
    RING_WORD_HOUR,      ///< the number on Orbit's hour block
    RING_WORD_MINUTE,    ///< the number on its minute block
    RING_WORD_COUNT,
} RingWord;

/** @brief Where a word sits on the ring. */
typedef struct
{
    int16_t degrees; ///< the middle of the word, clockwise from three o'clock
    int16_t span;    ///< how many degrees of the ring it has, which its size steps down to fit
    int16_t radius;  ///< from the middle of the screen to the middle of its capitals, in tenths of a pixel
    uint8_t size;    ///< its font size, the biggest it may take
    uint8_t smallest; ///< the size it stops stepping down at
} RingPlace;

/**
 * @brief Draws a word along the ring. In the lower half its feet point at the rim, so it never reads
 * upside down.
 *
 * @param ctx The graphics context.
 * @param word Which word it is.
 * @param text What it says, in capitals. A character past Z is left out.
 * @param place Where it goes.
 * @param lit True for black or white on the lit block under it, whichever reads, or false for grey on black.
 */
void ring_words_draw(GContext *ctx, RingWord word, const char *text, RingPlace place, bool lit);

/** @brief Frees every word's picture, for a change of layout and for closing the face. */
void ring_words_clear(void);

/** @} */
