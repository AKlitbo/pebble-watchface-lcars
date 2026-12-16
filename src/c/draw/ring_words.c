/**
 * @file ring_words.c
 * @brief Words that turn with the ring of a round frame.
 *
 * tools/ring-letters packs the outlines and says how the resource is laid out.
 *
 * @ingroup watchface-lcars
 */
#include "ring_words.h"

#ifdef PBL_ROUND

#include "theme/theme.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

// these match tools/ring-letters/pack-ring-letters.ts
#define FIRST_LETTER ' '
#define LAST_LETTER 'Z'
#define LETTER_UNITS 200
#define LETTER_ORIGIN_X 20
#define LETTER_ORIGIN_Y 40

/// how tall Antonio's capitals are, in the outlines' units
#define LETTER_CAP 172

/// a place on the screen is kept in 1/16ths of a pixel while a letter is worked out
#define SUB 16

/// each pixel is split into this many points each way to find how much of it a letter covers
#define SAMPLES 4

/// the most times a row can cross one letter's outlines. @ crosses the most, and takes 8
#define CROSSINGS_MAX 16

/// the longest word, STARDATE and the widest date format
#define TEXT_MAX 40

/// how many paints a word short of some letters waits before it is tried again. that is about once an
/// animation, or ten minutes on a face that only repaints with the clock
#define RETRY_PAINTS 10

/** @brief A word as it was last drawn. */
typedef struct
{
    char text[TEXT_MAX];
    RingPlace place;
    GRect box;      ///< the pixels it covers, on the screen
    uint8_t *cover; ///< how much of each is covered, 0 to 3, four to a byte, or NULL for nothing to draw
    bool made;      ///< whether cover is for this text and place, whole or not
    uint8_t wait;   ///< paints until a word short of some letters is tried again, or 0 for a whole one
} Word;

static Word s_words[RING_WORD_COUNT];

/** @brief One letter's outlines, read from the resource. */
typedef struct
{
    uint8_t *block;        ///< the letter's bytes as packed
    uint8_t outlines;      ///< how many outlines it has
    const uint8_t *counts; ///< how many points are in each
    const uint8_t *points; ///< the points, x then y
    int total;             ///< how many points in all
} Letter;

/** @brief Where a character starts in the resource, and how long it is. */
static bool letter_range(ResHandle letters, char character, uint32_t *at, size_t *length)
{
    if (character < FIRST_LETTER || character > LAST_LETTER)
    {
        return false;
    }

    int index = character - FIRST_LETTER;
    uint8_t starts[4] = {0};
    size_t wanted = character == LAST_LETTER ? 2 : 4;

    if (resource_load_byte_range(letters, index * 2, starts, wanted) != wanted)
    {
        return false;
    }

    *at = starts[0] | (starts[1] << 8);
    *length = (character == LAST_LETTER ? resource_size(letters) : (size_t)(starts[2] | (starts[3] << 8))) - *at;
    return true;
}

/** @brief How wide a character is, in the outlines' units, or 0 for one the resource doesn't hold. */
static int letter_width(ResHandle letters, char character)
{
    uint32_t at;
    size_t length;
    uint8_t width = 0;

    if (letter_range(letters, character, &at, &length))
    {
        resource_load_byte_range(letters, at, &width, 1);
    }

    return width;
}

/** @brief How wide a word is, in the outlines' units. */
static int word_width(ResHandle letters, const char *text)
{
    int width = 0;

    for (const char *next = text; *next; next++)
    {
        width += letter_width(letters, *next);
    }

    return width;
}

/**
 * @brief Loads a character's outlines.
 *
 * @param letters The resource.
 * @param character The character.
 * @param out Filled in with them. Its block is NULL for one with none, such as a space, and the caller
 * frees it otherwise.
 * @return False when the heap had no room for them.
 */
static bool load_letter(ResHandle letters, char character, Letter *out)
{
    Letter letter = {0};
    uint32_t at;
    size_t length;

    if (!letter_range(letters, character, &at, &length) || length <= 2)
    {
        *out = letter;
        return true;
    }

    letter.block = malloc(length);

    if (!letter.block || resource_load_byte_range(letters, at, letter.block, length) != length)
    {
        free(letter.block);
        *out = (Letter){0};
        return false;
    }

    letter.outlines = letter.block[1];
    letter.counts = letter.block + 2;
    letter.points = letter.counts + letter.outlines;

    for (int outline = 0; outline < letter.outlines; outline++)
    {
        letter.total += letter.counts[outline];
    }

    *out = letter;
    return true;
}

