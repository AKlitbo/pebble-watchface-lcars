/**
 * @file plugin_ids.h
 * @brief The ids a placed Plugin panel is saved under, and the watch number and shape each one stands for.
 *
 * A setup code and the panel lists hold only ids, and a cell's shape comes from its id, so a Plugin panel
 * takes one id for each shape it can be placed at. The ids run from PLUGIN_IDS_FIRST in four runs of
 * sixteen, single, tall, wide, and full, the order of OpsShape. Inside a run the place is the watch
 * number, which picks the panel's record in READINGS_PANELS. So 108 is a single panel on watch number 0,
 * 124 a tall one on the same number, and 171 a full one on number 15.
 *
 * The settings page writes the same ids from src/settings-app/models/geometry.ts. Both sides save them, so the
 * numbers never move. This is plain C, so plugin_ids.spec.c pins the ids on the computer.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <stdbool.h>
#include <stdint.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

#define PLUGIN_IDS_FIRST 108  ///< The first Plugin panel id, a single panel on watch number 0
#define PLUGIN_IDS_NUMBERS 16 ///< The watch numbers, one for each READINGS_PANELS record
#define PLUGIN_IDS_SHAPES 4   ///< The shapes, single, tall, wide, and full
#define PLUGIN_IDS_COUNT (PLUGIN_IDS_NUMBERS * PLUGIN_IDS_SHAPES) ///< How many ids the Plugin panels take

/**
 * @brief Whether an id is a Plugin panel's.
 *
 * @param id The saved id.
 * @return True for 108 to 171.
 */
static inline bool plugin_id_is(uint8_t id)
{
    return id >= PLUGIN_IDS_FIRST && id < PLUGIN_IDS_FIRST + PLUGIN_IDS_COUNT;
}

/**
 * @brief The watch number a Plugin panel id stands for.
 *
 * @param id A Plugin panel id, one plugin_id_is says yes to.
 * @return Its watch number, 0 to 15.
 */
static inline uint8_t plugin_id_number(uint8_t id)
{
    return (uint8_t)((id - PLUGIN_IDS_FIRST) % PLUGIN_IDS_NUMBERS);
}

/**
 * @brief The shape a Plugin panel id is placed at.
 *
 * @param id A Plugin panel id, one plugin_id_is says yes to.
 * @return Its shape as an OpsShape value: 0 single, 1 tall, 2 wide, 3 full.
 */
static inline uint8_t plugin_id_shape(uint8_t id)
{
    return (uint8_t)((id - PLUGIN_IDS_FIRST) / PLUGIN_IDS_NUMBERS);
}

/**
 * @brief How many fields a Plugin panel shows at the shape its id places it at. A single holds one, a wide
 * one two, and a tall or full one three, the counts the settings page sizes them by.
 *
 * @param id A Plugin panel id, one plugin_id_is says yes to.
 * @return 1 to 3.
 */
static inline uint8_t plugin_id_room(uint8_t id)
{
    static const uint8_t room[PLUGIN_IDS_SHAPES] = {1, 3, 2, 3};

    return room[plugin_id_shape(id)];
}

/** @} */
