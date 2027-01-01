/**
 * @file ring_labels.h
 * @brief The words that turn with the ring of a round frame, drawn by the framework's ring words.
 *
 * Each label keeps the picture of what it last drew, and a word too long for its place steps down a size
 * until it fits or reaches the smallest the place allows.
 *
 * @ingroup watchface-lcars
 */
#pragma once

#include <pebble.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

/** @brief The words a ring can hold. */
typedef enum
{
    RING_LABEL_DATE,
    RING_LABEL_LEFT,      ///< what the left gauge shows, such as PWR
    RING_LABEL_LEFT_PCT,  ///< the left gauge's reading
    RING_LABEL_RIGHT,     ///< what the right gauge shows
    RING_LABEL_RIGHT_PCT, ///< the right gauge's reading
    RING_LABEL_LINK,
    RING_LABEL_QUIET,
    RING_LABEL_HOUR,      ///< the number on Orbit's hour block
    RING_LABEL_MINUTE,    ///< the number on its minute block
    RING_LABEL_COUNT,
} RingLabel;

/** @brief Where a word sits on the ring. */
typedef struct
{
    int16_t degrees;  ///< the middle of the word, clockwise from three o'clock
    int16_t span;     ///< how many degrees of the ring it has, which its size steps down to fit
    int16_t radius;   ///< from the middle of the screen to the middle of its capitals, in tenths of a pixel
    uint8_t size;     ///< its font size, the biggest it may take
    uint8_t smallest; ///< the size it stops stepping down at
} RingLabelPlace;

/**
 * @brief Draws a word along the ring. In the lower half its feet point at the rim, so it never reads
 * upside down.
 *
 * @param ctx The graphics context.
 * @param label Which word it is.
 * @param text What it says, in capitals. A character past Z is left out.
 * @param place Where it goes.
 * @param lit True for black on the lit block under it, or false for dark grey on black.
 */
void ring_labels_draw(GContext *ctx, RingLabel label, const char *text, RingLabelPlace place, bool lit);

/** @brief Frees every word's picture, for a change of layout and for closing the face. */
void ring_labels_clear(void);

/** @} */
