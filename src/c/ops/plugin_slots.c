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

/** @brief The most fields any of a watch number's shapes shows, and whether any of them draws an icon. */
static int room_of(uint8_t shapes, uint8_t style, int fields, bool *icon)
{
    int most = 0;
    *icon = false;

    for (uint8_t shape = 0; shape < PLUGIN_IDS_SHAPES; shape++)
    {
        if (!(shapes & (1u << shape)))
        {
            continue;
        }

        // any id of the shape gives its room, so the first of its run stands for them all
        int room = plugin_id_room((uint8_t)(PLUGIN_IDS_FIRST + shape * PLUGIN_IDS_NUMBERS));
        int shown = fields < room ? fields : room;

        most = room > most ? room : most;
        *icon |= !(style == READINGS_STYLE_ROWS && shown > 1 && room == 3);
    }

    return most;
}

PluginSlots plugin_slots(const uint8_t shapes[PLUGIN_IDS_NUMBERS], const ReadingsPanels *panels)
{
    PluginSlots slots = {0};
    uint16_t icons = 0;

    for (int number = 0; number < PLUGIN_IDS_NUMBERS; number++)
    {
        const ReadingsPanelPlace *panel = &panels->panel[number];

        if (!shapes[number] || !panel->fields)
        {
            continue;
        }

        int fields = panel->complication ? 1 : panel->fields;
        bool icon = false;
        int room = room_of(shapes[number], panel->style, fields, &icon);
        int shown = fields < room ? fields : room;

        // the record says where its fields start, and a shape too small for all of them leaves the rest out
        uint16_t shows = (uint16_t)(((1u << shown) - 1u) << panel->first_slot);

        slots.mask |= readings_panel_mask(panel) & shows;

        if (icon)
        {
            icons |= (uint16_t)(1u << panel->first_slot);
        }
    }

    slots.iconless = (uint16_t)(slots.mask & ~icons);
    return slots;
}
