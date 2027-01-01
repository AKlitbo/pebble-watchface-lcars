/**
 * @file stardate.c
 * @brief The Romulan Stardate frame and its mirrored frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "romulan.h"

// Romulan Stardate
static const FramePoint s_stardate_points[] = {
    PT(12, 1), PT(188, 1), PT(188, 6), PT(194, 6), PT(194, 13), PT(199, 13),
    PT(199, 215), PT(194, 215), PT(194, 222), PT(188, 222), PT(188, 227), PT(12, 227),
    PT(12, 222), PT(6, 222), PT(6, 215), PT(1, 215), PT(1, 13), PT(6, 13),
    PT(6, 6), PT(12, 6), PT(12, 1), PT(13, 2), PT(187, 2), PT(187, 7),
    PT(193, 7), PT(193, 14), PT(198, 14), PT(198, 214), PT(193, 214), PT(193, 221),
    PT(187, 221), PT(187, 226), PT(13, 226), PT(13, 221), PT(7, 221), PT(7, 214),
    PT(2, 214), PT(2, 14), PT(7, 14), PT(7, 7), PT(13, 7), PT(13, 2),
    PT(100.5, 16.5), PT(100.5, 10.5), PT(104.5, 10.5), PT(104.5, 0.5), PT(155.5, 0.5), PT(155.5, 10.5),
    PT(159.5, 10.5), PT(159.5, 16.5), PT(100, 17), PT(100, 10), PT(104, 10), PT(104, 0),
    PT(156, 0), PT(156, 10), PT(160, 10), PT(160, 17), PT(100, 17), PT(101, 16),
    PT(101, 11), PT(105, 11), PT(105, 1), PT(155, 1), PT(155, 11), PT(159, 11),
    PT(159, 16), PT(101, 16), PT(113, 3), PT(118, 3), PT(115, 13), PT(110, 13),
    PT(121, 3), PT(126, 3), PT(123, 13), PT(118, 13), PT(129, 3), PT(134, 3),
    PT(131, 13), PT(126, 13), PT(137, 3), PT(142, 3), PT(139, 13), PT(134, 13),
    PT(145, 3), PT(150, 3), PT(147, 13), PT(142, 13), PT(18.5, 55.5), PT(181.5, 55.5),
    PT(181.5, 74), PT(159.625, 118.5), PT(40.375, 118.5), PT(18.5, 74), PT(30, 62), PT(31, 62),
    PT(31, 63), PT(30, 63), PT(171, 66), PT(172, 66), PT(172, 67), PT(171, 67),
    PT(52, 108), PT(53, 108), PT(53, 109), PT(52, 109), PT(148, 104), PT(149, 104),
    PT(149, 105), PT(148, 105), PT(24, 70), PT(25, 70), PT(25, 71), PT(24, 71),
    PT(3, 62), PT(3, 46.5), PT(87, 46.5), PT(87, 42.5), PT(113, 42.5), PT(113, 46.5),
    PT(197, 46.5), PT(197, 62), PT(191, 62), PT(191, 52), PT(187, 52), PT(187, 75.25),
    PT(162.625, 124), PT(37.375, 124), PT(13, 75.25), PT(13, 52), PT(9, 52), PT(9, 62),
    PT(3, 62), PT(5, 60), PT(5, 48.5), PT(89, 48.5), PT(89, 44.5), PT(111, 44.5),
    PT(111, 48.5), PT(195, 48.5), PT(195, 60), PT(193, 60), PT(193, 50), PT(185, 50),
    PT(185, 74.75), PT(161.375, 122), PT(38.625, 122), PT(15, 74.75), PT(15, 50), PT(7, 50),
    PT(7, 60), PT(5, 60), PT(18, 55), PT(182, 55), PT(182, 74.125), PT(159.9375, 119),
    PT(40.0625, 119), PT(18, 74.125), PT(18, 55), PT(19, 56), PT(181, 56), PT(181, 73.875),
    PT(159.3125, 118), PT(40.6875, 118), PT(19, 73.875), PT(19, 56), PT(40, 22), PT(50, 22),
    PT(46, 32), PT(36, 32), PT(160, 22), PT(150, 22), PT(154, 32), PT(164, 32),
    PT(12, 9), PT(22, 9), PT(22, 14), PT(12, 14), PT(12, 9), PT(13, 10),
    PT(21, 10), PT(21, 13), PT(13, 13), PT(13, 10), PT(23.5, 9.5), PT(29.5, 9.5),
    PT(29.5, 13.5), PT(23.5, 13.5), PT(31, 9), PT(41, 9), PT(41, 14), PT(31, 14),
    PT(31, 9), PT(32, 10), PT(40, 10), PT(40, 13), PT(32, 13), PT(32, 10),
    PT(16.5, 15.5), PT(25.5, 15.5), PT(25.5, 19.5), PT(16.5, 19.5), PT(27, 15), PT(37, 15),
    PT(37, 20), PT(27, 20), PT(27, 15), PT(28, 16), PT(36, 16), PT(36, 19),
    PT(28, 19), PT(28, 16), PT(184.5, 84), PT(196, 84), PT(196, 87), PT(186, 87),
    PT(182, 89), PT(196, 89), PT(196, 92), PT(183.5, 92), PT(179.5, 94), PT(196, 94),
    PT(196, 97), PT(181, 97), PT(3.9375, 131), PT(196.0625, 131), PT(189.9375, 203), PT(105.6875, 203),
    PT(102.6875, 206), PT(97.3125, 206), PT(94.3125, 203), PT(10.0625, 203), PT(3.9375, 131), PT(5.0625, 132),
    PT(194.9375, 132), PT(189.0625, 202), PT(105.3125, 202), PT(102.3125, 205), PT(97.6875, 205), PT(94.6875, 202),
    PT(10.9375, 202), PT(5.0625, 132), PT(7.9375, 135), PT(192.0625, 135), PT(186.9375, 200), PT(13.0625, 200),
    PT(7.9375, 135), PT(9.0625, 136), PT(190.9375, 136), PT(186.0625, 199), PT(13.9375, 199), PT(9.0625, 136),
    PT(57, 208), PT(67, 208), PT(64, 218), PT(54, 218), PT(70, 208), PT(80, 208),
    PT(77, 218), PT(67, 218), PT(83, 208), PT(93, 208), PT(90, 218), PT(80, 218),
    PT(96, 208), PT(106, 208), PT(103, 218), PT(93, 218), PT(109, 208), PT(119, 208),
    PT(116, 218), PT(106, 218), PT(122, 208), PT(132, 208), PT(129, 218), PT(119, 218),
    PT(135, 208), PT(145, 208), PT(142, 218), PT(132, 218),
};

static const FrameShape s_stardate_shapes[] = {
    POLY(0, 42, 1, 1, 199, 227, 1),
    POLY(42, 8, 100.5, 0.5, 159.5, 16.5, 0),
    POLY(50, 18, 100, 0, 160, 17, 2),
    POLY(68, 4, 110, 3, 118, 13, 1),
    POLY(72, 4, 118, 3, 126, 13, 7),
    POLY(76, 4, 126, 3, 134, 13, 9),
    POLY(80, 4, 134, 3, 142, 13, 8),
    POLY(84, 4, 142, 3, 150, 13, 10),
    GRID(88, 6, 18.5, 55.5, 181.5, 118.5, 8, 1, 4), // the funnel's grid
    POLY(94, 4, 30, 62, 31, 63, 5),
    POLY(98, 4, 171, 66, 172, 67, 5),
    POLY(102, 4, 52, 108, 53, 109, 5),
    POLY(106, 4, 148, 104, 149, 105, 5),
    POLY(110, 4, 24, 70, 25, 71, 5),
    POLY(114, 38, 3, 42.5, 197, 124, 1),
    POLY(152, 14, 18, 55, 182, 119, 2),
    POLY(166, 4, 36, 22, 50, 32, 6),
    POLY(170, 4, 150, 22, 164, 32, 6),
    POLY(174, 10, 12, 9, 22, 14, 1),
    POLY(184, 4, 23.5, 9.5, 29.5, 13.5, 6),
    POLY(188, 10, 31, 9, 41, 14, 1),
    POLY(198, 4, 16.5, 15.5, 25.5, 19.5, 6),
    POLY(202, 10, 27, 15, 37, 20, 1),
    POLY(212, 4, 184.5, 84, 196, 87, 7),
    POLY(216, 4, 182, 89, 196, 92, 1),
    POLY(220, 4, 179.5, 94, 196, 97, 8),
    POLY(224, 18, 3.9375, 131, 196.0625, 206, 1),
    POLY(242, 10, 7.9375, 135, 192.0625, 200, 4),
    POLY(252, 4, 54, 208, 67, 218, 1),
    POLY(256, 4, 67, 208, 80, 218, 7),
    POLY(260, 4, 80, 208, 93, 218, 9),
    POLY(264, 4, 93, 208, 106, 218, 8),
    POLY(268, 4, 106, 208, 119, 218, 10),
    POLY(272, 4, 119, 208, 132, 218, 1),
    POLY(276, 4, 132, 208, 145, 218, 7),
};

static const FrameArt s_stardate = {s_stardate_shapes, s_stardate_points, ARRAY_LENGTH(s_stardate_shapes)};

static const uint8_t s_stardate_classic[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_stardate_lower_decks[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorPastelYellowARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorMelonARGB8, GColorOrangeARGB8};
static const uint8_t s_stardate_lower_decks_padd[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorCelesteARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorBabyBlueEyesARGB8, GColorCelesteARGB8, GColorLibertyARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8};
static const uint8_t s_stardate_nemesis_blue[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBlueMoonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_stardate_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8};
static const uint8_t s_stardate_lower_decks_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_stardate_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_stardate_voyager[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorLibertyARGB8, GColorMelonARGB8, GColorLibertyARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorMelonARGB8, GColorBlueMoonARGB8, GColorBabyBlueEyesARGB8, GColorBlueMoonARGB8};
static const uint8_t s_stardate_voyager_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8};
static const uint8_t s_stardate_deep_space_nine[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorYellowARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8};
static const uint8_t s_stardate_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorPurpureusARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_stardate_borg_replica[] = {GColorBlackARGB8, GColorMintGreenARGB8, GColorMintGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8};
static const uint8_t s_stardate_klingon_replica[] = {GColorBlackARGB8, GColorRedARGB8, GColorRedARGB8, GColorOrangeARGB8, GColorWindsorTanARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorOrangeARGB8, GColorDarkCandyAppleRedARGB8, GColorRedARGB8, GColorDarkCandyAppleRedARGB8};
static const uint8_t s_stardate_cardassian_replica[] = {GColorBlackARGB8, GColorMelonARGB8, GColorMelonARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorCyanARGB8, GColorCyanARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8};
static const uint8_t s_stardate_romulan[] = {GColorBlackARGB8, GColorTiffanyBlueARGB8, GColorCyanARGB8, GColorLavenderIndigoARGB8, GColorMidnightGreenARGB8, GColorCelesteARGB8, GColorMediumAquamarineARGB8, GColorMayGreenARGB8, GColorDarkGreenARGB8, GColorIcterineARGB8, GColorMelonARGB8};

// Romulan Stardate Mirrored
static const FramePoint s_stardate_mirrored_points[] = {
    PT(12, 1), PT(188, 1), PT(188, 6), PT(194, 6), PT(194, 13), PT(199, 13),
    PT(199, 215), PT(194, 215), PT(194, 222), PT(188, 222), PT(188, 227), PT(12, 227),
    PT(12, 222), PT(6, 222), PT(6, 215), PT(1, 215), PT(1, 13), PT(6, 13),
    PT(6, 6), PT(12, 6), PT(12, 1), PT(13, 2), PT(187, 2), PT(187, 7),
    PT(193, 7), PT(193, 14), PT(198, 14), PT(198, 214), PT(193, 214), PT(193, 221),
    PT(187, 221), PT(187, 226), PT(13, 226), PT(13, 221), PT(7, 221), PT(7, 214),
    PT(2, 214), PT(2, 14), PT(7, 14), PT(7, 7), PT(13, 7), PT(13, 2),
    PT(99.5, 16.5), PT(99.5, 10.5), PT(95.5, 10.5), PT(95.5, 0.5), PT(44.5, 0.5), PT(44.5, 10.5),
    PT(40.5, 10.5), PT(40.5, 16.5), PT(100, 17), PT(100, 10), PT(96, 10), PT(96, 0),
    PT(44, 0), PT(44, 10), PT(40, 10), PT(40, 17), PT(100, 17), PT(99, 16),
    PT(99, 11), PT(95, 11), PT(95, 1), PT(45, 1), PT(45, 11), PT(41, 11),
    PT(41, 16), PT(99, 16), PT(86, 3), PT(91, 3), PT(88, 13), PT(83, 13),
    PT(78, 3), PT(83, 3), PT(80, 13), PT(75, 13), PT(70, 3), PT(75, 3),
    PT(72, 13), PT(67, 13), PT(62, 3), PT(67, 3), PT(64, 13), PT(59, 13),
    PT(54, 3), PT(59, 3), PT(56, 13), PT(51, 13), PT(18.5, 55.5), PT(181.5, 55.5),
    PT(181.5, 74), PT(159.625, 118.5), PT(40.375, 118.5), PT(18.5, 74), PT(30, 62), PT(31, 62),
    PT(31, 63), PT(30, 63), PT(171, 66), PT(172, 66), PT(172, 67), PT(171, 67),
    PT(52, 108), PT(53, 108), PT(53, 109), PT(52, 109), PT(148, 104), PT(149, 104),
    PT(149, 105), PT(148, 105), PT(24, 70), PT(25, 70), PT(25, 71), PT(24, 71),
    PT(3, 62), PT(3, 46.5), PT(87, 46.5), PT(87, 42.5), PT(113, 42.5), PT(113, 46.5),
    PT(197, 46.5), PT(197, 62), PT(191, 62), PT(191, 52), PT(187, 52), PT(187, 75.25),
    PT(162.625, 124), PT(37.375, 124), PT(13, 75.25), PT(13, 52), PT(9, 52), PT(9, 62),
    PT(3, 62), PT(5, 60), PT(5, 48.5), PT(89, 48.5), PT(89, 44.5), PT(111, 44.5),
    PT(111, 48.5), PT(195, 48.5), PT(195, 60), PT(193, 60), PT(193, 50), PT(185, 50),
    PT(185, 74.75), PT(161.375, 122), PT(38.625, 122), PT(15, 74.75), PT(15, 50), PT(7, 50),
    PT(7, 60), PT(5, 60), PT(18, 55), PT(182, 55), PT(182, 74.125), PT(159.9375, 119),
    PT(40.0625, 119), PT(18, 74.125), PT(18, 55), PT(19, 56), PT(181, 56), PT(181, 73.875),
    PT(159.3125, 118), PT(40.6875, 118), PT(19, 73.875), PT(19, 56), PT(40, 22), PT(50, 22),
    PT(46, 32), PT(36, 32), PT(160, 22), PT(150, 22), PT(154, 32), PT(164, 32),
    PT(188, 9), PT(178, 9), PT(178, 14), PT(188, 14), PT(188, 9), PT(187, 10),
    PT(179, 10), PT(179, 13), PT(187, 13), PT(187, 10), PT(176.5, 9.5), PT(170.5, 9.5),
    PT(170.5, 13.5), PT(176.5, 13.5), PT(169, 9), PT(159, 9), PT(159, 14), PT(169, 14),
    PT(169, 9), PT(168, 10), PT(160, 10), PT(160, 13), PT(168, 13), PT(168, 10),
    PT(183.5, 15.5), PT(174.5, 15.5), PT(174.5, 19.5), PT(183.5, 19.5), PT(173, 15), PT(163, 15),
    PT(163, 20), PT(173, 20), PT(173, 15), PT(172, 16), PT(164, 16), PT(164, 19),
    PT(172, 19), PT(172, 16), PT(15.5, 84), PT(4, 84), PT(4, 87), PT(14, 87),
    PT(18, 89), PT(4, 89), PT(4, 92), PT(16.5, 92), PT(20.5, 94), PT(4, 94),
    PT(4, 97), PT(19, 97), PT(3.9375, 131), PT(196.0625, 131), PT(189.9375, 203), PT(105.6875, 203),
    PT(102.6875, 206), PT(97.3125, 206), PT(94.3125, 203), PT(10.0625, 203), PT(3.9375, 131), PT(5.0625, 132),
    PT(194.9375, 132), PT(189.0625, 202), PT(105.3125, 202), PT(102.3125, 205), PT(97.6875, 205), PT(94.6875, 202),
    PT(10.9375, 202), PT(5.0625, 132), PT(7.9375, 135), PT(192.0625, 135), PT(186.9375, 200), PT(13.0625, 200),
    PT(7.9375, 135), PT(9.0625, 136), PT(190.9375, 136), PT(186.0625, 199), PT(13.9375, 199), PT(9.0625, 136),
    PT(57, 208), PT(67, 208), PT(64, 218), PT(54, 218), PT(70, 208), PT(80, 208),
    PT(77, 218), PT(67, 218), PT(83, 208), PT(93, 208), PT(90, 218), PT(80, 218),
    PT(96, 208), PT(106, 208), PT(103, 218), PT(93, 218), PT(109, 208), PT(119, 208),
    PT(116, 218), PT(106, 218), PT(122, 208), PT(132, 208), PT(129, 218), PT(119, 218),
    PT(135, 208), PT(145, 208), PT(142, 218), PT(132, 218),
};

static const FrameShape s_stardate_mirrored_shapes[] = {
    POLY(0, 42, 1, 1, 199, 227, 1),
    POLY(42, 8, 40.5, 0.5, 99.5, 16.5, 0),
    POLY(50, 18, 40, 0, 100, 17, 2),
    POLY(68, 4, 83, 3, 91, 13, 10),
    POLY(72, 4, 75, 3, 83, 13, 8),
    POLY(76, 4, 67, 3, 75, 13, 9),
    POLY(80, 4, 59, 3, 67, 13, 7),
    POLY(84, 4, 51, 3, 59, 13, 1),
    GRID(88, 6, 18.5, 55.5, 181.5, 118.5, 8, 1, 4), // the funnel's grid
    POLY(94, 4, 30, 62, 31, 63, 5),
    POLY(98, 4, 171, 66, 172, 67, 5),
    POLY(102, 4, 52, 108, 53, 109, 5),
    POLY(106, 4, 148, 104, 149, 105, 5),
    POLY(110, 4, 24, 70, 25, 71, 5),
    POLY(114, 38, 3, 42.5, 197, 124, 1),
    POLY(152, 14, 18, 55, 182, 119, 2),
    POLY(166, 4, 36, 22, 50, 32, 6),
    POLY(170, 4, 150, 22, 164, 32, 6),
    POLY(174, 10, 178, 9, 188, 14, 1),
    POLY(184, 4, 170.5, 9.5, 176.5, 13.5, 6),
    POLY(188, 10, 159, 9, 169, 14, 1),
    POLY(198, 4, 174.5, 15.5, 183.5, 19.5, 6),
    POLY(202, 10, 163, 15, 173, 20, 1),
    POLY(212, 4, 4, 84, 15.5, 87, 7),
    POLY(216, 4, 4, 89, 18, 92, 1),
    POLY(220, 4, 4, 94, 20.5, 97, 8),
    POLY(224, 18, 3.9375, 131, 196.0625, 206, 1),
    POLY(242, 10, 7.9375, 135, 192.0625, 200, 4),
    POLY(252, 4, 54, 208, 67, 218, 1),
    POLY(256, 4, 67, 208, 80, 218, 7),
    POLY(260, 4, 80, 208, 93, 218, 9),
    POLY(264, 4, 93, 208, 106, 218, 8),
    POLY(268, 4, 106, 208, 119, 218, 10),
    POLY(272, 4, 119, 208, 132, 218, 1),
    POLY(276, 4, 132, 208, 145, 218, 7),
};

static const FrameArt s_stardate_mirrored = {s_stardate_mirrored_shapes, s_stardate_mirrored_points, ARRAY_LENGTH(s_stardate_mirrored_shapes)};

static const uint8_t s_stardate_mirrored_classic[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_stardate_mirrored_lower_decks[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorPastelYellowARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorMelonARGB8, GColorOrangeARGB8};
static const uint8_t s_stardate_mirrored_lower_decks_padd[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorCelesteARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorBabyBlueEyesARGB8, GColorCelesteARGB8, GColorLibertyARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8};
static const uint8_t s_stardate_mirrored_nemesis_blue[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBlueMoonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_stardate_mirrored_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8};
static const uint8_t s_stardate_mirrored_lower_decks_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_stardate_mirrored_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_stardate_mirrored_voyager[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorLibertyARGB8, GColorMelonARGB8, GColorLibertyARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorMelonARGB8, GColorBlueMoonARGB8, GColorBabyBlueEyesARGB8, GColorBlueMoonARGB8};
static const uint8_t s_stardate_mirrored_voyager_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8};
static const uint8_t s_stardate_mirrored_deep_space_nine[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorYellowARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8};
static const uint8_t s_stardate_mirrored_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorPurpureusARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_stardate_mirrored_borg_replica[] = {GColorBlackARGB8, GColorMintGreenARGB8, GColorMintGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8};
static const uint8_t s_stardate_mirrored_klingon_replica[] = {GColorBlackARGB8, GColorRedARGB8, GColorRedARGB8, GColorOrangeARGB8, GColorWindsorTanARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorOrangeARGB8, GColorDarkCandyAppleRedARGB8, GColorRedARGB8, GColorDarkCandyAppleRedARGB8};
static const uint8_t s_stardate_mirrored_cardassian_replica[] = {GColorBlackARGB8, GColorMelonARGB8, GColorMelonARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorCyanARGB8, GColorCyanARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8};
static const uint8_t s_stardate_mirrored_romulan[] = {GColorBlackARGB8, GColorTiffanyBlueARGB8, GColorCyanARGB8, GColorLavenderIndigoARGB8, GColorMidnightGreenARGB8, GColorCelesteARGB8, GColorMediumAquamarineARGB8, GColorMayGreenARGB8, GColorDarkGreenARGB8, GColorIcterineARGB8, GColorMelonARGB8};

const FrameLook frame_romulan_stardate_looks[FRAME_THEMES] = {
    {&s_stardate, s_stardate_classic}, // Classic
    {&s_stardate, s_stardate_lower_decks}, // Lower Decks
    {&s_stardate, s_stardate_lower_decks_padd}, // Lower Decks PADD
    {&s_stardate, s_stardate_nemesis_blue}, // Nemesis Blue
    {&s_stardate, s_stardate_mono}, // Mono
    {&s_stardate, s_stardate_lower_decks_mono}, // Lower Decks Mono
    {&s_stardate, s_stardate_lower_decks_padd_mono}, // Lower Decks PADD Mono
    {&s_stardate, s_stardate_voyager}, // Voyager
    {&s_stardate, s_stardate_voyager_mono}, // Voyager Mono
    {&s_stardate, s_stardate_deep_space_nine}, // Deep Space Nine
    {&s_stardate, s_stardate_defiant}, // Defiant
    {&s_stardate, s_stardate_borg_replica}, // Borg Replica
    {&s_stardate, s_stardate_klingon_replica}, // Klingon Replica
    {&s_stardate, s_stardate_cardassian_replica}, // Cardassian Replica
    {&s_stardate, s_stardate_romulan}, // Romulan
};

const FrameLook frame_romulan_stardate_mirrored_looks[FRAME_THEMES] = {
    {&s_stardate_mirrored, s_stardate_mirrored_classic}, // Classic
    {&s_stardate_mirrored, s_stardate_mirrored_lower_decks}, // Lower Decks
    {&s_stardate_mirrored, s_stardate_mirrored_lower_decks_padd}, // Lower Decks PADD
    {&s_stardate_mirrored, s_stardate_mirrored_nemesis_blue}, // Nemesis Blue
    {&s_stardate_mirrored, s_stardate_mirrored_mono}, // Mono
    {&s_stardate_mirrored, s_stardate_mirrored_lower_decks_mono}, // Lower Decks Mono
    {&s_stardate_mirrored, s_stardate_mirrored_lower_decks_padd_mono}, // Lower Decks PADD Mono
    {&s_stardate_mirrored, s_stardate_mirrored_voyager}, // Voyager
    {&s_stardate_mirrored, s_stardate_mirrored_voyager_mono}, // Voyager Mono
    {&s_stardate_mirrored, s_stardate_mirrored_deep_space_nine}, // Deep Space Nine
    {&s_stardate_mirrored, s_stardate_mirrored_defiant}, // Defiant
    {&s_stardate_mirrored, s_stardate_mirrored_borg_replica}, // Borg Replica
    {&s_stardate_mirrored, s_stardate_mirrored_klingon_replica}, // Klingon Replica
    {&s_stardate_mirrored, s_stardate_mirrored_cardassian_replica}, // Cardassian Replica
    {&s_stardate_mirrored, s_stardate_mirrored_romulan}, // Romulan
};
