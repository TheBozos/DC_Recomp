// CCharacter (0x1390b0..): accessors, and its frame's steps (Step, ShadowStep, ClothStep; world.h: charaStepHold).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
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
        if (call.from != 0x1383c4)
        {
            r[10].ud[0] = sx64(0xffffffffu);
            r[2] = {}, r[11] = {};
        }
        else
        {
        slot:
            r[3].ud[0] = sx64(r[11].uw[0] << 2);
            r[3].ud[0] = sx64(r[3].uw[0] + r[4].uw[0]);
            r[13].ud[0] = word(r[3].uw[0] + 0xc20);
            if (r[13].ud[0] != 0)
            {
                r[12].ud[0] = word(r[3].uw[0] + 0x3e0);
                r[1].ud[0] = sd64(r[5].ud[0]) < sd64(r[12].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[14].ud[0] = sx64(r[3].uw[0] + 0x400);
                    r[3].ud[0] = word(r[3].uw[0] + 0x400);
                    r[1].ud[0] = sd64(r[5].ud[0]) < sd64(r[3].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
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
                    }
                }
            }
            r[11].ud[0] = sx64(r[11].uw[0] + 1);
        }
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
        DC_FIELD(CCharacter, footSoundOn, call.ram, call.arg(0)) = call.arg(1);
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
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        DC_FIELD(CCharacter, motionState, call.ram, r[4].uw[0]) = 0;
        r[3].ud[0] = sx(DC_FIELD(CCharacter, motionNo, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) = r[2].uw[0];
            r[5].ud[0] = sx(DC_FIELD(CCharacter, motionNo, call.ram, r[17].uw[0]));
            r[6].ud[0] = sx(call.sp() + 0x58);
            r[7] = {};
            r[8] = {};
            r[9].ud[0] = sx(call.sp() + 0x5c);
            if (call.callGuest(8, 0x1383b0, 0x138584)) // CCharacter::GetMotionParam
                return;
        L138584:
            r[16] = r[2];
            if (r[16].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    f[20] = DC_FIELD(MotionSlot, state.time, call.ram, r[16].uw[0]);
                    DC_FIELD(CCharacter, motionState, call.ram, r[17].uw[0]) = 2;
                    r[3].ud[0] = sx(DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) << 4);
                    r[2].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]) + r[3].uw[0]);
                    if (r[2].ud[0] != 0)
                    {
                        f[0] = bozo::ps2f::fromInt(DC_FIELD(MotionInfo, startFrame, call.ram, r[2].uw[0]));
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L138620;
                        }
                        r[3].ud[0] = sx(DC_FIELD(MotionInfo, endFrame, call.ram, r[2].uw[0]));
                        f[0] = r[3].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        {
                            const bool c = bozo::ps2f::le(f[20], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L138620;
                        }
                        f[1] = bozo::fsub(call.ctx, f[1], DC_FIELD(MotionInfo, step, call.ram, r[2].uw[0]));
                        f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7f34));
                        {
                            const bool c = bozo::ps2f::le(f[0], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L138620;
                        }
                        r[2].ud[0] = 3;
                        DC_FIELD(CCharacter, motionState, call.ram, r[17].uw[0]) = r[2].uw[0];
                    }
                L138620:
                    DC_FIELD(MotionSlot, state.motion, call.ram, r[16].uw[0]) = DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58);
                    r[3].ud[0] = sx(DC_FIELD(MotionSlot, state.motion, call.ram, r[16].uw[0]));
                    r[2].ud[0] = sx(DC_FIELD(MotionSlot, state.motionPlaying, call.ram, r[16].uw[0]));
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[3].ud[0] = sx(DC_FIELD(CCharacter, motionNo, call.ram, r[17].uw[0]));
                        r[4].ud[0] = 1;
                        if (r[3].ud[0] != r[4].ud[0])
                        {
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] != r[2].ud[0])
                                goto L13867c;
                        }
                        r[4].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                        r[5].ud[0] = sx(r[16].uw[0] + 0x10);
                        if (call.callGuest(8, 0x1496c0, 0x138664)) // NextMotionTime_GET_EX
                            return;
                    L138664:
                        DC_FIELD(MotionSlot, state.nextKey, call.ram, r[16].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = sx(DC_FIELD(MotionSlot, state.nextKey, call.ram, r[16].uw[0]) + 0x2);
                        DC_FIELD(MotionSlot, state.nextKey, call.ram, r[16].uw[0]) = r[2].uw[0];
                        goto L138698;
                    L13867c:
                        r[3].ud[0] = sx(DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) << 4);
                        r[2].ud[0] = sx(word(call, DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]) + r[3].uw[0]));
                        DC_FIELD(MotionSlot, state.nextKey, call.ram, r[16].uw[0]) = r[2].uw[0];
                        DC_FIELD(CCharacter, motionState, call.ram, r[17].uw[0]) = r[4].uw[0];
                    }
                L138698:
                    r[2].ud[0] = sx((DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) << 4) + DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                    r[3].ud[0] = sx(r[2].uw[0] + 0x8);
                    f[21] = word(call, r[2].uw[0] + 0x8);
                    f[22] = DC_FIELD(MotionSlot, state.blendStep, call.ram, r[16].uw[0]);
                    f[1] = DC_FIELD(CCharacter, motionOverride, call.ram, r[17].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1386d4;
                    }
                    word(call, r[3].uw[0]) = f[1];
                L1386d4:
                    r[2].ud[0] = sx(DC_FIELD(CCharacter, motionFlags, call.ram, r[17].uw[0])) & 0x1;
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(w.charaStepHold);
                        if (r[2].ud[0] == 0)
                            goto L138708;
                    }
                    r[3].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                    r[2].ud[0] = sx((DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) << 4) + r[3].uw[0]);
                    word(call, r[2].uw[0] + 0x8) = 0;
                    DC_FIELD(MotionSlot, state.blendStep, call.ram, r[16].uw[0]) = 0;
                L138708:
                    r[2].ud[0] = sx(DC_FIELD(CCharacter, motionFlags, call.ram, r[17].uw[0])) & 0x2;
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                        r[2].ud[0] = sx((DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) << 4) + r[3].uw[0]);
                        f[2] = bozo::ps2f::fromInt(word(call, r[2].uw[0] + 0x4));
                        f[1] = bozo::fadd(call.ctx, DC_FIELD(MotionSlot, state.time, call.ram, r[16].uw[0]), f[21]);
                        f[0] = bozo::fadd(call.ctx, gpWord(call, -0x7f34), f[1]);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[2]);
                            call.leaveCondition(c);
                            if (c)
                                goto L138754;
                        }
                        word(call, r[2].uw[0] + 0x8) = 0;
                    }
                L138754:
                    r[2].ud[0] = sx(DC_FIELD(CCharacter, motionFlags, call.ram, r[17].uw[0])) & 0x4;
                    if (r[2].ud[0] != 0)
                    {
                        DC_FIELD(MotionSlot, state.blendStep, call.ram, r[16].uw[0]) = 0x3f800000;
                        DC_FIELD(MotionSlot, state.key, call.ram, r[16].uw[0]) = word(call, DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]) + (DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) << 4));
                        DC_FIELD(MotionSlot, state.nextKey, call.ram, r[16].uw[0]) = word(call, DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]) + (DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) << 4));
                        r[3].ud[0] = sx(DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) << 4);
                        r[2].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]) + r[3].uw[0]);
                        f[0] = bozo::ps2f::fromInt(DC_FIELD(MotionInfo, startFrame, call.ram, r[2].uw[0]));
                        DC_FIELD(MotionSlot, state.time, call.ram, r[16].uw[0]) = f[0];
                    }
                    r[3].ud[0] = sx(DC_FIELD(CCharacter, motionFlags, call.ram, r[17].uw[0]));
                    r[2].ud[0] = r[3].ud[0] & sx(0xfffffffb);
                    DC_FIELD(CCharacter, motionFlags, call.ram, r[17].uw[0]) = r[2].uw[0];
                    r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[17].uw[0]));
                    r[5] = r[16];
                    r[6].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                    r[7].ud[0] = sx(r[16].uw[0] + 0x10);
                    r[8].ud[0] = sx(DC_FIELD(MotionSlot, frameInf, call.ram, r[16].uw[0]));
                    if (call.callGuest(8, 0x148d00, 0x1387e4)) // SetMotionEX
                        return;
                L1387e4:
                    r[3].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                        r[2].ud[0] = sx((DC_MEMBER(CharacterStepFrame, motionIndex, call.ram, call.sp() + 0x58) << 4) + r[3].uw[0]);
                        word(call, r[2].uw[0] + 0x8) = f[21];
                        DC_FIELD(MotionSlot, state.blendStep, call.ram, r[16].uw[0]) = f[22];
                    }
                    r[2].ud[0] = sx(DC_FIELD(CCharacter, lightDim, call.ram, r[17].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        f[0] = bozo::fsub(call.ctx, DC_FIELD(CCharacter, lightScale, call.ram, r[17].uw[0]), gpWord(call, -0x7f30));
                        DC_FIELD(CCharacter, lightScale, call.ram, r[17].uw[0]) = f[0];
                        f[1] = DC_FIELD(CCharacter, lightScaleMin, call.ram, r[17].uw[0]);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L138870;
                        }
                        DC_FIELD(CCharacter, lightScale, call.ram, r[17].uw[0]) = f[1];
                    }
                    else
                    {
                        f[1] = bozo::fadd(call.ctx, DC_FIELD(CCharacter, lightScale, call.ram, r[17].uw[0]), gpWord(call, -0x7f30));
                        DC_FIELD(CCharacter, lightScale, call.ram, r[17].uw[0]) = f[1];
                        r[2].ud[0] = 0x3f800000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L138870;
                        }
                        DC_FIELD(CCharacter, lightScale, call.ram, r[17].uw[0]) = r[2].uw[0];
                    }
                L138870:
                    r[2].ud[0] = sx(DC_FIELD(CCharacter, tintTarget, call.ram, r[17].uw[0]));
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[3] = {};
                            goto L138984;
                            for (;;)
                            {
                            L138894:
                                r[4].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[4].uw[0] + ((DC_FIELD(CCharacter, tintTarget, call.ram, r[17].uw[0]) << 4) + r[17].uw[0]));
                                f[1] = DC_ELEMENT(CCharacter, tintColors, call.ram, r[2].uw[0] + 0xcb0);
                                r[2].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
                                r[5].ud[0] = sx(r[2].uw[0] + 0xcd0);
                                f[0] = DC_ELEMENT(CCharacter, tint, call.ram, r[2].uw[0] + 0xcd0);
                                r[2].ud[0] = 1;
                                {
                                    const bool c = bozo::ps2f::le(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L1388cc;
                                }
                                r[2] = {};
                            L1388cc:
                                if (r[2].ud[0] != 0)
                                {
                                    DC_ELEMENT(CCharacter, tint, call.ram, r[5].uw[0]) = bozo::fadd(call.ctx, DC_ELEMENT(CCharacter, tint, call.ram, r[5].uw[0]), 0x41200000u);
                                    r[2].ud[0] = sx((DC_FIELD(CCharacter, tintTarget, call.ram, r[17].uw[0]) << 4) + r[17].uw[0]);
                                    r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                    f[1] = DC_ELEMENT(CCharacter, tintColors, call.ram, r[2].uw[0] + 0xcb0);
                                    f[0] = DC_ELEMENT(CCharacter, tint, call.ram, r[5].uw[0]);
                                    {
                                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                                        call.leaveCondition(c);
                                        if (!c)
                                            goto L138918;
                                    }
                                    DC_ELEMENT(CCharacter, tint, call.ram, r[5].uw[0]) = f[1];
                                }
                            L138918:
                                r[2].ud[0] = sx(r[4].uw[0] + ((DC_FIELD(CCharacter, tintTarget, call.ram, r[17].uw[0]) << 4) + r[17].uw[0]));
                                f[0] = DC_ELEMENT(CCharacter, tintColors, call.ram, r[2].uw[0] + 0xcb0);
                                f[1] = DC_ELEMENT(CCharacter, tint, call.ram, r[5].uw[0]);
                                {
                                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                                    call.leaveCondition(c);
                                    if (!c)
                                        goto L138980;
                                }
                                DC_ELEMENT(CCharacter, tint, call.ram, r[5].uw[0]) = bozo::fsub(call.ctx, f[1], 0x41200000u);
                                r[2].ud[0] = sx(r[4].uw[0] + ((DC_FIELD(CCharacter, tintTarget, call.ram, r[17].uw[0]) << 4) + r[17].uw[0]));
                                f[1] = DC_ELEMENT(CCharacter, tintColors, call.ram, r[2].uw[0] + 0xcb0);
                                f[0] = DC_ELEMENT(CCharacter, tint, call.ram, r[5].uw[0]);
                                {
                                    const bool c = bozo::ps2f::le(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L138980;
                                }
                                DC_ELEMENT(CCharacter, tint, call.ram, r[5].uw[0]) = f[1];
                            L138980:
                                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                            L138984:
                                r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x138894))
                                    return;
                            }
                            goto L1389f4;
                        }
                    }
                    r[4] = {};
                    goto L1389e8;
                    for (;;)
                    {
                    L1389a4:
                        r[3].ud[0] = sx((r[4].uw[0] << 2) + r[17].uw[0]);
                        r[5].ud[0] = sx(r[3].uw[0] + 0xcd0);
                        r[2].ud[0] = 0x41200000;
                        f[1] = bozo::fsub(call.ctx, DC_ELEMENT(CCharacter, tint, call.ram, r[3].uw[0] + 0xcd0), r[2].uw[0]);
                        DC_ELEMENT(CCharacter, tint, call.ram, r[3].uw[0] + 0xcd0) = f[1];
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1389e4;
                        }
                        DC_ELEMENT(CCharacter, tint, call.ram, r[5].uw[0]) = 0;
                    L1389e4:
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L1389e8:
                        r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1389a4))
                            return;
                    }
                L1389f4:
                    f[21] = DC_FIELD(MotionSlot, state.time, call.ram, r[16].uw[0]);
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x40);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getWorldPosition, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]) + 0xa4));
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
                    r[3].ud[0] = sx(r[17].uw[0] + (((r[16].uw[0] << 2) + r[16].uw[0]) << 2));
                    r[6].ud[0] = sx(r[3].uw[0] + 0xd60);
                    r[3].ud[0] = sx(DC_MEMBER(CharaFootSound, frame, call.ram, r[3].uw[0] + 0xd60));
                    f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L138ae8;
                    }
                    r[5].ud[0] = sx(DC_MEMBER(CharaFootSound, motion, call.ram, r[6].uw[0] + 0xc));
                    r[3].ud[0] = sx(DC_MEMBER(CharacterStepFrame, motionSlot, call.ram, call.sp() + 0x5c));
                    if (r[5].ud[0] == r[3].ud[0])
                    {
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
                        r[5].ud[0] = sx(DC_MEMBER(CharaFootSound, foot, call.ram, r[6].uw[0] + 0x8));
                        r[6].ud[0] = sx(call.sp() + 0x40);
                        if (call.callGuest(8, 0x15ab90, 0x138ae0)) // SndPlayFootSound
                            return;
                    L138ae0:
                        r[3].ud[0] = 5;
                        DC_FIELD(CCharacter, footSoundWait, call.ram, r[17].uw[0]) = r[3].uw[0];
                    }
                L138ae8:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L138aec:
                    r[1].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(CCharacter, footSoundOn, call.ram, r[17].uw[0]));
                        if (r[3].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(DC_FIELD(CCharacter, footSoundId, call.ram, r[17].uw[0]));
                            if (sd(r[4].ud[0]) >= 0)
                            {
                                r[3].ud[0] = sx(DC_FIELD(CCharacter, footSoundWait, call.ram, r[17].uw[0]));
                                if (r[3].ud[0] == 0)
                                {
                                    if (call.checkpoint(32, 0x138a64))
                                        return;
                                    goto L138a64;
                                }
                            }
                        }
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
                    r[3].ud[0] = sx(r[17].uw[0] + (((r[16].uw[0] << 2) + r[16].uw[0]) << 2));
                    r[5].ud[0] = sx(r[3].uw[0] + 0xde8);
                    r[3].ud[0] = sx(DC_MEMBER(CharaEvent, frame, call.ram, r[3].uw[0] + 0xde8));
                    f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L138c30;
                    }
                    r[4].ud[0] = sx(DC_MEMBER(CharaEvent, motion, call.ram, r[5].uw[0] + 0xc));
                    r[3].ud[0] = sx(DC_MEMBER(CharacterStepFrame, motionSlot, call.ram, call.sp() + 0x5c));
                    if (r[4].ud[0] == r[3].ud[0])
                    {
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
                        r[4].ud[0] = sx(DC_MEMBER(CharaEvent, kind, call.ram, r[5].uw[0] + 0x4));
                        r[3].ud[0] = 1;
                        if (r[4].ud[0] == r[3].ud[0])
                            goto L138c1c;
                        if (r[4].ud[0] != 0)
                        {
                            goto L138c30;
                        }
                        r[3].ud[0] = sx(DC_FIELD(CCharacter, footSoundOn, call.ram, r[17].uw[0]));
                        if (r[3].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(DC_FIELD(CCharacter, footSoundId, call.ram, r[17].uw[0]));
                            r[5].ud[0] = sx(DC_MEMBER(CharaEvent, sound, call.ram, r[5].uw[0] + 0x8));
                            r[6].ud[0] = sx(call.sp() + 0x40);
                            if (call.callGuest(8, 0x15ab90, 0x138c14)) // SndPlayFootSound
                                return;
                        L138c14:
                            goto L138c30;
                        L138c1c:
                            r[4].ud[0] = sx(DC_MEMBER(CharaEvent, sound, call.ram, r[5].uw[0] + 0x8));
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x138c30)) // SndSePlay
                                return;
                        }
                    }
                L138c30:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L138c34:
                    r[1].ud[0] = sd(r[16].ud[0]) < 32 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(CCharacter, eventsOn, call.ram, r[17].uw[0]));
                        if (r[3].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x138b68))
                                return;
                            goto L138b68;
                        }
                    }
                L138c4c:
                    r[3].ud[0] = sx(DC_FIELD(CCharacter, footSoundWait, call.ram, r[17].uw[0]) - 0x1);
                    DC_FIELD(CCharacter, footSoundWait, call.ram, r[17].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CCharacter, footSoundWait, call.ram, r[17].uw[0]));
                    if (sd(r[3].ud[0]) < 0)
                    {
                        DC_FIELD(CCharacter, footSoundWait, call.ram, r[17].uw[0]) = 0;
                    }
                }
            }
        }
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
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
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[9].ud[0] = sx(DC_FIELD(CCharacter, motionNo, call.ram, r[4].uw[0]));
        if (sd(r[9].ud[0]) >= 0)
        {
            r[6].ud[0] = sx(0xffffffff);
            r[16] = {};
            r[7] = {};
            goto L138d08;
            for (;;)
            {
            L138cc4:
                r[3].ud[0] = sx(r[7].uw[0] << 2);
                r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[11].ud[0] = sx(DC_ELEMENT(CCharacter, motionTypes, call.ram, r[5].uw[0] + 0xc20));
                if (r[11].ud[0] != 0)
                {
                    r[10].ud[0] = sx(DC_ELEMENT(CCharacter, motionKeyStart, call.ram, r[5].uw[0] + 0x3e0));
                    r[1].ud[0] = sd(r[9].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(DC_ELEMENT(CCharacter, motionKeyEnd, call.ram, r[5].uw[0] + 0x400));
                        r[1].ud[0] = sd(r[9].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[6].ud[0] = sx(r[9].uw[0] - r[10].uw[0]);
                            r[16].ud[0] = sx(DC_ELEMENT(CCharacter, shadowMotionTypes, call.ram, r[5].uw[0] + 0xc40));
                            r[8] = r[11];
                        }
                    }
                }
                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            L138d08:
                r[3].ud[0] = sd(r[7].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x138cc4))
                    return;
            }
            if (r[16].ud[0] != 0)
            {
                if (sd(r[6].ud[0]) >= 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[8].uw[0]));
                    if (r[3].ud[0] == 0)
                        goto L138d3c;
                    r[5].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                    if (r[5].ud[0] == 0)
                    {
                    L138d3c:
                        goto L138e2c;
                    }
                    r[17].ud[0] = sx(r[6].uw[0] << 4);
                    f[20] = DC_MEMBER(MotionInfo, step, call.ram, (r[17].uw[0] + r[3].uw[0]) + 0x8);
                    r[3].ud[0] = sx(DC_FIELD(CCharacter, motionFlags, call.ram, r[4].uw[0])) & 0x1;
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(w.charaStepHold);
                        if (r[3].ud[0] == 0)
                            goto L138d74;
                    }
                    r[3].ud[0] = sx(r[17].uw[0] + r[5].uw[0]);
                    DC_FIELD(MotionInfo, step, call.ram, r[3].uw[0]) = 0;
                L138d74:
                    r[3].ud[0] = sx(DC_FIELD(CCharacter, motionFlags, call.ram, r[4].uw[0])) & 0x2;
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[17].uw[0] + DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                        f[2] = bozo::ps2f::fromInt(word(call, r[3].uw[0] + 0x4));
                        f[1] = bozo::fadd(call.ctx, DC_FIELD(MotionSlot, state.time, call.ram, r[16].uw[0]), f[20]);
                        f[0] = bozo::fadd(call.ctx, gpWord(call, -0x7f5c), f[1]);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[2]);
                            call.leaveCondition(c);
                            if (c)
                                goto L138db8;
                        }
                        word(call, r[3].uw[0] + 0x8) = 0;
                    }
                L138db8:
                    r[3].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[4].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                        DC_FIELD(MotionSlot, state.time, call.ram, r[16].uw[0]) = DC_FIELD(MotionSlot, state.time, call.ram, r[8].uw[0]);
                        DC_FIELD(MotionSlot, state.nextKey, call.ram, r[16].uw[0]) = DC_FIELD(MotionSlot, state.nextKey, call.ram, r[8].uw[0]);
                        DC_FIELD(MotionSlot, state.motion, call.ram, r[16].uw[0]) = DC_FIELD(MotionSlot, state.motion, call.ram, r[8].uw[0]);
                        DC_FIELD(MotionSlot, state.blend, call.ram, r[16].uw[0]) = DC_FIELD(MotionSlot, state.blend, call.ram, r[8].uw[0]);
                        f[0] = DC_FIELD(MotionSlot, state.blendStep, call.ram, r[8].uw[0]);
                        DC_FIELD(MotionSlot, state.blendStep, call.ram, r[16].uw[0]) = f[0];
                        DC_FIELD(MotionSlot, state.nextKey, call.ram, r[16].uw[0]) = DC_FIELD(MotionSlot, state.nextKey, call.ram, r[8].uw[0]);
                        DC_FIELD(MotionSlot, state.motionPlaying, call.ram, r[16].uw[0]) = DC_FIELD(MotionSlot, state.motionPlaying, call.ram, r[8].uw[0]);
                        r[2].ud[0] = sx(DC_FIELD(MotionSlot, state.blending, call.ram, r[8].uw[0]));
                        DC_FIELD(MotionSlot, state.blending, call.ram, r[16].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[4].uw[0]));
                        r[5] = r[16];
                        r[6].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                        r[7].ud[0] = sx(r[16].uw[0] + 0x10);
                        r[8].ud[0] = sx(DC_FIELD(MotionSlot, frameInf, call.ram, r[16].uw[0]));
                        if (call.callGuest(8, 0x148d00, 0x138e20)) // SetMotionEX
                            return;
                    L138e20:
                        r[3].ud[0] = sx(r[17].uw[0] + DC_FIELD(MotionSlot, motionInfo, call.ram, r[16].uw[0]));
                        word(call, r[3].uw[0] + 0x8) = f[20];
                    }
                }
            }
        }
    L138e2c:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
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
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5].ud[0] = sx(r[18].uw[0] + 0x10);
            if (call.callGuest(8, 0x121830, 0x138e88)) // sceVu0CopyVector
                return;
        L138e88:
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[18].uw[0]));
            if (r[4].ud[0] != 0)
            {
                f[12] = DC_FIELD(CCharacter, posX, call.ram, r[18].uw[0]);
                f[13] = DC_FIELD(CCharacter, posY, call.ram, r[18].uw[0]);
                f[14] = DC_FIELD(CCharacter, posZ, call.ram, r[18].uw[0]);
                if (call.callGuest(8, 0x127e80, 0x138ea8)) // CFrame::SetPosition
                    return;
            L138ea8:
                r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[18].uw[0]));
                f[12] = DC_FIELD(CCharacter, rotX, call.ram, r[18].uw[0]);
                f[13] = DC_FIELD(CCharacter, rotY, call.ram, r[18].uw[0]);
                f[14] = DC_FIELD(CCharacter, rotZ, call.ram, r[18].uw[0]);
                if (call.callGuest(8, 0x128dc0, 0x138ec0)) // CFrame::SetRotation
                    return;
            L138ec0:
                r[3].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[18].uw[0]));
                r[4].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[3].uw[0]));
                if (r[4].ud[0] != 0)
                {
                    r[2].ud[0] = 0x3f800000;
                    DC_FIELD(CCharacter, posW, call.ram, r[18].uw[0]) = r[2].uw[0];
                    r[5].ud[0] = sx(call.sp() + 0x40);
                    r[6].ud[0] = sx(r[18].uw[0] + 0x10);
                    if (call.callGuest(8, 0x128d60, 0x138ee8)) // CFrame::GetWorldPosition
                        return;
                }
            }
        L138ee8:
            r[16] = {};
            goto L138f44;
            for (;;)
            {
            L138ef4:
                r[4].ud[0] = sx(r[16].uw[0] << 2);
                r[3].ud[0] = sx(DC_ELEMENT(CCharacter, clothSlots, call.ram, DC_FIELD(CCharacter, cloths, call.ram, r[18].uw[0]) + r[4].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    DC_FIELD(CCloth, wind, call.ram, r[3].uw[0]) = DC_FIELD(CCharacter, clothWind, call.ram, r[18].uw[0]);
                    f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44);
                    DC_FIELD(CCloth, floorY, call.ram, DC_ELEMENT(CCharacter, clothSlots, call.ram, DC_FIELD(CCharacter, cloths, call.ram, r[18].uw[0]) + r[4].uw[0])) = f[0];
                    r[2].ud[0] = sx(DC_FIELD(CCharacter, cloths, call.ram, r[18].uw[0]) + r[4].uw[0]);
                    r[4].ud[0] = sx(word(call, r[2].uw[0]));
                    r[5] = r[17];
                    if (call.callGuest(8, 0x13b8a0, 0x138f40)) // CCloth::Step
                        return;
                }
            L138f40:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L138f44:
                r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x138ef4))
                    return;
            }
        }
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
        DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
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
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1435ec))
            return;
    L1435ec:
        r[2] = r[16];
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
        DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, motionNo, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, partFrame, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = 0xffffffffbf800000ull;
        DC_FIELD(CCharacter, motionOverride, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(CCharacter, frameData, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, shadowFrameData, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, keyData, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, wordC6C, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, word358, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, motion0Data, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, word34C, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, word348, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, word350, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, word354, call.ram, r[16].uw[0]) = 0;
        r[6].ud[0] = sx(r[16].uw[0] + 0x2e0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x360);
        r[4].ud[0] = 4;
        for (;;)
        {
        L139a40:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x139a40))
                return;
        }
        DC_FIELD(CCharacter, shadowMotion0Data, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, motionFlags, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = sx(r[16].uw[0] + 0xc78);
        DC_FIELD(CCharacter, cloths, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = {};
        goto L139a94;
        for (;;)
        {
        L139a80:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(DC_FIELD(CCharacter, cloths, call.ram, r[16].uw[0]) + r[3].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L139a94:
            r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x139a80))
                return;
        }
        DC_FIELD(CCharacter, clothWind, call.ram, r[16].uw[0]) = 0;
        r[17] = {};
        goto L139b00;
        for (;;)
        {
        L139ab0:
            r[3].ud[0] = sx((r[17].uw[0] << 2) + r[16].uw[0]);
            DC_ELEMENT(CCharacter, motionTypes, call.ram, r[3].uw[0] + 0xc20) = 0;
            DC_ELEMENT(CCharacter, shadowMotionTypes, call.ram, r[3].uw[0] + 0xc40) = 0;
            r[2].ud[0] = sx(0xffffffff);
            DC_ELEMENT(CCharacter, motionKeyStart, call.ram, r[3].uw[0] + 0x3e0) = r[2].uw[0];
            DC_ELEMENT(CCharacter, motionKeyEnd, call.ram, r[3].uw[0] + 0x400) = r[2].uw[0];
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
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x139ab0))
                return;
        }
        DC_FIELD(CCharacter, bodyRadius, call.ram, r[16].uw[0]) = 0x40e00000;
        DC_FIELD(CCharacter, shopTalkScale, call.ram, r[16].uw[0]) = 0x41880000;
        DC_FIELD(CCharacter, bodySizeC, call.ram, r[16].uw[0]) = 0x42700000;
        DC_FIELD(CCharacter, lightDim, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, lightScale, call.ram, r[16].uw[0]) = 0x3f800000;
        DC_FIELD(CCharacter, wordCF4, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, wordCF8, call.ram, r[16].uw[0]) = 0;
        f[0] = gpWord(call, -0x7f88);
        DC_FIELD(CCharacter, lightScaleMin, call.ram, r[16].uw[0]) = f[0];
        DC_FIELD(CCharacter, ambientAddR, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, ambientAddG, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, ambientAddB, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = 0xffffffffbf800000ull;
        DC_FIELD(CCharacter, ambientAlpha, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250f50;
        r[3].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[17] = {};
        goto L139b90;
        for (;;)
        {
        L139b74:
            r[2].ud[0] = sx(r[16].uw[0] + (r[17].uw[0] << 4));
            r[4].ud[0] = sx(r[2].uw[0] + 0xcb0);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x121830, 0x139b8c)) // sceVu0CopyVector
                return;
        L139b8c:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L139b90:
            r[2].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x139b74))
                return;
        }
        r[4].ud[0] = sx(r[16].uw[0] + 0xcd0);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x121830, 0x139bac)) // sceVu0CopyVector
            return;
    L139bac:
        DC_FIELD(CCharacter, motionTypes[0], call.ram, r[16].uw[0]) = r[16].uw[0] + 0x2e0;
        DC_FIELD(CCharacter, shadowMotionTypes[0], call.ram, r[16].uw[0]) = r[16].uw[0] + 0x360;
        DC_FIELD(CCharacter, motionKeyStart[0], call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = 0x100;
        DC_FIELD(CCharacter, motionKeyEnd[0], call.ram, r[16].uw[0]) = r[2].uw[0];
        r[5] = {};
        goto L139bfc;
        for (;;)
        {
        L139bd4:
            r[4].ud[0] = 0xffffffffbf800000ull;
            r[3].ud[0] = sx((((r[5].uw[0] << 2) + r[5].uw[0]) << 2) + r[16].uw[0]);
            DC_MEMBER(CCharacter, slots1068[0].time, call.ram, r[3].uw[0] + 0x106c) = r[4].uw[0];
            r[2].ud[0] = sx(0xffffffff);
            DC_MEMBER(CCharacter, slots1068[0].id, call.ram, r[3].uw[0] + 0x1068) = r[2].uw[0];
            DC_MEMBER(CCharacter, slots1068[0].word0C, call.ram, r[3].uw[0] + 0x1074) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L139bfc:
            r[2].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x139bd4))
                return;
        }
        r[4] = {};
        goto L139c34;
        for (;;)
        {
        L139c14:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((((r[4].uw[0] << 2) + r[4].uw[0]) << 2) + r[16].uw[0]);
            DC_MEMBER(CharaFootSound, foot, call.ram, r[2].uw[0] + 0xd68) = r[3].uw[0];
            DC_MEMBER(CharaFootSound, frame, call.ram, r[2].uw[0] + 0xd60) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L139c34:
            r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x139c14))
                return;
        }
        DC_FIELD(CCharacter, footSoundWait, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, footSoundId, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = 1;
        DC_FIELD(CCharacter, footSoundOn, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x138300, 0x139c60)) // CCharacter::ClearEvent
            return;
    L139c60:
        r[2].ud[0] = 1;
        DC_FIELD(CCharacter, eventsOn, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(CCharacter, motionState, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CCharacter, infoCopy, call.ram, r[16].uw[0]) = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x137ea0, 0x139c7c)) // CCharacter::ClearPointLight
            return;
    L139c7c:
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
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            f[12] = DC_FIELD(CCharacter, posX, call.ram, r[22].uw[0]);
            f[13] = DC_FIELD(CCharacter, posY, call.ram, r[22].uw[0]);
            f[14] = DC_FIELD(CCharacter, posZ, call.ram, r[22].uw[0]);
            if (call.callGuest(8, 0x127e80, 0x13935c)) // CFrame::SetPosition
                return;
        L13935c:
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[22].uw[0]));
            f[12] = DC_FIELD(CCharacter, rotX, call.ram, r[22].uw[0]);
            f[13] = DC_FIELD(CCharacter, rotY, call.ram, r[22].uw[0]);
            f[14] = DC_FIELD(CCharacter, rotZ, call.ram, r[22].uw[0]);
            if (call.callGuest(8, 0x128dc0, 0x139374)) // CFrame::SetRotation
                return;
        L139374:
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[22].uw[0]));
            f[12] = DC_FIELD(CCharacter, scaleX, call.ram, r[22].uw[0]);
            f[13] = DC_FIELD(CCharacter, scaleY, call.ram, r[22].uw[0]);
            f[14] = DC_FIELD(CCharacter, scaleZ, call.ram, r[22].uw[0]);
            if (call.callGuest(8, 0x127f50, 0x13938c)) // CFrame::SetScale
                return;
        }
    L13938c:
        f[1] = DC_FIELD(CCharacter, lightScale, call.ram, r[22].uw[0]);
        f[0] = 0x3f800000;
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
        f[0] = DC_ELEMENT(TitleLightSet, dirX, call.ram, r[2].uw[0] + 0x170);
        f[1] = 0;
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13958c;
        }
        f[0] = DC_ELEMENT(TitleLightSet, dirY, call.ram, r[2].uw[0] + 0x180);
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13958c;
        }
        f[0] = DC_ELEMENT(TitleLightSet, dirZ, call.ram, r[2].uw[0] + 0x190);
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13958c;
        }
        r[20].ud[0] = sx(((r[18].uw[0] << 1) + r[18].uw[0]) << 4);
        r[2].ud[0] = sx(DC_MEMBER(CFakePointLight, active, call.ram, (r[20].uw[0] + r[22].uw[0]) + 0xd28));
        if (r[2].ud[0] == 0)
            goto L13957c;
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0x1b0);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[22].uw[0]) + 0xa0));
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
        f[0] = DC_MEMBER(CFakePointLight, farDist, call.ram, r[2].uw[0] + 0xd24);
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
        r[2].ud[0] = sx(r[19].uw[0] + call.sp());
        DC_ELEMENT(TitleLightSet, dirX, call.ram, r[2].uw[0] + 0xb0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x1c0);
        DC_ELEMENT(TitleLightSet, dirY, call.ram, r[2].uw[0] + 0xc0) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x1c4);
        f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x1c8);
        DC_ELEMENT(TitleLightSet, dirZ, call.ram, r[2].uw[0] + 0xd0) = f[0];
        f[2] = 0x3f800000;
        r[2].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
        f[3] = DC_MEMBER(CFakePointLight, nearDist, call.ram, r[2].uw[0] + 0xd20);
        {
            const bool c = bozo::ps2f::le(f[20], f[3]);
            call.leaveCondition(c);
            if (c)
                goto L139534;
        }
        f[1] = bozo::fsub(call.ctx, f[20], f[3]);
        f[0] = bozo::fdiv(call.ctx, f[1], bozo::fsub(call.ctx, DC_MEMBER(CFakePointLight, farDist, call.ram, r[21].uw[0]), f[3]));
        f[2] = bozo::fsub(call.ctx, f[2], f[0]);
    L139534:
        r[3].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
        r[2].ud[0] = sx((r[17].uw[0] << 4) + call.sp());
        DC_MEMBER(TitleLightSet, colours[0].x, call.ram, r[2].uw[0] + 0xf0) = bozo::fmul(call.ctx, DC_MEMBER(CFakePointLight, colorR, call.ram, r[3].uw[0] + 0xd10), f[2]);
        DC_MEMBER(TitleLightSet, colours[0].y, call.ram, r[2].uw[0] + 0xf4) = bozo::fmul(call.ctx, DC_MEMBER(CFakePointLight, colorG, call.ram, r[3].uw[0] + 0xd14), f[2]);
        DC_MEMBER(TitleLightSet, colours[0].z, call.ram, r[2].uw[0] + 0xf8) = bozo::fmul(call.ctx, DC_MEMBER(CFakePointLight, colorB, call.ram, r[3].uw[0] + 0xd18), f[2]);
        f[0] = DC_MEMBER(CFakePointLight, colorA, call.ram, r[3].uw[0] + 0xd1c);
        DC_MEMBER(TitleLightSet, colours[0].w, call.ram, r[2].uw[0] + 0xfc) = f[0];
        r[17].ud[0] = sx(r[17].uw[0] - 0x1);
        r[1].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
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
        }
    L13958c:
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5] = r[4];
            f[12] = DC_FIELD(CCharacter, lightScale, call.ram, r[22].uw[0]);
            if (call.callGuest(8, 0x122118, 0x1395a8)) // sceVu0ScaleVectorXYZ
                return;
        L1395a8:
            r[16] = {};
            goto L1395d4;
            for (;;)
            {
            L1395b4:
                r[2].ud[0] = sx((r[16].uw[0] << 4) + call.sp());
                r[4].ud[0] = sx(r[2].uw[0] + 0xf0);
                r[5] = r[4];
                f[12] = DC_FIELD(CCharacter, lightScale, call.ram, r[22].uw[0]);
                if (call.callGuest(8, 0x122118, 0x1395d0)) // sceVu0ScaleVectorXYZ
                    return;
            L1395d0:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1395d4:
                r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1395b4))
                    return;
            }
        }
        f[0] = DC_FIELD(CCharacter, tint[0], call.ram, r[22].uw[0]);
        f[1] = bozo::fadd(call.ctx, DC_FIELD(CCharacter, ambientAddR, call.ram, r[22].uw[0]), f[0]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90), f[1]);
        f[0] = DC_FIELD(CCharacter, tint[1], call.ram, r[22].uw[0]);
        f[1] = bozo::fadd(call.ctx, DC_FIELD(CCharacter, ambientAddG, call.ram, r[22].uw[0]), f[0]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94), f[1]);
        f[0] = DC_FIELD(CCharacter, tint[2], call.ram, r[22].uw[0]);
        f[1] = bozo::fadd(call.ctx, DC_FIELD(CCharacter, ambientAddB, call.ram, r[22].uw[0]), f[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98) = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98), f[1]);
        f[1] = DC_FIELD(CCharacter, ambientAlpha, call.ram, r[22].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L139648;
        }
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x9c) = f[1];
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
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[22].uw[0]));
        if (call.callGuest(8, 0x12ed80, 0x139670)) // MGDraw
            return;
    L139670:
        r[16] = {};
        goto L1396a0;
        for (;;)
        {
        L13967c:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(DC_FIELD(CCharacter, cloths, call.ram, r[22].uw[0]) + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x13b640, 0x13969c)) // CCloth::Draw
                    return;
            }
        L13969c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1396a0:
            r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13967c))
                return;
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
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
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
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        f[20] = f[13];
        r[16] = r[5];
        r[3] = {};
        goto L138164;
        for (;;)
        {
        L138110:
            r[2].ud[0] = sx(r[17].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 2));
            r[18].ud[0] = sx(r[2].uw[0] + 0xd60);
            f[1] = bozo::ps2f::fromInt(DC_MEMBER(CharaFootSound, frame, call.ram, r[2].uw[0] + 0xd60));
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
            DC_MEMBER(CharaFootSound, frame, call.ram, r[18].uw[0]) = r[2].uw[0];
            DC_MEMBER(CharaFootSound, foot, call.ram, r[18].uw[0] + 0x8) = 0;
            DC_MEMBER(CharaFootSound, motion, call.ram, r[18].uw[0] + 0xc) = r[16].uw[0];
            goto L138170;
        L138160:
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L138164:
            r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x138110))
                return;
        }
    L138170:
        r[3] = {};
        goto L1381d8;
        for (;;)
        {
        L13817c:
            r[2].ud[0] = sx(r[17].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 2));
            r[18].ud[0] = sx(r[2].uw[0] + 0xd60);
            f[1] = bozo::ps2f::fromInt(DC_MEMBER(CharaFootSound, frame, call.ram, r[2].uw[0] + 0xd60));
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
            DC_MEMBER(CharaFootSound, frame, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
            DC_MEMBER(CharaFootSound, foot, call.ram, r[18].uw[0] + 0x8) = r[2].uw[0];
            DC_MEMBER(CharaFootSound, motion, call.ram, r[18].uw[0] + 0xc) = r[16].uw[0];
            goto L1381e4;
        L1381d4:
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1381d8:
            r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13817c))
                return;
        }
    L1381e4:
        r[2].ud[0] = 1;
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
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
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x156de0, 0x139180)) // CObject::SetRotation
            return;
    L139180:
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
        if (r[4].ud[0] != 0)
        {
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x128dc0, 0x1391a0)) // CFrame::SetRotation
                return;
        }
    L1391a0:
        r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[16].uw[0]));
        if (r[4].ud[0] != 0)
        {
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x128dc0, 0x1391c0)) // CFrame::SetRotation
                return;
        }
    L1391c0:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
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
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        if (call.callGuest(8, 0x156fb0, 0x139280)) // CObject::SetScale
            return;
    L139280:
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
        if (r[4].ud[0] != 0)
        {
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x127f50, 0x1392a0)) // CFrame::SetScale
                return;
        }
    L1392a0:
        r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[16].uw[0]));
        if (r[4].ud[0] != 0)
        {
            f[12] = f[22];
            f[13] = f[21];
            f[14] = f[20];
            if (call.callGuest(8, 0x127f50, 0x1392c0)) // CFrame::SetScale
                return;
        }
    L1392c0:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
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
        for (;;)
        {
        L13830c:
            if (sd(r[5].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(CharaEvent, motion, call.ram, ((((r[7].uw[0] << 2) + r[7].uw[0]) << 2) + r[4].uw[0]) + 0xdf4));
                if (r[3].ud[0] != r[5].ud[0])
                    goto L138350;
            }
            r[6].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx((((r[7].uw[0] << 2) + r[7].uw[0]) << 2) + r[4].uw[0]);
            DC_MEMBER(CharaEvent, sound, call.ram, r[3].uw[0] + 0xdf0) = r[6].uw[0];
            DC_MEMBER(CharaEvent, frame, call.ram, r[3].uw[0] + 0xde8) = r[6].uw[0];
            DC_MEMBER(CharaEvent, word10, call.ram, r[3].uw[0] + 0xdf8) = 0;
        L138350:
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L138354:
            r[3].ud[0] = sd(r[7].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13830c))
                return;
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
        for (;;)
        {
        L137eac:
            r[5].ud[0] = sx((((r[6].uw[0] << 1) + r[6].uw[0]) << 4) + r[4].uw[0]);
            DC_MEMBER(CFakePointLight, active, call.ram, r[5].uw[0] + 0xd28) = 0;
            r[3].ud[0] = 0xffffffffbf800000ull;
            DC_MEMBER(CFakePointLight, positionW, call.ram, r[5].uw[0] + 0xd2c) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L137ecc:
            r[3].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x137eac))
                return;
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
        DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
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
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x156b24))
            return;
    L156b24:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a13c0;
        DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4] = r[16];
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x156b44))
            return;
    L156b44:
        r[2] = r[16];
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
        DC_FIELD(CNPCharacter, on, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, shown, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, ambientR, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, ambientG, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, ambientB, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, fadeStep, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, fadeStepOnce, call.ram, r[16].uw[0]) = 0xffffffff;
        r[2].ud[0] = 0x40e00000;
        DC_FIELD(CNPCharacter, wordB0, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(CNPCharacter, textureGroup, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, word1468, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, talkVariants, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, homeReady, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, name, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        r[4] = r[16];
        if (call.callGuest(8, 0x156350, 0x156a44)) // CNPCharacter::ClearSeq
            return;
    L156a44:
        DC_FIELD(CNPCharacter, partsNo, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, word1480, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CNPCharacter, stepHidden, call.ram, r[16].uw[0]) = 0;
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CNPCharacter, word1490, call.ram, r[16].uw[0]) = r[3].uw[0];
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
        DC_FIELD(CNPCharacter, seqNow, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CNPCharacter, seqNext, call.ram, r[4].uw[0]) = 0;
        r[3].ud[0] = 1;
        DC_FIELD(CNPCharacter, seqOn, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[5] = {};
        goto L156384;
        for (;;)
        {
        L15636c:
            r[3].ud[0] = sx((((r[5].uw[0] << 2) + r[5].uw[0]) << 4) + r[4].uw[0]);
            DC_MEMBER(CNPCharacter, seqs[0].kind, call.ram, r[3].uw[0] + 0x11c0) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L156384:
            r[3].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x15636c))
                return;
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
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, on, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L155fd8;
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, rootFrame, call.ram, r[16].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L155fd8:
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(CNPCharacter, shown, call.ram, r[16].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CNPCharacter, stepHidden, call.ram, r[16].uw[0]));
                if (r[2].ud[0] == 0)
                    goto L156004;
            }
            r[4] = r[16];
            if (call.callGuest(8, 0x138530, 0x156004)) // CCharacter::Step
                return;
        L156004:
            r[3].ud[0] = sx(DC_FIELD(CNPCharacter, fadeStep, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CNPCharacter, fadeStepOnce, call.ram, r[16].uw[0]));
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L156034;
            }
            r[3] = r[2];
        L156034:
            DC_FIELD(CNPCharacter, fadeStepOnce, call.ram, r[16].uw[0]) = 0xffffffff;
            r[2].ud[0] = sx(DC_FIELD(CNPCharacter, shown, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                f[1] = DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
                DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]) = f[0];
            }
            else
            {
                f[1] = DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
                DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]) = f[0];
            }
            f[1] = DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1560a0;
            }
            DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]) = 0;
        L1560a0:
            f[1] = DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]);
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1560c4;
            }
            DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]) = r[2].uw[0];
        L1560c4:
            r[4] = r[16];
            if (call.callGuest(8, 0x156140, 0x1560d0)) // CNPCharacter::PlaySeq
                return;
        }
    L1560d0:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x155fb0, 0x156004, 0x1560d0);

    // CFakePointLight::CFakePointLight(): a fake point light set up.
    DC_ROUTINE(0x156b60, "__ct__15CFakePointLightFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x43000000;
        DC_FIELD(CFakePointLight, colorA, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFakePointLight, colorB, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFakePointLight, colorG, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFakePointLight, colorR, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFakePointLight, nearDist, call.ram, r[4].uw[0]) = 0x41200000;
        DC_FIELD(CFakePointLight, farDist, call.ram, r[4].uw[0]) = 0x428c0000;
        DC_FIELD(CFakePointLight, active, call.ram, r[4].uw[0]) = 0;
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
        DC_FIELD(CObject, vtable, call.ram, r[4].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x157050, 0x157034)) // CObject::Initialize
            return;
    L157034:
        r[2] = r[16];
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
        call.close(0x10, saves);
    }
    DC_RESUMES(0x138020, 0x138034);

    // zcross(float, float *, float *, float *): a leaf (no calls).
    DC_ROUTINE(0x1373e0, "zcross__FfPfPfPf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[5] = DC_FIELD(FVector, x, call.ram, r[4].uw[0]);
        f[4] = bozo::fsub(call.ctx, DC_FIELD(FVector, x, call.ram, r[5].uw[0]), f[5]);
        f[3] = bozo::fsub(call.ctx, DC_FIELD(FVector, y, call.ram, r[5].uw[0]), DC_FIELD(FVector, y, call.ram, r[4].uw[0]));
        f[1] = DC_FIELD(FVector, z, call.ram, r[4].uw[0]);
        f[2] = bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[12], f[1]), bozo::fsub(call.ctx, DC_FIELD(FVector, z, call.ram, r[5].uw[0]), f[1]));
        DC_FIELD(FVector, x, call.ram, r[6].uw[0]) = bozo::fadd(call.ctx, f[5], bozo::fmul(call.ctx, f[2], f[4]));
        f[1] = DC_FIELD(FVector, y, call.ram, r[4].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fmul(call.ctx, f[2], f[3]));
        DC_FIELD(FVector, y, call.ram, r[6].uw[0]) = f[0];
        DC_FIELD(FVector, z, call.ram, r[6].uw[0]) = f[12];
        r[3].ud[0] = 0x3f800000;
        DC_FIELD(FVector, w, call.ram, r[6].uw[0]) = r[3].uw[0];
        return;
    }

    // scissior(float (*)[4], float (*)[4], float (*)[4], float): it calls zcross, printf.
    DC_ROUTINE(0x137440, "scissior__FPA4_fPA4_fPA4_ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xc0}, {30, 0xb0}, {23, 0xa0}, {22, 0x90},
                                                                    {21, 0x80}, {20, 0x70}, {19, 0x60}, {18, 0x50},
                                                                    {17, 0x40}, {16, 0x30}};
        switch (call.from)
        {
        case 0x1374d4: goto L1374d4;
        case 0x1376d4: goto L1376d4;
        case 0x137750: goto L137750;
        case 0x13778c: goto L13778c;
        case 0x1377c8: goto L1377c8;
        case 0x13780c: goto L13780c;
        case 0x13784c: goto L13784c;
        case 0x137890: goto L137890;
        case 0x1378e4: goto L1378e4;
        case 0x137920: goto L137920;
        case 0x13795c: goto L13795c;
        case 0x137998: goto L137998;
        case 0x1379d4: goto L1379d4;
        case 0x137a10: goto L137a10;
        case 0x137a4c: goto L137a4c;
        case 0x137a88: goto L137a88;
        case 0x137ac4: goto L137ac4;
        case 0x137b1c: goto L137b1c;
        case 0x137b58: goto L137b58;
        case 0x137b98: goto L137b98;
        case 0x137c2c: goto L137c2c;
        case 0x137c8c: goto L137c8c;
        case 0x137d00: goto L137d00;
        case 0x137d60: goto L137d60;
        case 0x137ba8: goto L137ba8;
        case 0x137da0: goto L137da0;
        case 0x137db4: goto L137db4;
        case 0x137de8: goto L137de8;
        default: break;
        }
        call.open(0x110, saves);
        DC_MEMBER(FloatSaves, f30, call.ram, call.sp() + 0x28) = f[30];
        DC_MEMBER(FloatSaves, f29, call.ram, call.sp() + 0x24) = f[29];
        DC_MEMBER(FloatSaves, f28, call.ram, call.sp() + 0x20) = f[28];
        DC_MEMBER(FloatSaves, f27, call.ram, call.sp() + 0x1c) = f[27];
        DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x18) = f[26];
        DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14) = f[25];
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        f[30] = f[12];
        r[16] = {};
        r[4] = {};
        r[5] = {};
        r[6] = {};
        r[7] = {};
        r[8] = {};
        r[9] = {};
        r[10] = {};
        r[11] = {};
        goto L137564;
        for (;;)
        {
        L1374d4:
            r[12].ud[0] = sx(r[11].uw[0] << 4);
            r[3].ud[0] = sx((r[11].uw[0] << 2) + call.sp());
            r[13].ud[0] = sx(r[3].uw[0] + 0xf0);
            word(call, r[13].uw[0]) = bozo::fsub(call.ctx, word(call, (r[12].uw[0] + r[21].uw[0]) + 0x8), f[30]);
            r[2].ud[0] = sx(r[3].uw[0] + 0x100);
            word(call, r[2].uw[0]) = bozo::fsub(call.ctx, word(call, (r[12].uw[0] + r[20].uw[0]) + 0x8), f[30]);
            f[1] = word(call, r[13].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L137530;
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            goto L137534;
        L137530:
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L137534:
            f[1] = word(call, r[2].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L13755c;
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            goto L137560;
        L13755c:
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L137560:
            r[11].ud[0] = sx(r[11].uw[0] + 0x1);
        L137564:
            r[2].ud[0] = sd(r[11].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1374d4))
                return;
        }
        f[2] = DC_MEMBER(ScissiorFrame, depthA[1], call.ram, call.sp() + 0xf4);
        f[22] = bozo::fmul(call.ctx, DC_MEMBER(ScissiorFrame, depthA[0], call.ram, call.sp() + 0xf0), f[2]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L137598;
        }
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L137598:
        f[3] = DC_MEMBER(ScissiorFrame, depthA[2], call.ram, call.sp() + 0xf8);
        f[23] = bozo::fmul(call.ctx, f[2], f[3]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1375bc;
        }
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1375bc:
        f[24] = bozo::fmul(call.ctx, f[3], DC_MEMBER(ScissiorFrame, depthA[0], call.ram, call.sp() + 0xf0));
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[24], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1375e0;
        }
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1375e0:
        f[20] = DC_MEMBER(ScissiorFrame, depthB[1], call.ram, call.sp() + 0x104);
        f[25] = bozo::fmul(call.ctx, DC_MEMBER(ScissiorFrame, depthB[0], call.ram, call.sp() + 0x100), f[20]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[25], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L137608;
        }
        r[10].ud[0] = sx(r[10].uw[0] + 0x1);
    L137608:
        f[21] = DC_MEMBER(ScissiorFrame, depthB[2], call.ram, call.sp() + 0x108);
        f[27] = bozo::fmul(call.ctx, f[20], f[21]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[27], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L13762c;
        }
        r[10].ud[0] = sx(r[10].uw[0] + 0x1);
    L13762c:
        f[29] = bozo::fmul(call.ctx, f[21], DC_MEMBER(ScissiorFrame, depthB[0], call.ram, call.sp() + 0x100));
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[29], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L137650;
        }
        r[10].ud[0] = sx(r[10].uw[0] + 0x1);
    L137650:
        f[1] = bozo::fmul(call.ctx, DC_MEMBER(ScissiorFrame, depthA[0], call.ram, call.sp() + 0xf0), DC_MEMBER(ScissiorFrame, depthB[0], call.ram, call.sp() + 0x100));
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L137678;
        }
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
    L137678:
        f[26] = bozo::fmul(call.ctx, f[2], f[20]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[26], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L137698;
        }
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
    L137698:
        f[28] = bozo::fmul(call.ctx, f[3], f[21]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[28], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1376b8;
        }
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
    L1376b8:
        r[2].ud[0] = sx(r[8].uw[0] + r[10].uw[0]);
        r[5].ud[0] = sx(r[9].uw[0] + r[2].uw[0]);
        if (r[5].ud[0] == 0)
        {
            r[4] = {};
            goto L1376e8;
            for (;;)
            {
            L1376d4:
                lq(call.ram, r[21].uw[0], &r[3]);
                r[2].ud[0] = sx(r[22].uw[0] + (r[4].uw[0] << 4));
                sq(call.ram, r[2].uw[0], &r[3]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1376e8:
                r[2].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1376d4))
                    return;
            }
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 4;
            if (r[5].ud[0] == r[2].ud[0])
            {
                if (r[9].ud[0] == 0)
                {
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[22], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L137750;
                    }
                    r[2] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    f[12] = f[30];
                    r[4] = r[21];
                    r[5].ud[0] = sx(r[21].uw[0] + 0x10);
                    if (call.callGuest(8, 0x1373e0, 0x137750)) // zcross
                        return;
                L137750:
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[23], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L13778c;
                    }
                    r[2] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    f[12] = f[30];
                    r[4].ud[0] = sx(r[21].uw[0] + 0x10);
                    r[5].ud[0] = sx(r[21].uw[0] + 0x20);
                    if (call.callGuest(8, 0x1373e0, 0x13778c)) // zcross
                        return;
                L13778c:
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[24], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1377c8;
                    }
                    r[2] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    f[12] = f[30];
                    r[4].ud[0] = sx(r[21].uw[0] + 0x20);
                    r[5] = r[21];
                    if (call.callGuest(8, 0x1373e0, 0x1377c8)) // zcross
                        return;
                L1377c8:
                    f[1] = bozo::fmul(call.ctx, DC_MEMBER(ScissiorFrame, depthB[0], call.ram, call.sp() + 0x100), f[21]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L13780c;
                    }
                    r[2] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    f[12] = f[30];
                    r[4] = r[20];
                    r[5].ud[0] = sx(r[20].uw[0] + 0x20);
                    if (call.callGuest(8, 0x1373e0, 0x13780c)) // zcross
                        return;
                L13780c:
                    f[1] = bozo::fmul(call.ctx, f[21], f[20]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L13784c;
                    }
                    r[2] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    f[12] = f[30];
                    r[4].ud[0] = sx(r[20].uw[0] + 0x20);
                    r[5].ud[0] = sx(r[20].uw[0] + 0x10);
                    if (call.callGuest(8, 0x1373e0, 0x13784c)) // zcross
                        return;
                L13784c:
                    f[1] = bozo::fmul(call.ctx, f[20], DC_MEMBER(ScissiorFrame, depthB[0], call.ram, call.sp() + 0x100));
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L137da0;
                    }
                    r[2] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    f[12] = f[30];
                    r[4].ud[0] = sx(r[20].uw[0] + 0x10);
                    r[5] = r[20];
                    if (call.callGuest(8, 0x1373e0, 0x137890)) // zcross
                        return;
                L137890:
                    goto L137da0;
                }
            }
            r[2].ud[0] = sx(r[5].uw[0] - 0x3);
            r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1378e4;
                }
                r[2] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                f[12] = f[30];
                r[4] = r[21];
                r[5] = r[20];
                if (call.callGuest(8, 0x1373e0, 0x1378e4)) // zcross
                    return;
            L1378e4:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[22], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L137920;
                }
                r[2] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                f[12] = f[30];
                r[4] = r[21];
                r[5].ud[0] = sx(r[21].uw[0] + 0x10);
                if (call.callGuest(8, 0x1373e0, 0x137920)) // zcross
                    return;
            L137920:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[25], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L13795c;
                }
                r[2] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                f[12] = f[30];
                r[4] = r[20];
                r[5].ud[0] = sx(r[20].uw[0] + 0x10);
                if (call.callGuest(8, 0x1373e0, 0x13795c)) // zcross
                    return;
            L13795c:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[26], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L137998;
                }
                r[2] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                f[12] = f[30];
                r[4].ud[0] = sx(r[21].uw[0] + 0x10);
                r[5].ud[0] = sx(r[20].uw[0] + 0x10);
                if (call.callGuest(8, 0x1373e0, 0x137998)) // zcross
                    return;
            L137998:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[27], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1379d4;
                }
                r[2] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                f[12] = f[30];
                r[4].ud[0] = sx(r[20].uw[0] + 0x10);
                r[5].ud[0] = sx(r[20].uw[0] + 0x20);
                if (call.callGuest(8, 0x1373e0, 0x1379d4)) // zcross
                    return;
            L1379d4:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[23], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L137a10;
                }
                r[2] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                f[12] = f[30];
                r[4].ud[0] = sx(r[21].uw[0] + 0x10);
                r[5].ud[0] = sx(r[21].uw[0] + 0x20);
                if (call.callGuest(8, 0x1373e0, 0x137a10)) // zcross
                    return;
            L137a10:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[28], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L137a4c;
                }
                r[2] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                f[12] = f[30];
                r[4].ud[0] = sx(r[21].uw[0] + 0x20);
                r[5].ud[0] = sx(r[20].uw[0] + 0x20);
                if (call.callGuest(8, 0x1373e0, 0x137a4c)) // zcross
                    return;
            L137a4c:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[24], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L137a88;
                }
                r[2] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                f[12] = f[30];
                r[4].ud[0] = sx(r[21].uw[0] + 0x20);
                r[5] = r[21];
                if (call.callGuest(8, 0x1373e0, 0x137a88)) // zcross
                    return;
            L137a88:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[29], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L137da0;
                }
                r[2] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                f[12] = f[30];
                r[4].ud[0] = sx(r[20].uw[0] + 0x20);
                r[5] = r[20];
                if (call.callGuest(8, 0x1373e0, 0x137ac4)) // zcross
                    return;
            L137ac4:
            }
            else
            {
                r[2].ud[0] = 5;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[17] = {};
                    r[18] = {};
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L137b24;
                    }
                    r[2] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    f[12] = f[30];
                    r[4] = r[21];
                    r[5] = r[20];
                    if (call.callGuest(8, 0x1373e0, 0x137b1c)) // zcross
                        return;
                L137b1c:
                    goto L137b9c;
                L137b24:
                    {
                        const bool c = bozo::ps2f::lt(f[26], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L137b64;
                    }
                    r[2] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    f[12] = f[30];
                    r[4].ud[0] = sx(r[21].uw[0] + 0x10);
                    r[5].ud[0] = sx(r[20].uw[0] + 0x10);
                    if (call.callGuest(8, 0x1373e0, 0x137b58)) // zcross
                        return;
                L137b58:
                    r[17].ud[0] = 1;
                    goto L137b9c;
                L137b64:
                    {
                        const bool c = bozo::ps2f::lt(f[28], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L137b9c;
                    }
                    r[2] = r[16];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    f[12] = f[30];
                    r[4].ud[0] = sx(r[21].uw[0] + 0x20);
                    r[5].ud[0] = sx(r[20].uw[0] + 0x20);
                    if (call.callGuest(8, 0x1373e0, 0x137b98)) // zcross
                        return;
                L137b98:
                    r[17].ud[0] = 2;
                L137b9c:
                    r[23] = {};
                    goto L137d7c;
                    for (;;)
                    {
                    L137ba8:
                        r[19].ud[0] = sx(r[17].uw[0] + 0x1);
                        r[1].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[19] = {};
                        }
                        if (r[18].ud[0] == 0)
                        {
                            r[30].ud[0] = sx(r[17].uw[0] << 2);
                            r[3].ud[0] = sx(r[30].uw[0] + call.sp());
                            word(call, call.sp() + 0xd0) = r[19].uw[0] << 2;
                            r[2].ud[0] = sx(word(call, call.sp() + 0xd0) + call.sp());
                            f[1] = bozo::fmul(call.ctx, word(call, r[3].uw[0] + 0xf0), word(call, r[2].uw[0] + 0xf0));
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L137c30;
                            }
                            r[4].ud[0] = sx(r[21].uw[0] + (r[17].uw[0] << 4));
                            r[5].ud[0] = sx(r[21].uw[0] + (r[19].uw[0] << 4));
                            r[2] = r[16];
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                            f[12] = f[30];
                            if (call.callGuest(8, 0x1373e0, 0x137c2c)) // zcross
                                return;
                        L137c2c:
                            r[18] = {};
                        L137c30:
                            r[3].ud[0] = sx(r[30].uw[0] + call.sp());
                            r[2].ud[0] = sx(word(call, call.sp() + 0xd0) + call.sp());
                            f[1] = bozo::fmul(call.ctx, word(call, r[3].uw[0] + 0x100), word(call, r[2].uw[0] + 0x100));
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L137d64;
                            }
                            r[4].ud[0] = sx(r[20].uw[0] + (r[17].uw[0] << 4));
                            r[5].ud[0] = sx(r[20].uw[0] + (r[19].uw[0] << 4));
                            r[2] = r[16];
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                            f[12] = f[30];
                            if (call.callGuest(8, 0x1373e0, 0x137c8c)) // zcross
                                return;
                        L137c8c:
                            r[18].ud[0] = 1;
                        }
                        else
                        {
                            r[30].ud[0] = sx(r[17].uw[0] << 2);
                            r[3].ud[0] = sx(r[30].uw[0] + call.sp());
                            word(call, call.sp() + 0xe0) = r[19].uw[0] << 2;
                            r[2].ud[0] = sx(word(call, call.sp() + 0xe0) + call.sp());
                            f[1] = bozo::fmul(call.ctx, word(call, r[3].uw[0] + 0x100), word(call, r[2].uw[0] + 0x100));
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L137d04;
                            }
                            r[4].ud[0] = sx(r[20].uw[0] + (r[17].uw[0] << 4));
                            r[5].ud[0] = sx(r[20].uw[0] + (r[19].uw[0] << 4));
                            r[2] = r[16];
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                            f[12] = f[30];
                            if (call.callGuest(8, 0x1373e0, 0x137d00)) // zcross
                                return;
                        L137d00:
                            r[18].ud[0] = 1;
                        L137d04:
                            r[3].ud[0] = sx(r[30].uw[0] + call.sp());
                            r[2].ud[0] = sx(word(call, call.sp() + 0xe0) + call.sp());
                            f[1] = bozo::fmul(call.ctx, word(call, r[3].uw[0] + 0xf0), word(call, r[2].uw[0] + 0xf0));
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L137d64;
                            }
                            r[4].ud[0] = sx(r[21].uw[0] + (r[17].uw[0] << 4));
                            r[5].ud[0] = sx(r[21].uw[0] + (r[19].uw[0] << 4));
                            r[2] = r[16];
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[6].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                            f[12] = f[30];
                            if (call.callGuest(8, 0x1373e0, 0x137d60)) // zcross
                                return;
                        L137d60:
                            r[18] = {};
                        }
                    L137d64:
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                        r[1].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[17] = {};
                        }
                        r[23].ud[0] = sx(r[23].uw[0] + 0x1);
                    L137d7c:
                        r[2].ud[0] = sd(r[23].ud[0]) < 3 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x137ba8))
                            return;
                    }
                    goto L137da0;
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x298f18;
                if (call.callGuest(8, 0x104698, 0x137da0)) // printf
                    return;
            }
        L137da0:
            if (r[16].ud[0] == 0)
            {
                r[4] = {};
                goto L137dc8;
                for (;;)
                {
                L137db4:
                    lq(call.ram, r[21].uw[0], &r[3]);
                    r[2].ud[0] = sx(r[22].uw[0] + (r[4].uw[0] << 4));
                    sq(call.ram, r[2].uw[0], &r[3]);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L137dc8:
                    r[2].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x137db4))
                        return;
                }
            }
            else
            {
                r[4] = r[16];
                goto L137e08;
                for (;;)
                {
                L137de8:
                    r[2].ud[0] = sx(r[22].uw[0] + ((r[4].uw[0] - r[16].uw[0]) << 4));
                    lq(call.ram, r[2].uw[0], &r[3]);
                    r[2].ud[0] = sx(r[22].uw[0] + (r[4].uw[0] << 4));
                    sq(call.ram, r[2].uw[0], &r[3]);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L137e08:
                    r[2].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x137de8))
                        return;
                }
            }
            r[2] = r[16];
        }
        f[30] = DC_MEMBER(FloatSaves, f30, call.ram, call.sp() + 0x28);
        f[29] = DC_MEMBER(FloatSaves, f29, call.ram, call.sp() + 0x24);
        f[28] = DC_MEMBER(FloatSaves, f28, call.ram, call.sp() + 0x20);
        f[27] = DC_MEMBER(FloatSaves, f27, call.ram, call.sp() + 0x1c);
        f[26] = DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x18);
        f[25] = DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14);
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x110, saves);
    }
    DC_RESUMES(0x137440, 0x1374d4, 0x1376d4, 0x137750, 0x13778c, 0x1377c8, 0x13780c, 0x13784c, 0x137890, 0x1378e4,
               0x137920, 0x13795c, 0x137998, 0x1379d4, 0x137a10, 0x137a4c, 0x137a88, 0x137ac4, 0x137b1c, 0x137b58,
               0x137b98, 0x137c2c, 0x137c8c, 0x137d00, 0x137d60, 0x137ba8, 0x137da0, 0x137db4, 0x137de8);

    // CVisualVu1::SetMDTDataAddress(unsigned int *): a leaf (no calls).
    DC_ROUTINE(0x137e80, "SetMDTDataAddress__10CVisualVu1FPUi", leaf, v0)
    {
        return;
    }

    // CVisualVu1::GetMDTDataAddress(): a leaf (no calls).
    DC_ROUTINE(0x137e90, "GetMDTDataAddress__10CVisualVu1Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        return;
    }

    // CCharacter::SetPointLight(float *, float, float, float, float, float, float): it calls sceVu0CopyVector.
    DC_ROUTINE(0x137ee0, "SetPointLight__10CCharacterFPfffffff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x137f70: goto L137f70;
        case 0x137f38: goto L137f38;
        default: break;
        }
        call.open(0x60, saves);
        DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14) = f[25];
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        f[25] = f[12];
        f[24] = f[13];
        f[23] = f[14];
        f[22] = f[15];
        f[21] = f[16];
        f[20] = f[17];
        r[4] = {};
        goto L137fa4;
    L137f38:
        r[18].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 4);
        r[3].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + 0xd28);
        r[2].ud[0] = sx(DC_MEMBER(CFakePointLight, active, call.ram, r[3].uw[0] + 0xd28));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            DC_MEMBER(CFakePointLight, active, call.ram, r[5].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[3].uw[0] + 0xd00);
            r[5] = r[16];
            if (call.callGuest(8, 0x121830, 0x137f70)) // sceVu0CopyVector
                return;
        L137f70:
            f[0] = word(call, r[16].uw[0] + 0xc);
            r[2].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
            DC_MEMBER(CFakePointLight, positionW, call.ram, r[2].uw[0] + 0xd2c) = f[0];
            DC_MEMBER(CFakePointLight, nearDist, call.ram, r[2].uw[0] + 0xd20) = f[25];
            DC_MEMBER(CFakePointLight, farDist, call.ram, r[2].uw[0] + 0xd24) = f[24];
            DC_MEMBER(CFakePointLight, colorR, call.ram, r[2].uw[0] + 0xd10) = f[23];
            DC_MEMBER(CFakePointLight, colorG, call.ram, r[2].uw[0] + 0xd14) = f[22];
            DC_MEMBER(CFakePointLight, colorB, call.ram, r[2].uw[0] + 0xd18) = f[21];
            DC_MEMBER(CFakePointLight, colorA, call.ram, r[2].uw[0] + 0xd1c) = f[20];
            r[2].ud[0] = 1;
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L137fa4:
            r[2].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x137f38))
                    return;
                goto L137f38;
            }
            r[2] = {};
        }
        f[25] = DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14);
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x60, saves);
    }
    DC_RESUMES(0x137ee0, 0x137f70, 0x137f38);

    // CCharacter::InitializeTexAnime(CTexAnimeData *, int): it calls CTextureAnime::Initialize.
    DC_ROUTINE(0x137ff0, "InitializeTexAnime__10CCharacterFP13CTexAnimeDatai", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x138004: goto L138004;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0xdc);
        if (call.callGuest(8, 0x167820, 0x138004)) // CTextureAnime::Initialize
            return;
    L138004:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x137ff0, 0x138004);

    // CCharacter::SetFootSoundID(int): a leaf (no calls).
    DC_ROUTINE(0x138210, "SetFootSoundID__10CCharacterFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CCharacter, footSoundId, call.ram, r[4].uw[0]) = r[5].uw[0];
        return;
    }

    // CCharacter::EventEnable(int): a leaf (no calls).
    DC_ROUTINE(0x138230, "EventEnable__10CCharacterFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CCharacter, eventsOn, call.ram, r[4].uw[0]) = r[5].uw[0];
        return;
    }

    // CCharacter::SetEvent(float, int, int, int): it calls fptosi.
    DC_ROUTINE(0x138240, "SetEvent__10CCharacterFfiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1382ac: goto L1382ac;
        case 0x138270: goto L138270;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[5] = {};
        goto L1382c8;
        for (;;)
        {
        L138270:
            r[3].ud[0] = sx(r[4].uw[0] + (((r[5].uw[0] << 2) + r[5].uw[0]) << 2));
            r[19].ud[0] = sx(r[3].uw[0] + 0xde8);
            f[1] = bozo::ps2f::fromInt(DC_MEMBER(CCharacter, events[0].frame, call.ram, r[3].uw[0] + 0xde8));
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1382c4;
            }
            if (call.callGuest(8, 0x1110b0, 0x1382ac)) // fptosi
                return;
        L1382ac:
            word(call, r[19].uw[0]) = r[2].uw[0];
            word(call, r[19].uw[0] + 0x4) = r[18].uw[0];
            word(call, r[19].uw[0] + 0x8) = r[17].uw[0];
            word(call, r[19].uw[0] + 0xc) = r[16].uw[0];
            goto L1382d4;
        L1382c4:
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1382c8:
            r[3].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x138270))
                return;
        }
    L1382d4:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x138240, 0x1382ac, 0x138270);

    // CCharacter::SetMotionCamera(CCamera *): a leaf (no calls).
    DC_ROUTINE(0x138370, "SetMotionCamera__10CCharacterFP7CCamera", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x13837c: goto L13837c;
        default: break;
        }
        r[6] = {};
        goto L138398;
        for (;;)
        {
        L13837c:
            r[3].ud[0] = sx(DC_ELEMENT(CCharacter, motionTypes, call.ram, ((r[6].uw[0] << 2) + r[4].uw[0]) + 0xc20));
            if (r[3].ud[0] != 0)
            {
                DC_FIELD(MotionSlot, state.camera, call.ram, r[3].uw[0]) = r[5].uw[0];
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L138398:
            r[3].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13837c))
                return;
        }
        return;
    }
    DC_RESUMES(0x138370, 0x13837c);

    // CCharacter::GetMotionInfo(int): it calls CCharacter::GetMotionParam.
    DC_ROUTINE(0x138470, "GetMotionInfo__10CCharacterFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x138490: goto L138490;
        default: break;
        }
        call.open(0x20, saves);
        r[6].ud[0] = sx(call.sp() + 0x1c);
        r[7] = {};
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x1383b0, 0x138490)) // CCharacter::GetMotionParam
            return;
    L138490:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(MotionSlot, motionInfo, call.ram, r[2].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[2] = {};
                goto L1384c8;
            }
            r[2].ud[0] = sx(r[3].uw[0] + (word(call, call.sp() + 0x1c) << 4));
        }
    L1384c8:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x138470, 0x138490);

    // CCharacter::GetNowTime(): it calls CCharacter::GetMotionParam.
    DC_ROUTINE(0x1384e0, "GetNowTime__10CCharacterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x138504: goto L138504;
        default: break;
        }
        call.open(0x20, saves);
        r[5].ud[0] = sx(DC_FIELD(CCharacter, motionNo, call.ram, r[4].uw[0]));
        r[6].ud[0] = sx(call.sp() + 0x1c);
        r[7] = {};
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x1383b0, 0x138504)) // CCharacter::GetMotionParam
            return;
    L138504:
        if (r[2].ud[0] != 0)
        {
            f[0] = DC_FIELD(MotionSlot, state.time, call.ram, r[2].uw[0]);
        }
        else
        {
            f[0] = 0;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1384e0, 0x138504);

    // CCharacter::ClothFloor(int): a leaf (no calls).
    DC_ROUTINE(0x138f70, "ClothFloor__10CCharacterFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x138f7c: goto L138f7c;
        default: break;
        }
        r[7] = {};
        goto L138f9c;
        for (;;)
        {
        L138f7c:
            r[6].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(DC_ELEMENT(CCharacter, clothSlots, call.ram, DC_FIELD(CCharacter, cloths, call.ram, r[4].uw[0]) + r[6].uw[0]));
            if (r[3].ud[0] != 0)
            {
                DC_FIELD(CCloth, floorOn, call.ram, r[3].uw[0]) = r[5].uw[0];
            }
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L138f9c:
            r[3].ud[0] = sd(r[7].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x138f7c))
                return;
        }
        return;
    }
    DC_RESUMES(0x138f70, 0x138f7c);

    // CCharacter::SetPosition(float *): it calls CCharacter::SetPosition.
    DC_ROUTINE(0x1390e0, "SetPosition__10CCharacterFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1390fc: goto L1390fc;
        default: break;
        }
        call.open(0x10, saves);
        f[12] = DC_FIELD(FVector, x, call.ram, r[5].uw[0]);
        f[13] = DC_FIELD(FVector, y, call.ram, r[5].uw[0]);
        f[14] = DC_FIELD(FVector, z, call.ram, r[5].uw[0]);
        if (call.callGuest(8, 0x138fb0, 0x1390fc)) // CCharacter::SetPosition
            return;
    L1390fc:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1390e0, 0x1390fc);

    // CCharacter::SetRotation(float *): it calls CCharacter::SetRotation.
    DC_ROUTINE(0x1391e0, "SetRotation__10CCharacterFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1391fc: goto L1391fc;
        default: break;
        }
        call.open(0x10, saves);
        f[12] = DC_FIELD(FVector, x, call.ram, r[5].uw[0]);
        f[13] = DC_FIELD(FVector, y, call.ram, r[5].uw[0]);
        f[14] = DC_FIELD(FVector, z, call.ram, r[5].uw[0]);
        if (call.callGuest(8, 0x139150, 0x1391fc)) // CCharacter::SetRotation
            return;
    L1391fc:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1391e0, 0x1391fc);

    // CCharacter::SetScale(float *): it calls CCharacter::SetScale.
    DC_ROUTINE(0x1392e0, "SetScale__10CCharacterFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1392fc: goto L1392fc;
        default: break;
        }
        call.open(0x10, saves);
        f[12] = DC_FIELD(FVector, x, call.ram, r[5].uw[0]);
        f[13] = DC_FIELD(FVector, y, call.ram, r[5].uw[0]);
        f[14] = DC_FIELD(FVector, z, call.ram, r[5].uw[0]);
        if (call.callGuest(8, 0x139250, 0x1392fc)) // CCharacter::SetScale
            return;
    L1392fc:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1392e0, 0x1392fc);

    // CCharacter::DrawShadow(): it calls CFrame::SetScale, CFrame::SetRotation, CFrame::SetPosition, MGDrawShadowFast.
    DC_ROUTINE(0x139700, "DrawShadow__10CCharacterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13974c: goto L13974c;
        case 0x139764: goto L139764;
        case 0x139780: goto L139780;
        case 0x139798: goto L139798;
        case 0x1397a8: goto L1397a8;
        case 0x1397cc: goto L1397cc;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x250f40;
            r[3].ud[0] = sx(call.sp() + 0x40);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[16].uw[0]));
            f[12] = DC_FIELD(CCharacter, scaleX, call.ram, r[16].uw[0]);
            f[13] = DC_FIELD(CCharacter, scaleY, call.ram, r[16].uw[0]);
            f[14] = DC_FIELD(CCharacter, scaleZ, call.ram, r[16].uw[0]);
            if (call.callGuest(8, 0x127f50, 0x13974c)) // CFrame::SetScale
                return;
        L13974c:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x139764))
                return;
        L139764:
            r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[16].uw[0]));
            r[17].ud[0] = sx(call.sp() + 0x34);
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
            f[13] = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
            if (call.callGuest(8, 0x128dc0, 0x139780)) // CFrame::SetRotation
                return;
        L139780:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x139798))
                return;
        L139798:
            r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x127ee0, 0x1397a8)) // CFrame::SetPosition
                return;
        L1397a8:
            f[1] = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7f68));
            DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = f[0];
            r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[6].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1303b0, 0x1397cc)) // MGDrawShadowFast
                return;
        }
    L1397cc:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x139700, 0x13974c, 0x139764, 0x139780, 0x139798, 0x1397a8, 0x1397cc);

    // CCharacter::DeleteExtendTexture(int): it calls CTextureAnime::LoadCFGFile, CTextureManager::DeleteTextureBlock,
    // CTextureManager::LoadTextureBlockEX.
    DC_ROUTINE(0x1398d0, "DeleteExtendTexture__10CCharacterFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x139904: goto L139904;
        case 0x139958: goto L139958;
        case 0x139970: goto L139970;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[5].ud[0] = sx(DC_FIELD(CCharacter, infoCopy, call.ram, r[4].uw[0]));
        if (r[5].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[17].uw[0] + 0xdc);
            r[6].ud[0] = sx(DC_FIELD(CCharacter, infoSize, call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x167bc0, 0x139904)) // CTextureAnime::LoadCFGFile
                return;
        }
    L139904:
        r[3].ud[0] = sx(DC_FIELD(CCharacter, texName1, call.ram, r[17].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CCharacter, texName2, call.ram, r[17].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CCharacter, texName3, call.ram, r[17].uw[0]));
                if (r[3].ud[0] == 0)
                    goto L139970;
            }
        }
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x34) = r[16].uw[0];
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0x38) = 0;
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x30) = DC_FIELD(CCharacter, texName0, call.ram, r[17].uw[0]);
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x40) = 0;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0x44) = 0;
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x3c) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[16];
        if (call.callGuest(8, 0x133700, 0x139958)) // CTextureManager::DeleteTextureBlock
            return;
    L139958:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1340c0, 0x139970)) // CTextureManager::LoadTextureBlockEX
            return;
    L139970:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1398d0, 0x139904, 0x139958, 0x139970);

    // CCharacter::DeleteExtendMotion(): a leaf (no calls).
    DC_ROUTINE(0x139990, "DeleteExtendMotion__10CCharacterFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x13999c: goto L13999c;
        default: break;
        }
        r[6].ud[0] = 1;
        goto L1399bc;
        for (;;)
        {
        L13999c:
            r[5].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
            DC_ELEMENT(CCharacter, motionTypes, call.ram, r[5].uw[0] + 0xc20) = 0;
            DC_ELEMENT(CCharacter, shadowMotionTypes, call.ram, r[5].uw[0] + 0xc40) = 0;
            r[3].ud[0] = sx(0xffffffff);
            DC_ELEMENT(CCharacter, motionKeyStart, call.ram, r[5].uw[0] + 0x3e0) = r[3].uw[0];
            DC_ELEMENT(CCharacter, motionKeyEnd, call.ram, r[5].uw[0] + 0x400) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1399bc:
            r[3].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13999c))
                return;
        }
        return;
    }
    DC_RESUMES(0x139990, 0x13999c);

    // CategoryAttr::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x143440, "Initialize__12CategoryAttrFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0xffffffffbf800000ull;
        DC_FIELD(CategoryAttr, lodDistance0, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CategoryAttr, lodFirst, call.ram, r[4].uw[0]) = 0;
        r[3].ud[0] = 3;
        DC_FIELD(CategoryAttr, lodLast, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CBombEffect::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x143490, "Initialize__11CBombEffectFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x14349c: goto L14349c;
        default: break;
        }
        r[5] = {};
        goto L1434ac;
        for (;;)
        {
        L14349c:
            r[3].ud[0] = sx((r[5].uw[0] << 2) + r[4].uw[0]);
            DC_ELEMENT(CBombEffect, active, call.ram, r[3].uw[0] + 0x100) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1434ac:
            r[3].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x14349c))
                return;
        }
        return;
    }
    DC_RESUMES(0x143490, 0x14349c);

    // CMajinBeem::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x1434f0, "Initialize__10CMajinBeemFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CMajinBeem, active, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CMajinBeem, glowAlpha, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // CActionSeq::SetPos(float *): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_ROUTINE(0x154fc0, "SetPos__10CActionSeqFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x154fe4: goto L154fe4;
        case 0x155008: goto L155008;
        case 0x155018: goto L155018;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        if (call.callGuest(8, 0x154d00, 0x154fe4)) // CActionSeq::NextMoveSeq
            return;
    L154fe4:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            DC_FIELD(ActSeq, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[16].uw[0] + 0x10);
            r[5] = r[17];
            if (call.callGuest(8, 0x121830, 0x155008)) // sceVu0CopyVector
                return;
        L155008:
            r[4].ud[0] = sx(r[18].uw[0] + 0x30);
            r[5] = r[17];
            if (call.callGuest(8, 0x121830, 0x155018)) // sceVu0CopyVector
                return;
        L155018:
            DC_FIELD(ActSeq, frames, call.ram, r[16].uw[0]) = 0;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x154fc0, 0x154fe4, 0x155008, 0x155018);

    // CActionSeq::RotRefSeq(float *, float): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_ROUTINE(0x155040, "RotRefSeq__10CActionSeqFPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x155064: goto L155064;
        case 0x155088: goto L155088;
        default: break;
        }
        call.open(0x40, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[5];
        f[20] = f[12];
        if (call.callGuest(8, 0x154d00, 0x155064)) // CActionSeq::NextMoveSeq
            return;
    L155064:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 4;
            DC_FIELD(ActSeq, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[16].uw[0] + 0x10);
            r[5] = r[17];
            if (call.callGuest(8, 0x121830, 0x155088)) // sceVu0CopyVector
                return;
        L155088:
            DC_FIELD(ActSeq, params[3], call.ram, r[16].uw[0]) = f[20];
            DC_FIELD(ActSeq, frames, call.ram, r[16].uw[0]) = 0;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x40, saves);
    }
    DC_RESUMES(0x155040, 0x155064, 0x155088);

    // CActionSeq::RotAngleSeq(float, float): it calls CActionSeq::NextMoveSeq.
    DC_ROUTINE(0x1550b0, "RotAngleSeq__10CActionSeqFff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1550d0: goto L1550d0;
        default: break;
        }
        call.open(0x20, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[21] = f[12];
        f[20] = f[13];
        if (call.callGuest(8, 0x154d00, 0x1550d0)) // CActionSeq::NextMoveSeq
            return;
    L1550d0:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 6;
            DC_FIELD(ActSeq, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(ActSeq, params[0], call.ram, r[2].uw[0]) = 0;
            DC_FIELD(ActSeq, params[1], call.ram, r[2].uw[0]) = f[21];
            DC_FIELD(ActSeq, params[2], call.ram, r[2].uw[0]) = 0;
            DC_FIELD(ActSeq, params[3], call.ram, r[2].uw[0]) = f[20];
            DC_FIELD(ActSeq, frames, call.ram, r[2].uw[0]) = 0;
        }
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1550b0, 0x1550d0);

    // CActionSeq::RotMoveSeq(float): it calls CActionSeq::NextMoveSeq.
    DC_ROUTINE(0x155110, "RotMoveSeq__10CActionSeqFf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x155128: goto L155128;
        default: break;
        }
        call.open(0x20, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        if (call.callGuest(8, 0x154d00, 0x155128)) // CActionSeq::NextMoveSeq
            return;
    L155128:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 5;
            DC_FIELD(ActSeq, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(ActSeq, params[3], call.ram, r[2].uw[0]) = f[20];
            DC_FIELD(ActSeq, frames, call.ram, r[2].uw[0]) = 0;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x20, saves);
    }
    DC_RESUMES(0x155110, 0x155128);

    // CActionSeq::ClearRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_ROUTINE(0x155160, "ClearRotSeq__10CActionSeqFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x155170: goto L155170;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x154d00, 0x155170)) // CActionSeq::NextMoveSeq
            return;
    L155170:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 7;
            DC_FIELD(ActSeq, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(ActSeq, frames, call.ram, r[2].uw[0]) = 0;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x155160, 0x155170);

    // CActionSeq::WaitRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_ROUTINE(0x1551a0, "WaitRotSeq__10CActionSeqFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1551b0: goto L1551b0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x154d00, 0x1551b0)) // CActionSeq::NextMoveSeq
            return;
    L1551b0:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 8;
            DC_FIELD(ActSeq, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(ActSeq, frames, call.ram, r[2].uw[0]) = 0;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1551a0, 0x1551b0);

    // CActionSeq::SetRot(float *): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_ROUTINE(0x1551e0, "SetRot__10CActionSeqFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1551fc: goto L1551fc;
        case 0x155220: goto L155220;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[5];
        if (call.callGuest(8, 0x154d00, 0x1551fc)) // CActionSeq::NextMoveSeq
            return;
    L1551fc:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 0xa;
            DC_FIELD(ActSeq, kind, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[16].uw[0] + 0x10);
            r[5] = r[17];
            if (call.callGuest(8, 0x121830, 0x155220)) // sceVu0CopyVector
                return;
        L155220:
            DC_FIELD(ActSeq, frames, call.ram, r[16].uw[0]) = 0;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1551e0, 0x1551fc, 0x155220);

    // CActionSeq::SetDelayRot(int): it calls CActionSeq::NextMoveSeq.
    DC_ROUTINE(0x155240, "SetDelayRot__10CActionSeqFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x155258: goto L155258;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        if (call.callGuest(8, 0x154d00, 0x155258)) // CActionSeq::NextMoveSeq
            return;
    L155258:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 0xb;
            DC_FIELD(ActSeq, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(ActSeq, frames, call.ram, r[2].uw[0]) = r[16].uw[0];
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x155240, 0x155258);

    // CActionSeq::MotionTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_ROUTINE(0x155280, "MotionTrg__10CActionSeqFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x155298: goto L155298;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        if (call.callGuest(8, 0x154d00, 0x155298)) // CActionSeq::NextMoveSeq
            return;
    L155298:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 0xe;
            DC_FIELD(ActSeq, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(ActSeq, frames, call.ram, r[2].uw[0]) = r[16].uw[0];
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x155280, 0x155298);

    // CActionSeq::AnimeTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_ROUTINE(0x1552c0, "AnimeTrg__10CActionSeqFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1552d8: goto L1552d8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        if (call.callGuest(8, 0x154d00, 0x1552d8)) // CActionSeq::NextMoveSeq
            return;
    L1552d8:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 0x12;
            DC_FIELD(ActSeq, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(ActSeq, frames, call.ram, r[2].uw[0]) = r[16].uw[0];
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1552c0, 0x1552d8);

    // CActionSeq::MotionSeq(int, int, float, int): it calls CActionSeq::NextMotionSeq.
    DC_ROUTINE(0x155300, "MotionSeq__10CActionSeqFiifi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x155330: goto L155330;
        default: break;
        }
        call.open(0x50, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[5];
        r[17] = r[6];
        f[20] = f[12];
        r[16] = r[7];
        if (call.callGuest(8, 0x154d70, 0x155330)) // CActionSeq::NextMotionSeq
            return;
    L155330:
        if (r[2].ud[0] != 0)
        {
            DC_FIELD(ActSeq, kind, call.ram, r[2].uw[0]) = 0xc;
            DC_FIELD(ActSeq, frames, call.ram, r[2].uw[0]) = 0;
            DC_FIELD(ActSeq, params[0], call.ram, r[2].uw[0]) = r[18].uw[0];
            DC_FIELD(ActSeq, params[1], call.ram, r[2].uw[0]) = r[17].uw[0];
            DC_FIELD(ActSeq, params[2], call.ram, r[2].uw[0]) = f[20];
            r[3].ud[0] = r[16].ud[0] & 0x4;
            DC_FIELD(ActSeq, params[3], call.ram, r[2].uw[0]) = r[3].uw[0];
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x50, saves);
    }
    DC_RESUMES(0x155300, 0x155330);

    // CActionSeq::AnimeSeq(int, int, int, int): it calls CActionSeq::NextAnimeSeq.
    DC_ROUTINE(0x155380, "AnimeSeq__10CActionSeqFiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1553b0: goto L1553b0;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        if (call.callGuest(8, 0x154de0, 0x1553b0)) // CActionSeq::NextAnimeSeq
            return;
    L1553b0:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 0xf;
            DC_FIELD(ActSeq, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(ActSeq, frames, call.ram, r[2].uw[0]) = r[17].uw[0];
            DC_FIELD(ActSeq, params[0], call.ram, r[2].uw[0]) = r[19].uw[0];
            DC_FIELD(ActSeq, params[1], call.ram, r[2].uw[0]) = r[18].uw[0];
            DC_FIELD(ActSeq, params[2], call.ram, r[2].uw[0]) = 0;
            if (sd(r[17].ud[0]) > 0)
            {
                DC_FIELD(ActSeq, params[2], call.ram, r[2].uw[0]) = r[16].uw[0];
            }
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x155380, 0x1553b0);

    // CActionSeq::CheckEnd(): a leaf (no calls).
    DC_ROUTINE(0x155400, "CheckEnd__10CActionSeqFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5] = {};
        r[2].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
            goto L15542c;
        r[3].ud[0] = sx(DC_FIELD(ActSeq, params[1], call.ram, r[2].uw[0]));
        r[2].ud[0] = 7;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[5].ud[0] = 1;
            goto L155430;
        L15542c:
            r[5].ud[0] = 1;
        }
    L155430:
        r[2].ud[0] = (sx(DC_FIELD(CActionSeq, moveHead, call.ram, r[4].uw[0])) ^ 0) < 0x1 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0 < r[5].ud[0] ? 1 : 0;
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = (sx(DC_FIELD(CActionSeq, animeHead, call.ram, r[4].uw[0])) ^ 0) < 0x1 ? 1 : 0;
        }
        r[2].ud[0] = r[2].ud[0] & 0xff;
        return;
    }

    // DeleteSeq(ACT_SEQ *): a leaf (no calls).
    DC_ROUTINE(0x155470, "DeleteSeq__FP7ACT_SEQ", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(ActSeq, next, call.ram, r[4].uw[0]));
            DC_FIELD(ActSeq, kind, call.ram, r[4].uw[0]) = 0;
            DC_FIELD(ActSeq, next, call.ram, r[4].uw[0]) = 0;
        }
        return;
    }

    // CNPCharacter::PlaySeq(): it calls CNPCharacter::CheckSeq, CNPCharacter::GetNowSeq, sceVu0SubVector,
    // sceVu0Normalize, sceVu0ScaleVector, sceVu0CopyVector, DistVector, CNPCharacter::NextSeq and others.
    DC_ROUTINE(0x156140, "PlaySeq__12CNPCharacterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15615c: goto L15615c;
        case 0x156184: goto L156184;
        case 0x1561a0: goto L1561a0;
        case 0x1561d8: goto L1561d8;
        case 0x1561ec: goto L1561ec;
        case 0x156200: goto L156200;
        case 0x156210: goto L156210;
        case 0x156228: goto L156228;
        case 0x15624c: goto L15624c;
        case 0x156258: goto L156258;
        case 0x156284: goto L156284;
        case 0x156294: goto L156294;
        case 0x1562ac: goto L1562ac;
        case 0x1562d0: goto L1562d0;
        case 0x1562e8: goto L1562e8;
        case 0x156328: goto L156328;
        default: break;
        }
        call.open(0x70, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x156450, 0x15615c)) // CNPCharacter::CheckSeq
            return;
    L15615c:
        if (r[2].ud[0] == 0)
            goto L156170;
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, seqOn, call.ram, r[17].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L156170:
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x1564b0, 0x156184)) // CNPCharacter::GetNowSeq
                return;
        L156184:
            r[16] = r[2];
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[17].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x1561a0))
                return;
        L1561a0:
            r[4].ud[0] = sx(DC_FIELD(NpcSeq, kind, call.ram, r[16].uw[0]));
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    goto L156338;
                }
                r[4].ud[0] = sx(call.sp() + 0x40);
                r[5].ud[0] = sx(r[16].uw[0] + 0x10);
                r[6].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x1217b8, 0x1561d8)) // sceVu0SubVector
                    return;
            L1561d8:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44) = 0;
                r[4].ud[0] = sx(call.sp() + 0x40);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x1561ec)) // sceVu0Normalize
                    return;
            L1561ec:
                r[4].ud[0] = sx(call.sp() + 0x40);
                r[5] = r[4];
                f[12] = DC_FIELD(NpcSeq, speed, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1217e8, 0x156200)) // sceVu0ScaleVector
                    return;
            L156200:
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x121830, 0x156210)) // sceVu0CopyVector
                    return;
            L156210:
                f[0] = DC_FIELD(NpcSeq, target.y, call.ram, r[16].uw[0]);
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = f[0];
                r[4].ud[0] = sx(r[16].uw[0] + 0x10);
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x123590, 0x156228)) // DistVector
                    return;
            L156228:
                f[1] = DC_FIELD(NpcSeq, speed, call.ram, r[16].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L156270;
                }
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[5].ud[0] = sx(r[16].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x15624c)) // sceVu0CopyVector
                    return;
            L15624c:
                r[4] = r[17];
                if (call.callGuest(8, 0x1564d0, 0x156258)) // CNPCharacter::NextSeq
                    return;
            L156258:
                DC_FIELD(CNPCharacter, motionNo, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(CNPCharacter, motionFlags, call.ram, r[17].uw[0]) = 0;
                r[2].ud[0] = 0xffffffffbf800000ull;
                DC_FIELD(CNPCharacter, motionOverride, call.ram, r[17].uw[0]) = r[2].uw[0];
                goto L156284;
            L156270:
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[6].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x1217a0, 0x156284)) // sceVu0AddVector
                    return;
            L156284:
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
                f[13] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x48);
                if (call.callGuest(8, 0x11dd40, 0x156294)) // atan2f
                    return;
            L156294:
                f[12] = DC_FIELD(CNPCharacter, rotY, call.ram, r[17].uw[0]);
                f[13] = f[0];
                f[14] = gpWord(call, -0x7f80);
                r[4] = {};
                if (call.callGuest(8, 0x1239d0, 0x1562ac)) // AngleInterpolate
                    return;
            L1562ac:
                f[12] = 0;
                f[14] = f[12];
                r[4] = r[17];
                f[13] = f[0];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[17].uw[0]) + 0x30));
                if (call.callGuest(8, r[25].uw[0], 0x1562d0))
                    return;
            L1562d0:
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x50);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[17].uw[0]) + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x1562e8))
                    return;
            L1562e8:
                DC_FIELD(CNPCharacter, motionNo, call.ram, r[17].uw[0]) = 1;
                DC_FIELD(CNPCharacter, motionFlags, call.ram, r[17].uw[0]) = 0;
                r[3].ud[0] = 0xffffffffbf800000ull;
                DC_FIELD(CNPCharacter, motionOverride, call.ram, r[17].uw[0]) = r[3].uw[0];
                goto L156338;
            }
            DC_FIELD(NpcSeq, waitFrames, call.ram, r[16].uw[0]) = DC_FIELD(NpcSeq, waitFrames, call.ram, r[16].uw[0]) - 0x1;
            r[3].ud[0] = sx(DC_FIELD(NpcSeq, waitFrames, call.ram, r[16].uw[0]));
            if (sd(r[3].ud[0]) < 0)
            {
                r[4] = r[17];
                if (call.callGuest(8, 0x1564d0, 0x156328)) // CNPCharacter::NextSeq
                    return;
            }
        L156328:
            DC_FIELD(CNPCharacter, motionNo, call.ram, r[17].uw[0]) = 0;
            DC_FIELD(CNPCharacter, motionFlags, call.ram, r[17].uw[0]) = 0;
            r[3].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CNPCharacter, motionOverride, call.ram, r[17].uw[0]) = r[3].uw[0];
        }
    L156338:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x156140, 0x15615c, 0x156184, 0x1561a0, 0x1561d8, 0x1561ec, 0x156200, 0x156210, 0x156228, 0x15624c,
               0x156258, 0x156284, 0x156294, 0x1562ac, 0x1562d0, 0x1562e8, 0x156328);

    // CNPCharacter::SetSeq(float *, float): it calls CNPCharacter::GetNextSeq, sceVu0CopyVector.
    DC_ROUTINE(0x1563a0, "SetSeq__12CNPCharacterFPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1563c4: goto L1563c4;
        case 0x1563e0: goto L1563e0;
        default: break;
        }
        call.open(0x40, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[5];
        f[20] = f[12];
        if (call.callGuest(8, 0x156470, 0x1563c4)) // CNPCharacter::GetNextSeq
            return;
    L1563c4:
        r[16] = r[2];
        r[3].ud[0] = 1;
        DC_FIELD(NpcSeq, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0x10);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x1563e0)) // sceVu0CopyVector
            return;
    L1563e0:
        DC_FIELD(NpcSeq, speed, call.ram, r[16].uw[0]) = f[20];
        DC_FIELD(NpcSeq, speed2, call.ram, r[16].uw[0]) = f[20];
        DC_FIELD(NpcSeq, speed3, call.ram, r[16].uw[0]) = f[20];
        r[2].ud[0] = 1;
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1563a0, 0x1563c4, 0x1563e0);

    // CNPCharacter::DrawShadow(): it calls CCharacter::DrawShadow.
    DC_ROUTINE(0x156620, "DrawShadow__12CNPCharacterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15665c: goto L15665c;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, on, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L156640;
        r[3].ud[0] = sx(DC_FIELD(CNPCharacter, rootFrame, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L156640:
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(CNPCharacter, shown, call.ram, r[4].uw[0]));
            if (r[3].ud[0] != 0)
            {
                if (call.callGuest(8, 0x139700, 0x15665c)) // CCharacter::DrawShadow
                    return;
            }
        }
    L15665c:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x156620, 0x15665c);

    // CNPCharacter::PickUpPoly(float *, CCPoly *): it calls CCharacter::PickUpPoly.
    DC_ROUTINE(0x1566d0, "PickUpPoly__12CNPCharacterFPfP6CCPoly", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1566ec: goto L1566ec;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_FIELD(CNPCharacter, on, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x156710, 0x1566ec)) // CCharacter::PickUpPoly
                return;
        L1566ec:
        }
        else
        {
            r[2] = {};
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1566d0, 0x1566ec);

    // CCharacter::PickUpPoly(float *, CCPoly *): it calls sceVu0SubVector, DistVector, sceVu0Normalize,
    // sceVu0CopyVector, sceVu0ScaleVector, sceVu0AddVector.
    DC_ROUTINE(0x156710, "PickUpPoly__10CCharacterFPfP6CCPoly", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x156748: goto L156748;
        case 0x156780: goto L156780;
        case 0x156790: goto L156790;
        case 0x156828: goto L156828;
        case 0x156870: goto L156870;
        case 0x156898: goto L156898;
        case 0x1568b0: goto L1568b0;
        case 0x1568cc: goto L1568cc;
        case 0x1568e0: goto L1568e0;
        case 0x1568f4: goto L1568f4;
        case 0x156908: goto L156908;
        case 0x15691c: goto L15691c;
        case 0x156930: goto L156930;
        case 0x156940: goto L156940;
        case 0x156950: goto L156950;
        case 0x156960: goto L156960;
        case 0x156970: goto L156970;
        case 0x156980: goto L156980;
        case 0x156990: goto L156990;
        case 0x1569a0: goto L1569a0;
        case 0x1569b0: goto L1569b0;
        default: break;
        }
        call.open(0xc0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[18].uw[0]) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x156748))
            return;
    L156748:
        f[20] = DC_FIELD(CCharacter, bodyRadius, call.ram, r[18].uw[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L15676c;
        }
        f[20] = f[0];
    L15676c:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1217b8, 0x156780)) // sceVu0SubVector
            return;
    L156780:
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x123560, 0x156790)) // DistVector
            return;
    L156790:
        r[2].ud[0] = 0x40800000;
        f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[20]);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1567c0;
        }
        {
            const bool c = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L1567cc;
        }
    L1567c0:
        r[2] = {};
        goto L1569b4;
    L1567cc:
        f[1] = DC_FIELD(CCharacter, shopTalkScale, call.ram, r[18].uw[0]);
        f[2] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54);
        f[0] = bozo::fadd(call.ctx, f[2], f[1]);
        f[3] = word(call, r[17].uw[0] + 0x4);
        {
            const bool c = bozo::ps2f::lt(f[0], f[3]);
            call.leaveCondition(c);
            if (!c)
                goto L1567f8;
        }
        r[2] = {};
        goto L1569b4;
    L1567f8:
        f[0] = bozo::fsub(call.ctx, f[2], f[1]);
        {
            const bool c = bozo::ps2f::le(f[0], f[3]);
            call.leaveCondition(c);
            if (c)
                goto L156818;
        }
        r[2] = {};
        goto L1569b4;
    L156818:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x156828)) // sceVu0Normalize
            return;
    L156828:
        f[1] = 0x41a00000;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80) = bozo::fmul(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68) ^ 0x80000000);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84) = 0x41f00000;
        f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60));
        r[17].ud[0] = sx(call.sp() + 0x88);
        DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x8c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x156870)) // sceVu0CopyVector
            return;
    L156870:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80) ^ 0x80000000;
        f[0] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) ^ 0x80000000;
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98) = f[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x156898)) // sceVu0CopyVector
            return;
    L156898:
        r[2].ud[0] = 0xffffffffc1f00000ull;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121830, 0x1568b0)) // sceVu0CopyVector
            return;
    L1568b0:
        r[2].ud[0] = 0xffffffffc1f00000ull;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0x60);
        f[12] = f[20];
        if (call.callGuest(8, 0x1217e8, 0x1568cc)) // sceVu0ScaleVector
            return;
    L1568cc:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[4];
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1217a0, 0x1568e0)) // sceVu0AddVector
            return;
    L1568e0:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[4];
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1217a0, 0x1568f4)) // sceVu0AddVector
            return;
    L1568f4:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1217a0, 0x156908)) // sceVu0AddVector
            return;
    L156908:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1217a0, 0x15691c)) // sceVu0AddVector
            return;
    L15691c:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5] = r[4];
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1217a0, 0x156930)) // sceVu0AddVector
            return;
    L156930:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x156940)) // sceVu0CopyVector
            return;
    L156940:
        r[4].ud[0] = sx(r[16].uw[0] + 0x10);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121830, 0x156950)) // sceVu0CopyVector
            return;
    L156950:
        r[4].ud[0] = sx(r[16].uw[0] + 0x20);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x121830, 0x156960)) // sceVu0CopyVector
            return;
    L156960:
        r[4].ud[0] = sx(r[16].uw[0] + 0x30);
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x121830, 0x156970)) // sceVu0CopyVector
            return;
    L156970:
        r[4].ud[0] = sx(r[16].uw[0] + 0x50);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x121830, 0x156980)) // sceVu0CopyVector
            return;
    L156980:
        r[4].ud[0] = sx(r[16].uw[0] + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121830, 0x156990)) // sceVu0CopyVector
            return;
    L156990:
        r[4].ud[0] = sx(r[16].uw[0] + 0x70);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121830, 0x1569a0)) // sceVu0CopyVector
            return;
    L1569a0:
        r[4].ud[0] = sx(r[16].uw[0] + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x121830, 0x1569b0)) // sceVu0CopyVector
            return;
    L1569b0:
        r[2].ud[0] = 2;
    L1569b4:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x156710, 0x156748, 0x156780, 0x156790, 0x156828, 0x156870, 0x156898, 0x1568b0, 0x1568cc, 0x1568e0,
               0x1568f4, 0x156908, 0x15691c, 0x156930, 0x156940, 0x156950, 0x156960, 0x156970, 0x156980, 0x156990,
               0x1569a0, 0x1569b0);

    // CCharacter::SetPosition(CVector3<f>): it calls CCharacter::SetPosition.
    DC_ROUTINE(0x139110, "SetPosition__10CCharacterF11CVector3<f>", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x139138: goto L139138;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x10);
        f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x14);
        f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x18);
        if (call.callGuest(8, 0x138fb0, 0x139138)) // CCharacter::SetPosition
            return;
    L139138:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x139110, 0x139138);

    // CCharacter::SetRotation(CVector3<f>): it calls CCharacter::SetRotation.
    DC_ROUTINE(0x139210, "SetRotation__10CCharacterF11CVector3<f>", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x139238: goto L139238;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x10);
        f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x14);
        f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x18);
        if (call.callGuest(8, 0x139150, 0x139238)) // CCharacter::SetRotation
            return;
    L139238:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x139210, 0x139238);

    // CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *): a leaf (no calls).
    DC_ROUTINE(0x1397f0, "LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x139810: goto L139810;
        default: break;
        }
        call.open(0x10, saves);
        r[9] = r[8];
        r[8] = r[7];
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackDataAlloc3, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xb8));
        if (call.callGuest(8, r[25].uw[0], 0x139810))
            return;
    L139810:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1397f0, 0x139810);

    // CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *, CDataAlloc2<1> *): it calls
    // ReadInfo.
    DC_ROUTINE(0x139820,
               "LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x139840: goto L139840;
        default: break;
        }
        call.open(0x20, saves);
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = 0;
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x139d10, 0x139840)) // ReadInfo
            return;
    L139840:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x139820, 0x139840);

    // CCharacter::LoadPackData2(unsigned int *, char *, CDataAlloc2<1> *, int, CDataAlloc2<1> *, int): it calls
    // ReadInfo.
    DC_ROUTINE(0x139850, "LoadPackData2__10CCharacterFPUiPcP14CDataAlloc2<1>iP14CDataAlloc2<1>i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x13987c: goto L13987c;
        default: break;
        }
        call.open(0x20, saves);
        r[2] = r[8];
        r[11] = r[9];
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[10].ud[0];
        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = 0;
        r[8] = r[7];
        r[9] = r[7];
        r[10] = r[2];
        if (call.callGuest(8, 0x139d10, 0x13987c)) // ReadInfo
            return;
    L13987c:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x139850, 0x13987c);

    // CCharacter::LoadPackData3(unsigned int *, char *, CDataAlloc2<1> *, int, CDataAlloc2<1> *, int, int): it calls
    // ReadInfo.
    DC_ROUTINE(0x139890, "LoadPackData3__10CCharacterFPUiPcP14CDataAlloc2<1>iP14CDataAlloc2<1>ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1398c0: goto L1398c0;
        default: break;
        }
        call.open(0x20, saves);
        r[3] = r[8];
        r[2] = r[9];
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[11].ud[0];
        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[10].ud[0];
        r[8] = r[7];
        r[9] = r[7];
        r[10] = r[3];
        r[11] = r[2];
        if (call.callGuest(8, 0x139d10, 0x1398c0)) // ReadInfo
            return;
    L1398c0:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x139890, 0x1398c0);

    // CActionSeq::Play(): it calls DeleteSeq, sceVu0CopyVector, sceVu0SubVector, sceVu0ScaleVector, sceVu0AddVector,
    // AngleInterpolate, AngleCmp, atan2f and others.
    DC_ROUTINE(0x1554a0, "Play__10CActionSeqFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x155590: goto L155590;
        case 0x1555cc: goto L1555cc;
        case 0x1555f0: goto L1555f0;
        case 0x15560c: goto L15560c;
        case 0x15561c: goto L15561c;
        case 0x155628: goto L155628;
        case 0x155648: goto L155648;
        case 0x155658: goto L155658;
        case 0x155664: goto L155664;
        case 0x155690: goto L155690;
        case 0x15569c: goto L15569c;
        case 0x1556c4: goto L1556c4;
        case 0x1556d0: goto L1556d0;
        case 0x1556f0: goto L1556f0;
        case 0x155714: goto L155714;
        case 0x155720: goto L155720;
        case 0x155740: goto L155740;
        case 0x15576c: goto L15576c;
        case 0x1557a8: goto L1557a8;
        case 0x1557b8: goto L1557b8;
        case 0x1557c4: goto L1557c4;
        case 0x1557e8: goto L1557e8;
        case 0x15580c: goto L15580c;
        case 0x155820: goto L155820;
        case 0x1554e8: goto L1554e8;
        case 0x15586c: goto L15586c;
        case 0x15587c: goto L15587c;
        case 0x155888: goto L155888;
        case 0x1558c8: goto L1558c8;
        case 0x1558d8: goto L1558d8;
        case 0x1558e4: goto L1558e4;
        case 0x155908: goto L155908;
        case 0x15592c: goto L15592c;
        case 0x155940: goto L155940;
        case 0x15584c: goto L15584c;
        case 0x1559a0: goto L1559a0;
        case 0x1559c0: goto L1559c0;
        case 0x1559e4: goto L1559e4;
        case 0x155a0c: goto L155a0c;
        case 0x155a24: goto L155a24;
        case 0x155a74: goto L155a74;
        case 0x155a90: goto L155a90;
        case 0x155aa8: goto L155aa8;
        case 0x155af8: goto L155af8;
        case 0x155b24: goto L155b24;
        case 0x155bb8: goto L155bb8;
        case 0x155bd8: goto L155bd8;
        case 0x155bf4: goto L155bf4;
        case 0x155d14: goto L155d14;
        case 0x155d30: goto L155d30;
        case 0x155d48: goto L155d48;
        case 0x155d54: goto L155d54;
        case 0x155d90: goto L155d90;
        case 0x155d9c: goto L155d9c;
        case 0x155dd4: goto L155dd4;
        case 0x155df0: goto L155df0;
        case 0x155e08: goto L155e08;
        case 0x155e20: goto L155e20;
        case 0x155cc8: goto L155cc8;
        case 0x155eb0: goto L155eb0;
        case 0x155ee8: goto L155ee8;
        case 0x155ef4: goto L155ef4;
        case 0x155f84: goto L155f84;
        default: break;
        }
        call.open(0xa0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, moveHead, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
            goto L155828;
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
            goto L155828;
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, animeHead, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
            goto L155828;
        goto L155f84;
    L1554e8:
        r[5].ud[0] = sx(DC_FIELD(ActSeq, kind, call.ram, r[17].uw[0]));
        r[4].ud[0] = 2;
        if (r[5].ud[0] == r[4].ud[0])
            goto L155778;
        r[3].ud[0] = 8;
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 7;
            if (r[5].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 5;
                if (r[5].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 0xb;
                    if (r[5].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 6;
                        if (r[5].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 4;
                            if (r[5].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 0xa;
                                if (r[5].ud[0] != r[3].ud[0])
                                {
                                    r[4].ud[0] = 1;
                                    if (r[5].ud[0] != r[4].ud[0])
                                    {
                                        r[3].ud[0] = 0x12;
                                        if (r[5].ud[0] != r[3].ud[0])
                                        {
                                            r[3].ud[0] = 0xe;
                                            if (r[5].ud[0] != r[3].ud[0])
                                            {
                                                goto L155834;
                                            }
                                            r[2].ud[0] = sx(DC_FIELD(CActionSeq, motionTrigger, call.ram, r[18].uw[0]));
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[4].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]));
                                                if (call.callGuest(8, 0x155470, 0x155590)) // DeleteSeq
                                                    return;
                                            L155590:
                                                DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                                                r[2].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]));
                                                if (r[2].ud[0] == 0)
                                                {
                                                    DC_FIELD(CActionSeq, motionTail, call.ram, r[18].uw[0]) = 0;
                                                }
                                            }
                                            r[2].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]));
                                            if (r[2].ud[0] != 0)
                                            {
                                                DC_FIELD(CActionSeq, motionTrigger, call.ram, r[18].uw[0]) = 1;
                                                r[2].ud[0] = sx(DC_FIELD(ActSeq, frames, call.ram, r[17].uw[0]));
                                                DC_FIELD(CActionSeq, motionTriggerWait, call.ram, r[18].uw[0]) = r[2].uw[0];
                                            }
                                            r[4] = r[17];
                                            if (call.callGuest(8, 0x155470, 0x1555cc)) // DeleteSeq
                                                return;
                                        L1555cc:
                                            DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                                            goto L155828;
                                        }
                                        DC_FIELD(CActionSeq, animeTrigger, call.ram, r[18].uw[0]) = r[4].uw[0];
                                        r[2].ud[0] = sx(DC_FIELD(ActSeq, frames, call.ram, r[17].uw[0]));
                                        DC_FIELD(CActionSeq, animeTriggerWait, call.ram, r[18].uw[0]) = r[2].uw[0];
                                        r[4] = r[17];
                                        if (call.callGuest(8, 0x155470, 0x1555f0)) // DeleteSeq
                                            return;
                                    L1555f0:
                                        DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                                        goto L155828;
                                    }
                                    r[4].ud[0] = sx(r[18].uw[0] + 0x10);
                                    r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                                    if (call.callGuest(8, 0x121830, 0x15560c)) // sceVu0CopyVector
                                        return;
                                L15560c:
                                    r[4].ud[0] = sx(r[18].uw[0] + 0x20);
                                    r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                                    if (call.callGuest(8, 0x121830, 0x15561c)) // sceVu0CopyVector
                                        return;
                                L15561c:
                                    r[4] = r[17];
                                    if (call.callGuest(8, 0x155470, 0x155628)) // DeleteSeq
                                        return;
                                L155628:
                                    DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                                    DC_FIELD(CActionSeq, moveFrame, call.ram, r[18].uw[0]) = 0;
                                    goto L155828;
                                }
                                r[4].ud[0] = sx(r[18].uw[0] + 0x90);
                                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                                if (call.callGuest(8, 0x121830, 0x155648)) // sceVu0CopyVector
                                    return;
                            L155648:
                                r[4].ud[0] = sx(r[18].uw[0] + 0x90);
                                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                                if (call.callGuest(8, 0x121830, 0x155658)) // sceVu0CopyVector
                                    return;
                            L155658:
                                r[4] = r[17];
                                if (call.callGuest(8, 0x155470, 0x155664)) // DeleteSeq
                                    return;
                            L155664:
                                DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                                DC_FIELD(CActionSeq, moveFrame, call.ram, r[18].uw[0]) = 0;
                                goto L155828;
                            }
                            r[2].ud[0] = 1;
                            DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]) = r[2].uw[0];
                            DC_FIELD(CActionSeq, rotDone, call.ram, r[18].uw[0]) = 0;
                            r[4].ud[0] = sx(r[18].uw[0] + 0x70);
                            r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                            if (call.callGuest(8, 0x121830, 0x155690)) // sceVu0CopyVector
                                return;
                        L155690:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x155470, 0x15569c)) // DeleteSeq
                                return;
                        L15569c:
                            DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                            goto L155828;
                        }
                        r[2].ud[0] = 3;
                        DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]) = r[2].uw[0];
                        DC_FIELD(CActionSeq, rotDone, call.ram, r[18].uw[0]) = 0;
                        r[4].ud[0] = sx(r[18].uw[0] + 0x70);
                        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                        if (call.callGuest(8, 0x121830, 0x1556c4)) // sceVu0CopyVector
                            return;
                    L1556c4:
                        r[4] = r[17];
                        if (call.callGuest(8, 0x155470, 0x1556d0)) // DeleteSeq
                            return;
                    L1556d0:
                        DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                        goto L155828;
                    }
                    r[2].ud[0] = sx(DC_FIELD(ActSeq, frames, call.ram, r[17].uw[0]));
                    DC_FIELD(CActionSeq, rotDelay, call.ram, r[18].uw[0]) = r[2].uw[0];
                    r[4] = r[17];
                    if (call.callGuest(8, 0x155470, 0x1556f0)) // DeleteSeq
                        return;
                L1556f0:
                    DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                    goto L155828;
                }
                DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]) = r[4].uw[0];
                DC_FIELD(CActionSeq, rotDone, call.ram, r[18].uw[0]) = 0;
                r[4].ud[0] = sx(r[18].uw[0] + 0x70);
                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x155714)) // sceVu0CopyVector
                    return;
            L155714:
                r[4] = r[17];
                if (call.callGuest(8, 0x155470, 0x155720)) // DeleteSeq
                    return;
            L155720:
                DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                goto L155828;
            }
            DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]) = 0;
            DC_FIELD(CActionSeq, rotDone, call.ram, r[18].uw[0]) = 0;
            r[4] = r[17];
            if (call.callGuest(8, 0x155470, 0x155740)) // DeleteSeq
                return;
        L155740:
            DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
            goto L155828;
        }
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, rotDone, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
        {
            DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]) = 0;
            DC_FIELD(CActionSeq, rotDone, call.ram, r[18].uw[0]) = 0;
            r[4] = r[17];
            if (call.callGuest(8, 0x155470, 0x15576c)) // DeleteSeq
                return;
        L15576c:
            DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
            goto L155834;
        L155778:
            DC_FIELD(CActionSeq, moveFrame, call.ram, r[18].uw[0]) = DC_FIELD(CActionSeq, moveFrame, call.ram, r[18].uw[0]) + 0x1;
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, moveFrame, call.ram, r[18].uw[0]));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_FIELD(ActSeq, frames, call.ram, r[17].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(r[18].uw[0] + 0x10);
                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x1557a8)) // sceVu0CopyVector
                    return;
            L1557a8:
                r[4].ud[0] = sx(r[18].uw[0] + 0x20);
                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x1557b8)) // sceVu0CopyVector
                    return;
            L1557b8:
                r[4] = r[17];
                if (call.callGuest(8, 0x155470, 0x1557c4)) // DeleteSeq
                    return;
            L1557c4:
                DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                DC_FIELD(CActionSeq, moveFrame, call.ram, r[18].uw[0]) = 0;
                goto L155834;
            }
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(r[17].uw[0] + 0x10);
            r[6].ud[0] = sx(r[18].uw[0] + 0x20);
            if (call.callGuest(8, 0x1217b8, 0x1557e8)) // sceVu0SubVector
                return;
        L1557e8:
            f[1] = bozo::ps2f::fromInt(DC_FIELD(CActionSeq, moveFrame, call.ram, r[18].uw[0]));
            f[0] = bozo::ps2f::fromInt(DC_FIELD(ActSeq, frames, call.ram, r[17].uw[0]));
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[4];
            if (call.callGuest(8, 0x1217e8, 0x15580c)) // sceVu0ScaleVector
                return;
        L15580c:
            r[4].ud[0] = sx(r[18].uw[0] + 0x10);
            r[5].ud[0] = sx(r[18].uw[0] + 0x20);
            r[6].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1217a0, 0x155820)) // sceVu0AddVector
                return;
        L155820:
            goto L155834;
        L155828:
            r[17].ud[0] = sx(DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]));
            if (r[17].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1554e8))
                    return;
                goto L1554e8;
            }
        }
    L155834:
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, moveHead, call.ram, r[18].uw[0]));
        if (r[3].ud[0] == 0)
        {
            DC_FIELD(CActionSeq, moveTail, call.ram, r[18].uw[0]) = 0;
            goto L155948;
        L15584c:
            r[3].ud[0] = sx(DC_FIELD(ActSeq, kind, call.ram, r[17].uw[0]));
            r[2].ud[0] = 0xa;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(r[18].uw[0] + 0x90);
                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x15586c)) // sceVu0CopyVector
                    return;
            L15586c:
                r[4].ud[0] = sx(r[18].uw[0] + 0xa0);
                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x15587c)) // sceVu0CopyVector
                    return;
            L15587c:
                r[4] = r[17];
                if (call.callGuest(8, 0x155470, 0x155888)) // DeleteSeq
                    return;
            L155888:
                DC_FIELD(CActionSeq, rotQueue, call.ram, r[18].uw[0]) = r[2].uw[0];
                DC_FIELD(CActionSeq, rotFrame, call.ram, r[18].uw[0]) = 0;
                goto L155948;
            }
            DC_FIELD(CActionSeq, rotFrame, call.ram, r[18].uw[0]) = DC_FIELD(CActionSeq, rotFrame, call.ram, r[18].uw[0]) + 0x1;
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, rotFrame, call.ram, r[18].uw[0]));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_FIELD(ActSeq, frames, call.ram, r[17].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(r[18].uw[0] + 0x90);
                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x1558c8)) // sceVu0CopyVector
                    return;
            L1558c8:
                r[4].ud[0] = sx(r[18].uw[0] + 0xa0);
                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                if (call.callGuest(8, 0x121830, 0x1558d8)) // sceVu0CopyVector
                    return;
            L1558d8:
                r[4] = r[17];
                if (call.callGuest(8, 0x155470, 0x1558e4)) // DeleteSeq
                    return;
            L1558e4:
                DC_FIELD(CActionSeq, rotQueue, call.ram, r[18].uw[0]) = r[2].uw[0];
                DC_FIELD(CActionSeq, rotFrame, call.ram, r[18].uw[0]) = 0;
                goto L155954;
            }
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(r[17].uw[0] + 0x10);
            r[6].ud[0] = sx(r[18].uw[0] + 0xa0);
            if (call.callGuest(8, 0x1217b8, 0x155908)) // sceVu0SubVector
                return;
        L155908:
            f[1] = bozo::ps2f::fromInt(DC_FIELD(CActionSeq, rotFrame, call.ram, r[18].uw[0]));
            f[0] = bozo::ps2f::fromInt(DC_FIELD(ActSeq, frames, call.ram, r[17].uw[0]));
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5] = r[4];
            if (call.callGuest(8, 0x1217e8, 0x15592c)) // sceVu0ScaleVector
                return;
        L15592c:
            r[4].ud[0] = sx(r[18].uw[0] + 0x90);
            r[5].ud[0] = sx(r[18].uw[0] + 0xa0);
            r[6].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x1217a0, 0x155940)) // sceVu0AddVector
                return;
        L155940:
        }
        else
        {
        L155948:
            r[17].ud[0] = sx(DC_FIELD(CActionSeq, rotQueue, call.ram, r[18].uw[0]));
            if (r[17].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x15584c))
                    return;
                goto L15584c;
            }
        }
    L155954:
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, rotDelay, call.ram, r[18].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 0x250000;
                r[3].ud[0] = 0x2540b0;
                r[4].ud[0] = sx(call.sp() + 0x70);
                lq(call.ram, r[3].uw[0], &r[3]);
                sq(call.ram, r[4].uw[0], &r[3]);
                r[5].ud[0] = sx(DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]));
                r[3].ud[0] = 1;
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[5].ud[0] = sx(r[18].uw[0] + 0x70);
                    r[6].ud[0] = sx(r[18].uw[0] + 0x10);
                    if (call.callGuest(8, 0x1217b8, 0x1559a0)) // sceVu0SubVector
                        return;
                }
            L1559a0:
                r[4].ud[0] = sx(DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]));
                r[3].ud[0] = 4;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = sx(call.sp() + 0x70);
                    r[5].ud[0] = sx(r[18].uw[0] + 0x70);
                    if (call.callGuest(8, 0x121830, 0x1559c0)) // sceVu0CopyVector
                        return;
                }
            L1559c0:
                r[4].ud[0] = sx(DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]));
                r[3].ud[0] = 2;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = sx(call.sp() + 0x70);
                    r[5].ud[0] = sx(r[18].uw[0] + 0x10);
                    r[6].ud[0] = sx(r[18].uw[0] + 0x20);
                    if (call.callGuest(8, 0x1217b8, 0x1559e4)) // sceVu0SubVector
                        return;
                }
            L1559e4:
                r[4].ud[0] = sx(DC_FIELD(CActionSeq, rotMode, call.ram, r[18].uw[0]));
                r[3].ud[0] = 3;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    f[12] = DC_FIELD(CActionSeq, rotY, call.ram, r[18].uw[0]);
                    f[13] = DC_FIELD(CActionSeq, rotTargetY, call.ram, r[18].uw[0]);
                    f[14] = DC_FIELD(CActionSeq, rotSpeed, call.ram, r[18].uw[0]);
                    r[4] = {};
                    if (call.callGuest(8, 0x1239d0, 0x155a0c)) // AngleInterpolate
                        return;
                L155a0c:
                    DC_FIELD(CActionSeq, rotY, call.ram, r[18].uw[0]) = f[0];
                    f[12] = f[0];
                    f[13] = DC_FIELD(CActionSeq, rotTargetY, call.ram, r[18].uw[0]);
                    f[14] = gpWord(call, -0x7f5c);
                    if (call.callGuest(8, 0x123b30, 0x155a24)) // AngleCmp
                        return;
                L155a24:
                    if (r[2].ud[0] != 0)
                        goto L155ac8;
                    r[3].ud[0] = 1;
                    DC_FIELD(CActionSeq, rotDone, call.ram, r[18].uw[0]) = r[3].uw[0];
                    goto L155ac8;
                }
                f[1] = 0;
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70);
                {
                    const bool c = bozo::ps2f::eq(f[1], f[12]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L155a68;
                }
                f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78);
                {
                    const bool c = bozo::ps2f::eq(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L155ac0;
                }
            L155a68:
                f[13] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78);
                if (call.callGuest(8, 0x11dd40, 0x155a74)) // atan2f
                    return;
            L155a74:
                f[20] = f[0];
                f[12] = DC_FIELD(CActionSeq, rotY, call.ram, r[18].uw[0]);
                f[13] = f[20];
                f[14] = DC_FIELD(CActionSeq, rotSpeed, call.ram, r[18].uw[0]);
                r[4] = {};
                if (call.callGuest(8, 0x1239d0, 0x155a90)) // AngleInterpolate
                    return;
            L155a90:
                DC_FIELD(CActionSeq, rotY, call.ram, r[18].uw[0]) = f[0];
                f[12] = f[0];
                f[13] = f[20];
                f[14] = gpWord(call, -0x7f5c);
                if (call.callGuest(8, 0x123b30, 0x155aa8)) // AngleCmp
                    return;
            L155aa8:
                if (r[2].ud[0] == 0)
                {
                    r[3].ud[0] = 1;
                    DC_FIELD(CActionSeq, rotDone, call.ram, r[18].uw[0]) = r[3].uw[0];
                    goto L155ac8;
                L155ac0:
                    r[3].ud[0] = 1;
                    DC_FIELD(CActionSeq, rotDone, call.ram, r[18].uw[0]) = r[3].uw[0];
                }
            }
        }
    L155ac8:
        DC_FIELD(CActionSeq, rotDelay, call.ram, r[18].uw[0]) = DC_FIELD(CActionSeq, rotDelay, call.ram, r[18].uw[0]) - 0x1;
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, rotDelay, call.ram, r[18].uw[0]));
        if (sd(r[3].ud[0]) < 0)
        {
            DC_FIELD(CActionSeq, rotDelay, call.ram, r[18].uw[0]) = 0;
        }
        r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1384e0, 0x155af8)) // CCharacter::GetNowTime
                return;
        L155af8:
            f[20] = f[0];
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[5].ud[0] = sx(DC_FIELD(ActSeq, params[0], call.ram, r[3].uw[0]));
                r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                r[3].ud[0] = sx(DC_FIELD(CCharacter, motionNo, call.ram, r[4].uw[0]));
                if (r[5].ud[0] == r[3].ud[0])
                {
                    if (call.callGuest(8, 0x138470, 0x155b24)) // CCharacter::GetMotionInfo
                        return;
                L155b24:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_FIELD(ActSeq, params[1], call.ram, DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0])));
                        r[3].ud[0] = 7;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[3].ud[0] = sx(DC_FIELD(MotionInfo, endFrame, call.ram, r[2].uw[0]));
                            f[0] = r[3].uw[0];
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            {
                                const bool c = bozo::ps2f::le(f[1], f[20]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L155c08;
                            }
                            f[0] = bozo::ps2f::fromInt(DC_FIELD(MotionInfo, startFrame, call.ram, r[2].uw[0]));
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[20]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L155c08;
                            }
                            f[1] = bozo::fsub(call.ctx, f[1], DC_FIELD(MotionInfo, step, call.ram, r[2].uw[0]));
                            f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7da0));
                            {
                                const bool c = bozo::ps2f::le(f[0], f[20]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L155c08;
                            }
                            r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                            r[5].ud[0] = sx(DC_FIELD(CCharacter, motionNo, call.ram, r[4].uw[0]));
                            r[6].ud[0] = sx(call.sp() + 0x9c);
                            r[7] = {};
                            r[8] = {};
                            r[9] = {};
                            if (call.callGuest(8, 0x1383b0, 0x155bb8)) // CCharacter::GetMotionParam
                                return;
                        L155bb8:
                            r[16] = r[2];
                            if (r[16].ud[0] != 0)
                            {
                                f[1] = DC_FIELD(MotionSlot, state.time, call.ram, r[16].uw[0]);
                                f[0] = gpWord(call, -0x7ce4);
                                f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                                if (call.callGuest(8, 0x1110b0, 0x155bd8)) // fptosi
                                    return;
                            L155bd8:
                                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                                DC_FIELD(MotionSlot, state.time, call.ram, r[16].uw[0]) = f[0];
                            }
                            r[4].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]));
                            if (call.callGuest(8, 0x155470, 0x155bf4)) // DeleteSeq
                                return;
                        L155bf4:
                            DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                            r[3].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]));
                            if (r[3].ud[0] == 0)
                            {
                                DC_FIELD(CActionSeq, motionTail, call.ram, r[18].uw[0]) = 0;
                            }
                        }
                    }
                }
            }
        }
    L155c08:
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, motionTrigger, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, motionTriggerWait, call.ram, r[18].uw[0]));
            if (sd(r[3].ud[0]) <= 0)
            {
                r[5].ud[0] = sx(DC_FIELD(CActionSeq, motionHead, call.ram, r[18].uw[0]));
                if (r[5].ud[0] != 0)
                {
                    r[7].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                    if (r[7].ud[0] != 0)
                    {
                        r[6] = {};
                        r[4].ud[0] = sx(DC_FIELD(ActSeq, params[1], call.ram, r[5].uw[0]));
                        r[3].ud[0] = 7;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 6;
                            if (r[4].ud[0] != r[3].ud[0])
                            {
                                goto L155c64;
                            }
                        }
                        r[6].ud[0] = 2;
                    L155c64:
                        r[3].ud[0] = sx(DC_FIELD(CCharacter, motionNo, call.ram, r[7].uw[0]));
                        r[4].ud[0] = sx(DC_FIELD(ActSeq, params[0], call.ram, r[5].uw[0]));
                        if (r[3].ud[0] != r[4].ud[0])
                        {
                            r[3].ud[0] = sx(DC_FIELD(ActSeq, params[3], call.ram, r[5].uw[0]));
                            r[6].ud[0] = r[6].ud[0] | r[3].ud[0];
                        }
                        DC_FIELD(CCharacter, motionNo, call.ram, r[7].uw[0]) = r[4].uw[0];
                        DC_FIELD(CCharacter, motionFlags, call.ram, r[7].uw[0]) = r[6].uw[0];
                        r[3].ud[0] = 0xffffffffbf800000ull;
                        DC_FIELD(CCharacter, motionOverride, call.ram, r[7].uw[0]) = r[3].uw[0];
                        f[0] = DC_FIELD(ActSeq, params[2], call.ram, r[5].uw[0]);
                        r[3].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                        DC_FIELD(CCharacter, motionOverride, call.ram, r[3].uw[0]) = f[0];
                    }
                }
            }
        }
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, animeTrigger, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CActionSeq, animeTriggerWait, call.ram, r[18].uw[0]));
            if (sd(r[3].ud[0]) <= 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[16] = {};
                    goto L155e2c;
                L155cc8:
                    r[3].ud[0] = sx(DC_FIELD(ActSeq, kind, call.ram, r[17].uw[0]));
                    r[2].ud[0] = 0xf;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                    }
                    else
                    {
                        r[3].ud[0] = sx(DC_FIELD(ActSeq, frames, call.ram, r[17].uw[0]));
                        if (r[3].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(ActSeq, params[0], call.ram, r[17].uw[0]));
                            r[2].ud[0] = sx(0xffffffff);
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = sx(DC_FIELD(ActSeq, params[1], call.ram, r[17].uw[0]));
                                if (r[2].ud[0] == 0)
                                {
                                    r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                                    if (call.callGuest(8, 0x138020, 0x155d14)) // CCharacter::ClearTexAnime
                                        return;
                                }
                            }
                        L155d14:
                            r[2].ud[0] = sx(DC_FIELD(ActSeq, params[1], call.ram, r[17].uw[0]));
                            if (r[2].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                                r[5].ud[0] = sx(DC_FIELD(ActSeq, params[0], call.ram, r[17].uw[0]));
                                if (call.callGuest(8, 0x138080, 0x155d30)) // CCharacter::TexAnimeOn
                                    return;
                            L155d30:
                            }
                            else
                            {
                                r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                                r[5].ud[0] = sx(DC_FIELD(ActSeq, params[0], call.ram, r[17].uw[0]));
                                if (call.callGuest(8, 0x1380b0, 0x155d48)) // CCharacter::TexAnimeOff
                                    return;
                            }
                        L155d48:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x155470, 0x155d54)) // DeleteSeq
                                return;
                        L155d54:
                            DC_FIELD(CActionSeq, animeHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                            DC_FIELD(CActionSeq, animeFrame, call.ram, r[18].uw[0]) = 0;
                            goto L155e2c;
                        }
                        r[2].ud[0] = sd(sx(DC_FIELD(CActionSeq, animeFrame, call.ram, r[18].uw[0]))) < sd(r[3].ud[0]) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(DC_FIELD(ActSeq, params[2], call.ram, r[17].uw[0]));
                            if (r[2].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                                r[5].ud[0] = sx(DC_FIELD(ActSeq, params[0], call.ram, r[17].uw[0]));
                                if (call.callGuest(8, 0x1380b0, 0x155d90)) // CCharacter::TexAnimeOff
                                    return;
                            }
                        L155d90:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x155470, 0x155d9c)) // DeleteSeq
                                return;
                        L155d9c:
                            DC_FIELD(CActionSeq, animeHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                            DC_FIELD(CActionSeq, animeFrame, call.ram, r[18].uw[0]) = 0;
                            goto L155e2c;
                        }
                        r[3].ud[0] = sx(DC_FIELD(ActSeq, params[0], call.ram, r[17].uw[0]));
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(DC_FIELD(ActSeq, params[1], call.ram, r[17].uw[0]));
                            if (r[2].ud[0] == 0)
                            {
                                r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                                if (call.callGuest(8, 0x138020, 0x155dd4)) // CCharacter::ClearTexAnime
                                    return;
                            }
                        }
                    L155dd4:
                        r[2].ud[0] = sx(DC_FIELD(ActSeq, params[1], call.ram, r[17].uw[0]));
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                            r[5].ud[0] = sx(DC_FIELD(ActSeq, params[0], call.ram, r[17].uw[0]));
                            if (call.callGuest(8, 0x138080, 0x155df0)) // CCharacter::TexAnimeOn
                                return;
                        L155df0:
                        }
                        else
                        {
                            r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
                            r[5].ud[0] = sx(DC_FIELD(ActSeq, params[0], call.ram, r[17].uw[0]));
                            if (call.callGuest(8, 0x1380b0, 0x155e08)) // CCharacter::TexAnimeOff
                                return;
                        }
                    L155e08:
                        r[16].ud[0] = 1;
                        goto L155e24;
                    }
                    r[4] = r[17];
                    if (call.callGuest(8, 0x155470, 0x155e20)) // DeleteSeq
                        return;
                L155e20:
                    DC_FIELD(CActionSeq, animeHead, call.ram, r[18].uw[0]) = r[2].uw[0];
                L155e24:
                    if (r[16].ud[0] == 0)
                    {
                    L155e2c:
                        r[17].ud[0] = sx(DC_FIELD(CActionSeq, animeHead, call.ram, r[18].uw[0]));
                        if (r[17].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x155cc8))
                                return;
                            goto L155cc8;
                        }
                    }
                    DC_FIELD(CActionSeq, animeFrame, call.ram, r[18].uw[0]) = DC_FIELD(CActionSeq, animeFrame, call.ram, r[18].uw[0]) + 0x1;
                    r[3].ud[0] = sx(DC_FIELD(CActionSeq, animeHead, call.ram, r[18].uw[0]));
                    if (r[3].ud[0] == 0)
                    {
                        DC_FIELD(CActionSeq, animeTail, call.ram, r[18].uw[0]) = 0;
                        DC_FIELD(CActionSeq, animeTrigger, call.ram, r[18].uw[0]) = 0;
                    }
                }
            }
        }
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, motionTriggerWait, call.ram, r[18].uw[0]) - 0x1);
        DC_FIELD(CActionSeq, motionTriggerWait, call.ram, r[18].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, motionTriggerWait, call.ram, r[18].uw[0]));
        if (sd(r[3].ud[0]) < 0)
        {
            DC_FIELD(CActionSeq, motionTriggerWait, call.ram, r[18].uw[0]) = 0;
        }
        DC_FIELD(CActionSeq, animeTriggerWait, call.ram, r[18].uw[0]) = DC_FIELD(CActionSeq, animeTriggerWait, call.ram, r[18].uw[0]) - 0x1;
        r[3].ud[0] = sx(DC_FIELD(CActionSeq, animeTriggerWait, call.ram, r[18].uw[0]));
        if (sd(r[3].ud[0]) < 0)
        {
            DC_FIELD(CActionSeq, animeTriggerWait, call.ram, r[18].uw[0]) = 0;
        }
        r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(r[18].uw[0] + 0x10);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x155eb0))
                return;
        L155eb0:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80) = DC_FIELD(CActionSeq, rotX, call.ram, r[18].uw[0]);
            r[16].ud[0] = sx(call.sp() + 0x84);
            DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = DC_FIELD(CActionSeq, rotY, call.ram, r[18].uw[0]);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88) = DC_FIELD(CActionSeq, rotZ, call.ram, r[18].uw[0]);
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x8c) = 0;
            f[1] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
            f[0] = gpWord(call, -0x7ce0);
            f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x155ee8)) // fptosi
                return;
        L155ee8:
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x155ef4)) // fptosi
                return;
        L155ef4:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = 0x40000000;
            f[0] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
            f[1] = bozo::fsub(call.ctx, f[0], bozo::fmul(call.ctx, gpWord(call, -0x7f50), bozo::fmul(call.ctx, r[2].uw[0], f[1])));
            DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = f[1];
            f[0] = gpWord(call, -0x7f50);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L155f48;
            }
            f[1] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7ce0));
            DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = f[0];
        L155f48:
            f[1] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
            f[0] = gpWord(call, -0x7cdc);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L155f6c;
            }
            f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7cd8));
            DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = f[0];
        L155f6c:
            r[4].ud[0] = sx(DC_FIELD(CActionSeq, chara, call.ram, r[18].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x34));
            if (call.callGuest(8, r[25].uw[0], 0x155f84))
                return;
        }
    L155f84:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1554a0, 0x155590, 0x1555cc, 0x1555f0, 0x15560c, 0x15561c, 0x155628, 0x155648, 0x155658, 0x155664,
               0x155690, 0x15569c, 0x1556c4, 0x1556d0, 0x1556f0, 0x155714, 0x155720, 0x155740, 0x15576c, 0x1557a8,
               0x1557b8, 0x1557c4, 0x1557e8, 0x15580c, 0x155820, 0x1554e8, 0x15586c, 0x15587c, 0x155888, 0x1558c8,
               0x1558d8, 0x1558e4, 0x155908, 0x15592c, 0x155940, 0x15584c, 0x1559a0, 0x1559c0, 0x1559e4, 0x155a0c,
               0x155a24, 0x155a74, 0x155a90, 0x155aa8, 0x155af8, 0x155b24, 0x155bb8, 0x155bd8, 0x155bf4, 0x155d14,
               0x155d30, 0x155d48, 0x155d54, 0x155d90, 0x155d9c, 0x155dd4, 0x155df0, 0x155e08, 0x155e20, 0x155cc8,
               0x155eb0, 0x155ee8, 0x155ef4, 0x155f84);

    // CVisualPolyVu1::__as(const CVisualPolyVu1 &): it calls CVisualVu1::__as.
    DC_ROUTINE(0x143360, "__as__14CVisualPolyVu1FRC14CVisualPolyVu1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x143378: goto L143378;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x143390, 0x143378)) // CVisualVu1::__as
            return;
    L143378:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x143360, 0x143378);

    // CVisualVu1::__as(const CVisualVu1 &): it calls CVisual::__as.
    DC_ROUTINE(0x143390, "__as__10CVisualVu1FRC10CVisualVu1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1433b0: goto L1433b0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x1433f0, 0x1433b0)) // CVisual::__as
            return;
    L1433b0:
        DC_FIELD(CVisualVu1, word10, call.ram, r[17].uw[0]) = DC_FIELD(CVisualVu1, word10, call.ram, r[16].uw[0]);
        DC_FIELD(CVisualVu1, word14, call.ram, r[17].uw[0]) = DC_FIELD(CVisualVu1, word14, call.ram, r[16].uw[0]);
        DC_FIELD(CVisualVu1, vuData, call.ram, r[17].uw[0]) = DC_FIELD(CVisualVu1, vuData, call.ram, r[16].uw[0]);
        DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[17].uw[0]) = DC_FIELD(CVisualVu1, vuDataSize, call.ram, r[16].uw[0]);
        r[2] = r[17];
        call.close(0x30, saves);
    }
    DC_RESUMES(0x143390, 0x1433b0);

    // CVisual::__as(const CVisual &): a leaf (no calls).
    DC_ROUTINE(0x1433f0, "__as__7CVisualFRC7CVisual", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CVisual, word00, call.ram, r[4].uw[0]) = DC_FIELD(CVisual, word00, call.ram, r[5].uw[0]);
        DC_FIELD(CVisual, word04, call.ram, r[4].uw[0]) = DC_FIELD(CVisual, word04, call.ram, r[5].uw[0]);
        r[2] = r[4];
        return;
    }

    // CategoryAttr::CategoryAttr(): it calls CategoryAttr::Initialize.
    DC_ROUTINE(0x143410, "__ct__12CategoryAttrFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x143428: goto L143428;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x143440, 0x143428)) // CategoryAttr::Initialize
            return;
    L143428:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x143410, 0x143428);

    // CBombEffect::CBombEffect(): it calls CBombEffect::Initialize.
    DC_ROUTINE(0x143460, "__ct__11CBombEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x143478: goto L143478;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x143490, 0x143478)) // CBombEffect::Initialize
            return;
    L143478:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x143460, 0x143478);

    // CMajinBeem::CMajinBeem(): it calls CMajinBeem::Initialize.
    DC_ROUTINE(0x1434c0, "__ct__10CMajinBeemFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1434d8: goto L1434d8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1434f0, 0x1434d8)) // CMajinBeem::Initialize
            return;
    L1434d8:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1434c0, 0x1434d8);

    // MAP_NPC_MODEL::MAP_NPC_MODEL(): it calls CCharacter::CCharacter.
    DC_ROUTINE(0x143500, "__ct__13MAP_NPC_MODELFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x143518: goto L143518;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x143530, 0x143518)) // CCharacter::CCharacter
            return;
    L143518:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x143500, 0x143518);

    // MotionParam::MotionParam(): a leaf (no calls).
    DC_ROUTINE(0x143610, "__ct__11MotionParamFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = r[4];
        return;
    }

    // CTextureAnime::CTextureAnime(): it calls CTextureAnime::CTextureAnime.
    DC_ROUTINE(0x143620, "__ct__13CTextureAnimeFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x143638: goto L143638;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x167870, 0x143638)) // CTextureAnime::__ct
            return;
    L143638:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x143620, 0x143638);
}
