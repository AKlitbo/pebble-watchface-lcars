/**
 * @file ops_hrv.c
 * @brief The heart rate variability readings the ops panels show, worked out from the health store's log.
 */
#include "ops_hrv.h"

#include <stdio.h>
#include <time.h>

#include "io/stores/health_store.h"
#include "ops_quotes.h"
#include "settings_schema.h"

#define TREND_H 6 ///< The trend triangle's height, the same as a quote's

void ops_hrv_age(char *out, size_t n, uint32_t at_min)
{
    uint32_t now_min = (uint32_t)time(NULL) / 60;
    uint32_t age = now_min > at_min ? now_min - at_min : 0;

    if (age < 1)
    {
        snprintf(out, n, "NOW");
    }
    else if (age < 60)
    {
        snprintf(out, n, "%luM", (unsigned long)age);
    }
    else
    {
        snprintf(out, n, "%luH", (unsigned long)(age / 60));
    }
}

int ops_hrv_shown(char *after, size_t n)
{
    const HrvLog *log = health_store_hrv_log();
    int ms = health_store_hrv_ms();
    uint32_t at = 0;
    uint8_t flags = 0;

    snprintf(after, n, "MS");

    if (ms >= 0)
    {
        return ms;
    }

    int counted_ms = -1;
    uint32_t counted_at = 0;

    for (int state = 0; state < HRV_STATE_COUNT; state++)
    {
        int state_ms = 0;
        uint32_t state_at = 0;

        if (hrv_log_counts((HrvState)state, (HrvCount)lcars_hrv_count()) &&
            hrv_log_last(log, (HrvState)state, &state_ms, &state_at) && (counted_ms < 0 || state_at > counted_at))
        {
            counted_ms = state_ms;
            counted_at = state_at;
        }
    }

    if (counted_ms >= 0)
    {
        ops_hrv_age(after, n, counted_at);
        return counted_ms;
    }

    if (hrv_log_get(log, 0, &ms, &at, &flags))
    {
        snprintf(after, n, "%s", (flags & HRV_LOG_STATE_MASK) == HRV_STATE_WALKING ? "WLK" : "BSY");
        return ms;
    }

    return -1;
}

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

    write_ms(out, n, ops_hrv_shown(after, sizeof(after)));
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
