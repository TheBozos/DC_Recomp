// Which of the game's calls a hook is in. The original's code tells by its return address; a decompiled routine in its
// native form has none, so it says it at the calls the hooks ask about (decomp/include/dc/decomp/game.h, Function::from).
#pragma once

#include "bozo/recomp.h"

#include <cstdint>

namespace dc
{
    struct Caller
    {
        uint32_t at = 0;            // the call's return address in the original (else the calling routine's address)
        uint32_t told[2] = {0, 0};  // what the caller has at hand that the hook uses (a native one: its call says it)
        bool native = false;        // the caller has no guest registers or frame to read
    };
    // Set with the decompiled routines (decomp/core/install.cpp); without them every caller is the original's.
    inline Caller (*g_callerOf)(const R5900Context *ctx, int up) = nullptr;
    // `up`: 1 for the routine that called the one that calls.
    inline Caller callerOf(const R5900Context *ctx, int up = 0)
    {
        return g_callerOf ? g_callerOf(ctx, up) : Caller{ctx->r[31].uw[0]};
    }
    inline uint32_t callerAt(const R5900Context *ctx) { return callerOf(ctx).at; }
}
