/**
 * @file ops_quotes.c
 * @brief The stock and crypto readouts, shared by the single readouts here and the bigger panels in
 * widgets/panels.c.
 *
 * @ingroup watchface-lcars
 */
#include "ops/ops_quotes.h"

#include <stdio.h>
#include <string.h>

#include "draw/fonts.h"
#include "io/stores/crypto_store.h"
#include "io/stores/stock_store.h"
#include "text/number_format.h"
#include "text/text_case.h"
#include "ui/fonts.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

#define QUOTE_CENTS 2        ///< The places a price of a dollar or more keeps
#define QUOTE_SIGNIFICANT 5  ///< The significant digits a price under a dollar keeps
#define QUOTE_SHORT_W 7      ///< The characters a price takes on a panel with little room
#define QUOTE_SHORT_WHOLE 5  ///< The whole digits at which a price on a panel with little room drops its places
#define QUOTE_SHORT_SIGNIFICANT 2  ///< The significant digits a price under a cent keeps on a panel with little room
#define QUOTE_GLYPH_H 6      ///< The single readout's trend triangle, 11 wide in its 14 wide glyph box

// the narrowest single readout beside a glyph, Klingon and Romulan Engineering's, less the 2px the
// engine keeps spare, so a status word cut to this fits every layout at Antonio 12
#define QUOTE_WORD_W 46

/** @brief One quote as the blink last saw it. */
typedef struct
{
    char   symbol[STOCK_SYMBOL_LEN]; ///< The ticker, or the status word for a failed quote
    int8_t trend;                    ///< 1 rising, -1 falling, 0 flat or failed
    bool   ok;                       ///< Whether it was a live quote
} QuoteMark;

/** @brief A store's quotes as the blink last saw them. */
typedef struct
{
    uint8_t   count;                 ///< How many quotes the store held
    QuoteMark mark[STOCK_SLOTS_MAX]; ///< Each one, filled up to count and zeroed past it
} QuoteMarks;

static QuoteMarks s_marks[OPS_QUOTES_COUNT];

const StockSlot *ops_quote_slot(OpsQuotes quotes, uint8_t index)
{
    return quotes == OPS_QUOTES_CRYPTO ? crypto_store_slot(index) : stock_store_slot(index);
}

void ops_quote_symbol(const StockSlot *slot, char *out, size_t n)
{
    snprintf(out, n, "%s", slot->symbol);
    text_to_upper(out);
}

/**
 * @brief How many digits a number has, so 0 has one.
 *
 * @param magnitude The number.
 * @return Its digits.
 */
static int digits_of(unsigned magnitude)
{
    int digits = 1;

    while (magnitude >= 10)
    {
        magnitude /= 10;
        digits++;
    }

    return digits;
}

/**
 * @brief How many digits a quote's price has before the point.
 *
 * @param slot The quote.
 * @return The whole digits, 1 for a price under a dollar.
 */
static int whole_digits(const StockSlot *slot)
{
    unsigned magnitude = slot->price_cents < 0 ? 0u - (unsigned)slot->price_cents : (unsigned)slot->price_cents;
    int digits = digits_of(magnitude);

    return digits > slot->places ? digits - slot->places : 1;
}

void ops_quote_price(const StockSlot *slot, char *out, size_t n, size_t width)
{
    unsigned magnitude = slot->price_cents < 0 ? 0u - (unsigned)slot->price_cents : (unsigned)slot->price_cents;
    int digits = digits_of(magnitude);
    int whole = whole_digits(slot);
    int keep = slot->places;

    if (digits > slot->places)
    {
        // a dollar or more reads in cents, which is all a crypto price that size needs too
        keep = keep < QUOTE_CENTS ? keep : QUOTE_CENTS;
    }
    else if (digits > QUOTE_SIGNIFICANT)
    {
        // under a dollar the leading zeros are not in the number, so its digits are the significant ones
        keep -= digits - QUOTE_SIGNIFICANT;
    }

    size_t needed = (size_t)((slot->price_cents < 0 ? 1 : 0) + whole + (keep > 0 ? 1 + keep : 0));

    fmt_scaled(out, n, slot->price_cents, slot->places, width < needed ? width : needed);
}

void ops_quote_price_short(const StockSlot *slot, char *out, size_t n)
{
    if (whole_digits(slot) >= QUOTE_SHORT_WHOLE)
    {
        // a width of one is narrower than any price, and fmt_scaled never cuts the whole part, so it
        // drops every place and keeps the whole part as it is
        ops_quote_price(slot, out, n, 1);
        return;
    }

    unsigned magnitude = slot->price_cents < 0 ? 0u - (unsigned)slot->price_cents : (unsigned)slot->price_cents;
    int zeros = slot->places - digits_of(magnitude);
    size_t width = QUOTE_SHORT_W;

    if (zeros > 0)
    {
        // a coin worth a sliver of a cent would cut to all zeros at the usual width
        // so it keeps its leading zeros and two digits past them, and the readout steps its font down to fit
        size_t needed = (size_t)(2 + zeros + QUOTE_SHORT_SIGNIFICANT);
        width = needed > width ? needed : width;
    }

    ops_quote_price(slot, out, n, width);
}

void ops_quote_change(const StockSlot *slot, char *out, size_t n)
{
    fmt_pct_signed(out, n, slot->change_pct);
}

