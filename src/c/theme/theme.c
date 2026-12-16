/**
 * @file theme.c
 * @brief Per-theme lookups: the label and panel accent colours each theme draws in.
 */
#include "theme.h"

#include "settings_schema.h"

GColor label_color_for_theme(uint8_t theme)
{
    switch (theme)
    {
        case 4:  // Classic Mono
        case 5:  // Lower Decks Mono
        case 6:  // PADD Mono
        case 8:  // Voyager Mono
            return GColorLightGray;
        case 11: // Borg Replica, the terminal's green
            return GColorMayGreen;
        case 13: // Cardassian Replica, the screens' cyan
            return GColorCyan;
        case 14: // Romulan Replica, the glyphs' green
            return GColorMediumSpringGreen;
        default:
            return GColorChromeYellow;
    }
}

GColor panel_accent_for_theme(uint8_t theme)
{
    switch (theme)
    {
        case 1:  // harvestgold (#FFAA55)
            return GColorRajah;
        case 2:  // night-rain (#5555AA)
            return GColorLiberty;
        case 3:  // tangerine (#FFAA55)
            return GColorRajah;
        case 4:  // Classic Mono (white)
            return GColorWhite;
        case 5:  // Lower Decks Mono (white)
            return GColorWhite;
        case 6:  // PADD Mono (white)
            return GColorWhite;
        case 7:  // Voyager (command gold #FFAA00)
            return GColorChromeYellow;
        case 8:  // Voyager Mono (white)
            return GColorWhite;
        case 9:  // Deep Space Nine (peach)
        case 10: // Defiant (peach)
            return GColorRajah;
        case 11: // Borg Replica (mint)
            return GColorMintGreen;
        case 12: // Klingon Replica (red)
            return GColorRed;
        case 13: // Cardassian Replica (cyan)
            return GColorCyan;
        case 14: // Romulan Replica (green)
            return GColorMediumSpringGreen;
        default: // african-violet (#AAAAFF)
            return GColorBabyBlueEyes;
    }
}

// the two bar colours per theme. they match the frame artwork so a drawn bar sits
// on the same pixels as the chrome around it
// every value is a real Pebble-64 colour because that is all the frame
// stylesheets carry
GColor bar_cap_for_theme(uint8_t theme)
{
    switch (theme)
    {
        case 1:  // Lower Decks
            return GColorRajah;
        case 2:  // PADD
            return GColorCadetBlue;
        case 3:  // Nemesis Blue
            return GColorBlue;
        case 4:  // Classic Mono
            return GColorDarkGray;
        case 5:  // Lower Decks Mono
            return GColorWhite;
        case 6:  // PADD Mono
            return GColorDarkGray;
        case 7:  // Voyager
            return GColorBlueMoon;
        case 8:  // Voyager Mono
            return GColorDarkGray;
        case 9:  // Deep Space Nine
        case 10: // Defiant
            return GColorRoseVale;
        case 11: // Borg Replica
            return GColorMayGreen;
        case 12: // Klingon Replica
            return GColorOrange;
        case 13: // Cardassian Replica
        case 14: // Romulan Replica
            return GColorRoseVale;
        default: // Classic
            return GColorLavenderIndigo;
    }
}

GColor bar_body_for_theme(uint8_t theme)
{
    switch (theme)
    {
        case 1:  // Lower Decks
            return GColorOrange;
        case 2:  // PADD
            return GColorLiberty;
        case 3:  // Nemesis Blue
            return GColorBlueMoon;
        case 4:  // Classic Mono
            return GColorWhite;
        case 5:  // Lower Decks Mono
            return GColorDarkGray;
        case 6:  // PADD Mono
            return GColorDarkGray;
        case 7:  // Voyager
            return GColorLiberty;
        case 8:  // Voyager Mono
            return GColorLightGray;
        case 9:  // Deep Space Nine
            return GColorPurpureus;
        case 10: // Defiant
            return GColorRajah;
        case 11: // Borg Replica
            return GColorIslamicGreen;
        case 12: // Klingon Replica
            return GColorDarkCandyAppleRed;
        case 13: // Cardassian Replica
            return GColorVividCerulean;
        case 14: // Romulan Replica
            return GColorMayGreen;
        default: // Classic
            return GColorBabyBlueEyes;
    }
}

GColor battery_fill_for_theme(uint8_t theme, int level)
{
    GColor healthy = panel_accent_for_theme(theme);

    // mono themes keep the gauge greyscale. the lit-segment count already shows the
    // charge so the red/amber low-battery warnings would only break the monochrome look
    switch (theme)
    {
        case 4:  // Classic Mono
        case 5:  // Lower Decks Mono
        case 6:  // PADD Mono
        case 8:  // Voyager Mono
            return healthy;
        default:
            break;
    }

    if (level <= 20)
    {
        return GColorRed;
    }

    if (level <= 40)
    {
        return GColorChromeYellow;
    }

    return healthy;
}

GColor ink_on(GColor block)
{
    // how bright each of a channel's four levels is to the eye, out of 100
    static const uint8_t bright[4] = {0, 9, 40, 100};

    // green counts the most and blue the least. under 15 of 100 black has less than 4 to 1 contrast
    int light = 21 * bright[block.r] + 72 * bright[block.g] + 7 * bright[block.b];

    return light < 1500 ? GColorWhite : GColorBlack;
}

