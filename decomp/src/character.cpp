// CCharacter (0x1390b0..): accessors, and its frame's steps (Step, ShadowStep, ClothStep; world.h: charaStepHold).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include "vector.h"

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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CCharacter::GetPosition(float *out): + 0x10, as sceVu0CopyVector.
    DC_ROUTINE(0x1390b0, "GetPosition__10CCharacterFPf", calls, none)
    {
        if (call.from == 0x1390cc)
            return call.close(0x10, {{31, 0}});
        const uint32_t self = call.arg(0), out = call.arg(1);
        call.open(0x10, {{31, 0}});
        call.leaveCopy(2, 4), call.leaveCopy(4, 5);
        call.leave(5, self + 0x10);
        if (call.callSite(8, 0x121830, 0x1390cc))
            return;
        copyVector(call, out, self + 0x10);
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1390b0, 0x1390cc);

    // void CCharacter::TextureAnime(int frame): the texture animation at + 0xDC (guest code).
    DC_ROUTINE(0x138050, "TextureAnime__10CCharacterFi", calls, none)
    {
        if (call.from != 0x138064)
        {
            call.open(0x10, {{31, 0}});
            call.leave(4, call.arg(0) + 0xdc);
            if (call.callGuest(8, 0x167170, 0x138064))
                return;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x138050, 0x138064);

    // bool CNPCharacter::CheckDraw(): drawn when it is on (+ 0x146C) and shown (+ 0xBC) and its fade (+ 0xCEC) is
    // above 0. v0 cleared whole when not (f0 0 and f1 the fade, FCR31.C the compare, once it gets there).
    DC_ROUTINE(0x156670, "CheckDraw__12CNPCharacterFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        const uint32_t self = call.arg(0);
        for (uint32_t o : {0x146cu, 0xbcu})
        {
            const uint32_t v = *Ptr<uint32_t>{call.ram, self + o};
            call.leave(2, v);
            if (v == 0)
            {
                r[2] = {};
                return;
            }
        }
        const uint32_t fade = *Ptr<uint32_t>{call.ram, self + 0xcec};
        call.leaveFBits(1, fade);
        call.leaveFBits(0, 0);
        const bool atMost = ps2::lessEqual(ps2::value(fade), 0.0f);
        call.leaveCondition(atMost);
        if (atMost)
            r[2] = {};
        else
            call.ret(1);
    }

    // void CNPCharacter::ShadowStep(): CCharacter's (guest code) when it is on (+ 0x146C), shown (+ 0xBC) and has a
    // shadow (+ 0x1474). v1 the last flag read.
    DC_ROUTINE(0x1560f0, "ShadowStep__12CNPCharacterFv", calls, none)
    {
        if (call.from != 0x15612c)
        {
            const uint32_t self = call.arg(0);
            call.open(0x10, {{31, 0}});
            bool all = true;
            for (uint32_t o : {0x146cu, 0xbcu, 0x1474u})
            {
                const uint32_t v = *Ptr<uint32_t>{call.ram, self + o};
                call.leave(3, v);
                if (v == 0)
                {
                    all = false;
                    break;
                }
            }
            if (all && call.callGuest(8, 0x138c90, 0x15612c))
                return;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1560f0, 0x15612c);

    namespace
    {
        uint64_t sx64(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd64(uint64_t v) { return static_cast<int64_t>(v); }
    }

    // int CCharacter::GetMotionParam(int frame, int *offset, int *start, int *end, int *index): the motion whose
    // frame window holds frame: among the 8 slots with a motion (+ 0xC20), the first with start (+ 0x3E0) <= frame <
    // end (+ 0x400); the motion returned, frame - start in *offset, the others if asked for. None: v0 cleared whole.
    // The original's registers: t3 the slot, t2 the offset (-1), v1 the slot's address then what it last read; t4-t6
    // as it leaves them; the loop's head 0x1383C4.
    DC_ROUTINE(0x1383b0, "GetMotionParam__10CCharacterFiPiPiPiPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto word = [&](uint32_t a) { return sx64(*Ptr<uint32_t>{call.ram, a}); };
        if (call.from == 0x1383c4)
            goto slot;
        r[10].ud[0] = sx64(0xffffffffu);
        r[2] = {}, r[11] = {};
        goto test;
    slot:
        r[3].ud[0] = sx64(r[11].uw[0] << 2);
        r[3].ud[0] = sx64(r[3].uw[0] + r[4].uw[0]);
        r[13].ud[0] = word(r[3].uw[0] + 0xc20);
        if (r[13].ud[0] == 0)
            goto next;
        r[12].ud[0] = word(r[3].uw[0] + 0x3e0);
        r[1].ud[0] = sd64(r[5].ud[0]) < sd64(r[12].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto next;
        r[14].ud[0] = sx64(r[3].uw[0] + 0x400);
        r[3].ud[0] = word(r[3].uw[0] + 0x400);
        r[1].ud[0] = sd64(r[5].ud[0]) < sd64(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto next;
        r[10].ud[0] = sx64(r[5].uw[0] - r[12].uw[0]);
        r[2] = r[13];
        if (r[7].ud[0] != 0)
            *Ptr<uint32_t>{call.ram, r[7].uw[0]} = r[12].uw[0];
        if (r[8].ud[0] != 0)
        {
            r[3].ud[0] = word(r[14].uw[0]);
            *Ptr<uint32_t>{call.ram, r[8].uw[0]} = r[3].uw[0];
        }
        if (r[9].ud[0] != 0)
            *Ptr<uint32_t>{call.ram, r[9].uw[0]} = r[11].uw[0];
        goto found;
    next:
        r[11].ud[0] = sx64(r[11].uw[0] + 1);
    test:
        r[3].ud[0] = sd64(r[11].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1383c4))
                return;
            goto slot;
        }
    found:
        if (sd64(r[10].ud[0]) >= 0)
            *Ptr<uint32_t>{call.ram, r[6].uw[0]} = r[10].uw[0];
        else
            r[2] = {};
    }
    DC_RESUMES(0x1383b0, 0x1383c4);

    // void CCharacter::FootSoundEnable(int on): + 0xDDC.
    DC_ROUTINE(0x138220, "FootSoundEnable__10CCharacterFi", leaf, none)
    {
        *Ptr<uint32_t>{call.ram, call.arg(0) + 0xddc} = call.arg(1);
    }

    // void CCharacter::SetPosition(float x, float y, float z): its own (0x156CD0), then its two frames' (+ 0xBC,
    // + 0xC0, CFrame::SetPosition, when there). s0 this, f22 f21 f20 x y z.
    DC_ROUTINE(0x138fb0, "SetPosition__10CCharacterFfff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x138fe0: goto own;
        case 0x139000: goto first;
        case 0x139020: goto done;
        default: break;
        }
        call.open(0x30, saves);
        *Ptr<uint32_t>{call.ram, call.sp() + 8} = fu[22];
        *Ptr<uint32_t>{call.ram, call.sp() + 4} = fu[21];
        *Ptr<uint32_t>{call.ram, call.sp()} = fu[20];
        r[16] = r[4], fu[22] = fu[12], fu[21] = fu[13], fu[20] = fu[14];
        if (call.callGuest(8, 0x156cd0, 0x138fe0))
            return;
    own:
        r[4].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[16].uw[0] + 0xbc});
        if (r[4].ud[0] != 0)
        {
            fu[12] = fu[22], fu[13] = fu[21], fu[14] = fu[20];
            if (call.callGuest(8, 0x127e80, 0x139000))
                return;
        }
    first:
        r[4].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[16].uw[0] + 0xc0});
        if (r[4].ud[0] != 0)
        {
            fu[12] = fu[22], fu[13] = fu[21], fu[14] = fu[20];
            if (call.callGuest(8, 0x127e80, 0x139020))
                return;
        }
    done:
        fu[22] = *Ptr<uint32_t>{call.ram, call.sp() + 8};
        fu[21] = *Ptr<uint32_t>{call.ram, call.sp() + 4};
        fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x30, saves);
    }
    DC_RESUMES(0x138fb0, 0x138fe0, 0x139000, 0x139020);

    // void CCharacter::GetWorldPosition(float *out): its position from its virtual (vtable + 0xA0: GetPosition),
    // w 1, then through its frame's (+ 0xBC, + 0x110, when there) CFrame::GetWorldPosition. s1 this, s0 out; t9 the
    // virtual.
    DC_ROUTINE(0x139040, "GetWorldPosition__10CCharacterFPf", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x139068: goto got;
        case 0x139090: goto done;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4], r[16] = r[5];
        r[25].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[17].uw[0] + 0xa0});
        r[25].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[25].uw[0] + 0xa0});
        if (call.callGuest(8, r[25].uw[0], 0x139068))
            return;
    got:
        r[3].ud[0] = 0x3f800000;
        *Ptr<uint32_t>{call.ram, r[16].uw[0] + 0xc} = 0x3f800000;
        r[3].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[17].uw[0] + 0xbc});
        r[4].ud[0] = sx64(*Ptr<uint32_t>{call.ram, r[3].uw[0] + 0x110});
        if (r[4].ud[0] != 0)
        {
            r[5] = r[16], r[6] = r[16];
            if (call.callGuest(8, 0x128d60, 0x139090))
                return;
        }
    done:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x139040, 0x139068, 0x139090);

    // void CCharacter::Step(): a character's frame: its motion, place, shadow and cloth, unless held (charaStepHold).
    DC_ROUTINE(0x138530, "Step__10CCharacterFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x138584: goto L138584;
        case 0x138664: goto L138664;
        case 0x1387e4: goto L1387e4;
        case 0x138894: goto L138894;
        case 0x1389a4: goto L1389a4;
        case 0x138a10: goto L138a10;
        case 0x138ae0: goto L138ae0;
        case 0x138a64: goto L138a64;
        case 0x138c14: goto L138c14;
        case 0x138c30: goto L138c30;
        case 0x138b68: goto L138b68;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        word(call, r[4].uw[0] + 0xc70) = 0;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc68));
        if (sd(r[3].ud[0]) < 0)
            goto L138c68;
        r[2].ud[0] = sx(0xffffffff);
        word(call, call.sp() + 0x58) = r[2].uw[0];
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0xc68));
        r[6].ud[0] = sx(call.sp() + 0x58);
        r[7] = {};
        r[8] = {};
        r[9].ud[0] = sx(call.sp() + 0x5c);
        if (call.callGuest(8, 0x1383b0, 0x138584)) // CCharacter::GetMotionParam
            return;
    L138584:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
            goto L138c68;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        if (r[3].ud[0] == 0)
            goto L138c68;
        f[20] = word(call, r[16].uw[0] + 0x10);
        r[2].ud[0] = 2;
        word(call, r[17].uw[0] + 0xc70) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (r[2].ud[0] == 0)
            goto L138620;
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L138620;
        }
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        f[0] = r[3].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::le(f[20], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L138620;
        }
        f[0] = word(call, r[2].uw[0] + 0x8);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        f[0] = gpWord(call, -0x7f34);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::le(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L138620;
        }
        r[2].ud[0] = 3;
        word(call, r[17].uw[0] + 0xc70) = r[2].uw[0];
    L138620:
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        word(call, r[16].uw[0] + 0x24) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x24));
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x28));
        if (r[3].ud[0] == r[2].ud[0])
            goto L138698;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xc68));
        r[4].ud[0] = 1;
        if (r[3].ud[0] == r[4].ud[0])
            goto L138654;
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
            goto L13867c;
    L138654:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[5].ud[0] = sx(r[16].uw[0] + 0x10);
        if (call.callGuest(8, 0x1496c0, 0x138664)) // NextMotionTime_GET_EX
            return;
    L138664:
        word(call, r[16].uw[0] + 0x20) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
        r[2].ud[0] = sx(r[2].uw[0] + 0x2);
        word(call, r[16].uw[0] + 0x20) = r[2].uw[0];
        goto L138698;
    L13867c:
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        word(call, r[16].uw[0] + 0x20) = r[2].uw[0];
        word(call, r[17].uw[0] + 0xc70) = r[4].uw[0];
    L138698:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x8);
        f[21] = word(call, r[2].uw[0] + 0x8);
        f[22] = word(call, r[16].uw[0] + 0x18);
        f[1] = word(call, r[17].uw[0] + 0xc60);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1386d4;
        }
        word(call, r[3].uw[0]) = f[1];
    L1386d4:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc64));
        r[2].ud[0] = r[2].ud[0] & 0x1;
        if (r[2].ud[0] != 0)
            goto L1386f0;
        r[2].ud[0] = sx(w.charaStepHold);
        if (r[2].ud[0] == 0)
            goto L138708;
    L1386f0:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0] + 0x8) = 0;
        word(call, r[16].uw[0] + 0x18) = 0;
    L138708:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc64));
        r[2].ud[0] = r[2].ud[0] & 0x2;
        if (r[2].ud[0] == 0)
            goto L138754;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0] + 0x4);
        f[2] = bozo::ps2f::fromInt(f[0]);
        f[0] = word(call, r[16].uw[0] + 0x10);
        f[1] = bozo::fadd(call.ctx, f[0], f[21]);
        f[0] = gpWord(call, -0x7f34);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[2]);
            call.leaveCondition(c);
            if (c)
                goto L138754;
        }
        word(call, r[2].uw[0] + 0x8) = 0;
    L138754:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc64));
        r[2].ud[0] = r[2].ud[0] & 0x4;
        if (r[2].ud[0] == 0)
            goto L1387b8;
        r[2].ud[0] = 0x3f800000;
        word(call, r[16].uw[0] + 0x18) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        word(call, r[16].uw[0] + 0x1c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        word(call, r[16].uw[0] + 0x20) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[16].uw[0] + 0x10) = f[0];
    L1387b8:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xc64));
        r[2].ud[0] = sx(0xfffffffb);
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        word(call, r[17].uw[0] + 0xc64) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0xbc));
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[7].ud[0] = sx(r[16].uw[0] + 0x10);
        r[8].ud[0] = sx(word(call, r[16].uw[0] + 0x60));
        if (call.callGuest(8, 0x148d00, 0x1387e4)) // SetMotionEX
            return;
    L1387e4:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        if (r[3].ud[0] == 0)
            goto L138804;
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0] + 0x8) = f[21];
        word(call, r[16].uw[0] + 0x18) = f[22];
    L138804:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc9c));
        if (r[2].ud[0] == 0)
            goto L138840;
        f[1] = word(call, r[17].uw[0] + 0xcf0);
        f[0] = gpWord(call, -0x7f30);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0] + 0xcf0) = f[0];
        f[1] = word(call, r[17].uw[0] + 0xcfc);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L138870;
        }
        word(call, r[17].uw[0] + 0xcf0) = f[1];
        goto L138870;
    L138840:
        f[1] = word(call, r[17].uw[0] + 0xcf0);
        f[0] = gpWord(call, -0x7f30);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0] + 0xcf0) = f[1];
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L138870;
        }
        word(call, r[17].uw[0] + 0xcf0) = r[2].uw[0];
    L138870:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xca0));
        if (sd(r[2].ud[0]) < 0)
            goto L138998;
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L138998;
        r[3] = {};
        goto L138984;
    L138894:
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xca0));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        f[1] = word(call, r[2].uw[0] + 0xcb0);
        r[2].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + 0xcd0);
        f[0] = word(call, r[2].uw[0] + 0xcd0);
        r[2].ud[0] = 1;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1388cc;
        }
        r[2] = {};
    L1388cc:
        if (r[2].ud[0] == 0)
            goto L138918;
        f[1] = word(call, r[5].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[5].uw[0]) = f[0];
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xca0));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        f[1] = word(call, r[2].uw[0] + 0xcb0);
        f[0] = word(call, r[5].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L138918;
        }
        word(call, r[5].uw[0]) = f[1];
    L138918:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xca0));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        f[0] = word(call, r[2].uw[0] + 0xcb0);
        f[1] = word(call, r[5].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L138980;
        }
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[5].uw[0]) = f[0];
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xca0));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        f[1] = word(call, r[2].uw[0] + 0xcb0);
        f[0] = word(call, r[5].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L138980;
        }
        word(call, r[5].uw[0]) = f[1];
    L138980:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L138984:
        r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x138894))
                return;
            goto L138894;
        }
        goto L1389f4;
    L138998:
        r[4] = {};
        goto L1389e8;
    L1389a4:
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + 0xcd0);
        f[1] = word(call, r[3].uw[0] + 0xcd0);
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[3].uw[0] + 0xcd0) = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1389e4;
        }
        word(call, r[5].uw[0]) = 0;
    L1389e4:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1389e8:
        r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1389a4))
                return;
            goto L1389a4;
        }
    L1389f4:
        f[21] = word(call, r[16].uw[0] + 0x10);
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa4));
        if (call.callGuest(8, r[25].uw[0], 0x138a10))
            return;
    L138a10:
        f[22] = bozo::fsub(call.ctx, f[20], f[21]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L138a38;
        }
        f[1] = f[22] ^ 0x80000000;
        goto L138a3c;
    L138a38:
        f[1] = f[22];
    L138a3c:
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L138b1c;
        }
        r[16] = {};
        goto L138aec;
    L138a64:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[3].uw[0] + 0xd60);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xd60));
        f[0] = r[3].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L138ae8;
        }
        r[5].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
        r[3].ud[0] = sx(word(call, call.sp() + 0x5c));
        if (r[5].ud[0] != r[3].ud[0])
            goto L138ae8;
        {
            const bool c = bozo::ps2f::lt(f[1], f[20]);
            call.leaveCondition(c);
            if (c)
                goto L138ae8;
        }
        {
            const bool c = bozo::ps2f::lt(f[1], f[21]);
            call.leaveCondition(c);
            if (!c)
                goto L138ae8;
        }
        r[5].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x15ab90, 0x138ae0)) // SndPlayFootSound
            return;
    L138ae0:
        r[3].ud[0] = 5;
        word(call, r[17].uw[0] + 0xde0) = r[3].uw[0];
    L138ae8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L138aec:
        r[1].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L138b1c;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xddc));
        if (r[3].ud[0] == 0)
            goto L138b1c;
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0xdd8));
        if (sd(r[4].ud[0]) < 0)
            goto L138b1c;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xde0));
        if (r[3].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x138a64))
                return;
            goto L138a64;
        }
    L138b1c:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L138b40;
        }
        f[22] = f[22] ^ 0x80000000;
        goto L138b40;
    L138b40:
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L138c4c;
        }
        r[16] = {};
        goto L138c34;
    L138b68:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + 0xde8);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xde8));
        f[0] = r[3].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L138c30;
        }
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0xc));
        r[3].ud[0] = sx(word(call, call.sp() + 0x5c));
        if (r[4].ud[0] != r[3].ud[0])
            goto L138c30;
        {
            const bool c = bozo::ps2f::lt(f[1], f[20]);
            call.leaveCondition(c);
            if (c)
                goto L138c30;
        }
        {
            const bool c = bozo::ps2f::lt(f[1], f[21]);
            call.leaveCondition(c);
            if (!c)
                goto L138c30;
        }
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L138c1c;
        if (r[4].ud[0] == 0)
            goto L138bf4;
        goto L138c30;
    L138bf4:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xddc));
        if (r[3].ud[0] == 0)
            goto L138c30;
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0xdd8));
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x15ab90, 0x138c14)) // SndPlayFootSound
            return;
    L138c14:
        goto L138c30;
    L138c1c:
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x138c30)) // SndSePlay
            return;
    L138c30:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L138c34:
        r[1].ud[0] = sd(r[16].ud[0]) < 32 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L138c4c;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xde4));
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x138b68))
                return;
            goto L138b68;
        }
    L138c4c:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xde0));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        word(call, r[17].uw[0] + 0xde0) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xde0));
        if (sd(r[3].ud[0]) >= 0)
            goto L138c68;
        word(call, r[17].uw[0] + 0xde0) = 0;
    L138c68:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x60, saves);
    }
    DC_RESUMES(0x138530, 0x138584, 0x138664, 0x1387e4, 0x138894, 0x1389a4, 0x138a10, 0x138ae0, 0x138a64, 0x138c14,
               0x138c30, 0x138b68);

    // void CCharacter::ShadowStep(): its shadow placed under it.
    DC_ROUTINE(0x138c90, "ShadowStep__10CCharacterFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x138cc4: goto L138cc4;
        case 0x138e20: goto L138e20;
        default: break;
        }
        call.open(0x40, saves);
        word(call, call.sp()) = f[20];
        r[9].ud[0] = sx(word(call, r[4].uw[0] + 0xc68));
        if (sd(r[9].ud[0]) < 0)
            goto L138e2c;
        r[6].ud[0] = sx(0xffffffff);
        r[16] = {};
        r[7] = {};
        goto L138d08;
    L138cc4:
        r[3].ud[0] = sx(r[7].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[11].ud[0] = sx(word(call, r[5].uw[0] + 0xc20));
        if (r[11].ud[0] == 0)
            goto L138d04;
        r[10].ud[0] = sx(word(call, r[5].uw[0] + 0x3e0));
        r[1].ud[0] = sd(r[9].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L138d04;
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x400));
        r[1].ud[0] = sd(r[9].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L138d04;
        r[6].ud[0] = sx(r[9].uw[0] - r[10].uw[0]);
        r[16].ud[0] = sx(word(call, r[5].uw[0] + 0xc40));
        r[8] = r[11];
    L138d04:
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L138d08:
        r[3].ud[0] = sd(r[7].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x138cc4))
                return;
            goto L138cc4;
        }
        if (r[16].ud[0] == 0)
            goto L138e2c;
        if (sd(r[6].ud[0]) < 0)
            goto L138e2c;
        r[3].ud[0] = sx(word(call, r[8].uw[0] + 0x64));
        if (r[3].ud[0] == 0)
            goto L138d3c;
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        if (r[5].ud[0] != 0)
            goto L138d44;
    L138d3c:
        goto L138e2c;
    L138d44:
        r[17].ud[0] = sx(r[6].uw[0] << 4);
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        f[20] = word(call, r[3].uw[0] + 0x8);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc64));
        r[3].ud[0] = r[3].ud[0] & 0x1;
        if (r[3].ud[0] != 0)
            goto L138d6c;
        r[3].ud[0] = sx(w.charaStepHold);
        if (r[3].ud[0] == 0)
            goto L138d74;
    L138d6c:
        r[3].ud[0] = sx(r[17].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0] + 0x8) = 0;
    L138d74:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc64));
        r[3].ud[0] = r[3].ud[0] & 0x2;
        if (r[3].ud[0] == 0)
            goto L138db8;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[3].uw[0] + 0x4);
        f[2] = bozo::ps2f::fromInt(f[0]);
        f[0] = word(call, r[16].uw[0] + 0x10);
        f[1] = bozo::fadd(call.ctx, f[0], f[20]);
        f[0] = gpWord(call, -0x7f5c);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[2]);
            call.leaveCondition(c);
            if (c)
                goto L138db8;
        }
        word(call, r[3].uw[0] + 0x8) = 0;
    L138db8:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc0));
        if (r[3].ud[0] == 0)
            goto L138e2c;
        f[0] = word(call, r[8].uw[0] + 0x10);
        word(call, r[16].uw[0] + 0x10) = f[0];
        r[2].ud[0] = sx(word(call, r[8].uw[0] + 0x20));
        word(call, r[16].uw[0] + 0x20) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[8].uw[0] + 0x24));
        word(call, r[16].uw[0] + 0x24) = r[2].uw[0];
        f[0] = word(call, r[8].uw[0] + 0x14);
        word(call, r[16].uw[0] + 0x14) = f[0];
        f[0] = word(call, r[8].uw[0] + 0x18);
        word(call, r[16].uw[0] + 0x18) = f[0];
        r[2].ud[0] = sx(word(call, r[8].uw[0] + 0x20));
        word(call, r[16].uw[0] + 0x20) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[8].uw[0] + 0x28));
        word(call, r[16].uw[0] + 0x28) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[8].uw[0] + 0x2c));
        word(call, r[16].uw[0] + 0x2c) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0xc0));
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[7].ud[0] = sx(r[16].uw[0] + 0x10);
        r[8].ud[0] = sx(word(call, r[16].uw[0] + 0x60));
        if (call.callGuest(8, 0x148d00, 0x138e20)) // SetMotionEX
            return;
    L138e20:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x64));
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0] + 0x8) = f[20];
    L138e2c:
        f[20] = word(call, call.sp());
        call.close(0x40, saves);
    }
    DC_RESUMES(0x138c90, 0x138cc4, 0x138e20);

    // void CCharacter::ClothStep(int): its cloth stepped.
    DC_ROUTINE(0x138e50, "ClothStep__10CCharacterFi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x138e88: goto L138e88;
        case 0x138ea8: goto L138ea8;
        case 0x138ec0: goto L138ec0;
        case 0x138ee8: goto L138ee8;
        case 0x138f40: goto L138f40;
        case 0x138ef4: goto L138ef4;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[3].ud[0] = sx(w.charaStepHold);
        if (r[3].ud[0] != 0)
            goto L138f50;
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(r[18].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x138e88)) // sceVu0CopyVector
            return;
    L138e88:
        r[4].ud[0] = sx(word(call, r[18].uw[0] + 0xbc));
        if (r[4].ud[0] == 0)
            goto L138ee8;
        f[12] = word(call, r[18].uw[0] + 0x10);
        f[13] = word(call, r[18].uw[0] + 0x14);
        f[14] = word(call, r[18].uw[0] + 0x18);
        if (call.callGuest(8, 0x127e80, 0x138ea8)) // CFrame::SetPosition
            return;
    L138ea8:
        r[4].ud[0] = sx(word(call, r[18].uw[0] + 0xbc));
        f[12] = word(call, r[18].uw[0] + 0x60);
        f[13] = word(call, r[18].uw[0] + 0x64);
        f[14] = word(call, r[18].uw[0] + 0x68);
        if (call.callGuest(8, 0x128dc0, 0x138ec0)) // CFrame::SetRotation
            return;
    L138ec0:
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0xbc));
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x110));
        if (r[4].ud[0] == 0)
            goto L138ee8;
        r[2].ud[0] = 0x3f800000;
        word(call, r[18].uw[0] + 0x1c) = r[2].uw[0];
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(r[18].uw[0] + 0x10);
        if (call.callGuest(8, 0x128d60, 0x138ee8)) // CFrame::GetWorldPosition
            return;
    L138ee8:
        r[16] = {};
        goto L138f44;
    L138ef4:
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0xc74));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[3].ud[0] == 0)
            goto L138f40;
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc98));
        word(call, r[3].uw[0] + 0x50) = r[2].uw[0];
        f[0] = word(call, call.sp() + 0x44);
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc74));
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        word(call, r[2].uw[0] + 0x4c) = f[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc74));
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[5] = r[17];
        if (call.callGuest(8, 0x13b8a0, 0x138f40)) // CCloth::Step
            return;
    L138f40:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L138f44:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x138ef4))
                return;
            goto L138ef4;
        }
    L138f50:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x138e50, 0x138e88, 0x138ea8, 0x138ec0, 0x138ee8, 0x138f40, 0x138ef4);
}
