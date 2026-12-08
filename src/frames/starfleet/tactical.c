/**
 * @file tactical.c
 * @brief The Starfleet Tactical frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "starfleet.h"

// Tactical, as Classic, Nemesis Blue, Mono, Deep Space Nine, Defiant, Borg Replica, Klingon Replica, Cardassian Replica, Romulan Replica draw it
static const FrameShape s_tactical_standard_shapes[] = {
    FILLET(47, 57.5, 12.5, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    FILLET(47, 159, 12.5, FRAME_TOP_LEFT, 2), // bottom elbow curve
    ROUND(0, 0, 47, 79, 0, 0, 0, 33.25, 1), // rail top half
    RECT(0, 0, 47, 22, 3), // top cap
    RECT(0, 20, 47, 2, 0), // top cap edge
    ROUND(0, 150, 47, 78, 33.25, 0, 0, 0, 2), // rail bottom half
    RECT(0, 174, 47, 2, 0), // rail block edge
    RECT(0, 176, 47, 27, 4), // rail block
    FILLET(0, 150, 33.3333, FRAME_TOP_LEFT, 0), // rail block, cut by the rail bottom half corner
    RECT(0, 201, 47, 2, 0), // rail block edge
    RECT(0, 203, 47, 25, 5), // foot block
    RECT(0, 227, 47, 1, 0), // foot block edge
    RECT(47, 70, 60, 9, 1), // bar-1
    RECT(108, 70, 5, 9, 6), // bar-2
    RECT(114, 70, 25, 9, 7), // bar-3
    RECT(140, 70, 53, 9, 8), // bar-4
    RECT(194, 70, 6, 9, 9), // bar-5
    ROUND(2, 88, 47, 23, 11.5, 11.5, 11.5, 11.5, 2), // latitude pill
    ROUND(2, 119, 47, 23, 11.5, 11.5, 11.5, 11.5, 4), // longitude pill
    RECT(47, 150, 60, 9, 2), // bar-6
    RECT(108, 150, 5, 9, 10), // bar-7
    RECT(114, 150, 25, 5, 11), // bar-8
    RECT(140, 150, 53, 9, 12), // bar-9
    RECT(194, 150, 6, 9, 13), // bar-10
};

static const FrameArt s_tactical_standard = {s_tactical_standard_shapes, NULL, ARRAY_LENGTH(s_tactical_standard_shapes)};

static const uint8_t s_tactical_standard_classic[] = {
    GColorBlackARGB8,
    GColorPictonBlueARGB8, // top elbow curve
    GColorRoseValeARGB8, // bottom elbow curve
    GColorBabyBlueEyesARGB8, // top cap
    GColorOrangeARGB8, // rail block
    GColorRajahARGB8, // foot block
    GColorOrangeARGB8, // bar-2
    GColorBabyBlueEyesARGB8, // bar-3
    GColorBabyBlueEyesARGB8, // bar-4
    GColorRoseValeARGB8, // bar-5
    GColorRajahARGB8, // bar-7
    GColorRoseValeARGB8, // bar-8
    GColorBabyBlueEyesARGB8, // bar-9
    GColorRajahARGB8, // bar-10
};

static const uint8_t s_tactical_standard_nemesis_blue[] = {
    GColorBlackARGB8,
    GColorBlueMoonARGB8, // top elbow curve
    GColorBlueMoonARGB8, // bottom elbow curve
    GColorRajahARGB8, // top cap
    GColorPictonBlueARGB8, // rail block
    GColorBlueMoonARGB8, // foot block
    GColorMelonARGB8, // bar-2
    GColorPictonBlueARGB8, // bar-3
    GColorBlueARGB8, // bar-4
    GColorDarkGrayARGB8, // bar-5
    GColorRajahARGB8, // bar-7
    GColorWhiteARGB8, // bar-8
    GColorBlueMoonARGB8, // bar-9
    GColorDarkGrayARGB8, // bar-10
};

static const uint8_t s_tactical_standard_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // top elbow curve
    GColorWhiteARGB8, // bottom elbow curve
    GColorWhiteARGB8, // top cap
    GColorDarkGrayARGB8, // rail block
    GColorDarkGrayARGB8, // foot block
    GColorDarkGrayARGB8, // bar-2
    GColorWhiteARGB8, // bar-3
    GColorWhiteARGB8, // bar-4
    GColorWhiteARGB8, // bar-5
    GColorDarkGrayARGB8, // bar-7
    GColorWhiteARGB8, // bar-8
    GColorWhiteARGB8, // bar-9
    GColorDarkGrayARGB8, // bar-10
};

static const uint8_t s_tactical_standard_deep_space_nine[] = {
    GColorBlackARGB8,
    GColorChromeYellowARGB8, // top elbow curve
    GColorRoseValeARGB8, // bottom elbow curve
    GColorPurpureusARGB8, // top cap
    GColorRoseValeARGB8, // rail block
    GColorYellowARGB8, // foot block
    GColorRoseValeARGB8, // bar-2
    GColorPurpureusARGB8, // bar-3
    GColorPurpureusARGB8, // bar-4
    GColorRoseValeARGB8, // bar-5
    GColorYellowARGB8, // bar-7
    GColorRoseValeARGB8, // bar-8
    GColorPurpureusARGB8, // bar-9
    GColorYellowARGB8, // bar-10
};

static const uint8_t s_tactical_standard_defiant[] = {
    GColorBlackARGB8,
    GColorPurpureusARGB8, // top elbow curve
    GColorRajahARGB8, // bottom elbow curve
    GColorPurpureusARGB8, // top cap
    GColorMelonARGB8, // rail block
    GColorRajahARGB8, // foot block
    GColorMelonARGB8, // bar-2
    GColorPurpureusARGB8, // bar-3
    GColorPurpureusARGB8, // bar-4
    GColorRajahARGB8, // bar-5
    GColorRajahARGB8, // bar-7
    GColorRajahARGB8, // bar-8
    GColorPurpureusARGB8, // bar-9
    GColorRajahARGB8, // bar-10
};

static const uint8_t s_tactical_standard_borg_replica[] = {
    GColorBlackARGB8,
    GColorMintGreenARGB8, // top elbow curve
    GColorIslamicGreenARGB8, // bottom elbow curve
    GColorIslamicGreenARGB8, // top cap
    GColorIslamicGreenARGB8, // rail block
    GColorMayGreenARGB8, // foot block
    GColorIslamicGreenARGB8, // bar-2
    GColorIslamicGreenARGB8, // bar-3
    GColorIslamicGreenARGB8, // bar-4
    GColorIslamicGreenARGB8, // bar-5
    GColorMayGreenARGB8, // bar-7
    GColorIslamicGreenARGB8, // bar-8
    GColorIslamicGreenARGB8, // bar-9
    GColorMayGreenARGB8, // bar-10
};

static const uint8_t s_tactical_standard_klingon_replica[] = {
    GColorBlackARGB8,
    GColorDarkCandyAppleRedARGB8, // top elbow curve
    GColorRedARGB8, // bottom elbow curve
    GColorOrangeARGB8, // top cap
    GColorChromeYellowARGB8, // rail block
    GColorRedARGB8, // foot block
    GColorChromeYellowARGB8, // bar-2
    GColorOrangeARGB8, // bar-3
    GColorOrangeARGB8, // bar-4
    GColorRedARGB8, // bar-5
    GColorRedARGB8, // bar-7
    GColorRedARGB8, // bar-8
    GColorOrangeARGB8, // bar-9
    GColorRedARGB8, // bar-10
};

static const uint8_t s_tactical_standard_cardassian_replica[] = {
    GColorBlackARGB8,
    GColorMelonARGB8, // top elbow curve
    GColorRoseValeARGB8, // bottom elbow curve
    GColorRoseValeARGB8, // top cap
    GColorMediumSpringGreenARGB8, // rail block
    GColorCyanARGB8, // foot block
    GColorMediumSpringGreenARGB8, // bar-2
    GColorRoseValeARGB8, // bar-3
    GColorRoseValeARGB8, // bar-4
    GColorRoseValeARGB8, // bar-5
    GColorCyanARGB8, // bar-7
    GColorRoseValeARGB8, // bar-8
    GColorRoseValeARGB8, // bar-9
    GColorCyanARGB8, // bar-10
};

static const uint8_t s_tactical_standard_romulan_replica[] = {
    GColorBlackARGB8,
    GColorVividCeruleanARGB8, // top elbow curve
    GColorVividCeruleanARGB8, // bottom elbow curve
    GColorFollyARGB8, // top cap
    GColorMediumSpringGreenARGB8, // rail block
    GColorMayGreenARGB8, // foot block
    GColorMediumSpringGreenARGB8, // bar-2
    GColorFollyARGB8, // bar-3
    GColorFollyARGB8, // bar-4
    GColorVividCeruleanARGB8, // bar-5
    GColorMayGreenARGB8, // bar-7
    GColorVividCeruleanARGB8, // bar-8
    GColorFollyARGB8, // bar-9
    GColorMayGreenARGB8, // bar-10
};

// Tactical, as Lower Decks, Lower Decks Mono draw it
static const FrameShape s_tactical_lower_decks_shapes[] = {
    FILLET(47, 60.8333, 9.1667, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    RECT(106, 70, 86, 9, 2), // bar-4
    ROUND(106, 75, 28, 4, 0, 1.75, 0, 0, 0), // bar-4 cut-out
    RECT(106, 65, 35, 2, 1), // bar-4 accent line
    FILLET(47, 159, 9.1667, FRAME_TOP_LEFT, 1), // bottom elbow curve
    RECT(106, 150, 86, 9, 2), // bar-9
    ROUND(106, 150, 28, 4, 0, 0, 1.75, 0, 0), // bar-9 cut-out
    RECT(106, 162, 35, 2, 1), // bar-9 accent line
    ROUND(0, 0, 47, 79, 0, 0, 0, 20.75, 1), // rail top half
    RECT(0, 0, 47, 22, 2), // top cap
    RECT(0, 20, 47, 2, 0), // top cap edge
    ROUND(0, 150, 47, 78, 20.75, 0, 0, 0, 1), // rail bottom half
    RECT(0, 175, 47, 2, 0), // rail block edge
    RECT(0, 177, 47, 27, 3), // rail block
    RECT(0, 202, 47, 2, 0), // rail block edge
    RECT(47, 70, 13, 9, 1), // bar-1
    RECT(62, 70, 16, 9, 1), // bar-2
    RECT(80, 70, 24, 9, 4), // bar-3
    RECT(194, 70, 6, 9, 1), // bar-5
    ROUND(2, 88, 45, 23, 11.5, 11.5, 11.5, 11.5, 1), // latitude pill
    ROUND(2, 119, 45, 23, 11.5, 11.5, 11.5, 11.5, 3), // longitude pill
    RECT(47, 150, 13, 9, 1), // bar-6
    RECT(62, 150, 16, 9, 1), // bar-7
    RECT(80, 150, 24, 9, 4), // bar-8
    RECT(194, 150, 6, 9, 1), // bar-10
};

static const FrameArt s_tactical_lower_decks = {s_tactical_lower_decks_shapes, NULL, ARRAY_LENGTH(s_tactical_lower_decks_shapes)};

static const uint8_t s_tactical_lower_decks_lower_decks[] = {
    GColorBlackARGB8,
    GColorOrangeARGB8, // top elbow curve
    GColorRajahARGB8, // bar-4
    GColorChromeYellowARGB8, // rail block
    GColorMelonARGB8, // bar-3
};

static const uint8_t s_tactical_lower_decks_lower_decks_mono[] = {
    GColorBlackARGB8,
    GColorDarkGrayARGB8, // top elbow curve
    GColorWhiteARGB8, // bar-4
    GColorLightGrayARGB8, // rail block
    GColorLightGrayARGB8, // bar-3
};

// Tactical, as Lower Decks PADD, Lower Decks PADD Mono draw it
static const FrameShape s_tactical_lower_decks_padd_shapes[] = {
    FILLET(47, 60.8333, 9.1667, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    FILLET(47, 159, 9.1667, FRAME_TOP_LEFT, 1), // bottom elbow curve
    ROUND(0, 0, 47, 79, 0, 0, 0, 20.75, 1), // rail top half
    RECT(0, 0, 47, 22, 2), // top cap
    RECT(0, 20, 47, 2, 0), // top cap edge
    ROUND(0, 150, 47, 78, 20.75, 0, 0, 0, 1), // rail bottom half
    RECT(0, 175, 47, 2, 0), // rail block edge
    RECT(0, 177, 47, 27, 2), // rail block
    RECT(0, 202, 47, 2, 0), // rail block edge
    RECT(47, 70, 13, 9, 1), // bar-1
    RECT(62, 70, 41, 9, 3), // bar-2
    RECT(105, 70, 9, 9, 4), // bar-3
    RECT(192, 70, 8, 9, 3), // bar-5
    RECT(116, 70, 74, 9, 1), // bar-4
    ROUND(116, 75, 20, 4, 0, 1.75, 0, 0, 0), // bar-4 cut-out
    ROUND(2, 88, 45, 23, 11.5, 11.5, 11.5, 11.5, 5), // latitude pill
    ROUND(2, 119, 45, 23, 11.5, 11.5, 11.5, 11.5, 2), // longitude pill
    RECT(47, 150, 13, 9, 1), // bar-6
    RECT(62, 150, 41, 9, 3), // bar-7
    RECT(105, 150, 9, 9, 4), // bar-8
    RECT(192, 150, 8, 9, 3), // bar-10
    RECT(116, 150, 74, 9, 1), // bar-9
    ROUND(116, 150, 20, 4, 0, 0, 1.75, 0, 0), // bar-9 cut-out
};

static const FrameArt s_tactical_lower_decks_padd = {s_tactical_lower_decks_padd_shapes, NULL, ARRAY_LENGTH(s_tactical_lower_decks_padd_shapes)};

static const uint8_t s_tactical_lower_decks_padd_lower_decks_padd[] = {
    GColorBlackARGB8,
    GColorPictonBlueARGB8, // top elbow curve
    GColorLibertyARGB8, // top cap
    GColorCelesteARGB8, // bar-2
    GColorCadetBlueARGB8, // bar-3
    GColorBabyBlueEyesARGB8, // latitude pill
};

static const uint8_t s_tactical_lower_decks_padd_lower_decks_padd_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // top elbow curve
    GColorDarkGrayARGB8, // top cap
    GColorWhiteARGB8, // bar-2
    GColorDarkGrayARGB8, // bar-3
    GColorWhiteARGB8, // latitude pill
};

// Tactical, as Voyager, Voyager Mono draw it
static const FrameShape s_tactical_voyager_shapes[] = {
    FILLET(47, 60.8333, 9.1667, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    FILLET(47, 159, 9.1667, FRAME_TOP_LEFT, 1), // bottom elbow curve
    ROUND(0, 0, 47, 79, 0, 0, 0, 20.75, 1), // rail top half
    RECT(0, 0, 47, 22, 2), // top cap
    RECT(0, 20, 47, 2, 0), // top cap edge
    ROUND(0, 150, 47, 78, 20.75, 0, 0, 0, 1), // rail bottom half
    RECT(0, 174, 47, 2, 0), // rail block edge
    RECT(0, 176, 47, 27, 3), // rail block
    RECT(0, 201, 47, 2, 0), // rail block edge
    RECT(0, 203, 47, 25, 1), // foot block
    RECT(0, 227, 47, 1, 0), // foot block edge
    RECT(47, 70, 20, 9, 1), // bar-1
    RECT(68, 70, 30, 9, 2), // bar-2
    RECT(99, 70, 6, 9, 4), // bar-3
    RECT(106, 70, 93, 9, 1), // bar-4
    RECT(106, 65, 32, 3, 5), // bar-4 accent line
    RECT(106, 75, 32, 4, 0), // bar-4 cut-out
    ROUND(2, 88, 47, 23, 11.5, 11.5, 11.5, 11.5, 1), // latitude pill
    ROUND(2, 119, 47, 23, 11.5, 11.5, 11.5, 11.5, 3), // longitude pill
    RECT(47, 150, 20, 9, 1), // bar-6
    RECT(68, 150, 30, 9, 3), // bar-7
    RECT(99, 150, 6, 9, 4), // bar-8
    RECT(106, 150, 93, 9, 1), // bar-9
    RECT(106, 164, 32, 3, 4), // bar-9 accent line
    RECT(106, 150, 32, 4, 0), // bar-9 cut-out
};

static const FrameArt s_tactical_voyager = {s_tactical_voyager_shapes, NULL, ARRAY_LENGTH(s_tactical_voyager_shapes)};

static const uint8_t s_tactical_voyager_voyager[] = {
    GColorBlackARGB8,
    GColorLibertyARGB8, // top elbow curve
    GColorChromeYellowARGB8, // top cap
    GColorMelonARGB8, // rail block
    GColorBlueMoonARGB8, // bar-3
    GColorBabyBlueEyesARGB8, // bar-4 accent line
};

static const uint8_t s_tactical_voyager_voyager_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // top elbow curve
    GColorWhiteARGB8, // top cap
    GColorWhiteARGB8, // rail block
    GColorDarkGrayARGB8, // bar-3
    GColorWhiteARGB8, // bar-4 accent line
};

const FrameLook frame_starfleet_tactical_looks[FRAME_THEMES] = {
    {&s_tactical_standard, s_tactical_standard_classic},
    {&s_tactical_lower_decks, s_tactical_lower_decks_lower_decks},
    {&s_tactical_lower_decks_padd, s_tactical_lower_decks_padd_lower_decks_padd},
    {&s_tactical_standard, s_tactical_standard_nemesis_blue},
    {&s_tactical_standard, s_tactical_standard_mono},
    {&s_tactical_lower_decks, s_tactical_lower_decks_lower_decks_mono},
    {&s_tactical_lower_decks_padd, s_tactical_lower_decks_padd_lower_decks_padd_mono},
    {&s_tactical_voyager, s_tactical_voyager_voyager},
    {&s_tactical_voyager, s_tactical_voyager_voyager_mono},
    {&s_tactical_standard, s_tactical_standard_deep_space_nine},
    {&s_tactical_standard, s_tactical_standard_defiant},
    {&s_tactical_standard, s_tactical_standard_borg_replica},
    {&s_tactical_standard, s_tactical_standard_klingon_replica},
    {&s_tactical_standard, s_tactical_standard_cardassian_replica},
    {&s_tactical_standard, s_tactical_standard_romulan_replica},
};
