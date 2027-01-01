/**
 * @file panel_parts.h
 * @brief The pieces the big panels are drawn with, shared by panels.c and panel_plugin.c: where a panel's
 * lines sit, its colours, its segmented bar in the frame style's own shape, and lines of text set on the
 * foot of their capitals.
 *
 * A Plugin panel draws with these, so it lands on the same lines and in the same colours as the face's
 * own panels in every frame style.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "ops/ops.h"
#include "ui/fonts.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

#define TEXT_LIFT 1      ///< A value box starts a pixel above the body, the same line the single readouts use
#define PROGRESS_BAR_H 9 ///< The progress bar's height, the same as the daylight bar's
#define WIDE_RIGHT 2     ///< A wide panel's right hand reading or chart stops this far in from the panel's right edge

// on a round watch a full panel keeps further in on both sides, so its last line clears the ring
#ifdef PBL_ROUND
#define CHART_LEFT 7   ///< A full panel's chart starts this far in from the panel's left edge
#define VALUE_RIGHT 5  ///< A full panel's numbers stop this far in from the panel's right edge
#define STATS_X 80     ///< Where a full panel's numbers start, from the panel's left edge, clear of its chart
#define QUOTES_CLEAR 2 ///< The rows a watchlist keeps between its last line and the next bar
#define WIDE_CHART_RIGHT 5 ///< A wide panel's hourly chart stops this far in from the panel's right edge
#else
#define CHART_LEFT 4   ///< A full panel's chart starts this far in from the panel's left edge
#define VALUE_RIGHT 3  ///< A full panel's numbers stop this far in from the panel's right edge
#define STATS_X 78     ///< Where a full panel's numbers start, from the panel's left edge, clear of its chart
#define QUOTES_CLEAR 0 ///< The rows a watchlist keeps between its last line and the next bar
#define WIDE_CHART_RIGHT 2 ///< A wide panel's hourly chart stops this far in from the panel's right edge
#endif

#define STATS_ROW_H 12     ///< One line of numbers
#define STATS_LABEL_DROP 2 ///< Antonio 10 sits higher in its box than Antonio 12, so its label drops to share the line

#define NOTE_SEGMENTS 10 ///< A noted bar's segments when its reading has no units of its own, ten percent each
#define NOTE_SPAN 60     ///< Room a noted bar's segments and gaps share, five pixels a segment like the daylight bar's, which leaves the note room beside the reading

#define TALL_PAD 3        ///< A tall panel keeps its readings this far in from either end of its bar, the single readouts' gap
#define TALL_BIG_FOOT 21  ///< Where the big reading's capitals end, down from the top of the body
#define TALL_SUB_FOOT 33  ///< Where the line under the big reading ends
#ifdef PBL_ROUND
#define TALL_BAR_Y 35     ///< The bar's top, down from the top of the body, high enough that its ends clear the ring
#else
#define TALL_BAR_Y 38     ///< The bar's top, down from the top of the body
#endif
#define TALL_GLYPH 14     ///< The glyph beside a reading
#define TALL_SEGMENTS 10  ///< The bar's segments when its reading has no units of its own

/**
 * @brief Where a panel's body sits, under its bar. It runs down to the next row's bar, or to the grid's
 * foot from the last row. A tall panel keeps to its own column, and a wide or full one spans both.
 *
 * @param grid The ops grid.
 * @param slot The slot the panel starts from.
 * @param id The OpsId, for how many rows and columns it fills.
 * @return The body's box.
 */
GRect panels_body(const OpsGrid *grid, int slot, uint8_t id);

/**
 * @brief The colour a big panel's readings take: white, or the theme's reading colour on the Klingon and
 * Romulan layouts.
 *
 * @return The colour.
 */
GColor panels_reading_colour(void);

/**
 * @brief The colour a panel's small words take: the theme's label colour, or the colour of the panels'
 * names on the Klingon and Romulan layouts.
 *
 * @param theme The active theme.
 * @return The colour.
 */
GColor panels_label_colour(uint8_t theme);

/**
 * @brief The colour a lit segment takes, the theme's on the LCARS layouts and the culture's on the others.
 *
 * @param theme The active theme.
 * @return The lit colour.
 */
GColor panels_segment_lit(uint8_t theme);

/**
 * @brief A bar lit as far as it is told, in the layout's own shape: segments on the LCARS layouts,
 * triangles on the Klingon ones, and slanted tiles on the Romulan ones. A wake burst fills it from empty.
 *
 * @param ctx The graphics context.
 * @param x0 The bar's left edge.
 * @param y The bar's top.
 * @param span Room the segments and the gaps between them share.
 * @param segments How many segments the bar's reading counts in.
 * @param lit How far the bar is lit, in hundredths of a segment.
 * @param lit_color The lit part's colour.
 */
void panels_segments(GContext *ctx, int x0, int y, int span, int segments, int lit, GColor lit_color);

/**
 * @brief How far down its box a font's capitals end, so readings in different sizes can share a line.
 *
 * @param font The font.
 * @return The rows from the top of the box to the foot of the capitals.
 */
int panels_cap_foot(FontId font);

/**
 * @brief Draws a line of text with the foot of its capitals on a line.
 *
 * @param ctx The graphics context.
 * @param text The text.
 * @param font Its font.
 * @param span Where it may run across. Only its x and width are read.
 * @param foot Where its capitals end.
 * @param align How it sits in the span.
 * @param color Its colour.
 */
void panels_put_on_line(GContext *ctx, const char *text, FontId font, GRect span, int foot, GTextAlignment align,
                        GColor color);

/**
 * @brief The first of a list of fonts, biggest first, some text fits at.
 *
 * @param text The text.
 * @param width The room it has.
 * @param sizes The fonts to try, biggest first.
 * @param count How many there are.
 * @return The font to draw it in, the last one when none fits.
 */
FontId panels_fit(const char *text, int width, const FontId *sizes, int count);

/**
 * @brief Drops characters from the end of some text until it fits.
 *
 * @param text The text, cut in place.
 * @param font The font it is drawn in.
 * @param width The room it has.
 */
void panels_cut_to(char *text, FontId font, int width);

/** @} */
