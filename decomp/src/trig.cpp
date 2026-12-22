// The game's table sine (Sinf: 1024 steps a turn, the table at 0x002AA010, made by CreateSinTable), not libm's
// (dc-double-libm: those stay recompiled). The table's size and steps per radian left guest RAM for the native world
// (world.h: sinSize, sinSteps); their only reader and writer are here.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    void sine(const Call &call, uint32_t from)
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
    DC_ROUTINE(0x123e40, "Sinf__Ff", calls, f0) { sine(call, call.from); }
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
    void cosine(const Call &call, uint32_t from)
    {
        if (from != 0x123f18)
        {
            call.open(0x10, {{31, 0}});
            const float quarter = *Ptr<float>{call.ram, call.gpRelative(kQuarterTurn)};
            call.leaveF(0, quarter);
            call.leaveF(12, ps2::add(quarter, call.farg(0)));
            if (call.callSite(8, 0x123e40, 0x123f18))
                return;
            sine(call, 0);
            if (call.left())
                return;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_ROUTINE(0x123f00, "Cosf__Ff", calls, f0) { cosine(call, call.from); }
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
            cosine(call, 0);
            if (call.left())
                return;
        }
    cosine:
        word(0x28) = call.ctx->fu[0];
        word(0) = call.ctx->fu[0];
        call.ctx->fu[12] = call.ctx->fu[20];
        if (call.callSite(8, 0x123e40, 0x1236a0))
            return;
        sine(call, 0);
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
    DC_FUNCTION(0x123b30, "AngleCmp__Ffff", int, AngleCmp, (Float a0, Float a1, Float a2))
    {
        Float f = a0 - a1;
        if (0.0f == f)
            return 0;
        if (f > asFloat(*Pointer<uint32_t>(0x2a18a0)))
            f -= asFloat(*Pointer<uint32_t>(0x2a1a1c));
        if (f < asFloat(*Pointer<uint32_t>(0x2a1a3c)))
            f += asFloat(*Pointer<uint32_t>(0x2a1a40));
        if (f > a2)
            return 1;
        if (f < -a2)
            return -1;
        return 0;
    }

    // AngleLimit(float): it calls fptosi.
    DC_FUNCTION(0x123be0, "AngleLimit__Ff", Float, AngleLimit, (Float a0))
    {
        if (a0 < asFloat(*Pointer<uint32_t>(0x2a18a0)) && a0 > asFloat(*Pointer<uint32_t>(0x2a1928)))
            return a0;
        Float f = a0 / asFloat(*Pointer<uint32_t>(0x2a192c));
        fptosi(f);
        int fptosi2 = fptosi(f);
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a192c));
        Float f3 = a0 - f2 * Float(fptosi2);
        if (f3 > asFloat(*Pointer<uint32_t>(0x2a18a0)))
            f3 -= f2;
        if (f3 < asFloat(*Pointer<uint32_t>(0x2a1930)))
            f3 += asFloat(*Pointer<uint32_t>(0x2a1934));
        return f3;
    }

    // rnd(): it calls rand.
    DC_FUNCTION(0x123cb0, "rnd__Fv", Float, rnd, ())
    {
        return Float(at_1046f8()) / 2.1474836e+09f;
    }

    // nrnd(): it calls rnd.
    DC_FUNCTION(0x123cf0, "nrnd__Fv", Float, nrnd, ())
    {
        Float rnd2 = rnd();
        Float f = rnd2 + rnd();
        Float f2 = rnd() + f;
        Float f3 = rnd() + f2;
        Float f4 = rnd() + f3;
        Float f5 = rnd() + f4;
        Float f6 = rnd() + f5;
        Float f7 = rnd() + f6;
        Float f8 = rnd() + f7;
        Float f9 = rnd() + f8;
        Float f10 = rnd() + f9;
        return rnd() + f10 - 6.0f;
    }

    // CCamera::Step(int): it calls CCamera::GetDir, sceVu0Normalize, atan2f, sqrtf.
    DC_FUNCTION(0x123f30, "Step__7CCameraFi", void, CCamera_Step, (Pointer<decomp::CCamera> self, int a1))
    {
        Frame<0x60> frame;
        if (*Pointer<uint32_t>(0x2a2380))
            return;
        if (asFloat(self->speed) <= 0.0f)
            self->speed = Float(1.0f).bits;
        if (a1 < 0)
        {
            for (int i = 0; turn(i < 3); i++)
            {
                Pointer<decomp::CCamera> camera((i << 2) + self.address);
                camera->positionX = camera->nextPosX;
                camera->refX = camera->nextRefX;
            }
        }
        else
        {
            Float speed;
            Pointer<decomp::CCamera> camera2;
            int n;
            Pointer<decomp::CCamera> camera3;
            int n2;
            int n3;
            Float f;
            Pointer<decomp::CCamera> camera4;
            int n4;
            int n5;
            Float f2;
            Float nextPosX;
            Float f3;
            Float f4;
            Float snapDistance;
            Float snapDistance2;
            for (int i2 = 0; turn(i2 < a1); i2++)
            {
                for (int i3 = 0; turn(i3 < 3); i3++)
                {
                    speed = asFloat(self->speed);
                    if (1.0f == speed)
                    {
                        camera2 = Pointer<decomp::CCamera>((i3 << 2) + self.address);
                        camera2->positionX = camera2->nextPosX;
                        camera2->refX = camera2->nextRefX;
                    }
                    else
                    {
                        n = i3 << 2;
                        camera3 = Pointer<decomp::CCamera>(n + self.address);
                        n2 = camera3.address + 640;
                        n3 = camera3.address + 608;
                        f = (asFloat(camera3->nextPosX) - asFloat(camera3->positionX)) / speed;
                        if (speed < 1.0f)
                            speed = 1.0f;
                        camera4 = Pointer<decomp::CCamera>(n + self.address);
                        n4 = camera4.address + 656;
                        n5 = camera4.address + 624;
                        f2 = (asFloat(camera4->nextRefX) - asFloat(camera4->refX)) / speed;
                        if (self->clampEyeStep == 1)
                        {
                            if (f > 2.0f)
                                f = 2.0f;
                            if (f < -2.0f)
                                f = -2.0f;
                        }
                        Member(CCamera, positionX, uint32_t(n3)) = (asFloat(Member(CCamera, positionX, uint32_t(n3))) + f).bits;
                        Member(CCamera, refX, uint32_t(n5)) = (asFloat(Member(CCamera, refX, uint32_t(n5))) + f2).bits;
                        nextPosX = asFloat(Member(CCamera, nextPosX, uint32_t(n2)));
                        f3 = asFloat(Member(CCamera, positionX, uint32_t(n3))) - nextPosX;
                        f4 = asFloat(Member(CCamera, refX, uint32_t(n5))) - asFloat(Member(CCamera, nextRefX, uint32_t(n4)));
                        snapDistance = asFloat(self->snapDistance);
                        if (f3 < snapDistance && f3 > -snapDistance)
                            Member(CCamera, positionX, uint32_t(n3)) = nextPosX.bits;
                        snapDistance2 = asFloat(self->snapDistance);
                        if (f4 < snapDistance2 && f4 > -snapDistance2)
                            Member(CCamera, refX, uint32_t(n5)) = Member(CCamera, nextRefX, uint32_t(n4));
                    }
                }
            }
        }
        CCamera_GetDir(self, frame + 0x40);
        Pointer<FVector>(frame + 0x50)->x = Pointer<FVector>(frame + 0x40)->x;
        Member(FVector, y, frame + 0x54) = 0;
        int n6 = frame + 0x48;
        int n7 = frame + 0x58;
        Member(FVector, z, uint32_t(n7)) = Member(FVector, z, uint32_t(n6));
        Member(FVector, w, frame + 0x5c) = 0;
        int n8 = frame + 0x50;
        sceVu0Normalize(n8, n8);
        self->angleH = atan2f(-asFloat(Pointer<FVector>(frame + 0x50)->x), -asFloat(Member(FVector, z, uint32_t(n7)))).bits;
        Float x = asFloat(Pointer<FVector>(frame + 0x40)->x);
        Float z = asFloat(Member(FVector, z, uint32_t(n6)));
        Float sqrtf2 = sqrtf(x * x + z * z);
        self->angleV = (-atan2f(asFloat(Member(FVector, y, frame + 0x44)), sqrtf2)).bits;
    }
}
