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

    // CCharacter::CCharacter(): the base set up (CObject's), then its own fields and vtable.
    DC_ROUTINE(0x143530, "__ct__10CCharacterFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x143548: goto L143548;
        case 0x143560: goto L143560;
        case 0x14356c: goto L14356c;
        case 0x143578: goto L143578;
        case 0x143598: goto L143598;
        case 0x1435b8: goto L1435b8;
        case 0x1435d8: goto L1435d8;
        case 0x1435ec: goto L1435ec;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x143650, 0x143548)) // CObject::__ct
            return;
    L143548:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a12b0;
        word(call, r[16].uw[0] + 0xa0) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0xdc);
        if (call.callGuest(8, 0x143620, 0x143560)) // CTextureAnime::__ct
            return;
    L143560:
        r[4].ud[0] = sx(r[16].uw[0] + 0x2e0);
        if (call.callGuest(8, 0x143610, 0x14356c)) // MotionParam::__ct
            return;
    L14356c:
        r[4].ud[0] = sx(r[16].uw[0] + 0x360);
        if (call.callGuest(8, 0x143610, 0x143578)) // MotionParam::__ct
            return;
    L143578:
        r[4].ud[0] = sx(r[16].uw[0] + 0x420);
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x143598)) // __construct_array
            return;
    L143598:
        r[4].ud[0] = sx(r[16].uw[0] + 0x820);
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x1435b8)) // __construct_array
            return;
    L1435b8:
        r[4].ud[0] = sx(r[16].uw[0] + 0xd00);
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x1435d8)) // __construct_array
            return;
    L1435d8:
        r[4] = r[16];
        r[25].ud[0] = sx(word(call, r[16].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1435ec))
            return;
    L1435ec:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x143530, 0x143548, 0x143560, 0x14356c, 0x143578, 0x143598, 0x1435b8, 0x1435d8, 0x1435ec);

    // void CCharacter::Initialize(): a character reset: its frames, motions, events, lights, foot sounds and texture
    // animations.
    DC_ROUTINE(0x1399d0, "Initialize__10CCharacterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1399f8: goto L1399f8;
        case 0x139a40: goto L139a40;
        case 0x139a80: goto L139a80;
        case 0x139ae8: goto L139ae8;
        case 0x139afc: goto L139afc;
        case 0x139ab0: goto L139ab0;
        case 0x139b8c: goto L139b8c;
        case 0x139b74: goto L139b74;
        case 0x139bac: goto L139bac;
        case 0x139bd4: goto L139bd4;
        case 0x139c14: goto L139c14;
        case 0x139c60: goto L139c60;
        case 0x139c7c: goto L139c7c;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        if (call.callGuest(8, 0x157050, 0x1399f8)) // CObject::Initialize
            return;
    L1399f8:
        word(call, r[16].uw[0] + 0xbc) = 0;
        word(call, r[16].uw[0] + 0xc68) = 0;
        word(call, r[16].uw[0] + 0xc0) = 0;
        r[2].ud[0] = 0xffffffffbf800000ull;
        word(call, r[16].uw[0] + 0xc60) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x2cc) = 0;
        word(call, r[16].uw[0] + 0x2d0) = 0;
        word(call, r[16].uw[0] + 0x344) = 0;
        word(call, r[16].uw[0] + 0xc6c) = 0;
        word(call, r[16].uw[0] + 0x358) = 0;
        word(call, r[16].uw[0] + 0x340) = 0;
        word(call, r[16].uw[0] + 0x34c) = 0;
        word(call, r[16].uw[0] + 0x348) = 0;
        word(call, r[16].uw[0] + 0x350) = 0;
        word(call, r[16].uw[0] + 0x354) = 0;
        r[6].ud[0] = sx(r[16].uw[0] + 0x2e0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x360);
        r[4].ud[0] = 4;
    L139a40:
        bozo::load128(call.ram, call.ctx, call.rt, r[6].uw[0], &r[3]);
        bozo::load128(call.ram, call.ctx, call.rt, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        bozo::store128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[3]);
        bozo::store128(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x139a40))
                return;
            goto L139a40;
        }
        word(call, r[16].uw[0] + 0x3c0) = 0;
        word(call, r[16].uw[0] + 0xc64) = 0;
        r[2].ud[0] = sx(r[16].uw[0] + 0xc78);
        word(call, r[16].uw[0] + 0xc74) = r[2].uw[0];
        r[4] = {};
        goto L139a94;
    L139a80:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc74));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L139a94:
        r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x139a80))
                return;
            goto L139a80;
        }
        word(call, r[16].uw[0] + 0xc98) = 0;
        r[17] = {};
        goto L139b00;
    L139ab0:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        word(call, r[3].uw[0] + 0xc20) = 0;
        word(call, r[3].uw[0] + 0xc40) = 0;
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[3].uw[0] + 0x3e0) = r[2].uw[0];
        word(call, r[3].uw[0] + 0x400) = r[2].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] << 7);
        r[18].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[18].uw[0] + 0x420);
        r[5] = {};
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, 0x103568, 0x139ae8)) // memset
            return;
    L139ae8:
        r[4].ud[0] = sx(r[18].uw[0] + 0x820);
        r[5] = {};
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, 0x103568, 0x139afc)) // memset
            return;
    L139afc:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L139b00:
        r[2].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x139ab0))
                return;
            goto L139ab0;
        }
        r[2].ud[0] = 0x40e00000;
        word(call, r[16].uw[0] + 0xb0) = r[2].uw[0];
        r[2].ud[0] = 0x41880000;
        word(call, r[16].uw[0] + 0xb4) = r[2].uw[0];
        r[2].ud[0] = 0x42700000;
        word(call, r[16].uw[0] + 0xb8) = r[2].uw[0];
        word(call, r[16].uw[0] + 0xc9c) = 0;
        r[2].ud[0] = 0x3f800000;
        word(call, r[16].uw[0] + 0xcf0) = r[2].uw[0];
        word(call, r[16].uw[0] + 0xcf4) = 0;
        word(call, r[16].uw[0] + 0xcf8) = 0;
        f[0] = gpWord(call, -0x7f88);
        word(call, r[16].uw[0] + 0xcfc) = f[0];
        word(call, r[16].uw[0] + 0xce0) = 0;
        word(call, r[16].uw[0] + 0xce4) = 0;
        word(call, r[16].uw[0] + 0xce8) = 0;
        r[2].ud[0] = 0xffffffffbf800000ull;
        word(call, r[16].uw[0] + 0xcec) = r[2].uw[0];
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250f50;
        r[3].ud[0] = sx(call.sp() + 0x40);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[2]);
        r[17] = {};
        goto L139b90;
    L139b74:
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0xcb0);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x121830, 0x139b8c)) // sceVu0CopyVector
            return;
    L139b8c:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L139b90:
        r[2].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x139b74))
                return;
            goto L139b74;
        }
        r[4].ud[0] = sx(r[16].uw[0] + 0xcd0);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x121830, 0x139bac)) // sceVu0CopyVector
            return;
    L139bac:
        r[2].ud[0] = sx(r[16].uw[0] + 0x2e0);
        word(call, r[16].uw[0] + 0xc20) = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] + 0x360);
        word(call, r[16].uw[0] + 0xc40) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x3e0) = 0;
        r[2].ud[0] = 0x100;
        word(call, r[16].uw[0] + 0x400) = r[2].uw[0];
        r[5] = {};
        goto L139bfc;
    L139bd4:
        r[4].ud[0] = 0xffffffffbf800000ull;
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        word(call, r[3].uw[0] + 0x106c) = r[4].uw[0];
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[3].uw[0] + 0x1068) = r[2].uw[0];
        word(call, r[3].uw[0] + 0x1074) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L139bfc:
        r[2].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x139bd4))
                return;
            goto L139bd4;
        }
        r[4] = {};
        goto L139c34;
    L139c14:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        word(call, r[2].uw[0] + 0xd68) = r[3].uw[0];
        word(call, r[2].uw[0] + 0xd60) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L139c34:
        r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x139c14))
                return;
            goto L139c14;
        }
        word(call, r[16].uw[0] + 0xde0) = 0;
        word(call, r[16].uw[0] + 0xdd8) = 0;
        r[2].ud[0] = 1;
        word(call, r[16].uw[0] + 0xddc) = r[2].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x138300, 0x139c60)) // CCharacter::ClearEvent
            return;
    L139c60:
        r[2].ud[0] = 1;
        word(call, r[16].uw[0] + 0xde4) = r[2].uw[0];
        word(call, r[16].uw[0] + 0xc70) = 0;
        word(call, r[16].uw[0] + 0xd4) = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x137ea0, 0x139c7c)) // CCharacter::ClearPointLight
            return;
    L139c7c:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1399d0, 0x1399f8, 0x139a40, 0x139a80, 0x139ae8, 0x139afc, 0x139ab0, 0x139b8c, 0x139b74, 0x139bac,
               0x139bd4, 0x139c14, 0x139c60, 0x139c7c);

    // void CCharacter::Draw(): a character drawn: its frames, cloth, shadow and weapon.
    DC_ROUTINE(0x139310, "Draw__10CCharacterFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x13935c: goto L13935c;
        case 0x139374: goto L139374;
        case 0x13938c: goto L13938c;
        case 0x1393c0: goto L1393c0;
        case 0x1393d0: goto L1393d0;
        case 0x1393e0: goto L1393e0;
        case 0x1393f0: goto L1393f0;
        case 0x139400: goto L139400;
        case 0x139490: goto L139490;
        case 0x1394a8: goto L1394a8;
        case 0x1394b4: goto L1394b4;
        case 0x1394e4: goto L1394e4;
        case 0x139410: goto L139410;
        case 0x1395a8: goto L1395a8;
        case 0x1395d0: goto L1395d0;
        case 0x1395b4: goto L1395b4;
        case 0x139654: goto L139654;
        case 0x139664: goto L139664;
        case 0x139670: goto L139670;
        case 0x13969c: goto L13969c;
        case 0x13967c: goto L13967c;
        case 0x1396b8: goto L1396b8;
        case 0x1396c8: goto L1396c8;
        default: break;
        }
        call.open(0x1d0, saves);
        word(call, call.sp()) = f[20];
        r[22] = r[4];
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0xbc));
        if (r[4].ud[0] == 0)
            goto L13938c;
        f[12] = word(call, r[22].uw[0] + 0x10);
        f[13] = word(call, r[22].uw[0] + 0x14);
        f[14] = word(call, r[22].uw[0] + 0x18);
        if (call.callGuest(8, 0x127e80, 0x13935c)) // CFrame::SetPosition
            return;
    L13935c:
        r[4].ud[0] = sx(word(call, r[22].uw[0] + 0xbc));
        f[12] = word(call, r[22].uw[0] + 0x60);
        f[13] = word(call, r[22].uw[0] + 0x64);
        f[14] = word(call, r[22].uw[0] + 0x68);
        if (call.callGuest(8, 0x128dc0, 0x139374)) // CFrame::SetRotation
            return;
    L139374:
        r[4].ud[0] = sx(word(call, r[22].uw[0] + 0xbc));
        f[12] = word(call, r[22].uw[0] + 0x90);
        f[13] = word(call, r[22].uw[0] + 0x94);
        f[14] = word(call, r[22].uw[0] + 0x98);
        if (call.callGuest(8, 0x127f50, 0x13938c)) // CFrame::SetScale
            return;
    L13938c:
        f[1] = word(call, r[22].uw[0] + 0xcf0);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        r[2].ud[0] = 1;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1393b0;
        }
        r[2] = {};
    L1393b0:
        r[16].ud[0] = r[2].ud[0] & 0xff;
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x12dd30, 0x1393c0)) // MGGetAmbient
            return;
    L1393c0:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x12dcb0, 0x1393d0)) // MGGetPLight
            return;
    L1393d0:
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x121840, 0x1393e0)) // sceVu0CopyMatrix
            return;
    L1393e0:
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121840, 0x1393f0)) // sceVu0CopyMatrix
            return;
    L1393f0:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121830, 0x139400)) // sceVu0CopyVector
            return;
    L139400:
        r[17].ud[0] = 3;
        r[18] = {};
        goto L139580;
    L139410:
        r[19].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[19].uw[0] + call.sp());
        f[0] = word(call, r[2].uw[0] + 0x170);
        f[1] = 0;
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13958c;
        }
        f[0] = word(call, r[2].uw[0] + 0x180);
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13958c;
        }
        f[0] = word(call, r[2].uw[0] + 0x190);
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13958c;
        }
        r[2].ud[0] = sx(r[18].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[20].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xd28));
        if (r[2].ud[0] == 0)
            goto L13957c;
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0x1b0);
        r[25].ud[0] = sx(word(call, r[22].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x139490))
            return;
    L139490:
        r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        r[5].ud[0] = sx(r[2].uw[0] + 0xd00);
        r[6].ud[0] = sx(call.sp() + 0x1b0);
        if (call.callGuest(8, 0x1217b8, 0x1394a8)) // sceVu0SubVector
            return;
    L1394a8:
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        if (call.callGuest(8, 0x123560, 0x1394b4)) // DistVector
            return;
    L1394b4:
        f[20] = f[0];
        r[2].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
        r[21].ud[0] = sx(r[2].uw[0] + 0xd24);
        f[0] = word(call, r[2].uw[0] + 0xd24);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13957c;
        }
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1394e4)) // sceVu0Normalize
            return;
    L1394e4:
        f[0] = word(call, call.sp() + 0x1c0);
        r[2].ud[0] = sx(r[19].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0xb0) = f[0];
        f[0] = word(call, call.sp() + 0x1c4);
        word(call, r[2].uw[0] + 0xc0) = f[0];
        f[0] = word(call, call.sp() + 0x1c8);
        word(call, r[2].uw[0] + 0xd0) = f[0];
        r[2].ud[0] = 0x3f800000;
        f[2] = r[2].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
        f[3] = word(call, r[2].uw[0] + 0xd20);
        {
            const bool c = bozo::ps2f::le(f[20], f[3]);
            call.leaveCondition(c);
            if (c)
                goto L139534;
        }
        f[1] = bozo::fsub(call.ctx, f[20], f[3]);
        f[0] = word(call, r[21].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[3]);
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[2] = bozo::fsub(call.ctx, f[2], f[0]);
    L139534:
        r[3].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
        f[0] = word(call, r[3].uw[0] + 0xd10);
        f[0] = bozo::fmul(call.ctx, f[0], f[2]);
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0xf0) = f[0];
        f[0] = word(call, r[3].uw[0] + 0xd14);
        f[0] = bozo::fmul(call.ctx, f[0], f[2]);
        word(call, r[2].uw[0] + 0xf4) = f[0];
        f[0] = word(call, r[3].uw[0] + 0xd18);
        f[0] = bozo::fmul(call.ctx, f[0], f[2]);
        word(call, r[2].uw[0] + 0xf8) = f[0];
        f[0] = word(call, r[3].uw[0] + 0xd1c);
        word(call, r[2].uw[0] + 0xfc) = f[0];
        r[17].ud[0] = sx(r[17].uw[0] - 0x1);
        r[1].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L13958c;
    L13957c:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L139580:
        r[2].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x139410))
                return;
            goto L139410;
        }
    L13958c:
        if (r[16].ud[0] == 0)
            goto L1395e0;
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        f[12] = word(call, r[22].uw[0] + 0xcf0);
        if (call.callGuest(8, 0x122118, 0x1395a8)) // sceVu0ScaleVectorXYZ
            return;
    L1395a8:
        r[16] = {};
        goto L1395d4;
    L1395b4:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = sx(r[2].uw[0] + 0xf0);
        r[5] = r[4];
        f[12] = word(call, r[22].uw[0] + 0xcf0);
        if (call.callGuest(8, 0x122118, 0x1395d0)) // sceVu0ScaleVectorXYZ
            return;
    L1395d0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1395d4:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1395b4))
                return;
            goto L1395b4;
        }
    L1395e0:
        f[1] = word(call, r[22].uw[0] + 0xce0);
        f[0] = word(call, r[22].uw[0] + 0xcd0);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x90);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x90) = f[0];
        f[1] = word(call, r[22].uw[0] + 0xce4);
        f[0] = word(call, r[22].uw[0] + 0xcd4);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x94);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x94) = f[0];
        f[1] = word(call, r[22].uw[0] + 0xce8);
        f[0] = word(call, r[22].uw[0] + 0xcd8);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x98);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x98) = f[0];
        f[1] = word(call, r[22].uw[0] + 0xcec);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L139648;
        }
        word(call, call.sp() + 0x9c) = f[1];
    L139648:
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x12dd00, 0x139654)) // MGSetAmbient
            return;
    L139654:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x12dc20, 0x139664)) // MGSetPLight
            return;
    L139664:
        r[4].ud[0] = sx(word(call, r[22].uw[0] + 0xbc));
        if (call.callGuest(8, 0x12ed80, 0x139670)) // MGDraw
            return;
    L139670:
        r[16] = {};
        goto L1396a0;
    L13967c:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(word(call, r[22].uw[0] + 0xc74));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[4].ud[0] == 0)
            goto L13969c;
        if (call.callGuest(8, 0x13b640, 0x13969c)) // CCloth::Draw
            return;
    L13969c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1396a0:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13967c))
                return;
            goto L13967c;
        }
        r[4].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x12dd00, 0x1396b8)) // MGSetAmbient
            return;
    L1396b8:
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[5].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x12dc20, 0x1396c8)) // MGSetPLight
            return;
    L1396c8:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x1d0, saves);
    }
    DC_RESUMES(0x139310, 0x13935c, 0x139374, 0x13938c, 0x1393c0, 0x1393d0, 0x1393e0, 0x1393f0, 0x139400, 0x139490,
               0x1394a8, 0x1394b4, 0x1394e4, 0x139410, 0x1395a8, 0x1395d0, 0x1395b4, 0x139654, 0x139664, 0x139670,
               0x13969c, 0x13967c, 0x1396b8, 0x1396c8);

    // void CCharacter::SetFootSound(float, float, int): a foot sound set on the motion's frames.
    DC_ROUTINE(0x1380e0, "SetFootSound__10CCharacterFffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x13814c: goto L13814c;
        case 0x138110: goto L138110;
        case 0x1381bc: goto L1381bc;
        case 0x13817c: goto L13817c;
        default: break;
        }
        call.open(0x50, saves);
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        f[20] = f[13];
        r[16] = r[5];
        r[3] = {};
        goto L138164;
    L138110:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] + 0xd60);
        f[0] = word(call, r[2].uw[0] + 0xd60);
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L138160;
        }
        if (call.callGuest(8, 0x1110b0, 0x13814c)) // fptosi
            return;
    L13814c:
        word(call, r[18].uw[0]) = r[2].uw[0];
        word(call, r[18].uw[0] + 0x8) = 0;
        word(call, r[18].uw[0] + 0xc) = r[16].uw[0];
        goto L138170;
    L138160:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L138164:
        r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x138110))
                return;
            goto L138110;
        }
    L138170:
        r[3] = {};
        goto L1381d8;
    L13817c:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] + 0xd60);
        f[0] = word(call, r[2].uw[0] + 0xd60);
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1381d4;
        }
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1381bc)) // fptosi
            return;
    L1381bc:
        word(call, r[18].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 1;
        word(call, r[18].uw[0] + 0x8) = r[2].uw[0];
        word(call, r[18].uw[0] + 0xc) = r[16].uw[0];
        goto L1381e4;
    L1381d4:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1381d8:
        r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13817c))
                return;
            goto L13817c;
        }
    L1381e4:
        r[2].ud[0] = 1;
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1380e0, 0x13814c, 0x138110, 0x1381bc, 0x13817c);

    // void CCharacter::SetRotation(float, float, float): the rotation set on the character and its frame.
    DC_ROUTINE(0x139150, "SetRotation__10CCharacterFfff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x139180: goto L139180;
        case 0x1391a0: goto L1391a0;
        case 0x1391c0: goto L1391c0;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x156de0, 0x139180)) // CObject::SetRotation
            return;
    L139180:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xbc));
        if (r[4].ud[0] == 0)
            goto L1391a0;
        f[12] = f[22];
        f[13] = f[21];
        f[14] = f[20];
        if (call.callGuest(8, 0x128dc0, 0x1391a0)) // CFrame::SetRotation
            return;
    L1391a0:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xc0));
        if (r[4].ud[0] == 0)
            goto L1391c0;
        f[12] = f[22];
        f[13] = f[21];
        f[14] = f[20];
        if (call.callGuest(8, 0x128dc0, 0x1391c0)) // CFrame::SetRotation
            return;
    L1391c0:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x139150, 0x139180, 0x1391a0, 0x1391c0);

    // void CCharacter::SetScale(float, float, float): the scale set on the character and its frame.
    DC_ROUTINE(0x139250, "SetScale__10CCharacterFfff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x139280: goto L139280;
        case 0x1392a0: goto L1392a0;
        case 0x1392c0: goto L1392c0;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x156fb0, 0x139280)) // CObject::SetScale
            return;
    L139280:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xbc));
        if (r[4].ud[0] == 0)
            goto L1392a0;
        f[12] = f[22];
        f[13] = f[21];
        f[14] = f[20];
        if (call.callGuest(8, 0x127f50, 0x1392a0)) // CFrame::SetScale
            return;
    L1392a0:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xc0));
        if (r[4].ud[0] == 0)
            goto L1392c0;
        f[12] = f[22];
        f[13] = f[21];
        f[14] = f[20];
        if (call.callGuest(8, 0x127f50, 0x1392c0)) // CFrame::SetScale
            return;
    L1392c0:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x139250, 0x139280, 0x1392a0, 0x1392c0);

    // void CCharacter::ClearEvent(int): an event slot (or all of them) cleared.
    DC_ROUTINE(0x138300, "ClearEvent__10CCharacterFi", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x13830c: goto L13830c;
        default: break;
        }
        r[7] = {};
        goto L138354;
    L13830c:
        if (sd(r[5].ud[0]) < 0)
            goto L138330;
        r[3].ud[0] = sx(r[7].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xdf4));
        if (r[3].ud[0] != r[5].ud[0])
            goto L138350;
    L138330:
        r[6].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[7].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0xdf0) = r[6].uw[0];
        word(call, r[3].uw[0] + 0xde8) = r[6].uw[0];
        word(call, r[3].uw[0] + 0xdf8) = 0;
    L138350:
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L138354:
        r[3].ud[0] = sd(r[7].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13830c))
                return;
            goto L13830c;
        }
        return;
    }
    DC_RESUMES(0x138300, 0x13830c);

    // void CCharacter::ClearPointLight(): the point lights cleared.
    DC_ROUTINE(0x137ea0, "ClearPointLight__10CCharacterFv", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x137eac: goto L137eac;
        default: break;
        }
        r[6] = {};
        goto L137ecc;
    L137eac:
        r[3].ud[0] = sx(r[6].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[5].uw[0] + 0xd28) = 0;
        r[3].ud[0] = 0xffffffffbf800000ull;
        word(call, r[5].uw[0] + 0xd2c) = r[3].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L137ecc:
        r[3].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x137eac))
                return;
            goto L137eac;
        }
        return;
    }
    DC_RESUMES(0x137ea0, 0x137eac);

    // CNPCharacter::CNPCharacter(): a villager set up (CCharacter's), then its own fields and vtable.
    DC_ROUTINE(0x156a70, "__ct__12CNPCharacterFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x156a90: goto L156a90;
        case 0x156ab0: goto L156ab0;
        case 0x156ad0: goto L156ad0;
        case 0x156af0: goto L156af0;
        case 0x156b10: goto L156b10;
        case 0x156b24: goto L156b24;
        case 0x156b44: goto L156b44;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        if (call.callGuest(8, 0x157010, 0x156a90)) // CObject::__ct
            return;
    L156a90:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a12b0;
        word(call, r[16].uw[0] + 0xa0) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0xdc);
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x156ab0)) // CTextureAnime::__ct
            return;
    L156ab0:
        r[4].ud[0] = sx(r[16].uw[0] + 0x420);
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x156ad0)) // __construct_array
            return;
    L156ad0:
        r[4].ud[0] = sx(r[16].uw[0] + 0x820);
        r[2].ud[0] = 0x140000;
        r[5].ud[0] = 0x143610;
        r[6] = {};
        r[7].ud[0] = 0x80;
        r[8].ud[0] = 8;
        if (call.callGuest(8, 0x1222d0, 0x156af0)) // __construct_array
            return;
    L156af0:
        r[4].ud[0] = sx(r[16].uw[0] + 0xd00);
        r[2].ud[0] = 0x150000;
        r[5].ud[0] = 0x156b60;
        r[6] = {};
        r[7].ud[0] = 0x30;
        r[8].ud[0] = 2;
        if (call.callGuest(8, 0x1222d0, 0x156b10)) // __construct_array
            return;
    L156b10:
        r[4] = r[16];
        r[25].ud[0] = sx(word(call, r[16].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x156b24))
            return;
    L156b24:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a13c0;
        word(call, r[16].uw[0] + 0xa0) = r[2].uw[0];
        r[4] = r[16];
        r[25].ud[0] = sx(word(call, r[16].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x156b44))
            return;
    L156b44:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x156a70, 0x156a90, 0x156ab0, 0x156ad0, 0x156af0, 0x156b10, 0x156b24, 0x156b44);

    // void CNPCharacter::Initialize(): a villager reset (CCharacter's, then its sequences).
    DC_ROUTINE(0x1569e0, "Initialize__12CNPCharacterFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1569f8: goto L1569f8;
        case 0x156a44: goto L156a44;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1399d0, 0x1569f8)) // CCharacter::Initialize
            return;
    L1569f8:
        word(call, r[16].uw[0] + 0x146c) = 0;
        word(call, r[16].uw[0] + 0x1474) = 0;
        word(call, r[16].uw[0] + 0xce0) = 0;
        word(call, r[16].uw[0] + 0xce4) = 0;
        word(call, r[16].uw[0] + 0xce8) = 0;
        word(call, r[16].uw[0] + 0xcec) = 0;
        word(call, r[16].uw[0] + 0x1484) = 0;
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[16].uw[0] + 0x1488) = r[2].uw[0];
        r[2].ud[0] = 0x40e00000;
        word(call, r[16].uw[0] + 0xb0) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x148c) = 0;
        word(call, r[16].uw[0] + 0x1468) = 0;
        word(call, r[16].uw[0] + 0x147c) = 0;
        word(call, r[16].uw[0] + 0x1470) = 0;
        byte(call, r[16].uw[0] + 0x1448) = static_cast<uint8_t>(0);
        r[4] = r[16];
        if (call.callGuest(8, 0x156350, 0x156a44)) // CNPCharacter::ClearSeq
            return;
    L156a44:
        word(call, r[16].uw[0] + 0x1440) = 0;
        word(call, r[16].uw[0] + 0x1480) = 0;
        word(call, r[16].uw[0] + 0x1478) = 0;
        r[3].ud[0] = sx(0xffffffff);
        word(call, r[16].uw[0] + 0x1490) = r[3].uw[0];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1569e0, 0x1569f8, 0x156a44);

    // void CNPCharacter::ClearSeq(): a villager's action sequences cleared.
    DC_ROUTINE(0x156350, "ClearSeq__12CNPCharacterFv", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x15636c: goto L15636c;
        default: break;
        }
        word(call, r[4].uw[0] + 0x11b4) = 0;
        word(call, r[4].uw[0] + 0x11b8) = 0;
        r[3].ud[0] = 1;
        word(call, r[4].uw[0] + 0x11b0) = r[3].uw[0];
        r[5] = {};
        goto L156384;
    L15636c:
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0x11c0) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L156384:
        r[3].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x15636c))
                return;
            goto L15636c;
        }
        return;
    }
    DC_RESUMES(0x156350, 0x15636c);

    // int CNPCharacter::Step(): a villager's frame: its sequence checked, its motion and shadow stepped.
    DC_ROUTINE(0x155fb0, "Step__12CNPCharacterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x156004: goto L156004;
        case 0x1560d0: goto L1560d0;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x146c));
        if (r[3].ud[0] == 0)
            goto L155fd8;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0xbc));
        if (r[3].ud[0] != 0)
            goto L155fe0;
    L155fd8:
        goto L1560d0;
    L155fe0:
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x1474));
        if (r[2].ud[0] != 0)
            goto L155ff8;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x1478));
        if (r[2].ud[0] == 0)
            goto L156004;
    L155ff8:
        r[4] = r[16];
        if (call.callGuest(8, 0x138530, 0x156004)) // CCharacter::Step
            return;
    L156004:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x1484));
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x1488));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L156034;
        }
        r[3] = r[2];
    L156034:
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[16].uw[0] + 0x1488) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x1474));
        if (r[2].ud[0] == 0)
            goto L156068;
        f[1] = word(call, r[16].uw[0] + 0xcec);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0] + 0xcec) = f[0];
        goto L156080;
    L156068:
        f[1] = word(call, r[16].uw[0] + 0xcec);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0] + 0xcec) = f[0];
    L156080:
        f[1] = word(call, r[16].uw[0] + 0xcec);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1560a0;
        }
        word(call, r[16].uw[0] + 0xcec) = 0;
    L1560a0:
        f[1] = word(call, r[16].uw[0] + 0xcec);
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1560c4;
        }
        word(call, r[16].uw[0] + 0xcec) = r[2].uw[0];
    L1560c4:
        r[4] = r[16];
        if (call.callGuest(8, 0x156140, 0x1560d0)) // CNPCharacter::PlaySeq
            return;
    L1560d0:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x155fb0, 0x156004, 0x1560d0);

    // CFakePointLight::CFakePointLight(): a fake point light set up.
    DC_ROUTINE(0x156b60, "__ct__15CFakePointLightFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x43000000;
        word(call, r[4].uw[0] + 0x1c) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x18) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x14) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x10) = r[2].uw[0];
        r[2].ud[0] = 0x41200000;
        word(call, r[4].uw[0] + 0x20) = r[2].uw[0];
        r[2].ud[0] = 0x428c0000;
        word(call, r[4].uw[0] + 0x24) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x28) = 0;
        r[2] = r[4];
        return;
    }

    // CObject::CObject(float): an object set up (its vtable, position, rotation, scale).
    DC_ROUTINE(0x157010, "__ct__7CObjectFf", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x157034: goto L157034;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a15d0;
        word(call, r[4].uw[0] + 0xa0) = r[2].uw[0];
        if (call.callGuest(8, 0x157050, 0x157034)) // CObject::Initialize
            return;
    L157034:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x157010, 0x157034);

    // void CCharacter::TexAnimeOn(int): its texture animation's slot started (CTextureAnime at + 0xDC). (The port's
    // probe hook (DC_PROBE_COPIES) wraps it and runs it as its original.)
    DC_ROUTINE(0x138080, "TexAnimeOn__10CCharacterFi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x138094: goto L138094;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0xdc);
        if (call.callGuest(8, 0x167b40, 0x138094)) // CTextureAnime::Enable
            return;
    L138094:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x138080, 0x138094);

    // void CCharacter::TexAnimeOff(int): its texture animation's slot stopped. (The port's probe hook (DC_PROBE_COPIES)
    // wraps it and runs it as its original.)
    DC_ROUTINE(0x1380b0, "TexAnimeOff__10CCharacterFi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1380c4: goto L1380c4;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0xdc);
        if (call.callGuest(8, 0x167b80, 0x1380c4)) // CTextureAnime::Disable
            return;
    L1380c4:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1380b0, 0x1380c4);

    // void CCharacter::ClearTexAnime(): every slot of its texture animation stopped. (The port's probe hook
    // (DC_PROBE_COPIES) wraps it and runs it as its original.)
    DC_ROUTINE(0x138020, "ClearTexAnime__10CCharacterFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x138034: goto L138034;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0xdc);
        if (call.callGuest(8, 0x167ae0, 0x138034)) // CTextureAnime::DisableAll
            return;
    L138034:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x138020, 0x138034);
}
