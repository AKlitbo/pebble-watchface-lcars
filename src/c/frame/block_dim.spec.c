/**
 * @file block_dim.spec.c
 * @brief Host tests for which pixels a dark Klingon or Romulan lamp dims.
 *
 * A lamp that is off dims its block on the frame to the culture's dark colour, with the shaded edge round it.
 * The bug worth pinning is a panel's mark beside the block in the block's own colour, which mirrored Klingon
 * Tactical puts under the QUIET lamp in Classic Mono. Read off the screen it looked like the block and turned
 * grey with it. The rest pins the block and its edge still dimming, and anything drawn over them staying.
 *
 * Run from the repo root with `make spec`, which the Makefile there builds against the framework's Unity.
 */
#include "unity.h"

#include "frame/block_dim.h"

/// Classic Mono's light grey block and its dark grey edge shade, as GColor8 argb bytes
#define LIGHT_GREY 0xEA
#define DARK_GREY 0xD5

void setUp(void) {}

void tearDown(void) {}

/** @brief A pixel the frame draws as the block dims, which is the lamp going dark. */
void test_dims_the_block_itself(void)
{
    BlockAround frame = {.here = LIGHT_GREY, .left = LIGHT_GREY, .right = LIGHT_GREY, .over = LIGHT_GREY, .under = LIGHT_GREY};

    bool result = block_dim_takes(LIGHT_GREY, frame, LIGHT_GREY);

    TEST_ASSERT_TRUE(result);
}

/** @brief A shaded frame pixel touching the block dims with it, so the block's slanted edge does not stay lit. */
void test_dims_the_shaded_edge_beside_the_block(void)
{
    BlockAround frame = {.here = DARK_GREY, .left = LIGHT_GREY, .right = BLOCK_DIM_BLACK, .over = BLOCK_DIM_BLACK, .under = BLOCK_DIM_BLACK};

    bool result = block_dim_takes(DARK_GREY, frame, LIGHT_GREY);

    TEST_ASSERT_TRUE(result);
}

/**
 * @brief A panel's mark in the block's colour, where the frame is black beside the block, stays as it is.
 *
 * Mirrored Klingon Tactical's QUIET lamp sits a pixel from a panel, and in Classic Mono the panel's mark is
 * the block's light grey. Read off the screen it matched the block, so it went dark grey with the lamp.
 */
void test_leaves_a_mark_the_block_colour_where_the_frame_is_black(void)
{
    BlockAround frame = {.here = BLOCK_DIM_BLACK, .left = LIGHT_GREY, .right = BLOCK_DIM_BLACK, .over = BLOCK_DIM_BLACK, .under = BLOCK_DIM_BLACK};

    bool result = block_dim_takes(LIGHT_GREY, frame, LIGHT_GREY);

    TEST_ASSERT_FALSE(result);
}

/** @brief A pixel of the block that something is drawn over keeps what is drawn, rather than taking the dark colour. */
void test_leaves_what_is_drawn_over_the_block(void)
{
    BlockAround frame = {.here = LIGHT_GREY, .left = LIGHT_GREY, .right = LIGHT_GREY, .over = LIGHT_GREY, .under = LIGHT_GREY};

    bool result = block_dim_takes(0xFF, frame, LIGHT_GREY);

    TEST_ASSERT_FALSE(result);
}

/** @brief Black beside the block is the gap round it, not an edge, so it stays black. */
void test_leaves_black_beside_the_block(void)
{
    BlockAround frame = {.here = BLOCK_DIM_BLACK, .left = LIGHT_GREY, .right = BLOCK_DIM_BLACK, .over = BLOCK_DIM_BLACK, .under = BLOCK_DIM_BLACK};

    bool result = block_dim_takes(BLOCK_DIM_BLACK, frame, LIGHT_GREY);

    TEST_ASSERT_FALSE(result);
}

/** @brief A frame pixel of another colour with no block beside it belongs to the border round it, so it keeps its colour. */
void test_leaves_the_border_away_from_the_block(void)
{
    BlockAround frame = {.here = DARK_GREY, .left = DARK_GREY, .right = DARK_GREY, .over = BLOCK_DIM_BLACK, .under = BLOCK_DIM_BLACK};

    bool result = block_dim_takes(DARK_GREY, frame, LIGHT_GREY);

    TEST_ASSERT_FALSE(result);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_dims_the_block_itself);
    RUN_TEST(test_dims_the_shaded_edge_beside_the_block);
    RUN_TEST(test_leaves_a_mark_the_block_colour_where_the_frame_is_black);
    RUN_TEST(test_leaves_what_is_drawn_over_the_block);
    RUN_TEST(test_leaves_black_beside_the_block);
    RUN_TEST(test_leaves_the_border_away_from_the_block);
    return UNITY_END();
}
