/**
 * @file theme.c
 * @brief Per-theme lookups: the label and panel accent colours each theme draws in.
 */
#include "theme.h"

#include "settings_schema.h"

/** @brief One theme's colours, each one the Pebble-64 colour its frame artwork carries. */
typedef struct
{
    GColor label;  ///< the words in the bars' holder boxes
    GColor accent; ///< the top left cap, which the battery gauge and the lit marks match
    GColor cap;    ///< a header bar's rounded ends
    GColor body;   ///< a header bar's long middle
    GColor block;  ///< a Klingon layout's lit LINK or QUIET block, the colour its frames give their blocks
    GColor frame;  ///< the hexagon in a Klingon layout's frames, so what the watch draws on it can match
} ThemeColours;

// every theme's row, in theme setting order. a bar drawn from here sits on the same pixels as the chrome
// round it
static const ThemeColours s_themes[LCARS_THEME_COUNT] = {
    {GColorChromeYellow, GColorBabyBlueEyes, GColorLavenderIndigo, GColorBabyBlueEyes, GColorOrange, GColorPictonBlue}, // Classic
    {GColorChromeYellow, GColorRajah, GColorRajah, GColorOrange, GColorOrange, GColorChromeYellow}, // Lower Decks
    {GColorChromeYellow, GColorLiberty, GColorCadetBlue, GColorLiberty, GColorPictonBlue, GColorPictonBlue}, // PADD
    {GColorChromeYellow, GColorRajah, GColorBlue, GColorBlueMoon, GColorOrange, GColorPictonBlue}, // Nemesis Blue
    {GColorLightGray, GColorWhite, GColorDarkGray, GColorWhite, GColorLightGray, GColorLightGray}, // Classic Mono
    {GColorLightGray, GColorWhite, GColorWhite, GColorDarkGray, GColorLightGray, GColorLightGray}, // Lower Decks Mono
    {GColorLightGray, GColorWhite, GColorDarkGray, GColorDarkGray, GColorLightGray, GColorLightGray}, // PADD Mono
    {GColorChromeYellow, GColorChromeYellow, GColorBlueMoon, GColorLiberty, GColorChromeYellow, GColorLiberty}, // Voyager
    {GColorLightGray, GColorWhite, GColorDarkGray, GColorLightGray, GColorWhite, GColorLightGray}, // Voyager Mono
    {GColorChromeYellow, GColorRajah, GColorRoseVale, GColorPurpureus, GColorRoseVale, GColorChromeYellow}, // Deep Space Nine
    {GColorChromeYellow, GColorRajah, GColorRoseVale, GColorRajah, GColorMelon, GColorPurpureus}, // Defiant
    {GColorMayGreen, GColorMintGreen, GColorMayGreen, GColorIslamicGreen, GColorIslamicGreen, GColorMintGreen}, // Borg Replica
    {GColorChromeYellow, GColorRed, GColorOrange, GColorDarkCandyAppleRed, GColorRed, GColorRed}, // Klingon Replica
    {GColorCyan, GColorCyan, GColorRoseVale, GColorVividCerulean, GColorMediumSpringGreen, GColorMelon}, // Cardassian Replica
    {GColorMediumSpringGreen, GColorMediumSpringGreen, GColorRoseVale, GColorMayGreen, GColorMediumSpringGreen, GColorVividCerulean}, // Romulan Replica
};

/** @brief A theme's row, with Classic's for a number past the end. */
static const ThemeColours *colours_of(uint8_t theme)
{
    return &s_themes[theme < LCARS_THEME_COUNT ? theme : 0];
}

GColor label_color_for_theme(uint8_t theme)
{
    return colours_of(theme)->label;
}

GColor panel_accent_for_theme(uint8_t theme)
{
    return colours_of(theme)->accent;
}

GColor bar_cap_for_theme(uint8_t theme)
{
    return colours_of(theme)->cap;
}

GColor bar_body_for_theme(uint8_t theme)
{
    return colours_of(theme)->body;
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
    const ThemeColours *colours = colours_of(theme);
    GColor body = colours->body;
    // Lower Decks Mono and PADD Mono have a dark grey bar, the same as a dark slat, so theirs light in light
    // grey, which still leaves the white top slat standing out
    GColor lit = gcolor_equal(body, GColorDarkGray) ? GColorLightGray : body;

    return (CultureColours){
        .word = colours->label, .rule = body, .mark = colours->accent, .clock = GColorWhite,
        .reading = colours->label, .lit = lit, .top = colours->accent, .unlit = GColorDarkGray,
        .block = colours->block, .off = GColorDarkGray, .off_word = GColorDarkGray, .frame = colours->frame,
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
