/**
 * @file klingon.h
 * @brief Each Klingon layout's looks, one file per layout with its mirrored frame beside it, which
 * klingon.c gathers into frame_klingon_looks.
 *
 * Only the computer compiles the tables.
 */
#pragma once

#include "frame_shapes.h"

/** @brief Klingon Transporter's look for each theme. */
extern const FrameLook frame_klingon_transporter_looks[FRAME_THEMES];

/** @brief Klingon Engineering's look for each theme. */
extern const FrameLook frame_klingon_engineering_looks[FRAME_THEMES];

/** @brief Klingon Engineering Mirrored's look for each theme. */
extern const FrameLook frame_klingon_engineering_mirrored_looks[FRAME_THEMES];

/** @brief Klingon Stardate's look for each theme. */
extern const FrameLook frame_klingon_stardate_looks[FRAME_THEMES];

/** @brief Klingon Stardate Mirrored's look for each theme. */
extern const FrameLook frame_klingon_stardate_mirrored_looks[FRAME_THEMES];

/** @brief Klingon Tactical's look for each theme. */
extern const FrameLook frame_klingon_tactical_looks[FRAME_THEMES];

/** @brief Klingon Tactical Mirrored's look for each theme. */
extern const FrameLook frame_klingon_tactical_mirrored_looks[FRAME_THEMES];
