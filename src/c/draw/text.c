/**
 * @file text.c
 * @brief One line of text: how wide it draws, and drawing it in a colour.
 */
#include "draw/text.h"

int text_width(const char *text, FontId font, int tall)
{
    return graphics_text_layout_get_content_size(text, fonts_get(font), GRect(0, 0, 200, tall), GTextOverflowModeFill,
                                                 GTextAlignmentLeft).w;
}

void text_put(GContext *ctx, const char *text, FontId font, GRect box, GTextAlignment align, GColor colour)
{
    graphics_context_set_text_color(ctx, colour);
    graphics_draw_text(ctx, text, fonts_get(font), box, GTextOverflowModeFill, align, NULL);
}
