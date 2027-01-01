/**
 * @file plugin_ids.spec.c
 * @brief Host tests for the ids a placed Plugin panel is saved under.
 *
 * The settings page saves these ids in the panel lists and the setup codes, and the watch reads the panel's
 * shape and watch number back out of them. An id read as the wrong shape covers the panels around it, and
 * one read as the wrong number shows another panel's readings. Worth pinning are the ends of each run and
 * the ids either side of the whole range, written as the literal numbers both sides save.
 *
 * Run from the repo root with `make spec`, which the Makefile there builds against the framework's Unity.
 */
#include "unity.h"

#include "ops/plugin_ids.h"

void setUp(void) {}

void tearDown(void) {}

/** @brief The first id is a single panel on the first watch number, as the page saves it. */
void test_first_id_is_a_single_on_number_0(void)
{
    uint8_t id = 108;

    uint8_t result = plugin_id_shape(id);

    TEST_ASSERT_EQUAL_UINT8(0, result);
    TEST_ASSERT_EQUAL_UINT8(0, plugin_id_number(id));
}

/** @brief The last single and the first tall are a run apart, so watch number 15 never spills into the tall run. */
void test_runs_change_shape_every_sixteen(void)
{
    uint8_t last_single = 123;
    uint8_t first_tall = 124;

    uint8_t result = plugin_id_shape(first_tall);

    TEST_ASSERT_EQUAL_UINT8(1, result);
    TEST_ASSERT_EQUAL_UINT8(0, plugin_id_number(first_tall));
    TEST_ASSERT_EQUAL_UINT8(0, plugin_id_shape(last_single));
    TEST_ASSERT_EQUAL_UINT8(15, plugin_id_number(last_single));
}

/** @brief A wide panel reads as a wide one on its own number, not a full one, which would cover a second row. */
void test_wide_id_keeps_its_number(void)
{
    uint8_t id = 145;

    uint8_t result = plugin_id_shape(id);

    TEST_ASSERT_EQUAL_UINT8(2, result);
    TEST_ASSERT_EQUAL_UINT8(5, plugin_id_number(id));
}

/** @brief The last id is a full panel on number 15, the last record READINGS_PANELS holds. */
void test_last_id_is_a_full_on_number_15(void)
{
    uint8_t id = 171;

    uint8_t result = plugin_id_shape(id);

    TEST_ASSERT_EQUAL_UINT8(3, result);
    TEST_ASSERT_EQUAL_UINT8(15, plugin_id_number(id));
}

/**
 * @brief The last readout before the run and the first id past it are not Plugin panels.
 *
 * HRV Tuning is 107, and a 2.1.1 watch saved it. Read as a Plugin panel it would turn into watch number 15
 * on the next update.
 */
void test_ids_either_side_are_not_plugin_panels(void)
{
    bool result = plugin_id_is(107);

    TEST_ASSERT_FALSE(result);
    TEST_ASSERT_FALSE(plugin_id_is(172));
    TEST_ASSERT_TRUE(plugin_id_is(108));
    TEST_ASSERT_TRUE(plugin_id_is(171));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_first_id_is_a_single_on_number_0);
    RUN_TEST(test_runs_change_shape_every_sixteen);
    RUN_TEST(test_wide_id_keeps_its_number);
    RUN_TEST(test_last_id_is_a_full_on_number_15);
    RUN_TEST(test_ids_either_side_are_not_plugin_panels);
    return UNITY_END();
}
