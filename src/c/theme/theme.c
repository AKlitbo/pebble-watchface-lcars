/**
 * @file theme.c
 * @brief Per-theme lookups: the label and panel accent colours each theme draws in.
 */
#include "theme.h"

#include "settings_schema.h"

#if defined(DEV_MODE) && DEV_MODE
#include "dev/dev_probes.h"
#endif

/** @brief One theme's colours, each one the Pebble-64 colour its frame artwork carries. */
typedef struct
{
    GColor label;   ///< the words in the bars' holder boxes
    GColor accent;  ///< the top left cap, which the battery gauge and the lit marks match
    GColor cap;     ///< a header bar's rounded ends
    GColor body;    ///< a header bar's long middle
    GColor block;   ///< a Klingon layout's lit LINK or QUIET block, the colour its frames give their blocks
    GColor frame;   ///< the hexagon in a Klingon layout's frames, so what the watch draws on it can match
    GColor segment; ///< a lit progress segment, the bar's body, or the accent where the body is dark grey
    GColor night;   ///< a lit daylight segment after dark, the bar's end, or light grey where that is dark grey
    GColor past;    ///< a chart's past hours, the bar's body, or light grey where that is white or dark grey
    GColor flash;   ///< a panel header while it blinks, white unless the header is white already
    GColor slat;    ///< a lit gauge slat on a culture's layout, the bar's body, or light grey where that is dark grey
    GColor hour;    ///< Orbit's hour block on a culture's layout, the label, or white where the hour ring is the label's colour
} ThemeColours;

// every theme's row, in theme setting order. a bar drawn from here sits on the same pixels as the chrome
// round it
// the second line of a row is what the panels light and blink in. an unlit segment, a dark slat, and an hour with no
// reading are all dark grey, and the hour now is white, so a lit one that would match those takes a grey
// or the accent instead and still stands out. Orbit's hour block on a culture's layout takes the label's
// colour, or white in the themes whose frame draws the hour ring round it in that colour already
static const ThemeColours s_themes[LCARS_THEME_COUNT] = {
    // Classic
    {GColorChromeYellow, GColorBabyBlueEyes, GColorLavenderIndigo, GColorBabyBlueEyes, GColorOrange, GColorPictonBlue,
     GColorBabyBlueEyes, GColorLavenderIndigo, GColorBabyBlueEyes, GColorWhite, GColorBabyBlueEyes, GColorChromeYellow},
    // Lower Decks
    {GColorChromeYellow, GColorRajah, GColorRajah, GColorOrange, GColorOrange, GColorChromeYellow,
     GColorOrange, GColorRajah, GColorOrange, GColorWhite, GColorOrange, GColorWhite},
    // PADD
    {GColorChromeYellow, GColorLiberty, GColorCadetBlue, GColorLiberty, GColorPictonBlue, GColorPictonBlue,
     GColorLiberty, GColorCadetBlue, GColorLiberty, GColorWhite, GColorLiberty, GColorChromeYellow},
    // Nemesis Blue
    {GColorChromeYellow, GColorRajah, GColorBlue, GColorBlueMoon, GColorOrange, GColorPictonBlue,
     GColorBlueMoon, GColorBlue, GColorBlueMoon, GColorWhite, GColorBlueMoon, GColorChromeYellow},
    // Classic Mono
    {GColorLightGray, GColorWhite, GColorDarkGray, GColorWhite, GColorLightGray, GColorLightGray,
     GColorWhite, GColorLightGray, GColorLightGray, GColorDarkGray, GColorWhite, GColorWhite},
    // Lower Decks Mono
    {GColorLightGray, GColorWhite, GColorWhite, GColorDarkGray, GColorLightGray, GColorLightGray,
     GColorWhite, GColorWhite, GColorLightGray, GColorWhite, GColorLightGray, GColorWhite},
    // PADD Mono
    {GColorLightGray, GColorWhite, GColorDarkGray, GColorDarkGray, GColorLightGray, GColorLightGray,
     GColorWhite, GColorLightGray, GColorLightGray, GColorWhite, GColorLightGray, GColorWhite},
    // Voyager
    {GColorChromeYellow, GColorChromeYellow, GColorBlueMoon, GColorLiberty, GColorChromeYellow, GColorLiberty,
     GColorLiberty, GColorBlueMoon, GColorLiberty, GColorWhite, GColorLiberty, GColorChromeYellow},
    // Voyager Mono
    {GColorLightGray, GColorWhite, GColorDarkGray, GColorLightGray, GColorWhite, GColorLightGray,
     GColorLightGray, GColorLightGray, GColorLightGray, GColorWhite, GColorLightGray, GColorWhite},
    // Deep Space Nine
    {GColorChromeYellow, GColorRajah, GColorRoseVale, GColorPurpureus, GColorRoseVale, GColorChromeYellow,
     GColorPurpureus, GColorRoseVale, GColorPurpureus, GColorWhite, GColorPurpureus, GColorWhite},
    // Defiant
    {GColorChromeYellow, GColorRajah, GColorRoseVale, GColorRajah, GColorMelon, GColorPurpureus,
     GColorRajah, GColorRoseVale, GColorRajah, GColorWhite, GColorRajah, GColorChromeYellow},
    // Borg Replica
    {GColorMayGreen, GColorMintGreen, GColorMayGreen, GColorIslamicGreen, GColorIslamicGreen, GColorMintGreen,
     GColorIslamicGreen, GColorMayGreen, GColorIslamicGreen, GColorWhite, GColorIslamicGreen, GColorMayGreen},
    // Klingon Replica
    {GColorChromeYellow, GColorRed, GColorOrange, GColorDarkCandyAppleRed, GColorRed, GColorRed,
     GColorDarkCandyAppleRed, GColorOrange, GColorDarkCandyAppleRed, GColorWhite, GColorDarkCandyAppleRed, GColorChromeYellow},
    // Cardassian Replica
    {GColorCyan, GColorCyan, GColorRoseVale, GColorVividCerulean, GColorMediumSpringGreen, GColorMelon,
     GColorVividCerulean, GColorRoseVale, GColorVividCerulean, GColorWhite, GColorVividCerulean, GColorCyan},
    // Romulan Replica
    {GColorMediumSpringGreen, GColorMediumSpringGreen, GColorRoseVale, GColorMayGreen, GColorMediumSpringGreen, GColorVividCerulean,
     GColorMayGreen, GColorRoseVale, GColorMayGreen, GColorWhite, GColorMayGreen, GColorMediumSpringGreen},
};

