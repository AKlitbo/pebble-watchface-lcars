/**
 * @file colours.c
 * @brief The colours each theme paints the round Starfleet frames in.
 *
 * Every layout picks its colours from the same list, so a theme is one list here.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "round.h"

const uint8_t round_starfleet_colours[FRAME_THEMES][ROUND_COLOUR_COUNT] = {
    // Classic
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the upper rail
        GColorRoseValeARGB8, // the lower rail
        GColorBabyBlueEyesARGB8, // the crown and the link block
        GColorOrangeARGB8, // the quiet block
        GColorRajahARGB8, // the far rail
        GColorOrangeARGB8, // an upper strip piece
        GColorBabyBlueEyesARGB8, // an upper strip piece
        GColorBabyBlueEyesARGB8, // an upper strip piece
        GColorRoseValeARGB8, // the far band beside the upper strip
        GColorRajahARGB8, // a lower strip piece
        GColorRoseValeARGB8, // a lower strip piece
        GColorBabyBlueEyesARGB8, // a lower strip piece, and the longitude block
        GColorOrangeARGB8, // Tactical's latitude block
    },
    // Lower Decks
    {
        GColorBlackARGB8,
        GColorOrangeARGB8, // the upper rail
        GColorOrangeARGB8, // the lower rail
        GColorRajahARGB8, // the crown and the link block
        GColorRajahARGB8, // the quiet block
        GColorMelonARGB8, // the far rail
        GColorMelonARGB8, // an upper strip piece
        GColorRajahARGB8, // an upper strip piece
        GColorOrangeARGB8, // an upper strip piece
        GColorRajahARGB8, // the far band beside the upper strip
        GColorRajahARGB8, // a lower strip piece
        GColorMelonARGB8, // a lower strip piece
        GColorOrangeARGB8, // a lower strip piece, and the longitude block
        GColorRajahARGB8, // Tactical's latitude block
    },
    // Lower Decks Padd
    {
        GColorBlackARGB8,
        GColorPictonBlueARGB8, // the upper rail
        GColorPictonBlueARGB8, // the lower rail
        GColorBabyBlueEyesARGB8, // the crown and the link block
        GColorCadetBlueARGB8, // the quiet block
        GColorCelesteARGB8, // the far rail
        GColorCelesteARGB8, // an upper strip piece
        GColorCadetBlueARGB8, // an upper strip piece
        GColorPictonBlueARGB8, // an upper strip piece
        GColorCelesteARGB8, // the far band beside the upper strip
        GColorCelesteARGB8, // a lower strip piece
        GColorCadetBlueARGB8, // a lower strip piece
        GColorPictonBlueARGB8, // a lower strip piece, and the longitude block
        GColorCadetBlueARGB8, // Tactical's latitude block
    },
    // Nemesis Blue
    {
        GColorBlackARGB8,
        GColorBlueMoonARGB8, // the upper rail
        GColorBlueMoonARGB8, // the lower rail
        GColorRajahARGB8, // the crown and the link block
        GColorPictonBlueARGB8, // the quiet block
        GColorBlueMoonARGB8, // the far rail
        GColorMelonARGB8, // an upper strip piece
        GColorPictonBlueARGB8, // an upper strip piece
        GColorBlueARGB8, // an upper strip piece
        GColorPictonBlueARGB8, // the far band beside the upper strip
        GColorRajahARGB8, // a lower strip piece
        GColorWhiteARGB8, // a lower strip piece
        GColorBlueMoonARGB8, // a lower strip piece, and the longitude block
        GColorRajahARGB8, // Tactical's latitude block
    },
    // Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the upper rail
        GColorWhiteARGB8, // the lower rail
        GColorWhiteARGB8, // the crown and the link block
        GColorLightGrayARGB8, // the quiet block
        GColorWhiteARGB8, // the far rail
        GColorDarkGrayARGB8, // an upper strip piece
        GColorWhiteARGB8, // an upper strip piece
        GColorWhiteARGB8, // an upper strip piece
        GColorWhiteARGB8, // the far band beside the upper strip
        GColorDarkGrayARGB8, // a lower strip piece
        GColorWhiteARGB8, // a lower strip piece
        GColorWhiteARGB8, // a lower strip piece, and the longitude block
        GColorLightGrayARGB8, // Tactical's latitude block
    },
    // Lower Decks Mono
    {
        GColorBlackARGB8,
        GColorDarkGrayARGB8, // the upper rail
        GColorDarkGrayARGB8, // the lower rail
        GColorWhiteARGB8, // the crown and the link block
        GColorWhiteARGB8, // the quiet block
        GColorLightGrayARGB8, // the far rail
        GColorLightGrayARGB8, // an upper strip piece
        GColorWhiteARGB8, // an upper strip piece
        GColorDarkGrayARGB8, // an upper strip piece
        GColorWhiteARGB8, // the far band beside the upper strip
        GColorWhiteARGB8, // a lower strip piece
        GColorLightGrayARGB8, // a lower strip piece
        GColorDarkGrayARGB8, // a lower strip piece, and the longitude block
        GColorWhiteARGB8, // Tactical's latitude block
    },
    // Lower Decks Padd Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the upper rail
        GColorLightGrayARGB8, // the lower rail
        GColorWhiteARGB8, // the crown and the link block
        GColorWhiteARGB8, // the quiet block
        GColorWhiteARGB8, // the far rail
        GColorWhiteARGB8, // an upper strip piece
        GColorDarkGrayARGB8, // an upper strip piece
        GColorLightGrayARGB8, // an upper strip piece
        GColorWhiteARGB8, // the far band beside the upper strip
        GColorWhiteARGB8, // a lower strip piece
        GColorDarkGrayARGB8, // a lower strip piece
        GColorLightGrayARGB8, // a lower strip piece, and the longitude block
        GColorWhiteARGB8, // Tactical's latitude block
    },
    // Voyager
    {
        GColorBlackARGB8,
        GColorLibertyARGB8, // the upper rail
        GColorLibertyARGB8, // the lower rail
        GColorMelonARGB8, // the crown and the link block
        GColorMelonARGB8, // the quiet block
        GColorChromeYellowARGB8, // the far rail
        GColorMelonARGB8, // an upper strip piece
        GColorBlueMoonARGB8, // an upper strip piece
        GColorLibertyARGB8, // an upper strip piece
        GColorChromeYellowARGB8, // the far band beside the upper strip
        GColorChromeYellowARGB8, // a lower strip piece
        GColorBabyBlueEyesARGB8, // a lower strip piece
        GColorLibertyARGB8, // a lower strip piece, and the longitude block
        GColorMelonARGB8, // Tactical's latitude block
    },
    // Voyager Mono
    {
        GColorBlackARGB8,
        GColorLightGrayARGB8, // the upper rail
        GColorLightGrayARGB8, // the lower rail
        GColorWhiteARGB8, // the crown and the link block
        GColorWhiteARGB8, // the quiet block
        GColorWhiteARGB8, // the far rail
        GColorWhiteARGB8, // an upper strip piece
        GColorDarkGrayARGB8, // an upper strip piece
        GColorLightGrayARGB8, // an upper strip piece
        GColorWhiteARGB8, // the far band beside the upper strip
        GColorWhiteARGB8, // a lower strip piece
        GColorWhiteARGB8, // a lower strip piece
        GColorLightGrayARGB8, // a lower strip piece, and the longitude block
        GColorWhiteARGB8, // Tactical's latitude block
    },
    // Deep Space Nine
    {
        GColorBlackARGB8,
        GColorChromeYellowARGB8, // the upper rail
        GColorRoseValeARGB8, // the lower rail
        GColorPurpureusARGB8, // the crown and the link block
        GColorRoseValeARGB8, // the quiet block
        GColorYellowARGB8, // the far rail
        GColorRoseValeARGB8, // an upper strip piece
        GColorPurpureusARGB8, // an upper strip piece
        GColorPurpureusARGB8, // an upper strip piece
        GColorRoseValeARGB8, // the far band beside the upper strip
        GColorYellowARGB8, // a lower strip piece
        GColorRoseValeARGB8, // a lower strip piece
        GColorPurpureusARGB8, // a lower strip piece, and the longitude block
        GColorPurpureusARGB8, // Tactical's latitude block
    },
    // Defiant
    {
        GColorBlackARGB8,
        GColorPurpureusARGB8, // the upper rail
        GColorRajahARGB8, // the lower rail
        GColorPurpureusARGB8, // the crown and the link block
        GColorMelonARGB8, // the quiet block
        GColorRajahARGB8, // the far rail
        GColorMelonARGB8, // an upper strip piece
        GColorPurpureusARGB8, // an upper strip piece
        GColorPurpureusARGB8, // an upper strip piece
        GColorRajahARGB8, // the far band beside the upper strip
        GColorRajahARGB8, // a lower strip piece
        GColorRajahARGB8, // a lower strip piece
        GColorPurpureusARGB8, // a lower strip piece, and the longitude block
        GColorMelonARGB8, // Tactical's latitude block
    },
    // Borg Replica
    {
        GColorBlackARGB8,
        GColorMintGreenARGB8, // the upper rail
        GColorIslamicGreenARGB8, // the lower rail
        GColorIslamicGreenARGB8, // the crown and the link block
        GColorIslamicGreenARGB8, // the quiet block
        GColorMayGreenARGB8, // the far rail
        GColorIslamicGreenARGB8, // an upper strip piece
        GColorIslamicGreenARGB8, // an upper strip piece
        GColorIslamicGreenARGB8, // an upper strip piece
        GColorIslamicGreenARGB8, // the far band beside the upper strip
        GColorMayGreenARGB8, // a lower strip piece
        GColorIslamicGreenARGB8, // a lower strip piece
        GColorIslamicGreenARGB8, // a lower strip piece, and the longitude block
        GColorIslamicGreenARGB8, // Tactical's latitude block
    },
    // Klingon Replica
    {
        GColorBlackARGB8,
        GColorDarkCandyAppleRedARGB8, // the upper rail
        GColorRedARGB8, // the lower rail
        GColorOrangeARGB8, // the crown and the link block
        GColorChromeYellowARGB8, // the quiet block
        GColorRedARGB8, // the far rail
        GColorChromeYellowARGB8, // an upper strip piece
        GColorOrangeARGB8, // an upper strip piece
        GColorOrangeARGB8, // an upper strip piece
        GColorRedARGB8, // the far band beside the upper strip
        GColorRedARGB8, // a lower strip piece
        GColorRedARGB8, // a lower strip piece
        GColorOrangeARGB8, // a lower strip piece, and the longitude block
        GColorChromeYellowARGB8, // Tactical's latitude block
    },
    // Cardassian Replica
    {
        GColorBlackARGB8,
        GColorMelonARGB8, // the upper rail
        GColorRoseValeARGB8, // the lower rail
        GColorRoseValeARGB8, // the crown and the link block
        GColorMediumSpringGreenARGB8, // the quiet block
        GColorCyanARGB8, // the far rail
        GColorMediumSpringGreenARGB8, // an upper strip piece
        GColorRoseValeARGB8, // an upper strip piece
        GColorRoseValeARGB8, // an upper strip piece
        GColorRoseValeARGB8, // the far band beside the upper strip
        GColorCyanARGB8, // a lower strip piece
        GColorRoseValeARGB8, // a lower strip piece
        GColorRoseValeARGB8, // a lower strip piece, and the longitude block
        GColorMediumSpringGreenARGB8, // Tactical's latitude block
    },
    // Romulan Replica
    {
        GColorBlackARGB8,
        GColorVividCeruleanARGB8, // the upper rail
        GColorVividCeruleanARGB8, // the lower rail
        GColorFollyARGB8, // the crown and the link block
        GColorMediumSpringGreenARGB8, // the quiet block
        GColorMayGreenARGB8, // the far rail
        GColorMediumSpringGreenARGB8, // an upper strip piece
        GColorFollyARGB8, // an upper strip piece
        GColorFollyARGB8, // an upper strip piece
        GColorVividCeruleanARGB8, // the far band beside the upper strip
        GColorMayGreenARGB8, // a lower strip piece
        GColorVividCeruleanARGB8, // a lower strip piece
        GColorFollyARGB8, // a lower strip piece, and the longitude block
        GColorMediumSpringGreenARGB8, // Tactical's latitude block
    },
};
