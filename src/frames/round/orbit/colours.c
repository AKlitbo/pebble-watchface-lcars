/**
 * @file colours.c
 * @brief The colours each theme paints the Orbit frames in. Klingon Orbit uses the round Klingon ones.
 *
 * None is dark grey, since the watch draws what is still to come and an empty battery cell in that.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "orbit.h"

// Orbit's
const uint8_t orbit_starfleet_colours[FRAME_THEMES][ORBIT_STARFLEET_COLOUR_COUNT] = {
    // Classic
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the first ten minutes, and the battery
        GColorBabyBlueEyesARGB8, // the next ten, the hours, and the LINK pill
        GColorOrangeARGB8, // the ten after those, and the QUIET pill
        GColorRajahARGB8, // the fourth ten
        GColorRoseValeARGB8, // the fifth ten
        GColorBabyBlueEyesARGB8, // the last ten
    },
    // Lower Decks
    {
        GColorBlackARGB8,
        GColorOrangeARGB8, // the first ten minutes, and the battery
        GColorRajahARGB8, // the next ten, the hours, and the LINK pill
        GColorRajahARGB8, // the ten after those, and the QUIET pill
        GColorMelonARGB8, // the fourth ten
        GColorOrangeARGB8, // the fifth ten
        GColorRajahARGB8, // the last ten
    },
    // Lower Decks Padd
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the first ten minutes, and the battery
        GColorBabyBlueEyesARGB8, // the next ten, the hours, and the LINK pill
        GColorCadetBlueARGB8, // the ten after those, and the QUIET pill
        GColorCelesteARGB8, // the fourth ten
        GColorPictonBlueARGB8, // the fifth ten
        GColorCadetBlueARGB8, // the last ten
    },
    // Nemesis Blue
    {
        GColorBlackARGB8,
        GColorBlueMoonARGB8, // the first ten minutes, and the battery
        GColorRajahARGB8, // the next ten, the hours, and the LINK pill
        GColorPictonBlueARGB8, // the ten after those, and the QUIET pill
        GColorBlueMoonARGB8, // the fourth ten
        GColorBlueMoonARGB8, // the fifth ten
        GColorPictonBlueARGB8, // the last ten
    },
    // Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the first ten minutes, and the battery
        GColorWhiteARGB8, // the next ten, the hours, and the LINK pill
        GColorLightGrayARGB8, // the ten after those, and the QUIET pill
        GColorWhiteARGB8, // the fourth ten
        GColorWhiteARGB8, // the fifth ten
        GColorWhiteARGB8, // the last ten
    },
    // Lower Decks Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the first ten minutes, and the battery
        GColorWhiteARGB8, // the next ten, the hours, and the LINK pill
        GColorWhiteARGB8, // the ten after those, and the QUIET pill
        GColorLightGrayARGB8, // the fourth ten
        GColorLightGrayARGB8, // the fifth ten
        GColorWhiteARGB8, // the last ten
    },
    // Lower Decks Padd Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the first ten minutes, and the battery
        GColorWhiteARGB8, // the next ten, the hours, and the LINK pill
        GColorWhiteARGB8, // the ten after those, and the QUIET pill
        GColorWhiteARGB8, // the fourth ten
        GColorLightGrayARGB8, // the fifth ten
        GColorLightGrayARGB8, // the last ten
    },
    // Voyager
    {
        GColorBlackARGB8,
        GColorLibertyARGB8, // the first ten minutes, and the battery
        GColorMelonARGB8, // the next ten, the hours, and the LINK pill
        GColorMelonARGB8, // the ten after those, and the QUIET pill
        GColorChromeYellowARGB8, // the fourth ten
        GColorLibertyARGB8, // the fifth ten
        GColorBlueMoonARGB8, // the last ten
    },
    // Voyager Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the first ten minutes, and the battery
        GColorWhiteARGB8, // the next ten, the hours, and the LINK pill
        GColorWhiteARGB8, // the ten after those, and the QUIET pill
        GColorWhiteARGB8, // the fourth ten
        GColorLightGrayARGB8, // the fifth ten
        GColorLightGrayARGB8, // the last ten
    },
    // Deep Space Nine
    {
        GColorBlackARGB8,
        GColorChromeYellowARGB8, // the first ten minutes, and the battery
        GColorPurpureusARGB8, // the next ten, the hours, and the LINK pill
        GColorRoseValeARGB8, // the ten after those, and the QUIET pill
        GColorYellowARGB8, // the fourth ten
        GColorRoseValeARGB8, // the fifth ten
        GColorPurpureusARGB8, // the last ten
    },
    // Defiant
    {
        GColorBlackARGB8,
        GColorPurpureusARGB8, // the first ten minutes, and the battery
        GColorPurpureusARGB8, // the next ten, the hours, and the LINK pill
        GColorMelonARGB8, // the ten after those, and the QUIET pill
        GColorRajahARGB8, // the fourth ten
        GColorRajahARGB8, // the fifth ten
        GColorPurpureusARGB8, // the last ten
    },
    // Borg Replica
    {
        GColorBlackARGB8,
        GColorMintGreenARGB8, // the first ten minutes, and the battery
        GColorIslamicGreenARGB8, // the next ten, the hours, and the LINK pill
        GColorIslamicGreenARGB8, // the ten after those, and the QUIET pill
        GColorMayGreenARGB8, // the fourth ten
        GColorIslamicGreenARGB8, // the fifth ten
        GColorIslamicGreenARGB8, // the last ten
    },
    // Klingon Replica
    {
        GColorBlackARGB8,
        GColorDarkCandyAppleRedARGB8, // the first ten minutes, and the battery
        GColorOrangeARGB8, // the next ten, the hours, and the LINK pill
        GColorChromeYellowARGB8, // the ten after those, and the QUIET pill
        GColorRedARGB8, // the fourth ten
        GColorRedARGB8, // the fifth ten
        GColorOrangeARGB8, // the last ten
    },
    // Cardassian Replica
    {
        GColorBlackARGB8,
        GColorMelonARGB8, // the first ten minutes, and the battery
        GColorRoseValeARGB8, // the next ten, the hours, and the LINK pill
        GColorMediumSpringGreenARGB8, // the ten after those, and the QUIET pill
        GColorCyanARGB8, // the fourth ten
        GColorRoseValeARGB8, // the fifth ten
        GColorRoseValeARGB8, // the last ten
    },
    // Romulan Replica
    {
        GColorBlackARGB8,
        GColorVividCeruleanARGB8, // the first ten minutes, and the battery
        GColorFollyARGB8, // the next ten, the hours, and the LINK pill
        GColorMediumSpringGreenARGB8, // the ten after those, and the QUIET pill
        GColorMayGreenARGB8, // the fourth ten
        GColorVividCeruleanARGB8, // the fifth ten
        GColorFollyARGB8, // the last ten
    },
};

// Romulan Orbit's
const uint8_t orbit_romulan_colours[FRAME_THEMES][ORBIT_ROMULAN_COLOUR_COUNT] = {
    // Classic
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the border, the hours, and every other ten minutes
        GColorRajahARGB8, // the ten minutes between those
    },
    // Lower Decks
    {
        GColorBlackARGB8,
        GColorChromeYellowARGB8, // the border, the hours, and every other ten minutes
        GColorPastelYellowARGB8, // the ten minutes between those
    },
    // Lower Decks Padd
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the border, the hours, and every other ten minutes
        GColorBabyBlueEyesARGB8, // the ten minutes between those
    },
    // Nemesis Blue
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the border, the hours, and every other ten minutes
        GColorRajahARGB8, // the ten minutes between those
    },
    // Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the border, the hours, and every other ten minutes
        GColorLightGrayARGB8, // the ten minutes between those
    },
    // Lower Decks Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the border, the hours, and every other ten minutes
        GColorWhiteARGB8, // the ten minutes between those
    },
    // Lower Decks Padd Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the border, the hours, and every other ten minutes
        GColorWhiteARGB8, // the ten minutes between those
    },
    // Voyager
    {
        GColorBlackARGB8,
        GColorLibertyARGB8, // the border, the hours, and every other ten minutes
        GColorChromeYellowARGB8, // the ten minutes between those
    },
    // Voyager Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the border, the hours, and every other ten minutes
        GColorWhiteARGB8, // the ten minutes between those
    },
    // Deep Space Nine
    {
        GColorBlackARGB8,
        GColorChromeYellowARGB8, // the border, the hours, and every other ten minutes
        GColorYellowARGB8, // the ten minutes between those
    },
    // Defiant
    {
        GColorBlackARGB8,
        GColorPurpureusARGB8, // the border, the hours, and every other ten minutes
        GColorRajahARGB8, // the ten minutes between those
    },
    // Borg Replica
    {
        GColorBlackARGB8,
        GColorMintGreenARGB8, // the border, the hours, and every other ten minutes
        GColorMayGreenARGB8, // the ten minutes between those
    },
    // Klingon Replica
    {
        GColorBlackARGB8,
        GColorRedARGB8, // the border, the hours, and every other ten minutes
        GColorChromeYellowARGB8, // the ten minutes between those
    },
    // Cardassian Replica
    {
        GColorBlackARGB8,
        GColorMelonARGB8, // the border, the hours, and every other ten minutes
        GColorCyanARGB8, // the ten minutes between those
    },
    // Romulan
    {
        GColorBlackARGB8,
        GColorTiffanyBlueARGB8, // the border, the hours, and every other ten minutes
        GColorMediumAquamarineARGB8, // the ten minutes between those
    },
};