#if defined(DEV_MODE) && DEV_MODE
// the mask walks' probe colours, which only a dev build carries. it needs ThemeColours from above
#include "dev/mask_probes.g.h"
#endif

/** @brief A theme's row, with Classic's for a number past the end, or its probe's on a mask walk step. */
static const ThemeColours *colours_of(uint8_t theme)
{
#if defined(DEV_MODE) && DEV_MODE
    int probe = dev_probe_of(theme);

    if (probe >= 0 && probe < MASK_PROBE_COUNT)
    {
        return &MASK_PROBE_THEMES[probe];
    }
#endif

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

GColor segment_lit_for_theme(uint8_t theme)
{
    return colours_of(theme)->segment;
}

GColor night_lit_for_theme(uint8_t theme)
{
    return colours_of(theme)->night;
}

GColor past_hours_for_theme(uint8_t theme)
{
    return colours_of(theme)->past;
}

GColor bar_flash_for_theme(uint8_t theme)
{
    return colours_of(theme)->flash;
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
            // the panels light in the gauges' orange, and after dark in the rules' red to tell night from day
            .segment = GColorOrange, .night = GColorRed, .past = GColorOrange, .flash = GColorWhite,
            // its frame draws Orbit's hour ring red, so the hour block takes the clock's amber to stand out
            .hour = GColorChromeYellow,
        };
    }

    // every other theme brings the colours it uses on the other layouts, with the clock in white as there
    const ThemeColours *colours = colours_of(theme);

    return (CultureColours){
        .word = colours->label, .rule = colours->body, .mark = colours->accent, .clock = GColorWhite,
        .reading = colours->label, .lit = colours->slat, .top = colours->accent, .unlit = GColorDarkGray,
        .block = colours->block, .off = GColorDarkGray, .off_word = GColorDarkGray, .frame = colours->frame,
        .segment = colours->segment, .night = colours->night, .past = colours->past, .flash = colours->flash,
        .hour = colours->hour,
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
        // the panels light in the gauges' aquamarine, and after dark in the rules' blue to tell night from day
        .segment = GColorMediumAquamarine, .night = GColorTiffanyBlue, .past = GColorMediumAquamarine,
        .flash = GColorWhite, .hour = GColorMediumAquamarine,
    };
}

CultureColours culture_colours_for_theme(Culture culture, uint8_t theme)
{
#if defined(DEV_MODE) && DEV_MODE
    // a probe gives every culture role a colour of its own, rather than one taken from its theme row
    int probe = dev_probe_of(theme);

    if (probe >= 0 && probe < MASK_PROBE_COUNT)
    {
        return MASK_PROBE_CULTURES[probe];
    }
#endif

    // the LCARS layouts draw in their own colours and never ask, so only Romulan's differ from Klingon's
    return culture == CULTURE_ROMULAN ? romulan_colours_for_theme(theme) : klingon_colours_for_theme(theme);
}
