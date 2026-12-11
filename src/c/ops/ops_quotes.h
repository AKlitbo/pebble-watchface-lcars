/**
 * @file ops_quotes.h
 * @brief The stock and crypto readouts: which store a panel reads, how a quote's ticker, price, and
 * change are written, the trend triangle, and whether a quote turned since the last look.
 *
 * Both stores hold the same StockSlot, so every stock panel draws crypto with the same code and is only
 * told which store to read. A slot whose ok is false carries a status word, such as RATE LIMIT, where
 * its ticker would go.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "wire/stock_wire.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

/** @brief Which store a quote panel reads. */
typedef enum
{
    OPS_QUOTES_STOCK,  ///< The stock plugin's watchlist
    OPS_QUOTES_CRYPTO, ///< The crypto pairs alone
    OPS_QUOTES_COUNT,
} OpsQuotes;

#define OPS_QUOTE_TEXT_LEN 16 ///< Room for a quote's price or change, sign and point included

/**
 * @brief One of a store's quotes.
 *
 * @param quotes Which store.
 * @param index Which quote, 0 for the first.
 * @return The quote, or NULL past the ones the store holds.
 */
const StockSlot *ops_quote_slot(OpsQuotes quotes, uint8_t index);

/**
 * @brief A quote's ticker, or its status word for a failed one, in capitals, the only letters most
 * of the face's fonts carry.
 *
 * @param slot The quote.
 * @param out Output buffer.
 * @param n Buffer size.
 */
void ops_quote_symbol(const StockSlot *slot, char *out, size_t n);

/**
 * @brief A quote's price, trimmed to a width.
 *
 * A price of a dollar or more keeps two places, and one under a dollar keeps up to five significant
 * digits, so 0.00001234 reads in full and 0.51234567 reads 0.51235. A price wider than the width
 * loses places from the end, and its whole part is never cut.
 *
 * @param slot The quote.
 * @param out Output buffer.
 * @param n Buffer size.
 * @param width The most characters it can take.
 */
void ops_quote_price(const StockSlot *slot, char *out, size_t n, size_t width);

/**
 * @brief A quote's price for a panel with little room. It drops the places once the whole part reaches
 * five digits, so 98123.45 reads 98123, and otherwise keeps to seven characters. A price under a cent
 * keeps its leading zeros and two digits past them, so 0.00001234 reads 0.000012.
 *
 * @param slot The quote.
 * @param out Output buffer.
 * @param n Buffer size.
 */
void ops_quote_price_short(const StockSlot *slot, char *out, size_t n);

/**
 * @brief A quote's change as a signed percent, such as +1.25%.
 *
 * @param slot The quote.
 * @param out Output buffer.
 * @param n Buffer size.
 */
void ops_quote_change(const StockSlot *slot, char *out, size_t n);

/**
 * @brief Draws a filled triangle pointing up for a rise or down for a fall, and nothing for no change.
 *
 * It is drawn a row at a time, so it costs no path. Each row is a pixel wider on each side than the
 * one before, so the triangle is twice its height less one wide.
 *
 * @param ctx The graphics context.
 * @param centre Where its middle goes.
 * @param height How many rows tall it is.
 * @param change The change, read only for its sign.
 * @param color Its colour.
 */
void ops_quote_draw_trend(GContext *ctx, GPoint centre, int height, int change, GColor color);

/**
 * @brief Remembers each of a store's quotes, and says whether any turned since the last look.
 *
 * A quote turns when it starts rising or falling, when its status word comes or goes or changes, or
 * when another ticker takes its place. A refresh that only moves the price reads as false, so a panel
 * does not blink on every update.
 *
 * @param quotes Which store.
 * @return True when a quote turned.
 */
bool ops_quotes_turned(OpsQuotes quotes);

// --- the single readouts' catalogue hooks ---

/** @brief The first stock's ticker, or STCK for none or a failed one. */
const char *ops_stock_label(void);

/** @brief The first crypto pair, or CRPT for none or a failed one. */
const char *ops_crypto_label(void);

/**
 * @brief The first stock's price, its status word cut to fit, or two dashes for none.
 *
 * @param out Output buffer.
 * @param n Buffer size.
 */
void ops_text_stock(char *out, size_t n);

/**
 * @brief The first crypto pair's price, its status word cut to fit, or two dashes for none.
 *
 * @param out Output buffer.
 * @param n Buffer size.
 */
void ops_text_crypto(char *out, size_t n);

/**
 * @brief The first stock's trend triangle, as the single readout's glyph.
 *
 * @param ctx The graphics context.
 * @param box The glyph's box.
 * @param color The colour the readings take.
 */
void ops_stock_glyph(GContext *ctx, GRect box, GColor color);

/**
 * @brief The first crypto pair's trend triangle, as the single readout's glyph.
 *
 * @param ctx The graphics context.
 * @param box The glyph's box.
 * @param color The colour the readings take.
 */
void ops_crypto_glyph(GContext *ctx, GRect box, GColor color);

/** @} */
