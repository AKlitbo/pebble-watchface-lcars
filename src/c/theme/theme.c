/**
 * @file theme.c
 * @brief Per-theme lookups: the frame each theme draws in each layout, and panel accent colours.
 */
#include "theme.h"

#include "settings_schema.h"
#include "served_frames.g.h"

/** The frame layouts, each a folder of theme pages under frame/. */
typedef enum
{
    FRAME_STARDATE,
    FRAME_STARDATE_MIRRORED,
    FRAME_TACTICAL,
    FRAME_TACTICAL_MIRRORED,
    FRAME_ENGINEERING,
    FRAME_ENGINEERING_MIRRORED,
    FRAME_TRANSPORTER,
    FRAME_KLINGON_TRANSPORTER,
    FRAME_KLINGON_ENGINEERING,
    FRAME_KLINGON_ENGINEERING_MIRRORED,
    FRAME_KLINGON_STARDATE,
    FRAME_KLINGON_STARDATE_MIRRORED,
    FRAME_ROMULAN_TRANSPORTER,
    FRAME_ROMULAN_ENGINEERING,
    FRAME_ROMULAN_ENGINEERING_MIRRORED,
    FRAME_ROMULAN_STARDATE,
    FRAME_ROMULAN_STARDATE_MIRRORED,
    FRAME_LAYOUT_COUNT
} FrameLayout;

// a layout's theme pages in theme setting order, so a Lower Decks frame sits at 1 because that is the
// number the theme picker has always saved for it. the Klingon layouts draw their own Klingon look where
// the others draw Klingon Replica, and the Romulan layouts their own Romulan look where the others draw
// Romulan Replica. a theme page missing from served_frames.g.h stops the build rather than drawing nothing
#define THEME_FRAMES(layout, klingon_look, romulan_look)                                                      \
    {                                                                                                         \
        layout##_CLASSIC, layout##_LOWER_DECKS, layout##_LOWER_DECKS_PADD, layout##_NEMESIS_BLUE, layout##_MONO, \
            layout##_LOWER_DECKS_MONO, layout##_LOWER_DECKS_PADD_MONO, layout##_VOYAGER, layout##_VOYAGER_MONO,  \
            layout##_DEEP_SPACE_NINE, layout##_DEFIANT, layout##_BORG_REPLICA, layout##_##klingon_look,          \
            layout##_CARDASSIAN_REPLICA, layout##_##romulan_look,                                                \
    }

/// the themes each layout has a frame for
#define FRAME_THEMES 15

_Static_assert(LCARS_THEME_COUNT == FRAME_THEMES, "a new theme needs its frames baked, added here, and paf gen lcars-stardate served run");

/** Each frame's id, by layout and theme. */
static const uint16_t s_frame_ids[FRAME_LAYOUT_COUNT][FRAME_THEMES] = {
    [FRAME_STARDATE] = THEME_FRAMES(SERVED_FRAME_STARFLEET_STARDATE, KLINGON_REPLICA, ROMULAN_REPLICA),
    [FRAME_STARDATE_MIRRORED] = THEME_FRAMES(SERVED_FRAME_STARFLEET_STARDATE_MIRRORED, KLINGON_REPLICA, ROMULAN_REPLICA),
    [FRAME_TACTICAL] = THEME_FRAMES(SERVED_FRAME_STARFLEET_TACTICAL, KLINGON_REPLICA, ROMULAN_REPLICA),
    [FRAME_TACTICAL_MIRRORED] = THEME_FRAMES(SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED, KLINGON_REPLICA, ROMULAN_REPLICA),
    [FRAME_ENGINEERING] = THEME_FRAMES(SERVED_FRAME_STARFLEET_ENGINEERING, KLINGON_REPLICA, ROMULAN_REPLICA),
    [FRAME_ENGINEERING_MIRRORED] = THEME_FRAMES(SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED, KLINGON_REPLICA, ROMULAN_REPLICA),
    [FRAME_TRANSPORTER] = THEME_FRAMES(SERVED_FRAME_STARFLEET_TRANSPORTER, KLINGON_REPLICA, ROMULAN_REPLICA),
    [FRAME_KLINGON_TRANSPORTER] = THEME_FRAMES(SERVED_FRAME_KLINGON_TRANSPORTER, KLINGON, ROMULAN_REPLICA),
    [FRAME_KLINGON_ENGINEERING] = THEME_FRAMES(SERVED_FRAME_KLINGON_ENGINEERING, KLINGON, ROMULAN_REPLICA),
    [FRAME_KLINGON_ENGINEERING_MIRRORED] = THEME_FRAMES(SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED, KLINGON, ROMULAN_REPLICA),
    [FRAME_KLINGON_STARDATE] = THEME_FRAMES(SERVED_FRAME_KLINGON_STARDATE, KLINGON, ROMULAN_REPLICA),
    [FRAME_KLINGON_STARDATE_MIRRORED] = THEME_FRAMES(SERVED_FRAME_KLINGON_STARDATE_MIRRORED, KLINGON, ROMULAN_REPLICA),
    [FRAME_ROMULAN_TRANSPORTER] = THEME_FRAMES(SERVED_FRAME_ROMULAN_TRANSPORTER, KLINGON_REPLICA, ROMULAN),
    [FRAME_ROMULAN_ENGINEERING] = THEME_FRAMES(SERVED_FRAME_ROMULAN_ENGINEERING, KLINGON_REPLICA, ROMULAN),
    [FRAME_ROMULAN_ENGINEERING_MIRRORED] = THEME_FRAMES(SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED, KLINGON_REPLICA, ROMULAN),
    [FRAME_ROMULAN_STARDATE] = THEME_FRAMES(SERVED_FRAME_ROMULAN_STARDATE, KLINGON_REPLICA, ROMULAN),
    [FRAME_ROMULAN_STARDATE_MIRRORED] = THEME_FRAMES(SERVED_FRAME_ROMULAN_STARDATE_MIRRORED, KLINGON_REPLICA, ROMULAN),
};

