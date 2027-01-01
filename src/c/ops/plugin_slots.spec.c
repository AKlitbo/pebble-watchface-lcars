/**
 * @file plugin_slots.spec.c
 * @brief Host tests for the reading slots the placed Plugin panels show, which become the readings store's mask.
 *
 * The phone subscribes to the slots in the mask and no others. A slot left out shows a dash forever, and a
 * slot put in for a field nothing draws wakes the watch and can ask the wearer for a permission no panel on
 * show needs. Worth pinning are the fields a shape has room for, a number placed on two looks, a panel on
 * no look, two panels sharing a complication's one reading, and which panels keep no icon.
 *
 * Records are written the way the settings page packs READINGS_PANELS, nine characters a watch number:
 * what it shows, its first slot in hex, its style, its header, and five colours, `.` for the theme's.
 *
 * Run from the repo root with `make spec`, which the Makefile there builds against the framework's Unity.
 */
#include "unity.h"

#include "ops/plugin_slots.h"

#include <string.h>

/// a free watch number's record, which reads as no panel
#define FREE "-........"

static char s_text[READINGS_PANELS_LEN];
static uint8_t s_shapes[PLUGIN_IDS_NUMBERS];

void setUp(void)
{
    for (int number = 0; number < PLUGIN_IDS_NUMBERS; number++)
    {
        memcpy(s_text + number * READINGS_PANEL_RECORD, FREE, READINGS_PANEL_RECORD);
    }

    s_text[READINGS_PANELS_LEN - 1] = '\0';
    memset(s_shapes, 0, sizeof(s_shapes));
}

void tearDown(void) {}

/** @brief Puts one record on a watch number. */
static void set_record(int number, const char *record)
{
    memcpy(s_text + number * READINGS_PANEL_RECORD, record, READINGS_PANEL_RECORD);
}

/** @brief Places some ids on a look, the way each look's cells reach plugin_slots_place. */
static void place(const uint8_t *ids, int count)
{
    plugin_slots_place(ids, count, s_shapes);
}

/** @brief Unpacks the records and works out the slots. */
static ReadingsPanelSlots slots_now(void)
{
    ReadingsPanels panels;
    readings_panels_read(s_text, &panels);
    return plugin_slots(s_shapes, &panels);
}

/** @brief A tall panel of three fields from slot 4 shows slots 4 to 6, with an icon on its first field alone. */
void test_tall_panel_shows_its_three_fields(void)
{
    set_record(0, "34BN.....");
    const uint8_t ids[] = {124, 20};
    place(ids, 2);

    ReadingsPanelSlots result = slots_now();

    TEST_ASSERT_EQUAL_HEX16(0x0070, result.mask);
    TEST_ASSERT_EQUAL_HEX16(0x0060, readings_panel_slots_iconless(&result));
}

/** @brief A three field panel placed as a single shows its first field only, so the other two never ask the phone. */
void test_single_shows_only_its_first_field(void)
{
    set_record(3, "32BF.....");
    const uint8_t ids[] = {111};
    place(ids, 1);

    ReadingsPanelSlots result = slots_now();

    TEST_ASSERT_EQUAL_HEX16(0x0004, result.mask);
    TEST_ASSERT_EQUAL_HEX16(0x0000, readings_panel_slots_iconless(&result));
}

/**
 * @brief A watch number the day look shows wide and the Night setup shows tall keeps the tall one's three
 * fields, so its third reading is ready when night comes.
 */
void test_number_on_two_looks_keeps_the_most_fields(void)
{
    set_record(2, "30BN.....");
    const uint8_t day[] = {142};
    const uint8_t night[] = {126};
    place(day, 1);
    place(night, 1);

    ReadingsPanelSlots result = slots_now();

    TEST_ASSERT_EQUAL_HEX16(0x0007, result.mask);
}

/** @brief A panel the library holds but no look places asks for nothing, even with its record on the watch. */
void test_unplaced_panel_shows_nothing(void)
{
    set_record(5, "2aBN.....");
    const uint8_t ids[] = {23, 0, 1};
    place(ids, 3);

    ReadingsPanelSlots result = slots_now();

    TEST_ASSERT_EQUAL_HEX16(0x0000, result.mask);
}

/** @brief A placed id whose number holds a free record reads nothing, so a damaged setting draws dashes rather than another panel's slots. */
void test_free_number_shows_nothing(void)
{
    const uint8_t ids[] = {108, 171};
    place(ids, 2);

    ReadingsPanelSlots result = slots_now();

    TEST_ASSERT_EQUAL_HEX16(0x0000, result.mask);
}

/** @brief Two panels following one complication share its one slot, so they cost the budget one reading between them. */
void test_panels_on_one_complication_share_a_slot(void)
{
    set_record(0, "a9BN.....");
    set_record(1, "a9bF.....");
    const uint8_t ids[] = {108, 141};
    place(ids, 2);

    ReadingsPanelSlots result = slots_now();

    TEST_ASSERT_EQUAL_HEX16(0x0200, result.mask);
}

/** @brief A tall or full panel in the Rows style draws a name and a value on each row and no icon, so the store keeps none. */
void test_rows_style_big_panel_keeps_no_icon(void)
{
    set_record(7, "3dRN.....");
    const uint8_t ids[] = {163};
    place(ids, 1);

    ReadingsPanelSlots result = slots_now();

    TEST_ASSERT_EQUAL_HEX16(0xE000, result.mask);
    TEST_ASSERT_EQUAL_HEX16(0xE000, readings_panel_slots_iconless(&result));
}

/** @brief A wide panel in the Rows style keeps its icon beside its first field. */
void test_rows_style_wide_panel_keeps_its_icon(void)
{
    set_record(4, "2eRN.....");
    const uint8_t ids[] = {144};
    place(ids, 1);

    ReadingsPanelSlots result = slots_now();

    TEST_ASSERT_EQUAL_HEX16(0xC000, result.mask);
    TEST_ASSERT_EQUAL_HEX16(0x8000, readings_panel_slots_iconless(&result));
}

/**
 * @brief A number the day look shows as a single and the Night setup shows tall in the Rows style keeps its
 * icon, since the single draws one beside its value.
 */
void test_icon_kept_while_any_shape_draws_one(void)
{
    set_record(6, "30RN.....");
    const uint8_t day[] = {114};
    const uint8_t night[] = {130};
    place(day, 1);
    place(night, 1);

    ReadingsPanelSlots result = slots_now();

    TEST_ASSERT_EQUAL_HEX16(0x0007, result.mask);
    TEST_ASSERT_EQUAL_HEX16(0x0006, readings_panel_slots_iconless(&result));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_tall_panel_shows_its_three_fields);
    RUN_TEST(test_single_shows_only_its_first_field);
    RUN_TEST(test_number_on_two_looks_keeps_the_most_fields);
    RUN_TEST(test_unplaced_panel_shows_nothing);
    RUN_TEST(test_free_number_shows_nothing);
    RUN_TEST(test_panels_on_one_complication_share_a_slot);
    RUN_TEST(test_rows_style_big_panel_keeps_no_icon);
    RUN_TEST(test_rows_style_wide_panel_keeps_its_icon);
    RUN_TEST(test_icon_kept_while_any_shape_draws_one);
    return UNITY_END();
}
