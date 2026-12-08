/**
 * @file stardate.c
 * @brief The Starfleet Stardate frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "starfleet.h"

// Stardate, as Classic, Nemesis Blue, Mono, Deep Space Nine, Defiant, Borg Replica, Klingon Replica, Cardassian Replica, Romulan Replica draw it
static const FrameShape s_stardate_standard_shapes[] = {
    FILLET(47, 53.5, 12.5, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    FILLET(47, 88, 12.5, FRAME_TOP_LEFT, 2), // bottom elbow curve
    ROUND(0, 0, 47, 75, 0, 0, 0, 33.25, 1), // rail top half
    RECT(0, 0, 47, 22, 3), // top cap
    RECT(0, 20, 47, 2, 0), // top cap edge
    ROUND(0, 79, 47, 149, 33.25, 0, 0, 0, 2), // rail bottom half
    RECT(0, 115, 47, 2, 0), // rail block edge
    RECT(0, 152, 47, 2, 0), // rail block edge
    RECT(0, 154, 47, 38, 4), // rail block
    RECT(0, 190, 47, 2, 0), // rail block edge
    RECT(0, 192, 47, 36, 5), // foot block
    RECT(0, 227, 47, 1, 0), // foot block edge
    RECT(47, 66, 60, 9, 1), // bar-1
    RECT(108, 66, 5, 9, 6), // bar-2
    RECT(114, 66, 25, 9, 7), // bar-3
    RECT(140, 66, 53, 9, 8), // bar-4
    RECT(194, 66, 6, 9, 9), // bar-5
    RECT(47, 79, 60, 9, 2), // bar-6
    RECT(108, 79, 5, 9, 10), // bar-7
    RECT(114, 79, 25, 5, 11), // bar-8
    RECT(140, 79, 53, 9, 12), // bar-9
    RECT(194, 79, 6, 9, 13), // bar-10
};

static const FrameArt s_stardate_standard = {s_stardate_standard_shapes, NULL, ARRAY_LENGTH(s_stardate_standard_shapes)};

static const uint8_t s_stardate_standard_classic[] = {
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

static const uint8_t s_stardate_standard_nemesis_blue[] = {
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

static const uint8_t s_stardate_standard_mono[] = {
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

static const uint8_t s_stardate_standard_deep_space_nine[] = {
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

static const uint8_t s_stardate_standard_defiant[] = {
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

static const uint8_t s_stardate_standard_borg_replica[] = {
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

static const uint8_t s_stardate_standard_klingon_replica[] = {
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

static const uint8_t s_stardate_standard_cardassian_replica[] = {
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

static const uint8_t s_stardate_standard_romulan_replica[] = {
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

// Stardate, as Lower Decks, Lower Decks Mono draw it
static const FrameShape s_stardate_lower_decks_shapes[] = {
    FILLET(47, 56.8333, 9.1667, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    RECT(106, 66, 86, 9, 2), // bar-4
    ROUND(106, 71, 28, 4, 0, 1.75, 0, 0, 0), // bar-4 cut-out
    RECT(106, 61, 35, 2, 1), // bar-4 accent line
    FILLET(47, 88, 9.1667, FRAME_TOP_LEFT, 1), // bottom elbow curve
    RECT(106, 79, 86, 9, 2), // bar-9
    ROUND(106, 79, 28, 5, 0, 0, 1.75, 0, 0), // bar-9 cut-out
    RECT(106, 91, 35, 2, 1), // bar-9 accent line
    ROUND(0, 0, 47, 75, 0, 0, 0, 20.75, 1), // rail top half
    RECT(0, 0, 47, 22, 2), // top cap
    RECT(0, 20, 47, 2, 0), // top cap edge
    ROUND(0, 79, 47, 149, 20.75, 0, 0, 0, 1), // rail bottom half
    RECT(0, 115, 47, 2, 0), // rail block edge
    RECT(0, 153, 47, 2, 0), // rail block edge
    RECT(0, 155, 47, 38, 3), // rail block
    RECT(0, 191, 47, 2, 0), // rail block edge
    RECT(47, 66, 13, 9, 1), // bar-1
    RECT(62, 66, 16, 9, 1), // bar-2
    RECT(80, 66, 24, 9, 4), // bar-3
    RECT(194, 66, 6, 9, 1), // bar-5
    RECT(47, 79, 13, 9, 1), // bar-6
    RECT(62, 79, 16, 9, 1), // bar-7
    RECT(80, 79, 24, 9, 4), // bar-8
    RECT(194, 79, 6, 9, 1), // bar-10
};

static const FrameArt s_stardate_lower_decks = {s_stardate_lower_decks_shapes, NULL, ARRAY_LENGTH(s_stardate_lower_decks_shapes)};

static const uint8_t s_stardate_lower_decks_lower_decks[] = {
    GColorBlackARGB8,
    GColorOrangeARGB8, // top elbow curve
    GColorRajahARGB8, // bar-4
    GColorChromeYellowARGB8, // rail block
    GColorMelonARGB8, // bar-3
};

static const uint8_t s_stardate_lower_decks_lower_decks_mono[] = {
    GColorBlackARGB8,
    GColorDarkGrayARGB8, // top elbow curve
    GColorWhiteARGB8, // bar-4
    GColorLightGrayARGB8, // rail block
    GColorLightGrayARGB8, // bar-3
};

// Stardate, as Lower Decks PADD, Lower Decks PADD Mono draw it
static const FrameShape s_stardate_lower_decks_padd_shapes[] = {
    FILLET(47, 56.8333, 9.1667, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    FILLET(47, 88, 9.1667, FRAME_TOP_LEFT, 1), // bottom elbow curve
    ROUND(0, 0, 47, 75, 0, 0, 0, 20.75, 1), // rail top half
    RECT(0, 0, 47, 22, 2), // top cap
    RECT(0, 20, 47, 2, 0), // top cap edge
    ROUND(0, 79, 47, 149, 20.75, 0, 0, 0, 1), // rail bottom half
    RECT(0, 115, 47, 2, 0), // rail block edge
    RECT(0, 117, 47, 38, 3), // rail block
    RECT(0, 153, 47, 2, 0), // rail block edge
    RECT(0, 155, 47, 38, 2), // rail block
    RECT(0, 191, 47, 2, 0), // rail block edge
    RECT(47, 66, 13, 9, 1), // bar-1
    RECT(62, 66, 41, 9, 4), // bar-2
    RECT(105, 66, 9, 9, 5), // bar-3
    RECT(192, 66, 8, 9, 4), // bar-5
    RECT(116, 66, 74, 9, 1), // bar-4
    ROUND(116, 71, 20, 4, 0, 1.75, 0, 0, 0), // bar-4 cut-out
    RECT(47, 79, 13, 9, 1), // bar-6
    RECT(62, 79, 41, 9, 4), // bar-7
    RECT(105, 79, 9, 9, 5), // bar-8
    RECT(192, 79, 8, 9, 4), // bar-10
    RECT(116, 79, 74, 9, 1), // bar-9
    ROUND(116, 79, 20, 5, 0, 0, 1.75, 0, 0), // bar-9 cut-out
};

static const FrameArt s_stardate_lower_decks_padd = {s_stardate_lower_decks_padd_shapes, NULL, ARRAY_LENGTH(s_stardate_lower_decks_padd_shapes)};

static const uint8_t s_stardate_lower_decks_padd_lower_decks_padd[] = {
    GColorBlackARGB8,
    GColorPictonBlueARGB8, // top elbow curve
    GColorLibertyARGB8, // top cap
    GColorBabyBlueEyesARGB8, // rail block
    GColorCelesteARGB8, // bar-2
    GColorCadetBlueARGB8, // bar-3
};

static const uint8_t s_stardate_lower_decks_padd_lower_decks_padd_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // top elbow curve
    GColorDarkGrayARGB8, // top cap
    GColorWhiteARGB8, // rail block
    GColorWhiteARGB8, // bar-2
    GColorDarkGrayARGB8, // bar-3
};

// Stardate, as Voyager, Voyager Mono draw it
static const FrameShape s_stardate_voyager_shapes[] = {
    FILLET(47, 56.8333, 9.1667, FRAME_BOTTOM_LEFT, 1), // top elbow curve
    FILLET(47, 88, 9.1667, FRAME_TOP_LEFT, 1), // bottom elbow curve
    ROUND(0, 0, 47, 75, 0, 0, 0, 20.75, 1), // rail top half
    RECT(0, 0, 47, 22, 2), // top cap
    RECT(0, 20, 47, 2, 0), // top cap edge
    ROUND(0, 79, 47, 149, 20.75, 0, 0, 0, 1), // rail bottom half
    RECT(0, 115, 47, 2, 0), // rail block edge
    RECT(0, 152, 47, 2, 0), // rail block edge
    RECT(0, 154, 47, 38, 3), // rail block
    RECT(0, 190, 47, 2, 0), // rail block edge
    RECT(0, 192, 47, 36, 1), // foot block
    RECT(0, 227, 47, 1, 0), // foot block edge
    RECT(47, 66, 20, 9, 1), // bar-1
    RECT(68, 66, 30, 9, 2), // bar-2
    RECT(99, 66, 6, 9, 4), // bar-3
    RECT(106, 66, 93, 9, 1), // bar-4
    RECT(106, 58, 32, 3, 5), // bar-4 accent line
    RECT(106, 71, 32, 4, 0), // bar-4 cut-out
    RECT(47, 79, 20, 9, 1), // bar-6
    RECT(68, 79, 30, 9, 3), // bar-7
    RECT(99, 79, 6, 9, 4), // bar-8
    RECT(106, 79, 93, 9, 1), // bar-9
    RECT(106, 93, 32, 3, 4), // bar-9 accent line
    RECT(106, 79, 32, 5, 0), // bar-9 cut-out
    RECT(106, 73, 11, 9, 5), // blockhead
};

static const FrameArt s_stardate_voyager = {s_stardate_voyager_shapes, NULL, ARRAY_LENGTH(s_stardate_voyager_shapes)};

static const uint8_t s_stardate_voyager_voyager[] = {
    GColorBlackARGB8,
    GColorLibertyARGB8, // top elbow curve
    GColorChromeYellowARGB8, // top cap
    GColorMelonARGB8, // rail block
    GColorBlueMoonARGB8, // bar-3
    GColorBabyBlueEyesARGB8, // bar-4 accent line
};

static const uint8_t s_stardate_voyager_voyager_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // top elbow curve
    GColorWhiteARGB8, // top cap
    GColorWhiteARGB8, // rail block
    GColorDarkGrayARGB8, // bar-3
    GColorWhiteARGB8, // bar-4 accent line
};

const FrameLook frame_starfleet_stardate_looks[FRAME_THEMES] = {
    {&s_stardate_standard, s_stardate_standard_classic},
    {&s_stardate_lower_decks, s_stardate_lower_decks_lower_decks},
    {&s_stardate_lower_decks_padd, s_stardate_lower_decks_padd_lower_decks_padd},
    {&s_stardate_standard, s_stardate_standard_nemesis_blue},
    {&s_stardate_standard, s_stardate_standard_mono},
    {&s_stardate_lower_decks, s_stardate_lower_decks_lower_decks_mono},
    {&s_stardate_lower_decks_padd, s_stardate_lower_decks_padd_lower_decks_padd_mono},
    {&s_stardate_voyager, s_stardate_voyager_voyager},
    {&s_stardate_voyager, s_stardate_voyager_voyager_mono},
    {&s_stardate_standard, s_stardate_standard_deep_space_nine},
    {&s_stardate_standard, s_stardate_standard_defiant},
    {&s_stardate_standard, s_stardate_standard_borg_replica},
    {&s_stardate_standard, s_stardate_standard_klingon_replica},
    {&s_stardate_standard, s_stardate_standard_cardassian_replica},
    {&s_stardate_standard, s_stardate_standard_romulan_replica},
};
