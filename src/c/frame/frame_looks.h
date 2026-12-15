/**
 * @file frame_looks.h
 * @brief Every frame the watch draws, by layout and theme, and where each sits in the packed tables.
 */
#pragma once

#include "frame_raster.h"

/// a length in pixels in a shape's 1/16ths, rounded to the nearest either side of zero
#define FRAME_SUBPX(v) ((int16_t)((v) < 0 ? (v) * FRAME_SUB - 0.5 : (v) * FRAME_SUB + 0.5))

/// the themes each layout has a look for, in theme setting order
#define FRAME_THEMES 15

/** @brief A frame's shapes and the colours one theme paints them in. */
typedef struct
{
    const FrameArt *art;
    const uint8_t *colours; ///< by the index each shape names, as GColor8 argb values
} FrameLook;

/** @brief The Starfleet layouts with a frame of their own. A mirrored one flips its layout's frame. */
typedef enum
{
    STARFLEET_STARDATE,
    STARFLEET_TACTICAL,
    STARFLEET_ENGINEERING,
    STARFLEET_TRANSPORTER,
    STARFLEET_LAYOUT_COUNT,
} StarfleetLayout;

/**
 * @brief The Klingon layouts. A mirrored one has a frame of its own, since its hexagon and foot stay
 * where they are while the rest flips.
 */
typedef enum
{
    KLINGON_TRANSPORTER,
    KLINGON_ENGINEERING,
    KLINGON_ENGINEERING_MIRRORED,
    KLINGON_STARDATE,
    KLINGON_STARDATE_MIRRORED,
    KLINGON_TACTICAL,
    KLINGON_TACTICAL_MIRRORED,
    KLINGON_LAYOUT_COUNT,
} KlingonLayout;

/** @brief The Romulan layouts, laid out like the Klingon ones. */
typedef enum
{
    ROMULAN_TRANSPORTER,
    ROMULAN_ENGINEERING,
    ROMULAN_ENGINEERING_MIRRORED,
    ROMULAN_STARDATE,
    ROMULAN_STARDATE_MIRRORED,
    ROMULAN_TACTICAL,
    ROMULAN_TACTICAL_MIRRORED,
    ROMULAN_LAYOUT_COUNT,
} RomulanLayout;

/** @brief The Orbit layouts, one a culture, which only a round watch has. */
typedef enum
{
    ORBIT_STARFLEET,
    ORBIT_KLINGON,
    ORBIT_ROMULAN,
    ORBIT_LAYOUT_COUNT,
} OrbitLayout;

/// where each family's looks start in the packed tables, each layout's themes in a row in theme order
#define FRAME_LOOKS_STARFLEET 0
#define FRAME_LOOKS_KLINGON (FRAME_LOOKS_STARFLEET + STARFLEET_LAYOUT_COUNT * FRAME_THEMES)
#define FRAME_LOOKS_ROMULAN (FRAME_LOOKS_KLINGON + KLINGON_LAYOUT_COUNT * FRAME_THEMES)

#define FRAME_LOOKS_ORBIT (FRAME_LOOKS_ROMULAN + ROMULAN_LAYOUT_COUNT * FRAME_THEMES)

/// how many looks the packed tables hold. the round ones have Orbit's after the rest
#if defined(PBL_ROUND) || defined(FRAME_ROUND)
#define FRAME_LOOK_COUNT (FRAME_LOOKS_ORBIT + ORBIT_LAYOUT_COUNT * FRAME_THEMES)
#else
#define FRAME_LOOK_COUNT FRAME_LOOKS_ORBIT
#endif

// the tables themselves, which src/frames holds and only the host tools compile. each layout keeps its
// looks in a file of its own, so each of these points at a list per layout

/// each Starfleet layout's look in each theme
extern const FrameLook *const frame_starfleet_looks[STARFLEET_LAYOUT_COUNT];

/// each Klingon layout's look in each theme
extern const FrameLook *const frame_klingon_looks[KLINGON_LAYOUT_COUNT];

/// each Romulan layout's look in each theme
extern const FrameLook *const frame_romulan_looks[ROMULAN_LAYOUT_COUNT];

/// each Orbit layout's look in each theme, only in the round tables
extern const FrameLook *const frame_orbit_looks[ORBIT_LAYOUT_COUNT];