/** @brief A division that rounds down for a number below zero too. */
static int floor_div(int number, int by)
{
    return number >= 0 ? number / by : -((by - 1 - number) / by);
}

/**
 * @brief Finds where one line across the screen crosses a letter's outlines, from left to right.
 *
 * @param letter The letter.
 * @param placed Its points on the screen, in 1/16ths of a pixel.
 * @param y The line.
 * @param crossings Filled with each crossing's x.
 * @return How many there are.
 */
static int find_crossings(const Letter *letter, const GPoint *placed, int y, int16_t crossings[CROSSINGS_MAX])
{
    int found = 0;
    int first = 0;

    for (int outline = 0; outline < letter->outlines; outline++)
    {
        int count = letter->counts[outline];

        for (int index = 0; index < count && found < CROSSINGS_MAX; index++)
        {
            GPoint from = placed[first + index];
            GPoint to = placed[first + (index + 1) % count];

            if ((from.y <= y) == (to.y <= y))
            {
                continue;
            }

            int x = from.x + (y - from.y) * (to.x - from.x) / (to.y - from.y);
            int at = found++;

            for (; at > 0 && crossings[at - 1] > x; at--)
            {
                crossings[at] = crossings[at - 1];
            }

            crossings[at] = (int16_t)x;
        }

        first += count;
    }

    return found;
}

/**
 * @brief Adds one letter to a word's picture.
 *
 * @param word The word, whose box the letter sits inside.
 * @param letter The letter.
 * @param placed Its points on the screen, in 1/16ths of a pixel.
 * @param hits A byte for each column of the word's box, used as it goes.
 */
static void add_letter(Word *word, const Letter *letter, const GPoint *placed, uint8_t *hits)
{
    int top = INT16_MAX;
    int bottom = INT16_MIN;

    for (int index = 0; index < letter->total; index++)
    {
        top = placed[index].y < top ? placed[index].y : top;
        bottom = placed[index].y > bottom ? placed[index].y : bottom;
    }

    int width = word->box.size.w;
    int stride = (width + 3) / 4;
    int first_row = floor_div(top, SUB) - word->box.origin.y;
    int last_row = floor_div(bottom, SUB) - word->box.origin.y;

    first_row = first_row < 0 ? 0 : first_row;
    last_row = last_row >= word->box.size.h ? word->box.size.h - 1 : last_row;

    for (int row = first_row; row <= last_row; row++)
    {
        memset(hits, 0, width);

        for (int sample = 0; sample < SAMPLES; sample++)
        {
            int16_t crossings[CROSSINGS_MAX];
            int y = (word->box.origin.y + row) * SUB + sample * SUB / SAMPLES + SUB / SAMPLES / 2;
            int found = find_crossings(letter, placed, y, crossings);

            for (int pair = 0; pair + 1 < found; pair += 2)
            {
                // the points a row is sampled at sit SUB / SAMPLES apart, so each end of the run lands on one
                int step = SUB / SAMPLES;
                int left = word->box.origin.x * SUB + step / 2;
                int from = -floor_div(left - crossings[pair], step);
                int to = -floor_div(left - crossings[pair + 1], step);

                from = from < 0 ? 0 : from;
                to = to > width * SAMPLES ? width * SAMPLES : to;

                for (int point = from; point < to; point++)
                {
                    hits[point / SAMPLES]++;
                }
            }
        }

        uint8_t *cover = word->cover + row * stride;

        for (int column = 0; column < width; column++)
        {
            int level = (hits[column] * 3 + SAMPLES * SAMPLES / 2) / (SAMPLES * SAMPLES);
            int shift = column % 4 * 2;

            // two letters never overlap, so a pixel they both touch takes whichever covers more of it
            if (level > ((cover[column / 4] >> shift) & 3))
            {
                cover[column / 4] = (uint8_t)((cover[column / 4] & ~(3 << shift)) | (level << shift));
            }
        }
    }
}

/**
 * @brief Puts a letter's points on the ring.
 *
 * @param letter The letter.
 * @param place The word's place.
 * @param size The word's font size.
 * @param along How far the letter's middle is from the word's, in 1/16ths of a pixel.
 * @param placed Filled with the points on the screen, in 1/16ths of a pixel.
 */
