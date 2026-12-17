// The game's table sine (Sinf: 1024 steps a turn, the table at 0x002AA010), not libm's (dc-double-libm: those stay
// recompiled).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kTable = 0x2aa010;
        constexpr int16_t kStepsPerRadian = -0x796c; // gp: 1024 / 2pi
        constexpr uint32_t kFptosi = 0x1110b0;       // __fixsfsi: guest code
    }

    // float Sinf(float x): sin(|x|) from the table, negated for x < 0. The index is (int)(|x| * steps) mod 1024 (C's
    // remainder, then made the table's), through the game's float-to-int routine.
    DC_ROUTINE(0x123e40, "Sinf__Ff", calls, f0)
    {
        const uint32_t x = call.fargBits(0);
        call.open(0x10, {{31, 0}});
        const bool negative = ps2::less(call.farg(0), 0.0f);
        call.leaveCondition(negative);
        const float steps = *Ptr<float>{call.ram, call.gpRelative(kStepsPerRadian)};
        if (negative)
            call.leaveFBits(1, x ^ 0x80000000u);
        call.leaveF(0, steps);
        call.leaveF(12, ps2::mul(ps2::value(negative ? x ^ 0x80000000u : x), steps));
        if (call.callGuest(8, kFptosi, negative ? 0x123eb8 : 0x123e70))
            return;
        const uint64_t i = call.ctx->r[2].ud[0];
        int32_t step = static_cast<int32_t>(i & 0x3ff);
        if (static_cast<int64_t>(i) < 0 && step != 0)
            step -= 0x400;
        const uint32_t at = kTable + static_cast<uint32_t>(step) * 4;
        call.leave(3, static_cast<uint32_t>(step) * 4);
        call.leave(2, at);
        const uint32_t sine = *Ptr<uint32_t>{call.ram, at};
        call.leaveFBits(0, negative ? sine ^ 0x80000000u : sine);
        call.close(0x10, {{31, 0}});
    }
}
