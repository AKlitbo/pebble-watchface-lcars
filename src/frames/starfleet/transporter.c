/**
 * @file transporter.c
 * @brief The Starfleet Transporter frame as shapes, and the colours each theme paints it in.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames.g.bin, and
 * the watch reads one look at a time from there.
 */
#include "starfleet.h"

// Transporter, as Classic, Nemesis Blue, Mono, Lower Decks Mono, Lower Decks PADD Mono, Voyager, Voyager Mono, Deep Space Nine, Defiant, Borg Replica, Klingon Replica, Cardassian Replica, Romulan Replica draw it
static const FrameShape s_transporter_standard_shapes[] = {
    ROUND(0, 0, 24, 228, 18, 0, 0, 18, 1), // left rail
    ROUND(176, 0, 24, 228, 0, 18, 18, 0, 1), // right rail
    RECT(24, 0, 116, 6, 1), // top strip
    RECT(142, 0, 20, 6, 2), // top strip accent
    RECT(164, 0, 12, 6, 1), // top strip
    RECT(24, 220, 38, 8, 1), // foot strip
    RECT(64, 220, 72, 8, 3), // foot strip accent
    RECT(138, 220, 38, 8, 1), // foot strip
    FILLET(24, 6, 8, FRAME_TOP_LEFT, 1), // rail curve
    FILLET(168, 6, 8, FRAME_TOP_RIGHT, 1), // rail curve
    FILLET(24, 212, 8, FRAME_BOTTOM_LEFT, 1), // rail curve
    FILLET(168, 212, 8, FRAME_BOTTOM_RIGHT, 1), // rail curve
    ROUND(28, 9, 138, 12, 12, 0, 0, 0, 4), // clock frame top bar
    ROUND(167, 9, 6, 12, 0, 6, 6, 0, 5), // clock frame cap
    RECT(28, 21, 10, 23, 4), // clock frame side
    RECT(28, 46, 16, 12, 6), // clock frame nub
    ROUND(28, 60, 10, 28, 0, 0, 0, 10, 7), // clock frame side, low
    FILLET(38, 21, 8, FRAME_TOP_LEFT, 4), // clock frame curve
    FILLET(38, 74, 8, FRAME_BOTTOM_LEFT, 7), // clock frame curve
    RECT(38, 82, 8, 6, 7), // clock frame foot
    RECT(49, 82, 28, 6, 5), // clock frame foot
    RECT(80, 82, 18, 6, 7), // clock frame foot
    RECT(101, 82, 3, 6, 5), // clock frame foot
    RECT(107, 82, 3, 6, 7), // clock frame foot
    RECT(113, 82, 22, 6, 7), // clock frame foot
    RECT(0, 30, 24, 2, 0), // cell seam
    RECT(0, 40, 24, 2, 0), // cell seam
    RECT(0, 50, 24, 2, 0), // cell seam
    RECT(0, 60, 24, 2, 0), // cell seam
    RECT(0, 70, 24, 2, 0), // cell seam
    RECT(0, 80, 24, 2, 0), // cell seam
    RECT(0, 90, 24, 2, 0), // cell seam
    RECT(0, 100, 24, 2, 0), // cell seam
    RECT(0, 110, 24, 2, 0), // cell seam
    RECT(0, 120, 24, 2, 0), // cell seam
    RECT(0, 130, 24, 2, 0), // cell seam
    RECT(0, 140, 24, 2, 0), // cell seam
    RECT(0, 150, 24, 2, 0), // cell seam
    RECT(0, 160, 24, 2, 0), // cell seam
    RECT(176, 30, 24, 2, 0), // cell seam
    RECT(176, 40, 24, 2, 0), // cell seam
    RECT(176, 50, 24, 2, 0), // cell seam
    RECT(176, 60, 24, 2, 0), // cell seam
    RECT(176, 70, 24, 2, 0), // cell seam
    RECT(176, 80, 24, 2, 0), // cell seam
    RECT(176, 90, 24, 2, 0), // cell seam
    RECT(176, 100, 24, 2, 0), // cell seam
    RECT(176, 110, 24, 2, 0), // cell seam
    RECT(176, 120, 24, 2, 0), // cell seam
    RECT(176, 130, 24, 2, 0), // cell seam
    RECT(176, 140, 24, 2, 0), // cell seam
    RECT(176, 150, 24, 2, 0), // cell seam
    RECT(176, 160, 24, 2, 0), // cell seam
    RECT(0, 162, 24, 16, 8), // reading block
    RECT(176, 162, 24, 16, 8), // reading block
    RECT(0, 178, 24, 2, 0), // reading seam
    RECT(176, 178, 24, 2, 0), // reading seam
    RECT(0, 180, 24, 16, 6), // state block
    RECT(176, 180, 24, 16, 6), // state block
    RECT(0, 196, 24, 2, 0), // state seam
    RECT(176, 196, 24, 2, 0), // state seam
};