void ops_quote_draw_trend(GContext *ctx, GPoint centre, int height, int change, GColor color)
{
    if (change == 0 || height < 1)
    {
        return;
    }

    int top = centre.y - height / 2;

    graphics_context_set_stroke_color(ctx, color);

    for (int row = 0; row < height; row++)
    {
        // the point is the narrow row, at the top for a rise and the foot for a fall
        int half = change > 0 ? row : height - 1 - row;

        graphics_draw_line(ctx, GPoint(centre.x - half, top + row), GPoint(centre.x + half, top + row));
    }
}

bool ops_quotes_turned(OpsQuotes quotes)
{
    QuoteMarks now;
    memset(&now, 0, sizeof(now));

    for (uint8_t index = 0; index < STOCK_SLOTS_MAX; index++)
    {
        const StockSlot *slot = ops_quote_slot(quotes, index);

        if (!slot)
        {
            break;
        }

        QuoteMark *mark = &now.mark[index];

        snprintf(mark->symbol, sizeof(mark->symbol), "%s", slot->symbol);
        mark->ok = slot->ok;
        mark->trend = !slot->ok ? 0 : (slot->change_pct > 0 ? 1 : (slot->change_pct < 0 ? -1 : 0));
        now.count = (uint8_t)(index + 1);
    }

    // both copies are zeroed past what they fill, so the whole of each compares
    bool turned = memcmp(&now, &s_marks[quotes], sizeof(now)) != 0;

    s_marks[quotes] = now;
    return turned;
}

// --- the single readouts ---

/**
 * @brief A status word cut from the end until it fits the narrowest single readout at Antonio 12,
 * the smallest size the readout steps down to.
 *
 * The fonts carry no ellipsis, so a word the engine had to trail one onto would show a box. A word cut
 * here shows its first letters instead.
 *
 * @param text The word, cut in place.
 */
static void fit_word(char *text)
{
    GFont font = fonts_get(FONT_ANTONIO_12);
    size_t len = strlen(text);

    while (len > 1 && graphics_text_layout_get_content_size(text, font, GRect(0, 0, 200, 40), GTextOverflowModeFill,
                                                            GTextAlignmentLeft).w > QUOTE_WORD_W)
    {
        text[--len] = '\0';
    }

    while (len > 1 && text[len - 1] == ' ')
    {
        text[--len] = '\0';
    }
}

/**
 * @brief The single readout's word: the first quote's ticker, or the store's own word with no live
 * quote to name.
 *
 * @param quotes Which store.
 * @param buffer Where the ticker is kept, so the word outlives the call.
 * @param n The buffer's size.
 * @param word The store's word, STCK or CRPT.
 * @return The word to show.
 */
static const char *quote_label(OpsQuotes quotes, char *buffer, size_t n, const char *word)
{
    const StockSlot *slot = ops_quote_slot(quotes, 0);

    if (!slot || !slot->ok)
    {
        return word;
    }

    ops_quote_symbol(slot, buffer, n);
    return buffer;
}

/**
 * @brief The single readout's value: the first quote's price, its status word, or two dashes for none.
 *
 * @param quotes Which store.
 * @param out Output buffer.
 * @param n Buffer size.
 */
static void quote_text(OpsQuotes quotes, char *out, size_t n)
{
    const StockSlot *slot = ops_quote_slot(quotes, 0);

    if (!slot)
    {
        snprintf(out, n, "--");
        return;
    }

    if (!slot->ok)
    {
        ops_quote_symbol(slot, out, n);
        fit_word(out);
        return;
    }

    ops_quote_price_short(slot, out, n);
}

/**
 * @brief The single readout's glyph: the first quote's trend triangle, and nothing without a live quote.
 *
 * @param quotes Which store.
 * @param ctx The graphics context.
 * @param box The glyph's box.
 * @param color The triangle's colour.
 */
static void quote_glyph(OpsQuotes quotes, GContext *ctx, GRect box, GColor color)
{
    const StockSlot *slot = ops_quote_slot(quotes, 0);

    if (slot && slot->ok)
    {
        ops_quote_draw_trend(ctx, grect_center_point(&box), QUOTE_GLYPH_H, slot->change_pct, color);
    }
}

const char *ops_stock_label(void)
{
    static char s_label[STOCK_SYMBOL_LEN];

    return quote_label(OPS_QUOTES_STOCK, s_label, sizeof(s_label), "STCK");
}

const char *ops_crypto_label(void)
{
    static char s_label[STOCK_SYMBOL_LEN];

    return quote_label(OPS_QUOTES_CRYPTO, s_label, sizeof(s_label), "CRPT");
}

void ops_text_stock(char *out, size_t n)
{
    quote_text(OPS_QUOTES_STOCK, out, n);
}

void ops_text_crypto(char *out, size_t n)
{
    quote_text(OPS_QUOTES_CRYPTO, out, n);
}

void ops_stock_glyph(GContext *ctx, GRect box, GColor color)
{
    quote_glyph(OPS_QUOTES_STOCK, ctx, box, color);
}

void ops_crypto_glyph(GContext *ctx, GRect box, GColor color)
{
    quote_glyph(OPS_QUOTES_CRYPTO, ctx, box, color);
}

/** @} */
