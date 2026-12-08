/**
 * @file starfleet.h
 * @brief Each Starfleet layout's looks, one file per layout, which starfleet.c gathers into
 * frame_starfleet_looks.
 *
 * Only the computer compiles the tables.
 */
#pragma once

#include "frame_shapes.h"

/** @brief Stardate's look for each theme. */
extern const FrameLook frame_starfleet_stardate_looks[FRAME_THEMES];

/** @brief Tactical's look for each theme. */
extern const FrameLook frame_starfleet_tactical_looks[FRAME_THEMES];

/** @brief Engineering's look for each theme. */
extern const FrameLook frame_starfleet_engineering_looks[FRAME_THEMES];

/** @brief Transporter's look for each theme. */
extern const FrameLook frame_starfleet_transporter_looks[FRAME_THEMES];