static const FrameArt s_transporter_standard = {s_transporter_standard_shapes, NULL, ARRAY_LENGTH(s_transporter_standard_shapes)};

static const uint8_t s_transporter_standard_classic[] = {
    GColorBlackARGB8,
    GColorPictonBlueARGB8, // left rail
    GColorOrangeARGB8, // top strip accent
    GColorBabyBlueEyesARGB8, // foot strip accent
    GColorRajahARGB8, // clock frame top bar
    GColorOrangeARGB8, // clock frame cap
    GColorOrangeARGB8, // clock frame nub
    GColorBabyBlueEyesARGB8, // clock frame side, low
    GColorRajahARGB8, // reading block
};

static const uint8_t s_transporter_standard_nemesis_blue[] = {
    GColorBlackARGB8,
    GColorBlueMoonARGB8, // left rail
    GColorMelonARGB8, // top strip accent
    GColorPictonBlueARGB8, // foot strip accent
    GColorRajahARGB8, // clock frame top bar
    GColorMelonARGB8, // clock frame cap
    GColorPictonBlueARGB8, // clock frame nub
    GColorPictonBlueARGB8, // clock frame side, low
    GColorBlueMoonARGB8, // reading block
};

static const uint8_t s_transporter_standard_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // left rail
    GColorWhiteARGB8, // top strip accent
    GColorDarkGrayARGB8, // foot strip accent
    GColorWhiteARGB8, // clock frame top bar
    GColorDarkGrayARGB8, // clock frame cap
    GColorWhiteARGB8, // clock frame nub
    GColorWhiteARGB8, // clock frame side, low
    GColorWhiteARGB8, // reading block
};

static const uint8_t s_transporter_standard_lower_decks_mono[] = {
    GColorBlackARGB8,
    GColorDarkGrayARGB8, // left rail
    GColorLightGrayARGB8, // top strip accent
    GColorLightGrayARGB8, // foot strip accent
    GColorLightGrayARGB8, // clock frame top bar
    GColorWhiteARGB8, // clock frame cap
    GColorLightGrayARGB8, // clock frame nub
    GColorDarkGrayARGB8, // clock frame side, low
    GColorLightGrayARGB8, // reading block
};

static const uint8_t s_transporter_standard_lower_decks_padd_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // left rail
    GColorWhiteARGB8, // top strip accent
    GColorDarkGrayARGB8, // foot strip accent
    GColorDarkGrayARGB8, // clock frame top bar
    GColorWhiteARGB8, // clock frame cap
    GColorWhiteARGB8, // clock frame nub
    GColorLightGrayARGB8, // clock frame side, low
    GColorWhiteARGB8, // reading block
};

static const uint8_t s_transporter_standard_voyager[] = {
    GColorBlackARGB8,
    GColorLibertyARGB8, // left rail
    GColorChromeYellowARGB8, // top strip accent
    GColorBlueMoonARGB8, // foot strip accent
    GColorMelonARGB8, // clock frame top bar
    GColorChromeYellowARGB8, // clock frame cap
    GColorMelonARGB8, // clock frame nub
    GColorBlueMoonARGB8, // clock frame side, low
    GColorLibertyARGB8, // reading block
};

static const uint8_t s_transporter_standard_voyager_mono[] = {
    GColorBlackARGB8,
    GColorLightGrayARGB8, // left rail
    GColorWhiteARGB8, // top strip accent
    GColorDarkGrayARGB8, // foot strip accent
    GColorWhiteARGB8, // clock frame top bar
    GColorDarkGrayARGB8, // clock frame cap
    GColorWhiteARGB8, // clock frame nub
    GColorLightGrayARGB8, // clock frame side, low
    GColorLightGrayARGB8, // reading block
};

static const uint8_t s_transporter_standard_deep_space_nine[] = {
    GColorBlackARGB8,
    GColorChromeYellowARGB8, // left rail
    GColorRoseValeARGB8, // top strip accent
    GColorPurpureusARGB8, // foot strip accent
    GColorYellowARGB8, // clock frame top bar
    GColorRoseValeARGB8, // clock frame cap
    GColorRoseValeARGB8, // clock frame nub
    GColorPurpureusARGB8, // clock frame side, low
    GColorYellowARGB8, // reading block
};

