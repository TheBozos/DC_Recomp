// The game's table sine (Sinf: 1024 steps a turn, the table at 0x002AA010, made by CreateSinTable), not libm's
// (dc-double-libm: those stay recompiled). The table's size and steps per radian left guest RAM for the native world
// (world.h: sinSize, sinSteps); their only reader and writer are here.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kTable = 0x2aa010;
        constexpr uint32_t kFptosi = 0x1110b0;       // __fixsfsi: guest code
        constexpr int16_t kQuarterTurn = -0x7f38;    // gp: pi/2
    }

    // float Sinf(float x): sin(|x|) from the table, negated for x < 0. The index is (int)(|x| * steps) mod 1024 (C's
    // remainder, then made the table's), through the game's float-to-int routine (guest code; the thread runs on
    // after it at its return address, one for each sign).
    void sinf(const Call &call, uint32_t from)
    {
        bool negative;
        switch (from)
        {
        case 0x123e70: negative = false; goto indexed;
        case 0x123eb8: negative = true; goto indexed;
        default: break;
        }
        {
            const uint32_t x = call.fargBits(0);
            call.open(0x10, {{31, 0}});
            negative = ps2::less(call.farg(0), 0.0f);
            call.leaveCondition(negative);
            const float steps = ps2::value(world().sinSteps);
            if (negative)
                call.leaveFBits(1, x ^ 0x80000000u);
            call.leaveF(0, steps);
            call.leaveF(12, ps2::mul(ps2::value(negative ? x ^ 0x80000000u : x), steps));
            if (call.callGuest(8, kFptosi, negative ? 0x123eb8 : 0x123e70))
                return;
        }
    indexed:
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
    DC_ROUTINE(0x123e40, "Sinf__Ff", calls, f0) { sinf(call, call.from); }
    DC_RESUMES(0x123e40, 0x123e70, 0x123eb8);

    // void CreateSinTable(): the table's size (1024.0) and steps per radian (from gp - 0x7F24) set, then each step's
    // sine, sinf(2 pi i / 1024) (libm, guest code; pi at gp - 0x7F50). s0 the step; the loop's head 0x123DD8.
    DC_ROUTINE(0x123db0, "CreateSinTable__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x123dd8: goto step;
        case 0x123e08: goto sine;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = 0x44800000;
        world().sinSize = 0x44800000;
        call.ctx->fu[0] = *Ptr<uint32_t>{call.ram, call.gpRelative(-0x7f24)};
        world().sinSteps = call.ctx->fu[0];
        r[16] = {};
        goto test;
    step:
        r[2].ud[0] = 0x40000000;
        {
            const float twice = ps2::mul(2.0f, ps2::fromInt(static_cast<int32_t>(r[16].uw[0])));
            const float pi = ps2::value(*Ptr<uint32_t>{call.ram, call.gpRelative(-0x7f50)});
            const float angle = ps2::mul(pi, twice);
            const float size = ps2::value(world().sinSize);
            call.leaveF(0, size), call.leaveF(1, angle);
            if (bozo::ps2f::isZero(ps2::bits(size)))
                call.ctx->fcr31 |= bozo::ps2f::kFlagDivZeroSeen;
            call.leaveF(12, ps2::div(angle, size));
        }
        if (call.callGuest(8, 0x11d8a0, 0x123e08)) // sinf
            return;
    sine:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r[16].uw[0] << 2)));
        r[3].ud[0] = kTable + r[4].uw[0];
        *Ptr<uint32_t>{call.ram, r[3].uw[0]} = call.ctx->fu[0];
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r[16].uw[0] + 1)));
    test:
        r[3].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 1024 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x123dd8))
                return;
            goto step;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x123db0, 0x123dd8, 0x123e08);

    // float Cosf(float x): Sinf(x + pi/2) (the quarter turn a .sdata constant; the FPU's add).
    void cosf(const Call &call, uint32_t from)
    {
        if (from != 0x123f18)
        {
            call.open(0x10, {{31, 0}});
            const float quarter = *Ptr<float>{call.ram, call.gpRelative(kQuarterTurn)};
            call.leaveF(0, quarter);
            call.leaveF(12, ps2::add(quarter, call.farg(0)));
            if (call.callSite(8, 0x123e40, 0x123f18))
                return;
            sinf(call, 0);
            if (call.left())
                return;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_ROUTINE(0x123f00, "Cosf__Ff", calls, f0) { cosf(call, call.from); }
    DC_RESUMES(0x123f00, 0x123f18);

    // void RotMatrixY(float m[4][4], float angle): the rotation about y (m[0][0] = m[2][2] = cos, m[2][0] = sin,
    // m[0][2] = -sin), from the unit matrix the original builds in vf1-vf3 (left there). s0 the matrix, f20 the angle
    // (saved by a 32-bit store at the frame's bottom).
    DC_ROUTINE(0x123650, "RotMatrixY__FPA4_ff", calls, none)
    {
        auto &r = call.ctx->r;
        auto word = [&](uint32_t o) -> uint32_t & { return *Ptr<uint32_t>{call.ram, r[16].uw[0] + o}; };
        switch (call.from)
        {
        case 0x12368c: goto cosine;
        case 0x1236a0: goto sine;
        default: break;
        }
        {
            call.open(0x30, {{31, 0x20}, {16, 0x10}});
            *Ptr<uint32_t>{call.ram, call.sp()} = call.ctx->fu[20];
            r[16] = r[4];
            call.ctx->fu[20] = call.ctx->fu[12];
            const Vec4 unit[4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
            for (int i = 1; i <= 3; ++i)
                call.leaveVf(i, &unit[3 - i]);
            *Ptr<Mat4>{call.ram, r[16].uw[0] & ~15u} = Mat4{{unit[0], unit[1], unit[2], unit[3]}};
            if (call.callSite(8, 0x123f00, 0x12368c))
                return;
            cosf(call, 0);
            if (call.left())
                return;
        }
    cosine:
        word(0x28) = call.ctx->fu[0];
        word(0) = call.ctx->fu[0];
        call.ctx->fu[12] = call.ctx->fu[20];
        if (call.callSite(8, 0x123e40, 0x1236a0))
            return;
        sinf(call, 0);
        if (call.left())
            return;
    sine:
        word(0x20) = call.ctx->fu[0];
        call.ctx->fu[0] ^= 0x80000000u;
        word(0x8) = call.ctx->fu[0];
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x30, {{31, 0x20}, {16, 0x10}});
    }
    DC_RESUMES(0x123650, 0x12368c, 0x1236a0);
}
