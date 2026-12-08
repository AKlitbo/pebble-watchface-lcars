/**
 * @file tactical.c
 * @brief The Romulan Tactical frame and its mirrored frame as shapes, and the colours each theme paints it in.
 *
 * The frame keeps to the left strip, the two gutters, and the border, since the panels fill the three
 * grids. The watch draws the LINK and QUIET cells between the chips, the battery tiles against the
 * funnel's slant, and the latitude and longitude inside the readout box. The mirrored frame is the
 * same frame flipped across the face, and the watch moves its panels left to meet it.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "romulan.h"

// Romulan Tactical
static const FramePoint s_tactical_points[] = {
    PT(13, 2), PT(195, 2), PT(195, 5), PT(198, 5), PT(198, 223), PT(195, 223),
    PT(195, 226), PT(13, 226), PT(13, 221), PT(7, 221), PT(7, 214), PT(2, 214),
    PT(2, 14), PT(7, 14), PT(7, 7), PT(13, 7), PT(13, 2), PT(12, 1),
    PT(196, 1), PT(196, 4), PT(199, 4), PT(199, 224), PT(196, 224), PT(196, 227),
    PT(12, 227), PT(12, 222), PT(6, 222), PT(6, 215), PT(1, 215), PT(1, 13),
    PT(6, 13), PT(6, 6), PT(12, 6), PT(12, 1), PT(17, 3), PT(16, 3),
    PT(16, 29.3125), PT(17, 30.5), PT(25, 3), PT(24, 3), PT(24, 38.625), PT(25, 39.75),
    PT(33, 3), PT(32, 3), PT(32, 47.9375), PT(33, 49.0625), PT(41, 3), PT(40, 3),
    PT(40, 57.1875), PT(41, 58.375), PT(48, 3), PT(48, 66.5), PT(49, 66.5), PT(49, 3),
    PT(14, 8), PT(14, 9), PT(49, 9), PT(49, 8), PT(14, 16), PT(14, 17),
    PT(49, 17), PT(49, 16), PT(14, 24), PT(14, 25), PT(49, 25), PT(49, 24),
    PT(18.3125, 32), PT(19.1875, 33), PT(49, 33), PT(49, 32), PT(25.1875, 40), PT(26.0625, 41),
    PT(49, 41), PT(49, 40), PT(32.0625, 48), PT(32.9375, 49), PT(49, 49), PT(49, 48),
    PT(38.9375, 56), PT(39.8125, 57), PT(49, 57), PT(49, 56), PT(45.875, 64), PT(46.6875, 65),
    PT(49, 65), PT(49, 64), PT(24, 12), PT(25, 12), PT(25, 13), PT(24, 13),
    PT(30, 24), PT(31, 24), PT(31, 25), PT(30, 25), PT(42, 40), PT(43, 40),
    PT(43, 41), PT(42, 41), PT(7, 2), PT(7, 28.375), PT(43.5625, 71), PT(197, 71),
    PT(197, 69), PT(44.4375, 69), PT(9, 27.625), PT(9, 2), PT(12, 2), PT(12, 27.1875),
    PT(47.125, 67.8125), PT(47.875, 67.1875), PT(13, 26.8125), PT(13, 2), PT(198, 83), PT(198, 77),
    PT(4, 77), PT(4, 92), PT(5, 92), PT(5, 121), PT(6, 121), PT(6, 149),
    PT(7, 149), PT(7, 178), PT(8, 178), PT(8, 206), PT(9, 206), PT(9, 220),
    PT(10, 220), PT(10, 205), PT(9, 205), PT(9, 177), PT(8, 177), PT(8, 148),
    PT(7, 148), PT(7, 120), PT(6, 120), PT(6, 91), PT(5, 91), PT(5, 78),
    PT(197, 78), PT(197, 83), PT(190, 80), PT(7, 80), PT(7, 95), PT(8, 95),
    PT(8, 122), PT(9, 122), PT(9, 149), PT(10, 149), PT(10, 177), PT(11, 177),
    PT(11, 204), PT(12, 204), PT(12, 217), PT(13, 217), PT(13, 203), PT(12, 203),
    PT(12, 176), PT(11, 176), PT(11, 148), PT(10, 148), PT(10, 121), PT(9, 121),
    PT(9, 94), PT(8, 94), PT(8, 81), PT(190, 81), PT(49, 77.5), PT(49, 149),
    PT(197, 149), PT(197, 148), PT(50, 148), PT(50, 77.5), PT(46, 80.5), PT(46, 152),
    PT(117.3125, 152), PT(120.3125, 155), PT(126.6875, 155), PT(129.6875, 152), PT(190, 152), PT(190, 151),
    PT(129.3125, 151), PT(126.3125, 154), PT(120.6875, 154), PT(117.6875, 151), PT(47, 151), PT(47, 80.5),
    PT(25, 85), PT(32, 85), PT(32, 88), PT(25, 88), PT(25, 85), PT(24, 84),
    PT(33, 84), PT(33, 89), PT(24, 89), PT(24, 84), PT(35, 84), PT(46, 84),
    PT(46, 89), PT(35, 89), PT(19, 119), PT(30, 119), PT(30, 124), PT(19, 124),
    PT(33, 120), PT(45, 120), PT(45, 123), PT(33, 123), PT(33, 120), PT(32, 119),
    PT(46, 119), PT(46, 124), PT(32, 124), PT(32, 119), PT(24, 135), PT(25, 135),
    PT(25, 183), PT(24, 183), PT(32, 135), PT(33, 135), PT(33, 183), PT(32, 183),
    PT(40, 135), PT(41, 135), PT(41, 183), PT(40, 183), PT(18, 136), PT(42, 136),
    PT(42, 137), PT(18, 137), PT(18, 144), PT(42, 144), PT(42, 145), PT(18, 145),
    PT(18, 152), PT(42, 152), PT(42, 153), PT(18, 153), PT(18, 160), PT(46, 160),
    PT(46, 161), PT(18, 161), PT(18, 168), PT(46, 168), PT(46, 169), PT(18, 169),
    PT(18, 176), PT(46, 176), PT(46, 177), PT(18, 177), PT(16, 133), PT(39, 133),
    PT(39, 137), PT(42, 137), PT(42, 161), PT(48, 161), PT(48, 186), PT(16, 186),
    PT(16, 133), PT(15, 132), PT(40, 132), PT(40, 136), PT(43, 136), PT(43, 160),
    PT(49, 160), PT(49, 187), PT(15, 187), PT(15, 132), PT(24, 138), PT(25, 138),
    PT(25, 139), PT(24, 139), PT(36, 152), PT(37, 152), PT(37, 153), PT(36, 153),
    PT(28, 165), PT(29, 165), PT(29, 166), PT(28, 166), PT(21, 175), PT(22, 175),
    PT(22, 176), PT(21, 176), PT(17, 190), PT(50, 190), PT(50, 215), PT(48, 215),
    PT(48, 217), PT(19, 217), PT(19, 215), PT(17, 215), PT(17, 190), PT(16, 189),
    PT(51, 189), PT(51, 216), PT(49, 216), PT(49, 218), PT(18, 218), PT(18, 216),
    PT(16, 216), PT(16, 189), PT(57, 155), PT(72, 155), PT(72, 160), PT(57, 160),
    PT(76, 156), PT(114, 156), PT(114, 159), PT(76, 159), PT(76, 156), PT(75, 155),
    PT(115, 155), PT(115, 160), PT(75, 160), PT(75, 155), PT(133, 156), PT(171, 156),
    PT(171, 159), PT(133, 159), PT(133, 156), PT(132, 155), PT(172, 155), PT(172, 160),
    PT(132, 160), PT(132, 155), PT(175, 155), PT(190, 155), PT(190, 160), PT(175, 160),
};

static const FrameShape s_tactical_shapes[] = {
    POLY(0, 34, 1, 1, 199, 227, 1), // the border with its stepped corners
    POLY(34, 4, 16, 3, 17, 30.5, 4), // an upright line of the funnel's grid
    POLY(38, 4, 24, 3, 25, 39.75, 4), // an upright line of the funnel's grid
    POLY(42, 4, 32, 3, 33, 49.0625, 4), // an upright line of the funnel's grid
    POLY(46, 4, 40, 3, 41, 58.375, 4), // an upright line of the funnel's grid
    POLY(50, 4, 48, 3, 49, 66.5, 4), // an upright line of the funnel's grid
    POLY(54, 4, 14, 8, 49, 9, 4), // a level line of the funnel's grid
    POLY(58, 4, 14, 16, 49, 17, 4), // a level line of the funnel's grid
    POLY(62, 4, 14, 24, 49, 25, 4), // a level line of the funnel's grid
    POLY(66, 4, 18.3125, 32, 49, 33, 4), // a level line of the funnel's grid
    POLY(70, 4, 25.1875, 40, 49, 41, 4), // a level line of the funnel's grid
    POLY(74, 4, 32.0625, 48, 49, 49, 4), // a level line of the funnel's grid
    POLY(78, 4, 38.9375, 56, 49, 57, 4), // a level line of the funnel's grid
    POLY(82, 4, 45.875, 64, 49, 65, 4), // a level line of the funnel's grid
    POLY(86, 4, 24, 12, 25, 13, 5), // a star on the funnel's grid
    POLY(90, 4, 30, 24, 31, 25, 5), // a star on the funnel's grid
    POLY(94, 4, 42, 40, 43, 41, 5), // a star on the funnel's grid
    POLY(98, 8, 7, 2, 197, 71, 1), // the funnel's line, across the upper gutter
    POLY(106, 6, 12, 2, 47.875, 67.8125, 2), // the funnel's inner line
    POLY(112, 28, 4, 77, 198, 220, 1), // the console's outer line, stepping in down its left side
    POLY(140, 26, 7, 80, 190, 217, 4), // the console's inner line, stepping in down its left side
    POLY(166, 6, 49, 77.5, 197, 149, 1), // the bracket, across the lower gutter
    POLY(172, 14, 46, 80.5, 190, 155, 4), // the bracket's dark line, dipping between the columns
    POLY(186, 10, 24, 84, 33, 89, 1), // an outlined chip over LINK
    POLY(196, 4, 35, 84, 46, 89, 6), // a lit chip over LINK
    POLY(200, 4, 19, 119, 30, 124, 6), // a lit chip under QUIET
    POLY(204, 10, 32, 119, 46, 124, 1), // an outlined chip under QUIET
    POLY(214, 4, 24, 135, 25, 183, 4), // an upright line of the radar's grid
    POLY(218, 4, 32, 135, 33, 183, 4), // an upright line of the radar's grid
    POLY(222, 4, 40, 135, 41, 183, 4), // an upright line of the radar's grid
    POLY(226, 4, 18, 136, 42, 137, 4), // a level line of the radar's grid
    POLY(230, 4, 18, 144, 42, 145, 4), // a level line of the radar's grid
    POLY(234, 4, 18, 152, 42, 153, 4), // a level line of the radar's grid
    POLY(238, 4, 18, 160, 46, 161, 4), // a level line of the radar's grid
    POLY(242, 4, 18, 168, 46, 169, 4), // a level line of the radar's grid
    POLY(246, 4, 18, 176, 46, 177, 4), // a level line of the radar's grid
    POLY(250, 18, 15, 132, 49, 187, 4), // the radar's stepped frame
    POLY(268, 4, 24, 138, 25, 139, 5), // a star on the radar
    POLY(272, 4, 36, 152, 37, 153, 5), // a star on the radar
    POLY(276, 4, 28, 165, 29, 166, 5), // a star on the radar
    POLY(280, 4, 21, 175, 22, 176, 5), // a star on the radar
    POLY(284, 18, 16, 189, 51, 218, 1), // the readout box the coordinates sit in, its lower corners stepping in
    POLY(302, 4, 57, 155, 72, 160, 6), // a lit chip under the bay
    POLY(306, 10, 75, 155, 115, 160, 1), // an outlined chip under the bay
    POLY(316, 10, 132, 155, 172, 160, 1), // an outlined chip under the bay
    POLY(326, 4, 175, 155, 190, 160, 6), // a lit chip under the bay
};

static const FrameArt s_tactical = {s_tactical_shapes, s_tactical_points, ARRAY_LENGTH(s_tactical_shapes)};

static const uint8_t s_tactical_classic[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_tactical_lower_decks[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorPastelYellowARGB8, GColorOrangeARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8};
static const uint8_t s_tactical_lower_decks_padd[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorCelesteARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8};
static const uint8_t s_tactical_nemesis_blue[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBlueMoonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_tactical_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8};
static const uint8_t s_tactical_lower_decks_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_tactical_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_tactical_voyager[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorLibertyARGB8, GColorMelonARGB8, GColorLibertyARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorBlueMoonARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorBlueMoonARGB8};
static const uint8_t s_tactical_voyager_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8};
static const uint8_t s_tactical_deep_space_nine[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorYellowARGB8, GColorPurpureusARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8};
static const uint8_t s_tactical_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_tactical_borg_replica[] = {GColorBlackARGB8, GColorMintGreenARGB8, GColorMintGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8};
static const uint8_t s_tactical_klingon_replica[] = {GColorBlackARGB8, GColorRedARGB8, GColorRedARGB8, GColorOrangeARGB8, GColorWindsorTanARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorDarkCandyAppleRedARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorDarkCandyAppleRedARGB8};
static const uint8_t s_tactical_cardassian_replica[] = {GColorBlackARGB8, GColorMelonARGB8, GColorMelonARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorCyanARGB8, GColorCyanARGB8, GColorRoseValeARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8};
static const uint8_t s_tactical_romulan[] = {GColorBlackARGB8, GColorTiffanyBlueARGB8, GColorCyanARGB8, GColorLavenderIndigoARGB8, GColorMidnightGreenARGB8, GColorCelesteARGB8, GColorMediumAquamarineARGB8, GColorDarkGreenARGB8, GColorMayGreenARGB8, GColorIcterineARGB8, GColorMelonARGB8};

// Romulan Tactical Mirrored
static const FramePoint s_tactical_mirrored_points[] = {
    PT(187, 2), PT(5, 2), PT(5, 5), PT(2, 5), PT(2, 223), PT(5, 223),
    PT(5, 226), PT(187, 226), PT(187, 221), PT(193, 221), PT(193, 214), PT(198, 214),
    PT(198, 14), PT(193, 14), PT(193, 7), PT(187, 7), PT(187, 2), PT(188, 1),
    PT(4, 1), PT(4, 4), PT(1, 4), PT(1, 224), PT(4, 224), PT(4, 227),
    PT(188, 227), PT(188, 222), PT(194, 222), PT(194, 215), PT(199, 215), PT(199, 13),
    PT(194, 13), PT(194, 6), PT(188, 6), PT(188, 1), PT(183, 3), PT(184, 3),
    PT(184, 29.3125), PT(183, 30.5), PT(175, 3), PT(176, 3), PT(176, 38.625), PT(175, 39.75),
    PT(167, 3), PT(168, 3), PT(168, 47.9375), PT(167, 49.0625), PT(159, 3), PT(160, 3),
    PT(160, 57.1875), PT(159, 58.375), PT(152, 3), PT(152, 66.5), PT(151, 66.5), PT(151, 3),
    PT(186, 8), PT(186, 9), PT(151, 9), PT(151, 8), PT(186, 16), PT(186, 17),
    PT(151, 17), PT(151, 16), PT(186, 24), PT(186, 25), PT(151, 25), PT(151, 24),
    PT(181.6875, 32), PT(180.8125, 33), PT(151, 33), PT(151, 32), PT(174.8125, 40), PT(173.9375, 41),
    PT(151, 41), PT(151, 40), PT(167.9375, 48), PT(167.0625, 49), PT(151, 49), PT(151, 48),
    PT(161.0625, 56), PT(160.1875, 57), PT(151, 57), PT(151, 56), PT(154.125, 64), PT(153.3125, 65),
    PT(151, 65), PT(151, 64), PT(176, 12), PT(175, 12), PT(175, 13), PT(176, 13),
    PT(170, 24), PT(169, 24), PT(169, 25), PT(170, 25), PT(158, 40), PT(157, 40),
    PT(157, 41), PT(158, 41), PT(193, 2), PT(193, 28.375), PT(156.4375, 71), PT(3, 71),
    PT(3, 69), PT(155.5625, 69), PT(191, 27.625), PT(191, 2), PT(188, 2), PT(188, 27.1875),
    PT(152.875, 67.8125), PT(152.125, 67.1875), PT(187, 26.8125), PT(187, 2), PT(2, 83), PT(2, 77),
    PT(196, 77), PT(196, 92), PT(195, 92), PT(195, 121), PT(194, 121), PT(194, 149),
    PT(193, 149), PT(193, 178), PT(192, 178), PT(192, 206), PT(191, 206), PT(191, 220),
    PT(190, 220), PT(190, 205), PT(191, 205), PT(191, 177), PT(192, 177), PT(192, 148),
    PT(193, 148), PT(193, 120), PT(194, 120), PT(194, 91), PT(195, 91), PT(195, 78),
    PT(3, 78), PT(3, 83), PT(10, 80), PT(193, 80), PT(193, 95), PT(192, 95),
    PT(192, 122), PT(191, 122), PT(191, 149), PT(190, 149), PT(190, 177), PT(189, 177),
    PT(189, 204), PT(188, 204), PT(188, 217), PT(187, 217), PT(187, 203), PT(188, 203),
    PT(188, 176), PT(189, 176), PT(189, 148), PT(190, 148), PT(190, 121), PT(191, 121),
    PT(191, 94), PT(192, 94), PT(192, 81), PT(10, 81), PT(151, 77.5), PT(151, 149),
    PT(3, 149), PT(3, 148), PT(150, 148), PT(150, 77.5), PT(154, 80.5), PT(154, 152),
    PT(82.6875, 152), PT(79.6875, 155), PT(73.3125, 155), PT(70.3125, 152), PT(10, 152), PT(10, 151),
    PT(70.6875, 151), PT(73.6875, 154), PT(79.3125, 154), PT(82.3125, 151), PT(153, 151), PT(153, 80.5),
    PT(175, 85), PT(168, 85), PT(168, 88), PT(175, 88), PT(175, 85), PT(176, 84),
    PT(167, 84), PT(167, 89), PT(176, 89), PT(176, 84), PT(165, 84), PT(154, 84),
    PT(154, 89), PT(165, 89), PT(181, 119), PT(170, 119), PT(170, 124), PT(181, 124),
    PT(167, 120), PT(155, 120), PT(155, 123), PT(167, 123), PT(167, 120), PT(168, 119),
    PT(154, 119), PT(154, 124), PT(168, 124), PT(168, 119), PT(176, 135), PT(175, 135),
    PT(175, 183), PT(176, 183), PT(168, 135), PT(167, 135), PT(167, 183), PT(168, 183),
    PT(160, 135), PT(159, 135), PT(159, 183), PT(160, 183), PT(182, 136), PT(158, 136),
    PT(158, 137), PT(182, 137), PT(182, 144), PT(158, 144), PT(158, 145), PT(182, 145),
    PT(182, 152), PT(158, 152), PT(158, 153), PT(182, 153), PT(182, 160), PT(154, 160),
    PT(154, 161), PT(182, 161), PT(182, 168), PT(154, 168), PT(154, 169), PT(182, 169),
    PT(182, 176), PT(154, 176), PT(154, 177), PT(182, 177), PT(184, 133), PT(161, 133),
    PT(161, 137), PT(158, 137), PT(158, 161), PT(152, 161), PT(152, 186), PT(184, 186),
    PT(184, 133), PT(185, 132), PT(160, 132), PT(160, 136), PT(157, 136), PT(157, 160),
    PT(151, 160), PT(151, 187), PT(185, 187), PT(185, 132), PT(176, 138), PT(175, 138),
    PT(175, 139), PT(176, 139), PT(164, 152), PT(163, 152), PT(163, 153), PT(164, 153),
    PT(172, 165), PT(171, 165), PT(171, 166), PT(172, 166), PT(179, 175), PT(178, 175),
    PT(178, 176), PT(179, 176), PT(183, 190), PT(150, 190), PT(150, 215), PT(152, 215),
    PT(152, 217), PT(181, 217), PT(181, 215), PT(183, 215), PT(183, 190), PT(184, 189),
    PT(149, 189), PT(149, 216), PT(151, 216), PT(151, 218), PT(182, 218), PT(182, 216),
    PT(184, 216), PT(184, 189), PT(143, 155), PT(128, 155), PT(128, 160), PT(143, 160),
    PT(124, 156), PT(86, 156), PT(86, 159), PT(124, 159), PT(124, 156), PT(125, 155),
    PT(85, 155), PT(85, 160), PT(125, 160), PT(125, 155), PT(67, 156), PT(29, 156),
    PT(29, 159), PT(67, 159), PT(67, 156), PT(68, 155), PT(28, 155), PT(28, 160),
    PT(68, 160), PT(68, 155), PT(25, 155), PT(10, 155), PT(10, 160), PT(25, 160),
};

static const FrameShape s_tactical_mirrored_shapes[] = {
    POLY(0, 34, 1, 1, 199, 227, 1), // the border with its stepped corners
    POLY(34, 4, 183, 3, 184, 30.5, 4), // an upright line of the funnel's grid
    POLY(38, 4, 175, 3, 176, 39.75, 4), // an upright line of the funnel's grid
    POLY(42, 4, 167, 3, 168, 49.0625, 4), // an upright line of the funnel's grid
    POLY(46, 4, 159, 3, 160, 58.375, 4), // an upright line of the funnel's grid
    POLY(50, 4, 151, 3, 152, 66.5, 4), // an upright line of the funnel's grid
    POLY(54, 4, 151, 8, 186, 9, 4), // a level line of the funnel's grid
    POLY(58, 4, 151, 16, 186, 17, 4), // a level line of the funnel's grid
    POLY(62, 4, 151, 24, 186, 25, 4), // a level line of the funnel's grid
    POLY(66, 4, 151, 32, 181.6875, 33, 4), // a level line of the funnel's grid
    POLY(70, 4, 151, 40, 174.8125, 41, 4), // a level line of the funnel's grid
    POLY(74, 4, 151, 48, 167.9375, 49, 4), // a level line of the funnel's grid
    POLY(78, 4, 151, 56, 161.0625, 57, 4), // a level line of the funnel's grid
    POLY(82, 4, 151, 64, 154.125, 65, 4), // a level line of the funnel's grid
    POLY(86, 4, 175, 12, 176, 13, 5), // a star on the funnel's grid
    POLY(90, 4, 169, 24, 170, 25, 5), // a star on the funnel's grid
    POLY(94, 4, 157, 40, 158, 41, 5), // a star on the funnel's grid
    POLY(98, 8, 3, 2, 193, 71, 1), // the funnel's line, across the upper gutter
    POLY(106, 6, 152.125, 2, 188, 67.8125, 2), // the funnel's inner line
    POLY(112, 28, 2, 77, 196, 220, 1), // the console's outer line, stepping in down its left side
    POLY(140, 26, 10, 80, 193, 217, 4), // the console's inner line, stepping in down its left side
    POLY(166, 6, 3, 77.5, 151, 149, 1), // the bracket, across the lower gutter
    POLY(172, 14, 10, 80.5, 154, 155, 4), // the bracket's dark line, dipping between the columns
    POLY(186, 10, 167, 84, 176, 89, 1), // an outlined chip over LINK
    POLY(196, 4, 154, 84, 165, 89, 6), // a lit chip over LINK
    POLY(200, 4, 170, 119, 181, 124, 6), // a lit chip under QUIET
    POLY(204, 10, 154, 119, 168, 124, 1), // an outlined chip under QUIET
    POLY(214, 4, 175, 135, 176, 183, 4), // an upright line of the radar's grid
    POLY(218, 4, 167, 135, 168, 183, 4), // an upright line of the radar's grid
    POLY(222, 4, 159, 135, 160, 183, 4), // an upright line of the radar's grid
    POLY(226, 4, 158, 136, 182, 137, 4), // a level line of the radar's grid
    POLY(230, 4, 158, 144, 182, 145, 4), // a level line of the radar's grid
    POLY(234, 4, 158, 152, 182, 153, 4), // a level line of the radar's grid
    POLY(238, 4, 154, 160, 182, 161, 4), // a level line of the radar's grid
    POLY(242, 4, 154, 168, 182, 169, 4), // a level line of the radar's grid
    POLY(246, 4, 154, 176, 182, 177, 4), // a level line of the radar's grid
    POLY(250, 18, 151, 132, 185, 187, 4), // the radar's stepped frame
    POLY(268, 4, 175, 138, 176, 139, 5), // a star on the radar
    POLY(272, 4, 163, 152, 164, 153, 5), // a star on the radar
    POLY(276, 4, 171, 165, 172, 166, 5), // a star on the radar
    POLY(280, 4, 178, 175, 179, 176, 5), // a star on the radar
    POLY(284, 18, 149, 189, 184, 218, 1), // the readout box the coordinates sit in, its lower corners stepping in
    POLY(302, 4, 128, 155, 143, 160, 6), // a lit chip under the bay
    POLY(306, 10, 85, 155, 125, 160, 1), // an outlined chip under the bay
    POLY(316, 10, 28, 155, 68, 160, 1), // an outlined chip under the bay
    POLY(326, 4, 10, 155, 25, 160, 6), // a lit chip under the bay
};

static const FrameArt s_tactical_mirrored = {s_tactical_mirrored_shapes, s_tactical_mirrored_points, ARRAY_LENGTH(s_tactical_mirrored_shapes)};

static const uint8_t s_tactical_mirrored_classic[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_tactical_mirrored_lower_decks[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorPastelYellowARGB8, GColorOrangeARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8};
static const uint8_t s_tactical_mirrored_lower_decks_padd[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorCelesteARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8};
static const uint8_t s_tactical_mirrored_nemesis_blue[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBlueMoonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_tactical_mirrored_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8};
static const uint8_t s_tactical_mirrored_lower_decks_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_tactical_mirrored_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_tactical_mirrored_voyager[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorLibertyARGB8, GColorMelonARGB8, GColorLibertyARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorBlueMoonARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorBlueMoonARGB8};
static const uint8_t s_tactical_mirrored_voyager_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8};
static const uint8_t s_tactical_mirrored_deep_space_nine[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorYellowARGB8, GColorPurpureusARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8};
static const uint8_t s_tactical_mirrored_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_tactical_mirrored_borg_replica[] = {GColorBlackARGB8, GColorMintGreenARGB8, GColorMintGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8};
static const uint8_t s_tactical_mirrored_klingon_replica[] = {GColorBlackARGB8, GColorRedARGB8, GColorRedARGB8, GColorOrangeARGB8, GColorWindsorTanARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorDarkCandyAppleRedARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorDarkCandyAppleRedARGB8};
static const uint8_t s_tactical_mirrored_cardassian_replica[] = {GColorBlackARGB8, GColorMelonARGB8, GColorMelonARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorCyanARGB8, GColorCyanARGB8, GColorRoseValeARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8};
static const uint8_t s_tactical_mirrored_romulan[] = {GColorBlackARGB8, GColorTiffanyBlueARGB8, GColorCyanARGB8, GColorLavenderIndigoARGB8, GColorMidnightGreenARGB8, GColorCelesteARGB8, GColorMediumAquamarineARGB8, GColorDarkGreenARGB8, GColorMayGreenARGB8, GColorIcterineARGB8, GColorMelonARGB8};

const FrameLook frame_romulan_tactical_looks[FRAME_THEMES] = {
    {&s_tactical, s_tactical_classic}, // Classic
    {&s_tactical, s_tactical_lower_decks}, // Lower Decks
    {&s_tactical, s_tactical_lower_decks_padd}, // Lower Decks PADD
    {&s_tactical, s_tactical_nemesis_blue}, // Nemesis Blue
    {&s_tactical, s_tactical_mono}, // Mono
    {&s_tactical, s_tactical_lower_decks_mono}, // Lower Decks Mono
    {&s_tactical, s_tactical_lower_decks_padd_mono}, // Lower Decks PADD Mono
    {&s_tactical, s_tactical_voyager}, // Voyager
    {&s_tactical, s_tactical_voyager_mono}, // Voyager Mono
    {&s_tactical, s_tactical_deep_space_nine}, // Deep Space Nine
    {&s_tactical, s_tactical_defiant}, // Defiant
    {&s_tactical, s_tactical_borg_replica}, // Borg Replica
    {&s_tactical, s_tactical_klingon_replica}, // Klingon Replica
    {&s_tactical, s_tactical_cardassian_replica}, // Cardassian Replica
    {&s_tactical, s_tactical_romulan}, // Romulan
};

const FrameLook frame_romulan_tactical_mirrored_looks[FRAME_THEMES] = {
    {&s_tactical_mirrored, s_tactical_mirrored_classic}, // Classic
    {&s_tactical_mirrored, s_tactical_mirrored_lower_decks}, // Lower Decks
    {&s_tactical_mirrored, s_tactical_mirrored_lower_decks_padd}, // Lower Decks PADD
    {&s_tactical_mirrored, s_tactical_mirrored_nemesis_blue}, // Nemesis Blue
    {&s_tactical_mirrored, s_tactical_mirrored_mono}, // Mono
    {&s_tactical_mirrored, s_tactical_mirrored_lower_decks_mono}, // Lower Decks Mono
    {&s_tactical_mirrored, s_tactical_mirrored_lower_decks_padd_mono}, // Lower Decks PADD Mono
    {&s_tactical_mirrored, s_tactical_mirrored_voyager}, // Voyager
    {&s_tactical_mirrored, s_tactical_mirrored_voyager_mono}, // Voyager Mono
    {&s_tactical_mirrored, s_tactical_mirrored_deep_space_nine}, // Deep Space Nine
    {&s_tactical_mirrored, s_tactical_mirrored_defiant}, // Defiant
    {&s_tactical_mirrored, s_tactical_mirrored_borg_replica}, // Borg Replica
    {&s_tactical_mirrored, s_tactical_mirrored_klingon_replica}, // Klingon Replica
    {&s_tactical_mirrored, s_tactical_mirrored_cardassian_replica}, // Cardassian Replica
    {&s_tactical_mirrored, s_tactical_mirrored_romulan}, // Romulan
};