static const uint8_t s_transporter_standard_defiant[] = {
    GColorBlackARGB8,
    GColorPurpureusARGB8, // left rail
    GColorMelonARGB8, // top strip accent
    GColorPurpureusARGB8, // foot strip accent
    GColorRajahARGB8, // clock frame top bar
    GColorMelonARGB8, // clock frame cap
    GColorMelonARGB8, // clock frame nub
    GColorPurpureusARGB8, // clock frame side, low
    GColorRajahARGB8, // reading block
};

static const uint8_t s_transporter_standard_borg_replica[] = {
    GColorBlackARGB8,
    GColorMintGreenARGB8, // left rail
    GColorIslamicGreenARGB8, // top strip accent
    GColorIslamicGreenARGB8, // foot strip accent
    GColorMayGreenARGB8, // clock frame top bar
    GColorIslamicGreenARGB8, // clock frame cap
    GColorIslamicGreenARGB8, // clock frame nub
    GColorIslamicGreenARGB8, // clock frame side, low
    GColorMayGreenARGB8, // reading block
};

static const uint8_t s_transporter_standard_klingon_replica[] = {
    GColorBlackARGB8,
    GColorDarkCandyAppleRedARGB8, // left rail
    GColorChromeYellowARGB8, // top strip accent
    GColorOrangeARGB8, // foot strip accent
    GColorRedARGB8, // clock frame top bar
    GColorChromeYellowARGB8, // clock frame cap
    GColorChromeYellowARGB8, // clock frame nub
    GColorOrangeARGB8, // clock frame side, low
    GColorRedARGB8, // reading block
};

static const uint8_t s_transporter_standard_cardassian_replica[] = {
    GColorBlackARGB8,
    GColorMelonARGB8, // left rail
    GColorMediumSpringGreenARGB8, // top strip accent
    GColorRoseValeARGB8, // foot strip accent
    GColorCyanARGB8, // clock frame top bar
    GColorMediumSpringGreenARGB8, // clock frame cap
    GColorMediumSpringGreenARGB8, // clock frame nub
    GColorRoseValeARGB8, // clock frame side, low
    GColorCyanARGB8, // reading block
};

static const uint8_t s_transporter_standard_romulan_replica[] = {
    GColorBlackARGB8,
    GColorVividCeruleanARGB8, // left rail
    GColorMediumSpringGreenARGB8, // top strip accent
    GColorFollyARGB8, // foot strip accent
    GColorMayGreenARGB8, // clock frame top bar
    GColorMediumSpringGreenARGB8, // clock frame cap
    GColorMediumSpringGreenARGB8, // clock frame nub
    GColorFollyARGB8, // clock frame side, low
    GColorMayGreenARGB8, // reading block
};

