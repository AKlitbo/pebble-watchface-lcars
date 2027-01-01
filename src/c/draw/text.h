/**
 * @file text.h
 * @brief One line of text: how wide it draws, and drawing it in a colour.
 *
 * @ingroup watchface-lcars
 */
#pragma once

#include <pebble.h>

#include "ui/fonts.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

/**
 * @brief How wide some text draws in a box 200 across, which holds any line the face has.
 *
 * The box's height counts. Text too wide for it wraps, and only the lines that fit the height are
 * measured, so a taller box can come back with a different width for a long title. Text in a font too
 * tall for the box measures as nothing.
 *
 * @param text The text.
 * @param font The font.
 * @param tall How tall the box is.
 * @return The width in pixels.
 */
int text_width(const char *text, FontId font, int tall);

/**
 * @brief Draws some text in a colour.
 *
 * @param ctx The graphics context.
 * @param text The text.
 * @param font The font.
 * @param box Its place on the screen.
 * @param align How it sits in that place.
 * @param colour Its colour.
 */
void text_put(GContext *ctx, const char *text, FontId font, GRect box, GTextAlignment align, GColor colour);

/** @} */
