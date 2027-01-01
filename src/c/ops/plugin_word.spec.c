/**
 * @file plugin_word.spec.c
 * @brief Host tests for the word on a Plugin panel's bar.
 *
 * The bar is the only place a panel says why it has no reading, so a reason lost to the reading's name leaves
 * the wearer with a dash and no way to tell a missing plugin from one still waiting on a permission. Worth
 * pinning are the reasons, the complication that names its reading rather than a place, and the plugin panel
 * with no name of its own.
 *
 * Run from the repo root with `make spec`, which the Makefile there builds against the framework's Unity.
 */
#include "unity.h"

#include "ops/plugin_word.h"
#include "wire/wire_caps.g.h"

void setUp(void) {}

void tearDown(void) {}

/** @brief A plugin the phone no longer has says so on its bar, rather than naming a reading that will never come. */
void test_word_says_no_source_for_a_missing_plugin(void)
{
    const char *result = plugin_word(READINGS_KIND_NO_PLUGIN, false, "BATTERY LEVEL", "LIVING ROOM");

    TEST_ASSERT_EQUAL_STRING("NO SOURCE", result);
}

/** @brief A pick waiting on a permission asks for it on its bar, so the wearer knows to open the Pebble app. */
void test_word_asks_for_access_while_a_pick_waits(void)
{
    const char *result = plugin_word(READINGS_KIND_WAITING, false, "BATTERY LEVEL", "LIVING ROOM");

    TEST_ASSERT_EQUAL_STRING("NEEDS ACCESS", result);
}

/** @brief A complication with nothing picked in the Pebble app reads as unavailable, since only that app can fix it. */
void test_word_calls_an_empty_complication_unavailable(void)
{
    const char *result = plugin_word(READINGS_KIND_EMPTY, true, "TEMPERATURE", "");

    TEST_ASSERT_EQUAL_STRING("NOT AVAILABLE", result);
}

/** @brief A plugin field with nothing in it yet keeps its name over its dash, since a reading is on its way. */
void test_word_names_an_empty_plugin_field(void)
{
    const char *result = plugin_word(READINGS_KIND_EMPTY, false, "BATTERY LEVEL", "LIVING ROOM");

    TEST_ASSERT_EQUAL_STRING("LIVING ROOM", result);
}

/** @brief A complication's instance is often a place, so its bar names the reading even when the phone wrote one. */
void test_word_names_a_complications_reading(void)
{
    const char *result = plugin_word(READINGS_KIND_NUMBER, true, "TEMPERATURE", "PHOENIX");

    TEST_ASSERT_EQUAL_STRING("TEMPERATURE", result);
}

/** @brief A plugin reading with no instance name falls back to the reading, so the bar is never left blank. */
void test_word_falls_back_to_the_reading_with_no_name(void)
{
    const char *result = plugin_word(READINGS_KIND_TEXT, false, "NOW PLAYING", "");

    TEST_ASSERT_EQUAL_STRING("NOW PLAYING", result);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_word_says_no_source_for_a_missing_plugin);
    RUN_TEST(test_word_asks_for_access_while_a_pick_waits);
    RUN_TEST(test_word_calls_an_empty_complication_unavailable);
    RUN_TEST(test_word_names_an_empty_plugin_field);
    RUN_TEST(test_word_names_a_complications_reading);
    RUN_TEST(test_word_falls_back_to_the_reading_with_no_name);
    return UNITY_END();
}
