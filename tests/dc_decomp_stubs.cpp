// The decomp's native state (dc/decomp/guest.h, world.h) as the renderer's tests see it: they link runtime/dc_native.cpp
// without the decompiled routines, so no block has left guest RAM and every address is its own home.
#include "dc/decomp/guest.h"
#include "dc/decomp/world.h"

namespace dc::decomp
{
    NativeBlock g_blocks[kBlocks];
    uint32_t g_blocksLo = 0, g_blocksSpan = 0; // no address is in a block
    uint8_t g_blockPage[kBlockPages];

    uint8_t *home(uint8_t *ram, uint32_t address) { return ram + address; }
}
