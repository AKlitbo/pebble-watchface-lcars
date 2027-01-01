/**
 * @file ops_hrv.c
 * @brief The heart rate variability readings the ops panels show, worked out from the health store's log.
 */
#include "ops_hrv.h"

#include <stdio.h>

#include "io/stores/health_store.h"
#include "ops_quotes.h"
#include "settings_schema.h"

#define TREND_H 6 ///< The trend triangle's height, the same as a quote's

/** @brief Writes a reading with its unit, or two dashes for none. */
static void write_ms(char *out, size_t n, int ms)
{
    if (ms < 0)
    {
        snprintf(out, n, "--");
        return;
    }

    snprintf(out, n, "%d MS", ms);
}

void ops_text_hrv(char *out, size_t n)
{
    char after[8];

    write_ms(out, n, health_store_hrv_shown((HrvCount)lcars_hrv_count(), after, sizeof(after)));
}

void ops_text_hrv_night(char *out, size_t n)
{
    write_ms(out, n, hrv_log_night_avg(health_store_hrv_log()));
}

void ops_hrv_glyph(GContext *ctx, GRect box, GColor color)
{
    static const GPoint line[] = {{0, 7}, {3, 7}, {5, 2}, {8, 12}, {10, 5}, {11, 7}, {13, 7}};

    // grey while the reading on show is an older one standing in for a current one
    graphics_context_set_stroke_color(ctx, health_store_hrv_ms() < 0 ? GColorDarkGray : color);
    graphics_context_set_stroke_width(ctx, 1);
    graphics_context_set_antialiased(ctx, false);

    for (unsigned i = 1; i < ARRAY_LENGTH(line); i++)
    {
        GPoint from = GPoint(box.origin.x + line[i - 1].x, box.origin.y + line[i - 1].y);
        GPoint to = GPoint(box.origin.x + line[i].x, box.origin.y + line[i].y);

        graphics_draw_line(ctx, from, to);
        graphics_draw_line(ctx, GPoint(from.x, from.y + 1), GPoint(to.x, to.y + 1));
    }

    graphics_context_set_antialiased(ctx, true);
}

void ops_hrv_trend_glyph(GContext *ctx, GRect box, GColor color)
{
    int low = -1;
    int avg = -1;
    int high = -1;
    int ms = health_store_hrv_ms();

    hrv_log_today(health_store_hrv_log(), &low, &avg, &high);

    // an older reading has no side of today's average to be on, so it takes the grey mark instead
    if (ms < 0)
    {
        ops_hrv_glyph(ctx, box, color);
        return;
    }

    if (avg >= 0)
    {
        ops_quote_draw_trend(ctx, grect_center_point(&box), TREND_H, ms - avg, color);
    }
}
