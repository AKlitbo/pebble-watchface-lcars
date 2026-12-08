/**
 * @file engineering.c
 * @brief The Starfleet Engineering frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "starfleet.h"

// Engineering, as Classic, Nemesis Blue, Mono, Deep Space Nine, Defiant, Borg Replica, Klingon Replica, Cardassian Replica, Romulan Replica draw it
static const FrameShape s_engineering_standard_shapes[] = {
    FILLET(30, 14, 12.5, FRAME_TOP_LEFT, 1), // bottom elbow curve
    FILLET(30, 206.5, 12.5, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    ROUND(0, 0, 30, 114, 30, 0, 0, 0, 1), // rail bottom half
    ROUND(0, 114, 30, 114, 0, 0, 0, 30, 1), // rail top half
    RECT(30, 0, 126, 14, 1), // bar-6
    RECT(157, 0, 6, 14, 2), // bar-7
    RECT(164, 0, 27, 7, 3), // bar-8
    RECT(193, 0, 7, 14, 4), // bar-10
    RECT(30, 219, 67, 9, 1), // bar-1
    RECT(98, 219, 6, 9, 5), // bar-2
    RECT(105, 219, 28, 9, 6), // bar-3
    RECT(134, 219, 58, 9, 7), // bar-4
    RECT(193, 219, 7, 9, 8), // bar-5
    RECT(0, 59, 30, 2, 0), // cell seam
    RECT(0, 67, 30, 2, 0), // cell seam
    RECT(0, 75, 30, 2, 0), // cell seam
    RECT(0, 83, 30, 2, 0), // cell seam
    RECT(0, 91, 30, 2, 0), // cell seam
    RECT(0, 99, 30, 2, 0), // cell seam
    RECT(0, 107, 30, 2, 0), // cell seam
    RECT(0, 115, 30, 2, 0), // cell seam
    RECT(0, 123, 30, 2, 0), // cell seam
    RECT(0, 131, 30, 2, 0), // cell seam
    RECT(0, 139, 30, 2, 0), // cell seam
    RECT(0, 147, 30, 2, 0), // cell seam
    RECT(0, 155, 30, 2, 0), // cell seam
    RECT(0, 163, 30, 2, 0), // cell seam
    RECT(0, 43, 30, 16, 9), // panel block
    RECT(0, 41, 30, 2, 0), // reading seam
    RECT(0, 165, 30, 16, 10), // link block
    RECT(0, 183, 30, 16, 9), // panel block
    RECT(0, 181, 30, 2, 0), // link seam
    RECT(0, 199, 30, 2, 0), // quiet seam
};

static const FrameArt s_engineering_standard = {s_engineering_standard_shapes, NULL, ARRAY_LENGTH(s_engineering_standard_shapes)};

static const uint8_t s_engineering_standard_classic[] = {
    GColorBlackARGB8,
    GColorPictonBlueARGB8, // bottom elbow curve
    GColorRajahARGB8, // bar-7
    GColorRoseValeARGB8, // bar-8
    GColorRajahARGB8, // bar-10
    GColorOrangeARGB8, // bar-2
    GColorBabyBlueEyesARGB8, // bar-3
    GColorBabyBlueEyesARGB8, // bar-4
    GColorRoseValeARGB8, // bar-5
    GColorRajahARGB8, // panel block
    GColorOrangeARGB8, // link block
};

static const uint8_t s_engineering_standard_nemesis_blue[] = {
    GColorBlackARGB8,
    GColorBlueMoonARGB8, // bottom elbow curve
    GColorRajahARGB8, // bar-7
    GColorWhiteARGB8, // bar-8
    GColorDarkGrayARGB8, // bar-10
    GColorMelonARGB8, // bar-2
    GColorPictonBlueARGB8, // bar-3
    GColorBlueARGB8, // bar-4
    GColorDarkGrayARGB8, // bar-5
    GColorPictonBlueARGB8, // panel block
    GColorPictonBlueARGB8, // link block
};

static const uint8_t s_engineering_standard_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // bottom elbow curve
    GColorDarkGrayARGB8, // bar-7
    GColorWhiteARGB8, // bar-8
    GColorDarkGrayARGB8, // bar-10
    GColorDarkGrayARGB8, // bar-2
    GColorWhiteARGB8, // bar-3
    GColorWhiteARGB8, // bar-4
    GColorWhiteARGB8, // bar-5
    GColorDarkGrayARGB8, // panel block
    GColorDarkGrayARGB8, // link block
};

static const uint8_t s_engineering_standard_deep_space_nine[] = {
    GColorBlackARGB8,
    GColorChromeYellowARGB8, // bottom elbow curve
    GColorYellowARGB8, // bar-7
    GColorRoseValeARGB8, // bar-8
    GColorYellowARGB8, // bar-10
    GColorRoseValeARGB8, // bar-2
    GColorPurpureusARGB8, // bar-3
    GColorPurpureusARGB8, // bar-4
    GColorRoseValeARGB8, // bar-5
    GColorYellowARGB8, // panel block
    GColorRoseValeARGB8, // link block
};

static const uint8_t s_engineering_standard_defiant[] = {
    GColorBlackARGB8,
    GColorPurpureusARGB8, // bottom elbow curve
    GColorRajahARGB8, // bar-7
    GColorRajahARGB8, // bar-8
    GColorRajahARGB8, // bar-10
    GColorMelonARGB8, // bar-2
    GColorPurpureusARGB8, // bar-3
    GColorPurpureusARGB8, // bar-4
    GColorRajahARGB8, // bar-5
    GColorRajahARGB8, // panel block
    GColorMelonARGB8, // link block
};

static const uint8_t s_engineering_standard_borg_replica[] = {
    GColorBlackARGB8,
    GColorMintGreenARGB8, // bottom elbow curve
    GColorMayGreenARGB8, // bar-7
    GColorIslamicGreenARGB8, // bar-8
    GColorMayGreenARGB8, // bar-10
    GColorIslamicGreenARGB8, // bar-2
    GColorIslamicGreenARGB8, // bar-3
    GColorIslamicGreenARGB8, // bar-4
    GColorIslamicGreenARGB8, // bar-5
    GColorMayGreenARGB8, // panel block
    GColorIslamicGreenARGB8, // link block
};

static const uint8_t s_engineering_standard_klingon_replica[] = {
    GColorBlackARGB8,
    GColorDarkCandyAppleRedARGB8, // bottom elbow curve
    GColorRedARGB8, // bar-7
    GColorRedARGB8, // bar-8
    GColorRedARGB8, // bar-10
    GColorChromeYellowARGB8, // bar-2
    GColorOrangeARGB8, // bar-3
    GColorOrangeARGB8, // bar-4
    GColorRedARGB8, // bar-5
    GColorRedARGB8, // panel block
    GColorChromeYellowARGB8, // link block
};

static const uint8_t s_engineering_standard_cardassian_replica[] = {
    GColorBlackARGB8,
    GColorMelonARGB8, // bottom elbow curve
    GColorCyanARGB8, // bar-7
    GColorRoseValeARGB8, // bar-8
    GColorCyanARGB8, // bar-10
    GColorMediumSpringGreenARGB8, // bar-2
    GColorRoseValeARGB8, // bar-3
    GColorRoseValeARGB8, // bar-4
    GColorRoseValeARGB8, // bar-5
    GColorCyanARGB8, // panel block
    GColorMediumSpringGreenARGB8, // link block
};

static const uint8_t s_engineering_standard_romulan_replica[] = {
    GColorBlackARGB8,
    GColorVividCeruleanARGB8, // bottom elbow curve
    GColorMayGreenARGB8, // bar-7
    GColorVividCeruleanARGB8, // bar-8
    GColorMayGreenARGB8, // bar-10
    GColorMediumSpringGreenARGB8, // bar-2
    GColorFollyARGB8, // bar-3
    GColorFollyARGB8, // bar-4
    GColorVividCeruleanARGB8, // bar-5
    GColorMayGreenARGB8, // panel block
    GColorMediumSpringGreenARGB8, // link block
};

// Engineering, as Lower Decks, Lower Decks Mono draw it
static const FrameShape s_engineering_lower_decks_shapes[] = {
    FILLET(30, 14, 9.1667, FRAME_TOP_LEFT, 1), // bottom elbow curve
    FILLET(30, 209.8333, 9.1667, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    RECT(96, 219, 96, 9, 2), // bar-4
    ROUND(96, 224, 31, 4, 0, 1.75, 0, 0, 0), // bar-4 cut-out
    ROUND(0, 0, 30, 114, 20.75, 0, 0, 0, 1), // rail bottom half
    ROUND(0, 114, 30, 114, 0, 0, 0, 20.75, 1), // rail top half
    RECT(30, 0, 115, 14, 1), // bar-6
    RECT(147, 0, 17, 14, 1), // bar-7
    RECT(166, 0, 24, 14, 3), // bar-8
    RECT(194, 0, 6, 14, 1), // bar-10
    RECT(30, 219, 15, 9, 1), // bar-1
    RECT(47, 219, 18, 9, 1), // bar-2
    RECT(67, 219, 27, 9, 3), // bar-3
    RECT(194, 219, 6, 9, 1), // bar-5
    RECT(0, 59, 30, 2, 0), // cell seam
    RECT(0, 67, 30, 2, 0), // cell seam
    RECT(0, 75, 30, 2, 0), // cell seam
    RECT(0, 83, 30, 2, 0), // cell seam
    RECT(0, 91, 30, 2, 0), // cell seam
    RECT(0, 99, 30, 2, 0), // cell seam
    RECT(0, 107, 30, 2, 0), // cell seam
    RECT(0, 115, 30, 2, 0), // cell seam
    RECT(0, 123, 30, 2, 0), // cell seam
    RECT(0, 131, 30, 2, 0), // cell seam
    RECT(0, 139, 30, 2, 0), // cell seam
    RECT(0, 147, 30, 2, 0), // cell seam
    RECT(0, 155, 30, 2, 0), // cell seam
    RECT(0, 163, 30, 2, 0), // cell seam
    RECT(0, 43, 30, 16, 4), // reading block
    RECT(0, 41, 30, 2, 0), // reading seam
    RECT(0, 165, 30, 16, 4), // link block
    RECT(0, 183, 30, 16, 4), // quiet block
    RECT(0, 181, 30, 2, 0), // link seam
    RECT(0, 199, 30, 2, 0), // quiet seam
};

static const FrameArt s_engineering_lower_decks = {s_engineering_lower_decks_shapes, NULL, ARRAY_LENGTH(s_engineering_lower_decks_shapes)};

static const uint8_t s_engineering_lower_decks_lower_decks[] = {
    GColorBlackARGB8,
    GColorOrangeARGB8, // bottom elbow curve
    GColorRajahARGB8, // bar-4
    GColorMelonARGB8, // bar-8
    GColorChromeYellowARGB8, // reading block
};

static const uint8_t s_engineering_lower_decks_lower_decks_mono[] = {
    GColorBlackARGB8,
    GColorDarkGrayARGB8, // bottom elbow curve
    GColorWhiteARGB8, // bar-4
    GColorLightGrayARGB8, // bar-8
    GColorLightGrayARGB8, // reading block
};

// Engineering, as Lower Decks PADD, Lower Decks PADD Mono draw it
static const FrameShape s_engineering_lower_decks_padd_shapes[] = {
    FILLET(30, 14, 9.1667, FRAME_TOP_LEFT, 1), // bottom elbow curve
    FILLET(30, 209.8333, 9.1667, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    ROUND(0, 0, 30, 114, 20.75, 0, 0, 0, 1), // rail bottom half
    ROUND(0, 114, 30, 114, 0, 0, 0, 20.75, 1), // rail top half
    RECT(30, 0, 108, 14, 1), // bar-6
    RECT(140, 0, 39, 14, 2), // bar-7
    RECT(181, 0, 8, 14, 3), // bar-8
    RECT(193, 0, 7, 14, 2), // bar-10
    RECT(30, 219, 15, 9, 1), // bar-1
    RECT(47, 219, 46, 9, 2), // bar-2
    RECT(95, 219, 9, 9, 3), // bar-3
    RECT(192, 219, 8, 9, 2), // bar-5
    RECT(106, 219, 84, 9, 1), // bar-4
    ROUND(106, 224, 23, 4, 0, 1.75, 0, 0, 0), // bar-4 cut-out
    RECT(0, 59, 30, 2, 0), // cell seam
    RECT(0, 67, 30, 2, 0), // cell seam
    RECT(0, 75, 30, 2, 0), // cell seam
    RECT(0, 83, 30, 2, 0), // cell seam
    RECT(0, 91, 30, 2, 0), // cell seam
    RECT(0, 99, 30, 2, 0), // cell seam
    RECT(0, 107, 30, 2, 0), // cell seam
    RECT(0, 115, 30, 2, 0), // cell seam
    RECT(0, 123, 30, 2, 0), // cell seam
    RECT(0, 131, 30, 2, 0), // cell seam
    RECT(0, 139, 30, 2, 0), // cell seam
    RECT(0, 147, 30, 2, 0), // cell seam
    RECT(0, 155, 30, 2, 0), // cell seam
    RECT(0, 163, 30, 2, 0), // cell seam
    RECT(0, 43, 30, 16, 4), // reading block
    RECT(0, 41, 30, 2, 0), // reading seam
    RECT(0, 165, 30, 16, 4), // link block
    RECT(0, 183, 30, 16, 4), // quiet block
    RECT(0, 181, 30, 2, 0), // link seam
    RECT(0, 199, 30, 2, 0), // quiet seam
};

static const FrameArt s_engineering_lower_decks_padd = {s_engineering_lower_decks_padd_shapes, NULL, ARRAY_LENGTH(s_engineering_lower_decks_padd_shapes)};

static const uint8_t s_engineering_lower_decks_padd_lower_decks_padd[] = {
    GColorBlackARGB8,
    GColorPictonBlueARGB8, // bottom elbow curve
    GColorCelesteARGB8, // bar-7
    GColorCadetBlueARGB8, // bar-8
    GColorBabyBlueEyesARGB8, // reading block
};

static const uint8_t s_engineering_lower_decks_padd_lower_decks_padd_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // bottom elbow curve
    GColorWhiteARGB8, // bar-7
    GColorDarkGrayARGB8, // bar-8
    GColorWhiteARGB8, // reading block
};

// Engineering, as Voyager, Voyager Mono draw it
static const FrameShape s_engineering_voyager_shapes[] = {
    FILLET(30, 14, 9.1667, FRAME_TOP_LEFT, 1), // bottom elbow curve
    FILLET(30, 209.8333, 9.1667, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    ROUND(0, 0, 30, 114, 20.75, 0, 0, 0, 1), // rail bottom half
    ROUND(0, 114, 30, 114, 0, 0, 0, 20.75, 1), // rail top half
    RECT(30, 0, 126, 14, 1), // bar-6
    RECT(157, 0, 33, 14, 2), // bar-7
    RECT(191, 0, 7, 14, 3), // bar-8
    RECT(30, 219, 23, 9, 1), // bar-1
    RECT(54, 219, 33, 9, 4), // bar-2
    RECT(88, 219, 7, 9, 3), // bar-3
    RECT(96, 219, 103, 9, 1), // bar-4
    RECT(96, 224, 35, 4, 0), // bar-4 cut-out
    RECT(0, 59, 30, 2, 0), // cell seam
    RECT(0, 67, 30, 2, 0), // cell seam
    RECT(0, 75, 30, 2, 0), // cell seam
    RECT(0, 83, 30, 2, 0), // cell seam
    RECT(0, 91, 30, 2, 0), // cell seam
    RECT(0, 99, 30, 2, 0), // cell seam
    RECT(0, 107, 30, 2, 0), // cell seam
    RECT(0, 115, 30, 2, 0), // cell seam
    RECT(0, 123, 30, 2, 0), // cell seam
    RECT(0, 131, 30, 2, 0), // cell seam
    RECT(0, 139, 30, 2, 0), // cell seam
    RECT(0, 147, 30, 2, 0), // cell seam
    RECT(0, 155, 30, 2, 0), // cell seam
    RECT(0, 163, 30, 2, 0), // cell seam
    RECT(0, 43, 30, 16, 2), // reading block
    RECT(0, 41, 30, 2, 0), // reading seam
    RECT(0, 165, 30, 16, 2), // link block
    RECT(0, 183, 30, 16, 2), // quiet block
    RECT(0, 181, 30, 2, 0), // link seam
    RECT(0, 199, 30, 2, 0), // quiet seam
};

static const FrameArt s_engineering_voyager = {s_engineering_voyager_shapes, NULL, ARRAY_LENGTH(s_engineering_voyager_shapes)};

static const uint8_t s_engineering_voyager_voyager[] = {
    GColorBlackARGB8,
    GColorLibertyARGB8, // bottom elbow curve
    GColorMelonARGB8, // bar-7
    GColorBlueMoonARGB8, // bar-8
    GColorChromeYellowARGB8, // bar-2
};

static const uint8_t s_engineering_voyager_voyager_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // bottom elbow curve
    GColorWhiteARGB8, // bar-7
    GColorDarkGrayARGB8, // bar-8
    GColorWhiteARGB8, // bar-2
};

const FrameLook frame_starfleet_engineering_looks[FRAME_THEMES] = {
    {&s_engineering_standard, s_engineering_standard_classic},
    {&s_engineering_lower_decks, s_engineering_lower_decks_lower_decks},
    {&s_engineering_lower_decks_padd, s_engineering_lower_decks_padd_lower_decks_padd},
    {&s_engineering_standard, s_engineering_standard_nemesis_blue},
    {&s_engineering_standard, s_engineering_standard_mono},
    {&s_engineering_lower_decks, s_engineering_lower_decks_lower_decks_mono},
    {&s_engineering_lower_decks_padd, s_engineering_lower_decks_padd_lower_decks_padd_mono},
    {&s_engineering_voyager, s_engineering_voyager_voyager},
    {&s_engineering_voyager, s_engineering_voyager_voyager_mono},
    {&s_engineering_standard, s_engineering_standard_deep_space_nine},
    {&s_engineering_standard, s_engineering_standard_defiant},
    {&s_engineering_standard, s_engineering_standard_borg_replica},
    {&s_engineering_standard, s_engineering_standard_klingon_replica},
    {&s_engineering_standard, s_engineering_standard_cardassian_replica},
    {&s_engineering_standard, s_engineering_standard_romulan_replica},
};
