// The dungeon's monster script commands (each _NAME(RS_STACKDATA *, int) returns 1): the current monster unit's
// motion, move, rotation, position, collisions, damage, shots, sounds, status and lock-on, the distances and
// directions to the player and the objects, the script's globals. Each reaches its unit through the units' table
// (world.h: nowMonstorUnit) and its current unit (+ 0x90, 0x510 bytes each). The body colour commands are in
// bodycol.cpp.
#include "dc/decomp/ps2float.h"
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
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int _CHK_MOTION_FRM(RS_STACKDATA *, int): the monster script's CHK_MOTION_FRM.
    DC_ROUTINE(0x1e1b90, "_CHK_MOTION_FRM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e1c30: goto L1e1c30;
        case 0x1e1c48: goto L1e1c48;
        default: break;
        }
        call.open(0x10, saves);
        r[8] = r[4];
        r[7] = r[5];
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[12] = word(call, r[1].uw[0] - 0x40);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] + 0x938));
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] + 0x14));
        r[2].ud[0] = sx(r[4].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0] + 0x4);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[5] = {};
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1e1c20;
        }
        {
            const bool c = bozo::ps2f::lt(f[12], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1e1c20;
        }
        r[5].ud[0] = 1;
    L1e1c20:
        r[4] = r[8];
        r[8].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e16d0, 0x1e1c30)) // SetStack
            return;
    L1e1c30:
        r[2].ud[0] = 2;
        if (r[7].ud[0] == r[2].ud[0])
        {
            r[4] = r[8];
            if (call.callGuest(8, 0x1e16f0, 0x1e1c48)) // SetStack
                return;
        }
    L1e1c48:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e1b90, 0x1e1c30, 0x1e1c48);

    // int _CHK_MOVE(RS_STACKDATA *, int): the monster script's CHK_MOVE.
    DC_ROUTINE(0x1e2120, "_CHK_MOVE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e2194: goto L1e2194;
        case 0x1e21d0: goto L1e21d0;
        case 0x1e21f0: goto L1e21f0;
        case 0x1e2200: goto L1e2200;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[8] = r[5];
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[5] = {};
        r[2].ud[0] = sx(r[7].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1bb0);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1e2184;
        }
        r[5].ud[0] = 1;
    L1e2184:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e16d0, 0x1e2194)) // SetStack
            return;
    L1e2194:
        r[2].ud[0] = 2;
        if (r[8].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x3510;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x1e21d0))
                return;
        L1e21d0:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xe430;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x123590, 0x1e21f0)) // DistVector
                return;
        L1e21f0:
            r[4] = r[17];
            f[12] = f[0];
            if (call.callGuest(8, 0x1e16f0, 0x1e2200)) // SetStack
                return;
        }
    L1e2200:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1e2120, 0x1e2194, 0x1e21d0, 0x1e21f0, 0x1e2200);

    // int _CHK_MOVE_INFO(RS_STACKDATA *, int): the monster script's CHK_MOVE_INFO.
    DC_ROUTINE(0x1e2920, "_CHK_MOVE_INFO__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e2970: goto L1e2970;
        case 0x1e2980: goto L1e2980;
        case 0x1e2994: goto L1e2994;
        case 0x1e29ac: goto L1e29ac;
        case 0x1e2a24: goto L1e2a24;
        case 0x1e2a40: goto L1e2a40;
        default: break;
        }
        call.open(0x70, saves);
        r[18] = r[4];
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[17].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[3].uw[0]));
        r[16].ud[0] = 1;
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e2970))
            return;
    L1e2970:
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e2980)) // GetStackFloat
            return;
    L1e2980:
        word(call, call.sp() + 0x50) = f[0];
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e2994)) // GetStackFloat
            return;
    L1e2994:
        r[3].ud[0] = sx(call.sp() + 0x54);
        word(call, r[3].uw[0]) = f[0];
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e29ac)) // GetStackFloat
            return;
    L1e29ac:
        word(call, call.sp() + 0x58) = f[0];
        f[0] = word(call, call.sp() + 0x44);
        r[2].ud[0] = 0x40a00000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x44) = f[0];
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0]) = f[0];
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1be4));
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1be0));
        r[6].ud[0] = sx(call.sp() + 0x40);
        r[7].ud[0] = sx(call.sp() + 0x50);
        r[8].ud[0] = sx(call.sp() + 0x60);
        r[9] = {};
        r[10] = {};
        if (call.callGuest(8, 0x149d50, 0x1e2a24)) // CheckHit
            return;
    L1e2a24:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[16] = {};
        }
        r[4] = r[18];
        r[5] = r[16];
        if (call.callGuest(8, 0x1e16d0, 0x1e2a40)) // SetStack
            return;
    L1e2a40:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1e2920, 0x1e2970, 0x1e2980, 0x1e2994, 0x1e29ac, 0x1e2a24, 0x1e2a40);

    // int _CHK_ROTATION(RS_STACKDATA *, int): the monster script's CHK_ROTATION.
    DC_ROUTINE(0x1e20b0, "_CHK_ROTATION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e210c: goto L1e210c;
        default: break;
        }
        call.open(0x10, saves);
        r[6].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[6].uw[0]));
        r[5] = {};
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1bac);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1e2104;
        }
        r[5].ud[0] = 1;
    L1e2104:
        if (call.callGuest(8, 0x1e16d0, 0x1e210c)) // SetStack
            return;
    L1e210c:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e20b0, 0x1e210c);

    // int _CHK_USER_INNER_PRODUCT(RS_STACKDATA *, int): the monster script's CHK_USER_INNER_PRODUCT.
    DC_ROUTINE(0x1e2220, "_CHK_USER_INNER_PRODUCT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1e225c: goto L1e225c;
        case 0x1e22b0: goto L1e22b0;
        case 0x1e22c8: goto L1e22c8;
        case 0x1e22f8: goto L1e22f8;
        case 0x1e2320: goto L1e2320;
        case 0x1e2340: goto L1e2340;
        case 0x1e2354: goto L1e2354;
        case 0x1e2368: goto L1e2368;
        case 0x1e2378: goto L1e2378;
        case 0x1e23b4: goto L1e23b4;
        case 0x1e23c4: goto L1e23c4;
        case 0x1e23e4: goto L1e23e4;
        case 0x1e2408: goto L1e2408;
        default: break;
        }
        call.open(0x130, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[18] = r[5];
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[17].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[16] = {};
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e225c)) // GetStackInt
            return;
    L1e225c:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7e64);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x10000;
        r[2].ud[0] = r[2].ud[0] | 0x86a0;
        f[0] = r[2].uw[0];
        f[21] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 3;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e22b0)) // GetStackFloat
                return;
        L1e22b0:
            f[21] = f[0];
        }
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1e22c8)) // sceVu0CopyVector
            return;
    L1e22c8:
        r[2].ud[0] = 0x3510;
        r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e22f8))
            return;
    L1e22f8:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x1e2320))
            return;
    L1e2320:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x291830;
        r[3].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1218a8, 0x1e2340)) // sceVu0UnitMatrix
            return;
    L1e2340:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        f[12] = word(call, call.sp() + 0x74);
        if (call.callGuest(8, 0x121a98, 0x1e2354)) // sceVu0RotMatrixY
            return;
    L1e2354:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6] = r[4];
        if (call.callGuest(8, 0x121588, 0x1e2368)) // sceVu0ApplyMatrix
            return;
    L1e2368:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1e2378)) // sceVu0Normalize
            return;
    L1e2378:
        f[1] = word(call, call.sp() + 0x60);
        f[0] = word(call, call.sp() + 0x80);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x90) = f[0];
        f[1] = word(call, call.sp() + 0x68);
        f[0] = word(call, call.sp() + 0x88);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x98) = f[0];
        word(call, call.sp() + 0x94) = 0;
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1e23b4)) // sceVu0Normalize
            return;
    L1e23b4:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121620, 0x1e23c4)) // sceVu0InnerProduct
            return;
    L1e23c4:
        {
            const bool c = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(c);
            if (c)
                goto L1e23f8;
        }
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x123590, 0x1e23e4)) // DistVector
            return;
    L1e23e4:
        {
            const bool c = bozo::ps2f::lt(f[0], f[21]);
            call.leaveCondition(c);
            if (!c)
                goto L1e23f8;
        }
        r[16].ud[0] = 1;
    L1e23f8:
        r[4] = r[19];
        r[5] = r[16];
        if (call.callGuest(8, 0x1e16d0, 0x1e2408)) // SetStack
            return;
    L1e2408:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x1e2220, 0x1e225c, 0x1e22b0, 0x1e22c8, 0x1e22f8, 0x1e2320, 0x1e2340, 0x1e2354, 0x1e2368, 0x1e2378,
               0x1e23b4, 0x1e23c4, 0x1e23e4, 0x1e2408);

    // int _DEL_LOOP_SND(RS_STACKDATA *, int): the monster script's DEL_LOOP_SND.
    DC_ROUTINE(0x1e47b0, "_DEL_LOOP_SND__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[4].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x10a4) = r[3].uw[0];
        r[2].ud[0] = 1;
        return;
    }

    // int _DEL_REFERENCE(RS_STACKDATA *, int): the monster script's DEL_REFERENCE.
    DC_ROUTINE(0x1e6630, "_DEL_REFERENCE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e6640: goto L1e6640;
        case 0x1e6678: goto L1e6678;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1e1640, 0x1e6640)) // GetStackInt
            return;
    L1e6640:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
        if (r[4].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            if (call.callGuest(8, 0x1281a0, 0x1e6678)) // C::DeleteReference
                return;
        L1e6678:
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e6630, 0x1e6640, 0x1e6678);

    // int _GET_COL_HIT_ID(RS_STACKDATA *, int): the monster script's GET_COL_HIT_ID.
    DC_ROUTINE(0x1e48a0, "_GET_COL_HIT_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e48dc: goto L1e48dc;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x50000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] + 0x5750));
        if (call.callGuest(8, 0x1e16d0, 0x1e48dc)) // SetStack
            return;
    L1e48dc:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e48a0, 0x1e48dc);

    // int _GET_DIRECTION(RS_STACKDATA *, int): the monster script's GET_DIRECTION.
    DC_ROUTINE(0x1e2640, "_GET_DIRECTION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e268c: goto L1e268c;
        case 0x1e26a8: goto L1e26a8;
        case 0x1e2728: goto L1e2728;
        case 0x1e273c: goto L1e273c;
        case 0x1e2750: goto L1e2750;
        case 0x1e2768: goto L1e2768;
        case 0x1e277c: goto L1e277c;
        case 0x1e2790: goto L1e2790;
        case 0x1e27a0: goto L1e27a0;
        default: break;
        }
        call.open(0xd0, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x1e268c))
            return;
    L1e268c:
        r[2].ud[0] = 4;
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e26a8)) // GetStackFloat
                return;
        L1e26a8:
            r[2].ud[0] = sx(call.sp() + 0x34);
            f[2] = word(call, r[2].uw[0]);
            f[1] = gpWord(call, -0x7e88);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            f[1] = bozo::fadd(call.ctx, f[2], f[0]);
            word(call, r[2].uw[0]) = f[1];
            f[0] = gpWord(call, -0x7f50);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1e26e4;
            }
            f[1] = word(call, r[2].uw[0]);
            f[0] = gpWord(call, -0x7e78);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[2].uw[0]) = f[0];
        L1e26e4:
            f[1] = word(call, r[2].uw[0]);
            f[0] = gpWord(call, -0x7e74);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1e2708;
            }
            f[0] = gpWord(call, -0x7e70);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[2].uw[0]) = f[0];
        }
    L1e2708:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x291840;
        r[3].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1218a8, 0x1e2728)) // sceVu0UnitMatrix
            return;
    L1e2728:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0x80);
        f[12] = word(call, call.sp() + 0x34);
        if (call.callGuest(8, 0x121a98, 0x1e273c)) // sceVu0RotMatrixY
            return;
    L1e273c:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[4];
        if (call.callGuest(8, 0x121588, 0x1e2750)) // sceVu0ApplyMatrix
            return;
    L1e2750:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1e2768)) // sceVu0Normalize
            return;
    L1e2768:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0xc0);
        if (call.callGuest(8, 0x1e16f0, 0x1e277c)) // SetStack
            return;
    L1e277c:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0xc4);
        if (call.callGuest(8, 0x1e16f0, 0x1e2790)) // SetStack
            return;
    L1e2790:
        r[4] = r[17];
        f[12] = word(call, call.sp() + 0xc8);
        if (call.callGuest(8, 0x1e16f0, 0x1e27a0)) // SetStack
            return;
    L1e27a0:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1e2640, 0x1e268c, 0x1e26a8, 0x1e2728, 0x1e273c, 0x1e2750, 0x1e2768, 0x1e277c, 0x1e2790, 0x1e27a0);

    // int _GET_DISTANCE(RS_STACKDATA *, int): the monster script's GET_DISTANCE.
    DC_ROUTINE(0x1e1d00, "_GET_DISTANCE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e1d4c: goto L1e1d4c;
        case 0x1e1d6c: goto L1e1d6c;
        case 0x1e1d84: goto L1e1d84;
        case 0x1e1d98: goto L1e1d98;
        case 0x1e1dac: goto L1e1dac;
        case 0x1e1dc0: goto L1e1dc0;
        case 0x1e1dd0: goto L1e1dd0;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e1d4c))
            return;
    L1e1d4c:
        r[2].ud[0] = 1;
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x1e1d6c)) // sceVu0CopyVector
                return;
        L1e1d6c:
        }
        else
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e1d84)) // GetStackFloat
                return;
        L1e1d84:
            word(call, call.sp() + 0x40) = f[0];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e1d98)) // GetStackFloat
                return;
        L1e1d98:
            word(call, call.sp() + 0x44) = f[0];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e1dac)) // GetStackFloat
                return;
        L1e1dac:
            word(call, call.sp() + 0x48) = f[0];
        }
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x123590, 0x1e1dc0)) // DistVector
            return;
    L1e1dc0:
        r[4] = r[17];
        f[12] = f[0];
        if (call.callGuest(8, 0x1e16f0, 0x1e1dd0)) // SetStack
            return;
    L1e1dd0:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1e1d00, 0x1e1d4c, 0x1e1d6c, 0x1e1d84, 0x1e1d98, 0x1e1dac, 0x1e1dc0, 0x1e1dd0);

    // int _GET_MONSTOR_FRM(RS_STACKDATA *, int): the monster script's GET_MONSTOR_FRM.
    DC_ROUTINE(0x1e49c0, "_GET_MONSTOR_FRM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e49d8: goto L1e49d8;
        case 0x1e4a00: goto L1e4a00;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e49d8)) // GetStackInt
            return;
    L1e49d8:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[12] = word(call, r[1].uw[0] - 0x40);
        r[4] = r[16];
        if (call.callGuest(8, 0x1e16f0, 0x1e4a00)) // SetStack
            return;
    L1e4a00:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e49c0, 0x1e49d8, 0x1e4a00);

    // int _GET_MONSTOR_POS(RS_STACKDATA *, int): the monster script's GET_MONSTOR_POS.
    DC_ROUTINE(0x1e4920, "_GET_MONSTOR_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e4938: goto L1e4938;
        case 0x1e4968: goto L1e4968;
        case 0x1e497c: goto L1e497c;
        case 0x1e4990: goto L1e4990;
        case 0x1e49a0: goto L1e49a0;
        default: break;
        }
        call.open(0x30, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e4938)) // GetStackInt
            return;
    L1e4938:
        r[3].ud[0] = 0x3510;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e4968))
            return;
    L1e4968:
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x20);
        if (call.callGuest(8, 0x1e16f0, 0x1e497c)) // SetStack
            return;
    L1e497c:
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x24);
        if (call.callGuest(8, 0x1e16f0, 0x1e4990)) // SetStack
            return;
    L1e4990:
        r[4] = r[16];
        f[12] = word(call, call.sp() + 0x28);
        if (call.callGuest(8, 0x1e16f0, 0x1e49a0)) // SetStack
            return;
    L1e49a0:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e4920, 0x1e4938, 0x1e4968, 0x1e497c, 0x1e4990, 0x1e49a0);

    // int _GET_MONSTOR_VECTOR(RS_STACKDATA *, int): the monster script's GET_MONSTOR_VECTOR.
    DC_ROUTINE(0x1e5870, "_GET_MONSTOR_VECTOR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1e589c: goto L1e589c;
        case 0x1e58d0: goto L1e58d0;
        case 0x1e58e0: goto L1e58e0;
        case 0x1e58f4: goto L1e58f4;
        case 0x1e590c: goto L1e590c;
        case 0x1e5938: goto L1e5938;
        case 0x1e59e4: goto L1e59e4;
        case 0x1e59fc: goto L1e59fc;
        case 0x1e5a10: goto L1e5a10;
        case 0x1e5a24: goto L1e5a24;
        case 0x1e5a38: goto L1e5a38;
        case 0x1e5a4c: goto L1e5a4c;
        case 0x1e5a5c: goto L1e5a5c;
        default: break;
        }
        call.open(0x100, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e589c)) // GetStackInt
            return;
    L1e589c:
        f[20] = 0;
        r[3].ud[0] = 0x3510;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e58d0))
            return;
    L1e58d0:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e58e0)) // GetStackFloat
            return;
    L1e58e0:
        word(call, call.sp() + 0x60) = f[0];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e58f4)) // GetStackFloat
            return;
    L1e58f4:
        r[16].ud[0] = sx(call.sp() + 0x64);
        word(call, r[16].uw[0]) = f[0];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e590c)) // GetStackFloat
            return;
    L1e590c:
        r[17].ud[0] = sx(call.sp() + 0x68);
        word(call, r[17].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[2].ud[0] = 8;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e5938)) // GetStackFloat
                return;
        L1e5938:
            f[20] = f[0];
            r[2].ud[0] = 0x43340000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1e5968;
            }
            r[2].ud[0] = 0x43b40000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fsub(call.ctx, f[20], f[0]);
        L1e5968:
            f[0] = gpWord(call, -0x7e88);
            f[20] = bozo::fmul(call.ctx, f[0], f[20]);
            f[0] = gpWord(call, -0x7ea8);
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1e5988;
            }
            f[20] = bozo::fsub(call.ctx, f[20], f[0]);
        L1e5988:
            f[0] = gpWord(call, -0x7e84);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1e59a4;
            }
            f[0] = gpWord(call, -0x7e80);
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        }
    L1e59a4:
        f[1] = word(call, call.sp() + 0x60);
        f[0] = word(call, call.sp() + 0x70);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x60) = f[0];
        f[1] = word(call, r[16].uw[0]);
        f[0] = word(call, call.sp() + 0x74);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0]) = f[0];
        f[1] = word(call, r[17].uw[0]);
        f[0] = word(call, call.sp() + 0x78);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1e59e4)) // sceVu0Normalize
            return;
    L1e59e4:
        r[2].ud[0] = 8;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x1218a8, 0x1e59fc)) // sceVu0UnitMatrix
                return;
        L1e59fc:
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            f[12] = f[20];
            if (call.callGuest(8, 0x121a98, 0x1e5a10)) // sceVu0RotMatrixY
                return;
        L1e5a10:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[6] = r[4];
            if (call.callGuest(8, 0x121588, 0x1e5a24)) // sceVu0ApplyMatrix
                return;
        }
    L1e5a24:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x60);
        if (call.callGuest(8, 0x1e16f0, 0x1e5a38)) // SetStack
            return;
    L1e5a38:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, r[16].uw[0]);
        if (call.callGuest(8, 0x1e16f0, 0x1e5a4c)) // SetStack
            return;
    L1e5a4c:
        r[4] = r[19];
        f[12] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x1e16f0, 0x1e5a5c)) // SetStack
            return;
    L1e5a5c:
        r[2].ud[0] = 1;
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1e5870, 0x1e589c, 0x1e58d0, 0x1e58e0, 0x1e58f4, 0x1e590c, 0x1e5938, 0x1e59e4, 0x1e59fc, 0x1e5a10,
               0x1e5a24, 0x1e5a38, 0x1e5a4c, 0x1e5a5c);

    // int _GET_MOTION_FRM(RS_STACKDATA *, int): the monster script's GET_MOTION_FRM.
    DC_ROUTINE(0x1e1c60, "_GET_MOTION_FRM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e1c90: goto L1e1c90;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[12] = word(call, r[1].uw[0] - 0x40);
        if (call.callGuest(8, 0x1e16f0, 0x1e1c90)) // SetStack
            return;
    L1e1c90:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e1c60, 0x1e1c90);

    // int _GET_NEAR_MONSTER(RS_STACKDATA *, int): the monster script's GET_NEAR_MONSTER.
    DC_ROUTINE(0x1e5e20, "_GET_NEAR_MONSTER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1e5e84: goto L1e5e84;
        case 0x1e5ef8: goto L1e5ef8;
        case 0x1e5f08: goto L1e5f08;
        case 0x1e5f2c: goto L1e5f2c;
        case 0x1e5e90: goto L1e5e90;
        case 0x1e5f58: goto L1e5f58;
        case 0x1e5f6c: goto L1e5f6c;
        case 0x1e5f80: goto L1e5f80;
        case 0x1e5f90: goto L1e5f90;
        default: break;
        }
        call.open(0x90, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[18].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[3].uw[0]));
        r[2].ud[0] = 0x43700000;
        f[20] = r[2].uw[0];
        r[16].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e5e84))
            return;
    L1e5e84:
        r[17] = {};
        goto L1e5f38;
    L1e5e90:
        if (r[17].ud[0] != r[18].ud[0])
        {
            r[5].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x3510;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0x70);
                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1e5ef8))
                    return;
            L1e5ef8:
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x123590, 0x1e5f08)) // DistVector
                    return;
            L1e5f08:
                f[21] = f[0];
                {
                    const bool c = bozo::ps2f::lt(f[21], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1e5f34;
                }
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x121830, 0x1e5f2c)) // sceVu0CopyVector
                    return;
            L1e5f2c:
                f[20] = f[21];
                r[16] = r[17];
            }
        }
    L1e5f34:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1e5f38:
        r[3].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1e5e90))
                return;
            goto L1e5e90;
        }
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x80);
        if (call.callGuest(8, 0x1e16f0, 0x1e5f58)) // SetStack
            return;
    L1e5f58:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x84);
        if (call.callGuest(8, 0x1e16f0, 0x1e5f6c)) // SetStack
            return;
    L1e5f6c:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x88);
        if (call.callGuest(8, 0x1e16f0, 0x1e5f80)) // SetStack
            return;
    L1e5f80:
        r[4] = r[19];
        r[5] = r[16];
        if (call.callGuest(8, 0x1e16d0, 0x1e5f90)) // SetStack
            return;
    L1e5f90:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1e5e20, 0x1e5e84, 0x1e5ef8, 0x1e5f08, 0x1e5f2c, 0x1e5e90, 0x1e5f58, 0x1e5f6c, 0x1e5f80, 0x1e5f90);

    // int _GET_OBJ_POS(RS_STACKDATA *, int): the monster script's GET_OBJ_POS.
    DC_ROUTINE(0x1e5240, "_GET_OBJ_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e5264: goto L1e5264;
        case 0x1e528c: goto L1e528c;
        case 0x1e52a0: goto L1e52a0;
        case 0x1e52b4: goto L1e52b4;
        case 0x1e52c8: goto L1e52c8;
        case 0x1e52dc: goto L1e52dc;
        case 0x1e52ec: goto L1e52ec;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e16c0, 0x1e5264)) // GetStackString
            return;
    L1e5264:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = 0x3510;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
        r[5] = r[2];
        if (call.callGuest(8, 0x128700, 0x1e528c)) // CFrame::SearchFrame
            return;
    L1e528c:
        r[17] = r[2];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(r[17].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1e52a0)) // sceVu0CopyVector
            return;
    L1e52a0:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x128d60, 0x1e52b4)) // CFrame::GetWorldPosition
            return;
    L1e52b4:
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x40);
        if (call.callGuest(8, 0x1e16f0, 0x1e52c8)) // SetStack
            return;
    L1e52c8:
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x44);
        if (call.callGuest(8, 0x1e16f0, 0x1e52dc)) // SetStack
            return;
    L1e52dc:
        r[4] = r[16];
        f[12] = word(call, call.sp() + 0x48);
        if (call.callGuest(8, 0x1e16f0, 0x1e52ec)) // SetStack
            return;
    L1e52ec:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1e5240, 0x1e5264, 0x1e528c, 0x1e52a0, 0x1e52b4, 0x1e52c8, 0x1e52dc, 0x1e52ec);

    // int _GET_POSITION(RS_STACKDATA *, int): the monster script's GET_POSITION.
    DC_ROUTINE(0x1e1df0, "_GET_POSITION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e1e18: goto L1e1e18;
        case 0x1e1e24: goto L1e1e24;
        case 0x1e1e64: goto L1e1e64;
        case 0x1e1e84: goto L1e1e84;
        case 0x1e1e98: goto L1e1e98;
        case 0x1e1eac: goto L1e1eac;
        case 0x1e1ebc: goto L1e1ebc;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[18].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e1e18)) // GetStackFloat
            return;
    L1e1e18:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x1e1e24)) // fptosi
            return;
    L1e1e24:
        r[16] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x3510;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x1e1e64))
                return;
        }
    L1e1e64:
        r[2].ud[0] = sx(0xfffffffe);
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x1e1e84)) // sceVu0CopyVector
                return;
        }
    L1e1e84:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x40);
        if (call.callGuest(8, 0x1e16f0, 0x1e1e98)) // SetStack
            return;
    L1e1e98:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x44);
        if (call.callGuest(8, 0x1e16f0, 0x1e1eac)) // SetStack
            return;
    L1e1eac:
        r[4] = r[17];
        f[12] = word(call, call.sp() + 0x48);
        if (call.callGuest(8, 0x1e16f0, 0x1e1ebc)) // SetStack
            return;
    L1e1ebc:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1e1df0, 0x1e1e18, 0x1e1e24, 0x1e1e64, 0x1e1e84, 0x1e1e98, 0x1e1eac, 0x1e1ebc);

    // int _GET_SCRIPT_ID(RS_STACKDATA *, int): the monster script's GET_SCRIPT_ID.
    DC_ROUTINE(0x1e48f0, "_GET_SCRIPT_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e4908: goto L1e4908;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e16d0, 0x1e4908)) // SetStack
            return;
    L1e4908:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e48f0, 0x1e4908);

    // int _GET_STATUS_BIN2(RS_STACKDATA *, int): the monster script's GET_STATUS_BIN2.
    DC_ROUTINE(0x1e5d60, "_GET_STATUS_BIN2__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e5da4: goto L1e5da4;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe3e0;
        r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        word(call, r[2].uw[0]) = r[5].uw[0];
        if (call.callGuest(8, 0x1e16d0, 0x1e5da4)) // SetStack
            return;
    L1e5da4:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e5d60, 0x1e5da4);

    // int _GET_VECTOR(RS_STACKDATA *, int): the monster script's GET_VECTOR.
    DC_ROUTINE(0x1e2430, "_GET_VECTOR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1e248c: goto L1e248c;
        case 0x1e249c: goto L1e249c;
        case 0x1e24b0: goto L1e24b0;
        case 0x1e24c8: goto L1e24c8;
        case 0x1e24f4: goto L1e24f4;
        case 0x1e25a0: goto L1e25a0;
        case 0x1e25b8: goto L1e25b8;
        case 0x1e25cc: goto L1e25cc;
        case 0x1e25e0: goto L1e25e0;
        case 0x1e25f4: goto L1e25f4;
        case 0x1e2608: goto L1e2608;
        case 0x1e2618: goto L1e2618;
        default: break;
        }
        call.open(0x100, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        f[20] = 0;
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e248c))
            return;
    L1e248c:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e249c)) // GetStackFloat
            return;
    L1e249c:
        word(call, call.sp() + 0x60) = f[0];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e24b0)) // GetStackFloat
            return;
    L1e24b0:
        r[16].ud[0] = sx(call.sp() + 0x64);
        word(call, r[16].uw[0]) = f[0];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e24c8)) // GetStackFloat
            return;
    L1e24c8:
        r[17].ud[0] = sx(call.sp() + 0x68);
        word(call, r[17].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[2].ud[0] = 7;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e24f4)) // GetStackFloat
                return;
        L1e24f4:
            f[20] = f[0];
            r[2].ud[0] = 0x43340000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1e2524;
            }
            r[2].ud[0] = 0x43b40000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fsub(call.ctx, f[20], f[0]);
        L1e2524:
            f[0] = gpWord(call, -0x7e88);
            f[20] = bozo::fmul(call.ctx, f[0], f[20]);
            f[0] = gpWord(call, -0x7e70);
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1e2544;
            }
            f[20] = bozo::fsub(call.ctx, f[20], f[0]);
        L1e2544:
            f[0] = gpWord(call, -0x7e6c);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1e2560;
            }
            f[0] = gpWord(call, -0x7e68);
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        }
    L1e2560:
        f[1] = word(call, call.sp() + 0x60);
        f[0] = word(call, call.sp() + 0x70);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x60) = f[0];
        f[1] = word(call, r[16].uw[0]);
        f[0] = word(call, call.sp() + 0x74);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0]) = f[0];
        f[1] = word(call, r[17].uw[0]);
        f[0] = word(call, call.sp() + 0x78);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1e25a0)) // sceVu0Normalize
            return;
    L1e25a0:
        r[2].ud[0] = 7;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x1218a8, 0x1e25b8)) // sceVu0UnitMatrix
                return;
        L1e25b8:
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            f[12] = f[20];
            if (call.callGuest(8, 0x121a98, 0x1e25cc)) // sceVu0RotMatrixY
                return;
        L1e25cc:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[6] = r[4];
            if (call.callGuest(8, 0x121588, 0x1e25e0)) // sceVu0ApplyMatrix
                return;
        }
    L1e25e0:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x60);
        if (call.callGuest(8, 0x1e16f0, 0x1e25f4)) // SetStack
            return;
    L1e25f4:
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, r[16].uw[0]);
        if (call.callGuest(8, 0x1e16f0, 0x1e2608)) // SetStack
            return;
    L1e2608:
        r[4] = r[19];
        f[12] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x1e16f0, 0x1e2618)) // SetStack
            return;
    L1e2618:
        r[2].ud[0] = 1;
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1e2430, 0x1e248c, 0x1e249c, 0x1e24b0, 0x1e24c8, 0x1e24f4, 0x1e25a0, 0x1e25b8, 0x1e25cc, 0x1e25e0,
               0x1e25f4, 0x1e2608, 0x1e2618);

    // int _LOOKAT(RS_STACKDATA *, int): the monster script's LOOKAT.
    DC_ROUTINE(0x1e5480, "_LOOKAT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e54a8: goto L1e54a8;
        case 0x1e54e0: goto L1e54e0;
        case 0x1e5504: goto L1e5504;
        case 0x1e5524: goto L1e5524;
        case 0x1e5534: goto L1e5534;
        case 0x1e5564: goto L1e5564;
        case 0x1e558c: goto L1e558c;
        case 0x1e55b0: goto L1e55b0;
        case 0x1e55d4: goto L1e55d4;
        case 0x1e55ec: goto L1e55ec;
        case 0x1e5604: goto L1e5604;
        case 0x1e5618: goto L1e5618;
        case 0x1e5628: goto L1e5628;
        case 0x1e5638: goto L1e5638;
        case 0x1e5648: goto L1e5648;
        case 0x1e5668: goto L1e5668;
        case 0x1e5684: goto L1e5684;
        case 0x1e569c: goto L1e569c;
        case 0x1e56b0: goto L1e56b0;
        case 0x1e56c0: goto L1e56c0;
        case 0x1e56d0: goto L1e56d0;
        case 0x1e56e0: goto L1e56e0;
        case 0x1e5700: goto L1e5700;
        case 0x1e571c: goto L1e571c;
        case 0x1e5734: goto L1e5734;
        case 0x1e5748: goto L1e5748;
        case 0x1e5758: goto L1e5758;
        case 0x1e5768: goto L1e5768;
        case 0x1e5778: goto L1e5778;
        case 0x1e5798: goto L1e5798;
        default: break;
        }
        call.open(0xe0, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[17].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[5].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e54a8)) // GetStackFloat
            return;
    L1e54a8:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bc0) = f[0];
        r[4] = r[5];
        r[5].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e54e0)) // GetStackFloat
            return;
    L1e54e0:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bbc) = f[0];
        r[4] = r[5];
        r[5].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e5504)) // GetStackFloat
            return;
    L1e5504:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb8) = f[0];
        r[4] = r[5];
        if (call.callGuest(8, 0x1e1640, 0x1e5524)) // GetStackInt
            return;
    L1e5524:
        r[16] = r[2];
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1218a8, 0x1e5534)) // sceVu0UnitMatrix
            return;
    L1e5534:
        r[2].ud[0] = 0x3510;
        r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e5564))
            return;
    L1e5564:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x1e558c))
            return;
    L1e558c:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(r[2].uw[0] + 0x1d0);
        if (call.callGuest(8, 0x121840, 0x1e55b0)) // sceVu0CopyMatrix
            return;
    L1e55b0:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe440;
        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1217b8, 0x1e55d4)) // sceVu0SubVector
            return;
    L1e55d4:
        if (r[16].ud[0] == 0)
        {
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x121648, 0x1e55ec)) // sceVu0Normalize
                return;
        L1e55ec:
            r[18].ud[0] = sx(call.sp() + 0x70);
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6] = r[18];
            if (call.callGuest(8, 0x121600, 0x1e5604)) // sceVu0OuterProduct
                return;
        L1e5604:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x121600, 0x1e5618)) // sceVu0OuterProduct
                return;
        L1e5618:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x121830, 0x1e5628)) // sceVu0CopyVector
                return;
        L1e5628:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x121830, 0x1e5638)) // sceVu0CopyVector
                return;
        L1e5638:
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x121830, 0x1e5648)) // sceVu0CopyVector
                return;
        L1e5648:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x128560, 0x1e5668)) // C::SetTransMatrix
                return;
        }
    L1e5668:
        r[2].ud[0] = 1;
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x121648, 0x1e5684)) // sceVu0Normalize
                return;
        L1e5684:
            r[18].ud[0] = sx(call.sp() + 0x80);
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6] = r[18];
            if (call.callGuest(8, 0x121600, 0x1e569c)) // sceVu0OuterProduct
                return;
        L1e569c:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6] = r[4];
            if (call.callGuest(8, 0x121600, 0x1e56b0)) // sceVu0OuterProduct
                return;
        L1e56b0:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x121830, 0x1e56c0)) // sceVu0CopyVector
                return;
        L1e56c0:
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x121830, 0x1e56d0)) // sceVu0CopyVector
                return;
        L1e56d0:
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x121830, 0x1e56e0)) // sceVu0CopyVector
                return;
        L1e56e0:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x128560, 0x1e5700)) // C::SetTransMatrix
                return;
        }
    L1e5700:
        r[2].ud[0] = 2;
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x121648, 0x1e571c)) // sceVu0Normalize
                return;
        L1e571c:
            r[16].ud[0] = sx(call.sp() + 0x70);
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            r[6] = r[16];
            if (call.callGuest(8, 0x121600, 0x1e5734)) // sceVu0OuterProduct
                return;
        L1e5734:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x121600, 0x1e5748)) // sceVu0OuterProduct
                return;
        L1e5748:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x121830, 0x1e5758)) // sceVu0CopyVector
                return;
        L1e5758:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x121830, 0x1e5768)) // sceVu0CopyVector
                return;
        L1e5768:
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x121830, 0x1e5778)) // sceVu0CopyVector
                return;
        L1e5778:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x128560, 0x1e5798)) // C::SetTransMatrix
                return;
        }
    L1e5798:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1e5480, 0x1e54a8, 0x1e54e0, 0x1e5504, 0x1e5524, 0x1e5534, 0x1e5564, 0x1e558c, 0x1e55b0, 0x1e55d4,
               0x1e55ec, 0x1e5604, 0x1e5618, 0x1e5628, 0x1e5638, 0x1e5648, 0x1e5668, 0x1e5684, 0x1e569c, 0x1e56b0,
               0x1e56c0, 0x1e56d0, 0x1e56e0, 0x1e5700, 0x1e571c, 0x1e5734, 0x1e5748, 0x1e5758, 0x1e5768, 0x1e5778,
               0x1e5798);

    // int _POP_IGLOBAL(RS_STACKDATA *, int): the monster script's POP_IGLOBAL.
    DC_ROUTINE(0x1e6460, "_POP_IGLOBAL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e6484: goto L1e6484;
        case 0x1e64cc: goto L1e64cc;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e6484)) // GetStackInt
            return;
    L1e6484:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1e64a4;
        }
        r[2] = {};
        goto L1e64d0;
    L1e64a4:
        r[4] = r[17];
        r[5].ud[0] = sx(r[16].uw[0] << 5);
        r[3].ud[0] = 0x1d90000;
        r[3].ud[0] = 0x1d8fa80;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x1e16d0, 0x1e64cc)) // SetStack
            return;
    L1e64cc:
        r[2].ud[0] = 1;
    L1e64d0:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e6460, 0x1e6484, 0x1e64cc);

    // int _PUSH_IGLOBAL(RS_STACKDATA *, int): the monster script's PUSH_IGLOBAL.
    DC_ROUTINE(0x1e63c0, "_PUSH_IGLOBAL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e63e8: goto L1e63e8;
        case 0x1e6418: goto L1e6418;
        default: break;
        }
        call.open(0x40, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[17].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e63e8)) // GetStackInt
            return;
    L1e63e8:
        r[16] = r[2];
        if (sd(r[16].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1e640c;
        }
        r[2] = {};
        goto L1e6438;
    L1e640c:
        r[4] = r[18];
        if (call.callGuest(8, 0x1e1640, 0x1e6418)) // GetStackInt
            return;
    L1e6418:
        r[4].ud[0] = sx(r[17].uw[0] << 5);
        r[3].ud[0] = 0x1d90000;
        r[3].ud[0] = 0x1d8fa80;
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 1;
    L1e6438:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1e63c0, 0x1e63e8, 0x1e6418);

    // int _RUN_SCRIPT(RS_STACKDATA *, int): the monster script's RUN_SCRIPT.
    DC_ROUTINE(0x1e2eb0, "_RUN_SCRIPT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e2ec0: goto L1e2ec0;
        case 0x1e2ed8: goto L1e2ed8;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1e1640, 0x1e2ec0)) // GetStackInt
            return;
    L1e2ec0:
        r[3].ud[0] = sx(w.nowMonstorUnit);
        DC_FIELD(CMonstorUnit, pendingEvent, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d038;
        if (call.callGuest(8, 0x104698, 0x1e2ed8)) // printf
            return;
    L1e2ed8:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e2eb0, 0x1e2ec0, 0x1e2ed8);

    // int _SET_BIN2(RS_STACKDATA *, int): the monster script's SET_BIN2.
    DC_ROUTINE(0x1e5b20, "_SET_BIN2__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e5b3c: goto L1e5b3c;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1640, 0x1e5b3c)) // GetStackInt
            return;
    L1e5b3c:
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1c20) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e5b20, 0x1e5b3c);

    // int _SET_COLLISION_WIDTH(RS_STACKDATA *, int): the monster script's SET_COLLISION_WIDTH.
    DC_ROUTINE(0x1e5dc0, "_SET_COLLISION_WIDTH__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e5dd8: goto L1e5dd8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1690, 0x1e5dd8)) // GetStackFloat
            return;
    L1e5dd8:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1be8) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e5dc0, 0x1e5dd8);

    // int _SET_DMG_COL(RS_STACKDATA *, int): the monster script's SET_DMG_COL.
    DC_ROUTINE(0x1e3db0, "_SET_DMG_COL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1e3de4: goto L1e3de4;
        case 0x1e3df8: goto L1e3df8;
        case 0x1e3e0c: goto L1e3e0c;
        case 0x1e3e1c: goto L1e3e1c;
        case 0x1e3e80: goto L1e3e80;
        case 0x1e3f5c: goto L1e3f5c;
        case 0x1e3e34: goto L1e3e34;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e16c0, 0x1e3de4)) // GetStackString
            return;
    L1e3de4:
        r[16] = r[2];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e3df8)) // GetStackFloat
            return;
    L1e3df8:
        f[20] = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e3e0c)) // GetStackFloat
            return;
    L1e3e0c:
        f[21] = f[0];
        r[4] = r[3];
        if (call.callGuest(8, 0x1e1690, 0x1e3e1c)) // GetStackFloat
            return;
    L1e3e1c:
        f[22] = f[0];
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[18].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[3].uw[0]));
        r[17] = {};
        goto L1e3f84;
    L1e3e34:
        r[2].ud[0] = 0x350;
        r[20].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
        r[19].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x59b0));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
            r[5] = r[16];
            if (call.callGuest(8, 0x128700, 0x1e3e80)) // CFrame::SearchFrame
                return;
        L1e3e80:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 1;
                r[3].ud[0] = sx(w.nowMonstorUnit);
                r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x59b0) = r[4].uw[0];
                r[3].ud[0] = sx(w.nowMonstorUnit);
                r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x5bb0) = r[2].uw[0];
                r[2].ud[0] = sx(w.nowMonstorUnit);
                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x5b70) = f[20];
                r[2].ud[0] = sx(w.nowMonstorUnit);
                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x5a30) = f[21];
                r[2].ud[0] = sx(w.nowMonstorUnit);
                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x59f0) = f[22];
                r[2].ud[0] = sx(w.nowMonstorUnit);
                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x5970) = r[17].uw[0];
                goto L1e3f90;
            }
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d0b0;
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1c14));
            r[6] = r[16];
            if (call.callGuest(8, 0x104698, 0x1e3f5c)) // printf
                return;
        L1e3f5c:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x5970) = r[3].uw[0];
            r[2].ud[0] = 1;
        }
        else
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1e3f84:
            r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e3e34))
                    return;
                goto L1e3e34;
            }
        L1e3f90:
            r[2].ud[0] = 1;
        }
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1e3db0, 0x1e3de4, 0x1e3df8, 0x1e3e0c, 0x1e3e1c, 0x1e3e80, 0x1e3f5c, 0x1e3e34);

    // int _SET_DMG_PARA(RS_STACKDATA *, int): the monster script's SET_DMG_PARA.
    DC_ROUTINE(0x1e3fd0, "_SET_DMG_PARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1e4024: goto L1e4024;
        case 0x1e4050: goto L1e4050;
        case 0x1e4078: goto L1e4078;
        case 0x1e40e4: goto L1e40e4;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[2].ud[0] = 0x350;
        r[16].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[17].ud[0] = sx(word(call, r[1].uw[0] - 0x5970));
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] != r[2].ud[0])
        {
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1640, 0x1e4024)) // GetStackInt
                return;
        L1e4024:
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x5b30) = r[2].uw[0];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1640, 0x1e4050)) // GetStackInt
                return;
        L1e4050:
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x5a70) = r[2].uw[0];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1640, 0x1e4078)) // GetStackInt
                return;
        L1e4078:
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x5af0) = r[2].uw[0];
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x5ab0) = 0;
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x5af0));
            r[2].ud[0] = 3;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 4;
                if (r[18].ud[0] == r[2].ud[0])
                {
                    r[4] = r[19];
                    if (call.callGuest(8, 0x1e1690, 0x1e40e4)) // GetStackFloat
                        return;
                L1e40e4:
                    r[2].ud[0] = sx(w.nowMonstorUnit);
                    r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x5ab0) = f[0];
                }
            }
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1e3fd0, 0x1e4024, 0x1e4050, 0x1e4078, 0x1e40e4);

    // int _SET_GRAVITY(RS_STACKDATA *, int): the monster script's SET_GRAVITY.
    DC_ROUTINE(0x1e6050, "_SET_GRAVITY__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e606c: goto L1e606c;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1640, 0x1e606c)) // GetStackInt
            return;
    L1e606c:
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b5a) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e6050, 0x1e606c);

    // int _SET_GUARD_FRAME(RS_STACKDATA *, int): the monster script's SET_GUARD_FRAME.
    DC_ROUTINE(0x1e60b0, "_SET_GUARD_FRAME__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e60d8: goto L1e60d8;
        case 0x1e60e4: goto L1e60e4;
        case 0x1e60f4: goto L1e60f4;
        case 0x1e6100: goto L1e6100;
        case 0x1e6110: goto L1e6110;
        default: break;
        }
        call.open(0x40, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[17].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e60d8)) // GetStackFloat
            return;
    L1e60d8:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x1e60e4)) // fptosi
            return;
    L1e60e4:
        r[16] = r[2];
        r[4] = r[18];
        if (call.callGuest(8, 0x1e1690, 0x1e60f4)) // GetStackFloat
            return;
    L1e60f4:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x1e6100)) // fptosi
            return;
    L1e6100:
        r[6].ud[0] = sx(0xffffffff);
        r[5] = {};
        goto L1e6148;
    L1e6110:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[17].uw[0] << 5);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] + 0x550)));
        if (r[3].ud[0] == 0)
        {
            r[6] = r[5];
        }
        else
        {
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1e6148:
            r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e6110))
                    return;
                goto L1e6110;
            }
        }
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[5].ud[0] = 1;
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[7].ud[0] = sx(r[17].uw[0] << 5);
            r[4].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] + 0x550) = static_cast<uint16_t>(r[5].uw[0]);
            f[0] = r[16].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x558) = f[0];
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x564) = f[0];
            r[2] = r[5];
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1e60b0, 0x1e60d8, 0x1e60e4, 0x1e60f4, 0x1e6100, 0x1e6110);

    // int _SET_LOCKON_DIST(RS_STACKDATA *, int): the monster script's SET_LOCKON_DIST.
    DC_ROUTINE(0x1e4d10, "_SET_LOCKON_DIST__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e4d28: goto L1e4d28;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1690, 0x1e4d28)) // GetStackFloat
            return;
    L1e4d28:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b18) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e4d10, 0x1e4d28);

    // int _SET_LOCKON_SW(RS_STACKDATA *, int): the monster script's SET_LOCKON_SW.
    DC_ROUTINE(0x1e4d70, "_SET_LOCKON_SW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e4d8c: goto L1e4d8c;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1640, 0x1e4d8c)) // GetStackInt
            return;
    L1e4d8c:
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b14) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e4d70, 0x1e4d8c);

    // int _SET_LOOP_SND(RS_STACKDATA *, int): the monster script's SET_LOOP_SND.
    DC_ROUTINE(0x1e4670, "_SET_LOOP_SND__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e4694: goto L1e4694;
        case 0x1e46c4: goto L1e46c4;
        case 0x1e46e8: goto L1e46e8;
        case 0x1e4708: goto L1e4708;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e4694)) // GetStackFloat
            return;
    L1e4694:
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[5].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x10b0) = f[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e46c4)) // GetStackFloat
            return;
    L1e46c4:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x10ac) = f[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e46e8)) // GetStackInt
            return;
    L1e46e8:
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x10a8) = r[2].uw[0];
        r[4] = r[17];
        if (call.callGuest(8, 0x1e1640, 0x1e4708)) // GetStackInt
            return;
    L1e4708:
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x10a4) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e4670, 0x1e4694, 0x1e46c4, 0x1e46e8, 0x1e4708);

    // int _SET_MONSTOR_ID(RS_STACKDATA *, int): the monster script's SET_MONSTOR_ID.
    DC_ROUTINE(0x1bc630, "_SET_MONSTOR_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1bc658: goto L1bc658;
        case 0x1bc67c: goto L1bc67c;
        case 0x1bc690: goto L1bc690;
        case 0x1bc6a0: goto L1bc6a0;
        case 0x1bc6bc: goto L1bc6bc;
        case 0x1bc6d0: goto L1bc6d0;
        case 0x1bc6e4: goto L1bc6e4;
        case 0x1bc6f8: goto L1bc6f8;
        case 0x1bc710: goto L1bc710;
        case 0x1bc720: goto L1bc720;
        case 0x1bc73c: goto L1bc73c;
        case 0x1bc750: goto L1bc750;
        case 0x1bc764: goto L1bc764;
        case 0x1bc778: goto L1bc778;
        case 0x1bc788: goto L1bc788;
        case 0x1bc7a0: goto L1bc7a0;
        case 0x1bc7b0: goto L1bc7b0;
        case 0x1bc7c8: goto L1bc7c8;
        default: break;
        }
        call.open(0x60, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bc658)) // GetStackInt
            return;
    L1bc658:
        r[16] = r[2];
        r[17].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 2;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1bb930, 0x1bc67c)) // GetStackInt
                return;
        L1bc67c:
            if (r[2].ud[0] != 0)
            {
                r[4] = {};
                if (call.callGuest(8, 0x1db9330, 0x1bc690)) // BtLoadMonstor
                    return;
            L1bc690:
                r[4].ud[0] = sx(w.nowMonstorUnit);
                r[5] = {};
                if (call.callGuest(8, 0x1df9f0, 0x1bc6a0)) // CMonstorUnit::CleanViewMonstor
                    return;
            }
        }
    L1bc6a0:
        r[2].ud[0] = 5;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1bb930, 0x1bc6bc)) // GetStackInt
                return;
        L1bc6bc:
            r[3] = r[2];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1bb980, 0x1bc6d0)) // GetStackFloat
                return;
        L1bc6d0:
            word(call, call.sp() + 0x50) = f[0];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1bb980, 0x1bc6e4)) // GetStackFloat
                return;
        L1bc6e4:
            word(call, call.sp() + 0x54) = f[0];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1bb980, 0x1bc6f8)) // GetStackFloat
                return;
        L1bc6f8:
            word(call, call.sp() + 0x58) = f[0];
            if (r[3].ud[0] != 0)
            {
                r[4] = {};
                if (call.callGuest(8, 0x1db9330, 0x1bc710)) // BtLoadMonstor
                    return;
            L1bc710:
                r[4].ud[0] = sx(w.nowMonstorUnit);
                r[5] = {};
                if (call.callGuest(8, 0x1df9f0, 0x1bc720)) // CMonstorUnit::CleanViewMonstor
                    return;
            }
        }
    L1bc720:
        r[2].ud[0] = 6;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1bb930, 0x1bc73c)) // GetStackInt
                return;
        L1bc73c:
            r[18] = r[2];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1bb980, 0x1bc750)) // GetStackFloat
                return;
        L1bc750:
            word(call, call.sp() + 0x50) = f[0];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1bb980, 0x1bc764)) // GetStackFloat
                return;
        L1bc764:
            word(call, call.sp() + 0x54) = f[0];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1bb980, 0x1bc778)) // GetStackFloat
                return;
        L1bc778:
            word(call, call.sp() + 0x58) = f[0];
            r[4] = r[19];
            if (call.callGuest(8, 0x1bb930, 0x1bc788)) // GetStackInt
                return;
        L1bc788:
            r[17] = r[2];
            if (r[18].ud[0] != 0)
            {
                r[4] = {};
                if (call.callGuest(8, 0x1db9330, 0x1bc7a0)) // BtLoadMonstor
                    return;
            L1bc7a0:
                r[4].ud[0] = sx(w.nowMonstorUnit);
                r[5] = {};
                if (call.callGuest(8, 0x1df9f0, 0x1bc7b0)) // CMonstorUnit::CleanViewMonstor
                    return;
            }
        }
    L1bc7b0:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x50);
        r[7] = r[17];
        if (call.callGuest(8, 0x1e02b0, 0x1bc7c8)) // CMonstorUnit::SetupViewMonstor
            return;
    L1bc7c8:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1bc630, 0x1bc658, 0x1bc67c, 0x1bc690, 0x1bc6a0, 0x1bc6bc, 0x1bc6d0, 0x1bc6e4, 0x1bc6f8, 0x1bc710,
               0x1bc720, 0x1bc73c, 0x1bc750, 0x1bc764, 0x1bc778, 0x1bc788, 0x1bc7a0, 0x1bc7b0, 0x1bc7c8);

    // int _SET_MONSTOR_LINK_MOVE(RS_STACKDATA *, int): the monster script's SET_MONSTOR_LINK_MOVE.
    DC_ROUTINE(0x1e4c00, "_SET_MONSTOR_LINK_MOVE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e4c1c: goto L1e4c1c;
        case 0x1e4c2c: goto L1e4c2c;
        case 0x1e4c80: goto L1e4c80;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e4c1c)) // GetStackInt
            return;
    L1e4c1c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1e1640, 0x1e4c2c)) // GetStackInt
            return;
    L1e4c2c:
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(r[3].uw[0] << 4);
        r[4].ud[0] = sx(r[5].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe430;
        r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe430;
        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        if (call.callGuest(8, 0x121830, 0x1e4c80)) // sceVu0CopyVector
            return;
    L1e4c80:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe450;
        r[3].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e4c00, 0x1e4c1c, 0x1e4c2c, 0x1e4c80);

    // int _SET_MONSTOR_MOTION(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOTION.
    DC_ROUTINE(0x1e4dd0, "_SET_MONSTOR_MOTION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1e4e00: goto L1e4e00;
        case 0x1e4e14: goto L1e4e14;
        case 0x1e4ec4: goto L1e4ec4;
        case 0x1e4f34: goto L1e4f34;
        case 0x1e4fc0: goto L1e4fc0;
        case 0x1e504c: goto L1e504c;
        case 0x1e505c: goto L1e505c;
        case 0x1e50e8: goto L1e50e8;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[5];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e4e00)) // GetStackInt
            return;
    L1e4e00:
        r[16] = r[2];
        r[4] = r[20];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e4e14)) // GetStackInt
            return;
    L1e4e14:
        r[17] = r[2];
        r[5].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b70) = r[5].uw[0];
        r[4].ud[0] = 0xffffffffbf800000ull;
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b40) = r[4].uw[0];
        r[2].ud[0] = 2;
        if (r[19].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[3].uw[0] + 0xc68) = r[17].uw[0];
            word(call, r[3].uw[0] + 0xc64) = 0;
            word(call, r[3].uw[0] + 0xc60) = r[4].uw[0];
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b44) = static_cast<uint16_t>(r[17].uw[0]);
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b42) = static_cast<uint16_t>(0);
            r[6] = {};
            goto L1e4ef8;
        L1e4ec4:
            r[5].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[6].uw[0] + 0x1);
            r[3].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc68) = r[17].uw[0];
            word(call, r[4].uw[0] + 0xc64) = 0;
            r[3].ud[0] = 0xffffffffbf800000ull;
            word(call, r[4].uw[0] + 0xc60) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1e4ef8:
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[18].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
            r[3].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e4ec4))
                    return;
                goto L1e4ec4;
            }
        }
        r[2].ud[0] = 3;
        if (r[19].ud[0] == r[2].ud[0])
        {
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e4f34)) // GetStackFloat
                return;
        L1e4f34:
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc68) = r[17].uw[0];
            word(call, r[4].uw[0] + 0xc64) = 0;
            r[3].ud[0] = 0xffffffffbf800000ull;
            word(call, r[4].uw[0] + 0xc60) = r[3].uw[0];
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[3].uw[0] + 0xc60) = f[0];
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b44) = static_cast<uint16_t>(r[17].uw[0]);
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b42) = static_cast<uint16_t>(0);
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b40) = f[0];
            r[5] = {};
            goto L1e5010;
        L1e4fc0:
            r[4].ud[0] = sx(r[5].uw[0] + 0x1);
            r[3].ud[0] = 0x11b0;
            r[7].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc68) = r[17].uw[0];
            word(call, r[4].uw[0] + 0xc64) = 0;
            r[3].ud[0] = 0xffffffffbf800000ull;
            word(call, r[4].uw[0] + 0xc60) = r[3].uw[0];
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[3].uw[0] + 0xc60) = f[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1e5010:
            r[6].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[18].uw[0] + r[6].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
            r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e4fc0))
                    return;
                goto L1e4fc0;
            }
        }
        r[2].ud[0] = 4;
        if (r[19].ud[0] == r[2].ud[0])
        {
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e504c)) // GetStackFloat
                return;
        L1e504c:
            f[20] = f[0];
            r[4] = r[20];
            if (call.callGuest(8, 0x1e1640, 0x1e505c)) // GetStackInt
                return;
        L1e505c:
            r[3].ud[0] = 0x3510;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[5].uw[0] + 0xc68) = r[17].uw[0];
            word(call, r[5].uw[0] + 0xc64) = r[2].uw[0];
            r[4].ud[0] = 0xffffffffbf800000ull;
            word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc60) = f[20];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[18].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b44) = static_cast<uint16_t>(r[17].uw[0]);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[18].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b42) = static_cast<uint16_t>(r[2].uw[0]);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[18].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b40) = f[20];
            r[6] = {};
            goto L1e5138;
        L1e50e8:
            r[5].ud[0] = sx(r[6].uw[0] + 0x1);
            r[4].ud[0] = 0x11b0;
            r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            r[4].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[5].uw[0] + 0xc68) = r[17].uw[0];
            word(call, r[5].uw[0] + 0xc64) = r[2].uw[0];
            r[4].ud[0] = 0xffffffffbf800000ull;
            word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc60) = f[20];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1e5138:
            r[7].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[18].uw[0] + r[7].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
            r[4].ud[0] = sd(r[6].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[4].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e50e8))
                    return;
                goto L1e50e8;
            }
        }
        r[2].ud[0] = 1;
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1e4dd0, 0x1e4e00, 0x1e4e14, 0x1e4ec4, 0x1e4f34, 0x1e4fc0, 0x1e504c, 0x1e505c, 0x1e50e8);

    // int _SET_MONSTOR_MOVE(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOVE.
    DC_ROUTINE(0x1e4ac0, "_SET_MONSTOR_MOVE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e4adc: goto L1e4adc;
        case 0x1e4b10: goto L1e4b10;
        case 0x1e4b20: goto L1e4b20;
        case 0x1e4b34: goto L1e4b34;
        case 0x1e4b4c: goto L1e4b4c;
        case 0x1e4bc0: goto L1e4bc0;
        case 0x1e4bcc: goto L1e4bcc;
        default: break;
        }
        call.open(0x50, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e4adc)) // GetStackInt
            return;
    L1e4adc:
        r[16] = r[2];
        r[2].ud[0] = 0x3510;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e4b10))
            return;
    L1e4b10:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e4b20)) // GetStackFloat
            return;
    L1e4b20:
        word(call, call.sp() + 0x30) = f[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e4b34)) // GetStackFloat
            return;
    L1e4b34:
        r[3].ud[0] = sx(call.sp() + 0x34);
        word(call, r[3].uw[0]) = f[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e4b4c)) // GetStackFloat
            return;
    L1e4b4c:
        r[2].ud[0] = sx(call.sp() + 0x38);
        word(call, r[2].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x30);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x30) = f[0];
        f[1] = word(call, r[3].uw[0]);
        f[0] = word(call, call.sp() + 0x44);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[3].uw[0]) = f[0];
        f[1] = word(call, r[2].uw[0]);
        f[0] = word(call, call.sp() + 0x48);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x3c) = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe430;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x121648, 0x1e4bc0)) // sceVu0Normalize
            return;
    L1e4bc0:
        r[4] = r[17];
        if (call.callGuest(8, 0x1e1690, 0x1e4bcc)) // GetStackFloat
            return;
    L1e4bcc:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb0) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1e4ac0, 0x1e4adc, 0x1e4b10, 0x1e4b20, 0x1e4b34, 0x1e4b4c, 0x1e4bc0, 0x1e4bcc);

    // int _SET_MONSTOR_MOVE_CANSEL(RS_STACKDATA *, int): the monster script's SET_MONSTOR_MOVE_CANSEL.
    DC_ROUTINE(0x1e4cc0, "_SET_MONSTOR_MOVE_CANSEL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e4cd0: goto L1e4cd0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1e1640, 0x1e4cd0)) // GetStackInt
            return;
    L1e4cd0:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb0) = 0;
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e4cc0, 0x1e4cd0);

    // int _SET_MONSTOR_POS(RS_STACKDATA *, int): the monster script's SET_MONSTOR_POS.
    DC_ROUTINE(0x1e4a20, "_SET_MONSTOR_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e4a38: goto L1e4a38;
        case 0x1e4a4c: goto L1e4a4c;
        case 0x1e4a60: goto L1e4a60;
        case 0x1e4a70: goto L1e4a70;
        case 0x1e4aa4: goto L1e4aa4;
        default: break;
        }
        call.open(0x30, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e4a38)) // GetStackInt
            return;
    L1e4a38:
        r[3] = r[2];
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e4a4c)) // GetStackFloat
            return;
    L1e4a4c:
        word(call, call.sp() + 0x20) = f[0];
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e4a60)) // GetStackFloat
            return;
    L1e4a60:
        word(call, call.sp() + 0x24) = f[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x1e1690, 0x1e4a70)) // GetStackFloat
            return;
    L1e4a70:
        word(call, call.sp() + 0x28) = f[0];
        r[2].ud[0] = 0x3510;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x1e4aa4))
            return;
    L1e4aa4:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e4a20, 0x1e4a38, 0x1e4a4c, 0x1e4a60, 0x1e4a70, 0x1e4aa4);

    // int _SET_MOTION(RS_STACKDATA *, int): the monster script's SET_MOTION.
    DC_ROUTINE(0x1e1710, "_SET_MOTION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1e1748: goto L1e1748;
        case 0x1e187c: goto L1e187c;
        case 0x1e1908: goto L1e1908;
        case 0x1e19ac: goto L1e19ac;
        case 0x1e1a38: goto L1e1a38;
        case 0x1e1a60: goto L1e1a60;
        case 0x1e1aec: goto L1e1aec;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[5];
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[19].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e1748)) // GetStackInt
            return;
    L1e1748:
        r[18] = r[2];
        r[5].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[19].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[20].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b70) = r[5].uw[0];
        r[3].ud[0] = 0xffffffffbf800000ull;
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b40) = r[3].uw[0];
        r[3] = {};
        r[6].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[20].uw[0] + r[6].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c1c));
        if (sd(r[2].ud[0]) > 0)
        {
            r[3].ud[0] = 1;
        }
        r[2].ud[0] = 1;
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(word(call, r[1].uw[0] + 0x14));
            r[4].ud[0] = sx(r[18].uw[0] << 4);
            r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            f[1] = word(call, r[4].uw[0] + 0x8);
            if (r[3].ud[0] != 0)
            {
                r[4].ud[0] = 0x3f000000;
                f[0] = r[4].uw[0];
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            }
            r[4].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[5].uw[0] + 0xc68) = r[18].uw[0];
            word(call, r[5].uw[0] + 0xc64) = 0;
            r[4].ud[0] = 0xffffffffbf800000ull;
            word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc60) = f[1];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b44) = static_cast<uint16_t>(r[18].uw[0]);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b42) = static_cast<uint16_t>(0);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b40) = f[1];
            r[6] = {};
            goto L1e18cc;
        L1e187c:
            r[5].ud[0] = sx(r[6].uw[0] + 0x1);
            r[4].ud[0] = 0x11b0;
            r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            r[4].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[5].uw[0] + 0xc68) = r[18].uw[0];
            word(call, r[5].uw[0] + 0xc64) = 0;
            r[4].ud[0] = 0xffffffffbf800000ull;
            word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc60) = f[1];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1e18cc:
            r[7].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[7].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
            r[4].ud[0] = sd(r[6].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[4].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e187c))
                    return;
                goto L1e187c;
            }
        }
        r[2].ud[0] = 2;
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e1908)) // GetStackFloat
                return;
        L1e1908:
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f000000;
                f[1] = r[2].uw[0];
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            }
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[5].uw[0] + 0xc68) = r[18].uw[0];
            word(call, r[5].uw[0] + 0xc64) = 0;
            r[4].ud[0] = 0xffffffffbf800000ull;
            word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc60) = f[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b44) = static_cast<uint16_t>(r[18].uw[0]);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b42) = static_cast<uint16_t>(0);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b40) = f[0];
            r[6] = {};
            goto L1e19fc;
        L1e19ac:
            r[5].ud[0] = sx(r[6].uw[0] + 0x1);
            r[4].ud[0] = 0x11b0;
            r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            r[4].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[5].uw[0] + 0xc68) = r[18].uw[0];
            word(call, r[5].uw[0] + 0xc64) = 0;
            r[4].ud[0] = 0xffffffffbf800000ull;
            word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc60) = f[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1e19fc:
            r[7].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[7].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
            r[4].ud[0] = sd(r[6].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[4].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e19ac))
                    return;
                goto L1e19ac;
            }
        }
        r[2].ud[0] = 3;
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e1a38)) // GetStackFloat
                return;
        L1e1a38:
            f[20] = f[0];
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f000000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            }
            r[4] = r[17];
            if (call.callGuest(8, 0x1e1640, 0x1e1a60)) // GetStackInt
                return;
        L1e1a60:
            r[3].ud[0] = 0x3510;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[3].uw[0]);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[5].uw[0] + 0xc68) = r[18].uw[0];
            word(call, r[5].uw[0] + 0xc64) = r[2].uw[0];
            r[4].ud[0] = 0xffffffffbf800000ull;
            word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc60) = f[20];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b44) = static_cast<uint16_t>(r[18].uw[0]);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b42) = static_cast<uint16_t>(r[2].uw[0]);
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b40) = f[20];
            r[6] = {};
            goto L1e1b3c;
        L1e1aec:
            r[5].ud[0] = sx(r[6].uw[0] + 0x1);
            r[4].ud[0] = 0x11b0;
            r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            r[4].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[5].uw[0] + 0xc68) = r[18].uw[0];
            word(call, r[5].uw[0] + 0xc64) = r[2].uw[0];
            r[4].ud[0] = 0xffffffffbf800000ull;
            word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0] + 0xc60) = f[20];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1e1b3c:
            r[7].ud[0] = sx(w.nowMonstorUnit);
            r[4].ud[0] = sx(r[20].uw[0] + r[7].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
            r[4].ud[0] = sd(r[6].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[4].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e1aec))
                    return;
                goto L1e1aec;
            }
        }
        r[2].ud[0] = 1;
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1e1710, 0x1e1748, 0x1e187c, 0x1e1908, 0x1e19ac, 0x1e1a38, 0x1e1a60, 0x1e1aec);

    // int _SET_MOTION_CHANGE_STEP(RS_STACKDATA *, int): the monster script's SET_MOTION_CHANGE_STEP.
    DC_ROUTINE(0x1e57c0, "_SET_MOTION_CHANGE_STEP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e57d8: goto L1e57d8;
        case 0x1e5800: goto L1e5800;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1690, 0x1e57d8)) // GetStackFloat
            return;
    L1e57d8:
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = 0x3510;
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x38) = f[0];
        r[4] = {};
        goto L1e5820;
    L1e5800:
        r[3].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[2].ud[0] = 0x11b0;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x1178) = f[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1e5820:
        r[7].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1e5800))
                return;
            goto L1e5800;
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e57c0, 0x1e57d8, 0x1e5800);

    // int _SET_MOTION_FRM(RS_STACKDATA *, int): the monster script's SET_MOTION_FRM.
    DC_ROUTINE(0x1e1cb0, "_SET_MOTION_FRM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e1cc8: goto L1e1cc8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1690, 0x1e1cc8)) // GetStackFloat
            return;
    L1e1cc8:
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x40) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e1cb0, 0x1e1cc8);

    // int _SET_MOVE(RS_STACKDATA *, int): the monster script's SET_MOVE.
    DC_ROUTINE(0x1e27c0, "_SET_MOVE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e2808: goto L1e2808;
        case 0x1e2818: goto L1e2818;
        case 0x1e282c: goto L1e282c;
        case 0x1e2844: goto L1e2844;
        case 0x1e28b8: goto L1e28b8;
        case 0x1e28c4: goto L1e28c4;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[3].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e2808))
            return;
    L1e2808:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e2818)) // GetStackFloat
            return;
    L1e2818:
        word(call, call.sp() + 0x30) = f[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e282c)) // GetStackFloat
            return;
    L1e282c:
        r[3].ud[0] = sx(call.sp() + 0x34);
        word(call, r[3].uw[0]) = f[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e2844)) // GetStackFloat
            return;
    L1e2844:
        r[2].ud[0] = sx(call.sp() + 0x38);
        word(call, r[2].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x30);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x30) = f[0];
        f[1] = word(call, r[3].uw[0]);
        f[0] = word(call, call.sp() + 0x44);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[3].uw[0]) = f[0];
        f[1] = word(call, r[2].uw[0]);
        f[0] = word(call, call.sp() + 0x48);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x3c) = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe430;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x121648, 0x1e28b8)) // sceVu0Normalize
            return;
    L1e28b8:
        r[4] = r[17];
        if (call.callGuest(8, 0x1e1690, 0x1e28c4)) // GetStackFloat
            return;
    L1e28c4:
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c1c));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = 0x3f000000;
            f[1] = r[2].uw[0];
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        }
        r[2].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb0) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1e27c0, 0x1e2808, 0x1e2818, 0x1e282c, 0x1e2844, 0x1e28b8, 0x1e28c4);

    // int _SET_MOVE_CANSEL(RS_STACKDATA *, int): the monster script's SET_MOVE_CANSEL.
    DC_ROUTINE(0x1e2a60, "_SET_MOVE_CANSEL__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb0) = 0;
        r[2].ud[0] = 1;
        return;
    }

    // int _SET_MOV_COL(RS_STACKDATA *, int): the monster script's SET_MOV_COL.
    DC_ROUTINE(0x1e3840, "_SET_MOV_COL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1e386c: goto L1e386c;
        case 0x1e387c: goto L1e387c;
        case 0x1e38f0: goto L1e38f0;
        case 0x1e39ac: goto L1e39ac;
        case 0x1e3894: goto L1e3894;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e16c0, 0x1e386c)) // GetStackString
            return;
    L1e386c:
        r[16] = r[2];
        r[4] = r[3];
        if (call.callGuest(8, 0x1e1690, 0x1e387c)) // GetStackFloat
            return;
    L1e387c:
        f[20] = f[0];
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[18].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[17] = {};
        goto L1e39b0;
    L1e3894:
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[20].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
        r[19].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x2690));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
            r[5] = r[16];
            if (call.callGuest(8, 0x128700, 0x1e38f0)) // CFrame::SearchFrame
                return;
        L1e38f0:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 1;
                r[3].ud[0] = sx(w.nowMonstorUnit);
                r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x2690) = r[4].uw[0];
                r[3].ud[0] = sx(w.nowMonstorUnit);
                r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x26f0) = r[2].uw[0];
                r[2].ud[0] = sx(w.nowMonstorUnit);
                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x26c0) = f[20];
                r[2].ud[0] = sx(w.nowMonstorUnit);
                r[3].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x2660));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x2660) = r[2].uw[0];
                goto L1e39bc;
            }
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d070;
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1c14));
            r[6] = r[16];
            if (call.callGuest(8, 0x104698, 0x1e39ac)) // printf
                return;
        }
    L1e39ac:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1e39b0:
        r[2].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1e3894))
                return;
            goto L1e3894;
        }
    L1e39bc:
        r[2].ud[0] = 1;
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1e3840, 0x1e386c, 0x1e387c, 0x1e38f0, 0x1e39ac, 0x1e3894);

    // int _SET_POSITION(RS_STACKDATA *, int): the monster script's SET_POSITION.
    DC_ROUTINE(0x1e2ae0, "_SET_POSITION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e2afc: goto L1e2afc;
        case 0x1e2b10: goto L1e2b10;
        case 0x1e2b20: goto L1e2b20;
        case 0x1e2b50: goto L1e2b50;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[5].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e2afc)) // GetStackFloat
            return;
    L1e2afc:
        f[12] = f[0];
        r[4] = r[5];
        r[5].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e2b10)) // GetStackFloat
            return;
    L1e2b10:
        f[13] = f[0];
        r[4] = r[5];
        if (call.callGuest(8, 0x1e1690, 0x1e2b20)) // GetStackFloat
            return;
    L1e2b20:
        r[2].ud[0] = 0x3510;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[14] = f[0];
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x18));
        if (call.callGuest(8, r[25].uw[0], 0x1e2b50))
            return;
    L1e2b50:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e2ae0, 0x1e2afc, 0x1e2b10, 0x1e2b20, 0x1e2b50);

    // int _SET_REFERENCE(RS_STACKDATA *, int): the monster script's SET_REFERENCE.
    DC_ROUTINE(0x1e6570, "_SET_REFERENCE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e6594: goto L1e6594;
        case 0x1e65a4: goto L1e65a4;
        case 0x1e65f0: goto L1e65f0;
        case 0x1e6614: goto L1e6614;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e6594)) // GetStackInt
            return;
    L1e6594:
        r[5] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1e16c0, 0x1e65a4)) // GetStackString
            return;
    L1e65a4:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfd8c;
            r[6].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[4].ud[0] = 0x3510;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[4].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[16].ud[0] = sx(word(call, r[3].uw[0]));
            r[3].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[5].uw[0], r[4].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0]));
            r[5] = r[2];
            if (call.callGuest(8, 0x128700, 0x1e65f0)) // CFrame::SearchFrame
                return;
        L1e65f0:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 1;
                goto L1e6618;
            }
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x128180, 0x1e6614)) // C::SetReference
                return;
        L1e6614:
            r[2].ud[0] = 1;
        }
    L1e6618:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e6570, 0x1e6594, 0x1e65a4, 0x1e65f0, 0x1e6614);

    // int _SET_ROTATION(RS_STACKDATA *, int): the monster script's SET_ROTATION.
    DC_ROUTINE(0x1e1ee0, "_SET_ROTATION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e1f04: goto L1e1f04;
        case 0x1e1f3c: goto L1e1f3c;
        case 0x1e1f60: goto L1e1f60;
        case 0x1e1f80: goto L1e1f80;
        case 0x1e1fec: goto L1e1fec;
        case 0x1e2014: goto L1e2014;
        case 0x1e2038: goto L1e2038;
        case 0x1e2048: goto L1e2048;
        case 0x1e2074: goto L1e2074;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[6].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e1f04)) // GetStackFloat
            return;
    L1e1f04:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bc0) = f[0];
        r[4] = r[6];
        r[6].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e1f3c)) // GetStackFloat
            return;
    L1e1f3c:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bbc) = f[0];
        r[4] = r[6];
        r[6].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e1f60)) // GetStackFloat
            return;
    L1e1f60:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb8) = f[0];
        r[4] = r[6];
        if (call.callGuest(8, 0x1e1690, 0x1e1f80)) // GetStackFloat
            return;
    L1e1f80:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bac) = f[0];
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1bac);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1e2088;
        }
        r[2].ud[0] = 0x3510;
        r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e1fec))
            return;
    L1e1fec:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x1e2014))
            return;
    L1e2014:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe440;
        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1217b8, 0x1e2038)) // sceVu0SubVector
            return;
    L1e2038:
        f[12] = word(call, call.sp() + 0x50);
        f[13] = word(call, call.sp() + 0x58);
        if (call.callGuest(8, 0x11dd40, 0x1e2048)) // atan2f
            return;
    L1e2048:
        word(call, call.sp() + 0x44) = f[0];
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x34));
        if (call.callGuest(8, r[25].uw[0], 0x1e2074))
            return;
    L1e2074:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bac) = 0;
    L1e2088:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1e1ee0, 0x1e1f04, 0x1e1f3c, 0x1e1f60, 0x1e1f80, 0x1e1fec, 0x1e2014, 0x1e2038, 0x1e2048, 0x1e2074);

    // int _SET_ROTATION_X(RS_STACKDATA *, int): the monster script's SET_ROTATION_X.
    DC_ROUTINE(0x1e5310, "_SET_ROTATION_X__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e5334: goto L1e5334;
        case 0x1e536c: goto L1e536c;
        case 0x1e538c: goto L1e538c;
        case 0x1e53d0: goto L1e53d0;
        case 0x1e53f8: goto L1e53f8;
        case 0x1e541c: goto L1e541c;
        case 0x1e542c: goto L1e542c;
        case 0x1e545c: goto L1e545c;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[6].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e5334)) // GetStackFloat
            return;
    L1e5334:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bc0) = f[0];
        r[4] = r[6];
        r[6].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e536c)) // GetStackFloat
            return;
    L1e536c:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bbc) = f[0];
        r[4] = r[6];
        if (call.callGuest(8, 0x1e1690, 0x1e538c)) // GetStackFloat
            return;
    L1e538c:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb8) = f[0];
        r[2].ud[0] = 0x3510;
        r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e53d0))
            return;
    L1e53d0:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
        if (call.callGuest(8, r[25].uw[0], 0x1e53f8))
            return;
    L1e53f8:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe440;
        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1217b8, 0x1e541c)) // sceVu0SubVector
            return;
    L1e541c:
        f[12] = word(call, call.sp() + 0x54);
        f[13] = word(call, call.sp() + 0x58);
        if (call.callGuest(8, 0x11dd40, 0x1e542c)) // atan2f
            return;
    L1e542c:
        f[0] = f[0] ^ 0x80000000;
        word(call, call.sp() + 0x40) = f[0];
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x34));
        if (call.callGuest(8, r[25].uw[0], 0x1e545c))
            return;
    L1e545c:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1e5310, 0x1e5334, 0x1e536c, 0x1e538c, 0x1e53d0, 0x1e53f8, 0x1e541c, 0x1e542c, 0x1e545c);

    // int _SET_ROT_CANSEL(RS_STACKDATA *, int): the monster script's SET_ROT_CANSEL.
    DC_ROUTINE(0x1e2aa0, "_SET_ROT_CANSEL__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bac) = 0;
        r[2].ud[0] = 1;
        return;
    }

    // int _SET_SHADOW_FLAG(RS_STACKDATA *, int): the monster script's SET_SHADOW_FLAG.
    DC_ROUTINE(0x1e6690, "_SET_SHADOW_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e66ac: goto L1e66ac;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1640, 0x1e66ac)) // GetStackInt
            return;
    L1e66ac:
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b5e) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e6690, 0x1e66ac);

    // int _SET_SHOT(RS_STACKDATA *, int): the monster script's SET_SHOT.
    DC_ROUTINE(0x1e4120, "_SET_SHOT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e4188: goto L1e4188;
        case 0x1e419c: goto L1e419c;
        case 0x1e41cc: goto L1e41cc;
        case 0x1e41f0: goto L1e41f0;
        case 0x1e4258: goto L1e4258;
        case 0x1e4270: goto L1e4270;
        case 0x1e42d8: goto L1e42d8;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[6].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[6].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b84)));
        r[2].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e16c0, 0x1e4188)) // GetStackString
                return;
        L1e4188:
            r[5] = r[2];
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e419c)) // GetStackFloat
                return;
        L1e419c:
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[16].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0xb0) = f[0];
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e41cc)) // GetStackFloat
                return;
        L1e41cc:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0xac) = f[0];
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e41f0)) // GetStackFloat
                return;
        L1e41f0:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0xa8) = f[0];
            r[4].ud[0] = 0x3f800000;
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0xa4) = r[4].uw[0];
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x8c));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x3510;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
                if (call.callGuest(8, 0x128700, 0x1e4258)) // CFrame::SearchFrame
                    return;
            L1e4258:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29d0d0;
                    if (call.callGuest(8, 0x104698, 0x1e4270)) // printf
                        return;
                L1e4270:
                    r[2].ud[0] = 1;
                    goto L1e42f0;
                }
                r[3].ud[0] = sx(w.nowMonstorUnit);
                r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x90) = r[2].uw[0];
                r[3].ud[0] = 1;
                r[2].ud[0] = sx(w.nowMonstorUnit);
                r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x8c) = r[3].uw[0];
            }
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x88) = r[3].uw[0];
            r[2].ud[0] = 5;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x1e1640, 0x1e42d8)) // GetStackInt
                    return;
            L1e42d8:
                r[3].ud[0] = sx(w.nowMonstorUnit);
                r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x88) = r[2].uw[0];
            }
            r[2].ud[0] = 1;
        }
    L1e42f0:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1e4120, 0x1e4188, 0x1e419c, 0x1e41cc, 0x1e41f0, 0x1e4258, 0x1e4270, 0x1e42d8);

    // int _SET_SHOT2(RS_STACKDATA *, int): the monster script's SET_SHOT2.
    DC_ROUTINE(0x1e4310, "_SET_SHOT2__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1e4384: goto L1e4384;
        case 0x1e4394: goto L1e4394;
        case 0x1e43a8: goto L1e43a8;
        case 0x1e43d8: goto L1e43d8;
        case 0x1e43fc: goto L1e43fc;
        case 0x1e4464: goto L1e4464;
        case 0x1e447c: goto L1e447c;
        case 0x1e44e4: goto L1e44e4;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b82)));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d0e8;
            if (call.callGuest(8, 0x104698, 0x1e4384)) // printf
                return;
        L1e4384:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e16c0, 0x1e4394)) // GetStackString
                return;
        L1e4394:
            r[5] = r[2];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e43a8)) // GetStackFloat
                return;
        L1e43a8:
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[17].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x250) = f[0];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e43d8)) // GetStackFloat
                return;
        L1e43d8:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x254) = f[0];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e43fc)) // GetStackFloat
                return;
        L1e43fc:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x258) = f[0];
            r[3].ud[0] = 0x3f800000;
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x25c) = r[3].uw[0];
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x274));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x3510;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
                if (call.callGuest(8, 0x128700, 0x1e4464)) // CFrame::SearchFrame
                    return;
            L1e4464:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29d0d0;
                    if (call.callGuest(8, 0x104698, 0x1e447c)) // printf
                        return;
                L1e447c:
                    r[2].ud[0] = 1;
                    goto L1e44fc;
                }
                r[3].ud[0] = sx(w.nowMonstorUnit);
                r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] + 0x270) = r[2].uw[0];
                r[3].ud[0] = 1;
                r[2].ud[0] = sx(w.nowMonstorUnit);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] + 0x274) = r[3].uw[0];
            }
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x278) = r[3].uw[0];
            r[2].ud[0] = 5;
            if (r[18].ud[0] == r[2].ud[0])
            {
                r[4] = r[19];
                if (call.callGuest(8, 0x1e1640, 0x1e44e4)) // GetStackInt
                    return;
            L1e44e4:
                r[3].ud[0] = sx(w.nowMonstorUnit);
                r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] + 0x278) = r[2].uw[0];
            }
            r[2].ud[0] = 1;
        }
    L1e44fc:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1e4310, 0x1e4384, 0x1e4394, 0x1e43a8, 0x1e43d8, 0x1e43fc, 0x1e4464, 0x1e447c, 0x1e44e4);

    // int _SET_SND_FRM(RS_STACKDATA *, int): the monster script's SET_SND_FRM.
    DC_ROUTINE(0x1e4520, "_SET_SND_FRM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e454c: goto L1e454c;
        case 0x1e45d4: goto L1e45d4;
        case 0x1e460c: goto L1e460c;
        case 0x1e4630: goto L1e4630;
        default: break;
        }
        call.open(0x30, saves);
        r[3] = r[4];
        r[9].ud[0] = sx(w.nowMonstorUnit);
        r[8].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[9].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        r[7] = {};
        goto L1e45a0;
    L1e454c:
        r[2].ud[0] = sx(r[8].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[8].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[9].uw[0]);
        r[4].ud[0] = sx(r[7].uw[0] << 2);
        r[5].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1130));
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x10f0));
            if (r[2].ud[0] != 0)
                goto L1e45ac;
            r[6] = r[7];
        }
        else
        {
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L1e45a0:
            r[2].ud[0] = sd(r[7].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e454c))
                    return;
                goto L1e454c;
            }
        }
    L1e45ac:
        r[2].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[4] = r[3];
            r[3].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e45d4)) // GetStackFloat
                return;
        L1e45d4:
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[8].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[8].uw[0]);
            r[17].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[17].uw[0] + r[4].uw[0]);
            r[16].ud[0] = sx(r[6].uw[0] << 2);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x11b0) = f[0];
            r[4] = r[3];
            r[3].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e460c)) // GetStackFloat
                return;
        L1e460c:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1170) = f[0];
            r[4] = r[3];
            if (call.callGuest(8, 0x1e1640, 0x1e4630)) // GetStackInt
                return;
        L1e4630:
            r[3].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1130) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e4520, 0x1e454c, 0x1e45d4, 0x1e460c, 0x1e4630);

    // int _SET_STATUS_CHANGE(RS_STACKDATA *, int): the monster script's SET_STATUS_CHANGE.
    DC_ROUTINE(0x1e5b80, "_SET_STATUS_CHANGE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e5ba0: goto L1e5ba0;
        case 0x1e5bb4: goto L1e5bb4;
        case 0x1e5bc4: goto L1e5bc4;
        default: break;
        }
        call.open(0x40, saves);
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e5ba0)) // GetStackInt
            return;
    L1e5ba0:
        r[16] = r[2];
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e5bb4)) // GetStackInt
            return;
    L1e5bb4:
        r[17] = r[2];
        r[4] = r[18];
        if (call.callGuest(8, 0x1e1640, 0x1e5bc4)) // GetStackInt
            return;
    L1e5bc4:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1e5be4;
        }
        r[2].ud[0] = 1;
        goto L1e5c30;
    L1e5be4:
        if (sd(r[16].ud[0]) < 0)
            goto L1e5bf8;
        r[1].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L1e5bf8:
            r[16] = {};
        }
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1c06) = static_cast<uint16_t>(r[17].uw[0]);
        r[2].ud[0] = 1;
    L1e5c30:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1e5b80, 0x1e5ba0, 0x1e5bb4, 0x1e5bc4);

    // int _SET_TEX_ANIME_SW(RS_STACKDATA *, int): the monster script's SET_TEX_ANIME_SW.
    DC_ROUTINE(0x1e5c50, "_SET_TEX_ANIME_SW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e5c70: goto L1e5c70;
        case 0x1e5c84: goto L1e5c84;
        case 0x1e5c94: goto L1e5c94;
        case 0x1e5ce4: goto L1e5ce4;
        case 0x1e5cf8: goto L1e5cf8;
        case 0x1e5d28: goto L1e5d28;
        case 0x1e5d3c: goto L1e5d3c;
        default: break;
        }
        call.open(0x40, saves);
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e5c70)) // GetStackInt
            return;
    L1e5c70:
        r[16] = r[2];
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e5c84)) // GetStackInt
            return;
    L1e5c84:
        r[17] = r[2];
        r[4] = r[18];
        if (call.callGuest(8, 0x1e1640, 0x1e5c94)) // GetStackInt
            return;
    L1e5c94:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1e5cb4;
        }
        r[2].ud[0] = 2;
        goto L1e5d40;
    L1e5cb4:
        if (r[17].ud[0] != 0)
        {
            r[3].ud[0] = 0x3510;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5] = r[16];
            if (call.callGuest(8, 0x138080, 0x1e5ce4)) // CCharacter::TexAnimeOn
                return;
        L1e5ce4:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d0f8;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x1e5cf8)) // printf
                return;
        L1e5cf8:
        }
        else
        {
            r[3].ud[0] = 0x3510;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5] = r[16];
            if (call.callGuest(8, 0x1380b0, 0x1e5d28)) // CCharacter::TexAnimeOff
                return;
        L1e5d28:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d108;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x1e5d3c)) // printf
                return;
        }
    L1e5d3c:
        r[2].ud[0] = 1;
    L1e5d40:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1e5c50, 0x1e5c70, 0x1e5c84, 0x1e5c94, 0x1e5ce4, 0x1e5cf8, 0x1e5d28, 0x1e5d3c);

    // int _STATUS_CHK_ALPHA(RS_STACKDATA *, int): the monster script's STATUS_CHK_ALPHA.
    DC_ROUTINE(0x1e2d20, "_STATUS_CHK_ALPHA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e2d60: goto L1e2d60;
        case 0x1e2e0c: goto L1e2e0c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[17].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[16] = {};
        r[2] = {};
        r[3].ud[0] = 2;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1640, 0x1e2d60)) // GetStackInt
                return;
        }
    L1e2d60:
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x1b10);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1e2dfc;
            }
            r[16].ud[0] = 1;
        }
        else
        {
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x1b10);
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1e2dfc;
            }
            r[16].ud[0] = 1;
        }
    L1e2dfc:
        r[4] = r[18];
        r[5] = r[16];
        if (call.callGuest(8, 0x1e16d0, 0x1e2e0c)) // SetStack
            return;
    L1e2e0c:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1e2d20, 0x1e2d60, 0x1e2e0c);

    // int _STATUS_GET_DMG_ID(RS_STACKDATA *, int): the monster script's STATUS_GET_DMG_ID.
    DC_ROUTINE(0x1e3600, "_STATUS_GET_DMG_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e363c: goto L1e363c;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1b6c));
        if (call.callGuest(8, 0x1e16d0, 0x1e363c)) // SetStack
            return;
    L1e363c:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e3600, 0x1e363c);

    // int _STATUS_GET_HEIGHT(RS_STACKDATA *, int): the monster script's STATUS_GET_HEIGHT.
    DC_ROUTINE(0x1e30f0, "_STATUS_GET_HEIGHT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e312c: goto L1e312c;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[12] = word(call, r[1].uw[0] - 0x1b78);
        if (call.callGuest(8, 0x1e16f0, 0x1e312c)) // SetStack
            return;
    L1e312c:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e30f0, 0x1e312c);

    // int _STATUS_GET_HITDMG_VOL(RS_STACKDATA *, int): the monster script's STATUS_GET_HITDMG_VOL.
    DC_ROUTINE(0x1e3560, "_STATUS_GET_HITDMG_VOL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e359c: goto L1e359c;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1b70));
        if (call.callGuest(8, 0x1e16d0, 0x1e359c)) // SetStack
            return;
    L1e359c:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e3560, 0x1e359c);

    // int _STATUS_GET_LIFE_RATE(RS_STACKDATA *, int): the monster script's STATUS_GET_LIFE_RATE.
    DC_ROUTINE(0x1e2f50, "_STATUS_GET_LIFE_RATE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e2fc4: goto L1e2fc4;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c10));
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1e16f0, 0x1e2fc4)) // SetStack
            return;
    L1e2fc4:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e2f50, 0x1e2fc4);

    // int _STATUS_GET_MOTION_ID(RS_STACKDATA *, int): the monster script's STATUS_GET_MOTION_ID.
    DC_ROUTINE(0x1e35b0, "_STATUS_GET_MOTION_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e35e0: goto L1e35e0;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] + 0x938));
        if (call.callGuest(8, 0x1e16d0, 0x1e35e0)) // SetStack
            return;
    L1e35e0:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e35b0, 0x1e35e0);

    // int _STATUS_SET_ALPHA(RS_STACKDATA *, int): the monster script's STATUS_SET_ALPHA.
    DC_ROUTINE(0x1e2c60, "_STATUS_SET_ALPHA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e2c80: goto L1e2c80;
        case 0x1e2cc0: goto L1e2cc0;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[6].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e2c80)) // GetStackFloat
            return;
    L1e2c80:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b0c) = f[0];
        r[2].ud[0] = 2;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[4] = r[6];
            if (call.callGuest(8, 0x1e1640, 0x1e2cc0)) // GetStackInt
                return;
        L1e2cc0:
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b0c) = f[0];
        }
        else
        {
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b08) = 0;
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e2c60, 0x1e2c80, 0x1e2cc0);

    // int _STATUS_SET_CLIPLEVEL(RS_STACKDATA *, int): the monster script's STATUS_SET_CLIPLEVEL.
    DC_ROUTINE(0x1e3500, "_STATUS_SET_CLIPLEVEL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e3518: goto L1e3518;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1690, 0x1e3518)) // GetStackFloat
            return;
    L1e3518:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b8c) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e3500, 0x1e3518);

    // int _STATUS_SET_COL_OFF(RS_STACKDATA *, int): the monster script's STATUS_SET_COL_OFF.
    DC_ROUTINE(0x1e2ef0, "_STATUS_SET_COL_OFF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e2f0c: goto L1e2f0c;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1640, 0x1e2f0c)) // GetStackInt
            return;
    L1e2f0c:
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b88) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e2ef0, 0x1e2f0c);

    // int _STATUS_SET_DEAD(RS_STACKDATA *, int): the monster script's STATUS_SET_DEAD.
    DC_ROUTINE(0x1e2e30, "_STATUS_SET_DEAD__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[4].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1c30) = r[4].uw[0];
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, liveCount, call.ram, r[3].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        DC_FIELD(CMonstorUnit, liveCount, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 1;
        return;
    }

    // int _STATUS_SET_EVENT(RS_STACKDATA *, int): the monster script's STATUS_SET_EVENT.
    DC_ROUTINE(0x1e2e80, "_STATUS_SET_EVENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e2e90: goto L1e2e90;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1e1640, 0x1e2e90)) // GetStackInt
            return;
    L1e2e90:
        r[3].ud[0] = sx(w.nowMonstorUnit);
        DC_FIELD(CMonstorUnit, pendingEvent, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e2e80, 0x1e2e90);

    // int _STATUS_SET_FALL(RS_STACKDATA *, int): the monster script's STATUS_SET_FALL.
    DC_ROUTINE(0x1e2b70, "_STATUS_SET_FALL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e2b8c: goto L1e2b8c;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1640, 0x1e2b8c)) // GetStackInt
            return;
    L1e2b8c:
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1ba8) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e2b70, 0x1e2b8c);

    // int _STATUS_SET_LIFE(RS_STACKDATA *, int): the monster script's STATUS_SET_LIFE.
    DC_ROUTINE(0x1e5a90, "_STATUS_SET_LIFE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e5ab0: goto L1e5ab0;
        case 0x1e5ae8: goto L1e5ae8;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1690, 0x1e5ab0)) // GetStackFloat
            return;
    L1e5ab0:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 4);
        r[17].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1c10);
        f[1] = bozo::ps2f::fromInt(f[1]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1e5ae8)) // fptosi
            return;
    L1e5ae8:
        r[3].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1c0c) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e5a90, 0x1e5ab0, 0x1e5ae8);

    // int _STATUS_SET_LOCKON_DIST(RS_STACKDATA *, int): the monster script's STATUS_SET_LOCKON_DIST.
    DC_ROUTINE(0x1e3650, "_STATUS_SET_LOCKON_DIST__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e3668: goto L1e3668;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1690, 0x1e3668)) // GetStackFloat
            return;
    L1e3668:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b18) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e3650, 0x1e3668);

    // int _STATUS_SET_LOCKON_TRG(RS_STACKDATA *, int): the monster script's STATUS_SET_LOCKON_TRG.
    DC_ROUTINE(0x1e3710, "_STATUS_SET_LOCKON_TRG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1e374c: goto L1e374c;
        case 0x1e376c: goto L1e376c;
        case 0x1e377c: goto L1e377c;
        case 0x1e37a8: goto L1e37a8;
        case 0x1e37c4: goto L1e37c4;
        default: break;
        }
        call.open(0x40, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[17].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[2].ud[0] = 0x3f800000;
        f[20] = r[2].uw[0];
        f[21] = f[20];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e16c0, 0x1e374c)) // GetStackString
            return;
    L1e374c:
        r[16] = r[2];
        r[2].ud[0] = 3;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[4] = r[3];
            r[3].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e376c)) // GetStackFloat
                return;
        L1e376c:
            f[20] = f[0];
            r[4] = r[3];
            if (call.callGuest(8, 0x1e1690, 0x1e377c)) // GetStackFloat
                return;
        L1e377c:
            f[21] = f[0];
        }
        r[3].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
        r[5] = r[16];
        if (call.callGuest(8, 0x128700, 0x1e37a8)) // CFrame::SearchFrame
            return;
    L1e37a8:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d050;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x1e37c4)) // printf
                return;
        L1e37c4:
        }
        else
        {
            r[5].ud[0] = sx(w.nowMonstorUnit);
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b34) = r[2].uw[0];
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b20) = f[20];
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b1c) = f[21];
        }
        r[2].ud[0] = 1;
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1e3710, 0x1e374c, 0x1e376c, 0x1e377c, 0x1e37a8, 0x1e37c4);

    // int _STATUS_SET_MUTEKI(RS_STACKDATA *, int): the monster script's STATUS_SET_MUTEKI.
    DC_ROUTINE(0x1e2bd0, "_STATUS_SET_MUTEKI__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e2bec: goto L1e2bec;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1640, 0x1e2bec)) // GetStackInt
            return;
    L1e2bec:
        r[6].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 4);
        r[4].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
        if (sd(r[3].ud[0]) > 0)
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1b4c));
            if (r[3].ud[0] != 0)
            {
                r[2] = {};
            }
        }
        r[3].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b98) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e2bd0, 0x1e2bec);

    // int _STATUS_SET_PALLET(RS_STACKDATA *, int): the monster script's STATUS_SET_PALLET.
    DC_ROUTINE(0x1e3320, "_STATUS_SET_PALLET__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e3354: goto L1e3354;
        case 0x1e338c: goto L1e338c;
        case 0x1e33b0: goto L1e33b0;
        case 0x1e347c: goto L1e347c;
        case 0x1e34b0: goto L1e34b0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[6].ud[0] = sx(w.nowMonstorUnit);
        r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[6].uw[0]));
        r[2].ud[0] = 5;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e3354)) // GetStackFloat
                return;
        L1e3354:
            r[4].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b00) = f[0];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e338c)) // GetStackFloat
                return;
        L1e338c:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1afc) = f[0];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1690, 0x1e33b0)) // GetStackFloat
                return;
        L1e33b0:
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1af8) = f[0];
        }
        else
        {
            r[2].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[5].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1b68));
            r[2].ud[0] = sx(r[4].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x291850;
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            f[0] = word(call, r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b00) = f[0];
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x291854;
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            f[0] = word(call, r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1afc) = f[0];
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x291858;
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            f[0] = word(call, r[2].uw[0]);
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = sx(w.nowMonstorUnit);
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1af8) = f[0];
        }
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e347c)) // GetStackInt
            return;
    L1e347c:
        r[5].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1acc) = r[2].uw[0];
        r[4] = r[17];
        if (call.callGuest(8, 0x1e1690, 0x1e34b0)) // GetStackFloat
            return;
    L1e34b0:
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1ac8) = f[0];
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1ac4) = 0;
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e3320, 0x1e3354, 0x1e338c, 0x1e33b0, 0x1e347c, 0x1e34b0);

    // int _STATUS_SET_SHADOW_LEN(RS_STACKDATA *, int): the monster script's STATUS_SET_SHADOW_LEN.
    DC_ROUTINE(0x1e36b0, "_STATUS_SET_SHADOW_LEN__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e36c8: goto L1e36c8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x1e1690, 0x1e36c8)) // GetStackFloat
            return;
    L1e36c8:
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b64) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e36b0, 0x1e36c8);

    // int _STOP_LOOP_SND(RS_STACKDATA *, int): the monster script's STOP_LOOP_SND.
    DC_ROUTINE(0x1e4740, "_STOP_LOOP_SND__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e4798: goto L1e4798;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(w.nowMonstorUnit);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x50000;
        r[1].ud[0] = r[1].ud[0] | 0xef5c;
        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[5].uw[0]));
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            word(call, r[5].uw[0]) = r[2].uw[0];
            r[5].ud[0] = sx(r[3].uw[0] << 1);
            if (call.callGuest(8, 0x15a8b0, 0x1e4798)) // SndSeStop
                return;
        L1e4798:
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e4740, 0x1e4798);

    // _STATUS_GET_USER_VECTOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, getCharacterVector,
    // sceVu0Normalize, SetStack.
    DC_ROUTINE(0x1e2fe0, "_STATUS_GET_USER_VECTOR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e3010: goto L1e3010;
        case 0x1e3028: goto L1e3028;
        case 0x1e3078: goto L1e3078;
        case 0x1e3090: goto L1e3090;
        case 0x1e30a4: goto L1e30a4;
        case 0x1e30b8: goto L1e30b8;
        case 0x1e30c8: goto L1e30c8;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = {};
        r[2].ud[0] = 4;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x1e1640, 0x1e3010)) // GetStackInt
                return;
        L1e3010:
            r[16] = r[2];
        }
        f[12] = 0;
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e3028)) // GetStackFloat
            return;
    L1e3028:
        f[1] = gpWord(call, -0x7e88);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = bozo::fadd(call.ctx, f[12], f[0]);
        f[0] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1e3050;
        }
        f[0] = gpWord(call, -0x7e80);
        f[12] = bozo::fsub(call.ctx, f[12], f[0]);
    L1e3050:
        f[0] = gpWord(call, -0x7e7c);
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1e306c;
        }
        f[0] = gpWord(call, -0x7e78);
        f[12] = bozo::fadd(call.ctx, f[12], f[0]);
    L1e306c:
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1d41a0, 0x1e3078)) // getCharacterVector
            return;
    L1e3078:
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x1e3090)) // sceVu0Normalize
                return;
        }
    L1e3090:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x30);
        if (call.callGuest(8, 0x1e16f0, 0x1e30a4)) // SetStack
            return;
    L1e30a4:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x34);
        if (call.callGuest(8, 0x1e16f0, 0x1e30b8)) // SetStack
            return;
    L1e30b8:
        r[4] = r[17];
        f[12] = word(call, call.sp() + 0x38);
        if (call.callGuest(8, 0x1e16f0, 0x1e30c8)) // SetStack
            return;
    L1e30c8:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1e2fe0, 0x1e3010, 0x1e3028, 0x1e3078, 0x1e3090, 0x1e30a4, 0x1e30b8, 0x1e30c8);

    // _GET_RAND(RS_STACKDATA *, int): it calls GetStackInt, rand, fptosi, SetStack.
    DC_ROUTINE(0x1e3140, "_GET_RAND__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e315c: goto L1e315c;
        case 0x1e3168: goto L1e3168;
        case 0x1e319c: goto L1e319c;
        case 0x1e31ac: goto L1e31ac;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e315c)) // GetStackInt
            return;
    L1e315c:
        r[16] = r[2];
        if (call.callGuest(8, 0x1046f8, 0x1e3168)) // rand
            return;
    L1e3168:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1e319c)) // fptosi
            return;
    L1e319c:
        r[5] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1e16d0, 0x1e31ac)) // SetStack
            return;
    L1e31ac:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e3140, 0x1e315c, 0x1e3168, 0x1e319c, 0x1e31ac);

    // _GET_RANDF(RS_STACKDATA *, int): it calls GetStackFloat, rand, fptosi, SetStack.
    DC_ROUTINE(0x1e31d0, "_GET_RANDF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1e31ec: goto L1e31ec;
        case 0x1e31f8: goto L1e31f8;
        case 0x1e3220: goto L1e3220;
        case 0x1e3238: goto L1e3238;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp()) = f[20];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e31ec)) // GetStackFloat
            return;
    L1e31ec:
        f[20] = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1e31f8)) // rand
            return;
    L1e31f8:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1e3220)) // fptosi
            return;
    L1e3220:
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        r[4] = r[16];
        if (call.callGuest(8, 0x1e16f0, 0x1e3238)) // SetStack
            return;
    L1e3238:
        r[2].ud[0] = 1;
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e31d0, 0x1e31ec, 0x1e31f8, 0x1e3220, 0x1e3238);

    // _SIN_DEG(RS_STACKDATA *, int): it calls GetStackFloat, sinf, SetStack.
    DC_ROUTINE(0x1e3260, "_SIN_DEG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e3278: goto L1e3278;
        case 0x1e328c: goto L1e328c;
        case 0x1e329c: goto L1e329c;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e3278)) // GetStackFloat
            return;
    L1e3278:
        f[1] = gpWord(call, -0x7e88);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = f[0];
        if (call.callGuest(8, 0x11d8a0, 0x1e328c)) // sinf
            return;
    L1e328c:
        r[4] = r[16];
        f[12] = f[0];
        if (call.callGuest(8, 0x1e16f0, 0x1e329c)) // SetStack
            return;
    L1e329c:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e3260, 0x1e3278, 0x1e328c, 0x1e329c);

    // _COS_DEG(RS_STACKDATA *, int): it calls GetStackFloat, cosf, SetStack.
    DC_ROUTINE(0x1e32c0, "_COS_DEG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e32d8: goto L1e32d8;
        case 0x1e32ec: goto L1e32ec;
        case 0x1e32fc: goto L1e32fc;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1690, 0x1e32d8)) // GetStackFloat
            return;
    L1e32d8:
        f[1] = gpWord(call, -0x7e88);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = f[0];
        if (call.callGuest(8, 0x11d6b0, 0x1e32ec)) // cosf
            return;
    L1e32ec:
        r[4] = r[16];
        f[12] = f[0];
        if (call.callGuest(8, 0x1e16f0, 0x1e32fc)) // SetStack
            return;
    L1e32fc:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e32c0, 0x1e32d8, 0x1e32ec, 0x1e32fc);

    // _SET_SND_NOW(RS_STACKDATA *, int): it calls GetStackInt, SndSePlay.
    DC_ROUTINE(0x1e47f0, "_SET_SND_NOW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e4800: goto L1e4800;
        case 0x1e4814: goto L1e4814;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1e1640, 0x1e4800)) // GetStackInt
            return;
    L1e4800:
        r[4] = r[2];
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1e4814)) // SndSePlay
            return;
    L1e4814:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e47f0, 0x1e4800, 0x1e4814);

    // _SET_GLOBAL_INT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x1e5190, "_SET_GLOBAL_INT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e51ac: goto L1e51ac;
        case 0x1e51bc: goto L1e51bc;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e51ac)) // GetStackInt
            return;
    L1e51ac:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1e1640, 0x1e51bc)) // GetStackInt
            return;
    L1e51bc:
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = 0x1d90000;
        r[3].ud[0] = 0x1d8fc80;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e5190, 0x1e51ac, 0x1e51bc);

    // _GET_GLOBAL_INT(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_ROUTINE(0x1e51f0, "_GET_GLOBAL_INT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e5208: goto L1e5208;
        case 0x1e5228: goto L1e5228;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e5208)) // GetStackInt
            return;
    L1e5208:
        r[4] = r[16];
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1d90000;
        r[2].ud[0] = 0x1d8fc80;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x1e16d0, 0x1e5228)) // SetStack
            return;
    L1e5228:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e51f0, 0x1e5208, 0x1e5228);

    // _BOSS_FADE_OUT(RS_STACKDATA *, int): it calls EdFadeInit, EdFadeOut.
    DC_ROUTINE(0x1e5fc0, "_BOSS_FADE_OUT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e5fd0: goto L1e5fd0;
        case 0x1e5fec: goto L1e5fec;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1896d0, 0x1e5fd0)) // EdFadeInit
            return;
    L1e5fd0:
        f[13] = 0;
        f[14] = f[13];
        f[12] = f[13];
        r[4].ud[0] = 0x78;
        if (call.callGuest(8, 0x189790, 0x1e5fec)) // EdFadeOut
            return;
    L1e5fec:
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).padOn = static_cast<uint16_t>(0);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).frozen = r[2].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e5fc0, 0x1e5fd0, 0x1e5fec);

    // _CHEKC_FADE_OUT(RS_STACKDATA *, int): it calls EdFadeOutCheck, SetStack.
    DC_ROUTINE(0x1e6010, "_CHEKC_FADE_OUT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e6028: goto L1e6028;
        case 0x1e6038: goto L1e6038;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x189810, 0x1e6028)) // EdFadeOutCheck
            return;
    L1e6028:
        r[5] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x1e16d0, 0x1e6038)) // SetStack
            return;
    L1e6038:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e6010, 0x1e6028, 0x1e6038);

    // _GET_MOVE_VEC(RS_STACKDATA *, int): it calls SetStack.
    DC_ROUTINE(0x1e6360, "_GET_MOVE_VEC__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e637c: goto L1e637c;
        case 0x1e6394: goto L1e6394;
        case 0x1e63a8: goto L1e63a8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(r[4].uw[0] + 0x8);
        r[1].ud[0] = 0x1dc0000;
        f[12] = btActStatus(call.ram).scriptVecX;
        if (call.callGuest(8, 0x1e16f0, 0x1e637c)) // SetStack
            return;
    L1e637c:
        r[4] = r[2];
        r[2].ud[0] = sx(r[4].uw[0] + 0x8);
        r[1].ud[0] = 0x1dc0000;
        f[12] = btActStatus(call.ram).scriptVecY;
        if (call.callGuest(8, 0x1e16f0, 0x1e6394)) // SetStack
            return;
    L1e6394:
        r[4] = r[2];
        r[1].ud[0] = 0x1dc0000;
        f[12] = btActStatus(call.ram).scriptVecZ;
        if (call.callGuest(8, 0x1e16f0, 0x1e63a8)) // SetStack
            return;
    L1e63a8:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e6360, 0x1e637c, 0x1e6394, 0x1e63a8);

    // BtSetEventExtendTable(): it calls printf.
    DC_ROUTINE(0x1e67a0, "BtSetEventExtendTable__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e67b8: goto L1e67b8;
        case 0x1e6844: goto L1e6844;
        case 0x1e6808: goto L1e6808;
        case 0x1e6890: goto L1e6890;
        case 0x1e67e0: goto L1e67e0;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        goto L1e67d0;
    L1e67b8:
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = 0x1d90000;
        r[3].ud[0] = 0x1d8fcb0;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1e67d0:
        r[3].ud[0] = sd(r[16].ud[0]) < 256 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1e67b8))
                return;
            goto L1e67b8;
        }
        r[16] = {};
    L1e67e0:
        r[7].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x2918a0;
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[8].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[8].ud[0] != 0)
        {
            r[6] = {};
            goto L1e6850;
        L1e6808:
            r[3].ud[0] = 0x290000;
            r[3].ud[0] = 0x2918a4;
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[5].ud[0] = sx(word(call, r[3].uw[0]));
            r[4].ud[0] = sx(r[6].uw[0] << 3);
            r[3].ud[0] = 0x290000;
            r[3].ud[0] = 0x2918a4;
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29d120;
                if (call.callGuest(8, 0x104698, 0x1e6844)) // printf
                    return;
            L1e6844:
                if (call.checkpoint(32, 0x1e6844))
                    return;
                goto L1e6844;
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1e6850:
            r[3].ud[0] = sd(r[6].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e6808))
                    return;
                goto L1e6808;
            }
            r[3].ud[0] = 0x290000;
            r[3].ud[0] = 0x2918a4;
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0]));
            if (sd(r[4].ud[0]) >= 0)
            {
                r[3].ud[0] = sd(r[4].ud[0]) < 256 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto L1e6898;
            }
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d140;
            if (call.callGuest(8, 0x104698, 0x1e6890)) // printf
                return;
        L1e6890:
            goto L1e68ac;
        L1e6898:
            r[4].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = 0x1d90000;
            r[3].ud[0] = 0x1d8fcb0;
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            word(call, r[3].uw[0]) = r[8].uw[0];
        L1e68ac:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            if (call.checkpoint(32, 0x1e67e0))
                return;
            goto L1e67e0;
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e67a0, 0x1e67b8, 0x1e6844, 0x1e6808, 0x1e6890, 0x1e67e0);

    // BtSetEventScript(CRunScript *, char *, CDataAlloc2<1> *): it calls CDataAlloc2_1_::Alloc, CRunScript::load,
    // CRunScript::ext_func.
    DC_ROUTINE(0x1e66f0, "BtSetEventScript__FP10CRunScriptPcP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1e6724: goto L1e6724;
        case 0x1e6738: goto L1e6738;
        case 0x1e6758: goto L1e6758;
        case 0x1e6770: goto L1e6770;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[4] = r[17];
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x1278a0, 0x1e6724)) // CDataAlloc2_1_::Alloc
            return;
    L1e6724:
        r[16] = r[2];
        r[4] = r[17];
        r[5].ud[0] = 0x180;
        if (call.callGuest(8, 0x1278a0, 0x1e6738)) // CDataAlloc2_1_::Alloc
            return;
    L1e6738:
        r[4] = r[19];
        r[5] = r[18];
        r[6] = r[16];
        r[7].ud[0] = 0x80;
        r[8] = r[2];
        r[9].ud[0] = 0x200;
        if (call.callGuest(8, 0x23ddc0, 0x1e6758)) // CRunScript::load
            return;
    L1e6758:
        r[4] = r[19];
        r[2].ud[0] = 0x1d90000;
        r[5].ud[0] = 0x1d8fcb0;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x23de30, 0x1e6770)) // CRunScript::ext_func
            return;
    L1e6770:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1e66f0, 0x1e6724, 0x1e6738, 0x1e6758, 0x1e6770);
}