static void place_letter(const Letter *letter, RingPlace place, int size, int along, GPoint *placed)
{
    int radius = place.radius * SUB / 10;
    int32_t middle = DEG_TO_TRIGANGLE(place.degrees);

    // in the lower half a word runs the other way round, with its feet at the rim
    int way = sin_lookup(middle) > 0 ? -1 : 1;

    // a whole turn is TRIG_MAX_ANGLE, so a length along the ring over its radius is this much of one
    int32_t angle = middle + way * along * (TRIG_MAX_ANGLE * 100 / 628) / radius;
    int32_t up_x = way * cos_lookup(angle);
    int32_t up_y = way * sin_lookup(angle);
    int centre_x = PBL_DISPLAY_WIDTH * SUB / 2 + cos_lookup(angle) * radius / TRIG_MAX_RATIO;
    int centre_y = PBL_DISPLAY_HEIGHT * SUB / 2 + sin_lookup(angle) * radius / TRIG_MAX_RATIO;
    int half = letter->block[0];

    for (int index = 0; index < letter->total; index++)
    {
        // from the middle of the letter, in half units so an odd width keeps its middle
        int right = (letter->points[index * 2] - LETTER_ORIGIN_X) * 2 - half;
        int up = (letter->points[index * 2 + 1] - LETTER_ORIGIN_Y) * 2 - LETTER_CAP;
        int32_t dx = right * size * SUB / 2;
        int32_t dy = up * size * SUB / 2;

        placed[index] = GPoint(centre_x + (int)((-up_y / 16 * (dx / 16) + up_x / 16 * (dy / 16)) / (TRIG_MAX_RATIO / 256 * LETTER_UNITS)),
                               centre_y + (int)((up_x / 16 * (dx / 16) + up_y / 16 * (dy / 16)) / (TRIG_MAX_RATIO / 256 * LETTER_UNITS)));
    }
}

/// how many places along a word its box is worked out from
#define BOX_STEPS 8

/**
 * @brief The box a word can't reach out of.
 *
 * @param place The word's place.
 * @param length Its length along the ring, in 1/16ths of a pixel.
 * @param size Its font size.
 * @return The box, cut to the screen.
 */
static GRect word_box(RingPlace place, int length, int size)
{
    int left = INT16_MAX, top = INT16_MAX, right = INT16_MIN, bottom = INT16_MIN;
    int32_t middle = DEG_TO_TRIGANGLE(place.degrees);
    int32_t sweep = length * (TRIG_MAX_ANGLE * 100 / 628) / (place.radius * SUB / 10);

    // a comma hangs down to six tenths of the size from the middle of the capitals, the furthest any letter goes
    int reach = size * SUB * 6 / 10 + SUB;

    for (int step = 0; step <= BOX_STEPS; step++)
    {
        int32_t angle = middle + sweep * step / BOX_STEPS - sweep / 2;

        for (int side = -1; side <= 1; side += 2)
        {
            int radius = place.radius * SUB / 10 + side * reach;
            int x = PBL_DISPLAY_WIDTH * SUB / 2 + cos_lookup(angle) * radius / TRIG_MAX_RATIO;
            int y = PBL_DISPLAY_HEIGHT * SUB / 2 + sin_lookup(angle) * radius / TRIG_MAX_RATIO;

            left = x < left ? x : left;
            right = x > right ? x : right;
            top = y < top ? y : top;
            bottom = y > bottom ? y : bottom;
        }
    }

    GRect box = GRect(floor_div(left, SUB) - 1, floor_div(top, SUB) - 1, 0, 0);

    box.size = GSize(floor_div(right, SUB) + 2 - box.origin.x, floor_div(bottom, SUB) + 2 - box.origin.y);
    grect_clip(&box, &GRect(0, 0, PBL_DISPLAY_WIDTH, PBL_DISPLAY_HEIGHT));
    return box;
}

/**
 * @brief Works out a word's picture from its text and place.
 *
 * @param word The word, with its text and place set and no picture.
 * @return False when the heap ran short, which can leave the picture missing or short of some letters.
 */
