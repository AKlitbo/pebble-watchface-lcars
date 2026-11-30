/**
 * @file theme.h
 * @brief Theme to background-resource and accent-colour mapping.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <pebble.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

/**
 * @brief The baked frame for a theme in a layout, with its rail on either side.
 *
 * @param theme The theme setting value.
 * @param layout The layout setting value, a LcarsLayout.
 * @param rail_right True for the mirrored frame, with its rail down the right.
 * @return The frame's resource id.
 */
uint32_t bg_resource_for(uint8_t theme, uint8_t layout, bool rail_right);

/**
 * @brief Maps the Theme setting to its LCARS label text colour.
 *
 * @param theme The theme setting value.
 * @return The label colour.
 */
GColor label_color_for_theme(uint8_t theme);

/**
 * @brief The theme's top-left cap colour, so painted overlays (e.g. the battery gauge)
 * can match the panel they sit on instead of staying a fixed classic violet.
 *
 * @param theme The theme setting value.
 * @return The accent colour.
 */
GColor panel_accent_for_theme(uint8_t theme);

/**
 * @brief The rounded end-cap colour of the LCARS header bars.
 *
 * The bars are drawn rather than baked, so their two colours come from here instead of from the
 * frame artwork.
 *
 * @param theme The theme setting value.
 * @return The cap colour.
 */
GColor bar_cap_for_theme(uint8_t theme);

/**
 * @brief The long middle colour of the LCARS header bars.
 *
 * @param theme The theme setting value.
 * @return The bar body colour.
 */
GColor bar_body_for_theme(uint8_t theme);

/**
 * @brief The lit-segment colour for the battery gauge at a given charge level.
 *
 * Colour themes warn with red (critical) and amber (low). Mono themes stay greyscale,
 * leaving the lit-segment count to signal charge.
 *
 * @param theme The theme setting value.
 * @param level Battery charge level percentage.
 * @return The fill colour for lit segments.
 */
GColor battery_fill_for_theme(uint8_t theme, int level);

/// The Klingon theme, the first Klingon offers. It shares Klingon Replica's number, which Klingon has no
/// separate frame for
#define KLINGON_THEME 12

/** @brief What the Klingon layouts draw in, besides their frames. */
typedef struct
{
    GColor word;    ///< each panel's and gauge's word
    GColor rule;    ///< the rule beside a panel's word
    GColor mark;    ///< the triangle at the rule's end
    GColor clock;   ///< the clock and its AM/PM
    GColor reading; ///< the readings, the date, and the latitude
    GColor lit;     ///< a lit gauge slat
    GColor top;     ///< the top lit slat
    GColor unlit;   ///< a dark gauge slat
    GColor block;   ///< a lit LINK or QUIET block
    GColor off;     ///< a dark block's outline and word
    GColor frame;   ///< the hexagon round the clock, as the frame draws it
} KlingonColours;

/**
 * @brief The colours the Klingon layouts draw in for a theme. The Klingon theme has its own reds and
 * amber, and every other theme brings the colours it uses on the other layouts.
 *
 * @param theme The theme setting value.
 * @return Its colours.
 */
KlingonColours klingon_colours_for_theme(uint8_t theme);

/** @} */
