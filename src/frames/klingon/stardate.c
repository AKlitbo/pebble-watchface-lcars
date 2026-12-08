/**
 * @file stardate.c
 * @brief The Klingon Stardate frame and its mirrored frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "klingon.h"

// Klingon Stardate
static const FramePoint s_stardate_points[] = {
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
    PT(143.1875, 12.625), PT(142.125, 13.375), PT(33, 55), PT(167, 55), PT(183, 87), PT(167, 119),
    PT(33, 119), PT(17, 87), PT(29, 49.5), PT(171, 49.5), PT(187.625, 87), PT(171, 124.5),
    PT(29, 124.5), PT(12.375, 87), PT(29, 49.5), PT(31, 52.5), PT(169, 52.5), PT(184.375, 87),
    PT(169, 121.5), PT(31, 121.5), PT(15.625, 87), PT(31, 52.5), PT(32.6875, 54.5), PT(167.3125, 54.5),
    PT(183.5625, 87), PT(167.3125, 119.5), PT(32.6875, 119.5), PT(16.4375, 87), PT(32.6875, 54.5), PT(33.3125, 55.5),
    PT(166.6875, 55.5), PT(182.4375, 87), PT(166.6875, 118.5), PT(33.3125, 118.5), PT(17.5625, 87), PT(33.3125, 55.5),
    PT(42, 21), PT(47.6875, 21), PT(49, 22), PT(50.3125, 21), PT(56, 21), PT(53.125, 26),
    PT(51.6875, 26.625), PT(51.875, 28.1875), PT(49, 33.1875), PT(46.125, 28.1875), PT(46.3125, 26.625), PT(44.875, 26),
    PT(144, 21), PT(149.6875, 21), PT(151, 22), PT(152.3125, 21), PT(158, 21), PT(155.125, 26),
    PT(153.6875, 26.625), PT(153.875, 28.1875), PT(151, 33.1875), PT(148.125, 28.1875), PT(148.3125, 26.625), PT(146.875, 26),
    PT(100.5, 4.5), PT(24, 4.5), PT(4.5, 22), PT(4.5, 39), PT(11, 45.5), PT(186, 45.5),
    PT(192, 43.5), PT(186, 41.5), PT(12, 41.5), PT(8.5, 38), PT(8.5, 23.5), PT(25.5, 8.5),
    PT(56, 8.5), PT(60, 10.5), PT(102.1875, 10.5), PT(100.875, 4), PT(23.8125, 4), PT(4, 21.75),
    PT(4, 39.1875), PT(10.8125, 46), PT(186.0625, 46), PT(193.5625, 43.5), PT(186.0625, 41), PT(12.1875, 41),
    PT(9, 37.8125), PT(9, 23.75), PT(25.6875, 9), PT(55.875, 9), PT(59.875, 11), PT(102.875, 11),
    PT(100.875, 4), PT(100.125, 5), PT(24.1875, 5), PT(5, 22.25), PT(5, 38.8125), PT(11.1875, 45),
    PT(185.9375, 45), PT(190.4375, 43.5), PT(185.9375, 42), PT(11.8125, 42), PT(8, 38.1875), PT(8, 23.25),
    PT(25.3125, 8), PT(56.125, 8), PT(60.125, 10), PT(101.5625, 10), PT(100.125, 5), PT(30.6875, 8.5),
    PT(35.1875, 8.5), PT(20.5, 41.5), PT(16, 41.5), PT(30.375, 8), PT(36, 8), PT(20.8125, 42),
    PT(15.25, 42), PT(30.375, 8), PT(31, 9), PT(34.4375, 9), PT(20.1875, 41), PT(16.75, 41),
    PT(31, 9), PT(12.125, 91.375), PT(27.6875, 126.375), PT(9, 126.375), PT(9, 124.375), PT(24.625, 124.375),
    PT(10.3125, 92.1875), PT(10.3125, 92.1875), PT(12.875, 98), PT(8, 98), PT(17.3125, 108), PT(14, 108),
    PT(14, 110), PT(18.1875, 110), PT(174.125, 51.625), PT(188.8125, 84.625), PT(193, 84.625), PT(193, 82.625),
    PT(190, 82.625), PT(175.875, 50.8125), PT(193, 84.625), PT(197, 84.625), PT(193, 80.625), PT(64, 10.625),
    PT(68, 10.625), PT(68, 7), PT(70, 10.625), PT(74, 10.625), PT(74, 7), PT(76, 10.625),
    PT(80, 10.625), PT(80, 7), PT(82, 10.625), PT(86, 10.625), PT(86, 7), PT(88, 10.625),
    PT(92, 10.625), PT(92, 7), PT(94, 10.625), PT(98, 10.625), PT(98, 7), PT(21, 15),
    PT(23, 15), PT(23, 17), PT(21, 17), PT(14, 24), PT(16, 24), PT(16, 26),
    PT(14, 26), PT(12, 35), PT(13, 35), PT(13, 36), PT(12, 36), PT(4.5, 203),
    PT(4.5, 138), PT(13, 129.5), PT(93.5, 129.5), PT(99.5, 135), PT(105.5, 129.5), PT(184, 129.5),
    PT(195.5, 138), PT(195.5, 203), PT(191.5, 197), PT(191.5, 140), PT(182, 133.5), PT(105.5, 133.5),
    PT(99.5, 139), PT(93.5, 133.5), PT(15, 133.5), PT(8.5, 140), PT(8.5, 197), PT(4, 204.625),
    PT(4, 137.8125), PT(12.8125, 129), PT(93.6875, 129), PT(99.5, 134.3125), PT(105.3125, 129), PT(184.1875, 129),
    PT(196, 137.75), PT(196, 204.625), PT(191, 197.125), PT(191, 140.25), PT(181.875, 134), PT(105.6875, 134),
    PT(99.5, 139.6875), PT(93.3125, 134), PT(15.1875, 134), PT(9, 140.1875), PT(9, 197.125), PT(4, 204.625),
    PT(5, 201.375), PT(5, 138.1875), PT(13.1875, 130), PT(93.3125, 130), PT(99.5, 135.6875), PT(105.6875, 130),
    PT(183.8125, 130), PT(195, 138.25), PT(195, 201.375), PT(192, 196.875), PT(192, 139.75), PT(182.125, 133),
    PT(105.3125, 133), PT(99.5, 138.3125), PT(93.6875, 133), PT(14.8125, 133), PT(8, 139.8125), PT(8, 196.875),
    PT(5, 201.375), PT(11, 142), PT(11, 195), PT(12, 195), PT(12, 142), PT(22, 129),
    PT(23, 129), PT(23, 134), PT(22, 134), PT(26, 129), PT(27, 129), PT(27, 134),
    PT(26, 134), PT(30, 129), PT(31, 129), PT(31, 134), PT(30, 134), PT(34, 129),
    PT(35, 129), PT(35, 134), PT(34, 134), PT(38, 129), PT(41, 129), PT(41, 134),
    PT(38, 134), PT(165, 129), PT(166, 129), PT(166, 134), PT(165, 134), PT(169, 129),
    PT(170, 129), PT(170, 134), PT(169, 134), PT(173, 129), PT(174, 129), PT(174, 134),
    PT(173, 134), PT(177, 129), PT(178, 129), PT(178, 134), PT(177, 134), PT(159, 129),
    PT(162, 129), PT(162, 134), PT(159, 134), PT(50, 218.1875), PT(52.875, 213.1875), PT(54.3125, 212.625),
    PT(54.125, 211), PT(57, 206), PT(59.875, 211), PT(59.6875, 212.625), PT(61.125, 213.1875), PT(64, 218.1875),
    PT(58.3125, 218.1875), PT(57, 217.1875), PT(55.6875, 218.1875), PT(57.8125, 206), PT(63.5, 206), PT(64.8125, 207),
    PT(66.125, 206), PT(71.8125, 206), PT(68.875, 211), PT(67.5, 211.625), PT(67.6875, 213.1875), PT(64.8125, 218.1875),
    PT(61.875, 213.1875), PT(62.125, 211.625), PT(60.6875, 211), PT(65.625, 218.1875), PT(68.5, 213.1875), PT(69.875, 212.625),
    PT(69.6875, 211), PT(72.625, 206), PT(75.5, 211), PT(75.3125, 212.625), PT(76.6875, 213.1875), PT(79.625, 218.1875),
    PT(73.875, 218.1875), PT(72.625, 217.1875), PT(71.3125, 218.1875), PT(73.375, 206), PT(79.125, 206), PT(80.375, 207),
    PT(81.6875, 206), PT(87.375, 206), PT(84.5, 211), PT(83.125, 211.625), PT(83.3125, 213.1875), PT(80.375, 218.1875),
    PT(77.5, 213.1875), PT(77.6875, 211.625), PT(76.3125, 211), PT(81.1875, 218.1875), PT(84.125, 213.1875), PT(85.5, 212.625),
    PT(85.3125, 211), PT(88.1875, 206), PT(91.125, 211), PT(90.875, 212.625), PT(92.3125, 213.1875), PT(95.1875, 218.1875),
    PT(89.5, 218.1875), PT(88.1875, 217.1875), PT(86.875, 218.1875), PT(89, 206), PT(94.6875, 206), PT(96, 207),
    PT(97.3125, 206), PT(103, 206), PT(100.125, 211), PT(98.6875, 211.625), PT(98.875, 213.1875), PT(96, 218.1875),
    PT(93.125, 213.1875), PT(93.3125, 211.625), PT(91.875, 211), PT(96.8125, 218.1875), PT(99.6875, 213.1875), PT(101.125, 212.625),
    PT(100.875, 211), PT(103.8125, 206), PT(106.6875, 211), PT(106.5, 212.625), PT(107.875, 213.1875), PT(110.8125, 218.1875),
    PT(105.125, 218.1875), PT(103.8125, 217.1875), PT(102.5, 218.1875), PT(104.625, 206), PT(110.3125, 206), PT(111.625, 207),
    PT(112.875, 206), PT(118.625, 206), PT(115.6875, 211), PT(114.3125, 211.625), PT(114.5, 213.1875), PT(111.625, 218.1875),
    PT(108.6875, 213.1875), PT(108.875, 211.625), PT(107.5, 211), PT(112.375, 218.1875), PT(115.3125, 213.1875), PT(116.6875, 212.625),
    PT(116.5, 211), PT(119.375, 206), PT(122.3125, 211), PT(122.125, 212.625), PT(123.5, 213.1875), PT(126.375, 218.1875),
    PT(120.6875, 218.1875), PT(119.375, 217.1875), PT(118.125, 218.1875), PT(120.1875, 206), PT(125.875, 206), PT(127.1875, 207),
    PT(128.5, 206), PT(134.1875, 206), PT(131.3125, 211), PT(129.875, 211.625), PT(130.125, 213.1875), PT(127.1875, 218.1875),
    PT(124.3125, 213.1875), PT(124.5, 211.625), PT(123.125, 211), PT(128, 218.1875), PT(130.875, 213.1875), PT(132.3125, 212.625),
    PT(132.125, 211), PT(135, 206), PT(137.875, 211), PT(137.6875, 212.625), PT(139.125, 213.1875), PT(142, 218.1875),
    PT(136.3125, 218.1875), PT(135, 217.1875), PT(133.6875, 218.1875), PT(135.8125, 206), PT(141.5, 206), PT(142.8125, 207),
    PT(144.125, 206), PT(149.8125, 206), PT(146.875, 211), PT(145.5, 211.625), PT(145.6875, 213.1875), PT(142.8125, 218.1875),
    PT(139.875, 213.1875), PT(140.125, 211.625), PT(138.6875, 211),
    PT(25.5, 8.5), PT(30.6875, 8.5), PT(16, 41.5), PT(12, 41.5), PT(8.5, 38), PT(8.5, 23.5), // the corner loop, for its mesh
};

static const FrameShape s_stardate_shapes[] = {
    POLY(0, 18, 1, 1, 199, 227, 1),
    POLY(18, 4, 100, 0, 160, 16, 0),
    POLY(22, 10, 99.25, -0.5, 160.75, 16.5, 1),
    POLY(32, 12, 110, 3, 122, 13.4375, 2),
    POLY(44, 12, 116.75, 3, 128.8125, 13.4375, 3),
    POLY(56, 12, 123.5625, 3, 135.625, 13.4375, 4),
    POLY(68, 12, 130.375, 3, 142.4375, 13.4375, 3),
    POLY(80, 12, 137.1875, 3, 149.25, 13.4375, 2),
    MESH(92, 6, 17, 55, 183, 119, 10, 1, 5), // the hexagon's mesh
    MESH(507, 6, 8.5, 8.5, 30.6875, 41.5, 10, 1, 5), // the corner loop's mesh, as on Chang's display
    POLY(98, 14, 12.3125, 49.5, 187.6875, 124.5, 6),
    POLY(112, 14, 16.4375, 54.5, 183.5625, 119.5, 1),
    POLY(126, 12, 42, 21, 56, 33.25, 2),
    POLY(138, 12, 144, 21, 158, 33.25, 2),
    POLY(150, 15, 4.5, 4.5, 192, 45.5, 6),
    POLY(165, 32, 4, 4, 193.625, 46, 6),
    POLY(197, 4, 16, 8.5, 35.25, 41.5, 6),
    POLY(201, 10, 15.1875, 8, 36, 42, 6),
    POLY(211, 6, 9, 91.375, 27.75, 126.4375, 6),
    POLY(217, 3, 8, 92.1875, 12.9375, 98, 6),
    POLY(220, 4, 14, 108, 18.25, 110, 6),
    POLY(224, 6, 174.0625, 50.75, 193, 84.625, 6),
    POLY(230, 3, 193, 80.5625, 197, 84.625, 6),
    POLY(233, 3, 64, 7, 68, 10.625, 0),
    POLY(236, 3, 70, 7, 74, 10.625, 0),
    POLY(239, 3, 76, 7, 80, 10.625, 0),
    POLY(242, 3, 82, 7, 86, 10.625, 0),
    POLY(245, 3, 88, 7, 92, 10.625, 0),
    POLY(248, 3, 94, 7, 98, 10.625, 0),
    POLY(251, 4, 21, 15, 23, 17, 3),
    POLY(255, 4, 14, 24, 16, 26, 3),
    POLY(259, 4, 12, 35, 13, 36, 3),
    POLY(263, 18, 4.5, 129.5, 195.5, 203, 6),
    POLY(281, 38, 4, 129, 196, 204.6875, 6),
    POLY(319, 4, 11, 142, 12, 195, 1),
    POLY(323, 4, 22, 129, 23, 134, 0),
    POLY(327, 4, 26, 129, 27, 134, 0),
    POLY(331, 4, 30, 129, 31, 134, 0),
    POLY(335, 4, 34, 129, 35, 134, 0),
    POLY(339, 4, 38, 129, 41, 134, 0),
    POLY(343, 4, 165, 129, 166, 134, 0),
    POLY(347, 4, 169, 129, 170, 134, 0),
    POLY(351, 4, 173, 129, 174, 134, 0),
    POLY(355, 4, 177, 129, 178, 134, 0),
    POLY(359, 4, 159, 129, 162, 134, 0),
    POLY(363, 12, 50, 206, 64, 218.25, 4),
    POLY(375, 12, 57.75, 206, 71.8125, 218.25, 3),
    POLY(387, 12, 65.5625, 206, 79.625, 218.25, 2),
    POLY(399, 12, 73.375, 206, 87.4375, 218.25, 4),
    POLY(411, 12, 81.1875, 206, 95.25, 218.25, 1),
    POLY(423, 12, 89, 206, 103, 218.25, 3),
    POLY(435, 12, 96.75, 206, 110.8125, 218.25, 2),
    POLY(447, 12, 104.5625, 206, 118.625, 218.25, 4),
    POLY(459, 12, 112.375, 206, 126.4375, 218.25, 3),
    POLY(471, 12, 120.1875, 206, 134.25, 218.25, 2),
    POLY(483, 12, 128, 206, 142, 218.25, 4),
    POLY(495, 12, 135.75, 206, 149.8125, 218.25, 1),
};

static const FrameArt s_stardate = {s_stardate_shapes, s_stardate_points, ARRAY_LENGTH(s_stardate_shapes)};

static const uint8_t s_stardate_classic[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8, GColorPictonBlueARGB8};
static const uint8_t s_stardate_lower_decks[] = {GColorBlackARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8, GColorChromeYellowARGB8};
static const uint8_t s_stardate_lower_decks_padd[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8, GColorPictonBlueARGB8};
static const uint8_t s_stardate_nemesis_blue[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBlueMoonARGB8, GColorPictonBlueARGB8};
static const uint8_t s_stardate_mono[] = {GColorBlackARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8};
static const uint8_t s_stardate_lower_decks_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_stardate_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_stardate_voyager[] = {GColorBlackARGB8, GColorBlueMoonARGB8, GColorChromeYellowARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorLibertyARGB8};
static const uint8_t s_stardate_voyager_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_stardate_deep_space_nine[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorChromeYellowARGB8};
static const uint8_t s_stardate_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_stardate_borg_replica[] = {GColorBlackARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMintGreenARGB8};
static const uint8_t s_stardate_klingon[] = {GColorBlackARGB8, GColorDarkCandyAppleRedARGB8, GColorChromeYellowARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorWindsorTanARGB8, GColorRedARGB8};
static const uint8_t s_stardate_cardassian_replica[] = {GColorBlackARGB8, GColorRoseValeARGB8, GColorCyanARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorVividCeruleanARGB8, GColorMelonARGB8};
static const uint8_t s_stardate_romulan_replica[] = {GColorBlackARGB8, GColorFollyARGB8, GColorMayGreenARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorMayGreenARGB8, GColorVividCeruleanARGB8};

// Klingon Stardate Mirrored
static const FramePoint s_stardate_mirrored_points[] = {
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
    PT(84, 12.625), PT(82.875, 13.375), PT(33, 55), PT(167, 55), PT(183, 87), PT(167, 119),
    PT(33, 119), PT(17, 87), PT(29, 49.5), PT(171, 49.5), PT(187.625, 87), PT(171, 124.5),
    PT(29, 124.5), PT(12.375, 87), PT(29, 49.5), PT(31, 52.5), PT(169, 52.5), PT(184.375, 87),
    PT(169, 121.5), PT(31, 121.5), PT(15.625, 87), PT(31, 52.5), PT(32.6875, 54.5), PT(167.3125, 54.5),
    PT(183.5625, 87), PT(167.3125, 119.5), PT(32.6875, 119.5), PT(16.4375, 87), PT(32.6875, 54.5), PT(33.3125, 55.5),
    PT(166.6875, 55.5), PT(182.4375, 87), PT(166.6875, 118.5), PT(33.3125, 118.5), PT(17.5625, 87), PT(33.3125, 55.5),
    PT(42, 21), PT(47.6875, 21), PT(49, 22), PT(50.3125, 21), PT(56, 21), PT(53.125, 26),
    PT(51.6875, 26.625), PT(51.875, 28.1875), PT(49, 33.1875), PT(46.125, 28.1875), PT(46.3125, 26.625), PT(44.875, 26),
    PT(144, 21), PT(149.6875, 21), PT(151, 22), PT(152.3125, 21), PT(158, 21), PT(155.125, 26),
    PT(153.6875, 26.625), PT(153.875, 28.1875), PT(151, 33.1875), PT(148.125, 28.1875), PT(148.3125, 26.625), PT(146.875, 26),
    PT(99.5, 4.5), PT(176, 4.5), PT(195.5, 22), PT(195.5, 39), PT(189, 45.5), PT(14, 45.5),
    PT(8, 43.5), PT(14, 41.5), PT(188, 41.5), PT(191.5, 38), PT(191.5, 23.5), PT(174.5, 8.5),
    PT(144, 8.5), PT(140, 10.5), PT(97.8125, 10.5), PT(99.125, 4), PT(176.1875, 4), PT(196, 21.75),
    PT(196, 39.1875), PT(189.1875, 46), PT(13.9375, 46), PT(6.4375, 43.5), PT(13.9375, 41), PT(187.8125, 41),
    PT(191, 37.8125), PT(191, 23.75), PT(174.3125, 9), PT(144.125, 9), PT(140.125, 11), PT(97.125, 11),
    PT(99.125, 4), PT(99.875, 5), PT(175.8125, 5), PT(195, 22.25), PT(195, 38.8125), PT(188.8125, 45),
    PT(14.0625, 45), PT(9.5625, 43.5), PT(14.0625, 42), PT(188.1875, 42), PT(192, 38.1875), PT(192, 23.25),
    PT(174.6875, 8), PT(143.875, 8), PT(139.875, 10), PT(98.4375, 10), PT(99.875, 5), PT(169.3125, 8.5),
    PT(164.8125, 8.5), PT(179.5, 41.5), PT(184, 41.5), PT(169.625, 8), PT(164, 8), PT(179.1875, 42),
    PT(184.75, 42), PT(169.625, 8), PT(169, 9), PT(165.5625, 9), PT(179.8125, 41), PT(183.25, 41),
    PT(169, 9), PT(187.875, 91.375), PT(172.3125, 126.375), PT(191, 126.375), PT(191, 124.375), PT(175.375, 124.375),
    PT(189.6875, 92.1875), PT(189.6875, 92.1875), PT(187.125, 98), PT(192, 98), PT(182.6875, 108), PT(186, 108),
    PT(186, 110), PT(181.8125, 110), PT(25.875, 51.625), PT(11.1875, 84.625), PT(7, 84.625), PT(7, 82.625),
    PT(10, 82.625), PT(24.125, 50.8125), PT(7, 84.625), PT(3, 84.625), PT(7, 80.625), PT(136, 10.625),
    PT(132, 10.625), PT(132, 7), PT(130, 10.625), PT(126, 10.625), PT(126, 7), PT(124, 10.625),
    PT(120, 10.625), PT(120, 7), PT(118, 10.625), PT(114, 10.625), PT(114, 7), PT(112, 10.625),
    PT(108, 10.625), PT(108, 7), PT(106, 10.625), PT(102, 10.625), PT(102, 7), PT(179, 15),
    PT(177, 15), PT(177, 17), PT(179, 17), PT(186, 24), PT(184, 24), PT(184, 26),
    PT(186, 26), PT(188, 35), PT(187, 35), PT(187, 36), PT(188, 36), PT(4.5, 203),
    PT(4.5, 138), PT(13, 129.5), PT(93.5, 129.5), PT(99.5, 135), PT(105.5, 129.5), PT(184, 129.5),
    PT(195.5, 138), PT(195.5, 203), PT(191.5, 197), PT(191.5, 140), PT(182, 133.5), PT(105.5, 133.5),
    PT(99.5, 139), PT(93.5, 133.5), PT(15, 133.5), PT(8.5, 140), PT(8.5, 197), PT(4, 204.625),
    PT(4, 137.8125), PT(12.8125, 129), PT(93.6875, 129), PT(99.5, 134.3125), PT(105.3125, 129), PT(184.1875, 129),
    PT(196, 137.75), PT(196, 204.625), PT(191, 197.125), PT(191, 140.25), PT(181.875, 134), PT(105.6875, 134),
    PT(99.5, 139.6875), PT(93.3125, 134), PT(15.1875, 134), PT(9, 140.1875), PT(9, 197.125), PT(4, 204.625),
    PT(5, 201.375), PT(5, 138.1875), PT(13.1875, 130), PT(93.3125, 130), PT(99.5, 135.6875), PT(105.6875, 130),
    PT(183.8125, 130), PT(195, 138.25), PT(195, 201.375), PT(192, 196.875), PT(192, 139.75), PT(182.125, 133),
    PT(105.3125, 133), PT(99.5, 138.3125), PT(93.6875, 133), PT(14.8125, 133), PT(8, 139.8125), PT(8, 196.875),
    PT(5, 201.375), PT(188, 142), PT(188, 195), PT(189, 195), PT(189, 142), PT(22, 129),
    PT(23, 129), PT(23, 134), PT(22, 134), PT(26, 129), PT(27, 129), PT(27, 134),
    PT(26, 134), PT(30, 129), PT(31, 129), PT(31, 134), PT(30, 134), PT(34, 129),
    PT(35, 129), PT(35, 134), PT(34, 134), PT(38, 129), PT(41, 129), PT(41, 134),
    PT(38, 134), PT(165, 129), PT(166, 129), PT(166, 134), PT(165, 134), PT(169, 129),
    PT(170, 129), PT(170, 134), PT(169, 134), PT(173, 129), PT(174, 129), PT(174, 134),
    PT(173, 134), PT(177, 129), PT(178, 129), PT(178, 134), PT(177, 134), PT(159, 129),
    PT(162, 129), PT(162, 134), PT(159, 134), PT(50, 218.1875), PT(52.875, 213.1875), PT(54.3125, 212.625),
    PT(54.125, 211), PT(57, 206), PT(59.875, 211), PT(59.6875, 212.625), PT(61.125, 213.1875), PT(64, 218.1875),
    PT(58.3125, 218.1875), PT(57, 217.1875), PT(55.6875, 218.1875), PT(57.8125, 206), PT(63.5, 206), PT(64.8125, 207),
    PT(66.125, 206), PT(71.8125, 206), PT(68.875, 211), PT(67.5, 211.625), PT(67.6875, 213.1875), PT(64.8125, 218.1875),
    PT(61.875, 213.1875), PT(62.125, 211.625), PT(60.6875, 211), PT(65.625, 218.1875), PT(68.5, 213.1875), PT(69.875, 212.625),
    PT(69.6875, 211), PT(72.625, 206), PT(75.5, 211), PT(75.3125, 212.625), PT(76.6875, 213.1875), PT(79.625, 218.1875),
    PT(73.875, 218.1875), PT(72.625, 217.1875), PT(71.3125, 218.1875), PT(73.375, 206), PT(79.125, 206), PT(80.375, 207),
    PT(81.6875, 206), PT(87.375, 206), PT(84.5, 211), PT(83.125, 211.625), PT(83.3125, 213.1875), PT(80.375, 218.1875),
    PT(77.5, 213.1875), PT(77.6875, 211.625), PT(76.3125, 211), PT(81.1875, 218.1875), PT(84.125, 213.1875), PT(85.5, 212.625),
    PT(85.3125, 211), PT(88.1875, 206), PT(91.125, 211), PT(90.875, 212.625), PT(92.3125, 213.1875), PT(95.1875, 218.1875),
    PT(89.5, 218.1875), PT(88.1875, 217.1875), PT(86.875, 218.1875), PT(89, 206), PT(94.6875, 206), PT(96, 207),
    PT(97.3125, 206), PT(103, 206), PT(100.125, 211), PT(98.6875, 211.625), PT(98.875, 213.1875), PT(96, 218.1875),
    PT(93.125, 213.1875), PT(93.3125, 211.625), PT(91.875, 211), PT(96.8125, 218.1875), PT(99.6875, 213.1875), PT(101.125, 212.625),
    PT(100.875, 211), PT(103.8125, 206), PT(106.6875, 211), PT(106.5, 212.625), PT(107.875, 213.1875), PT(110.8125, 218.1875),
    PT(105.125, 218.1875), PT(103.8125, 217.1875), PT(102.5, 218.1875), PT(104.625, 206), PT(110.3125, 206), PT(111.625, 207),
    PT(112.875, 206), PT(118.625, 206), PT(115.6875, 211), PT(114.3125, 211.625), PT(114.5, 213.1875), PT(111.625, 218.1875),
    PT(108.6875, 213.1875), PT(108.875, 211.625), PT(107.5, 211), PT(112.375, 218.1875), PT(115.3125, 213.1875), PT(116.6875, 212.625),
    PT(116.5, 211), PT(119.375, 206), PT(122.3125, 211), PT(122.125, 212.625), PT(123.5, 213.1875), PT(126.375, 218.1875),
    PT(120.6875, 218.1875), PT(119.375, 217.1875), PT(118.125, 218.1875), PT(120.1875, 206), PT(125.875, 206), PT(127.1875, 207),
    PT(128.5, 206), PT(134.1875, 206), PT(131.3125, 211), PT(129.875, 211.625), PT(130.125, 213.1875), PT(127.1875, 218.1875),
    PT(124.3125, 213.1875), PT(124.5, 211.625), PT(123.125, 211), PT(128, 218.1875), PT(130.875, 213.1875), PT(132.3125, 212.625),
    PT(132.125, 211), PT(135, 206), PT(137.875, 211), PT(137.6875, 212.625), PT(139.125, 213.1875), PT(142, 218.1875),
    PT(136.3125, 218.1875), PT(135, 217.1875), PT(133.6875, 218.1875), PT(135.8125, 206), PT(141.5, 206), PT(142.8125, 207),
    PT(144.125, 206), PT(149.8125, 206), PT(146.875, 211), PT(145.5, 211.625), PT(145.6875, 213.1875), PT(142.8125, 218.1875),
    PT(139.875, 213.1875), PT(140.125, 211.625), PT(138.6875, 211),
    PT(174.5, 8.5), PT(169.3125, 8.5), PT(184, 41.5), PT(188, 41.5), PT(191.5, 38), PT(191.5, 23.5), // the corner loop, for its mesh
};

static const FrameShape s_stardate_mirrored_shapes[] = {
    POLY(0, 18, 1, 1, 199, 227, 1),
    POLY(18, 4, 40, 0, 100, 16, 0),
    POLY(22, 10, 39.25, -0.5, 100.75, 16.5, 1),
    POLY(32, 12, 50.75, 3, 62.8125, 13.4375, 2),
    POLY(44, 12, 57.5625, 3, 69.625, 13.4375, 3),
    POLY(56, 12, 64.375, 3, 76.4375, 13.4375, 4),
    POLY(68, 12, 71.1875, 3, 83.25, 13.4375, 3),
    POLY(80, 12, 78, 3, 90, 13.4375, 2),
    MESH(92, 6, 17, 55, 183, 119, 10, 1, 5), // the hexagon's mesh
    MESH(507, 6, 169.3125, 8.5, 191.5, 41.5, 10, 1, 5), // the corner loop's mesh, as on Chang's display
    POLY(98, 14, 12.3125, 49.5, 187.6875, 124.5, 6),
    POLY(112, 14, 16.4375, 54.5, 183.5625, 119.5, 1),
    POLY(126, 12, 42, 21, 56, 33.25, 2),
    POLY(138, 12, 144, 21, 158, 33.25, 2),
    POLY(150, 15, 8, 4.5, 195.5, 45.5, 6),
    POLY(165, 32, 6.375, 4, 196, 46, 6),
    POLY(197, 4, 164.75, 8.5, 184, 41.5, 6),
    POLY(201, 10, 164, 8, 184.8125, 42, 6),
    POLY(211, 6, 172.25, 91.375, 191, 126.4375, 6),
    POLY(217, 3, 187.0625, 92.1875, 192, 98, 6),
    POLY(220, 4, 181.75, 108, 186, 110, 6),
    POLY(224, 6, 7, 50.75, 25.9375, 84.625, 6),
    POLY(230, 3, 3, 80.5625, 7, 84.625, 6),
    POLY(233, 3, 132, 7, 136, 10.625, 0),
    POLY(236, 3, 126, 7, 130, 10.625, 0),
    POLY(239, 3, 120, 7, 124, 10.625, 0),
    POLY(242, 3, 114, 7, 118, 10.625, 0),
    POLY(245, 3, 108, 7, 112, 10.625, 0),
    POLY(248, 3, 102, 7, 106, 10.625, 0),
    POLY(251, 4, 177, 15, 179, 17, 3),
    POLY(255, 4, 184, 24, 186, 26, 3),
    POLY(259, 4, 187, 35, 188, 36, 3),
    POLY(263, 18, 4.5, 129.5, 195.5, 203, 6),
    POLY(281, 38, 4, 129, 196, 204.6875, 6),
    POLY(319, 4, 188, 142, 189, 195, 1),
    POLY(323, 4, 22, 129, 23, 134, 0),
    POLY(327, 4, 26, 129, 27, 134, 0),
    POLY(331, 4, 30, 129, 31, 134, 0),
    POLY(335, 4, 34, 129, 35, 134, 0),
    POLY(339, 4, 38, 129, 41, 134, 0),
    POLY(343, 4, 165, 129, 166, 134, 0),
    POLY(347, 4, 169, 129, 170, 134, 0),
    POLY(351, 4, 173, 129, 174, 134, 0),
    POLY(355, 4, 177, 129, 178, 134, 0),
    POLY(359, 4, 159, 129, 162, 134, 0),
    POLY(363, 12, 50, 206, 64, 218.25, 4),
    POLY(375, 12, 57.75, 206, 71.8125, 218.25, 3),
    POLY(387, 12, 65.5625, 206, 79.625, 218.25, 2),
    POLY(399, 12, 73.375, 206, 87.4375, 218.25, 4),
    POLY(411, 12, 81.1875, 206, 95.25, 218.25, 1),
    POLY(423, 12, 89, 206, 103, 218.25, 3),
    POLY(435, 12, 96.75, 206, 110.8125, 218.25, 2),
    POLY(447, 12, 104.5625, 206, 118.625, 218.25, 4),
    POLY(459, 12, 112.375, 206, 126.4375, 218.25, 3),
    POLY(471, 12, 120.1875, 206, 134.25, 218.25, 2),
    POLY(483, 12, 128, 206, 142, 218.25, 4),
    POLY(495, 12, 135.75, 206, 149.8125, 218.25, 1),
};

static const FrameArt s_stardate_mirrored = {s_stardate_mirrored_shapes, s_stardate_mirrored_points, ARRAY_LENGTH(s_stardate_mirrored_shapes)};

static const uint8_t s_stardate_mirrored_classic[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8, GColorPictonBlueARGB8};
static const uint8_t s_stardate_mirrored_lower_decks[] = {GColorBlackARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8, GColorChromeYellowARGB8};
static const uint8_t s_stardate_mirrored_lower_decks_padd[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8, GColorPictonBlueARGB8};
static const uint8_t s_stardate_mirrored_nemesis_blue[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBlueMoonARGB8, GColorPictonBlueARGB8};
static const uint8_t s_stardate_mirrored_mono[] = {GColorBlackARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8};
static const uint8_t s_stardate_mirrored_lower_decks_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_stardate_mirrored_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_stardate_mirrored_voyager[] = {GColorBlackARGB8, GColorBlueMoonARGB8, GColorChromeYellowARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorLibertyARGB8};
static const uint8_t s_stardate_mirrored_voyager_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_stardate_mirrored_deep_space_nine[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorChromeYellowARGB8};
static const uint8_t s_stardate_mirrored_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_stardate_mirrored_borg_replica[] = {GColorBlackARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMintGreenARGB8};
static const uint8_t s_stardate_mirrored_klingon[] = {GColorBlackARGB8, GColorDarkCandyAppleRedARGB8, GColorChromeYellowARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorWindsorTanARGB8, GColorRedARGB8};
static const uint8_t s_stardate_mirrored_cardassian_replica[] = {GColorBlackARGB8, GColorRoseValeARGB8, GColorCyanARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorVividCeruleanARGB8, GColorMelonARGB8};
static const uint8_t s_stardate_mirrored_romulan_replica[] = {GColorBlackARGB8, GColorFollyARGB8, GColorMayGreenARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorMayGreenARGB8, GColorVividCeruleanARGB8};

const FrameLook frame_klingon_stardate_looks[FRAME_THEMES] = {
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
    {&s_stardate, s_stardate_klingon}, // Klingon
    {&s_stardate, s_stardate_cardassian_replica}, // Cardassian Replica
    {&s_stardate, s_stardate_romulan_replica}, // Romulan Replica
};

const FrameLook frame_klingon_stardate_mirrored_looks[FRAME_THEMES] = {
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
    {&s_stardate_mirrored, s_stardate_mirrored_klingon}, // Klingon
    {&s_stardate_mirrored, s_stardate_mirrored_cardassian_replica}, // Cardassian Replica
    {&s_stardate_mirrored, s_stardate_mirrored_romulan_replica}, // Romulan Replica
};
