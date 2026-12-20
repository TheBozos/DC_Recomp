// The town editor's eye camera: InitEyeCamera starts the view from the character's turn, EyeCamera turns it by the
// right stick (or the left one, the vertical inverted) and EdEyeCamera places the camera 10 behind the character's
// eyes (14 above its place), looking along the view; EdAGetViewAngleV and EdASetViewAngle read and set it. The
// view's pitch and yaw left guest RAM for the native world (world.h: edEyePitch, edEyeYaw); EdMoveChara reads the
// yaw, EdAGetViewAngleH returns it.
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr int16_t kSpeed = -0x7ddc, kMinusPi = -0x7dd8, kTwoPi = -0x7dd4, kPi = -0x7f50,
                          kPitchUp = -0x7e08;
    }

    // void InitEyeCamera(CCharacter *chara): the yaw its rotation's (its virtual + 0x78's) y, the pitch 0.
    DC_ROUTINE(0x169d90, "InitEyeCamera__FP10CCharacter", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169da8: goto turned;
        default: break;
        }
        call.open(0x10, saves);
        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x78));
        if (call.callGuest(8, r[25].uw[0], 0x169da8))
            return;
    turned:
        call.ctx->fu[0] = word(call, r[2].uw[0] + 4);
        world().edEyeYaw = call.ctx->fu[0];
        world().edEyePitch = 0;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x169d90, 0x169da8);

    // void EyeCamera(CCamera *camera, CCharacter *chara, int right): the stick's x turns the yaw (0.02 a unit, kept
    // within -pi..pi), its y (inverted) the pitch (up to 0.65, down to -1); then EdEyeCamera.
    DC_ROUTINE(0x169dd0, "EyeCamera__FP7CCameraP10CCharacteri", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x169e00: goto right;
        case 0x169e14: goto leftX;
        case 0x169e20: goto leftY;
        case 0x169f64: goto out;
        default: break;
        }
        call.open(0x40, saves);
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        if (r[6].ud[0] == 0)
        {
            if (call.callGuest(8, 0x169a70, 0x169e14)) // GetLXf
                return;
        }
        else
        {
            f[20] = 0;
            if (call.callGuest(8, 0x169a30, 0x169e00)) // GetRYf
                return;
        right:
            f[2] = f[0] ^ 0x80000000u;
            goto turn;
        }
    leftX:
        f[20] = f[0];
        if (call.callGuest(8, 0x169ab0, 0x169e20)) // GetLYf
            return;
    leftY:
        f[2] = f[0] ^ 0x80000000u;
    turn:
        f[0] = 0;
        call.leaveCondition(bozo::ps2f::le(f[20], f[0]));
        if (!bozo::ps2f::le(f[20], f[0]))
        {
            f[1] = world().edEyeYaw;
            f[0] = gpWord(call, kSpeed);
            f[0] = bozo::fmul(call.ctx, f[20], f[0]);
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            world().edEyeYaw = f[1];
            f[0] = gpWord(call, kMinusPi);
            call.leaveCondition(bozo::ps2f::lt(f[1], f[0]));
            if (bozo::ps2f::lt(f[1], f[0]))
            {
                f[1] = world().edEyeYaw;
                f[0] = gpWord(call, kTwoPi);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                world().edEyeYaw = f[0];
            }
        }
        r[2].ud[0] = 0xffffffff80000000ull;
        f[0] = 0x80000000u;
        call.leaveCondition(bozo::ps2f::lt(f[20], f[0]));
        if (bozo::ps2f::lt(f[20], f[0]))
        {
            f[1] = world().edEyeYaw;
            f[0] = gpWord(call, kSpeed);
            f[0] = bozo::fmul(call.ctx, f[20], f[0]);
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            world().edEyeYaw = f[1];
            f[0] = gpWord(call, kPi);
            call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
            if (!bozo::ps2f::le(f[1], f[0]))
            {
                f[1] = world().edEyeYaw;
                f[0] = gpWord(call, kTwoPi);
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                world().edEyeYaw = f[0];
            }
        }
        f[0] = 0;
        call.leaveCondition(bozo::ps2f::le(f[2], f[0]));
        if (!bozo::ps2f::le(f[2], f[0]))
        {
            f[1] = w.edEyePitch;
            f[0] = gpWord(call, kPitchUp);
            call.leaveCondition(bozo::ps2f::lt(f[1], f[0]));
            if (bozo::ps2f::lt(f[1], f[0]))
            {
                f[0] = gpWord(call, kSpeed);
                f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                w.edEyePitch = f[0];
            }
        }
        r[2].ud[0] = 0xffffffff80000000ull;
        f[0] = 0x80000000u;
        call.leaveCondition(bozo::ps2f::lt(f[2], f[0]));
        if (bozo::ps2f::lt(f[2], f[0]))
        {
            f[1] = w.edEyePitch;
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[0] = 0xbf800000u; // -1
            call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
            if (!bozo::ps2f::le(f[1], f[0]))
            {
                f[0] = gpWord(call, kSpeed);
                f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                w.edEyePitch = f[0];
            }
        }
        r[4] = r[17];
        r[5] = r[16];
        if (call.callGuest(8, 0x169ff0, 0x169f64)) // EdEyeCamera
            return;
    out:
        f[20] = word(call, call.sp());
        call.close(0x40, saves);
    }
    DC_RESUMES(0x169dd0, 0x169e00, 0x169e14, 0x169e20, 0x169f64);

    // void EdEyeCamera(CCamera *camera, CCharacter *chara): (0, 0, 10) turned by the pitch (x) then the yaw (y),
    // added to the character's place (its virtual + 0xA0's) 14 higher, is where the camera looks from; the place
    // (14 higher) is where it looks.
    DC_ROUTINE(0x169ff0, "EdEyeCamera__FP7CCameraP10CCharacter", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x16a038: goto unit;
        case 0x16a04c: goto pitched;
        case 0x16a060: goto turned;
        case 0x16a074: goto applied;
        case 0x16a08c: goto placed;
        case 0x16a0e8: goto set;
        case 0x16a0f8: goto out;
        default: break;
        }
        call.open(0xf0, saves);
        r[16] = r[4];
        r[19] = r[5];
        word(call, call.sp() + 0x60) = 0;
        r[17].ud[0] = sx(call.sp() + 0x64);
        word(call, r[17].uw[0]) = 0;
        r[2].ud[0] = 0x41200000;
        r[18].ud[0] = sx(call.sp() + 0x68);
        word(call, r[18].uw[0]) = 0x41200000; // 10
        word(call, call.sp() + 0x6c) = 0;
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1218a8, 0x16a038)) // sceVu0UnitMatrix
            return;
    unit:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        f[12] = w.edEyePitch;
        if (call.callGuest(8, 0x1219f0, 0x16a04c)) // sceVu0RotMatrixX
            return;
    pitched:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[4];
        f[12] = world().edEyeYaw;
        if (call.callGuest(8, 0x121a98, 0x16a060)) // sceVu0RotMatrixY
            return;
    turned:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6] = r[4];
        if (call.callGuest(8, 0x121588, 0x16a074)) // sceVu0ApplyMatrix
            return;
    applied:
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[19].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x16a08c))
            return;
    placed:
        r[3].ud[0] = sx(call.sp() + 0x54);
        f[1] = word(call, r[3].uw[0]);
        r[2].ud[0] = 0x41600000;
        f[0] = 0x41600000; // 14
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[3].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x60);
        f[0] = word(call, call.sp() + 0x50);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x60) = f[0];
        f[1] = word(call, r[17].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0]) = f[0];
        f[1] = word(call, r[18].uw[0]);
        f[0] = word(call, call.sp() + 0x58);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[18].uw[0]) = f[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x124290, 0x16a0e8)) // CCamera::SetPos
            return;
    set:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x124310, 0x16a0f8)) // CCamera::SetRef
            return;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x169ff0, 0x16a038, 0x16a04c, 0x16a060, 0x16a074, 0x16a08c, 0x16a0e8, 0x16a0f8);

    // float EdAGetViewAngleV(): the pitch.
    DC_ROUTINE(0x16a140, "EdAGetViewAngleV__Fv", leaf, f0) { call.retBits(world().edEyePitch); }

    // void EdASetViewAngle(float yaw, float pitch).
    DC_ROUTINE(0x16a150, "EdASetViewAngle__Fff", leaf, none)
    {
        world().edEyeYaw = call.ctx->fu[12];
        world().edEyePitch = call.ctx->fu[13];
    }

    // float EdAGetViewAngleH(): the yaw.
    DC_ROUTINE(0x16a130, "EdAGetViewAngleH__Fv", leaf, f0) { call.retBits(world().edEyeYaw); }
}
