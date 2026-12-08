/**
 * @file tactical.c
 * @brief The Klingon Tactical frame and its mirrored frame as shapes, and the colours each theme paints it in.
 *
 * The frame keeps to the left strip, the two gutters, and the border, since the panels fill the three
 * grids. The watch draws the LINK and QUIET lamps on the lamp block, each in a black cut of its own,
 * the battery ladder against the corner strut, and the latitude and longitude against the readout band.
 * The mirrored frame is the same frame flipped across the face, and the watch moves its panels left
 * to meet it.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "klingon.h"

// Klingon Tactical
static const FramePoint s_tactical_points[] = {
    PT(13.6875, 2), PT(194.3125, 2), PT(198, 5.6875), PT(198, 222.3125), PT(194.3125, 226), PT(13.6875, 226),
    PT(2, 214.3125), PT(2, 13.6875), PT(13.6875, 2), PT(13.3125, 1), PT(194.6875, 1), PT(199, 5.3125),
    PT(199, 222.6875), PT(194.6875, 227), PT(13.3125, 227), PT(1, 214.6875), PT(1, 13.3125), PT(13.3125, 1),
    PT(11, 26), PT(26.5, 11), PT(40.5, 11), PT(14.5, 67.5), PT(11, 67.5), PT(24, 4.5),
    PT(49.375, 4.5), PT(47.625, 8.5), PT(25.5, 8.5), PT(8.5, 23.5), PT(8.5, 150.5), PT(4.5, 150.5),
    PT(4.5, 22), PT(8, 69.5), PT(190, 69.5), PT(196, 73.5), PT(190, 77.5), PT(64, 77.5),
    PT(60, 74.5), PT(8, 74.5), PT(132, 69.5), PT(186, 69.5), PT(186, 77.5), PT(132, 77.5),
    PT(132, 75.5), PT(154, 75.5), PT(154, 77), PT(132, 77), PT(135, 72), PT(136.5, 72),
    PT(136.5, 79), PT(135, 79), PT(138.5, 69), PT(140, 69), PT(140, 77), PT(138.5, 77),
    PT(142, 73), PT(143.5, 73), PT(143.5, 77), PT(142, 77), PT(145.5, 70), PT(147, 70),
    PT(147, 80), PT(145.5, 80), PT(149, 72.5), PT(150.5, 72.5), PT(150.5, 77), PT(149, 77),
    PT(162, 69), PT(182, 69), PT(172, 81.5), PT(165.1875, 70.8125), PT(178.8125, 70.8125), PT(172, 79.3125),
    PT(167, 71.8125), PT(177, 71.8125), PT(172, 78), PT(168.8125, 72.875), PT(175.1875, 72.875), PT(172, 76.8125),
    PT(170.1875, 73.625), PT(173.8125, 73.625), PT(172, 75.8125), PT(66, 77.6875), PT(70, 77.6875), PT(70, 74),
    PT(72, 77.6875), PT(76, 77.6875), PT(76, 74), PT(78, 77.6875), PT(82, 77.6875), PT(82, 74),
    PT(84, 77.6875), PT(88, 77.6875), PT(88, 74), PT(90, 77.6875), PT(94, 77.6875), PT(94, 74),
    PT(16, 69.5), PT(20.5, 69.5), PT(49.375, 4.5), PT(44.875, 4.5), PT(13, 29), PT(15, 29),
    PT(15, 31), PT(13, 31), PT(18, 43), PT(20, 43), PT(20, 45), PT(18, 45),
    PT(11, 55), PT(13, 55), PT(13, 57), PT(11, 57), PT(4.5, 150.5), PT(117.5, 150.5),
    PT(123.5, 156), PT(129.5, 150.5), PT(190, 150.5), PT(194, 152.5), PT(190, 154.5), PT(129.5, 154.5),
    PT(123.5, 160), PT(117.5, 154.5), PT(6.5, 154.5), PT(4.5, 152.5), PT(58, 150), PT(59, 150),
    PT(59, 155), PT(58, 155), PT(62, 150), PT(63, 150), PT(63, 155), PT(62, 155),
    PT(66, 150), PT(67, 150), PT(67, 155), PT(66, 155), PT(70, 150), PT(71, 150),
    PT(71, 155), PT(70, 155), PT(74, 150), PT(77, 150), PT(77, 155), PT(74, 155),
    PT(172, 150), PT(175, 150), PT(175, 155), PT(172, 155), PT(178, 150), PT(179, 150),
    PT(179, 155), PT(178, 155), PT(182, 150), PT(183, 150), PT(183, 155), PT(182, 155),
    PT(186, 150), PT(187, 150), PT(187, 155), PT(186, 155), PT(8.5, 86), PT(47, 86),
    PT(45.6875, 89), PT(8.5, 89), PT(8.5, 91.5), PT(44, 91.5), PT(42.875, 94), PT(8.5, 94),
    PT(8.5, 96.5), PT(43, 96.5), PT(49, 110), PT(49, 139), PT(47.6875, 142), PT(8.5, 142),
    PT(8.5, 118.25), PT(49, 118.25), PT(49, 120.25), PT(8.5, 120.25), PT(10.4375, 112.875), PT(17.5, 101.375),
    PT(24.5625, 112.875), PT(10.4375, 125.625), PT(24.5625, 125.625), PT(17.5, 137.125), PT(21, 154.5), PT(24.5, 154.5),
    PT(48.0625, 207.5), PT(42.75, 203.5), PT(19.5625, 158), PT(23.0625, 158), PT(26.625, 166), PT(23.125, 166),
    PT(8, 203.5), PT(43.75, 203.5), PT(48.0625, 207.5), PT(6.1875, 207.5), PT(8, 165), PT(10, 165),
    PT(10, 167), PT(8, 167), PT(15, 172), PT(17, 172), PT(17, 174), PT(15, 174),
};

static const FrameShape s_tactical_shapes[] = {
    POLY(0, 18, 1, 1, 199, 227, 1), // the border
    MESH(18, 5, 11, 11, 40.5, 67.5, 10, 1, 5), // the corner loop's mesh, as on Chang's display
    POLY(23, 8, 4.5, 4.5, 49.375, 150.5, 6), // the top arm, its corner cut, and the rail down to the chin bar
    POLY(31, 7, 8, 69.5, 196, 77.5, 6), // the upper strut, deepening on the slant and pointed at its end
    POLY(38, 4, 132, 69.5, 186, 77.5, 0), // the cut in the upper strut for Chang's top right
    POLY(42, 4, 132, 75.5, 154, 77, 6), // the thin arm through the cut
    POLY(46, 4, 135, 72, 136.5, 79, 6), // a bar chart spike
    POLY(50, 4, 138.5, 69, 140, 77, 6), // a bar chart spike
    POLY(54, 4, 142, 73, 143.5, 77, 6), // a bar chart spike
    POLY(58, 4, 145.5, 70, 147, 80, 6), // a bar chart spike
    POLY(62, 4, 149, 72.5, 150.5, 77, 6), // a bar chart spike
    POLY(66, 3, 162, 69, 182, 81.5, 6), // the target's outer triangle
    POLY(69, 3, 165.1875, 70.8125, 178.8125, 79.3125, 0), // the gap inside it
    POLY(72, 3, 167, 71.8125, 177, 78, 6), // the target's middle triangle
    POLY(75, 3, 168.8125, 72.875, 175.1875, 76.8125, 0), // the gap inside that
    POLY(78, 3, 170.1875, 73.625, 173.8125, 75.8125, 2), // the target's lit centre
    POLY(81, 3, 66, 74, 70, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(84, 3, 72, 74, 76, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(87, 3, 78, 74, 82, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(90, 3, 84, 74, 88, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(93, 3, 90, 74, 94, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(96, 4, 16, 4.5, 49.375, 69.5, 6), // the corner strut, closing the loop
    POLY(100, 4, 13, 29, 15, 31, 3), // a blip in the loop
    POLY(104, 4, 18, 43, 20, 45, 3), // a blip in the loop
    POLY(108, 4, 11, 55, 13, 57, 3), // a blip in the loop
    POLY(112, 12, 4.5, 150.5, 194, 160, 6), // the chin bar, with its V between the columns
    POLY(124, 4, 58, 150, 59, 155, 0), // a slit in the chin bar
    POLY(128, 4, 62, 150, 63, 155, 0), // a slit in the chin bar
    POLY(132, 4, 66, 150, 67, 155, 0), // a slit in the chin bar
    POLY(136, 4, 70, 150, 71, 155, 0), // a slit in the chin bar
    POLY(140, 4, 74, 150, 77, 155, 0), // a slit in the chin bar
    POLY(144, 4, 172, 150, 175, 155, 0), // a slit in the chin bar
    POLY(148, 4, 178, 150, 179, 155, 0), // a slit in the chin bar
    POLY(152, 4, 182, 150, 183, 155, 0), // a slit in the chin bar
    POLY(156, 4, 186, 150, 187, 155, 0), // a slit in the chin bar
    POLY(160, 4, 8.5, 86, 47, 89, 6), // the lamp block's first stepped bar
    POLY(164, 4, 8.5, 91.5, 44, 94, 6), // its second stepped bar
    POLY(168, 6, 8.5, 96.5, 49, 142, 6), // the lamp block, its top corner cut on the slant
    POLY(174, 4, 8.5, 118.25, 49, 120.25, 0), // the slit between LINK and QUIET
    POLY(184, 4, 21, 154.5, 48.0625, 207.5, 6), // the readout band on the slant off the chin bar
    POLY(188, 4, 19.5625, 158, 26.625, 166, 6), // the band's slanted step
    POLY(192, 4, 6.1875, 203.5, 48.0625, 207.5, 6), // the bar the band turns into under the coordinates
    POLY(196, 4, 8, 165, 10, 167, 3), // a blip by the readout
    POLY(200, 4, 15, 172, 17, 174, 3), // a blip by the readout
};

static const FrameArt s_tactical = {s_tactical_shapes, s_tactical_points, ARRAY_LENGTH(s_tactical_shapes)};

static const uint8_t s_tactical_classic[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8, GColorPictonBlueARGB8};
static const uint8_t s_tactical_lower_decks[] = {GColorBlackARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8, GColorChromeYellowARGB8};
static const uint8_t s_tactical_lower_decks_padd[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8, GColorPictonBlueARGB8};
static const uint8_t s_tactical_nemesis_blue[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBlueMoonARGB8, GColorPictonBlueARGB8};
static const uint8_t s_tactical_mono[] = {GColorBlackARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8};
static const uint8_t s_tactical_lower_decks_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_tactical_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_tactical_voyager[] = {GColorBlackARGB8, GColorBlueMoonARGB8, GColorChromeYellowARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorLibertyARGB8};
static const uint8_t s_tactical_voyager_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_tactical_deep_space_nine[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorChromeYellowARGB8};
static const uint8_t s_tactical_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_tactical_borg_replica[] = {GColorBlackARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMintGreenARGB8};
static const uint8_t s_tactical_klingon[] = {GColorBlackARGB8, GColorDarkCandyAppleRedARGB8, GColorChromeYellowARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorWindsorTanARGB8, GColorRedARGB8};
static const uint8_t s_tactical_cardassian_replica[] = {GColorBlackARGB8, GColorRoseValeARGB8, GColorCyanARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorVividCeruleanARGB8, GColorMelonARGB8};
static const uint8_t s_tactical_romulan_replica[] = {GColorBlackARGB8, GColorFollyARGB8, GColorMayGreenARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorMayGreenARGB8, GColorVividCeruleanARGB8};

// Klingon Tactical Mirrored
static const FramePoint s_tactical_mirrored_points[] = {
    PT(186.3125, 2), PT(5.6875, 2), PT(2, 5.6875), PT(2, 222.3125), PT(5.6875, 226), PT(186.3125, 226),
    PT(198, 214.3125), PT(198, 13.6875), PT(186.3125, 2), PT(186.6875, 1), PT(5.3125, 1), PT(1, 5.3125),
    PT(1, 222.6875), PT(5.3125, 227), PT(186.6875, 227), PT(199, 214.6875), PT(199, 13.3125), PT(186.6875, 1),
    PT(189, 26), PT(173.5, 11), PT(159.5, 11), PT(185.5, 67.5), PT(189, 67.5), PT(176, 4.5),
    PT(150.625, 4.5), PT(152.375, 8.5), PT(174.5, 8.5), PT(191.5, 23.5), PT(191.5, 150.5), PT(195.5, 150.5),
    PT(195.5, 22), PT(192, 69.5), PT(10, 69.5), PT(4, 73.5), PT(10, 77.5), PT(136, 77.5),
    PT(140, 74.5), PT(192, 74.5), PT(68, 69.5), PT(14, 69.5), PT(14, 77.5), PT(68, 77.5),
    PT(68, 75.5), PT(46, 75.5), PT(46, 77), PT(68, 77), PT(65, 72), PT(63.5, 72),
    PT(63.5, 79), PT(65, 79), PT(61.5, 69), PT(60, 69), PT(60, 77), PT(61.5, 77),
    PT(58, 73), PT(56.5, 73), PT(56.5, 77), PT(58, 77), PT(54.5, 70), PT(53, 70),
    PT(53, 80), PT(54.5, 80), PT(51, 72.5), PT(49.5, 72.5), PT(49.5, 77), PT(51, 77),
    PT(38, 69), PT(18, 69), PT(28, 81.5), PT(34.8125, 70.8125), PT(21.1875, 70.8125), PT(28, 79.3125),
    PT(33, 71.8125), PT(23, 71.8125), PT(28, 78), PT(31.1875, 72.875), PT(24.8125, 72.875), PT(28, 76.8125),
    PT(29.8125, 73.625), PT(26.1875, 73.625), PT(28, 75.8125), PT(134, 77.6875), PT(130, 77.6875), PT(130, 74),
    PT(128, 77.6875), PT(124, 77.6875), PT(124, 74), PT(122, 77.6875), PT(118, 77.6875), PT(118, 74),
    PT(116, 77.6875), PT(112, 77.6875), PT(112, 74), PT(110, 77.6875), PT(106, 77.6875), PT(106, 74),
    PT(184, 69.5), PT(179.5, 69.5), PT(150.625, 4.5), PT(155.125, 4.5), PT(187, 29), PT(185, 29),
    PT(185, 31), PT(187, 31), PT(182, 43), PT(180, 43), PT(180, 45), PT(182, 45),
    PT(189, 55), PT(187, 55), PT(187, 57), PT(189, 57), PT(195.5, 150.5), PT(82.5, 150.5),
    PT(76.5, 156), PT(70.5, 150.5), PT(10, 150.5), PT(6, 152.5), PT(10, 154.5), PT(70.5, 154.5),
    PT(76.5, 160), PT(82.5, 154.5), PT(193.5, 154.5), PT(195.5, 152.5), PT(142, 150), PT(141, 150),
    PT(141, 155), PT(142, 155), PT(138, 150), PT(137, 150), PT(137, 155), PT(138, 155),
    PT(134, 150), PT(133, 150), PT(133, 155), PT(134, 155), PT(130, 150), PT(129, 150),
    PT(129, 155), PT(130, 155), PT(126, 150), PT(123, 150), PT(123, 155), PT(126, 155),
    PT(28, 150), PT(25, 150), PT(25, 155), PT(28, 155), PT(22, 150), PT(21, 150),
    PT(21, 155), PT(22, 155), PT(18, 150), PT(17, 150), PT(17, 155), PT(18, 155),
    PT(14, 150), PT(13, 150), PT(13, 155), PT(14, 155), PT(191.5, 86), PT(153, 86),
    PT(154.3125, 89), PT(191.5, 89), PT(191.5, 91.5), PT(156, 91.5), PT(157.125, 94), PT(191.5, 94),
    PT(191.5, 96.5), PT(157, 96.5), PT(151, 110), PT(151, 139), PT(152.3125, 142), PT(191.5, 142),
    PT(191.5, 118.25), PT(151, 118.25), PT(151, 120.25), PT(191.5, 120.25), PT(189.5625, 112.875), PT(182.5, 101.375),
    PT(175.4375, 112.875), PT(189.5625, 125.625), PT(175.4375, 125.625), PT(182.5, 137.125), PT(179, 154.5), PT(175.5, 154.5),
    PT(151.9375, 207.5), PT(157.25, 203.5), PT(180.4375, 158), PT(176.9375, 158), PT(173.375, 166), PT(176.875, 166),
    PT(192, 203.5), PT(156.25, 203.5), PT(151.9375, 207.5), PT(193.8125, 207.5), PT(192, 165), PT(190, 165),
    PT(190, 167), PT(192, 167), PT(185, 172), PT(183, 172), PT(183, 174), PT(185, 174),
};

static const FrameShape s_tactical_mirrored_shapes[] = {
    POLY(0, 18, 1, 1, 199, 227, 1), // the border
    MESH(18, 5, 159.5, 11, 189, 67.5, 10, 1, 5), // the corner loop's mesh, as on Chang's display
    POLY(23, 8, 150.625, 4.5, 195.5, 150.5, 6), // the top arm, its corner cut, and the rail down to the chin bar
    POLY(31, 7, 4, 69.5, 192, 77.5, 6), // the upper strut, deepening on the slant and pointed at its end
    POLY(38, 4, 14, 69.5, 68, 77.5, 0), // the cut in the upper strut for Chang's top right
    POLY(42, 4, 46, 75.5, 68, 77, 6), // the thin arm through the cut
    POLY(46, 4, 63.5, 72, 65, 79, 6), // a bar chart spike
    POLY(50, 4, 60, 69, 61.5, 77, 6), // a bar chart spike
    POLY(54, 4, 56.5, 73, 58, 77, 6), // a bar chart spike
    POLY(58, 4, 53, 70, 54.5, 80, 6), // a bar chart spike
    POLY(62, 4, 49.5, 72.5, 51, 77, 6), // a bar chart spike
    POLY(66, 3, 18, 69, 38, 81.5, 6), // the target's outer triangle
    POLY(69, 3, 21.1875, 70.8125, 34.8125, 79.3125, 0), // the gap inside it
    POLY(72, 3, 23, 71.8125, 33, 78, 6), // the target's middle triangle
    POLY(75, 3, 24.8125, 72.875, 31.1875, 76.8125, 0), // the gap inside that
    POLY(78, 3, 26.1875, 73.625, 29.8125, 75.8125, 2), // the target's lit centre
    POLY(81, 3, 130, 74, 134, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(84, 3, 124, 74, 128, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(87, 3, 118, 74, 122, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(90, 3, 112, 74, 116, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(93, 3, 106, 74, 110, 77.6875, 0), // a sawtooth notch under the upper strut
    POLY(96, 4, 150.625, 4.5, 184, 69.5, 6), // the corner strut, closing the loop
    POLY(100, 4, 185, 29, 187, 31, 3), // a blip in the loop
    POLY(104, 4, 180, 43, 182, 45, 3), // a blip in the loop
    POLY(108, 4, 187, 55, 189, 57, 3), // a blip in the loop
    POLY(112, 12, 6, 150.5, 195.5, 160, 6), // the chin bar, with its V between the columns
    POLY(124, 4, 141, 150, 142, 155, 0), // a slit in the chin bar
    POLY(128, 4, 137, 150, 138, 155, 0), // a slit in the chin bar
    POLY(132, 4, 133, 150, 134, 155, 0), // a slit in the chin bar
    POLY(136, 4, 129, 150, 130, 155, 0), // a slit in the chin bar
    POLY(140, 4, 123, 150, 126, 155, 0), // a slit in the chin bar
    POLY(144, 4, 25, 150, 28, 155, 0), // a slit in the chin bar
    POLY(148, 4, 21, 150, 22, 155, 0), // a slit in the chin bar
    POLY(152, 4, 17, 150, 18, 155, 0), // a slit in the chin bar
    POLY(156, 4, 13, 150, 14, 155, 0), // a slit in the chin bar
    POLY(160, 4, 153, 86, 191.5, 89, 6), // the lamp block's first stepped bar
    POLY(164, 4, 156, 91.5, 191.5, 94, 6), // its second stepped bar
    POLY(168, 6, 151, 96.5, 191.5, 142, 6), // the lamp block, its top corner cut on the slant
    POLY(174, 4, 151, 118.25, 191.5, 120.25, 0), // the slit between LINK and QUIET
    POLY(184, 4, 151.9375, 154.5, 179, 207.5, 6), // the readout band on the slant off the chin bar
    POLY(188, 4, 173.375, 158, 180.4375, 166, 6), // the band's slanted step
    POLY(192, 4, 151.9375, 203.5, 193.8125, 207.5, 6), // the bar the band turns into under the coordinates
    POLY(196, 4, 190, 165, 192, 167, 3), // a blip by the readout
    POLY(200, 4, 183, 172, 185, 174, 3), // a blip by the readout
};

static const FrameArt s_tactical_mirrored = {s_tactical_mirrored_shapes, s_tactical_mirrored_points, ARRAY_LENGTH(s_tactical_mirrored_shapes)};

static const uint8_t s_tactical_mirrored_classic[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8, GColorPictonBlueARGB8};
static const uint8_t s_tactical_mirrored_lower_decks[] = {GColorBlackARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8, GColorChromeYellowARGB8};
static const uint8_t s_tactical_mirrored_lower_decks_padd[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8, GColorPictonBlueARGB8};
static const uint8_t s_tactical_mirrored_nemesis_blue[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBlueMoonARGB8, GColorPictonBlueARGB8};
static const uint8_t s_tactical_mirrored_mono[] = {GColorBlackARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8};
static const uint8_t s_tactical_mirrored_lower_decks_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_tactical_mirrored_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_tactical_mirrored_voyager[] = {GColorBlackARGB8, GColorBlueMoonARGB8, GColorChromeYellowARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorLibertyARGB8};
static const uint8_t s_tactical_mirrored_voyager_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_tactical_mirrored_deep_space_nine[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorChromeYellowARGB8};
static const uint8_t s_tactical_mirrored_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_tactical_mirrored_borg_replica[] = {GColorBlackARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMintGreenARGB8};
static const uint8_t s_tactical_mirrored_klingon[] = {GColorBlackARGB8, GColorDarkCandyAppleRedARGB8, GColorChromeYellowARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorWindsorTanARGB8, GColorRedARGB8};
static const uint8_t s_tactical_mirrored_cardassian_replica[] = {GColorBlackARGB8, GColorRoseValeARGB8, GColorCyanARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorVividCeruleanARGB8, GColorMelonARGB8};
static const uint8_t s_tactical_mirrored_romulan_replica[] = {GColorBlackARGB8, GColorFollyARGB8, GColorMayGreenARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorMayGreenARGB8, GColorVividCeruleanARGB8};

const FrameLook frame_klingon_tactical_looks[FRAME_THEMES] = {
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
    {&s_tactical, s_tactical_klingon}, // Klingon
    {&s_tactical, s_tactical_cardassian_replica}, // Cardassian Replica
    {&s_tactical, s_tactical_romulan_replica}, // Romulan Replica
};

const FrameLook frame_klingon_tactical_mirrored_looks[FRAME_THEMES] = {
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
    {&s_tactical_mirrored, s_tactical_mirrored_klingon}, // Klingon
    {&s_tactical_mirrored, s_tactical_mirrored_cardassian_replica}, // Cardassian Replica
    {&s_tactical_mirrored, s_tactical_mirrored_romulan_replica}, // Romulan Replica
};
