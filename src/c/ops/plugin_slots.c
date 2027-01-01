/**
 * @file plugin_slots.c
 * @brief Which reading slots the placed Plugin panels show, for the readings store's mask.
 *
 * @ingroup watchface-lcars
 */
#include "ops/plugin_slots.h"

// READINGS_PANELS holds one record for each watch number, so the numbers and the records line up one for one
_Static_assert(PLUGIN_IDS_NUMBERS == READINGS_PANELS_MAX, "one Plugin panel watch number for each READINGS_PANELS record");

void plugin_slots_place(const uint8_t *ids, int count, uint8_t shapes[PLUGIN_IDS_NUMBERS])
{
    for (int cell = 0; cell < count; cell++)
    {
        if (plugin_id_is(ids[cell]))
        {
            shapes[plugin_id_number(ids[cell])] |= (uint8_t)(1u << plugin_id_shape(ids[cell]));
        }
    }
}

ReadingsPanelSlots plugin_slots(const uint8_t shapes[PLUGIN_IDS_NUMBERS], const ReadingsPanels *panels)
{
    ReadingsPanelSlots slots = {0};

    for (int number = 0; number < PLUGIN_IDS_NUMBERS; number++)
    {
        const ReadingsPanelPlace *panel = &panels->panel[number];

        for (uint8_t shape = 0; shape < PLUGIN_IDS_SHAPES; shape++)
        {
            if (!(shapes[number] & (1u << shape)))
            {
                continue;
            }

            // any id of the shape gives its room, so the first of its run stands for them all
            int room = plugin_id_room((uint8_t)(PLUGIN_IDS_FIRST + shape * PLUGIN_IDS_NUMBERS));
            int shown = readings_panel_shown(panel, room);

            readings_panel_slots_add(&slots, panel, room, !(panel->style == READINGS_STYLE_ROWS && shown > 1 && room == 3));
        }
    }

    return slots;
}
