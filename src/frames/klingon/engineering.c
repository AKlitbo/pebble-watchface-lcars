/**
 * @file engineering.c
 * @brief The Klingon Engineering frame and its mirrored frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "klingon.h"

// Klingon Engineering
static const FramePoint s_engineering_points[] = {
    PT(13.3125, 1), PT(186.6875, 1), PT(199, 13.3125), PT(199, 214.6875), PT(186.6875, 227), PT(13.3125, 227),
    PT(1, 214.6875), PT(1, 13.3125), PT(13.3125, 1), PT(13.6875, 2), PT(186.3125, 2), PT(198, 13.6875),
    PT(198, 214.3125), PT(186.3125, 226), PT(13.6875, 226), PT(2, 214.3125), PT(2, 13.6875), PT(13.6875, 2),
    PT(100, 0), PT(160, 0), PT(154, 16), PT(106, 16), PT(99.25, -0.5), PT(160.75, -0.5),
    PT(154.375, 16.5), PT(105.625, 16.5), PT(99.25, -0.5), PT(100.75, 0.5), PT(159.25, 0.5), PT(153.625, 15.5),
    PT(106.375, 15.5), PT(100.75, 0.5), PT(110, 13.375), PT(112.5, 9.1875), PT(113.6875, 8.625), PT(113.5, 7.3125),
    PT(116, 3), PT(118.5, 7.3125), PT(118.3125, 8.625), PT(119.5, 9.1875), PT(122, 13.375), PT(117.125, 13.375),
    PT(116, 12.625), PT(114.875, 13.375), PT(116.8125, 3), PT(121.6875, 3), PT(122.8125, 3.8125), PT(123.875, 3),
    PT(128.8125, 3), PT(126.3125, 7.3125), PT(125.125, 7.8125), PT(125.3125, 9.1875), PT(122.8125, 13.375), PT(120.3125, 9.1875),
    PT(120.5, 7.8125), PT(119.3125, 7.3125), PT(123.625, 13.375), PT(126.125, 9.1875), PT(127.3125, 8.625), PT(127.125, 7.3125),
    PT(129.625, 3), PT(132.125, 7.3125), PT(131.875, 8.625), PT(133.125, 9.1875), PT(135.625, 13.375), PT(130.6875, 13.375),
    PT(129.625, 12.625), PT(128.5, 13.375), PT(130.375, 3), PT(135.3125, 3), PT(136.375, 3.8125), PT(137.5, 3),
    PT(142.375, 3), PT(139.875, 7.3125), PT(138.6875, 7.8125), PT(138.875, 9.1875), PT(136.375, 13.375), PT(133.875, 9.1875),
    PT(134.125, 7.8125), PT(132.875, 7.3125), PT(137.1875, 13.375), PT(139.6875, 9.1875), PT(140.875, 8.625), PT(140.6875, 7.3125),
    PT(143.1875, 3), PT(145.6875, 7.3125), PT(145.5, 8.625), PT(146.6875, 9.1875), PT(149.1875, 13.375), PT(144.3125, 13.375),
    PT(143.1875, 12.625), PT(142.125, 13.375), PT(44.5, 24), PT(105.5, 24), PT(118, 110), PT(105.5, 196),
    PT(44.5, 196), PT(32, 110), PT(39.6875, 18.5), PT(110.3125, 18.5), PT(123.5, 110), PT(110.3125, 201.5),
    PT(39.6875, 201.5), PT(26.5, 110), PT(39.6875, 18.5), PT(42.3125, 21.5), PT(107.6875, 21.5), PT(120.5, 110),
    PT(107.6875, 198.5), PT(42.3125, 198.5), PT(29.5, 110), PT(42.3125, 21.5), PT(44.0625, 23.5), PT(105.9375, 23.5),
    PT(118.5, 110), PT(105.9375, 196.5), PT(44.0625, 196.5), PT(31.5, 110), PT(44.0625, 23.5), PT(44.9375, 24.5),
    PT(105.0625, 24.5), PT(117.5, 110), PT(105.0625, 195.5), PT(44.9375, 195.5), PT(32.5, 110), PT(44.9375, 24.5),
    PT(25, 20), PT(29.875, 20), PT(31, 20.8125), PT(32.125, 20), PT(37, 20), PT(34.5, 24.3125),
    PT(33.3125, 24.8125), PT(33.5, 26.1875), PT(31, 30.375), PT(28.5, 26.1875), PT(28.6875, 24.8125), PT(27.5, 24.3125),
    PT(113, 20), PT(117.875, 20), PT(119, 20.8125), PT(120.125, 20), PT(125, 20), PT(122.5, 24.3125),
    PT(121.3125, 24.8125), PT(121.5, 26.1875), PT(119, 30.375), PT(116.5, 26.1875), PT(116.6875, 24.8125), PT(115.5, 24.3125),
    PT(50, 219.1875), PT(52.875, 214.1875), PT(54.3125, 213.625), PT(54.125, 212), PT(57, 207), PT(59.875, 212),
    PT(59.6875, 213.625), PT(61.125, 214.1875), PT(64, 219.1875), PT(58.3125, 219.1875), PT(57, 218.1875), PT(55.6875, 219.1875),
    PT(57.8125, 207), PT(63.5, 207), PT(64.8125, 208), PT(66.125, 207), PT(71.8125, 207), PT(68.875, 212),
    PT(67.5, 212.625), PT(67.6875, 214.1875), PT(64.8125, 219.1875), PT(61.875, 214.1875), PT(62.125, 212.625), PT(60.6875, 212),
    PT(65.625, 219.1875), PT(68.5, 214.1875), PT(69.875, 213.625), PT(69.6875, 212), PT(72.625, 207), PT(75.5, 212),
    PT(75.3125, 213.625), PT(76.6875, 214.1875), PT(79.625, 219.1875), PT(73.875, 219.1875), PT(72.625, 218.1875), PT(71.3125, 219.1875),
    PT(73.375, 207), PT(79.125, 207), PT(80.375, 208), PT(81.6875, 207), PT(87.375, 207), PT(84.5, 212),
    PT(83.125, 212.625), PT(83.3125, 214.1875), PT(80.375, 219.1875), PT(77.5, 214.1875), PT(77.6875, 212.625), PT(76.3125, 212),
    PT(81.1875, 219.1875), PT(84.125, 214.1875), PT(85.5, 213.625), PT(85.3125, 212), PT(88.1875, 207), PT(91.125, 212),
    PT(90.875, 213.625), PT(92.3125, 214.1875), PT(95.1875, 219.1875), PT(89.5, 219.1875), PT(88.1875, 218.1875), PT(86.875, 219.1875),
    PT(89, 207), PT(94.6875, 207), PT(96, 208), PT(97.3125, 207), PT(103, 207), PT(100.125, 212),
    PT(98.6875, 212.625), PT(98.875, 214.1875), PT(96, 219.1875), PT(93.125, 214.1875), PT(93.3125, 212.625), PT(91.875, 212),
    PT(96.8125, 219.1875), PT(99.6875, 214.1875), PT(101.125, 213.625), PT(100.875, 212), PT(103.8125, 207), PT(106.6875, 212),
    PT(106.5, 213.625), PT(107.875, 214.1875), PT(110.8125, 219.1875), PT(105.125, 219.1875), PT(103.8125, 218.1875), PT(102.5, 219.1875),
    PT(104.625, 207), PT(110.3125, 207), PT(111.625, 208), PT(112.875, 207), PT(118.625, 207), PT(115.6875, 212),
    PT(114.3125, 212.625), PT(114.5, 214.1875), PT(111.625, 219.1875), PT(108.6875, 214.1875), PT(108.875, 212.625), PT(107.5, 212),
    PT(112.375, 219.1875), PT(115.3125, 214.1875), PT(116.6875, 213.625), PT(116.5, 212), PT(119.375, 207), PT(122.3125, 212),
    PT(122.125, 213.625), PT(123.5, 214.1875), PT(126.375, 219.1875), PT(120.6875, 219.1875), PT(119.375, 218.1875), PT(118.125, 219.1875),
    PT(120.1875, 207), PT(125.875, 207), PT(127.1875, 208), PT(128.5, 207), PT(134.1875, 207), PT(131.3125, 212),
    PT(129.875, 212.625), PT(130.125, 214.1875), PT(127.1875, 219.1875), PT(124.3125, 214.1875), PT(124.5, 212.625), PT(123.125, 212),
    PT(128, 219.1875), PT(130.875, 214.1875), PT(132.3125, 213.625), PT(132.125, 212), PT(135, 207), PT(137.875, 212),
    PT(137.6875, 213.625), PT(139.125, 214.1875), PT(142, 219.1875), PT(136.3125, 219.1875), PT(135, 218.1875), PT(133.6875, 219.1875),
    PT(135.8125, 207), PT(141.5, 207), PT(142.8125, 208), PT(144.125, 207), PT(149.8125, 207), PT(146.875, 212),
    PT(145.5, 212.625), PT(145.6875, 214.1875), PT(142.8125, 219.1875), PT(139.875, 214.1875), PT(140.125, 212.625), PT(138.6875, 212),
};

static const FrameShape s_engineering_shapes[] = {
    POLY(0, 18, 1, 1, 199, 227, 1),
    POLY(18, 4, 100, 0, 160, 16, 0),
    POLY(22, 10, 99.25, -0.5, 160.75, 16.5, 1),
    POLY(32, 12, 110, 3, 122, 13.4375, 2),
    POLY(44, 12, 116.75, 3, 128.8125, 13.4375, 3),
    POLY(56, 12, 123.5625, 3, 135.625, 13.4375, 4),
    POLY(68, 12, 130.375, 3, 142.4375, 13.4375, 3),
    POLY(80, 12, 137.1875, 3, 149.25, 13.4375, 2),
    MESH(92, 6, 32, 24, 118, 196, 10, 1, 5), // the hexagon's mesh
    POLY(98, 14, 26.4375, 18.5, 123.5625, 201.5, 6),
    POLY(112, 14, 31.4375, 23.5, 118.5625, 196.5, 1),
    POLY(126, 12, 25, 20, 37, 30.4375, 2),
    POLY(138, 12, 113, 20, 125, 30.4375, 2),
    POLY(150, 12, 50, 207, 64, 219.25, 4),
    POLY(162, 12, 57.75, 207, 71.8125, 219.25, 3),
    POLY(174, 12, 65.5625, 207, 79.625, 219.25, 2),
    POLY(186, 12, 73.375, 207, 87.4375, 219.25, 4),
    POLY(198, 12, 81.1875, 207, 95.25, 219.25, 1),
    POLY(210, 12, 89, 207, 103, 219.25, 3),
    POLY(222, 12, 96.75, 207, 110.8125, 219.25, 2),
    POLY(234, 12, 104.5625, 207, 118.625, 219.25, 4),
    POLY(246, 12, 112.375, 207, 126.4375, 219.25, 3),
    POLY(258, 12, 120.1875, 207, 134.25, 219.25, 2),
    POLY(270, 12, 128, 207, 142, 219.25, 4),
    POLY(282, 12, 135.75, 207, 149.8125, 219.25, 1),
};

static const FrameArt s_engineering = {s_engineering_shapes, s_engineering_points, ARRAY_LENGTH(s_engineering_shapes)};

static const uint8_t s_engineering_classic[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8, GColorPictonBlueARGB8};
static const uint8_t s_engineering_lower_decks[] = {GColorBlackARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8, GColorChromeYellowARGB8};
static const uint8_t s_engineering_lower_decks_padd[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8, GColorPictonBlueARGB8};
static const uint8_t s_engineering_nemesis_blue[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBlueMoonARGB8, GColorPictonBlueARGB8};
static const uint8_t s_engineering_mono[] = {GColorBlackARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8};
static const uint8_t s_engineering_lower_decks_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_engineering_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_engineering_voyager[] = {GColorBlackARGB8, GColorBlueMoonARGB8, GColorChromeYellowARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorLibertyARGB8};
static const uint8_t s_engineering_voyager_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_engineering_deep_space_nine[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorChromeYellowARGB8};
static const uint8_t s_engineering_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_engineering_borg_replica[] = {GColorBlackARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMintGreenARGB8};
static const uint8_t s_engineering_klingon[] = {GColorBlackARGB8, GColorDarkCandyAppleRedARGB8, GColorChromeYellowARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorWindsorTanARGB8, GColorRedARGB8};
static const uint8_t s_engineering_cardassian_replica[] = {GColorBlackARGB8, GColorRoseValeARGB8, GColorCyanARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorVividCeruleanARGB8, GColorMelonARGB8};
static const uint8_t s_engineering_romulan_replica[] = {GColorBlackARGB8, GColorFollyARGB8, GColorMayGreenARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorMayGreenARGB8, GColorVividCeruleanARGB8};

// Klingon Engineering Mirrored
static const FramePoint s_engineering_mirrored_points[] = {
    PT(13.3125, 1), PT(186.6875, 1), PT(199, 13.3125), PT(199, 214.6875), PT(186.6875, 227), PT(13.3125, 227),
    PT(1, 214.6875), PT(1, 13.3125), PT(13.3125, 1), PT(13.6875, 2), PT(186.3125, 2), PT(198, 13.6875),
    PT(198, 214.3125), PT(186.3125, 226), PT(13.6875, 226), PT(2, 214.3125), PT(2, 13.6875), PT(13.6875, 2),
    PT(100, 0), PT(40, 0), PT(46, 16), PT(94, 16), PT(100.75, -0.5), PT(39.25, -0.5),
    PT(45.625, 16.5), PT(94.375, 16.5), PT(100.75, -0.5), PT(99.25, 0.5), PT(40.75, 0.5), PT(46.375, 15.5),
    PT(93.625, 15.5), PT(99.25, 0.5), PT(50.8125, 13.375), PT(53.3125, 9.1875), PT(54.5, 8.625), PT(54.3125, 7.3125),
    PT(56.8125, 3), PT(59.3125, 7.3125), PT(59.125, 8.625), PT(60.3125, 9.1875), PT(62.8125, 13.375), PT(57.875, 13.375),
    PT(56.8125, 12.625), PT(55.6875, 13.375), PT(57.625, 3), PT(62.5, 3), PT(63.625, 3.8125), PT(64.6875, 3),
    PT(69.625, 3), PT(67.125, 7.3125), PT(65.875, 7.8125), PT(66.125, 9.1875), PT(63.625, 13.375), PT(61.125, 9.1875),
    PT(61.3125, 7.8125), PT(60.125, 7.3125), PT(64.375, 13.375), PT(66.875, 9.1875), PT(68.125, 8.625), PT(67.875, 7.3125),
    PT(70.375, 3), PT(72.875, 7.3125), PT(72.6875, 8.625), PT(73.875, 9.1875), PT(76.375, 13.375), PT(71.5, 13.375),
    PT(70.375, 12.625), PT(69.3125, 13.375), PT(71.1875, 3), PT(76.125, 3), PT(77.1875, 3.8125), PT(78.3125, 3),
    PT(83.1875, 3), PT(80.6875, 7.3125), PT(79.5, 7.8125), PT(79.6875, 9.1875), PT(77.1875, 13.375), PT(74.6875, 9.1875),
    PT(74.875, 7.8125), PT(73.6875, 7.3125), PT(78, 13.375), PT(80.5, 9.1875), PT(81.6875, 8.625), PT(81.5, 7.3125),
    PT(84, 3), PT(86.5, 7.3125), PT(86.3125, 8.625), PT(87.5, 9.1875), PT(90, 13.375), PT(85.125, 13.375),
    PT(84, 12.625), PT(82.875, 13.375), PT(155.5, 24), PT(94.5, 24), PT(82, 110), PT(94.5, 196),
    PT(155.5, 196), PT(168, 110), PT(160.3125, 18.5), PT(89.6875, 18.5), PT(76.5, 110), PT(89.6875, 201.5),
    PT(160.3125, 201.5), PT(173.5, 110), PT(160.3125, 18.5), PT(157.6875, 21.5), PT(92.3125, 21.5), PT(79.5, 110),
    PT(92.3125, 198.5), PT(157.6875, 198.5), PT(170.5, 110), PT(157.6875, 21.5), PT(155.9375, 23.5), PT(94.0625, 23.5),
    PT(81.5, 110), PT(94.0625, 196.5), PT(155.9375, 196.5), PT(168.5, 110), PT(155.9375, 23.5), PT(155.0625, 24.5),
    PT(94.9375, 24.5), PT(82.5, 110), PT(94.9375, 195.5), PT(155.0625, 195.5), PT(167.5, 110), PT(155.0625, 24.5),
    PT(163, 20), PT(167.875, 20), PT(169, 20.8125), PT(170.125, 20), PT(175, 20), PT(172.5, 24.3125),
    PT(171.3125, 24.8125), PT(171.5, 26.1875), PT(169, 30.375), PT(166.5, 26.1875), PT(166.6875, 24.8125), PT(165.5, 24.3125),
    PT(75, 20), PT(79.875, 20), PT(81, 20.8125), PT(82.125, 20), PT(87, 20), PT(84.5, 24.3125),
    PT(83.3125, 24.8125), PT(83.5, 26.1875), PT(81, 30.375), PT(78.5, 26.1875), PT(78.6875, 24.8125), PT(77.5, 24.3125),
    PT(50, 219.1875), PT(52.875, 214.1875), PT(54.3125, 213.625), PT(54.125, 212), PT(57, 207), PT(59.875, 212),
    PT(59.6875, 213.625), PT(61.125, 214.1875), PT(64, 219.1875), PT(58.3125, 219.1875), PT(57, 218.1875), PT(55.6875, 219.1875),
    PT(57.8125, 207), PT(63.5, 207), PT(64.8125, 208), PT(66.125, 207), PT(71.8125, 207), PT(68.875, 212),
    PT(67.5, 212.625), PT(67.6875, 214.1875), PT(64.8125, 219.1875), PT(61.875, 214.1875), PT(62.125, 212.625), PT(60.6875, 212),
    PT(65.625, 219.1875), PT(68.5, 214.1875), PT(69.875, 213.625), PT(69.6875, 212), PT(72.625, 207), PT(75.5, 212),
    PT(75.3125, 213.625), PT(76.6875, 214.1875), PT(79.625, 219.1875), PT(73.875, 219.1875), PT(72.625, 218.1875), PT(71.3125, 219.1875),
    PT(73.375, 207), PT(79.125, 207), PT(80.375, 208), PT(81.6875, 207), PT(87.375, 207), PT(84.5, 212),
    PT(83.125, 212.625), PT(83.3125, 214.1875), PT(80.375, 219.1875), PT(77.5, 214.1875), PT(77.6875, 212.625), PT(76.3125, 212),
    PT(81.1875, 219.1875), PT(84.125, 214.1875), PT(85.5, 213.625), PT(85.3125, 212), PT(88.1875, 207), PT(91.125, 212),
    PT(90.875, 213.625), PT(92.3125, 214.1875), PT(95.1875, 219.1875), PT(89.5, 219.1875), PT(88.1875, 218.1875), PT(86.875, 219.1875),
    PT(89, 207), PT(94.6875, 207), PT(96, 208), PT(97.3125, 207), PT(103, 207), PT(100.125, 212),
    PT(98.6875, 212.625), PT(98.875, 214.1875), PT(96, 219.1875), PT(93.125, 214.1875), PT(93.3125, 212.625), PT(91.875, 212),
    PT(96.8125, 219.1875), PT(99.6875, 214.1875), PT(101.125, 213.625), PT(100.875, 212), PT(103.8125, 207), PT(106.6875, 212),
    PT(106.5, 213.625), PT(107.875, 214.1875), PT(110.8125, 219.1875), PT(105.125, 219.1875), PT(103.8125, 218.1875), PT(102.5, 219.1875),
    PT(104.625, 207), PT(110.3125, 207), PT(111.625, 208), PT(112.875, 207), PT(118.625, 207), PT(115.6875, 212),
    PT(114.3125, 212.625), PT(114.5, 214.1875), PT(111.625, 219.1875), PT(108.6875, 214.1875), PT(108.875, 212.625), PT(107.5, 212),
    PT(112.375, 219.1875), PT(115.3125, 214.1875), PT(116.6875, 213.625), PT(116.5, 212), PT(119.375, 207), PT(122.3125, 212),
    PT(122.125, 213.625), PT(123.5, 214.1875), PT(126.375, 219.1875), PT(120.6875, 219.1875), PT(119.375, 218.1875), PT(118.125, 219.1875),
    PT(120.1875, 207), PT(125.875, 207), PT(127.1875, 208), PT(128.5, 207), PT(134.1875, 207), PT(131.3125, 212),
    PT(129.875, 212.625), PT(130.125, 214.1875), PT(127.1875, 219.1875), PT(124.3125, 214.1875), PT(124.5, 212.625), PT(123.125, 212),
    PT(128, 219.1875), PT(130.875, 214.1875), PT(132.3125, 213.625), PT(132.125, 212), PT(135, 207), PT(137.875, 212),
    PT(137.6875, 213.625), PT(139.125, 214.1875), PT(142, 219.1875), PT(136.3125, 219.1875), PT(135, 218.1875), PT(133.6875, 219.1875),
    PT(135.8125, 207), PT(141.5, 207), PT(142.8125, 208), PT(144.125, 207), PT(149.8125, 207), PT(146.875, 212),
    PT(145.5, 212.625), PT(145.6875, 214.1875), PT(142.8125, 219.1875), PT(139.875, 214.1875), PT(140.125, 212.625), PT(138.6875, 212),
};

static const FrameShape s_engineering_mirrored_shapes[] = {
    POLY(0, 18, 1, 1, 199, 227, 1),
    POLY(18, 4, 40, 0, 100, 16, 0),
    POLY(22, 10, 39.25, -0.5, 100.75, 16.5, 1),
    POLY(32, 12, 50.75, 3, 62.8125, 13.4375, 2),
    POLY(44, 12, 57.5625, 3, 69.625, 13.4375, 3),
    POLY(56, 12, 64.375, 3, 76.4375, 13.4375, 4),
    POLY(68, 12, 71.1875, 3, 83.25, 13.4375, 3),
    POLY(80, 12, 78, 3, 90, 13.4375, 2),
    MESH(92, 6, 82, 24, 168, 196, 10, 1, 5), // the hexagon's mesh
    POLY(98, 14, 76.4375, 18.5, 173.5625, 201.5, 6),
    POLY(112, 14, 81.4375, 23.5, 168.5625, 196.5, 1),
    POLY(126, 12, 163, 20, 175, 30.4375, 2),
    POLY(138, 12, 75, 20, 87, 30.4375, 2),
    POLY(150, 12, 50, 207, 64, 219.25, 4),
    POLY(162, 12, 57.75, 207, 71.8125, 219.25, 3),
    POLY(174, 12, 65.5625, 207, 79.625, 219.25, 2),
    POLY(186, 12, 73.375, 207, 87.4375, 219.25, 4),
    POLY(198, 12, 81.1875, 207, 95.25, 219.25, 1),
    POLY(210, 12, 89, 207, 103, 219.25, 3),
    POLY(222, 12, 96.75, 207, 110.8125, 219.25, 2),
    POLY(234, 12, 104.5625, 207, 118.625, 219.25, 4),
    POLY(246, 12, 112.375, 207, 126.4375, 219.25, 3),
    POLY(258, 12, 120.1875, 207, 134.25, 219.25, 2),
    POLY(270, 12, 128, 207, 142, 219.25, 4),
    POLY(282, 12, 135.75, 207, 149.8125, 219.25, 1),
};

static const FrameArt s_engineering_mirrored = {s_engineering_mirrored_shapes, s_engineering_mirrored_points, ARRAY_LENGTH(s_engineering_mirrored_shapes)};

static const uint8_t s_engineering_mirrored_classic[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8, GColorPictonBlueARGB8};
static const uint8_t s_engineering_mirrored_lower_decks[] = {GColorBlackARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8, GColorChromeYellowARGB8};
static const uint8_t s_engineering_mirrored_lower_decks_padd[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8, GColorPictonBlueARGB8};
static const uint8_t s_engineering_mirrored_nemesis_blue[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBlueMoonARGB8, GColorPictonBlueARGB8};
static const uint8_t s_engineering_mirrored_mono[] = {GColorBlackARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8};
static const uint8_t s_engineering_mirrored_lower_decks_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_engineering_mirrored_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_engineering_mirrored_voyager[] = {GColorBlackARGB8, GColorBlueMoonARGB8, GColorChromeYellowARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorLibertyARGB8};
static const uint8_t s_engineering_mirrored_voyager_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_engineering_mirrored_deep_space_nine[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorChromeYellowARGB8};
static const uint8_t s_engineering_mirrored_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_engineering_mirrored_borg_replica[] = {GColorBlackARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMintGreenARGB8};
static const uint8_t s_engineering_mirrored_klingon[] = {GColorBlackARGB8, GColorDarkCandyAppleRedARGB8, GColorChromeYellowARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorWindsorTanARGB8, GColorRedARGB8};
static const uint8_t s_engineering_mirrored_cardassian_replica[] = {GColorBlackARGB8, GColorRoseValeARGB8, GColorCyanARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorVividCeruleanARGB8, GColorMelonARGB8};
static const uint8_t s_engineering_mirrored_romulan_replica[] = {GColorBlackARGB8, GColorFollyARGB8, GColorMayGreenARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorMayGreenARGB8, GColorVividCeruleanARGB8};

const FrameLook frame_klingon_engineering_looks[FRAME_THEMES] = {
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
    {&s_engineering, s_engineering_klingon}, // Klingon
    {&s_engineering, s_engineering_cardassian_replica}, // Cardassian Replica
    {&s_engineering, s_engineering_romulan_replica}, // Romulan Replica
};

const FrameLook frame_klingon_engineering_mirrored_looks[FRAME_THEMES] = {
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
    {&s_engineering_mirrored, s_engineering_mirrored_klingon}, // Klingon
    {&s_engineering_mirrored, s_engineering_mirrored_cardassian_replica}, // Cardassian Replica
    {&s_engineering_mirrored, s_engineering_mirrored_romulan_replica}, // Romulan Replica
};
