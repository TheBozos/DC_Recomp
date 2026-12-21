// The game's table sine (Sinf: 1024 steps a turn, the table at 0x002AA010, made by CreateSinTable), not libm's
// (dc-double-libm: those stay recompiled). The table's size and steps per radian left guest RAM for the native world
// (world.h: sinSize, sinSteps); their only reader and writer are here.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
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
        for (;;)
        {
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
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x123dd8))
                return;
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

    // LookAtMatrixZ(float (*)[4], float *): it calls sceVu0UnitMatrix, sceVu0CopyMatrix, sceVu0Normalize,
    // sceVu0CopyVector, DistVector, MulMatrix.
    DC_ROUTINE(0x1236d0, "LookAtMatrixZ__FPA4_fPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1236f8: goto L1236f8;
        case 0x123708: goto L123708;
        case 0x123718: goto L123718;
        case 0x123728: goto L123728;
        case 0x123738: goto L123738;
        case 0x123748: goto L123748;
        case 0x1237c0: goto L1237c0;
        default: break;
        }
        call.open(0xe0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1218a8, 0x1236f8)) // sceVu0UnitMatrix
            return;
    L1236f8:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121840, 0x123708)) // sceVu0CopyMatrix
            return;
    L123708:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5] = r[16];
        if (call.callGuest(8, 0x121648, 0x123718)) // sceVu0Normalize
            return;
    L123718:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x121830, 0x123728)) // sceVu0CopyVector
            return;
    L123728:
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4) = 0;
        r[4].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x123560, 0x123738)) // DistVector
            return;
    L123738:
        f[20] = f[0];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x123560, 0x123748)) // DistVector
            return;
    L123748:
        f[1] = 0;
        {
            const bool c = bozo::ps2f::eq(f[1], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L123770;
        }
        r[2].ud[0] = 0x3f800000;
        f[2] = r[2].uw[0];
        goto L123780;
    L123770:
        f[1] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[20]);
        f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
        f[2] = bozo::fdiv(call.ctx, f[0], f[20]);
    L123780:
        DC_MEMBER(FMatrix, m11, call.ram, call.sp() + 0x54) = f[20];
        f[3] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4);
        DC_MEMBER(FMatrix, m12, call.ram, call.sp() + 0x58) = f[3] ^ 0x80000000;
        DC_MEMBER(FMatrix, m21, call.ram, call.sp() + 0x64) = f[3];
        DC_MEMBER(FMatrix, m22, call.ram, call.sp() + 0x68) = f[20];
        DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0x80) = f[2];
        f[0] = f[1] ^ 0x80000000;
        DC_MEMBER(FMatrix, m02, call.ram, call.sp() + 0x88) = f[0];
        DC_MEMBER(FMatrix, m20, call.ram, call.sp() + 0xa0) = f[1];
        DC_MEMBER(FMatrix, m22, call.ram, call.sp() + 0xa8) = f[2];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1235d0, 0x1237c0)) // MulMatrix
            return;
    L1237c0:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1236d0, 0x1236f8, 0x123708, 0x123718, 0x123728, 0x123738, 0x123748, 0x1237c0);

    // AngleCmp(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x123b30, "AngleCmp__Ffff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[1] = bozo::fsub(call.ctx, f[12], f[13]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L123b58;
        }
        r[2] = {};
        goto L123bd0;
    L123b58:
        f[0] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L123b74;
        }
        f[0] = gpWord(call, -0x7dd4);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
    L123b74:
        f[0] = gpWord(call, -0x7db4);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L123b90;
        }
        f[0] = gpWord(call, -0x7db0);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
    L123b90:
        {
            const bool c = bozo::ps2f::le(f[1], f[14]);
            call.leaveCondition(c);
            if (c)
                goto L123bac;
        }
        r[2].ud[0] = 1;
        goto L123bd0;
    L123bac:
        f[0] = f[14] ^ 0x80000000;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L123bcc;
        }
        r[2].ud[0] = sx(0xffffffff);
        goto L123bd0;
    L123bcc:
        r[2] = {};
    L123bd0:
        return;
    }

    // AngleLimit(float): it calls fptosi.
    DC_ROUTINE(0x123be0, "AngleLimit__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x123c3c: goto L123c3c;
        case 0x123c48: goto L123c48;
        default: break;
        }
        call.open(0x20, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[21] = f[12];
        f[0] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L123c28;
        }
        f[0] = gpWord(call, -0x7ec8);
        {
            const bool c = bozo::ps2f::le(f[21], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L123c28;
        }
        f[0] = f[21];
        goto L123c98;
    L123c28:
        f[0] = gpWord(call, -0x7ec4);
        f[20] = bozo::fdiv(call.ctx, f[21], f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x123c3c)) // fptosi
            return;
    L123c3c:
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x123c48)) // fptosi
            return;
    L123c48:
        f[1] = gpWord(call, -0x7ec4);
        f[21] = bozo::fsub(call.ctx, f[21], bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[2].uw[0])));
        f[0] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::le(f[21], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L123c78;
        }
        f[21] = bozo::fsub(call.ctx, f[21], f[1]);
    L123c78:
        f[0] = gpWord(call, -0x7ec0);
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L123c94;
        }
        f[0] = gpWord(call, -0x7ebc);
        f[21] = bozo::fadd(call.ctx, f[21], f[0]);
    L123c94:
        f[0] = f[21];
    L123c98:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x20, saves);
    }
    DC_RESUMES(0x123be0, 0x123c3c, 0x123c48);

    // rnd(): it calls rand.
    DC_ROUTINE(0x123cb0, "rnd__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x123cc0: goto L123cc0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1046f8, 0x123cc0)) // rand
            return;
    L123cc0:
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[2].ud[0] = 0x4f000000;
        f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
        call.close(0x10, saves);
    }
    DC_RESUMES(0x123cb0, 0x123cc0);

    // nrnd(): it calls rnd.
    DC_ROUTINE(0x123cf0, "nrnd__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x123d04: goto L123d04;
        case 0x123d10: goto L123d10;
        case 0x123d1c: goto L123d1c;
        case 0x123d28: goto L123d28;
        case 0x123d34: goto L123d34;
        case 0x123d40: goto L123d40;
        case 0x123d4c: goto L123d4c;
        case 0x123d58: goto L123d58;
        case 0x123d64: goto L123d64;
        case 0x123d70: goto L123d70;
        case 0x123d7c: goto L123d7c;
        case 0x123d88: goto L123d88;
        default: break;
        }
        call.open(0x20, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        if (call.callGuest(8, 0x123cb0, 0x123d04)) // rnd
            return;
    L123d04:
        f[20] = f[0];
        if (call.callGuest(8, 0x123cb0, 0x123d10)) // rnd
            return;
    L123d10:
        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x123cb0, 0x123d1c)) // rnd
            return;
    L123d1c:
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x123cb0, 0x123d28)) // rnd
            return;
    L123d28:
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x123cb0, 0x123d34)) // rnd
            return;
    L123d34:
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x123cb0, 0x123d40)) // rnd
            return;
    L123d40:
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x123cb0, 0x123d4c)) // rnd
            return;
    L123d4c:
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x123cb0, 0x123d58)) // rnd
            return;
    L123d58:
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x123cb0, 0x123d64)) // rnd
            return;
    L123d64:
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x123cb0, 0x123d70)) // rnd
            return;
    L123d70:
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x123cb0, 0x123d7c)) // rnd
            return;
    L123d7c:
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x123cb0, 0x123d88)) // rnd
            return;
    L123d88:
        f[1] = bozo::fadd(call.ctx, f[0], f[20]);
        r[2].ud[0] = 0x40c00000;
        f[0] = bozo::fsub(call.ctx, f[1], r[2].uw[0]);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x20, saves);
    }
    DC_RESUMES(0x123cf0, 0x123d04, 0x123d10, 0x123d1c, 0x123d28, 0x123d34, 0x123d40, 0x123d4c, 0x123d58, 0x123d64,
               0x123d70, 0x123d7c, 0x123d88);

    // CCamera::Step(int): it calls CCamera::GetDir, sceVu0Normalize, atan2f, sqrtf.
    DC_ROUTINE(0x123f30, "Step__7CCameraFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x123f8c: goto L123f8c;
        case 0x123fd4: goto L123fd4;
        case 0x123fc8: goto L123fc8;
        case 0x124170: goto L124170;
        case 0x1241a0: goto L1241a0;
        case 0x1241b8: goto L1241b8;
        case 0x1241d4: goto L1241d4;
        case 0x1241e4: goto L1241e4;
        default: break;
        }
        call.open(0x60, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(gpWord(call, -0x7470));
        if (r[3].ud[0] == 0)
        {
            f[1] = DC_FIELD(CCamera, speed, call.ram, r[16].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L123f78;
            }
            r[2].ud[0] = 0x3f800000;
            DC_FIELD(CCamera, speed, call.ram, r[16].uw[0]) = r[2].uw[0];
        L123f78:
            if (sd(r[5].ud[0]) < 0)
            {
                r[3] = {};
                goto L123fa8;
                for (;;)
                {
                L123f8c:
                    r[2].ud[0] = sx((r[3].uw[0] << 2) + r[16].uw[0]);
                    DC_MEMBER(CCamera, positionX, call.ram, r[2].uw[0] + 0x260) = DC_MEMBER(CCamera, nextPosX, call.ram, r[2].uw[0] + 0x280);
                    f[0] = DC_MEMBER(CCamera, nextRefX, call.ram, r[2].uw[0] + 0x290);
                    DC_MEMBER(CCamera, refX, call.ram, r[2].uw[0] + 0x270) = f[0];
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L123fa8:
                    r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x123f8c))
                        return;
                }
            }
            else
            {
                r[4] = {};
                goto L124154;
                for (;;)
                {
                L123fc8:
                    r[6] = {};
                    goto L124144;
                    for (;;)
                    {
                    L123fd4:
                        f[4] = DC_FIELD(CCamera, speed, call.ram, r[16].uw[0]);
                        r[2].ud[0] = 0x3f800000;
                        f[2] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::eq(f[2], f[4]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L124014;
                        }
                        r[2].ud[0] = sx((r[6].uw[0] << 2) + r[16].uw[0]);
                        DC_MEMBER(CCamera, positionX, call.ram, r[2].uw[0] + 0x260) = DC_MEMBER(CCamera, nextPosX, call.ram, r[2].uw[0] + 0x280);
                        f[0] = DC_MEMBER(CCamera, nextRefX, call.ram, r[2].uw[0] + 0x290);
                        DC_MEMBER(CCamera, refX, call.ram, r[2].uw[0] + 0x270) = f[0];
                        goto L124140;
                    L124014:
                        r[3].ud[0] = sx(r[6].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                        r[9].ud[0] = sx(r[2].uw[0] + 0x280);
                        f[1] = DC_MEMBER(CCamera, nextPosX, call.ram, r[2].uw[0] + 0x280);
                        r[7].ud[0] = sx(r[2].uw[0] + 0x260);
                        f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(CCamera, positionX, call.ram, r[2].uw[0] + 0x260));
                        f[3] = bozo::fdiv(call.ctx, f[0], f[4]);
                        {
                            const bool c = bozo::ps2f::lt(f[4], f[2]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L124048;
                        }
                        f[4] = f[2];
                    L124048:
                        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                        r[10].ud[0] = sx(r[2].uw[0] + 0x290);
                        r[8].ud[0] = sx(r[2].uw[0] + 0x270);
                        f[0] = bozo::fsub(call.ctx, DC_MEMBER(CCamera, nextRefX, call.ram, r[2].uw[0] + 0x290), DC_MEMBER(CCamera, refX, call.ram, r[2].uw[0] + 0x270));
                        f[1] = bozo::fdiv(call.ctx, f[0], f[4]);
                        r[3].ud[0] = sx(DC_FIELD(CCamera, clampEyeStep, call.ram, r[16].uw[0]));
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x40000000;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::le(f[3], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L124094;
                            }
                            f[3] = f[0];
                        L124094:
                            r[2].ud[0] = 0xffffffffc0000000ull;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::lt(f[3], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1240b4;
                            }
                            f[3] = f[0];
                        }
                    L1240b4:
                        DC_MEMBER(CCamera, positionX, call.ram, r[7].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(CCamera, positionX, call.ram, r[7].uw[0]), f[3]);
                        DC_MEMBER(CCamera, refX, call.ram, r[8].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(CCamera, refX, call.ram, r[8].uw[0]), f[1]);
                        f[3] = DC_MEMBER(CCamera, nextPosX, call.ram, r[9].uw[0]);
                        f[2] = bozo::fsub(call.ctx, DC_MEMBER(CCamera, positionX, call.ram, r[7].uw[0]), f[3]);
                        f[1] = bozo::fsub(call.ctx, DC_MEMBER(CCamera, refX, call.ram, r[8].uw[0]), DC_MEMBER(CCamera, nextRefX, call.ram, r[10].uw[0]));
                        f[0] = DC_FIELD(CCamera, snapDistance, call.ram, r[16].uw[0]);
                        {
                            const bool c = bozo::ps2f::lt(f[2], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L124110;
                        }
                        f[0] = f[0] ^ 0x80000000;
                        {
                            const bool c = bozo::ps2f::le(f[2], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L124110;
                        }
                        DC_MEMBER(CCamera, positionX, call.ram, r[7].uw[0]) = f[3];
                    L124110:
                        f[0] = DC_FIELD(CCamera, snapDistance, call.ram, r[16].uw[0]);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L124140;
                        }
                        f[0] = f[0] ^ 0x80000000;
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L124140;
                        }
                        f[0] = DC_MEMBER(CCamera, nextRefX, call.ram, r[10].uw[0]);
                        DC_MEMBER(CCamera, refX, call.ram, r[8].uw[0]) = f[0];
                    L124140:
                        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                    L124144:
                        r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x123fd4))
                            return;
                    }
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L124154:
                    r[2].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x123fc8))
                        return;
                }
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1243a0, 0x124170)) // CCamera::GetDir
                return;
        L124170:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54) = 0;
            r[18].ud[0] = sx(call.sp() + 0x48);
            f[0] = DC_MEMBER(FVector, z, call.ram, r[18].uw[0]);
            r[17].ud[0] = sx(call.sp() + 0x58);
            DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) = f[0];
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x5c) = 0;
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x1241a0)) // sceVu0Normalize
                return;
        L1241a0:
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50) ^ 0x80000000;
            f[0] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
            f[13] = f[0] ^ 0x80000000;
            if (call.callGuest(8, 0x11dd40, 0x1241b8)) // atan2f
                return;
        L1241b8:
            DC_FIELD(CCamera, angleH, call.ram, r[16].uw[0]) = f[0];
            f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
            call.ctx->facc = bozo::fmul(call.ctx, f[0], f[0]);
            f[0] = DC_MEMBER(FVector, z, call.ram, r[18].uw[0]);
            f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
            if (call.callGuest(8, 0x11de68, 0x1241d4)) // sqrtf
                return;
        L1241d4:
            f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44);
            f[13] = f[0];
            if (call.callGuest(8, 0x11dd40, 0x1241e4)) // atan2f
                return;
        L1241e4:
            f[0] = f[0] ^ 0x80000000;
            DC_FIELD(CCamera, angleV, call.ram, r[16].uw[0]) = f[0];
        }
        call.close(0x60, saves);
    }
    DC_RESUMES(0x123f30, 0x123f8c, 0x123fd4, 0x123fc8, 0x124170, 0x1241a0, 0x1241b8, 0x1241d4, 0x1241e4);
}
