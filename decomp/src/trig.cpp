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
    DC_FUNCTION(0x123e40, "Sinf__Ff", Float, Sinf, (Float a0))
    {
        bool c = a0 < 0.0f;
        uint64_t fptosi2 = uint64_t(fptosi((c ? -a0 : a0) * asFloat(world().sinSteps)));
        int i = int(fptosi2) & 1023;
        if (int64_t(fptosi2) < 0 && i)
            i -= 1024;
        uint32_t n = *Pointer<uint32_t>(i * 4 + kTable);
        return c ? -Float::raw(n) : Float::raw(n);
    }

    // void CreateSinTable(): the table's size (1024.0) and steps per radian (from gp - 0x7F24) set, then each step's
    // sine, sinf(2 pi i / 1024) (libm, guest code; pi at gp - 0x7F50). s0 the step; the loop's head 0x123DD8.
    DC_FUNCTION(0x123db0, "CreateSinTable__Fv", void, CreateSinTable, ())
    {
        World &w = world();
        w.sinSize = 0x44800000;
        w.sinSteps = *Pointer<uint32_t>(0x2a18cc);
        int i = 0;
        for (;;)
        {
            if (i >= 1024)
                return;
            loopTurned();
            *Pointer<uint32_t>((i << 2) + kTable) = sinf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * (2.0f * Float(i)) / asFloat(w.sinSize)).bits;
            i++;
        }
    }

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
    DC_FUNCTION(0x123f00, "Cosf__Ff", Float, Cosf, (Float a0))
    {
        return Sinf(Float(*Pointer<float>(0x2a18b8)) + a0);
    }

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
    DC_FUNCTION(0x1236d0, "LookAtMatrixZ__FPA4_fPf", void, LookAtMatrixZ, (int a0, int a1))
    {
        Frame<0xe0> frame;
        sceVu0UnitMatrix(frame + 0x80);
        sceVu0CopyMatrix(frame + 0x40, frame + 0x80);
        sceVu0Normalize(frame + 0xc0, a1);
        sceVu0CopyVector(frame + 0xd0, frame + 0xc0);
        Member(FVector, y, frame + 0xd4) = 0;
        Float distVector = DistVector(frame + 0xd0);
        DistVector(frame + 0xd0);
        Float f = 0.0f;
        Float f2;
        if (0.0f == distVector)
            f2 = 1.0f;
        else
        {
            f = asFloat(Pointer<FVector>(frame + 0xc0)->x) / distVector;
            f2 = asFloat(Member(FVector, z, frame + 0xc8)) / distVector;
        }
        Member(FMatrix, m11, frame + 0x54) = distVector.bits;
        Float y = asFloat(Member(FVector, y, frame + 0xc4));
        Member(FMatrix, m12, frame + 0x58) = (-y).bits;
        Member(FMatrix, m21, frame + 0x64) = y.bits;
        Member(FMatrix, m22, frame + 0x68) = distVector.bits;
        Pointer<FMatrix>(frame + 0x80)->m00 = f2.bits;
        Member(FMatrix, m02, frame + 0x88) = (-f).bits;
        Member(FMatrix, m20, frame + 0xa0) = f.bits;
        Member(FMatrix, m22, frame + 0xa8) = f2.bits;
        MulMatrix(a0, frame + 0x80, frame + 0x40);
    }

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
        return Float(rand()) / 2.1474836e+09f;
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
