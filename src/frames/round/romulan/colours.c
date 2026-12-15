/**
 * @file colours.c
 * @brief The colours each theme paints the round Romulan frames in.
 *
 * The first nine are the ones emery's Romulan frames use. The last two hold black words, so each is a colour black reads
 * on.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "round_romulan.h"

const uint8_t round_romulan_colours[FRAME_THEMES][ROUND_ROMULAN_COLOUR_COUNT] = {
    // Classic
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the frame and the border
        GColorPictonBlueARGB8, // the frame's inner line
        GColorBabyBlueEyesARGB8, // the grid
        GColorRajahARGB8, // the stars
        GColorRajahARGB8, // the marks and the lit chips
        GColorOrangeARGB8, // the strip's second tiles
        GColorBabyBlueEyesARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorRoseValeARGB8, // the strip's third tiles
        GColorBabyBlueEyesARGB8, // the strip's fifth tiles
        GColorOrangeARGB8, // the LINK and QUIET tiles
        GColorPictonBlueARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Lower Decks
    {
        GColorBlackARGB8,
        GColorChromeYellowARGB8, // the frame and the border
        GColorChromeYellowARGB8, // the frame's inner line
        GColorOrangeARGB8, // the grid
        GColorPastelYellowARGB8, // the stars
        GColorPastelYellowARGB8, // the marks and the lit chips
        GColorRajahARGB8, // the strip's second tiles
        GColorOrangeARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorMelonARGB8, // the strip's third tiles
        GColorOrangeARGB8, // the strip's fifth tiles
        GColorOrangeARGB8, // the LINK and QUIET tiles
        GColorChromeYellowARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Lower Decks Padd
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the frame and the border
        GColorPictonBlueARGB8, // the frame's inner line
        GColorLibertyARGB8, // the grid
        GColorBabyBlueEyesARGB8, // the stars
        GColorBabyBlueEyesARGB8, // the marks and the lit chips
        GColorCelesteARGB8, // the strip's second tiles
        GColorLibertyARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorCadetBlueARGB8, // the strip's third tiles
        GColorLibertyARGB8, // the strip's fifth tiles
        GColorPictonBlueARGB8, // the LINK and QUIET tiles
        GColorPictonBlueARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Nemesis Blue
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the frame and the border
        GColorPictonBlueARGB8, // the frame's inner line
        GColorBlueMoonARGB8, // the grid
        GColorRajahARGB8, // the stars
        GColorRajahARGB8, // the marks and the lit chips
        GColorOrangeARGB8, // the strip's second tiles
        GColorBabyBlueEyesARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorRoseValeARGB8, // the strip's third tiles
        GColorBabyBlueEyesARGB8, // the strip's fifth tiles
        GColorOrangeARGB8, // the LINK and QUIET tiles
        GColorPictonBlueARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the frame and the border
        GColorLightGrayARGB8, // the frame's inner line
        GColorWhiteARGB8, // the grid
        GColorDarkGrayARGB8, // the stars
        GColorDarkGrayARGB8, // the marks and the lit chips
        GColorDarkGrayARGB8, // the strip's second tiles
        GColorWhiteARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorWhiteARGB8, // the strip's third tiles
        GColorWhiteARGB8, // the strip's fifth tiles
        GColorLightGrayARGB8, // the LINK and QUIET tiles
        GColorLightGrayARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Lower Decks Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the frame and the border
        GColorLightGrayARGB8, // the frame's inner line
        GColorDarkGrayARGB8, // the grid
        GColorWhiteARGB8, // the stars
        GColorWhiteARGB8, // the marks and the lit chips
        GColorWhiteARGB8, // the strip's second tiles
        GColorDarkGrayARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorLightGrayARGB8, // the strip's third tiles
        GColorDarkGrayARGB8, // the strip's fifth tiles
        GColorLightGrayARGB8, // the LINK and QUIET tiles
        GColorLightGrayARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Lower Decks Padd Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the frame and the border
        GColorLightGrayARGB8, // the frame's inner line
        GColorDarkGrayARGB8, // the grid
        GColorWhiteARGB8, // the stars
        GColorWhiteARGB8, // the marks and the lit chips
        GColorWhiteARGB8, // the strip's second tiles
        GColorDarkGrayARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorDarkGrayARGB8, // the strip's third tiles
        GColorDarkGrayARGB8, // the strip's fifth tiles
        GColorLightGrayARGB8, // the LINK and QUIET tiles
        GColorLightGrayARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Voyager
    {
        GColorBlackARGB8,
        GColorLibertyARGB8, // the frame and the border
        GColorLibertyARGB8, // the frame's inner line
        GColorLibertyARGB8, // the grid
        GColorChromeYellowARGB8, // the stars
        GColorChromeYellowARGB8, // the marks and the lit chips
        GColorMelonARGB8, // the strip's second tiles
        GColorBlueMoonARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorBabyBlueEyesARGB8, // the strip's third tiles
        GColorBlueMoonARGB8, // the strip's fifth tiles
        GColorChromeYellowARGB8, // the LINK and QUIET tiles
        GColorMelonARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Voyager Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the frame and the border
        GColorLightGrayARGB8, // the frame's inner line
        GColorLightGrayARGB8, // the grid
        GColorWhiteARGB8, // the stars
        GColorWhiteARGB8, // the marks and the lit chips
        GColorWhiteARGB8, // the strip's second tiles
        GColorDarkGrayARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorWhiteARGB8, // the strip's third tiles
        GColorDarkGrayARGB8, // the strip's fifth tiles
        GColorWhiteARGB8, // the LINK and QUIET tiles
        GColorLightGrayARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Deep Space Nine
    {
        GColorBlackARGB8,
        GColorChromeYellowARGB8, // the frame and the border
        GColorChromeYellowARGB8, // the frame's inner line
        GColorPurpureusARGB8, // the grid
        GColorYellowARGB8, // the stars
        GColorYellowARGB8, // the marks and the lit chips
        GColorRoseValeARGB8, // the strip's second tiles
        GColorPurpureusARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorRoseValeARGB8, // the strip's third tiles
        GColorPurpureusARGB8, // the strip's fifth tiles
        GColorRoseValeARGB8, // the LINK and QUIET tiles
        GColorChromeYellowARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Defiant
    {
        GColorBlackARGB8,
        GColorPurpureusARGB8, // the frame and the border
        GColorPurpureusARGB8, // the frame's inner line
        GColorRajahARGB8, // the grid
        GColorRajahARGB8, // the stars
        GColorRajahARGB8, // the marks and the lit chips
        GColorMelonARGB8, // the strip's second tiles
        GColorPurpureusARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorRajahARGB8, // the strip's third tiles
        GColorPurpureusARGB8, // the strip's fifth tiles
        GColorMelonARGB8, // the LINK and QUIET tiles
        GColorPurpureusARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Borg Replica
    {
        GColorBlackARGB8,
        GColorMintGreenARGB8, // the frame and the border
        GColorMintGreenARGB8, // the frame's inner line
        GColorIslamicGreenARGB8, // the grid
        GColorMayGreenARGB8, // the stars
        GColorMayGreenARGB8, // the marks and the lit chips
        GColorIslamicGreenARGB8, // the strip's second tiles
        GColorIslamicGreenARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorIslamicGreenARGB8, // the strip's third tiles
        GColorIslamicGreenARGB8, // the strip's fifth tiles
        GColorIslamicGreenARGB8, // the LINK and QUIET tiles
        GColorMintGreenARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Klingon Replica
    {
        GColorBlackARGB8,
        GColorRedARGB8, // the frame and the border
        GColorRedARGB8, // the frame's inner line
        GColorWindsorTanARGB8, // the grid
        GColorChromeYellowARGB8, // the stars
        GColorChromeYellowARGB8, // the marks and the lit chips
        GColorOrangeARGB8, // the strip's second tiles
        GColorDarkCandyAppleRedARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorRedARGB8, // the strip's third tiles
        GColorDarkCandyAppleRedARGB8, // the strip's fifth tiles
        GColorRedARGB8, // the LINK and QUIET tiles
        GColorRedARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Cardassian Replica
    {
        GColorBlackARGB8,
        GColorMelonARGB8, // the frame and the border
        GColorMelonARGB8, // the frame's inner line
        GColorVividCeruleanARGB8, // the grid
        GColorCyanARGB8, // the stars
        GColorCyanARGB8, // the marks and the lit chips
        GColorMediumSpringGreenARGB8, // the strip's second tiles
        GColorRoseValeARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorRoseValeARGB8, // the strip's third tiles
        GColorRoseValeARGB8, // the strip's fifth tiles
        GColorMediumSpringGreenARGB8, // the LINK and QUIET tiles
        GColorMelonARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
    // Romulan
    {
        GColorBlackARGB8,
        GColorTiffanyBlueARGB8, // the frame and the border
        GColorCyanARGB8, // the frame's inner line
        GColorMidnightGreenARGB8, // the grid
        GColorCelesteARGB8, // the stars
        GColorMediumAquamarineARGB8, // the marks and the lit chips
        GColorMayGreenARGB8, // the strip's second tiles
        GColorDarkGreenARGB8, // the strip's fourth tiles, and the dark bar beside Stardate's funnel
        GColorIcterineARGB8, // the strip's third tiles
        GColorMelonARGB8, // the strip's fifth tiles
        GColorCyanARGB8, // the LINK and QUIET tiles
        GColorTiffanyBlueARGB8, // the plates, the coordinate tiles, and the gauges' blocks
    },
};
