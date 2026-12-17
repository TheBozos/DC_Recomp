// The game's own string routines, for other decompiled routines to call as the originals do.
#pragma once

#include "dc/decomp/guest.h"

namespace dc::game
{
    // StrCmp(a0, a1) as the original runs it at a call: reads a0 and a1, leaves every register it leaves, charges its
    // loops. The result in v0.
    void strCmp(const decomp::Call &call);
}
