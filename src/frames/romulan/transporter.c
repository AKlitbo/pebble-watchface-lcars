/**
 * @file transporter.c
 * @brief The Romulan Transporter frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "romulan.h"

// Romulan Transporter
static const FramePoint s_transporter_points[] = {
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
    PT(159, 16), PT(101, 16), PT(111, 3), PT(116, 3), PT(116, 13), PT(111, 13),
    PT(119, 3), PT(124, 3), PT(124, 13), PT(119, 13), PT(127, 3), PT(132, 3),
    PT(132, 13), PT(127, 13), PT(135, 3), PT(140, 3), PT(140, 13), PT(135, 13),
    PT(143, 3), PT(148, 3), PT(148, 13), PT(143, 13), PT(20, 3), PT(98, 3),
    PT(95, 15), PT(17, 15), PT(30.5, 24.5), PT(169.5, 24.5), PT(169.5, 49), PT(151.625, 91.5),
    PT(48.375, 91.5), PT(30.5, 49), PT(38, 30), PT(39, 30), PT(39, 31), PT(38, 31),
    PT(160, 34), PT(161, 34), PT(161, 35), PT(160, 35), PT(60, 86), PT(61, 86),
    PT(61, 87), PT(60, 87), PT(140, 84), PT(141, 84), PT(141, 85), PT(140, 85),
    PT(25, 19), PT(175, 19), PT(175, 50.1875), PT(154.625, 97), PT(45.375, 97), PT(25, 50.1875),
    PT(25, 19), PT(27, 21), PT(173, 21), PT(173, 49.8125), PT(153.375, 95), PT(46.625, 95),
    PT(27, 49.8125), PT(27, 21), PT(30, 24), PT(170, 24), PT(170, 49.125), PT(151.9375, 92),
    PT(48.0625, 92), PT(30, 49.125), PT(30, 24), PT(31, 25), PT(169, 25), PT(169, 48.875),
    PT(151.25, 91), PT(48.75, 91), PT(31, 48.875), PT(31, 25), PT(26, 19.5), PT(20, 19.5),
    PT(20, 20.5), PT(26, 20.5), PT(20, 19.5), PT(20, 186), PT(21, 186), PT(21, 19.5),
    PT(23, 52), PT(23, 186), PT(24, 186), PT(24, 52), PT(174, 20.5), PT(180, 20.5),
    PT(180, 19.5), PT(174, 19.5), PT(179, 19.5), PT(179, 186), PT(180, 186), PT(180, 19.5),
    PT(176, 52), PT(176, 186), PT(177, 186), PT(177, 52), PT(24.5, 62), PT(29.1875, 62),
    PT(30.5, 65), PT(24.5, 65), PT(24.5, 67), PT(31.375, 67), PT(32.6875, 70), PT(24.5, 70),
    PT(24.5, 72), PT(33.625, 72), PT(34.875, 75), PT(24.5, 75), PT(175.5, 62), PT(170.8125, 62),
    PT(169.5, 65), PT(175.5, 65), PT(175.5, 67), PT(168.625, 67), PT(167.3125, 70), PT(175.5, 70),
    PT(175.5, 72), PT(166.375, 72), PT(165.125, 75), PT(175.5, 75), PT(25, 99), PT(175, 99),
    PT(175, 202), PT(25, 202), PT(25, 99), PT(26, 100), PT(174, 100), PT(174, 201),
    PT(26, 201), PT(26, 100), PT(28.5, 103), PT(171.5, 103), PT(171.5, 102), PT(28.5, 102),
    PT(28.5, 199), PT(171.5, 199), PT(171.5, 198), PT(28.5, 198), PT(57, 206), PT(67, 206),
    PT(64, 216), PT(54, 216), PT(70, 206), PT(80, 206), PT(77, 216), PT(67, 216),
    PT(83, 206), PT(93, 206), PT(90, 216), PT(80, 216), PT(96, 206), PT(106, 206),
    PT(103, 216), PT(93, 216), PT(109, 206), PT(119, 206), PT(116, 216), PT(106, 216),
    PT(122, 206), PT(132, 206), PT(129, 216), PT(119, 216), PT(135, 206), PT(145, 206),
    PT(142, 216), PT(132, 216),
};

static const FrameShape s_transporter_shapes[] = {
    POLY(0, 42, 1, 1, 199, 227, 1),
    POLY(42, 8, 100.5, 0.5, 159.5, 16.5, 0),
    POLY(50, 18, 100, 0, 160, 17, 2),
    POLY(68, 4, 111, 3, 116, 13, 3),
    POLY(72, 4, 119, 3, 124, 13, 3),
    POLY(76, 4, 127, 3, 132, 13, 3),
    POLY(80, 4, 135, 3, 140, 13, 3),
    POLY(84, 4, 143, 3, 148, 13, 3),
    POLY(88, 4, 17, 3, 98, 15, 1),
    GRID(92, 6, 30.5, 24.5, 169.5, 91.5, 8, 1, 4), // the funnel's grid
    POLY(98, 4, 38, 30, 39, 31, 5),
    POLY(102, 4, 160, 34, 161, 35, 5),
    POLY(106, 4, 60, 86, 61, 87, 5),
    POLY(110, 4, 140, 84, 141, 85, 5),
    POLY(114, 14, 25, 19, 175, 97, 1),
    POLY(128, 14, 30, 24, 170, 92, 2),
    POLY(142, 4, 20, 19.5, 26, 20.5, 1),
    POLY(146, 4, 20, 19.5, 21, 186, 1),
    POLY(150, 4, 23, 52, 24, 186, 4),
    POLY(154, 4, 174, 19.5, 180, 20.5, 1),
    POLY(158, 4, 179, 19.5, 180, 186, 1),
    POLY(162, 4, 176, 52, 177, 186, 4),
    POLY(166, 4, 24.5, 62, 30.5, 65, 6),
    POLY(170, 4, 24.5, 67, 32.75, 70, 1),
    POLY(174, 4, 24.5, 72, 34.9375, 75, 7),
    POLY(178, 4, 169.5, 62, 175.5, 65, 8),
    POLY(182, 4, 167.25, 67, 175.5, 70, 1),
    POLY(186, 4, 165.0625, 72, 175.5, 75, 7),
    POLY(190, 10, 25, 99, 175, 202, 1),
    POLY(200, 4, 28.5, 102, 171.5, 103, 4),
    POLY(204, 4, 28.5, 198, 171.5, 199, 4),
    POLY(208, 4, 54, 206, 67, 216, 1),
    POLY(212, 4, 67, 206, 80, 216, 8),
    POLY(216, 4, 80, 206, 93, 216, 9),
    POLY(220, 4, 93, 206, 106, 216, 7),
    POLY(224, 4, 106, 206, 119, 216, 10),
    POLY(228, 4, 119, 206, 132, 216, 1),
    POLY(232, 4, 132, 206, 145, 216, 8),
};

static const FrameArt s_transporter = {s_transporter_shapes, s_transporter_points, ARRAY_LENGTH(s_transporter_shapes)};

static const uint8_t s_transporter_classic[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBabyBlueEyesARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_transporter_lower_decks[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRajahARGB8, GColorOrangeARGB8, GColorPastelYellowARGB8, GColorPastelYellowARGB8, GColorOrangeARGB8, GColorRajahARGB8, GColorMelonARGB8, GColorOrangeARGB8};
static const uint8_t s_transporter_lower_decks_padd[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorCelesteARGB8, GColorLibertyARGB8, GColorBabyBlueEyesARGB8, GColorBabyBlueEyesARGB8, GColorLibertyARGB8, GColorCelesteARGB8, GColorCadetBlueARGB8, GColorLibertyARGB8};
static const uint8_t s_transporter_nemesis_blue[] = {GColorBlackARGB8, GColorPictonBlueARGB8, GColorPictonBlueARGB8, GColorOrangeARGB8, GColorBlueMoonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorBabyBlueEyesARGB8, GColorOrangeARGB8, GColorRoseValeARGB8, GColorBabyBlueEyesARGB8};
static const uint8_t s_transporter_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8};
static const uint8_t s_transporter_lower_decks_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_transporter_lower_decks_padd_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorDarkGrayARGB8};
static const uint8_t s_transporter_voyager[] = {GColorBlackARGB8, GColorLibertyARGB8, GColorLibertyARGB8, GColorMelonARGB8, GColorLibertyARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorBlueMoonARGB8, GColorMelonARGB8, GColorBabyBlueEyesARGB8, GColorBlueMoonARGB8};
static const uint8_t s_transporter_voyager_mono[] = {GColorBlackARGB8, GColorLightGrayARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorLightGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8, GColorWhiteARGB8, GColorWhiteARGB8, GColorDarkGrayARGB8};
static const uint8_t s_transporter_deep_space_nine[] = {GColorBlackARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8, GColorYellowARGB8, GColorYellowARGB8, GColorPurpureusARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8, GColorPurpureusARGB8};
static const uint8_t s_transporter_defiant[] = {GColorBlackARGB8, GColorPurpureusARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorRajahARGB8, GColorPurpureusARGB8, GColorMelonARGB8, GColorRajahARGB8, GColorPurpureusARGB8};
static const uint8_t s_transporter_borg_replica[] = {GColorBlackARGB8, GColorMintGreenARGB8, GColorMintGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorMayGreenARGB8, GColorMayGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8, GColorIslamicGreenARGB8};
static const uint8_t s_transporter_klingon_replica[] = {GColorBlackARGB8, GColorRedARGB8, GColorRedARGB8, GColorOrangeARGB8, GColorWindsorTanARGB8, GColorChromeYellowARGB8, GColorChromeYellowARGB8, GColorDarkCandyAppleRedARGB8, GColorOrangeARGB8, GColorRedARGB8, GColorDarkCandyAppleRedARGB8};
static const uint8_t s_transporter_cardassian_replica[] = {GColorBlackARGB8, GColorMelonARGB8, GColorMelonARGB8, GColorMediumSpringGreenARGB8, GColorVividCeruleanARGB8, GColorCyanARGB8, GColorCyanARGB8, GColorRoseValeARGB8, GColorMediumSpringGreenARGB8, GColorRoseValeARGB8, GColorRoseValeARGB8};
static const uint8_t s_transporter_romulan[] = {GColorBlackARGB8, GColorTiffanyBlueARGB8, GColorCyanARGB8, GColorLavenderIndigoARGB8, GColorMidnightGreenARGB8, GColorCelesteARGB8, GColorMediumAquamarineARGB8, GColorDarkGreenARGB8, GColorMayGreenARGB8, GColorIcterineARGB8, GColorMelonARGB8};

const FrameLook frame_romulan_transporter_looks[FRAME_THEMES] = {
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
    {&s_transporter, s_transporter_klingon_replica}, // Klingon Replica
    {&s_transporter, s_transporter_cardassian_replica}, // Cardassian Replica
    {&s_transporter, s_transporter_romulan}, // Romulan
};
