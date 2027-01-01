/**
 * @file ops_hrv.h
 * @brief The heart rate variability readings the ops panels show, worked out from the health store's log.
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

#include "health/hrv_log.h"

/**
 * @brief The reading in ms, or two dashes with none at all. It is the one health_store_hrv_shown picks
 * under the wearer's HRV Readings setting, so a panel is never blank once a burst has landed.
 */
void ops_text_hrv(char *out, size_t n);

/** @brief Last night's average. */
void ops_text_hrv_night(char *out, size_t n);

/**
 * @brief A heartbeat line, HRV's own glyph, so it reads apart from the heart rate's heart. It goes grey while
 * an older reading stands in for a current one.
 */
void ops_hrv_glyph(GContext *ctx, GRect box, GColor color);

/**
 * @brief A triangle for which side of today's average the reading is on, or nothing when level. An older
 * reading takes the grey heartbeat line.
 */
void ops_hrv_trend_glyph(GContext *ctx, GRect box, GColor color);
