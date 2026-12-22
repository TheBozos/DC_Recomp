// CCharacter (0x1390b0..): accessors, and its frame's steps (Step, ShadowStep, ClothStep; world.h: charaStepHold).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x138050, "TextureAnime__10CCharacterFi", void, CCharacter_TextureAnime, (int self, int frame))
    {
        CTextureAnime_TexAnime(self + 220, frame);
    }

    // bool CNPCharacter::CheckDraw(): drawn when it is on (+ 0x146C) and shown (+ 0xBC) and its fade (+ 0xCEC) is
    // above 0. v0 cleared whole when not (f0 0 and f1 the fade, FCR31.C the compare, once it gets there).
    DC_FUNCTION(0x156670, "CheckDraw__12CNPCharacterFv", int, CNPCharacter_CheckDraw, (int self))
    {
        uint32_t n = self;
        if (!*Pointer<uint32_t>(n + 5228))
            return 0;
        if (!*Pointer<uint32_t>(n + 188))
            return 0;
        if (asFloat(*Pointer<uint32_t>(n + 3308)) <= 0.0f)
            return 0;
        return 1;
    }

    // void CNPCharacter::ShadowStep(): CCharacter's (guest code) when it is on (+ 0x146C), shown (+ 0xBC) and has a
    // shadow (+ 0x1474). v1 the last flag read.
    DC_FUNCTION(0x1560f0, "ShadowStep__12CNPCharacterFv", void, CNPCharacter_ShadowStep, (int self))
    {
        uint32_t n = self;
        bool c = true;
        if (!*Pointer<uint32_t>(n + 5228))
            c = false;
        else if (!*Pointer<uint32_t>(n + 188))
            c = false;
        else if (!*Pointer<uint32_t>(n + 5236))
            c = false;
        if (!c)
            return;
        CCharacter_ShadowStep(self);
    }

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
    DC_FUNCTION(0x138220, "FootSoundEnable__10CCharacterFi", void, CCharacter_FootSoundEnable, (Pointer<CCharacter> self, int on))
    {
        self->footSoundOn = on;
    }

    // void CCharacter::SetPosition(float x, float y, float z): its own (0x156CD0), then its two frames' (+ 0xBC,
    // + 0xC0, CFrame::SetPosition, when there). s0 this, f22 f21 f20 x y z.
    DC_FUNCTION(0x138fb0, "SetPosition__10CCharacterFfff", void, CCharacter_SetPosition3, (int self, Float x, Float y, Float z))
    {
        CObject_SetPosition3(self, x, y, z);
        int n = *Pointer<uint32_t>(self + 188);
        if (n)
            CFrame_SetPosition2(n, x, y, z);
        int n2 = *Pointer<uint32_t>(self + 192);
        if (n2)
            CFrame_SetPosition2(n2, x, y, z);
    }

    // void CCharacter::GetWorldPosition(float *out): its position from its virtual (vtable + 0xA0: GetPosition),
    // w 1, then through its frame's (+ 0xBC, + 0x110, when there) CFrame::GetWorldPosition. s1 this, s0 out; t9 the
    // virtual.
    DC_FUNCTION(0x139040, "GetWorldPosition__10CCharacterFPf", void, CCharacter_GetWorldPosition, (int self, int out))
    {
        callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(self + 160) + 160), self, out);
        *Pointer<uint32_t>(out + 12) = 0x3f800000;
        int n = *Pointer<uint32_t>(*Pointer<uint32_t>(self + 188) + 272);
        if (!n)
            return;
        CFrame_GetWorldPosition(n, out, out);
    }

    // void CCharacter::Step(): a character's frame: its motion, place, shadow and cloth, unless held (charaStepHold).
    DC_FUNCTION(0x138530, "Step__10CCharacterFv", void, CCharacter_Step, (Pointer<CCharacter> self))
    {
        Frame<0x60> frame;
        self->motionState = 0;
        if (int(self->motionNo) >= 0)
        {
            Member(CharacterStepFrame, motionIndex, frame + 0x58) = -1;
            Pointer<MotionSlot> motionParam(CCharacter_GetMotionParam(self, self->motionNo, frame + 0x58, 0, 0, frame + 0x5c));
            if (motionParam && motionParam->motionInfo)
            {
                Float time = asFloat(motionParam->state.time);
                self->motionState = 2;
                Pointer<MotionInfo> motionInfo(motionParam->motionInfo + (Member(CharacterStepFrame, motionIndex, frame + 0x58) << 4));
                if (motionInfo && time >= Float(int(motionInfo->startFrame)))
                {
                    Float f = Float(int(motionInfo->endFrame));
                    if (time <= f && f - asFloat(motionInfo->step) - asFloat(*Pointer<uint32_t>(0x2a18bc)) <= time)
                        self->motionState = 3;
                }
                motionParam->state.motion = Member(CharacterStepFrame, motionIndex, frame + 0x58);
                if (motionParam->state.motion != motionParam->state.motionPlaying)
                {
                    int motionNo = self->motionNo;
                    if (motionNo != 1 && motionNo != 2)
                    {
                        motionParam->state.nextKey = *Pointer<uint32_t>(motionParam->motionInfo + (Member(CharacterStepFrame, motionIndex, frame + 0x58) << 4));
                        self->motionState = 1;
                    }
                    else
                    {
                        motionParam->state.nextKey = NextMotionTime_GET_EX(motionParam->motionInfo, motionParam.address + 16);
                        motionParam->state.nextKey += 2;
                    }
                }
                int n = (Member(CharacterStepFrame, motionIndex, frame + 0x58) << 4) + motionParam->motionInfo;
                int n2 = n + 8;
                Float f2 = asFloat(*Pointer<uint32_t>(n + 8));
                Float blendStep = asFloat(motionParam->state.blendStep);
                Float motionOverride = asFloat(self->motionOverride);
                if (motionOverride > 0.0f)
                    *Pointer<uint32_t>(n2) = motionOverride.bits;
                if (self->motionFlags & 1 || world().charaStepHold)
                {
                    *Pointer<uint32_t>((Member(CharacterStepFrame, motionIndex, frame + 0x58) << 4) + motionParam->motionInfo + 8) = 0;
                    motionParam->state.blendStep = 0;
                }
                if (self->motionFlags & 2)
                {
                    int n3 = (Member(CharacterStepFrame, motionIndex, frame + 0x58) << 4) + motionParam->motionInfo;
                    if (asFloat(*Pointer<uint32_t>(0x2a18bc)) + (asFloat(motionParam->state.time) + f2) >= Float(int(*Pointer<uint32_t>(n3 + 4))))
                        *Pointer<uint32_t>(n3 + 8) = 0;
                }
                if (self->motionFlags & 4)
                {
                    motionParam->state.blendStep = Float(1.0f).bits;
                    motionParam->state.key = *Pointer<uint32_t>(motionParam->motionInfo + (Member(CharacterStepFrame, motionIndex, frame + 0x58) << 4));
                    motionParam->state.nextKey = *Pointer<uint32_t>(motionParam->motionInfo + (Member(CharacterStepFrame, motionIndex, frame + 0x58) << 4));
                    motionParam->state.time = Float(int(Pointer<MotionInfo>(motionParam->motionInfo + (Member(CharacterStepFrame, motionIndex, frame + 0x58) << 4))->startFrame)).bits;
                }
                self->motionFlags &= -5;
                SetMotionEX(self->rootFrame, motionParam, motionParam->motionInfo, motionParam.address + 16, motionParam->frameInf);
                int motionInfo2 = motionParam->motionInfo;
                if (motionInfo2)
                {
                    *Pointer<uint32_t>((Member(CharacterStepFrame, motionIndex, frame + 0x58) << 4) + motionInfo2 + 8) = f2.bits;
                    motionParam->state.blendStep = blendStep.bits;
                }
                if (self->lightDim)
                {
                    Float f3 = asFloat(self->lightScale) - asFloat(*Pointer<uint32_t>(0x2a18c0));
                    self->lightScale = f3.bits;
                    Float lightScaleMin = asFloat(self->lightScaleMin);
                    if (f3 < lightScaleMin)
                        self->lightScale = lightScaleMin.bits;
                }
                else
                {
                    Float f4 = asFloat(self->lightScale) + asFloat(*Pointer<uint32_t>(0x2a18c0));
                    self->lightScale = f4.bits;
                    if (f4 > 1.0f)
                        self->lightScale = Float(1.0f).bits;
                }
                int tintTarget = self->tintTarget;
                if (tintTarget >= 0 && tintTarget < 2)
                {
                    for (int i = 0; turn(i < 3); i++)
                    {
                        int n4 = i << 2;
                        Pointer<CCharacter> character(n4 + self.address);
                        int n5 = character.address + 3280;
                        int n6 = 1;
                        if (asFloat(Pointer<CCharacter>(n4 + self.address)->tintColors[self->tintTarget * 4]) <= asFloat(character->tint[0]))
                            n6 = 0;
                        if (n6)
                        {
                            Element(CCharacter, tint, uint32_t(n5)) = (asFloat(Element(CCharacter, tint, uint32_t(n5))) + 10.0f).bits;
                            Float tintColors = asFloat(Pointer<CCharacter>(n4 + self.address)->tintColors[self->tintTarget * 4]);
                            if (tintColors < asFloat(Element(CCharacter, tint, uint32_t(n5))))
                                Element(CCharacter, tint, uint32_t(n5)) = tintColors.bits;
                        }
                        Float tint = asFloat(Element(CCharacter, tint, uint32_t(n5)));
                        if (asFloat(Pointer<CCharacter>(n4 + self.address)->tintColors[self->tintTarget * 4]) < tint)
                        {
                            Element(CCharacter, tint, uint32_t(n5)) = (tint - 10.0f).bits;
                            Float tintColors2 = asFloat(Pointer<CCharacter>(n4 + self.address)->tintColors[self->tintTarget * 4]);
                            if (tintColors2 > asFloat(Element(CCharacter, tint, uint32_t(n5))))
                                Element(CCharacter, tint, uint32_t(n5)) = tintColors2.bits;
                        }
                    }
                }
                else
                {
                    for (int i2 = 0; turn(i2 < 3); i2++)
                    {
                        Pointer<CCharacter> character2((i2 << 2) + self.address);
                        int n7 = character2.address + 3280;
                        Float f5 = asFloat(character2->tint[0]) - 10.0f;
                        character2->tint[0] = f5.bits;
                        if (f5 < 0.0f)
                            Element(CCharacter, tint, uint32_t(n7)) = 0;
                    }
                }
                Float time2 = asFloat(motionParam->state.time);
                callAt<void>(Pointer<CCharacterVtbl>(self->vtable)->getWorldPosition, int(self.address), int(frame + 0x40));
                Float f6 = time - time2;
                Float f7;
                if (f6 < 0.0f)
                    f7 = -f6;
                else
                    f7 = f6;
                if (f7 < 1.0f)
                {
                    for (int i3 = 0; i3 < 6 && self->footSoundOn; i3++)
                    {
                        int footSoundId = self->footSoundId;
                        if (footSoundId < 0 || self->footSoundWait)
                            break;
                        loopTurned();
                        int n8 = self.address + (((i3 << 2) + i3) << 2);
                        Pointer<CharaFootSound> charaFootSound(n8 + 3424);
                        Float f8 = Float(int(Pointer<CharaFootSound>(n8 + 3424)->frame));
                        if (f8 >= 0.0f && charaFootSound->motion == Member(CharacterStepFrame, motionSlot, frame + 0x5c) && f8 >= time && f8 < time2)
                        {
                            SndPlayFootSound(footSoundId, charaFootSound->foot, frame + 0x40);
                            self->footSoundWait = 5;
                        }
                    }
                }
                if (f6 < 0.0f)
                    f6 = -f6;
                if (f6 < 1.0f)
                {
                    for (int i4 = 0; turn(i4 < 32 && self->eventsOn); i4++)
                    {
                        int n9 = self.address + (((i4 << 2) + i4) << 2);
                        Pointer<CharaEvent> charaEvent(n9 + 3560);
                        Float f9 = Float(int(Pointer<CharaEvent>(n9 + 3560)->frame));
                        if (f9 >= 0.0f && charaEvent->motion == Member(CharacterStepFrame, motionSlot, frame + 0x5c) && f9 >= time && f9 < time2)
                        {
                            int kind = charaEvent->kind;
                            if (kind == 1)
                                SndSePlay(charaEvent->sound, -1, 0);
                            else if (!kind && self->footSoundOn)
                                SndPlayFootSound(self->footSoundId, charaEvent->sound, frame + 0x40);
                        }
                    }
                }
                self->footSoundWait--;
                if (int(self->footSoundWait) < 0)
                    self->footSoundWait = 0;
            }
        }
    }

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
    DC_FUNCTION(0x138e50, "ClothStep__10CCharacterFi", void, CCharacter_ClothStep, (Pointer<CCharacter> self, int a1))
    {
        Frame<0x50> frame;
        if (world().charaStepHold)
            return;
        sceVu0CopyVector(frame + 0x40, self.address + 16);
        int rootFrame = self->rootFrame;
        if (rootFrame)
        {
            CFrame_SetPosition2(rootFrame, asFloat(self->posX), asFloat(self->posY), asFloat(self->posZ));
            CFrame_SetRotation(self->rootFrame, asFloat(self->rotX), asFloat(self->rotY), asFloat(self->rotZ));
            int parent = Pointer<CFrame>(self->rootFrame)->parent;
            if (parent)
            {
                self->posW = 0x3f800000;
                CFrame_GetWorldPosition(parent, frame + 0x40, self.address + 16);
            }
        }
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            int n = i << 2;
            Pointer<CCloth> clothSlots(Element(CCharacter, clothSlots, uint32_t(self->cloths + n)));
            if (clothSlots)
            {
                clothSlots->wind = self->clothWind;
                Pointer<CCloth>(Element(CCharacter, clothSlots, uint32_t(self->cloths + n)))->floorY = Member(FVector, y, frame + 0x44);
                CCloth_Step(*Pointer<uint32_t>(self->cloths + n), a1);
            }
            i++;
        }
    }

    // CCharacter::CCharacter(): the base set up (CObject's), then its own fields and vtable.
    DC_FUNCTION(0x143530, "__ct__10CCharacterFv", void, CCharacter_construct, (Pointer<CCharacter> self))
    {
        CObject_construct(self);
        self->vtable = 0x2a12b0;
        CTextureAnime_construct(self.address + 220);
        MotionParam_construct(self.address + 736);
        MotionParam_construct(self.address + 864);
        game_construct_array(self.address + 1056, 0x143610, 0, 128, 8);
        game_construct_array(self.address + 2080, 0x143610, 0, 128, 8);
        game_construct_array(self.address + 3328, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(self->vtable)->initialize, int(self.address));
    }

    // void CCharacter::Initialize(): a character reset: its frames, motions, events, lights, foot sounds and texture
    // animations.
    DC_FUNCTION(0x1399d0, "Initialize__10CCharacterFv", int, CCharacter_Initialize, (Pointer<CCharacter> self))
    {
        Frame<0x50> frame;
        CObject_Initialize(self, 1.0f);
        self->rootFrame = 0;
        self->motionNo = 0;
        self->partFrame = 0;
        self->motionOverride = Float(-1.0f).bits;
        self->frameData = 0;
        self->shadowFrameData = 0;
        self->keyData = 0;
        self->wordC6C = 0;
        self->word358 = 0;
        self->motion0Data = 0;
        self->word34C = 0;
        self->word348 = 0;
        self->word350 = 0;
        self->word354 = 0;
        int i = self.address + 736;
        int i2 = self.address + 864;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        self->shadowMotion0Data = 0;
        self->motionFlags = 0;
        self->cloths = self.address + 3192;
        for (int i4 = 0; turn(i4 < 4); i4++)
            *Pointer<uint32_t>(self->cloths + (i4 << 2)) = 0;
        self->clothWind = 0;
        for (int i5 = 0; turn(i5 < 8); i5++)
        {
            Pointer<CCharacter> character((i5 << 2) + self.address);
            character->motionTypes[0] = 0;
            character->shadowMotionTypes[0] = 0;
            character->motionKeyStart[0] = -1;
            character->motionKeyEnd[0] = -1;
            int n = self.address + (i5 << 7);
            at_103568(n + 1056, 0, 128);
            at_103568(n + 2080, 0, 128);
        }
        self->bodyRadius = Float(7.0f).bits;
        self->shopTalkScale = Float(17.0f).bits;
        self->bodySizeC = Float(60.0f).bits;
        self->lightDim = 0;
        self->lightScale = Float(1.0f).bits;
        self->wordCF4 = 0;
        self->wordCF8 = 0;
        self->lightScaleMin = *Pointer<uint32_t>(0x2a1868);
        self->ambientAddR = 0;
        self->ambientAddG = 0;
        self->ambientAddB = 0;
        self->ambientAlpha = Float(-1.0f).bits;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x250f50);
        for (int i6 = 0; turn(i6 < 2); i6++)
            sceVu0CopyVector(self.address + (i6 << 4) + 3248, frame + 0x40);
        sceVu0CopyVector(self.address + 3280, frame + 0x40);
        self->motionTypes[0] = self.address + 736;
        self->shadowMotionTypes[0] = self.address + 864;
        self->motionKeyStart[0] = 0;
        self->motionKeyEnd[0] = 256;
        for (int i7 = 0; turn(i7 < 16); i7++)
        {
            Pointer<CCharacter> character2((((i7 << 2) + i7) << 2) + self.address);
            character2->slots1068[0].time = 0xbf800000;
            character2->slots1068[0].id = -1;
            character2->slots1068[0].word0C = 0;
        }
        for (int i8 = 0; turn(i8 < 6); i8++)
        {
            int n2 = (((i8 << 2) + i8) << 2) + self.address;
            Member(CharaFootSound, foot, uint32_t(n2 + 3432)) = -1;
            Pointer<CharaFootSound>(n2 + 3424)->frame = -1;
        }
        self->footSoundWait = 0;
        self->footSoundId = 0;
        self->footSoundOn = 1;
        CCharacter_ClearEvent(self, -1);
        self->eventsOn = 1;
        self->motionState = 0;
        self->infoCopy = 0;
        CCharacter_ClearPointLight(self);
        return 1;
    }

    // void CCharacter::Draw(): a character drawn: its frames, cloth, shadow and weapon.
    DC_FUNCTION(0x139310, "Draw__10CCharacterFv", void, CCharacter_Draw, (Pointer<CCharacter> self))
    {
        Frame<0x1d0> frame;
        int rootFrame = self->rootFrame;
        if (rootFrame)
        {
            CFrame_SetPosition2(rootFrame, asFloat(self->posX), asFloat(self->posY), asFloat(self->posZ));
            CFrame_SetRotation(self->rootFrame, asFloat(self->rotX), asFloat(self->rotY), asFloat(self->rotZ));
            CFrame_SetScale2(self->rootFrame, asFloat(self->scaleX), asFloat(self->scaleY), asFloat(self->scaleZ));
        }
        int n = 1;
        if (asFloat(self->lightScale) >= 1.0f)
            n = 0;
        int n2 = n & 255;
        MGGetAmbient(frame + 0x90);
        MGGetPLight(frame + 0xb0, frame + 0xf0);
        sceVu0CopyMatrix(frame + 0x130, frame + 0xf0);
        sceVu0CopyMatrix(frame + 0x170, frame + 0xb0);
        sceVu0CopyVector(frame + 0xa0, frame + 0x90);
        int i = 3;
        for (int i2 = 0; turn(i2 < 2); i2++)
        {
            int n3 = i << 2;
            Pointer<TitleLightSet> titleLightSet(n3 + (frame + 0));
            if (0.0f != asFloat(titleLightSet->dirX[92]) || 0.0f != asFloat(titleLightSet->dirY[92]) || 0.0f != asFloat(titleLightSet->dirZ[92]))
                break;
            int n4 = ((i2 << 1) + i2) << 4;
            if (Member(CFakePointLight, active, uint32_t(n4 + self.address + 3368)))
            {
                callAt<void>(Pointer<CCharacterVtbl>(self->vtable)->getPositionPtr, int(self.address), int(frame + 0x1b0));
                sceVu0SubVector(frame + 0x1c0, self.address + n4 + 3328, frame + 0x1b0);
                Float distVector = DistVector(frame + 0x1c0);
                int n5 = n4 + self.address;
                int n6 = n5 + 3364;
                if (distVector <= asFloat(Member(CFakePointLight, farDist, uint32_t(n5 + 3364))))
                {
                    int n7 = frame + 0x1c0;
                    sceVu0Normalize(n7, n7);
                    Pointer<TitleLightSet> titleLightSet2(n3 + (frame + 0));
                    titleLightSet2->dirX[44] = Pointer<FVector>(frame + 0x1c0)->x;
                    titleLightSet2->dirY[44] = Member(FVector, y, frame + 0x1c4);
                    titleLightSet2->dirZ[44] = Member(FVector, z, frame + 0x1c8);
                    Float f = 1.0f;
                    Float nearDist = asFloat(Member(CFakePointLight, nearDist, uint32_t(n4 + self.address + 3360)));
                    if (distVector > nearDist)
                        f = 1.0f - (distVector - nearDist) / (asFloat(Member(CFakePointLight, farDist, uint32_t(n6))) - nearDist);
                    int n8 = n4 + self.address;
                    Pointer<TitleLightSet> titleLightSet3((i << 4) + (frame + 0));
                    titleLightSet3->colours[11].x = (asFloat(Member(CFakePointLight, colorR, uint32_t(n8 + 3344))) * f).bits;
                    titleLightSet3->colours[11].y = (asFloat(Member(CFakePointLight, colorG, uint32_t(n8 + 3348))) * f).bits;
                    titleLightSet3->colours[11].z = (asFloat(Member(CFakePointLight, colorB, uint32_t(n8 + 3352))) * f).bits;
                    titleLightSet3->colours[11].w = Member(CFakePointLight, colorA, uint32_t(n8 + 3356));
                    i--;
                    if (i < 3)
                        break;
                }
            }
        }
        if (n2)
        {
            int n9 = frame + 0x90;
            sceVu0ScaleVectorXYZ(n9, n9, asFloat(self->lightScale));
            for (int i3 = 0; turn(i3 < 4); i3++)
            {
                int n10 = (i3 << 4) + (frame + 0) + 240;
                sceVu0ScaleVectorXYZ(n10, n10, asFloat(self->lightScale));
            }
        }
        Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x90)->x) + (asFloat(self->ambientAddR) + asFloat(self->tint[0]))).bits;
        Member(FVector, y, frame + 0x94) = (asFloat(Member(FVector, y, frame + 0x94)) + (asFloat(self->ambientAddG) + asFloat(self->tint[1]))).bits;
        Member(FVector, z, frame + 0x98) = (asFloat(Member(FVector, z, frame + 0x98)) + (asFloat(self->ambientAddB) + asFloat(self->tint[2]))).bits;
        Float ambientAlpha = asFloat(self->ambientAlpha);
        if (ambientAlpha >= 0.0f)
            Member(FVector, w, frame + 0x9c) = ambientAlpha.bits;
        MGSetAmbient(frame + 0x90);
        MGSetPLight(frame + 0xb0, frame + 0xf0);
        MGDraw(self->rootFrame);
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 4)
            {
                MGSetAmbient(frame + 0xa0);
                MGSetPLight(frame + 0x170, frame + 0x130);
                return;
            }
            loopTurned();
            int n11 = *Pointer<uint32_t>(self->cloths + (i4 << 2));
            if (n11)
                CCloth_Draw(n11);
            i4++;
        }
    }

    // void CCharacter::SetFootSound(float, float, int): a foot sound set on the motion's frames.
    DC_FUNCTION(0x1380e0, "SetFootSound__10CCharacterFffi", int, CCharacter_SetFootSound, (int self, Float a1, Float a2, int a3))
    {
        int i, n, i2, n2;
        Pointer<CharaFootSound> charaFootSound, charaFootSound2;
        i = 0;
        for (;;)
        {
            if (i >= 6)
                goto L1;
            loopTurned();
            n = self + (((i << 2) + i) << 2);
            charaFootSound = Pointer<CharaFootSound>(n + 3424);
            if (Float(int(Pointer<CharaFootSound>(n + 3424)->frame)) < 0.0f)
                break;
            i++;
        }
        charaFootSound->frame = fptosi(a1);
        charaFootSound->foot = 0;
        charaFootSound->motion = a3;
    L1:
        i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return 1;
            loopTurned();
            n2 = self + (((i2 << 2) + i2) << 2);
            charaFootSound2 = Pointer<CharaFootSound>(n2 + 3424);
            if (Float(int(Pointer<CharaFootSound>(n2 + 3424)->frame)) < 0.0f)
            {
                charaFootSound2->frame = fptosi(a2);
                charaFootSound2->foot = 1;
                charaFootSound2->motion = a3;
                return 1;
            }
            i2++;
        }
    }

    // void CCharacter::SetRotation(float, float, float): the rotation set on the character and its frame.
    DC_FUNCTION(0x139150, "SetRotation__10CCharacterFfff", void, CCharacter_SetRotation3, (Pointer<CCharacter> self, Float a1, Float a2, Float a3))
    {
        CObject_SetRotation3(self, a1, a2, a3);
        int rootFrame = self->rootFrame;
        if (rootFrame)
            CFrame_SetRotation(rootFrame, a1, a2, a3);
        int partFrame = self->partFrame;
        if (partFrame)
            CFrame_SetRotation(partFrame, a1, a2, a3);
    }

    // void CCharacter::SetScale(float, float, float): the scale set on the character and its frame.
    DC_FUNCTION(0x139250, "SetScale__10CCharacterFfff", void, CCharacter_SetScale2, (Pointer<CCharacter> self, Float a1, Float a2, Float a3))
    {
        CObject_SetScale2(self, a1, a2, a3);
        int rootFrame = self->rootFrame;
        if (rootFrame)
            CFrame_SetScale2(rootFrame, a1, a2, a3);
        int partFrame = self->partFrame;
        if (partFrame)
            CFrame_SetScale2(partFrame, a1, a2, a3);
    }

    // void CCharacter::ClearEvent(int): an event slot (or all of them) cleared.
    DC_FUNCTION(0x138300, "ClearEvent__10CCharacterFi", void, CCharacter_ClearEvent, (int self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            if (a1 < 0 || Member(CharaEvent, motion, uint32_t((((i << 2) + i) << 2) + self + 3572)) == a1)
            {
                int n = (((i << 2) + i) << 2) + self;
                Member(CharaEvent, sound, uint32_t(n + 3568)) = -1;
                Pointer<CharaEvent>(n + 3560)->frame = -1;
                Member(CharaEvent, word10, uint32_t(n + 3576)) = 0;
            }
            i++;
        }
    }

    // void CCharacter::ClearPointLight(): the point lights cleared.
    DC_FUNCTION(0x137ea0, "ClearPointLight__10CCharacterFv", void, CCharacter_ClearPointLight, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 2)
                return;
            loopTurned();
            int n = (((i << 1) + i) << 4) + self;
            Member(CFakePointLight, active, uint32_t(n + 3368)) = 0;
            Member(CFakePointLight, positionW, uint32_t(n + 3372)) = Float(-1.0f).bits;
            i++;
        }
    }

    // CNPCharacter::CNPCharacter(): a villager set up (CCharacter's), then its own fields and vtable.
    DC_FUNCTION(0x156a70, "__ct__12CNPCharacterFv", void, CNPCharacter_construct, (Pointer<CNPCharacter> self))
    {
        CObject_construct2(self, 1.0f);
        self->vtable = 0x2a12b0;
        CTextureAnime_construct2(self.address + 220, 0, 0);
        game_construct_array(self.address + 1056, 0x143610, 0, 128, 8);
        game_construct_array(self.address + 2080, 0x143610, 0, 128, 8);
        game_construct_array(self.address + 3328, 0x156b60, 0, 48, 2);
        callAt<void>(Pointer<CCharacterVtbl>(self->vtable)->initialize, int(self.address));
        self->vtable = 0x2a13c0;
        callAt<void>(Pointer<CCharacterVtbl>(self->vtable)->initialize, int(self.address));
    }

    // void CNPCharacter::Initialize(): a villager reset (CCharacter's, then its sequences).
    DC_FUNCTION(0x1569e0, "Initialize__12CNPCharacterFv", void, CNPCharacter_Initialize, (Pointer<CNPCharacter> self))
    {
        CCharacter_Initialize(self);
        self->on = 0;
        self->shown = 0;
        self->ambientR = 0;
        self->ambientG = 0;
        self->ambientB = 0;
        self->fade = 0;
        self->fadeStep = 0;
        self->fadeStepOnce = -1;
        self->wordB0 = Float(7.0f).bits;
        self->textureGroup = 0;
        self->word1468 = 0;
        self->talkVariants = 0;
        self->homeReady = 0;
        self->name = 0;
        CNPCharacter_ClearSeq(self);
        self->partsNo = 0;
        self->word1480 = 0;
        self->stepHidden = 0;
        self->word1490 = -1;
    }

    // void CNPCharacter::ClearSeq(): a villager's action sequences cleared.
    DC_FUNCTION(0x156350, "ClearSeq__12CNPCharacterFv", void, CNPCharacter_ClearSeq, (Pointer<CNPCharacter> self))
    {
        self->seqNow = 0;
        self->seqNext = 0;
        self->seqOn = 1;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            self->seqs[i].kind = 0;
            i++;
        }
    }

    // int CNPCharacter::Step(): a villager's frame: its sequence checked, its motion and shadow stepped.
    DC_FUNCTION(0x155fb0, "Step__12CNPCharacterFv", void, CNPCharacter_Step, (Pointer<CNPCharacter> self))
    {
        if (!self->on)
            return;
        if (!self->rootFrame)
            return;
        if (self->shown || self->stepHidden)
            CCharacter_Step(self);
        int fadeStep = self->fadeStep;
        int fadeStepOnce = self->fadeStepOnce;
        if (Float(fadeStepOnce) > 0.0f)
            fadeStep = fadeStepOnce;
        self->fadeStepOnce = -1;
        if (self->shown)
            self->fade = (asFloat(self->fade) + Float(fadeStep)).bits;
        else
            self->fade = (asFloat(self->fade) - Float(fadeStep)).bits;
        if (asFloat(self->fade) < 0.0f)
            self->fade = 0;
        if (asFloat(self->fade) > 128.0f)
            self->fade = Float(128.0f).bits;
        CNPCharacter_PlaySeq(self);
    }

    // CFakePointLight::CFakePointLight(): a fake point light set up.
    DC_FUNCTION(0x156b60, "__ct__15CFakePointLightFv", void, CFakePointLight_construct, (Pointer<CFakePointLight> self))
    {
        self->colorA = Float(128.0f).bits;
        self->colorB = Float(128.0f).bits;
        self->colorG = Float(128.0f).bits;
        self->colorR = Float(128.0f).bits;
        self->nearDist = Float(10.0f).bits;
        self->farDist = Float(70.0f).bits;
        self->active = 0;
    }

    // CObject::CObject(float): an object set up (its vtable, position, rotation, scale).
    DC_FUNCTION(0x157010, "__ct__7CObjectFf", void, CObject_construct2, (Pointer<decomp::CObject> self, Float a1))
    {
        self->vtable = 0x2a15d0;
        CObject_Initialize(self, a1);
    }

    // void CCharacter::TexAnimeOn(int): its texture animation's slot started (CTextureAnime at + 0xDC). (The port's
    // probe hook (DC_PROBE_COPIES) wraps it and runs it as its original.)
    DC_FUNCTION(0x138080, "TexAnimeOn__10CCharacterFi", void, CCharacter_TexAnimeOn, (int self, int a1))
    {
        CTextureAnime_Enable(self + 220, a1);
    }

    // void CCharacter::TexAnimeOff(int): its texture animation's slot stopped. (The port's probe hook (DC_PROBE_COPIES)
    // wraps it and runs it as its original.)
    DC_FUNCTION(0x1380b0, "TexAnimeOff__10CCharacterFi", void, CCharacter_TexAnimeOff, (int self, int a1))
    {
        CTextureAnime_Disable(self + 220, a1);
    }

    // void CCharacter::ClearTexAnime(): every slot of its texture animation stopped. (The port's probe hook
    // (DC_PROBE_COPIES) wraps it and runs it as its original.)
    DC_FUNCTION(0x138020, "ClearTexAnime__10CCharacterFv", void, CCharacter_ClearTexAnime, (int self))
    {
        CTextureAnime_DisableAll(self + 220);
    }

    // zcross(float, float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x1373e0, "zcross__FfPfPfPf", void, zcross, (Float a0, Pointer<FVector> a1, Pointer<FVector> a2, Pointer<FVector> a3))
    {
        Float x = asFloat(a1->x);
        Float z = asFloat(a1->z);
        Float f = (a0 - z) / (asFloat(a2->z) - z);
        a3->x = (x + f * (asFloat(a2->x) - x)).bits;
        a3->y = (asFloat(a1->y) + f * (asFloat(a2->y) - asFloat(a1->y))).bits;
        a3->z = a0.bits;
        a3->w = Float(1.0f).bits;
    }

    // scissior(float (*)[4], float (*)[4], float (*)[4], float): it calls zcross, printf.
    DC_FUNCTION(0x137440, "scissior__FPA4_fPA4_fPA4_ff", int, scissior, (int a0, int a1, int a2, Float a3))
    {
        Frame<0x110> frame;
        int i = 0;
        int i2 = 0;
        int i3 = 0;
        int i4 = 0;
        int i5 = 0;
        int i6 = 0;
        int i7 = 0;
        int i8 = 0;
        for (int i9 = 0; turn(i9 < 3); i9++)
        {
            int n = i9 << 4;
            int n2 = (i9 << 2) + (frame + 0);
            int n3 = n2 + 240;
            *Pointer<uint32_t>(n3) = (asFloat(*Pointer<uint32_t>(n + a1 + 8)) - a3).bits;
            int n4 = n2 + 256;
            *Pointer<uint32_t>(n4) = (asFloat(*Pointer<uint32_t>(n + a2 + 8)) - a3).bits;
            if (asFloat(*Pointer<uint32_t>(n3)) <= 0.0f)
                i4++;
            else
                i2++;
            if (asFloat(*Pointer<uint32_t>(n4)) <= 0.0f)
                i5++;
            else
                i3++;
        }
        Float depthA = asFloat(Member(ScissiorFrame, depthA[1], frame + 0xf4));
        Float f = asFloat(Member(ScissiorFrame, depthA[0], frame + 0xf0)) * depthA;
        if (f < 0.0f)
            i6 = 1;
        Float depthA2 = asFloat(Member(ScissiorFrame, depthA[2], frame + 0xf8));
        Float f2 = depthA * depthA2;
        if (f2 < 0.0f)
            i6++;
        Float f3 = depthA2 * asFloat(Member(ScissiorFrame, depthA[0], frame + 0xf0));
        if (f3 < 0.0f)
            i6++;
        Float depthB = asFloat(Member(ScissiorFrame, depthB[1], frame + 0x104));
        Float f4 = asFloat(Member(ScissiorFrame, depthB[0], frame + 0x100)) * depthB;
        if (f4 < 0.0f)
            i8 = 1;
        Float depthB2 = asFloat(Member(ScissiorFrame, depthB[2], frame + 0x108));
        Float f5 = depthB * depthB2;
        if (f5 < 0.0f)
            i8++;
        Float f6 = depthB2 * asFloat(Member(ScissiorFrame, depthB[0], frame + 0x100));
        if (f6 < 0.0f)
            i8++;
        Float f7 = asFloat(Member(ScissiorFrame, depthA[0], frame + 0xf0)) * asFloat(Member(ScissiorFrame, depthB[0], frame + 0x100));
        if (f7 < 0.0f)
            i7 = 1;
        Float f8 = depthA * depthB;
        if (f8 < 0.0f)
            i7++;
        Float f9 = depthA2 * depthB2;
        if (f9 < 0.0f)
            i7++;
        int n5 = i7 + (i6 + i8);
        int n6;
        if (!n5)
        {
            for (int i10 = 0; turn(i10 < 5); i10++)
                *Pointer<Quad>(a0 + (i10 << 4)) = *Pointer<Quad>(a1);
            n6 = 0;
        }
        else
        {
            if (n5 == 4 && !i7)
            {
                if (f < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1, a1 + 16, a0);
                }
                if (f2 < 0.0f)
                {
                    int n7 = i;
                    i++;
                    zcross(a3, a1 + 16, a1 + 32, a0 + (n7 << 4));
                }
                if (f3 < 0.0f)
                {
                    int n8 = i;
                    i++;
                    zcross(a3, a1 + 32, a1, a0 + (n8 << 4));
                }
                if (asFloat(Member(ScissiorFrame, depthB[0], frame + 0x100)) * depthB2 < 0.0f)
                {
                    int n9 = i;
                    i++;
                    zcross(a3, a2, a2 + 32, a0 + (n9 << 4));
                }
                if (depthB2 * depthB < 0.0f)
                {
                    int n10 = i;
                    i++;
                    zcross(a3, a2 + 32, a2 + 16, a0 + (n10 << 4));
                }
                if (depthB * asFloat(Member(ScissiorFrame, depthB[0], frame + 0x100)) < 0.0f)
                {
                    int n11 = i;
                    i++;
                    zcross(a3, a2 + 16, a2, a0 + (n11 << 4));
                }
            }
            else if (uint32_t(n5 - 3) < 2)
            {
                if (f7 < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1, a2, a0);
                }
                if (f < 0.0f)
                {
                    int n12 = i;
                    i++;
                    zcross(a3, a1, a1 + 16, a0 + (n12 << 4));
                }
                if (f4 < 0.0f)
                {
                    int n13 = i;
                    i++;
                    zcross(a3, a2, a2 + 16, a0 + (n13 << 4));
                }
                if (f8 < 0.0f)
                {
                    int n14 = i;
                    i++;
                    zcross(a3, a1 + 16, a2 + 16, a0 + (n14 << 4));
                }
                if (f5 < 0.0f)
                {
                    int n15 = i;
                    i++;
                    zcross(a3, a2 + 16, a2 + 32, a0 + (n15 << 4));
                }
                if (f2 < 0.0f)
                {
                    int n16 = i;
                    i++;
                    zcross(a3, a1 + 16, a1 + 32, a0 + (n16 << 4));
                }
                if (f9 < 0.0f)
                {
                    int n17 = i;
                    i++;
                    zcross(a3, a1 + 32, a2 + 32, a0 + (n17 << 4));
                }
                if (f3 < 0.0f)
                {
                    int n18 = i;
                    i++;
                    zcross(a3, a1 + 32, a1, a0 + (n18 << 4));
                }
                if (f6 < 0.0f)
                {
                    int n19 = i;
                    i++;
                    zcross(a3, a2 + 32, a2, a0 + (n19 << 4));
                }
            }
            else if (n5 == 5)
            {
                int i11 = 0;
                int n20 = 0;
                if (f7 < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1, a2, a0);
                }
                else if (f8 < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1 + 16, a2 + 16, a0);
                    i11 = 1;
                }
                else if (f9 < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1 + 32, a2 + 32, a0);
                    i11 = 2;
                }
                for (int i12 = 0; turn(i12 < 3); i12++)
                {
                    int n21 = i11 + 1;
                    if (n21 >= 3)
                        n21 = 0;
                    if (!n20)
                    {
                        int n22 = i11 << 2;
                        *Pointer<uint32_t>(frame + 0xd0) = n21 << 2;
                        if (asFloat(*Pointer<uint32_t>(n22 + (frame + 0) + 240)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xd0) + (frame + 0) + 240)) < 0.0f)
                        {
                            int n23 = i;
                            i++;
                            zcross(a3, a1 + (i11 << 4), a1 + (n21 << 4), a0 + (n23 << 4));
                            n20 = 0;
                        }
                        if (asFloat(*Pointer<uint32_t>(n22 + (frame + 0) + 256)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xd0) + (frame + 0) + 256)) < 0.0f)
                        {
                            int n24 = i;
                            i++;
                            zcross(a3, a2 + (i11 << 4), a2 + (n21 << 4), a0 + (n24 << 4));
                            n20 = 1;
                        }
                    }
                    else
                    {
                        int n25 = i11 << 2;
                        *Pointer<uint32_t>(frame + 0xe0) = n21 << 2;
                        if (asFloat(*Pointer<uint32_t>(n25 + (frame + 0) + 256)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xe0) + (frame + 0) + 256)) < 0.0f)
                        {
                            int n26 = i;
                            i++;
                            zcross(a3, a2 + (i11 << 4), a2 + (n21 << 4), a0 + (n26 << 4));
                            n20 = 1;
                        }
                        if (asFloat(*Pointer<uint32_t>(n25 + (frame + 0) + 240)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xe0) + (frame + 0) + 240)) < 0.0f)
                        {
                            int n27 = i;
                            i++;
                            zcross(a3, a1 + (i11 << 4), a1 + (n21 << 4), a0 + (n27 << 4));
                            n20 = 0;
                        }
                    }
                    i11++;
                    if (i11 >= 3)
                        i11 = 0;
                }
            }
            else
                at_104698(0x298f18);
            if (!i)
            {
                for (int i13 = 0; turn(i13 < 5); i13++)
                    *Pointer<Quad>(a0 + (i13 << 4)) = *Pointer<Quad>(a1);
            }
            else
            {
                for (int i14 = i; turn(i14 < 5); i14++)
                    *Pointer<Quad>(a0 + (i14 << 4)) = *Pointer<Quad>(a0 + ((i14 - i) << 4));
            }
            n6 = i;
        }
        return n6;
    }

    // CVisualVu1::SetMDTDataAddress(unsigned int *): a leaf (no calls).
    DC_FUNCTION(0x137e80, "SetMDTDataAddress__10CVisualVu1FPUi", void, CVisualVu1_SetMDTDataAddress, (int self, int a1))
    {

    }

    // CVisualVu1::GetMDTDataAddress(): a leaf (no calls).
    DC_FUNCTION(0x137e90, "GetMDTDataAddress__10CVisualVu1Fv", int, CVisualVu1_GetMDTDataAddress, (int self))
    {
        return 0;
    }

    // CCharacter::SetPointLight(float *, float, float, float, float, float, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x137ee0, "SetPointLight__10CCharacterFPfffffff", int, CCharacter_SetPointLight, (int self, int a1, Float a2, Float a3, Float a4, Float a5, Float a6, Float a7))
    {
        int i, n, n2, n3, n4, n5;
        for (i = 0; turn(i < 2); i++)
        {
            n = ((i << 1) + i) << 4;
            n2 = n + self;
            n3 = n2 + 3368;
            if (!Member(CFakePointLight, active, uint32_t(n2 + 3368)))
                goto L1;
        }
        n4 = 0;
        goto L2;
    L1:
        Member(CFakePointLight, active, uint32_t(n3)) = 1;
        sceVu0CopyVector(n2 + 3328, a1);
        n5 = n + self;
        Member(CFakePointLight, positionW, uint32_t(n5 + 3372)) = *Pointer<uint32_t>(a1 + 12);
        Member(CFakePointLight, nearDist, uint32_t(n5 + 3360)) = a2.bits;
        Member(CFakePointLight, farDist, uint32_t(n5 + 3364)) = a3.bits;
        Member(CFakePointLight, colorR, uint32_t(n5 + 3344)) = a4.bits;
        Member(CFakePointLight, colorG, uint32_t(n5 + 3348)) = a5.bits;
        Member(CFakePointLight, colorB, uint32_t(n5 + 3352)) = a6.bits;
        Member(CFakePointLight, colorA, uint32_t(n5 + 3356)) = a7.bits;
        n4 = 1;
    L2:
        return n4;
    }

    // CCharacter::InitializeTexAnime(CTexAnimeData *, int): it calls CTextureAnime::Initialize.
    DC_FUNCTION(0x137ff0, "InitializeTexAnime__10CCharacterFP13CTexAnimeDatai", void, CCharacter_InitializeTexAnime, (int self, int a1, int a2))
    {
        CTextureAnime_Initialize(self + 220, a1, a2);
    }

    // CCharacter::SetFootSoundID(int): a leaf (no calls).
    DC_FUNCTION(0x138210, "SetFootSoundID__10CCharacterFi", void, CCharacter_SetFootSoundID, (Pointer<CCharacter> self, int a1))
    {
        self->footSoundId = a1;
    }

    // CCharacter::EventEnable(int): a leaf (no calls).
    DC_FUNCTION(0x138230, "EventEnable__10CCharacterFi", void, CCharacter_EventEnable, (Pointer<CCharacter> self, int a1))
    {
        self->eventsOn = a1;
    }

    // CCharacter::SetEvent(float, int, int, int): it calls fptosi.
    DC_FUNCTION(0x138240, "SetEvent__10CCharacterFfiii", void, CCharacter_SetEvent, (int self, Float a1, int a2, int a3, int a4))
    {
        int i = 0;
        int n;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Pointer<CCharacter> character(self + (((i << 2) + i) << 2));
            n = character.address + 3560;
            if (Float(int(character->events[0].frame)) < 0.0f)
                break;
            i++;
        }
        *Pointer<uint32_t>(n) = fptosi(a1);
        *Pointer<uint32_t>(n + 4) = a2;
        *Pointer<uint32_t>(n + 8) = a3;
        *Pointer<uint32_t>(n + 12) = a4;
    }

    // CCharacter::SetMotionCamera(CCamera *): a leaf (no calls).
    DC_FUNCTION(0x138370, "SetMotionCamera__10CCharacterFP7CCamera", void, CCharacter_SetMotionCamera, (Pointer<CCharacter> self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            Pointer<MotionSlot> motionTypes(self->motionTypes[i]);
            if (motionTypes)
                motionTypes->state.camera = a1;
            i++;
        }
    }

    // CCharacter::GetMotionInfo(int): it calls CCharacter::GetMotionParam.
    DC_FUNCTION(0x138470, "GetMotionInfo__10CCharacterFi", int, CCharacter_GetMotionInfo, (int self, int a1))
    {
        Frame<0x20> frame;
        Pointer<MotionSlot> motionParam(CCharacter_GetMotionParam(self, a1, frame + 0x1c, 0, 0, 0));
        if (!motionParam)
            return 0;
        int motionInfo = motionParam->motionInfo;
        if (!motionInfo)
            return 0;
        return motionInfo + (*Pointer<uint32_t>(frame + 0x1c) << 4);
    }

    // CCharacter::GetNowTime(): it calls CCharacter::GetMotionParam.
    DC_FUNCTION(0x1384e0, "GetNowTime__10CCharacterFv", Float, CCharacter_GetNowTime, (Pointer<CCharacter> self))
    {
        Frame<0x20> frame;
        Pointer<MotionSlot> motionParam(CCharacter_GetMotionParam(self, self->motionNo, frame + 0x1c, 0, 0, 0));
        if (motionParam)
            return asFloat(motionParam->state.time);
        return Float(0.0f);
    }

    // CCharacter::ClothFloor(int): a leaf (no calls).
    DC_FUNCTION(0x138f70, "ClothFloor__10CCharacterFi", void, CCharacter_ClothFloor, (Pointer<CCharacter> self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 4)
                return;
            loopTurned();
            Pointer<CCloth> clothSlots(Pointer<CCharacter>(self->cloths)->clothSlots[i - 798]);
            if (clothSlots)
                clothSlots->floorOn = a1;
            i++;
        }
    }

    // CCharacter::SetPosition(float *): it calls CCharacter::SetPosition.
    DC_FUNCTION(0x1390e0, "SetPosition__10CCharacterFPf", void, CCharacter_SetPosition, (int self, Pointer<FVector> a1))
    {
        CCharacter_SetPosition3(self, asFloat(a1->x), asFloat(a1->y), asFloat(a1->z));
    }

    // CCharacter::SetRotation(float *): it calls CCharacter::SetRotation.
    DC_FUNCTION(0x1391e0, "SetRotation__10CCharacterFPf", void, CCharacter_SetRotation, (int self, Pointer<FVector> a1))
    {
        CCharacter_SetRotation3(self, asFloat(a1->x), asFloat(a1->y), asFloat(a1->z));
    }

    // CCharacter::SetScale(float *): it calls CCharacter::SetScale.
    DC_FUNCTION(0x1392e0, "SetScale__10CCharacterFPf", void, CCharacter_SetScale, (int self, Pointer<FVector> a1))
    {
        CCharacter_SetScale2(self, asFloat(a1->x), asFloat(a1->y), asFloat(a1->z));
    }

    // CCharacter::DrawShadow(): it calls CFrame::SetScale, CFrame::SetRotation, CFrame::SetPosition, MGDrawShadowFast.
    DC_FUNCTION(0x139700, "DrawShadow__10CCharacterFv", void, CCharacter_DrawShadow, (Pointer<CCharacter> self))
    {
        Frame<0x50> frame;
        if (!self->partFrame)
            return;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x250f40);
        Float scaleX = asFloat(self->scaleX);
        Float scaleY = asFloat(self->scaleY);
        Float scaleZ = asFloat(self->scaleZ);
        CFrame_SetScale2(self->partFrame, scaleX, scaleY, scaleZ);
        callAt<void>(Pointer<CCharacterVtbl>(self->vtable)->getRotationPtr, int(self.address), int(frame + 0x30), Float(scaleX), Float(scaleY), Float(scaleZ));
        int n = frame + 0x34;
        Float x = asFloat(Pointer<FVector>(frame + 0x30)->x);
        Float y = asFloat(Member(FVector, y, uint32_t(n)));
        Float z = asFloat(Member(FVector, z, frame + 0x38));
        CFrame_SetRotation(self->partFrame, x, y, z);
        callAt<void>(Pointer<CCharacterVtbl>(self->vtable)->getPositionPtr, int(self.address), int(frame + 0x30), Float(x), Float(y), Float(z));
        CFrame_SetPosition(self->partFrame, frame + 0x30);
        Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(0x2a1888))).bits;
        MGDrawShadowFast(self->partFrame, frame + 0x30, frame + 0x40);
    }

    // CCharacter::DeleteExtendTexture(int): it calls CTextureAnime::LoadCFGFile, CTextureManager::DeleteTextureBlock,
    // CTextureManager::LoadTextureBlockEX.
    DC_FUNCTION(0x1398d0, "DeleteExtendTexture__10CCharacterFi", void, CCharacter_DeleteExtendTexture, (Pointer<CCharacter> self, int a1))
    {
        Frame<0x50> frame;
        int infoCopy = self->infoCopy;
        if (infoCopy)
            CTextureAnime_LoadCFGFile(self.address + 220, infoCopy, self->infoSize);
        if (!self->texName1 && !self->texName2 && !self->texName3)
            return;
        Member(TextureFileEntry, slot, frame + 0x34) = a1;
        Member(TextureFileEntry, value, frame + 0x38) = 0;
        Pointer<TextureFileEntry>(frame + 0x30)->name = self->texName0;
        Member(TextureFileEntry, slot, frame + 0x40) = 0;
        Member(TextureFileEntry, value, frame + 0x44) = 0;
        Pointer<TextureFileEntry>(frame + 0x3c)->name = 0;
        CTextureManager_DeleteTextureBlock(0x1c75870, a1);
        CTextureManager_LoadTextureBlockEX(0x1c75870, a1, frame + 0x30);
    }

    // CCharacter::DeleteExtendMotion(): a leaf (no calls).
    DC_FUNCTION(0x139990, "DeleteExtendMotion__10CCharacterFv", void, CCharacter_DeleteExtendMotion, (int self))
    {
        int i = 1;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            Pointer<CCharacter> character((i << 2) + self);
            character->motionTypes[0] = 0;
            character->shadowMotionTypes[0] = 0;
            character->motionKeyStart[0] = -1;
            character->motionKeyEnd[0] = -1;
            i++;
        }
    }

    // CategoryAttr::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x143440, "Initialize__12CategoryAttrFv", void, CategoryAttr_Initialize, (Pointer<CategoryAttr> self))
    {
        self->lodDistance0 = Float(-1.0f).bits;
        self->lodFirst = 0;
        self->lodLast = 3;
    }

    // CBombEffect::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x143490, "Initialize__11CBombEffectFv", void, CBombEffect_Initialize, (Pointer<CBombEffect> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            self->active[i] = 0;
            i++;
        }
    }

    // CMajinBeem::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x1434f0, "Initialize__10CMajinBeemFv", void, CMajinBeem_Initialize, (Pointer<CMajinBeem> self))
    {
        self->active = 0;
        self->glowAlpha = 0;
    }

    // CActionSeq::SetPos(float *): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x154fc0, "SetPos__10CActionSeqFPf", int, CActionSeq_SetPos, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 1;
        sceVu0CopyVector(nextMoveSeq.address + 16, a1);
        sceVu0CopyVector(self + 48, a1);
        nextMoveSeq->frames = 0;
        return 1;
    }

    // CActionSeq::RotRefSeq(float *, float): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x155040, "RotRefSeq__10CActionSeqFPff", int, CActionSeq_RotRefSeq, (int self, int a1, Float a2))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 4;
        sceVu0CopyVector(nextMoveSeq.address + 16, a1);
        nextMoveSeq->params[3] = a2.bits;
        nextMoveSeq->frames = 0;
        return 4;
    }

    // CActionSeq::RotAngleSeq(float, float): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1550b0, "RotAngleSeq__10CActionSeqFff", int, CActionSeq_RotAngleSeq, (int self, Float a1, Float a2))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 6;
        nextMoveSeq->params[0] = 0;
        nextMoveSeq->params[1] = a1.bits;
        nextMoveSeq->params[2] = 0;
        nextMoveSeq->params[3] = a2.bits;
        nextMoveSeq->frames = 0;
        return nextMoveSeq.address;
    }

    // CActionSeq::RotMoveSeq(float): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155110, "RotMoveSeq__10CActionSeqFf", int, CActionSeq_RotMoveSeq, (int self, Float a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 5;
        nextMoveSeq->params[3] = a1.bits;
        nextMoveSeq->frames = 0;
        return nextMoveSeq.address;
    }

    // CActionSeq::ClearRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155160, "ClearRotSeq__10CActionSeqFv", int, CActionSeq_ClearRotSeq, (int self))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 7;
        nextMoveSeq->frames = 0;
        return nextMoveSeq.address;
    }

    // CActionSeq::WaitRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1551a0, "WaitRotSeq__10CActionSeqFv", int, CActionSeq_WaitRotSeq, (int self))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 8;
        nextMoveSeq->frames = 0;
        return nextMoveSeq.address;
    }

    // CActionSeq::SetRot(float *): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x1551e0, "SetRot__10CActionSeqFPf", int, CActionSeq_SetRot, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 10;
        sceVu0CopyVector(nextMoveSeq.address + 16, a1);
        nextMoveSeq->frames = 0;
        return 10;
    }

    // CActionSeq::SetDelayRot(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155240, "SetDelayRot__10CActionSeqFi", int, CActionSeq_SetDelayRot, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 11;
        nextMoveSeq->frames = a1;
        return nextMoveSeq.address;
    }

    // CActionSeq::MotionTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155280, "MotionTrg__10CActionSeqFi", int, CActionSeq_MotionTrg, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 14;
        nextMoveSeq->frames = a1;
        return nextMoveSeq.address;
    }

    // CActionSeq::AnimeTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1552c0, "AnimeTrg__10CActionSeqFi", int, CActionSeq_AnimeTrg, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return nextMoveSeq.address;
        nextMoveSeq->kind = 18;
        nextMoveSeq->frames = a1;
        return nextMoveSeq.address;
    }

    // CActionSeq::MotionSeq(int, int, float, int): it calls CActionSeq::NextMotionSeq.
    DC_FUNCTION(0x155300, "MotionSeq__10CActionSeqFiifi", int, CActionSeq_MotionSeq, (int self, int a1, int a2, Float a3, int a4))
    {
        Pointer<ActSeq> nextMotionSeq(CActionSeq_NextMotionSeq(self));
        if (!nextMotionSeq)
            return nextMotionSeq.address;
        nextMotionSeq->kind = 12;
        nextMotionSeq->frames = 0;
        nextMotionSeq->params[0] = a1;
        nextMotionSeq->params[1] = a2;
        nextMotionSeq->params[2] = a3.bits;
        nextMotionSeq->params[3] = a4 & 4;
        return nextMotionSeq.address;
    }

    // CActionSeq::AnimeSeq(int, int, int, int): it calls CActionSeq::NextAnimeSeq.
    DC_FUNCTION(0x155380, "AnimeSeq__10CActionSeqFiiii", int, CActionSeq_AnimeSeq, (int self, int a1, int a2, int a3, int a4))
    {
        Pointer<ActSeq> nextAnimeSeq(CActionSeq_NextAnimeSeq(self));
        if (!nextAnimeSeq)
            return nextAnimeSeq.address;
        nextAnimeSeq->kind = 15;
        nextAnimeSeq->frames = a3;
        nextAnimeSeq->params[0] = a1;
        nextAnimeSeq->params[1] = a2;
        nextAnimeSeq->params[2] = 0;
        if (a3 <= 0)
            return nextAnimeSeq.address;
        nextAnimeSeq->params[2] = a4;
        return nextAnimeSeq.address;
    }

    // CActionSeq::CheckEnd(): a leaf (no calls).
    DC_FUNCTION(0x155400, "CheckEnd__10CActionSeqFv", int, CActionSeq_CheckEnd, (Pointer<CActionSeq> self))
    {
        int n = 0;
        Pointer<ActSeq> motionHead(self->motionHead);
        if (!motionHead)
            n = 1;
        else if (motionHead->params[1] != 7)
            n = 1;
        int n2 = self->moveHead < 1;
        if (n2)
            n2 = n;
        if (n2)
            return self->animeHead < 1 & 255;
        return n2 & 255;
    }

    // DeleteSeq(ACT_SEQ *): a leaf (no calls).
    DC_FUNCTION(0x155470, "DeleteSeq__FP7ACT_SEQ", int, DeleteSeq, (Pointer<ActSeq> a0))
    {
        if (!a0)
            return 0;
        int next = a0->next;
        a0->kind = 0;
        a0->next = 0;
        return next;
    }

    // CNPCharacter::PlaySeq(): it calls CNPCharacter::CheckSeq, CNPCharacter::GetNowSeq, sceVu0SubVector,
    // sceVu0Normalize, sceVu0ScaleVector, sceVu0CopyVector, DistVector, CNPCharacter::NextSeq and others.
    DC_FUNCTION(0x156140, "PlaySeq__12CNPCharacterFv", int, CNPCharacter_PlaySeq, (Pointer<CNPCharacter> self))
    {
        Frame<0x70> frame;
        int seq = CNPCharacter_CheckSeq(self);
        if (!seq)
            return seq;
        if (!self->seqOn)
            return seq;
        Pointer<NpcSeq> nowSeq(CNPCharacter_GetNowSeq(self));
        int nextSeq = callAt<int>(Pointer<CCharacterVtbl>(self->vtable)->getPositionPtr, int(self.address), int(frame + 0x30));
        int kind = nowSeq->kind;
        if (kind == 2)
        {
            nowSeq->waitFrames--;
            if (int(nowSeq->waitFrames) < 0)
                nextSeq = CNPCharacter_NextSeq(self);
            self->motionNo = 0;
            self->motionFlags = 0;
            self->motionOverride = 0xbf800000;
            return nextSeq;
        }
        if (kind != 1)
            return nextSeq;
        sceVu0SubVector(frame + 0x40, nowSeq.address + 16, frame + 0x30);
        Member(FVector, y, frame + 0x44) = 0;
        int n = frame + 0x40;
        sceVu0Normalize(n, n);
        int n2 = frame + 0x40;
        sceVu0ScaleVector(n2, n2, asFloat(nowSeq->speed));
        sceVu0CopyVector(frame + 0x60, frame + 0x30);
        Member(FVector, y, frame + 0x64) = nowSeq->target.y;
        Float distVector2 = DistVector2(nowSeq.address + 16, frame + 0x60);
        if (distVector2 <= asFloat(nowSeq->speed))
        {
            sceVu0CopyVector(frame + 0x50, nowSeq.address + 16);
            CNPCharacter_NextSeq(self);
            self->motionNo = 0;
            self->motionFlags = 0;
            self->motionOverride = 0xbf800000;
        }
        else
            sceVu0AddVector(frame + 0x50, frame + 0x30, frame + 0x40);
        Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(Member(FVector, z, frame + 0x48)));
        Float angleInterpolate = AngleInterpolate(asFloat(self->rotY), atan2f2, asFloat(*Pointer<uint32_t>(0x2a1870)), 0);
        callAt<void>(Pointer<CCharacterVtbl>(self->vtable)->setRotationXyz, int(self.address), Float(0.0f), Float(angleInterpolate), Float(0.0f));
        int n3 = callAt<int>(Pointer<CCharacterVtbl>(self->vtable)->setPositionPtr, int(self.address), int(frame + 0x50));
        self->motionNo = 1;
        self->motionFlags = 0;
        self->motionOverride = 0xbf800000;
        return n3;
    }

    // CNPCharacter::SetSeq(float *, float): it calls CNPCharacter::GetNextSeq, sceVu0CopyVector.
    DC_FUNCTION(0x1563a0, "SetSeq__12CNPCharacterFPff", int, CNPCharacter_SetSeq, (int self, int a1, Float a2))
    {
        Pointer<NpcSeq> nextSeq(CNPCharacter_GetNextSeq(self));
        nextSeq->kind = 1;
        sceVu0CopyVector(nextSeq.address + 16, a1);
        nextSeq->speed = a2.bits;
        nextSeq->speed2 = a2.bits;
        nextSeq->speed3 = a2.bits;
        return 1;
    }

    // CNPCharacter::DrawShadow(): it calls CCharacter::DrawShadow.
    DC_FUNCTION(0x156620, "DrawShadow__12CNPCharacterFv", void, CNPCharacter_DrawShadow, (Pointer<CNPCharacter> self))
    {
        if (!self->on)
            return;
        if (!self->rootFrame)
            return;
        if (!self->shown)
            return;
        CCharacter_DrawShadow(self);
    }

    // CNPCharacter::PickUpPoly(float *, CCPoly *): it calls CCharacter::PickUpPoly.
    DC_FUNCTION(0x1566d0, "PickUpPoly__12CNPCharacterFPfP6CCPoly", int, CNPCharacter_PickUpPoly, (Pointer<CNPCharacter> self, int a1, int a2))
    {
        if (self->on)
            return CCharacter_PickUpPoly(self, a1, a2);
        return 0;
    }

    // CCharacter::PickUpPoly(float *, CCPoly *): it calls sceVu0SubVector, DistVector, sceVu0Normalize,
    // sceVu0CopyVector, sceVu0ScaleVector, sceVu0AddVector.
    DC_FUNCTION(0x156710, "PickUpPoly__10CCharacterFPfP6CCPoly", int, CCharacter_PickUpPoly, (Pointer<CCharacter> self, int a1, int a2))
    {
        Frame<0xc0> frame;
        callAt<void>(Pointer<CCharacterVtbl>(self->vtable)->getPositionPtr, int(self.address), int(frame + 0x50), a2);
        Float bodyRadius = asFloat(self->bodyRadius);
        if (bodyRadius < 2.0f)
            bodyRadius = 2.0f;
        sceVu0SubVector(frame + 0x60, a1, frame + 0x50);
        Member(FVector, y, frame + 0x64) = 0;
        Float distVector = DistVector(frame + 0x60);
        if (distVector > 4.0f * bodyRadius || distVector < bodyRadius)
            return 0;
        Float shopTalkScale = asFloat(self->shopTalkScale);
        Float y = asFloat(Member(FVector, y, frame + 0x54));
        Float f = asFloat(*Pointer<uint32_t>(a1 + 4));
        if (y + shopTalkScale < f)
            return 0;
        if (y - shopTalkScale > f)
            return 0;
        int n = frame + 0x60;
        sceVu0Normalize(n, n);
        Pointer<FVector>(frame + 0x80)->x = (20.0f * -asFloat(Member(FVector, z, frame + 0x68))).bits;
        Member(FVector, y, frame + 0x84) = Float(30.0f).bits;
        int n2 = frame + 0x88;
        Member(FVector, z, uint32_t(n2)) = (20.0f * asFloat(Pointer<FVector>(frame + 0x60)->x)).bits;
        Member(FVector, w, frame + 0x8c) = Float(1.0f).bits;
        sceVu0CopyVector(frame + 0x90, frame + 0x80);
        Pointer<FVector>(frame + 0x90)->x = Pointer<FVector>(frame + 0x80)->x ^ 0x80000000;
        Member(FVector, z, frame + 0x98) = Member(FVector, z, uint32_t(n2)) ^ 0x80000000;
        sceVu0CopyVector(frame + 0xa0, frame + 0x80);
        Member(FVector, y, frame + 0xa4) = Float(-30.0f).bits;
        sceVu0CopyVector(frame + 0xb0, frame + 0x90);
        Member(FVector, y, frame + 0xb4) = Float(-30.0f).bits;
        sceVu0ScaleVector(frame + 0x70, frame + 0x60, bodyRadius);
        int n3 = frame + 0x70;
        sceVu0AddVector(n3, n3, frame + 0x50);
        int n4 = frame + 0x80;
        sceVu0AddVector(n4, n4, frame + 0x70);
        int n5 = frame + 0x90;
        sceVu0AddVector(n5, n5, frame + 0x70);
        int n6 = frame + 0xa0;
        sceVu0AddVector(n6, n6, frame + 0x70);
        int n7 = frame + 0xb0;
        sceVu0AddVector(n7, n7, frame + 0x70);
        sceVu0CopyVector(a2, frame + 0x80);
        sceVu0CopyVector(a2 + 16, frame + 0x90);
        sceVu0CopyVector(a2 + 32, frame + 0xa0);
        sceVu0CopyVector(a2 + 48, frame + 0x60);
        sceVu0CopyVector(a2 + 80, frame + 0xa0);
        sceVu0CopyVector(a2 + 96, frame + 0x90);
        sceVu0CopyVector(a2 + 112, frame + 0xb0);
        sceVu0CopyVector(a2 + 128, frame + 0x60);
        return 2;
    }

    // CCharacter::SetPosition(CVector3<f>): it calls CCharacter::SetPosition.
    DC_FUNCTION(0x139110, "SetPosition__10CCharacterF11CVector3<f>", int, CCharacter_SetPosition2, (int self, int a1))
    {
        Frame<0x20> frame;
        Quad quad = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0x10) = quad;
        CCharacter_SetPosition3(self, asFloat(Pointer<FVector>(frame + 0x10)->x), asFloat(Member(FVector, y, frame + 0x14)), asFloat(Member(FVector, z, frame + 0x18)));
        return quad.low;
    }

    // CCharacter::SetRotation(CVector3<f>): it calls CCharacter::SetRotation.
    DC_FUNCTION(0x139210, "SetRotation__10CCharacterF11CVector3<f>", int, CCharacter_SetRotation2, (int self, int a1))
    {
        Frame<0x20> frame;
        Quad quad = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0x10) = quad;
        CCharacter_SetRotation3(self, asFloat(Pointer<FVector>(frame + 0x10)->x), asFloat(Member(FVector, y, frame + 0x14)), asFloat(Member(FVector, z, frame + 0x18)));
        return quad.low;
    }

    // CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *): a leaf (no calls).
    DC_FUNCTION(0x1397f0, "LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>", int, CCharacter_LoadPackData, (Pointer<CCharacter> self, int a1, int a2, int a3, int a4))
    {
        return callAt<int>(Pointer<CCharacterVtbl>(self->vtable)->loadPackDataAlloc3, int(self.address), a1, a2, a3, a3, a4);
    }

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
    DC_FUNCTION(0x1554a0, "Play__10CActionSeqFv", void, CActionSeq_Play, (Pointer<CActionSeq> self))
    {
        Frame<0xa0> frame;
        Pointer<ActSeq> moveHead, rotQueue, motionHead, motionHead2, animeHead;
        int kind, n, n2, n3, chara, params, n4, params2, params3, n5;
        int frames, n6;
        Float angleInterpolate, x, atan2f2, angleInterpolate2, nowTime, f, f2, f3, f4, y;
        Pointer<CCharacter> chara2, chara3, chara4, chara5, chara6;
        Pointer<MotionInfo> motionInfo;
        Pointer<MotionSlot> motionParam;
        if (!self->moveHead && !self->motionHead && !self->animeHead)
            return;
        for (;;)
        {
            moveHead = Pointer<ActSeq>(self->moveHead);
            if (!moveHead)
                goto L1;
            loopTurned();
            kind = moveHead->kind;
            if (kind == 2)
                goto L2;
            if (kind == 8)
                break;
            if (kind != 7)
            {
                if (kind != 5)
                {
                    if (kind != 11)
                    {
                        if (kind != 6)
                        {
                            if (kind != 4)
                            {
                                if (kind != 10)
                                {
                                    if (kind != 1)
                                    {
                                        if (kind != 18)
                                        {
                                            if (kind != 14)
                                                goto L1;
                                            if (self->motionTrigger)
                                            {
                                                self->motionHead = DeleteSeq(self->motionHead);
                                                if (!self->motionHead)
                                                    self->motionTail = 0;
                                            }
                                            if (self->motionHead)
                                            {
                                                self->motionTrigger = 1;
                                                self->motionTriggerWait = moveHead->frames;
                                            }
                                            self->moveHead = DeleteSeq(moveHead);
                                        }
                                        else
                                        {
                                            self->animeTrigger = 1;
                                            self->animeTriggerWait = moveHead->frames;
                                            self->moveHead = DeleteSeq(moveHead);
                                        }
                                    }
                                    else
                                    {
                                        sceVu0CopyVector(self.address + 16, moveHead.address + 16);
                                        sceVu0CopyVector(self.address + 32, moveHead.address + 16);
                                        self->moveHead = DeleteSeq(moveHead);
                                        self->moveFrame = 0;
                                    }
                                }
                                else
                                {
                                    sceVu0CopyVector(self.address + 144, moveHead.address + 16);
                                    sceVu0CopyVector(self.address + 144, moveHead.address + 16);
                                    self->moveHead = DeleteSeq(moveHead);
                                    self->moveFrame = 0;
                                }
                            }
                            else
                            {
                                self->rotMode = 1;
                                self->rotDone = 0;
                                sceVu0CopyVector(self.address + 112, moveHead.address + 16);
                                self->moveHead = DeleteSeq(moveHead);
                            }
                        }
                        else
                        {
                            self->rotMode = 3;
                            self->rotDone = 0;
                            sceVu0CopyVector(self.address + 112, moveHead.address + 16);
                            self->moveHead = DeleteSeq(moveHead);
                        }
                    }
                    else
                    {
                        self->rotDelay = moveHead->frames;
                        self->moveHead = DeleteSeq(moveHead);
                    }
                }
                else
                {
                    self->rotMode = 2;
                    self->rotDone = 0;
                    sceVu0CopyVector(self.address + 112, moveHead.address + 16);
                    self->moveHead = DeleteSeq(moveHead);
                }
            }
            else
            {
                self->rotMode = 0;
                self->rotDone = 0;
                self->moveHead = DeleteSeq(moveHead);
            }
        }
        if (!self->rotDone)
            goto L1;
        self->rotMode = 0;
        self->rotDone = 0;
        self->moveHead = DeleteSeq(moveHead);
        goto L1;
    L2:
        self->moveFrame++;
        if (int(self->moveFrame) >= int(moveHead->frames))
        {
            sceVu0CopyVector(self.address + 16, moveHead.address + 16);
            sceVu0CopyVector(self.address + 32, moveHead.address + 16);
            self->moveHead = DeleteSeq(moveHead);
            self->moveFrame = 0;
        }
        else
        {
            sceVu0SubVector(frame + 0x50, moveHead.address + 16, self.address + 32);
            n = frame + 0x50;
            sceVu0ScaleVector(n, n, Float(int(self->moveFrame)) / Float(int(moveHead->frames)));
            sceVu0AddVector(self.address + 16, self.address + 32, frame + 0x50);
        }
    L1:
        if (!self->moveHead)
            self->moveTail = 0;
        for (;;)
        {
            rotQueue = Pointer<ActSeq>(self->rotQueue);
            if (!rotQueue)
                goto L3;
            loopTurned();
            if (rotQueue->kind != 10)
                break;
            sceVu0CopyVector(self.address + 144, rotQueue.address + 16);
            sceVu0CopyVector(self.address + 160, rotQueue.address + 16);
            self->rotQueue = DeleteSeq(rotQueue);
            self->rotFrame = 0;
        }
        self->rotFrame++;
        if (int(self->rotFrame) >= int(rotQueue->frames))
        {
            sceVu0CopyVector(self.address + 144, rotQueue.address + 16);
            sceVu0CopyVector(self.address + 160, rotQueue.address + 16);
            self->rotQueue = DeleteSeq(rotQueue);
            self->rotFrame = 0;
        }
        else
        {
            sceVu0SubVector(frame + 0x60, rotQueue.address + 16, self.address + 160);
            n2 = frame + 0x60;
            sceVu0ScaleVector(n2, n2, Float(int(self->rotFrame)) / Float(int(rotQueue->frames)));
            sceVu0AddVector(self.address + 144, self.address + 160, frame + 0x60);
        }
    L3:
        if (self->rotMode && !self->rotDelay)
        {
            n3 = frame + 0x70;
            *Pointer<Quad>(n3) = *Pointer<Quad>(0x2540b0);
            if (self->rotMode == 1)
                sceVu0SubVector(n3, self.address + 112, self.address + 16);
            if (self->rotMode == 4)
                sceVu0CopyVector(frame + 0x70, self.address + 112);
            if (self->rotMode == 2)
                sceVu0SubVector(frame + 0x70, self.address + 16, self.address + 32);
            if (self->rotMode == 3)
            {
                angleInterpolate = AngleInterpolate(asFloat(self->rotY), asFloat(self->rotTargetY), asFloat(self->rotSpeed), 0);
                self->rotY = angleInterpolate.bits;
                if (!AngleCmp(angleInterpolate, asFloat(self->rotTargetY), asFloat(*Pointer<uint32_t>(0x2a1894))))
                    self->rotDone = 1;
            }
            else
            {
                x = asFloat(Pointer<FVector>(frame + 0x70)->x);
                if (0.0f == x && 0.0f == asFloat(Member(FVector, z, frame + 0x78)))
                    self->rotDone = 1;
                else
                {
                    atan2f2 = atan2f(x, asFloat(Member(FVector, z, frame + 0x78)));
                    angleInterpolate2 = AngleInterpolate(asFloat(self->rotY), atan2f2, asFloat(self->rotSpeed), 0);
                    self->rotY = angleInterpolate2.bits;
                    if (!AngleCmp(angleInterpolate2, atan2f2, asFloat(*Pointer<uint32_t>(0x2a1894))))
                        self->rotDone = 1;
                }
            }
        }
        self->rotDelay--;
        if (int(self->rotDelay) < 0)
            self->rotDelay = 0;
        chara = self->chara;
        if (chara)
        {
            nowTime = CCharacter_GetNowTime(chara);
            motionHead = Pointer<ActSeq>(self->motionHead);
            if (motionHead)
            {
                params = motionHead->params[0];
                chara2 = Pointer<CCharacter>(self->chara);
                if (params == chara2->motionNo)
                {
                    motionInfo = Pointer<MotionInfo>(CCharacter_GetMotionInfo(chara2, params));
                    if (motionInfo && Pointer<ActSeq>(self->motionHead)->params[1] == 7)
                    {
                        f = Float(int(motionInfo->endFrame));
                        if (f > nowTime && Float(int(motionInfo->startFrame)) < nowTime && f - asFloat(motionInfo->step) - asFloat(*Pointer<uint32_t>(0x2a1a50)) <= nowTime)
                        {
                            chara3 = Pointer<CCharacter>(self->chara);
                            motionParam = Pointer<MotionSlot>(CCharacter_GetMotionParam(chara3, chara3->motionNo, frame + 0x9c, 0, 0, 0));
                            if (motionParam)
                                motionParam->state.time = Float(fptosi(asFloat(*Pointer<uint32_t>(0x2a1b0c)) + asFloat(motionParam->state.time))).bits;
                            self->motionHead = DeleteSeq(self->motionHead);
                            if (!self->motionHead)
                                self->motionTail = 0;
                        }
                    }
                }
            }
        }
        if (self->motionTrigger && int(self->motionTriggerWait) <= 0)
        {
            motionHead2 = Pointer<ActSeq>(self->motionHead);
            if (motionHead2)
            {
                chara4 = Pointer<CCharacter>(self->chara);
                if (chara4)
                {
                    n4 = 0;
                    params2 = motionHead2->params[1];
                    if (params2 == 7 || params2 == 6)
                        n4 = 2;
                    params3 = motionHead2->params[0];
                    if (chara4->motionNo != params3)
                        n4 = n4 | motionHead2->params[3];
                    chara4->motionNo = params3;
                    chara4->motionFlags = n4;
                    chara4->motionOverride = Float(-1.0f).bits;
                    Pointer<CCharacter>(self->chara)->motionOverride = motionHead2->params[2];
                }
            }
        }
        if (self->animeTrigger && int(self->animeTriggerWait) <= 0 && self->chara)
        {
            n5 = 0;
            for (;;)
            {
                animeHead = Pointer<ActSeq>(self->animeHead);
                if (!animeHead)
                    break;
                loopTurned();
                if (animeHead->kind != 15)
                    self->animeHead = DeleteSeq(animeHead);
                else
                {
                    frames = animeHead->frames;
                    if (!frames)
                    {
                        if (animeHead->params[0] == 0xffffffff && !animeHead->params[1])
                            CCharacter_ClearTexAnime(self->chara);
                        if (animeHead->params[1])
                            CCharacter_TexAnimeOn(self->chara, animeHead->params[0]);
                        else
                            CCharacter_TexAnimeOff(self->chara, animeHead->params[0]);
                        self->animeHead = DeleteSeq(animeHead);
                        self->animeFrame = 0;
                        continue;
                    }
                    if (int(self->animeFrame) >= frames)
                    {
                        if (animeHead->params[2])
                            CCharacter_TexAnimeOff(self->chara, animeHead->params[0]);
                        self->animeHead = DeleteSeq(animeHead);
                        self->animeFrame = 0;
                        continue;
                    }
                    if (animeHead->params[0] == 0xffffffff && !animeHead->params[1])
                        CCharacter_ClearTexAnime(self->chara);
                    if (animeHead->params[1])
                        CCharacter_TexAnimeOn(self->chara, animeHead->params[0]);
                    else
                        CCharacter_TexAnimeOff(self->chara, animeHead->params[0]);
                    n5 = 1;
                }
                if (n5)
                    break;
            }
            self->animeFrame++;
            if (!self->animeHead)
            {
                self->animeTail = 0;
                self->animeTrigger = 0;
            }
        }
        self->motionTriggerWait--;
        if (int(self->motionTriggerWait) < 0)
            self->motionTriggerWait = 0;
        self->animeTriggerWait--;
        if (int(self->animeTriggerWait) < 0)
            self->animeTriggerWait = 0;
        chara5 = Pointer<CCharacter>(self->chara);
        if (!chara5)
            return;
        callAt<void>(Pointer<CCharacterVtbl>(chara5->vtable)->setPositionPtr, int(chara5.address), int(self.address + 16));
        Pointer<FVector>(frame + 0x80)->x = self->rotX;
        n6 = frame + 0x84;
        Member(FVector, y, uint32_t(n6)) = self->rotY;
        Member(FVector, z, frame + 0x88) = self->rotZ;
        Member(FVector, w, frame + 0x8c) = 0;
        f2 = asFloat(Member(FVector, y, uint32_t(n6))) / asFloat(*Pointer<uint32_t>(0x2a1b10));
        fptosi(f2);
        f3 = Float(fptosi(f2));
        f4 = asFloat(Member(FVector, y, uint32_t(n6))) - asFloat(*Pointer<uint32_t>(0x2a18a0)) * (2.0f * f3);
        Member(FVector, y, uint32_t(n6)) = f4.bits;
        if (f4 > asFloat(*Pointer<uint32_t>(0x2a18a0)))
            Member(FVector, y, uint32_t(n6)) = (asFloat(Member(FVector, y, uint32_t(n6))) - asFloat(*Pointer<uint32_t>(0x2a1b10))).bits;
        y = asFloat(Member(FVector, y, uint32_t(n6)));
        if (y < asFloat(*Pointer<uint32_t>(0x2a1b14)))
            Member(FVector, y, uint32_t(n6)) = (y + asFloat(*Pointer<uint32_t>(0x2a1b18))).bits;
        chara6 = Pointer<CCharacter>(self->chara);
        callAt<void>(Pointer<CCharacterVtbl>(chara6->vtable)->setRotationPtr, int(chara6.address), int(frame + 0x80), Float(f2));
    }

    // CVisualPolyVu1::__as(const CVisualPolyVu1 &): it calls CVisualVu1::__as.
    DC_FUNCTION(0x143360, "__as__14CVisualPolyVu1FRC14CVisualPolyVu1", int, CVisualPolyVu1_assign, (int self, int a1))
    {
        CVisualVu1_assign(self, a1);
        return self;
    }

    // CVisualVu1::__as(const CVisualVu1 &): it calls CVisual::__as.
    DC_FUNCTION(0x143390, "__as__10CVisualVu1FRC10CVisualVu1", int, CVisualVu1_assign, (Pointer<CVisualVu1> self, Pointer<CVisualVu1> a1))
    {
        CVisual_assign(self, a1);
        self->word10 = a1->word10;
        self->word14 = a1->word14;
        self->vuData = a1->vuData;
        self->vuDataSize = a1->vuDataSize;
        return self.address;
    }

    // CVisual::__as(const CVisual &): a leaf (no calls).
    DC_FUNCTION(0x1433f0, "__as__7CVisualFRC7CVisual", int, CVisual_assign, (Pointer<CVisual> self, Pointer<CVisual> a1))
    {
        self->word00 = a1->word00;
        self->word04 = a1->word04;
        return self.address;
    }

    // CategoryAttr::CategoryAttr(): it calls CategoryAttr::Initialize.
    DC_FUNCTION(0x143410, "__ct__12CategoryAttrFv", int, CategoryAttr_construct, (int self))
    {
        CategoryAttr_Initialize(self);
        return self;
    }

    // CBombEffect::CBombEffect(): it calls CBombEffect::Initialize.
    DC_FUNCTION(0x143460, "__ct__11CBombEffectFv", int, CBombEffect_construct, (int self))
    {
        CBombEffect_Initialize(self);
        return self;
    }

    // CMajinBeem::CMajinBeem(): it calls CMajinBeem::Initialize.
    DC_FUNCTION(0x1434c0, "__ct__10CMajinBeemFv", int, CMajinBeem_construct, (int self))
    {
        CMajinBeem_Initialize(self);
        return self;
    }

    // MAP_NPC_MODEL::MAP_NPC_MODEL(): it calls CCharacter::CCharacter.
    DC_FUNCTION(0x143500, "__ct__13MAP_NPC_MODELFv", int, MAP_NPC_MODEL_construct, (int self))
    {
        CCharacter_construct(self);
        return self;
    }

    // MotionParam::MotionParam(): a leaf (no calls).
    DC_FUNCTION(0x143610, "__ct__11MotionParamFv", int, MotionParam_construct, (int self))
    {
        return self;
    }

    // CTextureAnime::CTextureAnime(): it calls CTextureAnime::CTextureAnime.
    DC_FUNCTION(0x143620, "__ct__13CTextureAnimeFv", int, CTextureAnime_construct, (int self))
    {
        return CTextureAnime_construct2(self, 0, 0);
    }
}
