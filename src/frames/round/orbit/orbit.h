/**
 * @file orbit.h
 * @brief Each Orbit layout's looks, one file per culture, which orbit.c gathers into frame_orbit_looks.
 *
 * Orbit is only on a round watch. Only the computer compiles the tables.
 */
#pragma once

#include "frame_shapes.h"

/// black, then the colours each of the two names
#define ORBIT_STARFLEET_COLOUR_COUNT 7
#define ORBIT_ROMULAN_COLOUR_COUNT 3

/** @brief Each theme's colours for Orbit, in theme setting order. */
extern const uint8_t orbit_starfleet_colours[FRAME_THEMES][ORBIT_STARFLEET_COLOUR_COUNT];

/** @brief The same for Romulan Orbit. */
extern const uint8_t orbit_romulan_colours[FRAME_THEMES][ORBIT_ROMULAN_COLOUR_COUNT];

/// the look in every theme, from the one set of shapes they all share
#define ORBIT_STARFLEET_LOOKS(art)                                                                                \
    {{&(art), orbit_starfleet_colours[0]},  {&(art), orbit_starfleet_colours[1]},  {&(art), orbit_starfleet_colours[2]}, \
     {&(art), orbit_starfleet_colours[3]},  {&(art), orbit_starfleet_colours[4]},  {&(art), orbit_starfleet_colours[5]}, \
     {&(art), orbit_starfleet_colours[6]},  {&(art), orbit_starfleet_colours[7]},  {&(art), orbit_starfleet_colours[8]}, \
     {&(art), orbit_starfleet_colours[9]},  {&(art), orbit_starfleet_colours[10]}, {&(art), orbit_starfleet_colours[11]}, \
     {&(art), orbit_starfleet_colours[12]}, {&(art), orbit_starfleet_colours[13]}, {&(art), orbit_starfleet_colours[14]}}

/// the same for Romulan Orbit
#define ORBIT_ROMULAN_LOOKS(art)                                                                                \
    {{&(art), orbit_romulan_colours[0]},  {&(art), orbit_romulan_colours[1]},  {&(art), orbit_romulan_colours[2]}, \
     {&(art), orbit_romulan_colours[3]},  {&(art), orbit_romulan_colours[4]},  {&(art), orbit_romulan_colours[5]}, \
     {&(art), orbit_romulan_colours[6]},  {&(art), orbit_romulan_colours[7]},  {&(art), orbit_romulan_colours[8]}, \
     {&(art), orbit_romulan_colours[9]},  {&(art), orbit_romulan_colours[10]}, {&(art), orbit_romulan_colours[11]}, \
     {&(art), orbit_romulan_colours[12]}, {&(art), orbit_romulan_colours[13]}, {&(art), orbit_romulan_colours[14]}}

/** @brief Orbit's look for each theme. */
extern const FrameLook frame_orbit_starfleet_looks[FRAME_THEMES];

/** @brief Klingon Orbit's look for each theme. */
extern const FrameLook frame_orbit_klingon_looks[FRAME_THEMES];

/** @brief Romulan Orbit's look for each theme. */
extern const FrameLook frame_orbit_romulan_looks[FRAME_THEMES];