static bool make_word(Word *word)
{
    ResHandle letters = resource_get_handle(RESOURCE_ID_RING_LETTERS);
    int units = word_width(letters, word->text);
    int size = word->place.size;

    // the room along the ring at this radius, in 1/16ths of a pixel
    int room = word->place.span * word->place.radius * SUB / 573;

    while (size > word->place.smallest && units * size * SUB / LETTER_UNITS > room)
    {
        size--;
    }

    int length = units * size * SUB / LETTER_UNITS;

    word->box = word_box(word->place, length, size);

    size_t stride = (word->box.size.w + 3) / 4;
    uint8_t *hits = malloc(word->box.size.w);

    word->cover = calloc(word->box.size.h, stride);

    if (!word->cover || !hits)
    {
        free(word->cover);
        free(hits);
        word->cover = NULL;
        return false;
    }

    bool whole = true;
    int along = -length / 2;

    for (const char *next = word->text; *next; next++)
    {
        int width = letter_width(letters, *next) * size * SUB / LETTER_UNITS;
        Letter letter;
        bool loaded = load_letter(letters, *next, &letter);
        GPoint *placed = letter.block ? malloc(sizeof(GPoint) * letter.total) : NULL;

        whole = whole && loaded && (placed || !letter.block);

        if (placed)
        {
            place_letter(&letter, word->place, size, along + width / 2, placed);
            add_letter(word, &letter, placed, hits);
        }

        free(placed);
        free(letter.block);
        along += width;
    }

    free(hits);
    return whole;
}

/** @brief A lit block's colour with black or white over a third, two thirds, or all of a pixel. */
static uint8_t inked(uint8_t argb, int level, bool white)
{
    uint8_t out = 0xC0;

    for (int shift = 0; shift < 6; shift += 2)
    {
        out |= (uint8_t)((((argb >> shift) & 3) * (3 - level) + (white ? 3 * level : 0) + 1) / 3 << shift);
    }

    return out;
}

void ring_words_draw(GContext *ctx, RingWord which, const char *text, RingPlace place, bool lit)
{
    Word *word = &s_words[which];
    bool same = word->made && strncmp(word->text, text, TEXT_MAX - 1) == 0 &&
                memcmp(&word->place, &place, sizeof(place)) == 0;

    // a word the heap had no room for all of keeps what it has and is tried again now and then. trying on
    // every paint would read the letters again for each frame of an animation
    bool retry = same && word->wait > 0 && --word->wait == 0;

    if (!same || retry)
    {
        free(word->cover);
        word->cover = NULL;
        snprintf(word->text, sizeof(word->text), "%s", text);
        word->place = place;
        word->made = true;
        word->wait = make_word(word) ? 0 : RETRY_PAINTS;
    }

    GBitmap *screen = word->cover ? graphics_capture_frame_buffer(ctx) : NULL;

    if (!screen)
    {
        return;
    }

    int stride = (word->box.size.w + 3) / 4;

    // the block's colour, read from the screen before the word goes on it
    int32_t angle = DEG_TO_TRIGANGLE(place.degrees);
    int middle_x = PBL_DISPLAY_WIDTH / 2 + cos_lookup(angle) * place.radius / 10 / TRIG_MAX_RATIO;
    int middle_y = PBL_DISPLAY_HEIGHT / 2 + sin_lookup(angle) * place.radius / 10 / TRIG_MAX_RATIO;
    GColor block = {.argb = gbitmap_get_data_row_info(screen, middle_y).data[middle_x]};
    bool white = gcolor_equal(ink_on(block), GColorWhite);

    for (int row = 0; row < word->box.size.h; row++)
    {
        GBitmapDataRowInfo info = gbitmap_get_data_row_info(screen, word->box.origin.y + row);
        const uint8_t *cover = word->cover + row * stride;

        for (int column = 0; column < word->box.size.w; column++)
        {
            int level = (cover[column / 4] >> (column % 4 * 2)) & 3;
            int x = word->box.origin.x + column;

            if (level == 0 || x < info.min_x || x > info.max_x)
            {
                continue;
            }

            if (lit)
            {
                info.data[x] = inked(info.data[x], level, white);
            }
            else if (level > 1)
            {
                // dark grey has no shade between it and black, so a pixel is one or the other
                info.data[x] = GColorDarkGrayARGB8;
            }
        }
    }

    graphics_release_frame_buffer(ctx, screen);
}

void ring_words_clear(void)
{
    for (int which = 0; which < RING_WORD_COUNT; which++)
    {
        free(s_words[which].cover);
        s_words[which] = (Word){0};
    }
}

/** @} */

#endif
