/**
 * @file engineering.c
 * @brief The Romulan Engineering frame and its mirrored frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "romulan.h"

// Romulan Engineering
static const FramePoint s_engineering_points[] = {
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
    PT(145, 3), PT(150, 3), PT(147, 13), PT(142, 13), PT(20, 3), PT(98, 3),
    PT(94.75, 16), PT(16.75, 16), PT(32.5, 24.5), PT(117.5, 24.5), PT(117.5, 159), PT(103.375, 195.5),
    PT(46.625, 195.5), PT(32.5, 159), PT(40, 40), PT(41, 40), PT(41, 41), PT(40, 41),
    PT(108, 60), PT(109, 60), PT(109, 61), PT(108, 61), PT(50, 150), PT(51, 150),
    PT(51, 151), PT(50, 151), PT(98, 180), PT(99, 180), PT(99, 181), PT(98, 181),
    PT(27, 19), PT(123, 19), PT(123, 160.1875), PT(106.6875, 201), PT(43.3125, 201), PT(27, 160.1875),
    PT(27, 19), PT(29, 21), PT(121, 21), PT(121, 159.8125), PT(105.3125, 199), PT(44.6875, 199),
    PT(29, 159.8125), PT(29, 21), PT(32, 24), PT(118, 24), PT(118, 159.0625), PT(103.75, 196),
    PT(46.25, 196), PT(32, 159.0625), PT(32, 24), PT(33, 25), PT(117, 25), PT(117, 158.9375),
    PT(103.0625, 195), PT(46.9375, 195), PT(33, 158.9375), PT(33, 25), PT(28, 33), PT(20, 33),
    PT(20, 34), PT(28, 34), PT(20, 33), PT(20, 188), PT(21, 188), PT(21, 33),
    PT(23, 37), PT(23, 188), PT(24, 188), PT(24, 37), PT(24.5, 166), PT(28.375, 166),
    PT(29.625, 169), PT(24.5, 169), PT(24.5, 171), PT(30.375, 171), PT(31.625, 174), PT(24.5, 174),
    PT(24.5, 176), PT(32.375, 176), PT(33.625, 179), PT(24.5, 179), PT(196, 18), PT(125, 18),
    PT(125, 19), PT(196, 19), PT(125, 18), PT(125, 202), PT(126, 202), PT(126, 18),
    PT(125, 202), PT(196, 202), PT(196, 201), PT(125, 201), PT(57, 208), PT(67, 208),
    PT(64, 218), PT(54, 218), PT(70, 208), PT(80, 208), PT(77, 218), PT(67, 218),
    PT(83, 208), PT(93, 208), PT(90, 218), PT(80, 218), PT(96, 208), PT(106, 208),
    PT(103, 218), PT(93, 218), PT(109, 208), PT(119, 208), PT(116, 218), PT(106, 218),
    PT(122, 208), PT(132, 208), PT(129, 218), PT(119, 218), PT(135, 208), PT(145, 208),
    PT(142, 218), PT(132, 218),
};

static const FrameShape s_engineering_shapes[] = {
    POLY(0, 42, 1, 1, 199, 227, 1),
    POLY(42, 8, 100.5, 0.5, 159.5, 16.5, 0),
    POLY(50, 18, 100, 0, 160, 17, 2),
    POLY(68, 4, 110, 3, 118, 13, 1),
    POLY(72, 4, 118, 3, 126, 13, 8),
    POLY(76, 4, 126, 3, 134, 13, 9),
    POLY(80, 4, 134, 3, 142, 13, 7),
    POLY(84, 4, 142, 3, 150, 13, 10),
    POLY(88, 4, 16.75, 3, 98, 16, 1),
    GRID(92, 6, 32.5, 24.5, 117.5, 195.5, 8, 1, 4), // the funnel's grid
    POLY(98, 4, 40, 40, 41, 41, 5),
    POLY(102, 4, 108, 60, 109, 61, 5),
    POLY(106, 4, 50, 150, 51, 151, 5),
    POLY(110, 4, 98, 180, 99, 181, 5),
    POLY(114, 14, 27, 19, 123, 201, 1),
    POLY(128, 14, 32, 24, 118, 196, 2),
    POLY(142, 4, 20, 33, 28, 34, 1),
    POLY(146, 4, 20, 33, 21, 188, 1),
    POLY(150, 4, 23, 37, 24, 188, 4),
    POLY(154, 4, 24.5, 166, 29.625, 169, 6),
    POLY(158, 4, 24.5, 171, 31.625, 174, 1),
    POLY(162, 4, 24.5, 176, 33.625, 179, 7),
    POLY(166, 4, 125, 18, 196, 19, 1),
    POLY(170, 4, 125, 18, 126, 202, 1),
    POLY(174, 4, 125, 201, 196, 202, 1),
    POLY(178, 4, 54, 208, 67, 218, 1),
    POLY(182, 4, 67, 208, 80, 218, 8),
    POLY(186, 4, 80, 208, 93, 218, 9),
    POLY(190, 4, 93, 208, 106, 218, 7),
    POLY(194, 4, 106, 208, 119, 218, 10),
    POLY(198, 4, 119, 208, 132, 218, 1),
    POLY(202, 4, 132, 208, 145, 218, 8),
};

static const FrameArt s_engineering = {s_engineering_shapes, s_engineering_points, ARRAY_LENGTH(s_engineering_shapes)};

static const uint8_t s_engineering_classic[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_engineering_lower_decks[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorPastelYellowARGB8, GColorOrangeARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8};
static const uint8_t s_engineering_lower_decks_padd[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorCelesteARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8};
static const uint8_t s_engineering_nemesis_blue[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBlueMoonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_engineering_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8};
static const uint8_t s_engineering_lower_decks_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_engineering_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_engineering_voyager[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorLibertyARGB8, GColorMelonARGB8, GColorLibertyARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorBlueMoonARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorBlueMoonARGB8};
static const uint8_t s_engineering_voyager_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8};
static const uint8_t s_engineering_deep_space_nine[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorYellowARGB8, GColorPurpureusARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8};
static const uint8_t s_engineering_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_engineering_borg_replica[] = {GColorBlackARGB8, GColorMintGreenARGB8, GColorMintGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8};
static const uint8_t s_engineering_klingon_replica[] = {GColorBlackARGB8, GColorRedARGB8, GColorRedARGB8, GColorOrangeARGB8, GColorWindsorTanARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorDarkCandyAppleRedARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorDarkCandyAppleRedARGB8};
static const uint8_t s_engineering_cardassian_replica[] = {GColorBlackARGB8, GColorMelonARGB8, GColorMelonARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorCyanARGB8, GColorCyanARGB8, GColorRoseValeARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8};
static const uint8_t s_engineering_romulan[] = {GColorBlackARGB8, GColorTiffanyBlueARGB8, GColorCyanARGB8, GColorLavenderIndigoARGB8, GColorMidnightGreenARGB8, GColorCelesteARGB8, GColorMediumAquamarineARGB8, GColorDarkGreenARGB8, GColorMayGreenARGB8, GColorIcterineARGB8, GColorMelonARGB8};

// Romulan Engineering Mirrored
static const FramePoint s_engineering_mirrored_points[] = {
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
    PT(54, 3), PT(59, 3), PT(56, 13), PT(51, 13), PT(180, 3), PT(102, 3),
    PT(105.25, 16), PT(183.25, 16), PT(167.5, 24.5), PT(82.5, 24.5), PT(82.5, 159), PT(96.625, 195.5),
    PT(153.375, 195.5), PT(167.5, 159), PT(160, 40), PT(161, 40), PT(161, 41), PT(160, 41),
    PT(92, 60), PT(93, 60), PT(93, 61), PT(92, 61), PT(150, 150), PT(151, 150),
    PT(151, 151), PT(150, 151), PT(102, 180), PT(103, 180), PT(103, 181), PT(102, 181),
    PT(173, 19), PT(77, 19), PT(77, 160.1875), PT(93.3125, 201), PT(156.6875, 201), PT(173, 160.1875),
    PT(173, 19), PT(171, 21), PT(79, 21), PT(79, 159.8125), PT(94.6875, 199), PT(155.3125, 199),
    PT(171, 159.8125), PT(171, 21), PT(168, 24), PT(82, 24), PT(82, 159.0625), PT(96.25, 196),
    PT(153.75, 196), PT(168, 159.0625), PT(168, 24), PT(167, 25), PT(83, 25), PT(83, 158.9375),
    PT(96.9375, 195), PT(153.0625, 195), PT(167, 158.9375), PT(167, 25), PT(172, 34), PT(180, 34),
    PT(180, 33), PT(172, 33), PT(179, 33), PT(179, 188), PT(180, 188), PT(180, 33),
    PT(176, 37), PT(176, 188), PT(177, 188), PT(177, 37), PT(175.5, 166), PT(171.625, 166),
    PT(170.375, 169), PT(175.5, 169), PT(175.5, 171), PT(169.625, 171), PT(168.375, 174), PT(175.5, 174),
    PT(175.5, 176), PT(167.625, 176), PT(166.375, 179), PT(175.5, 179), PT(4, 19), PT(75, 19),
    PT(75, 18), PT(4, 18), PT(74, 18), PT(74, 202), PT(75, 202), PT(75, 18),
    PT(75, 201), PT(4, 201), PT(4, 202), PT(75, 202), PT(57, 208), PT(67, 208),
    PT(64, 218), PT(54, 218), PT(70, 208), PT(80, 208), PT(77, 218), PT(67, 218),
    PT(83, 208), PT(93, 208), PT(90, 218), PT(80, 218), PT(96, 208), PT(106, 208),
    PT(103, 218), PT(93, 218), PT(109, 208), PT(119, 208), PT(116, 218), PT(106, 218),
    PT(122, 208), PT(132, 208), PT(129, 218), PT(119, 218), PT(135, 208), PT(145, 208),
    PT(142, 218), PT(132, 218),
};

static const FrameShape s_engineering_mirrored_shapes[] = {
    POLY(0, 42, 1, 1, 199, 227, 1),
    POLY(42, 8, 40.5, 0.5, 99.5, 16.5, 0),
    POLY(50, 18, 40, 0, 100, 17, 2),
    POLY(68, 4, 83, 3, 91, 13, 10),
    POLY(72, 4, 75, 3, 83, 13, 7),
    POLY(76, 4, 67, 3, 75, 13, 9),
    POLY(80, 4, 59, 3, 67, 13, 8),
    POLY(84, 4, 51, 3, 59, 13, 1),
    POLY(88, 4, 102, 3, 183.25, 16, 1),
    GRID(92, 6, 82.5, 24.5, 167.5, 195.5, 8, 1, 4), // the funnel's grid
    POLY(98, 4, 160, 40, 161, 41, 5),
    POLY(102, 4, 92, 60, 93, 61, 5),
    POLY(106, 4, 150, 150, 151, 151, 5),
    POLY(110, 4, 102, 180, 103, 181, 5),
    POLY(114, 14, 77, 19, 173, 201, 1),
    POLY(128, 14, 82, 24, 168, 196, 2),
    POLY(142, 4, 172, 33, 180, 34, 1),
    POLY(146, 4, 179, 33, 180, 188, 1),
    POLY(150, 4, 176, 37, 177, 188, 4),
    POLY(154, 4, 170.375, 166, 175.5, 169, 6),
    POLY(158, 4, 168.375, 171, 175.5, 174, 1),
    POLY(162, 4, 166.375, 176, 175.5, 179, 7),
    POLY(166, 4, 4, 18, 75, 19, 1),
    POLY(170, 4, 74, 18, 75, 202, 1),
    POLY(174, 4, 4, 201, 75, 202, 1),
    POLY(178, 4, 54, 208, 67, 218, 1),
    POLY(182, 4, 67, 208, 80, 218, 8),
    POLY(186, 4, 80, 208, 93, 218, 9),
    POLY(190, 4, 93, 208, 106, 218, 7),
    POLY(194, 4, 106, 208, 119, 218, 10),
    POLY(198, 4, 119, 208, 132, 218, 1),
    POLY(202, 4, 132, 208, 145, 218, 8),
};

static const FrameArt s_engineering_mirrored = {s_engineering_mirrored_shapes, s_engineering_mirrored_points, ARRAY_LENGTH(s_engineering_mirrored_shapes)};

static const uint8_t s_engineering_mirrored_classic[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_engineering_mirrored_lower_decks[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorPastelYellowARGB8, GColorOrangeARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8};
static const uint8_t s_engineering_mirrored_lower_decks_padd[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorCelesteARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8};
static const uint8_t s_engineering_mirrored_nemesis_blue[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBlueMoonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_engineering_mirrored_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8};
static const uint8_t s_engineering_mirrored_lower_decks_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_engineering_mirrored_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_engineering_mirrored_voyager[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorLibertyARGB8, GColorMelonARGB8, GColorLibertyARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorBlueMoonARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorBlueMoonARGB8};
static const uint8_t s_engineering_mirrored_voyager_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8};
static const uint8_t s_engineering_mirrored_deep_space_nine[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorYellowARGB8, GColorPurpureusARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8};
static const uint8_t s_engineering_mirrored_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_engineering_mirrored_borg_replica[] = {GColorBlackARGB8, GColorMintGreenARGB8, GColorMintGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8};
static const uint8_t s_engineering_mirrored_klingon_replica[] = {GColorBlackARGB8, GColorRedARGB8, GColorRedARGB8, GColorOrangeARGB8, GColorWindsorTanARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorDarkCandyAppleRedARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorDarkCandyAppleRedARGB8};
static const uint8_t s_engineering_mirrored_cardassian_replica[] = {GColorBlackARGB8, GColorMelonARGB8, GColorMelonARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorCyanARGB8, GColorCyanARGB8, GColorRoseValeARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8};
static const uint8_t s_engineering_mirrored_romulan[] = {GColorBlackARGB8, GColorTiffanyBlueARGB8, GColorCyanARGB8, GColorLavenderIndigoARGB8, GColorMidnightGreenARGB8, GColorCelesteARGB8, GColorMediumAquamarineARGB8, GColorDarkGreenARGB8, GColorMayGreenARGB8, GColorIcterineARGB8, GColorMelonARGB8};

const FrameLook frame_romulan_engineering_looks[FRAME_THEMES] = {
    {&s_engineering, s_engineering_classic}, // Classic
    {&s_engineering, s_engineering_lower_decks}, // Lower Decks
    {&s_engineering, s_engineering_lower_decks_padd}, // Lower Decks PADD
    {&s_engineering, s_engineering_nemesis_blue}, // Nemesis Blue
    {&s_engineering, s_engineering_mono}, // Mono
    {&s_engineering, s_engineering_lower_decks_mono}, // Lower Decks Mono
    {&s_engineering, s_engineering_lower_decks_padd_mono}, // Lower Decks PADD Mono
    {&s_engineering, s_engineering_voyager}, // Voyager
    {&s_engineering, s_engineering_voyager_mono}, // Voyager Mono
    {&s_engineering, s_engineering_deep_space_nine}, // Deep Space Nine
    {&s_engineering, s_engineering_defiant}, // Defiant
    {&s_engineering, s_engineering_borg_replica}, // Borg Replica
    {&s_engineering, s_engineering_klingon_replica}, // Klingon Replica
    {&s_engineering, s_engineering_cardassian_replica}, // Cardassian Replica
    {&s_engineering, s_engineering_romulan}, // Romulan
};

const FrameLook frame_romulan_engineering_mirrored_looks[FRAME_THEMES] = {
    {&s_engineering_mirrored, s_engineering_mirrored_classic}, // Classic
    {&s_engineering_mirrored, s_engineering_mirrored_lower_decks}, // Lower Decks
    {&s_engineering_mirrored, s_engineering_mirrored_lower_decks_padd}, // Lower Decks PADD
    {&s_engineering_mirrored, s_engineering_mirrored_nemesis_blue}, // Nemesis Blue
    {&s_engineering_mirrored, s_engineering_mirrored_mono}, // Mono
    {&s_engineering_mirrored, s_engineering_mirrored_lower_decks_mono}, // Lower Decks Mono
    {&s_engineering_mirrored, s_engineering_mirrored_lower_decks_padd_mono}, // Lower Decks PADD Mono
    {&s_engineering_mirrored, s_engineering_mirrored_voyager}, // Voyager
    {&s_engineering_mirrored, s_engineering_mirrored_voyager_mono}, // Voyager Mono
    {&s_engineering_mirrored, s_engineering_mirrored_deep_space_nine}, // Deep Space Nine
    {&s_engineering_mirrored, s_engineering_mirrored_defiant}, // Defiant
    {&s_engineering_mirrored, s_engineering_mirrored_borg_replica}, // Borg Replica
    {&s_engineering_mirrored, s_engineering_mirrored_klingon_replica}, // Klingon Replica
    {&s_engineering_mirrored, s_engineering_mirrored_cardassian_replica}, // Cardassian Replica
    {&s_engineering_mirrored, s_engineering_mirrored_romulan}, // Romulan
};
