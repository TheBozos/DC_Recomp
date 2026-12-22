// CCharacter (0x1390b0..): accessors, and its frame's steps (Step, ShadowStep, ClothStep; world.h: charaStepHold).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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

    // void CCharacter::GetPosition(float *out): + 0x10, as sceVu0CopyVector.
    DC_FUNCTION(0x1390b0, "GetPosition__10CCharacterFPf", void, CCharacter_GetPosition, (int self, int out))
    {
        sceVu0CopyVector(out, self + 16);
    }

    // void CCharacter::TextureAnime(int frame): the texture animation at + 0xDC (guest code).
    DC_FUNCTION(0x138050, "TextureAnime__10CCharacterFi", void, CCharacter_TextureAnime, (int self, int frame2))
    {
        CTextureAnime_TexAnime(self + 220, frame2);
    }

    // bool CNPCharacter::CheckDraw(): drawn when it is on (+ 0x146C) and shown (+ 0xBC) and its fade (+ 0xCEC) is
    // above 0. v0 cleared whole when not (f0 0 and f1 the fade, FCR31.C the compare, once it gets there).
    DC_FUNCTION(0x156670, "CheckDraw__12CNPCharacterFv", int, CNPCharacter_CheckDraw, (int self))
    {
        if (!*Pointer<uint32_t>(self + 5228))
            return 0;
        if (!*Pointer<uint32_t>(self + 188))
            return 0;
        if (asFloat(*Pointer<uint32_t>(self + 3308)) <= 0.0f)
            return 0;
        return 1;
    }

    // void CNPCharacter::ShadowStep(): CCharacter's (guest code) when it is on (+ 0x146C), shown (+ 0xBC) and has a
    // shadow (+ 0x1474). v1 the last flag read.
    DC_FUNCTION(0x1560f0, "ShadowStep__12CNPCharacterFv", void, CNPCharacter_ShadowStep, (int self))
    {
        bool c = true;
        if (!*Pointer<uint32_t>(self + 5228))
            c = false;
        else if (!*Pointer<uint32_t>(self + 188))
            c = false;
        else if (!*Pointer<uint32_t>(self + 5236))
            c = false;
        if (!c)
            return;
        CCharacter_ShadowStep(self);
    }

    // int CCharacter::GetMotionParam(int frame, int *offset, int *start, int *end, int *index): the motion whose
    // frame window holds frame: among the 8 slots with a motion (+ 0xC20), the first with start (+ 0x3E0) <= frame <
    // end (+ 0x400); the motion returned, frame - start in *offset, the others if asked for. None: v0 cleared whole.
    // The original's registers: t3 the slot, t2 the offset (-1), v1 the slot's address then what it last read; t4-t6
    // as it leaves them; the loop's head 0x1383C4.
    DC_FUNCTION(0x1383b0, "GetMotionParam__10CCharacterFiPiPiPiPi", int, CCharacter_GetMotionParam, (int self, int frame2, int offset2, int start, int end, int index))
    {
        int n = -1;
        int n2 = 0;
        for (int i = 0; turn(i < 8); i++)
        {
            int n3 = *Pointer<uint32_t>(i * 4 + self + 3104);
            if (n3)
            {
                int n4 = *Pointer<uint32_t>(i * 4 + self + 992);
                if (frame2 >= n4 && frame2 < int(*Pointer<uint32_t>(i * 4 + self + 1024)))
                {
                    n = frame2 - n4;
                    n2 = n3;
                    if (start)
                        *Pointer<uint32_t>(start) = n4;
                    if (end)
                        *Pointer<uint32_t>(end) = *Pointer<uint32_t>(i * 4 + self + 1024);
                    if (index)
                        *Pointer<uint32_t>(index) = i;
                    break;
                }
            }
        }
        if (n < 0)
            return 0;
        *Pointer<uint32_t>(offset2) = n;
        return n2;
    }

    // void CCharacter::FootSoundEnable(int on): + 0xDDC.
    DC_FUNCTION(0x138220, "FootSoundEnable__10CCharacterFi", void, CCharacter_FootSoundEnable, (Pointer<CCharacter> self, int on))
    {
        self->footSoundOn = on;
    }

    // void CCharacter::SetPosition(float x, float y, float z): its own (0x156CD0), then its two frames' (+ 0xBC,
    // + 0xC0, CFrame::SetPosition, when there). s0 this, f22 f21 f20 x y z.
    DC_FUNCTION(0x138fb0, "SetPosition__10CCharacterFfff", void, CCharacter_SetPosition3, (int self, Float x4, Float y4, Float z))
    {
        CObject_SetPosition3(self, x4, y4, z);
        int n = *Pointer<uint32_t>(self + 188);
        if (n)
            CFrame_SetPosition2(n, x4, y4, z);
        int n2 = *Pointer<uint32_t>(self + 192);
        if (n2)
            CFrame_SetPosition2(n2, x4, y4, z);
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
        Pointer<CharacterStepFrame> characterStepFrame(frame + 0x0);
        self->motionState = 0;
        if (int(self->motionNo) >= 0)
        {
            characterStepFrame->motionIndex = -1;
            Pointer<MotionSlot> motionParam(CCharacter_GetMotionParam(self, self->motionNo, frame + 0x58, 0, 0, frame + 0x5c));
            if (motionParam && motionParam->motionInfo)
            {
                Float time = motionParam->state.time;
                self->motionState = 2;
                Pointer<MotionInfo> motionInfo(motionParam->motionInfo.address + (characterStepFrame->motionIndex << 4));
                if (motionInfo && time >= Float(motionInfo->startFrame))
                {
                    Float f2 = Float(motionInfo->endFrame);
                    if (time <= f2 && f2 - motionInfo->step - 0.01f <= time)
                        self->motionState = 3;
                }
                motionParam->state.motion = characterStepFrame->motionIndex;
                if (motionParam->state.motion != motionParam->state.motionPlaying)
                {
                    int motionNo = self->motionNo;
                    if (motionNo != 1 && motionNo != 2)
                    {
                        motionParam->state.nextKey = *Pointer<uint32_t>(motionParam->motionInfo.address + (characterStepFrame->motionIndex << 4));
                        self->motionState = 1;
                    }
                    else
                    {
                        motionParam->state.nextKey = NextMotionTime_GET_EX(motionParam->motionInfo, AddressOf(motionParam, state));
                        motionParam->state.nextKey += 2;
                    }
                }
                int n = (characterStepFrame->motionIndex << 4) + motionParam->motionInfo.address;
                Float f2 = asFloat(*Pointer<uint32_t>(n + 8));
                Float blendStep = motionParam->state.blendStep;
                Float motionOverride = self->motionOverride;
                if (motionOverride > 0.0f)
                    *Pointer<uint32_t>(n + 8) = motionOverride.bits;
                if (self->motionFlags & 1 || world().charaStepHold)
                {
                    *Pointer<uint32_t>((characterStepFrame->motionIndex << 4) + motionParam->motionInfo.address + 8) = 0;
                    motionParam->state.blendStep = 0.0f;
                }
                if (self->motionFlags & 2)
                {
                    int n2 = (characterStepFrame->motionIndex << 4) + motionParam->motionInfo.address;
                    if (0.01f + (motionParam->state.time + f2) >= Float(int(*Pointer<uint32_t>(n2 + 4))))
                        *Pointer<uint32_t>(n2 + 8) = 0;
                }
                if (self->motionFlags & 4)
                {
                    motionParam->state.blendStep = 1.0f;
                    motionParam->state.key = *Pointer<uint32_t>(motionParam->motionInfo.address + (characterStepFrame->motionIndex << 4));
                    motionParam->state.nextKey = *Pointer<uint32_t>(motionParam->motionInfo.address + (characterStepFrame->motionIndex << 4));
                    motionParam->state.time = Float(Pointer<MotionInfo>(motionParam->motionInfo.address + (characterStepFrame->motionIndex << 4))->startFrame);
                }
                self->motionFlags &= -5;
                SetMotionEX(self->rootFrame, motionParam, motionParam->motionInfo, AddressOf(motionParam, state), motionParam->frameInf);
                int motionInfo2 = motionParam->motionInfo.address;
                if (motionInfo2)
                {
                    *Pointer<uint32_t>((characterStepFrame->motionIndex << 4) + motionInfo2 + 8) = f2.bits;
                    motionParam->state.blendStep = blendStep;
                }
                if (self->lightDim)
                {
                    Float f3 = self->lightScale - 0.08f;
                    self->lightScale = f3;
                    Float lightScaleMin = self->lightScaleMin;
                    if (f3 < lightScaleMin)
                        self->lightScale = lightScaleMin;
                }
                else
                {
                    Float f3 = self->lightScale + 0.08f;
                    self->lightScale = f3;
                    if (f3 > 1.0f)
                        self->lightScale = 1.0f;
                }
                int tintTarget = self->tintTarget;
                if (tintTarget >= 0 && tintTarget < 2)
                {
                    for (int i = 0; turn(i < 3); i++)
                    {
                        int n2 = 1;
                        if (self->tintColors[self->tintTarget * 4 + i] <= self->tint[i])
                            n2 = 0;
                        if (n2)
                        {
                            self->tint[i] += 10.0f;
                            Float tintColors = self->tintColors[self->tintTarget * 4 + i];
                            if (tintColors < self->tint[i])
                                self->tint[i] = tintColors;
                        }
                        Float tint = self->tint[i];
                        if (self->tintColors[self->tintTarget * 4 + i] < tint)
                        {
                            self->tint[i] = tint - 10.0f;
                            Float tintColors = self->tintColors[self->tintTarget * 4 + i];
                            if (tintColors > self->tint[i])
                                self->tint[i] = tintColors;
                        }
                    }
                }
                else
                {
                    for (int i = 0; turn(i < 3); i++)
                    {
                        Float f3 = self->tint[i] - 10.0f;
                        self->tint[i] = f3;
                        if (f3 < 0.0f)
                            self->tint[i] = 0.0f;
                    }
                }
                Float time2 = motionParam->state.time;
                callAt<void>(self->vtable->getWorldPosition, int(self.address), int(frame + 0x40));
                Float f3 = time - time2;
                Float f4;
                if (f3 < 0.0f)
                    f4 = -f3;
                else
                    f4 = f3;
                if (f4 < 1.0f)
                {
                    for (int i = 0; i < 6 && self->footSoundOn; i++)
                    {
                        int footSoundId = self->footSoundId;
                        if (footSoundId < 0 || self->footSoundWait)
                            break;
                        loopTurned();
                        Float f5 = Float(self->footSounds[i].frame);
                        if (f5 >= 0.0f && self->footSounds[i].motion == characterStepFrame->motionSlot && f5 >= time && f5 < time2)
                        {
                            SndPlayFootSound(footSoundId, self->footSounds[i].foot, frame + 0x40);
                            self->footSoundWait = 5;
                        }
                    }
                }
                if (f3 < 0.0f)
                    f3 = -f3;
                if (f3 < 1.0f)
                {
                    for (int i = 0; turn(i < 32 && self->eventsOn); i++)
                    {
                        Float f5 = Float(self->events[i].frame);
                        if (f5 >= 0.0f && self->events[i].motion == characterStepFrame->motionSlot && f5 >= time && f5 < time2)
                        {
                            int kind = self->events[i].kind;
                            if (kind == 1)
                                SndSePlay(self->events[i].sound, -1, 0);
                            else if (!kind && self->footSoundOn)
                                SndPlayFootSound(self->footSoundId, self->events[i].sound, frame + 0x40);
                        }
                    }
                }
                self->footSoundWait--;
                if (self->footSoundWait < 0)
                    self->footSoundWait = 0;
            }
        }
    }

    // void CCharacter::ShadowStep(): its shadow placed under it.
    DC_FUNCTION(0x138c90, "ShadowStep__10CCharacterFv", void, CCharacter_ShadowStep, (Pointer<CCharacter> self))
    {
        int motionNo = self->motionNo;
        if (motionNo < 0)
            return;
        int n = -1;
        Pointer<MotionSlot> shadowMotionTypes(nullptr);
        Pointer<MotionSlot> motionSlot(nullptr);
        for (int i = 0; turn(i < 8); i++)
        {
            int motionTypes = self->motionTypes[i].address;
            if (motionTypes)
            {
                int motionKeyStart = self->motionKeyStart[i];
                if (motionNo >= motionKeyStart && motionNo < self->motionKeyEnd[i])
                {
                    n = motionNo - motionKeyStart;
                    shadowMotionTypes = self->shadowMotionTypes[i];
                    motionSlot = Pointer<MotionSlot>(motionTypes);
                }
            }
        }
        if (!shadowMotionTypes)
            return;
        if (n < 0)
            return;
        int motionInfo = motionSlot->motionInfo.address;
        if (!motionInfo)
            return;
        int motionInfo2 = shadowMotionTypes->motionInfo.address;
        if (!motionInfo2)
            return;
        Float step2 = Pointer<MotionInfo>(n * 16 + motionInfo)->step;
        if (self->motionFlags & 1 || world().charaStepHold)
            Pointer<MotionInfo>(n * 16 + motionInfo2)->step = 0.0f;
        if (self->motionFlags & 2)
        {
            int n2 = n * 16 + shadowMotionTypes->motionInfo.address;
            if (0.001f + (shadowMotionTypes->state.time + step2) >= Float(int(*Pointer<uint32_t>(n2 + 4))))
                *Pointer<uint32_t>(n2 + 8) = 0;
        }
        if (!self->partFrame)
            return;
        shadowMotionTypes->state.time = motionSlot->state.time;
        shadowMotionTypes->state.nextKey = motionSlot->state.nextKey;
        shadowMotionTypes->state.motion = motionSlot->state.motion;
        shadowMotionTypes->state.blend = motionSlot->state.blend;
        shadowMotionTypes->state.blendStep = motionSlot->state.blendStep;
        shadowMotionTypes->state.nextKey = motionSlot->state.nextKey;
        shadowMotionTypes->state.motionPlaying = motionSlot->state.motionPlaying;
        shadowMotionTypes->state.blending = motionSlot->state.blending;
        SetMotionEX(self->partFrame, shadowMotionTypes, shadowMotionTypes->motionInfo, AddressOf(shadowMotionTypes, state), shadowMotionTypes->frameInf);
        *Pointer<uint32_t>(n * 16 + shadowMotionTypes->motionInfo.address + 8) = step2.bits;
    }

    // void CCharacter::ClothStep(int): its cloth stepped.
    DC_FUNCTION(0x138e50, "ClothStep__10CCharacterFi", void, CCharacter_ClothStep, (Pointer<CCharacter> self, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        if (world().charaStepHold)
            return;
        sceVu0CopyVector(vector.address, int(AddressOf(self, posX).address));
        int rootFrame = self->rootFrame.address;
        if (rootFrame)
        {
            CFrame_SetPosition2(rootFrame, self->posX, self->posY, self->posZ);
            CFrame_SetRotation(self->rootFrame, self->rotX, self->rotY, self->rotZ);
            int parent = self->rootFrame->parent.address;
            if (parent)
            {
                self->posW = 1.0f;
                CFrame_GetWorldPosition(parent, vector, AddressOf(self, posX));
            }
        }
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<CCloth> clothSlots = Element(CCharacter, clothSlots, uint32_t(self->cloths + i * 4));
            if (clothSlots)
            {
                clothSlots->wind = self->clothWind;
                Element(CCharacter, clothSlots, uint32_t(self->cloths + i * 4))->floorY = vector->y;
                CCloth_Step(*Pointer<uint32_t>(self->cloths + i * 4), a1);
            }
        }
    }

    // CCharacter::CCharacter(): the base set up (CObject's), then its own fields and vtable.
    DC_FUNCTION(0x143530, "__ct__10CCharacterFv", void, CCharacter_construct, (Pointer<CCharacter> self))
    {
        CObject_construct(self);
        self->vtable = CCharacterVtable;
        CTextureAnime_construct(AddressOf(self, texAnime));
        MotionParam_construct(AddressOf(self, gap2D4[12]));
        MotionParam_construct(AddressOf(self, gap35C[4]));
        game_construct_array(int(AddressOf(self, gap420[0]).address), 0x143610, 0, 128, 8);
        game_construct_array(int(AddressOf(self, gap420[1024]).address), 0x143610, 0, 128, 8);
        game_construct_array(int(AddressOf(self, pointLights[0]).address), 0x156b60, 0, 48, 2);
        callAt<void>(self->vtable->initialize, int(self.address));
    }

    // void CCharacter::Initialize(): a character reset: its frames, motions, events, lights, foot sounds and texture
    // animations.
    DC_FUNCTION(0x1399d0, "Initialize__10CCharacterFv", int, CCharacter_Initialize, (Pointer<CCharacter> self))
    {
        Frame<0x50> frame;
        CObject_Initialize(self, 1.0f);
        self->rootFrame = nullptr;
        self->motionNo = 0;
        self->partFrame = 0;
        self->motionOverride = -1.0f;
        self->frameData = 0;
        self->shadowFrameData = 0;
        self->keyData = nullptr;
        self->wordC6C = 0;
        self->word358 = 0;
        self->motion0Data = 0;
        self->word34C = 0;
        self->word348 = 0;
        self->word350 = 0;
        self->word354 = 0;
        int i = int(AddressOf(self, gap2D4[12]).address);
        int i2 = int(AddressOf(self, gap35C[4]).address);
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
        self->cloths = int(AddressOf(self, clothSlots[0]).address);
        for (int i4 = 0; turn(i4 < 4); i4++)
            *Pointer<uint32_t>(self->cloths + i4 * 4) = 0;
        self->clothWind = 0;
        for (int i4 = 0; turn(i4 < 8); i4++)
        {
            self->motionTypes[i4] = nullptr;
            self->shadowMotionTypes[i4] = nullptr;
            self->motionKeyStart[i4] = -1;
            self->motionKeyEnd[i4] = -1;
            int n = self.address + (i4 << 7);
            memset(n + 1056, 0, 128);
            memset(n + 2080, 0, 128);
        }
        self->bodyRadius = 7.0f;
        self->shopTalkScale = 17.0f;
        self->bodySizeC = 60.0f;
        self->lightDim = 0;
        self->lightScale = 1.0f;
        self->wordCF4 = 0;
        self->wordCF8 = 0;
        self->lightScaleMin = 0.7f;
        self->ambientAddR = 0.0f;
        self->ambientAddG = 0.0f;
        self->ambientAddB = 0.0f;
        self->ambientAlpha = -1.0f;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x250f50);
        for (int i4 = 0; turn(i4 < 2); i4++)
            sceVu0CopyVector(self.address + (i4 << 4) + 3248, frame + 0x40);
        sceVu0CopyVector(int(AddressOf(self, tint[0]).address), frame + 0x40);
        self->motionTypes[0] = AddressOf(self, gap2D4[12]).as<MotionSlot>();
        self->shadowMotionTypes[0] = AddressOf(self, gap35C[4]).as<MotionSlot>();
        self->motionKeyStart[0] = 0;
        self->motionKeyEnd[0] = 256;
        for (int i4 = 0; turn(i4 < 16); i4++)
        {
            self->slots1068[i4].time = -1.0f;
            self->slots1068[i4].id = -1;
            self->slots1068[i4].word0C = 0;
        }
        for (int i4 = 0; turn(i4 < 6); i4++)
        {
            self->footSounds[i4].foot = -1;
            self->footSounds[i4].frame = -1;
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
        Pointer<TitleLightSet> titleLightSet(frame + 0x0);
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> vector2(frame + 0x1c0);
        int rootFrame = self->rootFrame.address;
        if (rootFrame)
        {
            CFrame_SetPosition2(rootFrame, self->posX, self->posY, self->posZ);
            CFrame_SetRotation(self->rootFrame, self->rotX, self->rotY, self->rotZ);
            CFrame_SetScale2(self->rootFrame, self->scaleX, self->scaleY, self->scaleZ);
        }
        int n = 1;
        if (self->lightScale >= 1.0f)
            n = 0;
        int n2 = n & 255;
        MGGetAmbient(vector);
        MGGetPLight(frame + 0xb0, frame + 0xf0);
        sceVu0CopyMatrix(frame + 0x130, frame + 0xf0);
        sceVu0CopyMatrix(frame + 0x170, frame + 0xb0);
        sceVu0CopyVector(frame + 0xa0, vector.address);
        int i = 3;
        for (int i2 = 0; turn(i2 < 2); i2++)
        {
            if (0.0f != titleLightSet->dirX[i + 92] || 0.0f != titleLightSet->dirY[i + 92] || 0.0f != titleLightSet->dirZ[i + 92])
                break;
            if (self->pointLights[i2].active)
            {
                callAt<void>(self->vtable->getPositionPtr, int(self.address), int(frame + 0x1b0));
                sceVu0SubVector(vector2.address, int(AddressOf(self, pointLights[i2]).address), frame + 0x1b0);
                Float distVector = DistVector(vector2);
                if (distVector <= self->pointLights[i2].farDist)
                {
                    sceVu0Normalize(vector2.address, vector2.address);
                    titleLightSet->dirX[i + 44] = vector2->x;
                    titleLightSet->dirY[i + 44] = vector2->y;
                    titleLightSet->dirZ[i + 44] = vector2->z;
                    Float f2 = 1.0f;
                    Float nearDist = self->pointLights[i2].nearDist;
                    if (distVector > nearDist)
                        f2 = 1.0f - (distVector - nearDist) / (self->pointLights[i2].farDist - nearDist);
                    titleLightSet->colours[i + 11].x = self->pointLights[i2].colorR * f2;
                    titleLightSet->colours[i + 11].y = self->pointLights[i2].colorG * f2;
                    titleLightSet->colours[i + 11].z = self->pointLights[i2].colorB * f2;
                    titleLightSet->colours[i + 11].w = self->pointLights[i2].colorA;
                    i--;
                    if (i < 3)
                        break;
                }
            }
        }
        if (n2)
        {
            sceVu0ScaleVectorXYZ(vector.address, vector.address, self->lightScale);
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                int n3 = (i2 << 4) + titleLightSet.address + 240;
                sceVu0ScaleVectorXYZ(n3, n3, self->lightScale);
            }
        }
        vector->x += self->ambientAddR + self->tint[0];
        vector->y += self->ambientAddG + self->tint[1];
        vector->z += self->ambientAddB + self->tint[2];
        Float ambientAlpha = self->ambientAlpha;
        if (ambientAlpha >= 0.0f)
            vector->w = ambientAlpha;
        MGSetAmbient(vector);
        MGSetPLight(frame + 0xb0, frame + 0xf0);
        MGDraw(self->rootFrame);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
            {
                MGSetAmbient(frame + 0xa0);
                MGSetPLight(frame + 0x170, frame + 0x130);
                return;
            }
            loopTurned();
            int n3 = *Pointer<uint32_t>(self->cloths + i2 * 4);
            if (n3)
                CCloth_Draw(n3);
            i2++;
        }
    }

    // void CCharacter::SetFootSound(float, float, int): a foot sound set on the motion's frames.
    DC_FUNCTION(0x1380e0, "SetFootSound__10CCharacterFffi", void, CCharacter_SetFootSound, (int self, Float a1, Float a2, int a3))
    {
        for (int i = 0; turn(i < 6); i++)
        {
            if (Float(Pointer<CharaFootSound>(self + i * 20 + 3424)->frame) < 0.0f)
            {
                Pointer<CharaFootSound>(self + i * 20 + 3424)->frame = fptosi(a1);
                Member(CharaFootSound, foot, uint32_t(self + i * 20 + 3432)) = 0;
                Member(CharaFootSound, motion, uint32_t(self + i * 20 + 3436)) = a3;
                break;
            }
        }
        for (int i = 0; turn(i < 6); i++)
        {
            if (Float(Pointer<CharaFootSound>(self + i * 20 + 3424)->frame) < 0.0f)
            {
                Pointer<CharaFootSound>(self + i * 20 + 3424)->frame = fptosi(a2);
                Member(CharaFootSound, foot, uint32_t(self + i * 20 + 3432)) = 1;
                Member(CharaFootSound, motion, uint32_t(self + i * 20 + 3436)) = a3;
                return;
            }
        }
    }

    // void CCharacter::SetRotation(float, float, float): the rotation set on the character and its frame.
    DC_FUNCTION(0x139150, "SetRotation__10CCharacterFfff", void, CCharacter_SetRotation3, (Pointer<CCharacter> self, Float a1, Float a2, Float a3))
    {
        CObject_SetRotation3(self, a1, a2, a3);
        int rootFrame = self->rootFrame.address;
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
        int rootFrame = self->rootFrame.address;
        if (rootFrame)
            CFrame_SetScale2(rootFrame, a1, a2, a3);
        int partFrame = self->partFrame;
        if (partFrame)
            CFrame_SetScale2(partFrame, a1, a2, a3);
    }

    // void CCharacter::ClearEvent(int): an event slot (or all of them) cleared.
    DC_FUNCTION(0x138300, "ClearEvent__10CCharacterFi", void, CCharacter_ClearEvent, (int self, int a1))
    {
        for (int i = 0; turn(i < 32); i++)
        {
            if (a1 < 0 || Member(CharaEvent, motion, uint32_t(i * 20 + self + 3572)) == a1)
            {
                Member(CharaEvent, sound, uint32_t(i * 20 + self + 3568)) = -1;
                Pointer<CharaEvent>(i * 20 + self + 3560)->frame = -1;
                Member(CharaEvent, word10, uint32_t(i * 20 + self + 3576)) = 0;
            }
        }
    }

    // void CCharacter::ClearPointLight(): the point lights cleared.
    DC_FUNCTION(0x137ea0, "ClearPointLight__10CCharacterFv", void, CCharacter_ClearPointLight, (int self))
    {
        for (int i = 0; turn(i < 2); i++)
        {
            Member(CFakePointLight, active, uint32_t(i * 48 + self + 3368)) = 0;
            Member(CFakePointLight, positionW, uint32_t(i * 48 + self + 3372)) = Float(-1.0f).bits;
        }
    }

    // CNPCharacter::CNPCharacter(): a villager set up (CCharacter's), then its own fields and vtable.
    DC_FUNCTION(0x156a70, "__ct__12CNPCharacterFv", void, CNPCharacter_construct, (Pointer<CNPCharacter> self))
    {
        CObject_construct2(self, 1.0f);
        self->vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(self, gap0C8[20]), 0, 0);
        game_construct_array(int(AddressOf(self, gap0C8[856]).address), 0x143610, 0, 128, 8);
        game_construct_array(int(AddressOf(self, gap0C8[1880]).address), 0x143610, 0, 128, 8);
        game_construct_array(int(AddressOf(self, gapCF0[16]).address), 0x156b60, 0, 48, 2);
        callAt<void>(self->vtable->initialize, int(self.address));
        self->vtable = CNPCharacterVtable.as<CCharacterVtbl>();
        callAt<void>(self->vtable->initialize, int(self.address));
    }

    // void CNPCharacter::Initialize(): a villager reset (CCharacter's, then its sequences).
    DC_FUNCTION(0x1569e0, "Initialize__12CNPCharacterFv", void, CNPCharacter_Initialize, (Pointer<CNPCharacter> self))
    {
        CCharacter_Initialize(self);
        self->on = 0;
        self->shown = 0;
        self->ambientR = 0.0f;
        self->ambientG = 0.0f;
        self->ambientB = 0.0f;
        self->fade = 0.0f;
        self->fadeStep = 0;
        self->fadeStepOnce = -1;
        self->wordB0 = 7.0f;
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
        for (int i = 0; turn(i < 8); i++)
            self->seqs[i].kind = 0;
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
            self->fade += Float(fadeStep);
        else
            self->fade -= Float(fadeStep);
        if (self->fade < 0.0f)
            self->fade = 0.0f;
        if (self->fade > 128.0f)
            self->fade = 128.0f;
        CNPCharacter_PlaySeq(self);
    }

    // CFakePointLight::CFakePointLight(): a fake point light set up.
    DC_FUNCTION(0x156b60, "__ct__15CFakePointLightFv", void, CFakePointLight_construct, (Pointer<CFakePointLight> self))
    {
        self->colorA = 128.0f;
        self->colorB = 128.0f;
        self->colorG = 128.0f;
        self->colorR = 128.0f;
        self->nearDist = 10.0f;
        self->farDist = 70.0f;
        self->active = 0;
    }

    // CObject::CObject(float): an object set up (its vtable, position, rotation, scale).
    DC_FUNCTION(0x157010, "__ct__7CObjectFf", void, CObject_construct2, (Pointer<decomp::CObject> self, Float a1))
    {
        self->vtable = CObjectVtable.address;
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
        Float x4 = a1->x;
        Float z = a1->z;
        Float f2 = (a0 - z) / (a2->z - z);
        a3->x = x4 + f2 * (a2->x - x4);
        a3->y = a1->y + f2 * (a2->y - a1->y);
        a3->z = a0;
        a3->w = 1.0f;
    }

    // scissior(float (*)[4], float (*)[4], float (*)[4], float): it calls zcross, printf.
    DC_FUNCTION(0x137440, "scissior__FPA4_fPA4_fPA4_ff", int, scissior, (int a0, int a1, int a2, Float a3))
    {
        Frame<0x110> frame;
        Pointer<ScissiorFrame> scissiorFrame(frame + 0x0);
        int i = 0;
        int i2 = 0;
        int i3 = 0;
        int i4 = 0;
        int i5 = 0;
        int i6 = 0;
        int i7 = 0;
        int i8 = 0;
        int i9;
        for (i9 = 0; turn(i9 < 3); i9++)
        {
            *Pointer<uint32_t>(i9 * 4 + scissiorFrame.address + 240) = (asFloat(*Pointer<uint32_t>(i9 * 16 + a1 + 8)) - a3).bits;
            *Pointer<uint32_t>(i9 * 4 + scissiorFrame.address + 256) = (asFloat(*Pointer<uint32_t>(i9 * 16 + a2 + 8)) - a3).bits;
            if (asFloat(*Pointer<uint32_t>(i9 * 4 + scissiorFrame.address + 240)) <= 0.0f)
                i4++;
            else
                i2++;
            if (asFloat(*Pointer<uint32_t>(i9 * 4 + scissiorFrame.address + 256)) <= 0.0f)
                i5++;
            else
                i3++;
        }
        Float depthA = scissiorFrame->depthA[1];
        Float f2 = scissiorFrame->depthA[0] * depthA;
        if (f2 < 0.0f)
            i6 = 1;
        Float depthA2 = scissiorFrame->depthA[2];
        Float f3 = depthA * depthA2;
        if (f3 < 0.0f)
            i6++;
        Float f4 = depthA2 * scissiorFrame->depthA[0];
        if (f4 < 0.0f)
            i6++;
        Float depthB = scissiorFrame->depthB[1];
        Float f5 = scissiorFrame->depthB[0] * depthB;
        if (f5 < 0.0f)
            i8 = 1;
        Float depthB2 = scissiorFrame->depthB[2];
        Float f6 = depthB * depthB2;
        if (f6 < 0.0f)
            i8++;
        Float f7 = depthB2 * scissiorFrame->depthB[0];
        if (f7 < 0.0f)
            i8++;
        Float f8 = scissiorFrame->depthA[0] * scissiorFrame->depthB[0];
        if (f8 < 0.0f)
            i7 = 1;
        Float f9 = depthA * depthB;
        if (f9 < 0.0f)
            i7++;
        Float f10 = depthA2 * depthB2;
        if (f10 < 0.0f)
            i7++;
        int n = i7 + (i6 + i8);
        int n2;
        if (!n)
        {
            for (int i10 = 0; turn(i10 < 5); i10++)
                *Pointer<Quad>(a0 + i10 * 16) = *Pointer<Quad>(a1);
            n2 = 0;
        }
        else
        {
            if (n == 4 && !i7)
            {
                if (f2 < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1, a1 + 16, a0);
                }
                if (f3 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a1 + 16, a1 + 32, a0 + (n3 << 4));
                }
                if (f4 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a1 + 32, a1, a0 + (n3 << 4));
                }
                if (scissiorFrame->depthB[0] * depthB2 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a2, a2 + 32, a0 + (n3 << 4));
                }
                if (depthB2 * depthB < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a2 + 32, a2 + 16, a0 + (n3 << 4));
                }
                if (depthB * scissiorFrame->depthB[0] < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a2 + 16, a2, a0 + (n3 << 4));
                }
            }
            else if (uint32_t(n - 3) < 2)
            {
                if (f8 < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1, a2, a0);
                }
                if (f2 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a1, a1 + 16, a0 + (n3 << 4));
                }
                if (f5 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a2, a2 + 16, a0 + (n3 << 4));
                }
                if (f9 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a1 + 16, a2 + 16, a0 + (n3 << 4));
                }
                if (f6 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a2 + 16, a2 + 32, a0 + (n3 << 4));
                }
                if (f3 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a1 + 16, a1 + 32, a0 + (n3 << 4));
                }
                if (f10 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a1 + 32, a2 + 32, a0 + (n3 << 4));
                }
                if (f4 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a1 + 32, a1, a0 + (n3 << 4));
                }
                if (f7 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(a3, a2 + 32, a2, a0 + (n3 << 4));
                }
            }
            else if (n == 5)
            {
                int i10 = 0;
                int n3 = 0;
                if (f8 < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1, a2, a0);
                }
                else if (f9 < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1 + 16, a2 + 16, a0);
                    i10 = 1;
                }
                else if (f10 < 0.0f)
                {
                    i = 1;
                    zcross(a3, a1 + 32, a2 + 32, a0);
                    i10 = 2;
                }
                for (int i11 = 0; turn(i11 < 3); i11++)
                {
                    int n4 = i10 + 1;
                    if (n4 >= 3)
                        n4 = 0;
                    if (!n3)
                    {
                        *Pointer<uint32_t>(frame + 0xd0) = n4 << 2;
                        if (asFloat(*Pointer<uint32_t>(i10 * 4 + scissiorFrame.address + 240)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xd0) + scissiorFrame.address + 240)) < 0.0f)
                        {
                            int n5 = i;
                            i++;
                            zcross(a3, a1 + (i10 << 4), a1 + (n4 << 4), a0 + (n5 << 4));
                            n3 = 0;
                        }
                        if (asFloat(*Pointer<uint32_t>(i10 * 4 + scissiorFrame.address + 256)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xd0) + scissiorFrame.address + 256)) < 0.0f)
                        {
                            int n5 = i;
                            i++;
                            zcross(a3, a2 + (i10 << 4), a2 + (n4 << 4), a0 + (n5 << 4));
                            n3 = 1;
                        }
                    }
                    else
                    {
                        *Pointer<uint32_t>(frame + 0xe0) = n4 << 2;
                        if (asFloat(*Pointer<uint32_t>(i10 * 4 + scissiorFrame.address + 256)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xe0) + scissiorFrame.address + 256)) < 0.0f)
                        {
                            int n5 = i;
                            i++;
                            zcross(a3, a2 + (i10 << 4), a2 + (n4 << 4), a0 + (n5 << 4));
                            n3 = 1;
                        }
                        if (asFloat(*Pointer<uint32_t>(i10 * 4 + scissiorFrame.address + 240)) * asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xe0) + scissiorFrame.address + 240)) < 0.0f)
                        {
                            int n5 = i;
                            i++;
                            zcross(a3, a1 + (i10 << 4), a1 + (n4 << 4), a0 + (n5 << 4));
                            n3 = 0;
                        }
                    }
                    i10++;
                    if (i10 >= 3)
                        i10 = 0;
                }
            }
            else
                printf(int(0x298f18 /* "%d*******\n" */), n, i4, i5, i6, i7, i8, i9);
            if (!i)
            {
                for (int i10 = 0; turn(i10 < 5); i10++)
                    *Pointer<Quad>(a0 + i10 * 16) = *Pointer<Quad>(a1);
            }
            else
            {
                for (int i10 = i; turn(i10 < 5); i10++)
                    *Pointer<Quad>(a0 + i10 * 16) = *Pointer<Quad>(a0 + ((i10 - i) << 4));
            }
            n2 = i;
        }
        return n2;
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
        for (int i = 0; turn(i < 2); i++)
        {
            if (!Member(CFakePointLight, active, uint32_t(i * 48 + self + 3368)))
            {
                Member(CFakePointLight, active, uint32_t(i * 48 + self + 3368)) = 1;
                sceVu0CopyVector(i * 48 + self + 3328, a1);
                Member(CFakePointLight, positionW, uint32_t(i * 48 + self + 3372)) = *Pointer<uint32_t>(a1 + 12);
                Member(CFakePointLight, nearDist, uint32_t(i * 48 + self + 3360)) = a2;
                Member(CFakePointLight, farDist, uint32_t(i * 48 + self + 3364)) = a3;
                Member(CFakePointLight, colorR, uint32_t(i * 48 + self + 3344)) = a4;
                Member(CFakePointLight, colorG, uint32_t(i * 48 + self + 3348)) = a5;
                Member(CFakePointLight, colorB, uint32_t(i * 48 + self + 3352)) = a6;
                Member(CFakePointLight, colorA, uint32_t(i * 48 + self + 3356)) = a7;
                return 1;
            }
        }
        return 0;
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
    DC_FUNCTION(0x138240, "SetEvent__10CCharacterFfiii", void, CCharacter_SetEvent, (Pointer<CCharacter> self, Float a1, int a2, int a3, int a4))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            if (Float(self->events[i].frame) < 0.0f)
                break;
            i++;
        }
        self->events[i].frame = fptosi(a1);
        self->events[i].kind = a2;
        self->events[i].sound = a3;
        self->events[i].motion = a4;
    }

    // CCharacter::SetMotionCamera(CCamera *): a leaf (no calls).
    DC_FUNCTION(0x138370, "SetMotionCamera__10CCharacterFP7CCamera", void, CCharacter_SetMotionCamera, (Pointer<CCharacter> self, int a1))
    {
        for (int i = 0; turn(i < 8); i++)
        {
            Pointer<MotionSlot> motionTypes = self->motionTypes[i];
            if (motionTypes)
                motionTypes->state.camera = Pointer<decomp::CCamera>(a1);
        }
    }

    // CCharacter::GetMotionInfo(int): it calls CCharacter::GetMotionParam.
    DC_FUNCTION(0x138470, "GetMotionInfo__10CCharacterFi", int, CCharacter_GetMotionInfo, (int self, int a1))
    {
        Frame<0x20> frame;
        Pointer<MotionSlot> motionParam(CCharacter_GetMotionParam(self, a1, frame + 0x1c, 0, 0, 0));
        if (!motionParam)
            return 0;
        int motionInfo = motionParam->motionInfo.address;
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
            return motionParam->state.time;
        return Float(0.0f);
    }

    // CCharacter::ClothFloor(int): a leaf (no calls).
    DC_FUNCTION(0x138f70, "ClothFloor__10CCharacterFi", void, CCharacter_ClothFloor, (Pointer<CCharacter> self, int a1))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<CCloth> clothSlots = Element(CCharacter, clothSlots, uint32_t(self->cloths + i * 4));
            if (clothSlots)
                clothSlots->floorOn = a1;
        }
    }

    // CCharacter::SetPosition(float *): it calls CCharacter::SetPosition.
    DC_FUNCTION(0x1390e0, "SetPosition__10CCharacterFPf", void, CCharacter_SetPosition, (int self, Pointer<FVector> a1))
    {
        CCharacter_SetPosition3(self, a1->x, a1->y, a1->z);
    }

    // CCharacter::SetRotation(float *): it calls CCharacter::SetRotation.
    DC_FUNCTION(0x1391e0, "SetRotation__10CCharacterFPf", void, CCharacter_SetRotation, (int self, Pointer<FVector> a1))
    {
        CCharacter_SetRotation3(self, a1->x, a1->y, a1->z);
    }

    // CCharacter::SetScale(float *): it calls CCharacter::SetScale.
    DC_FUNCTION(0x1392e0, "SetScale__10CCharacterFPf", void, CCharacter_SetScale, (int self, Pointer<FVector> a1))
    {
        CCharacter_SetScale2(self, a1->x, a1->y, a1->z);
    }

    // CCharacter::DrawShadow(): it calls CFrame::SetScale, CFrame::SetRotation, CFrame::SetPosition, MGDrawShadowFast.
    DC_FUNCTION(0x139700, "DrawShadow__10CCharacterFv", void, CCharacter_DrawShadow, (Pointer<CCharacter> self))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        if (!self->partFrame)
            return;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x250f40);
        Float scaleX = self->scaleX;
        Float scaleY = self->scaleY;
        Float scaleZ = self->scaleZ;
        CFrame_SetScale2(self->partFrame, scaleX, scaleY, scaleZ);
        callAt<void>(self->vtable->getRotationPtr, int(self.address), int(vector.address), Float(scaleX), Float(scaleY), Float(scaleZ));
        Float x4 = vector->x;
        Float y4 = vector->y;
        Float z = vector->z;
        CFrame_SetRotation(self->partFrame, x4, y4, z);
        callAt<void>(self->vtable->getPositionPtr, int(self.address), int(vector.address), Float(x4), Float(y4), Float(z));
        CFrame_SetPosition(self->partFrame, vector);
        vector->y -= 12.8f;
        MGDrawShadowFast(self->partFrame, vector, frame + 0x40);
    }

    // CCharacter::DeleteExtendTexture(int): it calls CTextureAnime::LoadCFGFile, CTextureManager::DeleteTextureBlock,
    // CTextureManager::LoadTextureBlockEX.
    DC_FUNCTION(0x1398d0, "DeleteExtendTexture__10CCharacterFi", void, CCharacter_DeleteExtendTexture, (Pointer<CCharacter> self, int a1))
    {
        Frame<0x50> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x30);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x3c);
        int infoCopy = self->infoCopy;
        if (infoCopy)
            CTextureAnime_LoadCFGFile(AddressOf(self, texAnime), infoCopy, self->infoSize);
        if (!self->texName1 && !self->texName2 && !self->texName3)
            return;
        textureFileEntry->slot = a1;
        textureFileEntry->value = 0;
        textureFileEntry->name = self->texName0;
        textureFileEntry2->slot = 0;
        textureFileEntry2->value = 0;
        textureFileEntry2->name = 0;
        CTextureManager_DeleteTextureBlock(TexManager, a1);
        CTextureManager_LoadTextureBlockEX(TexManager, a1, textureFileEntry);
    }

    // CCharacter::DeleteExtendMotion(): a leaf (no calls).
    DC_FUNCTION(0x139990, "DeleteExtendMotion__10CCharacterFv", void, CCharacter_DeleteExtendMotion, (Pointer<CCharacter> self))
    {
        for (int i = 1; turn(i < 8); i++)
        {
            self->motionTypes[i] = nullptr;
            self->shadowMotionTypes[i] = nullptr;
            self->motionKeyStart[i] = -1;
            self->motionKeyEnd[i] = -1;
        }
    }

    // CategoryAttr::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x143440, "Initialize__12CategoryAttrFv", void, CategoryAttr_Initialize, (Pointer<CategoryAttr> self))
    {
        self->lodDistance0 = -1.0f;
        self->lodFirst = 0;
        self->lodLast = 3;
    }

    // CBombEffect::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x143490, "Initialize__11CBombEffectFv", void, CBombEffect_Initialize, (Pointer<CBombEffect> self))
    {
        for (int i = 0; turn(i < 8); i++)
            self->active[i] = 0;
    }

    // CMajinBeem::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x1434f0, "Initialize__10CMajinBeemFv", void, CMajinBeem_Initialize, (Pointer<CMajinBeem> self))
    {
        self->active = 0;
        self->glowAlpha = 0.0f;
    }

    // CActionSeq::SetPos(float *): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x154fc0, "SetPos__10CActionSeqFPf", void, CActionSeq_SetPos, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 1;
        sceVu0CopyVector(int(AddressOf(nextMoveSeq, params[0]).address), a1);
        sceVu0CopyVector(self + 48, a1);
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::RotRefSeq(float *, float): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x155040, "RotRefSeq__10CActionSeqFPff", void, CActionSeq_RotRefSeq, (int self, int a1, Float a2))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 4;
        sceVu0CopyVector(int(AddressOf(nextMoveSeq, params[0]).address), a1);
        nextMoveSeq->params[3] = a2;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::RotAngleSeq(float, float): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1550b0, "RotAngleSeq__10CActionSeqFff", void, CActionSeq_RotAngleSeq, (int self, Float a1, Float a2))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 6;
        nextMoveSeq->params[0] = 0.0f;
        nextMoveSeq->params[1] = a1;
        nextMoveSeq->params[2] = 0.0f;
        nextMoveSeq->params[3] = a2;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::RotMoveSeq(float): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155110, "RotMoveSeq__10CActionSeqFf", void, CActionSeq_RotMoveSeq, (int self, Float a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 5;
        nextMoveSeq->params[3] = a1;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::ClearRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155160, "ClearRotSeq__10CActionSeqFv", void, CActionSeq_ClearRotSeq, (int self))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 7;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::WaitRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1551a0, "WaitRotSeq__10CActionSeqFv", void, CActionSeq_WaitRotSeq, (int self))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 8;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::SetRot(float *): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x1551e0, "SetRot__10CActionSeqFPf", void, CActionSeq_SetRot, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 10;
        sceVu0CopyVector(int(AddressOf(nextMoveSeq, params[0]).address), a1);
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::SetDelayRot(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155240, "SetDelayRot__10CActionSeqFi", void, CActionSeq_SetDelayRot, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 11;
        nextMoveSeq->frames = a1;
    }

    // CActionSeq::MotionTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155280, "MotionTrg__10CActionSeqFi", void, CActionSeq_MotionTrg, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 14;
        nextMoveSeq->frames = a1;
    }

    // CActionSeq::AnimeTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1552c0, "AnimeTrg__10CActionSeqFi", void, CActionSeq_AnimeTrg, (int self, int a1))
    {
        Pointer<ActSeq> nextMoveSeq(CActionSeq_NextMoveSeq(self));
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 18;
        nextMoveSeq->frames = a1;
    }

    // CActionSeq::MotionSeq(int, int, float, int): it calls CActionSeq::NextMotionSeq.
    DC_FUNCTION(0x155300, "MotionSeq__10CActionSeqFiifi", void, CActionSeq_MotionSeq, (int self, int a1, int a2, Float a3, int a4))
    {
        Pointer<ActSeq> nextMotionSeq(CActionSeq_NextMotionSeq(self));
        if (!nextMotionSeq)
            return;
        nextMotionSeq->kind = 12;
        nextMotionSeq->frames = 0;
        nextMotionSeq->params[0].bits = a1;
        nextMotionSeq->params[1].bits = a2;
        nextMotionSeq->params[2] = a3;
        nextMotionSeq->params[3].bits = a4 & 4;
    }

    // CActionSeq::AnimeSeq(int, int, int, int): it calls CActionSeq::NextAnimeSeq.
    DC_FUNCTION(0x155380, "AnimeSeq__10CActionSeqFiiii", void, CActionSeq_AnimeSeq, (int self, int a1, int a2, int a3, int a4))
    {
        Pointer<ActSeq> nextAnimeSeq(CActionSeq_NextAnimeSeq(self));
        if (!nextAnimeSeq)
            return;
        nextAnimeSeq->kind = 15;
        nextAnimeSeq->frames = a3;
        nextAnimeSeq->params[0].bits = a1;
        nextAnimeSeq->params[1].bits = a2;
        nextAnimeSeq->params[2] = 0.0f;
        if (a3 <= 0)
            return;
        nextAnimeSeq->params[2].bits = a4;
    }

    // CActionSeq::CheckEnd(): a leaf (no calls).
    DC_FUNCTION(0x155400, "CheckEnd__10CActionSeqFv", int, CActionSeq_CheckEnd, (Pointer<CActionSeq> self))
    {
        int n = 0;
        Pointer<ActSeq> motionHead = self->motionHead;
        if (!motionHead)
            n = 1;
        else if (motionHead->params[1].bits != 7)
            n = 1;
        int n2 = self->moveHead.address < 1;
        if (n2)
            n2 = n != 0;
        if (n2)
            return self->animeHead.address < 1 & 255;
        return n2 & 255;
    }

    // DeleteSeq(ACT_SEQ *): a leaf (no calls).
    DC_FUNCTION(0x155470, "DeleteSeq__FP7ACT_SEQ", int, DeleteSeq, (Pointer<ActSeq> a0))
    {
        if (!a0)
            return 0;
        int next = a0->next.address;
        a0->kind = 0;
        a0->next = nullptr;
        return next;
    }

    // CNPCharacter::PlaySeq(): it calls CNPCharacter::CheckSeq, CNPCharacter::GetNowSeq, sceVu0SubVector,
    // sceVu0Normalize, sceVu0ScaleVector, sceVu0CopyVector, DistVector, CNPCharacter::NextSeq and others.
    DC_FUNCTION(0x156140, "PlaySeq__12CNPCharacterFv", void, CNPCharacter_PlaySeq, (Pointer<CNPCharacter> self))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x60);
        if (!CNPCharacter_CheckSeq(self))
            return;
        if (!self->seqOn)
            return;
        Pointer<NpcSeq> nowSeq(CNPCharacter_GetNowSeq(self));
        callAt<void>(self->vtable->getPositionPtr, int(self.address), int(frame + 0x30));
        int kind = nowSeq->kind;
        if (kind == 2)
        {
            nowSeq->waitFrames--;
            if (nowSeq->waitFrames < 0)
                CNPCharacter_NextSeq(self);
            self->motionNo = 0;
            self->motionFlags = 0;
            self->motionOverride = -1.0f;
            return;
        }
        if (kind != 1)
            return;
        sceVu0SubVector(vector.address, int(AddressOf(nowSeq, target).address), frame + 0x30);
        vector->y = 0.0f;
        sceVu0Normalize(vector.address, vector.address);
        sceVu0ScaleVector(vector.address, vector.address, nowSeq->speed);
        sceVu0CopyVector(vector2.address, frame + 0x30);
        vector2->y = nowSeq->target.y;
        Float distVector2 = DistVector2(AddressOf(nowSeq, target), vector2);
        if (distVector2 <= nowSeq->speed)
        {
            sceVu0CopyVector(frame + 0x50, int(AddressOf(nowSeq, target).address));
            CNPCharacter_NextSeq(self);
            self->motionNo = 0;
            self->motionFlags = 0;
            self->motionOverride = -1.0f;
        }
        else
            sceVu0AddVector(frame + 0x50, frame + 0x30, vector.address);
        Float atan2f2 = atan2f(vector->x, vector->z);
        Float angleInterpolate = AngleInterpolate(self->rotY, atan2f2, 0.1f, 0);
        callAt<void>(self->vtable->setRotationXyz, int(self.address), Float(0.0f), Float(angleInterpolate), Float(0.0f));
        callAt<void>(self->vtable->setPositionPtr, int(self.address), int(frame + 0x50));
        self->motionNo = 1;
        self->motionFlags = 0;
        self->motionOverride = -1.0f;
    }

    // CNPCharacter::SetSeq(float *, float): it calls CNPCharacter::GetNextSeq, sceVu0CopyVector.
    DC_FUNCTION(0x1563a0, "SetSeq__12CNPCharacterFPff", void, CNPCharacter_SetSeq, (int self, int a1, Float a2))
    {
        Pointer<NpcSeq> nextSeq(CNPCharacter_GetNextSeq(self));
        nextSeq->kind = 1;
        sceVu0CopyVector(int(AddressOf(nextSeq, target).address), a1);
        nextSeq->speed = a2;
        nextSeq->speed2 = a2;
        nextSeq->speed3 = a2;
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
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0x90);
        Pointer<FVector> vector5(frame + 0xa0);
        Pointer<FVector> vector6(frame + 0xb0);
        callAt<void>(self->vtable->getPositionPtr, int(self.address), int(vector.address), a2);
        Float bodyRadius = self->bodyRadius;
        if (bodyRadius < 2.0f)
            bodyRadius = 2.0f;
        sceVu0SubVector(vector2.address, a1, vector.address);
        vector2->y = 0.0f;
        Float distVector = DistVector(vector2);
        if (distVector > 4.0f * bodyRadius || distVector < bodyRadius)
            return 0;
        Float shopTalkScale = self->shopTalkScale;
        Float y4 = vector->y;
        Float f2 = asFloat(*Pointer<uint32_t>(a1 + 4));
        if (y4 + shopTalkScale < f2)
            return 0;
        if (y4 - shopTalkScale > f2)
            return 0;
        sceVu0Normalize(vector2.address, vector2.address);
        vector3->x = 20.0f * -vector2->z;
        vector3->y = 30.0f;
        vector3->z = 20.0f * vector2->x;
        vector3->w = 1.0f;
        sceVu0CopyVector(vector4.address, vector3.address);
        vector4->x = -vector3->x;
        vector4->z = -vector3->z;
        sceVu0CopyVector(vector5.address, vector3.address);
        vector5->y = -30.0f;
        sceVu0CopyVector(vector6.address, vector4.address);
        vector6->y = -30.0f;
        sceVu0ScaleVector(frame + 0x70, vector2.address, bodyRadius);
        sceVu0AddVector(frame + 0x70, frame + 0x70, vector.address);
        sceVu0AddVector(vector3.address, vector3.address, frame + 0x70);
        sceVu0AddVector(vector4.address, vector4.address, frame + 0x70);
        sceVu0AddVector(vector5.address, vector5.address, frame + 0x70);
        sceVu0AddVector(vector6.address, vector6.address, frame + 0x70);
        sceVu0CopyVector(a2, vector3.address);
        sceVu0CopyVector(a2 + 16, vector4.address);
        sceVu0CopyVector(a2 + 32, vector5.address);
        sceVu0CopyVector(a2 + 48, vector2.address);
        sceVu0CopyVector(a2 + 80, vector5.address);
        sceVu0CopyVector(a2 + 96, vector4.address);
        sceVu0CopyVector(a2 + 112, vector6.address);
        sceVu0CopyVector(a2 + 128, vector2.address);
        return 2;
    }

    // CCharacter::SetPosition(CVector3<f>): it calls CCharacter::SetPosition.
    DC_FUNCTION(0x139110, "SetPosition__10CCharacterF11CVector3<f>", int, CCharacter_SetPosition2, (int self, int a1))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        Quad quad = *Pointer<Quad>(a1);
        *Pointer<Quad>(vector.address) = quad;
        CCharacter_SetPosition3(self, vector->x, vector->y, vector->z);
        return quad.low;
    }

    // CCharacter::SetRotation(CVector3<f>): it calls CCharacter::SetRotation.
    DC_FUNCTION(0x139210, "SetRotation__10CCharacterF11CVector3<f>", int, CCharacter_SetRotation2, (int self, int a1))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        Quad quad = *Pointer<Quad>(a1);
        *Pointer<Quad>(vector.address) = quad;
        CCharacter_SetRotation3(self, vector->x, vector->y, vector->z);
        return quad.low;
    }

    // CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *): a leaf (no calls).
    DC_FUNCTION(0x1397f0, "LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>", int, CCharacter_LoadPackData, (Pointer<CCharacter> self, int a1, int a2, int a3, int a4))
    {
        return callAt<int>(self->vtable->loadPackDataAlloc3, int(self.address), a1, a2, a3, a3, a4);
    }

    // CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *, CDataAlloc2<1> *): it calls
    // ReadInfo.
    DC_FUNCTION(0x139820, "LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P14CDataAlloc2<1>", void, CCharacter_LoadPackData2, (int self, int a1, int a2, int a3, int a4, int a5))
    {
        ReadInfo(self, a1, a2, a3, a4, a5, 0, 0, 0, 0);
    }

    // CCharacter::LoadPackData2(unsigned int *, char *, CDataAlloc2<1> *, int, CDataAlloc2<1> *, int): it calls
    // ReadInfo.
    DC_FUNCTION(0x139850, "LoadPackData2__10CCharacterFPUiPcP14CDataAlloc2<1>iP14CDataAlloc2<1>i", void, CCharacter_LoadPackData23, (int self, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        ReadInfo(self, a1, a2, a3, a3, a3, a4, a5, a6, 0);
    }

    // CCharacter::LoadPackData3(unsigned int *, char *, CDataAlloc2<1> *, int, CDataAlloc2<1> *, int, int): it calls
    // ReadInfo.
    DC_FUNCTION(0x139890, "LoadPackData3__10CCharacterFPUiPcP14CDataAlloc2<1>iP14CDataAlloc2<1>ii", void, CCharacter_LoadPackData3, (int self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        ReadInfo(self, a1, a2, a3, a3, a3, a4, a5, a7, a6);
    }

    // CActionSeq::Play(): it calls DeleteSeq, sceVu0CopyVector, sceVu0SubVector, sceVu0ScaleVector, sceVu0AddVector,
    // AngleInterpolate, AngleCmp, atan2f and others.
    DC_FUNCTION(0x1554a0, "Play__10CActionSeqFv", void, CActionSeq_Play, (Pointer<CActionSeq> self))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        if (!self->moveHead && !self->motionHead && !self->animeHead)
            return;
        for (;;)
        {
            Pointer<ActSeq> moveHead = self->moveHead;
            if (!moveHead)
                break;
            loopTurned();
            int kind = moveHead->kind;
            if (kind == 2)
            {
                self->moveFrame++;
                if (self->moveFrame >= moveHead->frames)
                {
                    sceVu0CopyVector(int(AddressOf(self, gap008[8]).address), int(AddressOf(moveHead, params[0]).address));
                    sceVu0CopyVector(int(AddressOf(self, gap008[24]).address), int(AddressOf(moveHead, params[0]).address));
                    self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                    self->moveFrame = 0;
                }
                else
                {
                    sceVu0SubVector(frame + 0x50, int(AddressOf(moveHead, params[0]).address), int(AddressOf(self, gap008[24]).address));
                    sceVu0ScaleVector(frame + 0x50, frame + 0x50, Float(self->moveFrame) / Float(moveHead->frames));
                    sceVu0AddVector(int(AddressOf(self, gap008[8]).address), int(AddressOf(self, gap008[24]).address), frame + 0x50);
                }
                break;
            }
            if (kind == 8)
            {
                if (!self->rotDone)
                    break;
                self->rotMode = 0;
                self->rotDone = 0;
                self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                break;
            }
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
                                                break;
                                            if (self->motionTrigger)
                                            {
                                                self->motionHead = Pointer<ActSeq>(DeleteSeq(self->motionHead));
                                                if (!self->motionHead)
                                                    self->motionTail = nullptr;
                                            }
                                            if (self->motionHead)
                                            {
                                                self->motionTrigger = 1;
                                                self->motionTriggerWait = moveHead->frames;
                                            }
                                            self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                                        }
                                        else
                                        {
                                            self->animeTrigger = 1;
                                            self->animeTriggerWait = moveHead->frames;
                                            self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                                        }
                                    }
                                    else
                                    {
                                        sceVu0CopyVector(int(AddressOf(self, gap008[8]).address), int(AddressOf(moveHead, params[0]).address));
                                        sceVu0CopyVector(int(AddressOf(self, gap008[24]).address), int(AddressOf(moveHead, params[0]).address));
                                        self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                                        self->moveFrame = 0;
                                    }
                                }
                                else
                                {
                                    sceVu0CopyVector(int(AddressOf(self, rotX).address), int(AddressOf(moveHead, params[0]).address));
                                    sceVu0CopyVector(int(AddressOf(self, rotX).address), int(AddressOf(moveHead, params[0]).address));
                                    self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                                    self->moveFrame = 0;
                                }
                            }
                            else
                            {
                                self->rotMode = 1;
                                self->rotDone = 0;
                                sceVu0CopyVector(int(AddressOf(self, gap064[12]).address), int(AddressOf(moveHead, params[0]).address));
                                self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                            }
                        }
                        else
                        {
                            self->rotMode = 3;
                            self->rotDone = 0;
                            sceVu0CopyVector(int(AddressOf(self, gap064[12]).address), int(AddressOf(moveHead, params[0]).address));
                            self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                        }
                    }
                    else
                    {
                        self->rotDelay = moveHead->frames;
                        self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                    }
                }
                else
                {
                    self->rotMode = 2;
                    self->rotDone = 0;
                    sceVu0CopyVector(int(AddressOf(self, gap064[12]).address), int(AddressOf(moveHead, params[0]).address));
                    self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                }
            }
            else
            {
                self->rotMode = 0;
                self->rotDone = 0;
                self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
            }
        }
        if (!self->moveHead)
            self->moveTail = nullptr;
        for (;;)
        {
            Pointer<ActSeq> rotQueue = self->rotQueue;
            if (!rotQueue)
                break;
            loopTurned();
            if (rotQueue->kind != 10)
            {
                self->rotFrame++;
                if (self->rotFrame >= rotQueue->frames)
                {
                    sceVu0CopyVector(int(AddressOf(self, rotX).address), int(AddressOf(rotQueue, params[0]).address));
                    sceVu0CopyVector(int(AddressOf(self, gap09C[4]).address), int(AddressOf(rotQueue, params[0]).address));
                    self->rotQueue = Pointer<ActSeq>(DeleteSeq(rotQueue));
                    self->rotFrame = 0;
                }
                else
                {
                    sceVu0SubVector(frame + 0x60, int(AddressOf(rotQueue, params[0]).address), int(AddressOf(self, gap09C[4]).address));
                    sceVu0ScaleVector(frame + 0x60, frame + 0x60, Float(self->rotFrame) / Float(rotQueue->frames));
                    sceVu0AddVector(int(AddressOf(self, rotX).address), int(AddressOf(self, gap09C[4]).address), frame + 0x60);
                }
                break;
            }
            sceVu0CopyVector(int(AddressOf(self, rotX).address), int(AddressOf(rotQueue, params[0]).address));
            sceVu0CopyVector(int(AddressOf(self, gap09C[4]).address), int(AddressOf(rotQueue, params[0]).address));
            self->rotQueue = Pointer<ActSeq>(DeleteSeq(rotQueue));
            self->rotFrame = 0;
        }
        if (self->rotMode && !self->rotDelay)
        {
            *Pointer<Quad>(vector.address) = *Pointer<Quad>(0x2540b0);
            if (self->rotMode == 1)
                sceVu0SubVector(vector.address, int(AddressOf(self, gap064[12]).address), int(AddressOf(self, gap008[8]).address));
            if (self->rotMode == 4)
                sceVu0CopyVector(vector.address, int(AddressOf(self, gap064[12]).address));
            if (self->rotMode == 2)
                sceVu0SubVector(vector.address, int(AddressOf(self, gap008[8]).address), int(AddressOf(self, gap008[24]).address));
            if (self->rotMode == 3)
            {
                Float angleInterpolate = AngleInterpolate(self->rotY, self->rotTargetY, self->rotSpeed, 0);
                self->rotY = angleInterpolate;
                if (!AngleCmp(angleInterpolate, self->rotTargetY, 0.001f))
                    self->rotDone = 1;
            }
            else
            {
                Float x4 = vector->x;
                if (0.0f == x4 && 0.0f == vector->z)
                    self->rotDone = 1;
                else
                {
                    Float atan2f2 = atan2f(x4, vector->z);
                    Float angleInterpolate = AngleInterpolate(self->rotY, atan2f2, self->rotSpeed, 0);
                    self->rotY = angleInterpolate;
                    if (!AngleCmp(angleInterpolate, atan2f2, 0.001f))
                        self->rotDone = 1;
                }
            }
        }
        self->rotDelay--;
        if (self->rotDelay < 0)
            self->rotDelay = 0;
        int chara2 = self->chara.address;
        if (chara2)
        {
            Float nowTime = CCharacter_GetNowTime(chara2);
            Pointer<ActSeq> motionHead = self->motionHead;
            if (motionHead)
            {
                int params = motionHead->params[0].bits;
                Pointer<CCharacter> chara3 = self->chara;
                if (params == chara3->motionNo)
                {
                    Pointer<MotionInfo> motionInfo(CCharacter_GetMotionInfo(chara3, params));
                    if (motionInfo && self->motionHead->params[1].bits == 7)
                    {
                        Float f2 = Float(motionInfo->endFrame);
                        if (f2 > nowTime && Float(motionInfo->startFrame) < nowTime && f2 - motionInfo->step - 0.01f <= nowTime)
                        {
                            Pointer<CCharacter> chara4 = self->chara;
                            Pointer<MotionSlot> motionParam(CCharacter_GetMotionParam(chara4, chara4->motionNo, frame + 0x9c, 0, 0, 0));
                            if (motionParam)
                                motionParam->state.time = Float(fptosi(0.999f + motionParam->state.time));
                            self->motionHead = Pointer<ActSeq>(DeleteSeq(self->motionHead));
                            if (!self->motionHead)
                                self->motionTail = nullptr;
                        }
                    }
                }
            }
        }
        if (self->motionTrigger && self->motionTriggerWait <= 0)
        {
            Pointer<ActSeq> motionHead = self->motionHead;
            if (motionHead)
            {
                Pointer<CCharacter> chara3 = self->chara;
                if (chara3)
                {
                    int n = 0;
                    int params = motionHead->params[1].bits;
                    if (params == 7 || params == 6)
                        n = 2;
                    int params2 = motionHead->params[0].bits;
                    if (chara3->motionNo != params2)
                        n = n | motionHead->params[3].bits;
                    chara3->motionNo = params2;
                    chara3->motionFlags = n;
                    chara3->motionOverride = -1.0f;
                    self->chara->motionOverride = motionHead->params[2];
                }
            }
        }
        if (self->animeTrigger && self->animeTriggerWait <= 0 && self->chara)
        {
            int n = 0;
            for (;;)
            {
                Pointer<ActSeq> animeHead = self->animeHead;
                if (!animeHead)
                    break;
                loopTurned();
                if (animeHead->kind != 15)
                    self->animeHead = Pointer<ActSeq>(DeleteSeq(animeHead));
                else
                {
                    int frames = animeHead->frames;
                    if (!frames)
                    {
                        if (animeHead->params[0].bits == 0xffffffff && !animeHead->params[1].bits)
                            CCharacter_ClearTexAnime(self->chara);
                        if (animeHead->params[1].bits)
                            CCharacter_TexAnimeOn(self->chara, animeHead->params[0].bits);
                        else
                            CCharacter_TexAnimeOff(self->chara, animeHead->params[0].bits);
                        self->animeHead = Pointer<ActSeq>(DeleteSeq(animeHead));
                        self->animeFrame = 0;
                        continue;
                    }
                    if (self->animeFrame >= frames)
                    {
                        if (animeHead->params[2].bits)
                            CCharacter_TexAnimeOff(self->chara, animeHead->params[0].bits);
                        self->animeHead = Pointer<ActSeq>(DeleteSeq(animeHead));
                        self->animeFrame = 0;
                        continue;
                    }
                    if (animeHead->params[0].bits == 0xffffffff && !animeHead->params[1].bits)
                        CCharacter_ClearTexAnime(self->chara);
                    if (animeHead->params[1].bits)
                        CCharacter_TexAnimeOn(self->chara, animeHead->params[0].bits);
                    else
                        CCharacter_TexAnimeOff(self->chara, animeHead->params[0].bits);
                    n = 1;
                }
                if (n)
                    break;
            }
            self->animeFrame++;
            if (!self->animeHead)
            {
                self->animeTail = nullptr;
                self->animeTrigger = 0;
            }
        }
        self->motionTriggerWait--;
        if (self->motionTriggerWait < 0)
            self->motionTriggerWait = 0;
        self->animeTriggerWait--;
        if (self->animeTriggerWait < 0)
            self->animeTriggerWait = 0;
        Pointer<CCharacter> chara3 = self->chara;
        if (!chara3)
            return;
        callAt<void>(chara3->vtable->setPositionPtr, int(chara3.address), int(AddressOf(self, gap008[8]).address));
        vector2->x = self->rotX;
        vector2->y = self->rotY;
        vector2->z = self->rotZ;
        vector2->w = 0.0f;
        Float f2 = vector2->y / 6.2831855f;
        fptosi(f2);
        Float f3 = Float(fptosi(f2));
        Float f4 = vector2->y - 3.1415927f * (2.0f * f3);
        vector2->y = f4;
        if (f4 > 3.1415927f)
            vector2->y -= 6.2831855f;
        Float y4 = vector2->y;
        if (y4 < -3.1415927f)
            vector2->y = y4 + 6.2831855f;
        Pointer<CCharacter> chara4 = self->chara;
        callAt<void>(chara4->vtable->setRotationPtr, int(chara4.address), int(vector2.address), Float(f2));
    }

    // CVisualPolyVu1::__as(const CVisualPolyVu1 &): it calls CVisualVu1::__as.
    DC_FUNCTION(0x143360, "__as__14CVisualPolyVu1FRC14CVisualPolyVu1", void, CVisualPolyVu1_assign, (int self, int a1))
    {
        CVisualVu1_assign(self, a1);
    }

    // CVisualVu1::__as(const CVisualVu1 &): it calls CVisual::__as.
    DC_FUNCTION(0x143390, "__as__10CVisualVu1FRC10CVisualVu1", void, CVisualVu1_assign, (Pointer<CVisualVu1> self, Pointer<CVisualVu1> a1))
    {
        CVisual_assign(self, a1);
        self->word10 = a1->word10;
        self->word14 = a1->word14;
        self->vuData = a1->vuData;
        self->vuDataSize = a1->vuDataSize;
    }

    // CVisual::__as(const CVisual &): a leaf (no calls).
    DC_FUNCTION(0x1433f0, "__as__7CVisualFRC7CVisual", void, CVisual_assign, (Pointer<CVisual> self, Pointer<CVisual> a1))
    {
        self->word00 = a1->word00;
        self->word04 = a1->word04;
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
    DC_FUNCTION(0x143620, "__ct__13CTextureAnimeFv", void, CTextureAnime_construct, (int self))
    {
        CTextureAnime_construct2(self, 0, 0);
    }
}
