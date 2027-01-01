/**
 * @file block_dim.c
 * @brief Which pixels a dark lamp dims, read off the frame.
 *
 * @ingroup watchface-lcars
 */
#include "frame/block_dim.h"

bool block_dim_takes(uint8_t screen, BlockAround frame, uint8_t lit)
{
    if (screen != frame.here)
    {
        return false;
    }

    if (frame.here == lit)
    {
        return true;
    }

    bool beside = frame.left == lit || frame.right == lit || frame.over == lit || frame.under == lit;

    return beside && frame.here != BLOCK_DIM_BLACK;
}
