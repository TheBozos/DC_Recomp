// The game's own string routines, for other decompiled routines to call as the originals do.
#pragma once

#include "dc/decomp/guest.h"

#include <cstdint>

namespace dc::game
{
    // StrCmp(a0, a1) as the original runs it at a call (from 0) or on from one of its loop heads: reads a0 and a1,
    // leaves every register it leaves, stops at its loops' checkpoints. The result in v0.
    void strCmp(const decomp::Call &call, uint32_t from = 0);
}