/**
 * @brief The colour a Klingon layout's lit LINK or QUIET block takes in a theme, the colour its frames give their blocks.
 *
 * @param theme The theme setting value.
 * @return The block's colour.
 */
static GColor klingon_block_for_theme(uint8_t theme)
{
    switch (theme)
    {
        case 0:
            return GColorOrange;
        case 1:
            return GColorOrange;
        case 2:
            return GColorPictonBlue;
        case 3:
            return GColorOrange;
        case 4:
            return GColorLightGray;
        case 5:
            return GColorLightGray;
        case 6:
            return GColorLightGray;
        case 7:
            return GColorChromeYellow;
        case 8:
            return GColorWhite;
        case 9:
            return GColorRoseVale;
        case 10:
            return GColorMelon;
        case 11:
            return GColorIslamicGreen;
        case 13:
            return GColorMediumSpringGreen;
        case 14:
            return GColorMediumSpringGreen;
        default: // Klingon
            return GColorRed;
    }
}

/**
 * @brief The colour Klingon's hexagon takes in a theme's frames, so what the watch draws on the frame
 * can match it.
 *
 * @param theme The theme setting value.
 * @return The hexagon's colour.
 */
static GColor klingon_frame_for_theme(uint8_t theme)
{
    switch (theme)
    {
        case 0:
            return GColorPictonBlue;
        case 1:
            return GColorChromeYellow;
        case 2:
            return GColorPictonBlue;
        case 3:
            return GColorPictonBlue;
        case 4:
            return GColorLightGray;
        case 5:
            return GColorLightGray;
        case 6:
            return GColorLightGray;
        case 7:
            return GColorLiberty;
        case 8:
            return GColorLightGray;
        case 9:
            return GColorChromeYellow;
        case 10:
            return GColorPurpureus;
        case 11:
            return GColorMintGreen;
        case 13:
            return GColorMelon;
        case 14:
            return GColorVividCerulean;
        default: // Klingon
            return GColorRed;
    }
}

/**
 * @brief The colours the Klingon layouts draw in for a theme. The Klingon theme has its own reds and
 * amber, and every other theme brings the colours it uses on the other layouts.
 *
 * @param theme The theme setting value.
 * @return Its colours.
 */
static CultureColours klingon_colours_for_theme(uint8_t theme)
{
    if (theme == KLINGON_THEME)
    {
        return (CultureColours){
            .word = GColorRed, .rule = GColorRed, .mark = GColorChromeYellow, .clock = GColorChromeYellow,
            .reading = GColorChromeYellow, .lit = GColorOrange, .top = GColorChromeYellow, .unlit = GColorBulgarianRose,
            .block = GColorRed, .off = GColorBulgarianRose, .off_word = GColorDarkCandyAppleRed, .frame = GColorRed,
        };
    }

    // every other theme brings the colours it uses on the other layouts, with the clock in white as there
    GColor body = bar_body_for_theme(theme);
    GColor accent = panel_accent_for_theme(theme);
    // Lower Decks Mono and PADD Mono have a dark grey bar, the same as a dark slat, so theirs light in light
    // grey, which still leaves the white top slat standing out
    GColor lit = gcolor_equal(body, GColorDarkGray) ? GColorLightGray : body;

    return (CultureColours){
        .word = label_color_for_theme(theme), .rule = body, .mark = accent, .clock = GColorWhite,
        .reading = label_color_for_theme(theme), .lit = lit, .top = accent, .unlit = GColorDarkGray,
        .block = klingon_block_for_theme(theme), .off = GColorDarkGray, .off_word = GColorDarkGray,
        .frame = klingon_frame_for_theme(theme),
    };
}

/**
 * @brief The colours the Romulan layouts draw in for a theme. The Romulan theme has its own teals and
 * greens, after frame/romulan/romulan.css. Every other theme takes its Klingon colours, the way a Romulan
 * frame in that theme takes the theme's Klingon colours.
 *
 * @param theme The theme setting value.
 * @return Its colours.
 */
static CultureColours romulan_colours_for_theme(uint8_t theme)
{
    if (theme != ROMULAN_THEME)
    {
        return klingon_colours_for_theme(theme);
    }

    return (CultureColours){
        .word = GColorMediumAquamarine, .rule = GColorTiffanyBlue, .mark = GColorIcterine, .clock = GColorWhite,
        .reading = GColorCeleste, .lit = GColorMediumAquamarine, .top = GColorMediumAquamarine,
        .unlit = GColorDarkGreen, .block = GColorCyan, .off = GColorMidnightGreen, .off_word = GColorTiffanyBlue,
        .frame = GColorTiffanyBlue,
    };
}

CultureColours culture_colours_for_theme(Culture culture, uint8_t theme)
{
    // the LCARS layouts draw in their own colours and never ask, so only Romulan's differ from Klingon's
    return culture == CULTURE_ROMULAN ? romulan_colours_for_theme(theme) : klingon_colours_for_theme(theme);
}
