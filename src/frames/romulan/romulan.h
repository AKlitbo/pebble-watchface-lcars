/**
 * @file romulan.h
 * @brief Each Romulan layout's looks, one file per layout with its mirrored frame beside it, which
 * romulan.c gathers into frame_romulan_looks.
 *
 * Only the computer compiles the tables.
 */
#pragma once

#include "frame_shapes.h"

/** @brief Romulan Transporter's look for each theme. */
extern const FrameLook frame_romulan_transporter_looks[FRAME_THEMES];

/** @brief Romulan Engineering's look for each theme. */
extern const FrameLook frame_romulan_engineering_looks[FRAME_THEMES];

/** @brief Romulan Engineering Mirrored's look for each theme. */
extern const FrameLook frame_romulan_engineering_mirrored_looks[FRAME_THEMES];

/** @brief Romulan Stardate's look for each theme. */
extern const FrameLook frame_romulan_stardate_looks[FRAME_THEMES];

/** @brief Romulan Stardate Mirrored's look for each theme. */
extern const FrameLook frame_romulan_stardate_mirrored_looks[FRAME_THEMES];

/** @brief Romulan Tactical's look for each theme. */
extern const FrameLook frame_romulan_tactical_looks[FRAME_THEMES];

/** @brief Romulan Tactical Mirrored's look for each theme. */
extern const FrameLook frame_romulan_tactical_mirrored_looks[FRAME_THEMES];
