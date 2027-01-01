/**
 * @file ring_labels.c
 * @brief The words that turn with the ring of a round frame. See ring_labels.h.
 *
 * The letters come from Antonio, packed by `paf gen lcars-stardate ring-letters` as resources/ring-letters.json
 * lists.
 *
 * @ingroup watchface-lcars
 */
#include "ring_labels.h"

#ifdef PBL_ROUND

#include "ui/ring_letter.h"
#include "ui/ring_words.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

static RingWord s_words[RING_LABEL_COUNT];

void ring_labels_draw(GContext *ctx, RingLabel label, const char *text, RingLabelPlace place, bool lit)
{
    RingWord *word = &s_words[label];

    // asked for at RING_LETTER_UNITS, the length comes back in the outlines' own units, which the fit is worked in
    int units = ring_word_length(word, RESOURCE_ID_RING_LETTERS, text, RING_LETTER_UNITS);

    // the room along the ring at this radius, in 1/16ths of a pixel
    int room = place.span * place.radius * RING_SUB / 573;
    int size = place.size;

    while (size > place.smallest && units * size * RING_SUB / RING_LETTER_UNITS > room)
    {
        size--;
    }

    RingPlace at = {.degrees = place.degrees, .radius = place.radius, .size = (uint8_t)size};

    // the unlit words sit on black, where a pixel a letter covers a third of blends back to black
    ring_word_draw(ctx, word, RESOURCE_ID_RING_LETTERS, text, at, lit ? GColorBlack : GColorDarkGray);
}

void ring_labels_clear(void)
{
    for (int label = 0; label < RING_LABEL_COUNT; label++)
    {
        ring_word_free(&s_words[label]);
    }
}

/** @} */

#endif