// Transporter, as Lower Decks, Lower Decks PADD draw it
static const FrameShape s_transporter_lower_decks_shapes[] = {
    ROUND(0, 0, 24, 228, 18, 0, 0, 18, 1), // left rail
    ROUND(176, 0, 24, 228, 0, 18, 18, 0, 1), // right rail
    RECT(24, 0, 116, 6, 1), // top strip
    RECT(142, 0, 20, 6, 2), // top strip accent
    RECT(164, 0, 12, 6, 1), // top strip
    RECT(24, 220, 38, 8, 1), // foot strip
    RECT(64, 220, 72, 8, 3), // foot strip accent
    RECT(138, 220, 38, 8, 1), // foot strip
    FILLET(24, 6, 8, FRAME_TOP_LEFT, 1), // rail curve
    FILLET(168, 6, 8, FRAME_TOP_RIGHT, 1), // rail curve
    FILLET(24, 212, 8, FRAME_BOTTOM_LEFT, 1), // rail curve
    FILLET(168, 212, 8, FRAME_BOTTOM_RIGHT, 1), // rail curve
    ROUND(28, 9, 138, 12, 12, 0, 0, 0, 2), // clock frame top bar
    ROUND(167, 9, 6, 12, 0, 6, 6, 0, 2), // clock frame cap
    RECT(28, 21, 10, 23, 2), // clock frame side
    RECT(28, 46, 16, 12, 4), // clock frame nub
    ROUND(28, 60, 10, 28, 0, 0, 0, 10, 3), // clock frame side, low
    FILLET(38, 21, 8, FRAME_TOP_LEFT, 2), // clock frame curve
    FILLET(38, 74, 8, FRAME_BOTTOM_LEFT, 3), // clock frame curve
    RECT(38, 82, 8, 6, 3), // clock frame foot
    RECT(49, 82, 28, 6, 2), // clock frame foot
    RECT(80, 82, 18, 6, 3), // clock frame foot
    RECT(101, 82, 3, 6, 2), // clock frame foot
    RECT(107, 82, 3, 6, 3), // clock frame foot
    RECT(113, 82, 22, 6, 3), // clock frame foot
    RECT(0, 30, 24, 2, 0), // cell seam
    RECT(0, 40, 24, 2, 0), // cell seam
    RECT(0, 50, 24, 2, 0), // cell seam
    RECT(0, 60, 24, 2, 0), // cell seam
    RECT(0, 70, 24, 2, 0), // cell seam
    RECT(0, 80, 24, 2, 0), // cell seam
    RECT(0, 90, 24, 2, 0), // cell seam
    RECT(0, 100, 24, 2, 0), // cell seam
    RECT(0, 110, 24, 2, 0), // cell seam
    RECT(0, 120, 24, 2, 0), // cell seam
    RECT(0, 130, 24, 2, 0), // cell seam
    RECT(0, 140, 24, 2, 0), // cell seam
    RECT(0, 150, 24, 2, 0), // cell seam
    RECT(0, 160, 24, 2, 0), // cell seam
    RECT(176, 30, 24, 2, 0), // cell seam
    RECT(176, 40, 24, 2, 0), // cell seam
    RECT(176, 50, 24, 2, 0), // cell seam
    RECT(176, 60, 24, 2, 0), // cell seam
    RECT(176, 70, 24, 2, 0), // cell seam
    RECT(176, 80, 24, 2, 0), // cell seam
    RECT(176, 90, 24, 2, 0), // cell seam
    RECT(176, 100, 24, 2, 0), // cell seam
    RECT(176, 110, 24, 2, 0), // cell seam
    RECT(176, 120, 24, 2, 0), // cell seam
    RECT(176, 130, 24, 2, 0), // cell seam
    RECT(176, 140, 24, 2, 0), // cell seam
    RECT(176, 150, 24, 2, 0), // cell seam
    RECT(176, 160, 24, 2, 0), // cell seam
    RECT(0, 178, 24, 2, 0), // reading seam
    RECT(176, 178, 24, 2, 0), // reading seam
    RECT(0, 180, 24, 16, 4), // state block
    RECT(176, 180, 24, 16, 4), // state block
    RECT(0, 196, 24, 2, 0), // state seam
    RECT(176, 196, 24, 2, 0), // state seam
};

static const FrameArt s_transporter_lower_decks = {s_transporter_lower_decks_shapes, NULL, ARRAY_LENGTH(s_transporter_lower_decks_shapes)};

static const uint8_t s_transporter_lower_decks_lower_decks[] = {
    GColorBlackARGB8,
    GColorOrangeARGB8, // left rail
    GColorOrangeARGB8, // top strip accent
    GColorMelonARGB8, // foot strip accent
    GColorChromeYellowARGB8, // clock frame nub
};

static const uint8_t s_transporter_lower_decks_lower_decks_padd[] = {
    GColorBlackARGB8,
    GColorPictonBlueARGB8, // left rail
    GColorCelesteARGB8, // top strip accent
    GColorCadetBlueARGB8, // foot strip accent
    GColorBabyBlueEyesARGB8, // clock frame nub
};

const FrameLook frame_starfleet_transporter_looks[FRAME_THEMES] = {
    {&s_transporter_standard, s_transporter_standard_classic},
    {&s_transporter_lower_decks, s_transporter_lower_decks_lower_decks},
    {&s_transporter_lower_decks, s_transporter_lower_decks_lower_decks_padd},
    {&s_transporter_standard, s_transporter_standard_nemesis_blue},
    {&s_transporter_standard, s_transporter_standard_mono},
    {&s_transporter_standard, s_transporter_standard_lower_decks_mono},
    {&s_transporter_standard, s_transporter_standard_lower_decks_padd_mono},
    {&s_transporter_standard, s_transporter_standard_voyager},
    {&s_transporter_standard, s_transporter_standard_voyager_mono},
    {&s_transporter_standard, s_transporter_standard_deep_space_nine},
    {&s_transporter_standard, s_transporter_standard_defiant},
    {&s_transporter_standard, s_transporter_standard_borg_replica},
    {&s_transporter_standard, s_transporter_standard_klingon_replica},
    {&s_transporter_standard, s_transporter_standard_cardassian_replica},
    {&s_transporter_standard, s_transporter_standard_romulan_replica},
};
