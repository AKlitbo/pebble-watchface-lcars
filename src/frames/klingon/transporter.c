/**
 * @file transporter.c
 * @brief The Klingon Transporter frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "klingon.h"

// Klingon Transporter
static const FramePoint s_transporter_points[] = {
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
    PT(143.1875, 12.625), PT(142.125, 13.375), PT(45, 24), PT(155, 24), PT(169, 58), PT(155, 92),
    PT(45, 92), PT(31, 58), PT(41, 18.5), PT(159, 18.5), PT(175.625, 58), PT(159, 97.5),
    PT(41, 97.5), PT(24.375, 58), PT(41, 18.5), PT(43, 21.5), PT(157, 21.5), PT(172.375, 58),
    PT(157, 94.5), PT(43, 94.5), PT(27.625, 58), PT(43, 21.5), PT(44.6875, 23.5), PT(155.3125, 23.5),
    PT(169.5625, 58), PT(155.3125, 92.5), PT(44.6875, 92.5), PT(30.4375, 58), PT(44.6875, 23.5), PT(45.3125, 24.5),
    PT(154.6875, 24.5), PT(168.4375, 58), PT(154.6875, 91.5), PT(45.3125, 91.5), PT(31.5625, 58), PT(45.3125, 24.5),
    PT(17, 17), PT(22.6875, 17), PT(24, 18), PT(25.3125, 17), PT(31, 17), PT(28.125, 22),
    PT(26.6875, 22.625), PT(26.875, 24.1875), PT(24, 29.1875), PT(21.125, 24.1875), PT(21.3125, 22.625), PT(19.875, 22),
    PT(169, 17), PT(174.6875, 17), PT(176, 18), PT(177.3125, 17), PT(183, 17), PT(180.125, 22),
    PT(178.6875, 22.625), PT(178.875, 24.1875), PT(176, 29.1875), PT(173.125, 24.1875), PT(173.3125, 22.625), PT(171.875, 22),
    PT(50, 217.1875), PT(52.875, 212.1875), PT(54.3125, 211.625), PT(54.125, 210), PT(57, 205), PT(59.875, 210),
    PT(59.6875, 211.625), PT(61.125, 212.1875), PT(64, 217.1875), PT(58.3125, 217.1875), PT(57, 216.1875), PT(55.6875, 217.1875),
    PT(57.8125, 205), PT(63.5, 205), PT(64.8125, 206), PT(66.125, 205), PT(71.8125, 205), PT(68.875, 210),
    PT(67.5, 210.625), PT(67.6875, 212.1875), PT(64.8125, 217.1875), PT(61.875, 212.1875), PT(62.125, 210.625), PT(60.6875, 210),
    PT(65.625, 217.1875), PT(68.5, 212.1875), PT(69.875, 211.625), PT(69.6875, 210), PT(72.625, 205), PT(75.5, 210),
    PT(75.3125, 211.625), PT(76.6875, 212.1875), PT(79.625, 217.1875), PT(73.875, 217.1875), PT(72.625, 216.1875), PT(71.3125, 217.1875),
    PT(73.375, 205), PT(79.125, 205), PT(80.375, 206), PT(81.6875, 205), PT(87.375, 205), PT(84.5, 210),
    PT(83.125, 210.625), PT(83.3125, 212.1875), PT(80.375, 217.1875), PT(77.5, 212.1875), PT(77.6875, 210.625), PT(76.3125, 210),
    PT(81.1875, 217.1875), PT(84.125, 212.1875), PT(85.5, 211.625), PT(85.3125, 210), PT(88.1875, 205), PT(91.125, 210),
    PT(90.875, 211.625), PT(92.3125, 212.1875), PT(95.1875, 217.1875), PT(89.5, 217.1875), PT(88.1875, 216.1875), PT(86.875, 217.1875),
    PT(89, 205), PT(94.6875, 205), PT(96, 206), PT(97.3125, 205), PT(103, 205), PT(100.125, 210),
    PT(98.6875, 210.625), PT(98.875, 212.1875), PT(96, 217.1875), PT(93.125, 212.1875), PT(93.3125, 210.625), PT(91.875, 210),
    PT(96.8125, 217.1875), PT(99.6875, 212.1875), PT(101.125, 211.625), PT(100.875, 210), PT(103.8125, 205), PT(106.6875, 210),
    PT(106.5, 211.625), PT(107.875, 212.1875), PT(110.8125, 217.1875), PT(105.125, 217.1875), PT(103.8125, 216.1875), PT(102.5, 217.1875),
    PT(104.625, 205), PT(110.3125, 205), PT(111.625, 206), PT(112.875, 205), PT(118.625, 205), PT(115.6875, 210),
    PT(114.3125, 210.625), PT(114.5, 212.1875), PT(111.625, 217.1875), PT(108.6875, 212.1875), PT(108.875, 210.625), PT(107.5, 210),
    PT(112.375, 217.1875), PT(115.3125, 212.1875), PT(116.6875, 211.625), PT(116.5, 210), PT(119.375, 205), PT(122.3125, 210),
    PT(122.125, 211.625), PT(123.5, 212.1875), PT(126.375, 217.1875), PT(120.6875, 217.1875), PT(119.375, 216.1875), PT(118.125, 217.1875),
    PT(120.1875, 205), PT(125.875, 205), PT(127.1875, 206), PT(128.5, 205), PT(134.1875, 205), PT(131.3125, 210),
    PT(129.875, 210.625), PT(130.125, 212.1875), PT(127.1875, 217.1875), PT(124.3125, 212.1875), PT(124.5, 210.625), PT(123.125, 210),
    PT(128, 217.1875), PT(130.875, 212.1875), PT(132.3125, 211.625), PT(132.125, 210), PT(135, 205), PT(137.875, 210),
    PT(137.6875, 211.625), PT(139.125, 212.1875), PT(142, 217.1875), PT(136.3125, 217.1875), PT(135, 216.1875), PT(133.6875, 217.1875),
    PT(135.8125, 205), PT(141.5, 205), PT(142.8125, 206), PT(144.125, 205), PT(149.8125, 205), PT(146.875, 210),
    PT(145.5, 210.625), PT(145.6875, 212.1875), PT(142.8125, 217.1875), PT(139.875, 212.1875), PT(140.125, 210.625), PT(138.6875, 210),
};

static const FrameShape s_transporter_shapes[] = {
    POLY(0, 18, 1, 1, 199, 227, 1),
    POLY(18, 4, 100, 0, 160, 16, 0),
    POLY(22, 10, 99.25, -0.5, 160.75, 16.5, 1),
    POLY(32, 12, 110, 3, 122, 13.4375, 2),
    POLY(44, 12, 116.75, 3, 128.8125, 13.4375, 3),
    POLY(56, 12, 123.5625, 3, 135.625, 13.4375, 4),
    POLY(68, 12, 130.375, 3, 142.4375, 13.4375, 3),
    POLY(80, 12, 137.1875, 3, 149.25, 13.4375, 2),
    MESH(92, 6, 31, 24, 169, 92, 10, 1, 5), // the hexagon's mesh
    POLY(98, 14, 24.3125, 18.5, 175.6875, 97.5, 6),
    POLY(112, 14, 30.4375, 23.5, 169.5625, 92.5, 1),
    POLY(126, 12, 17, 17, 31, 29.25, 2),
    POLY(138, 12, 169, 17, 183, 29.25, 2),
    POLY(150, 12, 50, 205, 64, 217.25, 4),
    POLY(162, 12, 57.75, 205, 71.8125, 217.25, 3),
    POLY(174, 12, 65.5625, 205, 79.625, 217.25, 2),
    POLY(186, 12, 73.375, 205, 87.4375, 217.25, 4),
    POLY(198, 12, 81.1875, 205, 95.25, 217.25, 1),
    POLY(210, 12, 89, 205, 103, 217.25, 3),
    POLY(222, 12, 96.75, 205, 110.8125, 217.25, 2),
    POLY(234, 12, 104.5625, 205, 118.625, 217.25, 4),
    POLY(246, 12, 112.375, 205, 126.4375, 217.25, 3),
    POLY(258, 12, 120.1875, 205, 134.25, 217.25, 2),
    POLY(270, 12, 128, 205, 142, 217.25, 4),
    POLY(282, 12, 135.75, 205, 149.8125, 217.25, 1),
};

static const FrameArt s_transporter = {s_transporter_shapes, s_transporter_points, ARRAY_LENGTH(s_transporter_shapes)};

static const uint8_t s_transporter_classic[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8, GColorPictonBlueARGB8};
static const uint8_t s_transporter_lower_decks[] = {GColorBlackARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8, GColorChromeYellowARGB8};
static const uint8_t s_transporter_lower_decks_padd[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8, GColorPictonBlueARGB8};
static const uint8_t s_transporter_nemesis_blue[] = {GColorBlackARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBlueMoonARGB8, GColorPictonBlueARGB8};
static const uint8_t s_transporter_mono[] = {GColorBlackARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8};
static const uint8_t s_transporter_lower_decks_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_transporter_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_transporter_voyager[] = {GColorBlackARGB8, GColorBlueMoonARGB8, GColorChromeYellowARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorLibertyARGB8};
static const uint8_t s_transporter_voyager_mono[] = {GColorBlackARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8};
static const uint8_t s_transporter_deep_space_nine[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorChromeYellowARGB8};
static const uint8_t s_transporter_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_transporter_borg_replica[] = {GColorBlackARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMintGreenARGB8};
static const uint8_t s_transporter_klingon[] = {GColorBlackARGB8, GColorDarkCandyAppleRedARGB8, GColorChromeYellowARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorWindsorTanARGB8, GColorRedARGB8};
static const uint8_t s_transporter_cardassian_replica[] = {GColorBlackARGB8, GColorRoseValeARGB8, GColorCyanARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorVividCeruleanARGB8, GColorMelonARGB8};
static const uint8_t s_transporter_romulan_replica[] = {GColorBlackARGB8, GColorFollyARGB8, GColorMayGreenARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorMayGreenARGB8, GColorVividCeruleanARGB8};

const FrameLook frame_klingon_transporter_looks[FRAME_THEMES] = {
    {&s_transporter, s_transporter_classic}, // Classic
    {&s_transporter, s_transporter_lower_decks}, // Lower Decks
    {&s_transporter, s_transporter_lower_decks_padd}, // Lower Decks PADD
    {&s_transporter, s_transporter_nemesis_blue}, // Nemesis Blue
    {&s_transporter, s_transporter_mono}, // Mono
    {&s_transporter, s_transporter_lower_decks_mono}, // Lower Decks Mono
    {&s_transporter, s_transporter_lower_decks_padd_mono}, // Lower Decks PADD Mono
    {&s_transporter, s_transporter_voyager}, // Voyager
    {&s_transporter, s_transporter_voyager_mono}, // Voyager Mono
    {&s_transporter, s_transporter_deep_space_nine}, // Deep Space Nine
    {&s_transporter, s_transporter_defiant}, // Defiant
    {&s_transporter, s_transporter_borg_replica}, // Borg Replica
    {&s_transporter, s_transporter_klingon}, // Klingon
    {&s_transporter, s_transporter_cardassian_replica}, // Cardassian Replica
    {&s_transporter, s_transporter_romulan_replica}, // Romulan Replica
};