/**
 * @brief The frame layout a layout draws with its rail on either side, and the theme it draws.
 *
 * Transporter has a rail down each side and no mirrored frame, so both sides take the one frame. A
 * layout number past the ones here reads as Stardate, and a theme number past the themes reads as
 * Classic, the same as the rest of the face. The Klingon layouts read one as Klingon instead, the theme
 * that shares Klingon Replica's number, and the Romulan layouts as Romulan, which shares Romulan
 * Replica's.
 *
 * @param theme The theme setting value.
 * @param layout The layout setting value, a LcarsLayout.
 * @param rail_right True for the mirrored frame, with its rail down the right.
 * @param look_out Where the theme it draws goes, kept within the themes.
 * @return The frame layout.
 */
static FrameLayout frame_layout_for(uint8_t theme, uint8_t layout, bool rail_right, uint8_t *look_out)
{
    FrameLayout frame;
    uint8_t look = theme < LCARS_THEME_COUNT ? theme : 0;

    switch (layout)
    {
        case LCARS_LAYOUT_TACTICAL:
            frame = rail_right ? FRAME_TACTICAL_MIRRORED : FRAME_TACTICAL;
            break;
        case LCARS_LAYOUT_ENGINEERING:
            frame = rail_right ? FRAME_ENGINEERING_MIRRORED : FRAME_ENGINEERING;
            break;
        case LCARS_LAYOUT_TRANSPORTER:
            frame = FRAME_TRANSPORTER;
            break;
        case LCARS_LAYOUT_KLINGON_TRANSPORTER:
            frame = FRAME_KLINGON_TRANSPORTER;
            look = theme < LCARS_THEME_COUNT ? theme : KLINGON_THEME;
            break;
        case LCARS_LAYOUT_KLINGON_ENGINEERING:
            frame = rail_right ? FRAME_KLINGON_ENGINEERING_MIRRORED : FRAME_KLINGON_ENGINEERING;
            look = theme < LCARS_THEME_COUNT ? theme : KLINGON_THEME;
            break;
        case LCARS_LAYOUT_KLINGON_STARDATE:
            frame = rail_right ? FRAME_KLINGON_STARDATE_MIRRORED : FRAME_KLINGON_STARDATE;
            look = theme < LCARS_THEME_COUNT ? theme : KLINGON_THEME;
            break;
        case LCARS_LAYOUT_ROMULAN_TRANSPORTER:
            frame = FRAME_ROMULAN_TRANSPORTER;
            look = theme < LCARS_THEME_COUNT ? theme : ROMULAN_THEME;
            break;
        case LCARS_LAYOUT_ROMULAN_ENGINEERING:
            frame = rail_right ? FRAME_ROMULAN_ENGINEERING_MIRRORED : FRAME_ROMULAN_ENGINEERING;
            look = theme < LCARS_THEME_COUNT ? theme : ROMULAN_THEME;
            break;
        case LCARS_LAYOUT_ROMULAN_STARDATE:
            frame = rail_right ? FRAME_ROMULAN_STARDATE_MIRRORED : FRAME_ROMULAN_STARDATE;
            look = theme < LCARS_THEME_COUNT ? theme : ROMULAN_THEME;
            break;
        default:
            frame = rail_right ? FRAME_STARDATE_MIRRORED : FRAME_STARDATE;
            break;
    }

    *look_out = look;
    return frame;
}

uint16_t frame_id_for(uint8_t theme, uint8_t layout, bool rail_right)
{
    uint8_t look;
    FrameLayout frame = frame_layout_for(theme, layout, rail_right, &look);

    return s_frame_ids[frame][look];
}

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
            .block = GColorRed, .off = GColorBulgarianRose, .off_word = GColorBulgarianRose, .frame = GColorRed,
        };
    }

    // every other theme brings the colours it uses on the other layouts, with the clock in white as there
    GColor body = bar_body_for_theme(theme);
    GColor accent = panel_accent_for_theme(theme);

    return (CultureColours){
        .word = label_color_for_theme(theme), .rule = body, .mark = accent, .clock = GColorWhite,
        .reading = label_color_for_theme(theme), .lit = body, .top = accent, .unlit = GColorDarkGray,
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
