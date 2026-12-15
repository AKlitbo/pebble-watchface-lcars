/**
 * @file colours.c
 * @brief The colours each theme paints the round Klingon frames in.
 *
 * The first six are the ones emery's Klingon frames use. The last three hold black words, so each is a colour black
 * reads on.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "round_klingon.h"

const uint8_t round_klingon_colours[FRAME_THEMES][ROUND_KLINGON_COLOUR_COUNT] = {
    // Classic
    {
        GColorBlackARGB8,
        GColorBabyBlueEyesARGB8, // the border and the hexagon's inner line
        GColorRajahARGB8, // the first triangles and the marks
        GColorOrangeARGB8, // the next triangles
        GColorRoseValeARGB8, // the triangles after those
        GColorBabyBlueEyesARGB8, // the mesh
        GColorPictonBlueARGB8, // the hexagon, the struts, and the bars
        GColorOrangeARGB8, // the LINK and QUIET lamp blocks
        GColorBabyBlueEyesARGB8, // the coordinate blocks
        GColorPictonBlueARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Lower Decks
    {
        GColorBlackARGB8,
        GColorOrangeARGB8, // the border and the hexagon's inner line
        GColorPastelYellowARGB8, // the first triangles and the marks
        GColorRajahARGB8, // the next triangles
        GColorMelonARGB8, // the triangles after those
        GColorOrangeARGB8, // the mesh
        GColorChromeYellowARGB8, // the hexagon, the struts, and the bars
        GColorOrangeARGB8, // the LINK and QUIET lamp blocks
        GColorRajahARGB8, // the coordinate blocks
        GColorChromeYellowARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Lower Decks Padd
    {
        GColorBlackARGB8,
        GColorLibertyARGB8, // the border and the hexagon's inner line
        GColorBabyBlueEyesARGB8, // the first triangles and the marks
        GColorCelesteARGB8, // the next triangles
        GColorCadetBlueARGB8, // the triangles after those
        GColorLibertyARGB8, // the mesh
        GColorPictonBlueARGB8, // the hexagon, the struts, and the bars
        GColorPictonBlueARGB8, // the LINK and QUIET lamp blocks
        GColorCelesteARGB8, // the coordinate blocks
        GColorPictonBlueARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Nemesis Blue
    {
        GColorBlackARGB8,
        GColorBabyBlueEyesARGB8, // the border and the hexagon's inner line
        GColorRajahARGB8, // the first triangles and the marks
        GColorOrangeARGB8, // the next triangles
        GColorRoseValeARGB8, // the triangles after those
        GColorBlueMoonARGB8, // the mesh
        GColorPictonBlueARGB8, // the hexagon, the struts, and the bars
        GColorOrangeARGB8, // the LINK and QUIET lamp blocks
        GColorPictonBlueARGB8, // the coordinate blocks
        GColorPictonBlueARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Mono
    {
        GColorBlackARGB8,
        GColorWhiteARGB8, // the border and the hexagon's inner line
        GColorDarkGrayARGB8, // the first triangles and the marks
        GColorDarkGrayARGB8, // the next triangles
        GColorWhiteARGB8, // the triangles after those
        GColorWhiteARGB8, // the mesh
        GColorLightGrayARGB8, // the hexagon, the struts, and the bars
        GColorLightGrayARGB8, // the LINK and QUIET lamp blocks
        GColorWhiteARGB8, // the coordinate blocks
        GColorLightGrayARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Lower Decks Mono
    {
        GColorBlackARGB8,
        GColorDarkGrayARGB8, // the border and the hexagon's inner line
        GColorWhiteARGB8, // the first triangles and the marks
        GColorWhiteARGB8, // the next triangles
        GColorLightGrayARGB8, // the triangles after those
        GColorDarkGrayARGB8, // the mesh
        GColorLightGrayARGB8, // the hexagon, the struts, and the bars
        GColorLightGrayARGB8, // the LINK and QUIET lamp blocks
        GColorWhiteARGB8, // the coordinate blocks
        GColorLightGrayARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Lower Decks Padd Mono
    {
        GColorBlackARGB8,
        GColorDarkGrayARGB8, // the border and the hexagon's inner line
        GColorWhiteARGB8, // the first triangles and the marks
        GColorWhiteARGB8, // the next triangles
        GColorDarkGrayARGB8, // the triangles after those
        GColorDarkGrayARGB8, // the mesh
        GColorLightGrayARGB8, // the hexagon, the struts, and the bars
        GColorLightGrayARGB8, // the LINK and QUIET lamp blocks
        GColorWhiteARGB8, // the coordinate blocks
        GColorLightGrayARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Voyager
    {
        GColorBlackARGB8,
        GColorBlueMoonARGB8, // the border and the hexagon's inner line
        GColorChromeYellowARGB8, // the first triangles and the marks
        GColorMelonARGB8, // the next triangles
        GColorBabyBlueEyesARGB8, // the triangles after those
        GColorLibertyARGB8, // the mesh
        GColorLibertyARGB8, // the hexagon, the struts, and the bars
        GColorChromeYellowARGB8, // the LINK and QUIET lamp blocks
        GColorBabyBlueEyesARGB8, // the coordinate blocks
        GColorMelonARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Voyager Mono
    {
        GColorBlackARGB8,
        GColorDarkGrayARGB8, // the border and the hexagon's inner line
        GColorWhiteARGB8, // the first triangles and the marks
        GColorWhiteARGB8, // the next triangles
        GColorWhiteARGB8, // the triangles after those
        GColorLightGrayARGB8, // the mesh
        GColorLightGrayARGB8, // the hexagon, the struts, and the bars
        GColorWhiteARGB8, // the LINK and QUIET lamp blocks
        GColorLightGrayARGB8, // the coordinate blocks
        GColorLightGrayARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Deep Space Nine
    {
        GColorBlackARGB8,
        GColorPurpureusARGB8, // the border and the hexagon's inner line
        GColorYellowARGB8, // the first triangles and the marks
        GColorRoseValeARGB8, // the next triangles
        GColorRoseValeARGB8, // the triangles after those
        GColorPurpureusARGB8, // the mesh
        GColorChromeYellowARGB8, // the hexagon, the struts, and the bars
        GColorRoseValeARGB8, // the LINK and QUIET lamp blocks
        GColorPurpureusARGB8, // the coordinate blocks
        GColorChromeYellowARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Defiant
    {
        GColorBlackARGB8,
        GColorPurpureusARGB8, // the border and the hexagon's inner line
        GColorRajahARGB8, // the first triangles and the marks
        GColorMelonARGB8, // the next triangles
        GColorRajahARGB8, // the triangles after those
        GColorRajahARGB8, // the mesh
        GColorPurpureusARGB8, // the hexagon, the struts, and the bars
        GColorMelonARGB8, // the LINK and QUIET lamp blocks
        GColorRajahARGB8, // the coordinate blocks
        GColorPurpureusARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Borg Replica
    {
        GColorBlackARGB8,
        GColorIslamicGreenARGB8, // the border and the hexagon's inner line
        GColorMayGreenARGB8, // the first triangles and the marks
        GColorIslamicGreenARGB8, // the next triangles
        GColorIslamicGreenARGB8, // the triangles after those
        GColorIslamicGreenARGB8, // the mesh
        GColorMintGreenARGB8, // the hexagon, the struts, and the bars
        GColorIslamicGreenARGB8, // the LINK and QUIET lamp blocks
        GColorMayGreenARGB8, // the coordinate blocks
        GColorMintGreenARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Klingon
    {
        GColorBlackARGB8,
        GColorDarkCandyAppleRedARGB8, // the border and the hexagon's inner line
        GColorChromeYellowARGB8, // the first triangles and the marks
        GColorOrangeARGB8, // the next triangles
        GColorRedARGB8, // the triangles after those
        GColorWindsorTanARGB8, // the mesh
        GColorRedARGB8, // the hexagon, the struts, and the bars
        GColorRedARGB8, // the LINK and QUIET lamp blocks
        GColorOrangeARGB8, // the coordinate blocks
        GColorRedARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Cardassian Replica
    {
        GColorBlackARGB8,
        GColorRoseValeARGB8, // the border and the hexagon's inner line
        GColorCyanARGB8, // the first triangles and the marks
        GColorMediumSpringGreenARGB8, // the next triangles
        GColorRoseValeARGB8, // the triangles after those
        GColorVividCeruleanARGB8, // the mesh
        GColorMelonARGB8, // the hexagon, the struts, and the bars
        GColorMediumSpringGreenARGB8, // the LINK and QUIET lamp blocks
        GColorCyanARGB8, // the coordinate blocks
        GColorMelonARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
    // Romulan Replica
    {
        GColorBlackARGB8,
        GColorFollyARGB8, // the border and the hexagon's inner line
        GColorMayGreenARGB8, // the first triangles and the marks
        GColorMediumSpringGreenARGB8, // the next triangles
        GColorVividCeruleanARGB8, // the triangles after those
        GColorMayGreenARGB8, // the mesh
        GColorVividCeruleanARGB8, // the hexagon, the struts, and the bars
        GColorMediumSpringGreenARGB8, // the LINK and QUIET lamp blocks
        GColorMayGreenARGB8, // the coordinate blocks
        GColorVividCeruleanARGB8, // the gauges' blocks, and the bar the coordinates sit on
    },
};
