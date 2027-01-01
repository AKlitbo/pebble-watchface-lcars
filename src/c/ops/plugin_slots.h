/**
 * @file plugin_slots.h
 * @brief Which reading slots the placed Plugin panels show, worked out from every look the watch can wear,
 * for the readings store's mask.
 *
 * The phone subscribes to the picks in the mask and no others, so a slot left out reads as a dash, and
 * one put in for nothing wakes the watch and can ask the wearer for a permission. The settings page keeps
 * every placed field inside 16 slots across all the setups and the family lists, and this only reads what
 * it handed out. A field the shape has no room for is left out, and so is the icon of a panel that draws
 * none. This is plain C, so plugin_slots.spec.c pins it on the computer.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include <stdint.h>

#include "ops/plugin_ids.h"
#include "wire/readings_panels.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

/**
 * @brief Marks the shapes a look places each Plugin panel at, so a table filled from every look holds every
 * shape each watch number is shown at anywhere.
 *
 * @param ids What each cell of a look shows, with the cells a bigger panel covers already left out.
 * @param count How many cells there are.
 * @param[in,out] shapes One entry for each watch number, a bit for each OpsShape it is placed at, 0 for one
 *   no look places.
 */
void plugin_slots_place(const uint8_t *ids, int count, uint8_t shapes[PLUGIN_IDS_NUMBERS]);

/**
 * @brief The slots the placed Plugin panels show, and the ones among them that draw an icon somewhere.
 *
 * Each shape a panel is placed at goes in through readings_panel_slots_add, so a panel shows its fields up to
 * the most room any of its shapes has, and a panel following a complication shows one. A tall or full panel
 * in the Rows style draws no icon, since each of its rows is a name and a value.
 *
 * @param shapes The shapes each watch number is placed at on any look, as plugin_slots_place fills it.
 * @param panels The READINGS_PANELS records, unpacked.
 * @return The slots. readings_panel_slots_iconless gives the ones that keep no icon.
 */
ReadingsPanelSlots plugin_slots(const uint8_t shapes[PLUGIN_IDS_NUMBERS], const ReadingsPanels *panels);

/** @} */
