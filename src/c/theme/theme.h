/**
 * @file theme.h
 * @brief The label and accent colours each theme draws in.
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

/**
 * @brief The colour text takes on a block: black, or white on one too dark for black to read on, such as
 * dark grey.
 *
 * @param block The block's colour.
 * @return The text's colour.
 */
GColor ink_on(GColor block);

/// The Klingon theme, the first Klingon offers. It shares Klingon Replica's number, which Klingon has no
/// separate frame for
#define KLINGON_THEME 12

/// The Romulan theme, the first Romulan offers. It shares Romulan Replica's number, which Romulan has no
/// separate frame for
#define ROMULAN_THEME 14

/** @brief The look a layout is drawn in, which sets the shapes and colours the watch draws over its frame. */
typedef enum
{
    CULTURE_STARFLEET, ///< LCARS, with bars, pills, and elbows
    CULTURE_KLINGON,   ///< Klingon, with words and rules over the panels in place of bars
    CULTURE_ROMULAN,   ///< Romulan, with Klingon's words and rules, and slanted tiles for marks
} Culture;

/** @brief What a Klingon or Romulan layout draws in, besides its frame. */
typedef struct
{
    GColor word;     ///< each panel's and gauge's word
    GColor rule;     ///< the rule beside a panel's word
    GColor mark;     ///< the mark at the rule's end
    GColor clock;    ///< the clock and its AM/PM
    GColor reading;  ///< the readings, the date, and the latitude
    GColor lit;      ///< a lit gauge slat
    GColor top;      ///< the top lit slat
    GColor unlit;    ///< a dark gauge slat
    GColor block;    ///< a lit LINK or QUIET block
    GColor off;      ///< a dark block's outline
    GColor off_word; ///< a dark block's word
    GColor frame;    ///< the shape round the clock, as the frame draws it
} CultureColours;

/**
 * @brief The colours a culture's layouts draw in for a theme. The Klingon theme has its own reds and
 * amber on the Klingon layouts, and the Romulan theme its own teals and greens on the Romulan ones. Every
 * other theme brings the colours it uses on the Klingon layouts.
 *
 * @param culture The look the layout is drawn in.
 * @param theme The theme setting value.
 * @return Its colours.
 */
CultureColours culture_colours_for_theme(Culture culture, uint8_t theme);

/** @} */
