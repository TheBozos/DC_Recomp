// CCharacter (0x1390b0..): accessors, and its frame's steps (Step, ShadowStep, ClothStep; world.h: charaStepHold).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void CCharacter::GetPosition(float *out): + 0x10, as sceVu0CopyVector.
    DC_FUNCTION(0x1390b0, "GetPosition__10CCharacterFPf", void, CCharacter_GetPosition, (Pointer<CCharacter> self, Pointer<Float> out))
    {
        sceVu0CopyVector(out, AddressOf(self, posX));
    }

    // void CCharacter::TextureAnime(int frame): the texture animation at + 0xDC (guest code).
    DC_FUNCTION(0x138050, "TextureAnime__10CCharacterFi", void, CCharacter_TextureAnime, (Pointer<CCharacter> self, int frame2))
    {
        CTextureAnime_TexAnime(AddressOf(self, texAnime), frame2);
    }

    // bool CNPCharacter::CheckDraw(): drawn when it is on (+ 0x146C) and shown (+ 0xBC) and its fade (+ 0xCEC) is
    // above 0. v0 cleared whole when not (f0 0 and f1 the fade, FCR31.C the compare, once it gets there).
    DC_FUNCTION(0x156670, "CheckDraw__12CNPCharacterFv", int, CNPCharacter_CheckDraw, (Pointer<CNPCharacter> self))
    {
        if (!self->on)
            return 0;
        if (!self->rootFrame)
            return 0;
        if (self->fade <= 0.0f)
            return 0;
        return 1;
    }

    // void CNPCharacter::ShadowStep(): CCharacter's (guest code) when it is on (+ 0x146C), shown (+ 0xBC) and has a
    // shadow (+ 0x1474). v1 the last flag read.
    DC_FUNCTION(0x1560f0, "ShadowStep__12CNPCharacterFv", void, CNPCharacter_ShadowStep, (Pointer<CNPCharacter> self))
    {
        bool c = true;
        if (!self->on)
            c = false;
        else if (!self->rootFrame)
            c = false;
        else if (!self->shown)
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
    DC_FUNCTION(0x1383b0, "GetMotionParam__10CCharacterFiPiPiPiPi", Pointer<MotionSlot>, CCharacter_GetMotionParam, (Pointer<CCharacter> self, int frame2, Pointer<int> offset2, Pointer<int> start, Pointer<int> end, Pointer<int> index))
    {
        int n = -1;
        int n2 = 0;
        for (int motionType = 0; turn(motionType < 8); motionType++)
        {
            Pointer<MotionSlot> motionType2 = self->motionTypes[motionType];
            if (motionType2)
            {
                int motionKeyStart = self->motionKeyStart[motionType];
                if (frame2 >= motionKeyStart && frame2 < self->motionKeyEnd[motionType])
                {
                    n = frame2 - motionKeyStart;
                    n2 = motionType2.address;
                    if (start)
                        *start = motionKeyStart;
                    if (end)
                        *end = self->motionKeyEnd[motionType];
                    if (index)
                        *index = motionType;
                    break;
                }
            }
        }
        if (n < 0)
            return nullptr;
        *offset2 = n;
        return Pointer<MotionSlot>(n2);
    }

    // void CCharacter::FootSoundEnable(int on): + 0xDDC.
    DC_FUNCTION(0x138220, "FootSoundEnable__10CCharacterFi", void, CCharacter_FootSoundEnable, (Pointer<CCharacter> self, int on))
    {
        self->footSoundOn = on;
    }

    // void CCharacter::SetPosition(float x, float y, float z): its own (0x156CD0), then its two frames' (+ 0xBC,
    // + 0xC0, CFrame::SetPosition, when there). s0 this, f22 f21 f20 x y z.
    DC_FUNCTION(0x138fb0, "SetPosition__10CCharacterFfff", void, CCharacter_SetPosition3, (Pointer<CCharacter> self, Float x, Float y, Float z))
    {
        CObject_SetPosition3(self, x, y, z);
        Pointer<CFrame> rootFrame = self->rootFrame;
        if (rootFrame)
            CFrame_SetPosition2(rootFrame, x, y, z);
        Pointer<CFrame> partFrame = self->partFrame;
        if (partFrame)
            CFrame_SetPosition2(partFrame, x, y, z);
    }

    // void CCharacter::GetWorldPosition(float *out): its position from its virtual (vtable + 0xA0: GetPosition),
    // w 1, then through its frame's (+ 0xBC, + 0x110, when there) CFrame::GetWorldPosition. s1 this, s0 out; t9 the
    // virtual.
    DC_FUNCTION(0x139040, "GetWorldPosition__10CCharacterFPf", void, CCharacter_GetWorldPosition, (Pointer<CCharacter> self, Pointer<Float> out))
    {
        self->vtable->getPositionPtr(self, out);
        out[3] = 1.0f;
        Pointer<CFrame> parent = self->rootFrame->parent;
        if (!parent)
            return;
        CFrame_GetWorldPosition(parent, out, out);
    }

    // void CCharacter::Step(): a character's frame: its motion, place, shadow and cloth, unless held (charaStepHold).
    DC_FUNCTION(0x138530, "Step__10CCharacterFv", void, CCharacter_Step, (Pointer<CCharacter> self))
    {
        Frame<0x60> frame;
        Pointer<CharacterStepFrame> characterStepFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0x40);
        self->motionState = 0;
        if (int(self->motionNo) >= 0)
        {
            characterStepFrame->motionIndex = -1;
            Pointer<MotionSlot> motionParam = CCharacter_GetMotionParam(self, self->motionNo, AddressOf(characterStepFrame, motionIndex), 0, 0, AddressOf(characterStepFrame, motionSlot));
            if (motionParam && motionParam->motionInfo)
            {
                Float time = motionParam->state.time;
                self->motionState = 2;
                Pointer<MotionInfo> motionInfo = motionParam->motionInfo;
                int motionIndex = characterStepFrame->motionIndex;
                if (int((motionInfo + motionIndex).address) && time >= Float(motionInfo[motionIndex].startFrame))
                {
                    Float endFrame = Float(motionInfo[motionIndex].endFrame);
                    if (time <= endFrame && endFrame - motionInfo[motionIndex].step - 0.01f <= time)
                        self->motionState = 3;
                }
                motionParam->state.motion = characterStepFrame->motionIndex;
                if (motionParam->state.motion != motionParam->state.motionPlaying)
                {
                    int motionNo = self->motionNo;
                    if (motionNo != 1 && motionNo != 2)
                    {
                        motionParam->state.nextKey = motionParam->motionInfo[int(characterStepFrame->motionIndex)].startFrame;
                        self->motionState = 1;
                    }
                    else
                    {
                        motionParam->state.nextKey = NextMotionTime_GET_EX(motionParam->motionInfo, AddressOf(motionParam, state));
                        motionParam->state.nextKey += 2;
                    }
                }
                int motionIndex2 = characterStepFrame->motionIndex;
                Pointer<MotionInfo> motionInfo2 = motionParam->motionInfo;
                Float step = motionInfo2[motionIndex2].step;
                Float blendStep = motionParam->state.blendStep;
                Float motionOverride = self->motionOverride;
                if (motionOverride > 0.0f)
                    motionInfo2[motionIndex2].step = motionOverride;
                if (self->motionFlags & 1 || world().charaStepHold)
                {
                    motionParam->motionInfo[int(characterStepFrame->motionIndex)].step = 0.0f;
                    motionParam->state.blendStep = 0.0f;
                }
                if (self->motionFlags & 2)
                {
                    int motionIndex3 = characterStepFrame->motionIndex;
                    Pointer<MotionInfo> motionInfo3 = motionParam->motionInfo;
                    if (0.01f + (motionParam->state.time + step) >= Float(motionInfo3[motionIndex3].endFrame))
                        motionInfo3[motionIndex3].step = 0.0f;
                }
                if (self->motionFlags & 4)
                {
                    motionParam->state.blendStep = 1.0f;
                    motionParam->state.key = motionParam->motionInfo[int(characterStepFrame->motionIndex)].startFrame;
                    motionParam->state.nextKey = motionParam->motionInfo[int(characterStepFrame->motionIndex)].startFrame;
                    motionParam->state.time = Float(motionParam->motionInfo[int(characterStepFrame->motionIndex)].startFrame);
                }
                self->motionFlags &= -5;
                SetMotionEX(self->rootFrame, motionParam, motionParam->motionInfo, AddressOf(motionParam, state), motionParam->frameInf);
                Pointer<MotionInfo> motionInfo3 = motionParam->motionInfo;
                if (motionInfo3)
                {
                    motionInfo3[int(characterStepFrame->motionIndex)].step = step;
                    motionParam->state.blendStep = blendStep;
                }
                if (self->lightDim)
                {
                    Float lightScale = self->lightScale - 0.08f;
                    self->lightScale = lightScale;
                    Float lightScaleMin = self->lightScaleMin;
                    if (lightScale < lightScaleMin)
                        self->lightScale = lightScaleMin;
                }
                else
                {
                    Float lightScale = self->lightScale + 0.08f;
                    self->lightScale = lightScale;
                    if (lightScale > 1.0f)
                        self->lightScale = 1.0f;
                }
                int tintTarget = self->tintTarget;
                if (tintTarget >= 0 && tintTarget < 2)
                {
                    for (int i = 0; turn(i < 3); i++)
                    {
                        if (self->tintColors[i + self->tintTarget * 4] > self->tint[i])
                        {
                            self->tint[i] += 10.0f;
                            Float tintColors = self->tintColors[i + self->tintTarget * 4];
                            if (tintColors < self->tint[i])
                                self->tint[i] = tintColors;
                        }
                        Float tint = self->tint[i];
                        if (self->tintColors[i + self->tintTarget * 4] < tint)
                        {
                            self->tint[i] = tint - 10.0f;
                            Float tintColors = self->tintColors[i + self->tintTarget * 4];
                            if (tintColors > self->tint[i])
                                self->tint[i] = tintColors;
                        }
                    }
                }
                else
                {
                    for (int i = 0; turn(i < 3); i++)
                    {
                        Float tint = self->tint[i] - 10.0f;
                        self->tint[i] = tint;
                        if (tint < 0.0f)
                            self->tint[i] = 0.0f;
                    }
                }
                Float time2 = motionParam->state.time;
                self->vtable->getWorldPosition(self, out);
                Float f = time - time2;
                Float f2;
                if (f < 0.0f)
                    f2 = -f;
                else
                    f2 = f;
                if (f2 < 1.0f)
                {
                    for (int footSound = 0; footSound < 6 && self->footSoundOn; footSound++)
                    {
                        int footSoundId = self->footSoundId;
                        if (footSoundId < 0 || self->footSoundWait)
                            break;
                        loopTurned();
                        Float f3 = Float(self->footSounds[footSound].frame);
                        if (f3 >= 0.0f && self->footSounds[footSound].motion == characterStepFrame->motionSlot && f3 >= time && f3 < time2)
                        {
                            SndPlayFootSound(footSoundId, self->footSounds[footSound].foot, out);
                            self->footSoundWait = 5;
                        }
                    }
                }
                if (f < 0.0f)
                    f = -f;
                if (f < 1.0f)
                {
                    for (int event2 = 0; turn(event2 < 32 && self->eventsOn); event2++)
                    {
                        Float f3 = Float(self->events[event2].frame);
                        if (f3 >= 0.0f && self->events[event2].motion == characterStepFrame->motionSlot && f3 >= time && f3 < time2)
                        {
                            int kind = self->events[event2].kind;
                            if (kind == 1)
                                SndSePlay(self->events[event2].sound, -1, 0);
                            else if (!kind && self->footSoundOn)
                                SndPlayFootSound(self->footSoundId, self->events[event2].sound, out);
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
        for (int motionType = 0; turn(motionType < 8); motionType++)
        {
            Pointer<MotionSlot> motionTypes = self->motionTypes[motionType];
            if (motionTypes)
            {
                int motionKeyStart = self->motionKeyStart[motionType];
                if (motionNo >= motionKeyStart && motionNo < self->motionKeyEnd[motionType])
                {
                    n = motionNo - motionKeyStart;
                    shadowMotionTypes = self->shadowMotionTypes[motionType];
                    motionSlot = motionTypes;
                }
            }
        }
        if (!shadowMotionTypes)
            return;
        if (n < 0)
            return;
        Pointer<MotionInfo> motionInfo = motionSlot->motionInfo;
        if (!motionInfo)
            return;
        Pointer<MotionInfo> motionInfo2 = shadowMotionTypes->motionInfo;
        if (!motionInfo2)
            return;
        Float step = motionInfo[n].step;
        if (self->motionFlags & 1 || world().charaStepHold)
            motionInfo2[n].step = 0.0f;
        if (self->motionFlags & 2)
        {
            Pointer<MotionInfo> motionInfo3 = shadowMotionTypes->motionInfo;
            if (0.001f + (shadowMotionTypes->state.time + step) >= Float(motionInfo3[n].endFrame))
                motionInfo3[n].step = 0.0f;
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
        shadowMotionTypes->motionInfo[n].step = step;
    }

    // void CCharacter::ClothStep(int): its cloth stepped.
    DC_FUNCTION(0x138e50, "ClothStep__10CCharacterFi", void, CCharacter_ClothStep, (Pointer<CCharacter> self, int a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> out(frame + 0x40);
        if (world().charaStepHold)
            return;
        sceVu0CopyVector(out, AddressOf(self, posX));
        Pointer<CFrame> rootFrame = self->rootFrame;
        if (rootFrame)
        {
            CFrame_SetPosition2(rootFrame, self->posX, self->posY, self->posZ);
            CFrame_SetRotation(self->rootFrame, self->rotX, self->rotY, self->rotZ);
            Pointer<CFrame> parent = self->rootFrame->parent;
            if (parent)
            {
                self->posW = 1.0f;
                CFrame_GetWorldPosition(parent, out, AddressOf(self, posX));
            }
        }
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<CCloth> clothSlots = Element(CCharacter, clothSlots, int((self->cloths + i).address));
            if (clothSlots)
            {
                clothSlots->wind = Pointer<CWind>(self->clothWind);
                Element(CCharacter, clothSlots, int((self->cloths + i).address))->floorY = out->y;
                CCloth_Step(self->cloths[i], a1);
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
        game_construct_array(AddressOf(self, gap420[0]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(self, gap420[1024]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(self, pointLights[0]), 0x156b60, 0, 48, 2);
        self->vtable->initialize(self);
    }

    // void CCharacter::Initialize(): a character reset: its frames, motions, events, lights, foot sounds and texture
    // animations.
    DC_FUNCTION(0x1399d0, "Initialize__10CCharacterFv", int, CCharacter_Initialize, (Pointer<CCharacter> self))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        CObject_Initialize(self, 1.0f);
        self->rootFrame = nullptr;
        self->motionNo = 0;
        self->partFrame = nullptr;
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
        copyBlock(AddressOf(self, gap35C[4]), AddressOf(self, gap2D4[12]), 128, 32);
        self->shadowMotion0Data = 0;
        self->motionFlags = 0;
        self->cloths = AddressOf(self, clothSlots[0]).as<int>();
        for (int i = 0; turn(i < 4); i++)
            self->cloths[i] = 0;
        self->clothWind = 0;
        for (int motionType = 0; turn(motionType < 8); motionType++)
        {
            self->motionTypes[motionType] = nullptr;
            self->shadowMotionTypes[motionType] = nullptr;
            self->motionKeyStart[motionType] = -1;
            self->motionKeyEnd[motionType] = -1;
            int n = self.address + (motionType << 7);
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
        copyBytes(vector, 0x250f50, 16);
        for (int i = 0; turn(i < 2); i++)
            sceVu0CopyVector(self.address + (i << 4) + 3248, vector);
        sceVu0CopyVector(AddressOf(self, tint[0]), vector);
        self->motionTypes[0] = AddressOf(self, gap2D4[12]).as<MotionSlot>();
        self->shadowMotionTypes[0] = AddressOf(self, gap35C[4]).as<MotionSlot>();
        self->motionKeyStart[0] = 0;
        self->motionKeyEnd[0] = 256;
        for (int i = 0; turn(i < 16); i++)
        {
            self->slots1068[i].time = -1.0f;
            self->slots1068[i].id = -1;
            self->slots1068[i].word0C = 0;
        }
        for (int footSound = 0; turn(footSound < 6); footSound++)
        {
            self->footSounds[footSound].foot = -1;
            self->footSounds[footSound].frame = -1;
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
        Pointer<FVector> color2(frame + 0x90);
        Pointer<FVector> color3(frame + 0xa0);
        Pointer<FMatrix> light2(frame + 0xb0);
        Pointer<FMatrix> color4(frame + 0xf0);
        Pointer<FMatrix> color5(frame + 0x130);
        Pointer<FMatrix> light3(frame + 0x170);
        Pointer<FVector> out(frame + 0x1b0);
        Pointer<FVector> delta(frame + 0x1c0);
        Pointer<CFrame> rootFrame = self->rootFrame;
        if (rootFrame)
        {
            CFrame_SetPosition2(rootFrame, self->posX, self->posY, self->posZ);
            CFrame_SetRotation(self->rootFrame, self->rotX, self->rotY, self->rotZ);
            CFrame_SetScale2(self->rootFrame, self->scaleX, self->scaleY, self->scaleZ);
        }
        int flag = 1;
        if (self->lightScale >= 1.0f)
            flag = 0;
        int n = flag & 255;
        MGGetAmbient(color2);
        MGGetPLight(light2, color4);
        sceVu0CopyMatrix(color5, color4);
        sceVu0CopyMatrix(light3, light2);
        sceVu0CopyVector(color3, color2);
        int i = 3;
        for (int pointLight2 = 0; turn(pointLight2 < 2); pointLight2++)
        {
            if (0.0f != titleLightSet->dirX[i + 92] || 0.0f != titleLightSet->dirY[i + 92] || 0.0f != titleLightSet->dirZ[i + 92])
                break;
            if (self->pointLights[pointLight2].active)
            {
                self->vtable->getPositionPtr(self, out);
                sceVu0SubVector(delta, AddressOf(self, pointLights[pointLight2]), out);
                Float distVector = DistVector(delta);
                if (distVector <= self->pointLights[pointLight2].farDist)
                {
                    sceVu0Normalize(delta, delta);
                    titleLightSet->dirX[i + 44] = delta->x;
                    titleLightSet->dirY[i + 44] = delta->y;
                    titleLightSet->dirZ[i + 44] = delta->z;
                    Float farDist = 1.0f;
                    Float nearDist = self->pointLights[pointLight2].nearDist;
                    if (distVector > nearDist)
                        farDist = 1.0f - (distVector - nearDist) / (self->pointLights[pointLight2].farDist - nearDist);
                    titleLightSet->colours[i + 11].x = self->pointLights[pointLight2].colorR * farDist;
                    titleLightSet->colours[i + 11].y = self->pointLights[pointLight2].colorG * farDist;
                    titleLightSet->colours[i + 11].z = self->pointLights[pointLight2].colorB * farDist;
                    titleLightSet->colours[i + 11].w = self->pointLights[pointLight2].colorA;
                    i--;
                    if (i < 3)
                        break;
                }
            }
        }
        if (n)
        {
            sceVu0ScaleVectorXYZ(color2, color2, self->lightScale);
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                int n2 = int(AddressOf(titleLightSet, dirX[i2 * 4]).address) + 240;
                sceVu0ScaleVectorXYZ(n2, n2, self->lightScale);
            }
        }
        color2->x += self->ambientAddR + self->tint[0];
        color2->y += self->ambientAddG + self->tint[1];
        color2->z += self->ambientAddB + self->tint[2];
        Float ambientAlpha = self->ambientAlpha;
        if (ambientAlpha >= 0.0f)
            color2->w = ambientAlpha;
        MGSetAmbient(color2);
        MGSetPLight(light2, color4);
        MGDraw(self->rootFrame);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
            {
                MGSetAmbient(color3);
                MGSetPLight(light3, color5);
                return;
            }
            loopTurned();
            Pointer<CCloth> cloth(self->cloths[i2]);
            if (cloth)
                CCloth_Draw(cloth);
            i2++;
        }
    }

    // void CCharacter::SetFootSound(float, float, int): a foot sound set on the motion's frames.
    DC_FUNCTION(0x1380e0, "SetFootSound__10CCharacterFffi", void, CCharacter_SetFootSound, (Pointer<CCharacter> self, Float frame2, Float frame3, int motion2))
    {
        for (int footSound = 0; turn(footSound < 6); footSound++)
        {
            if (Float(self->footSounds[footSound].frame) < 0.0f)
            {
                self->footSounds[footSound].frame = fptosi(frame2);
                self->footSounds[footSound].foot = 0;
                self->footSounds[footSound].motion = motion2;
                break;
            }
        }
        for (int footSound = 0; turn(footSound < 6); footSound++)
        {
            if (Float(self->footSounds[footSound].frame) < 0.0f)
            {
                self->footSounds[footSound].frame = fptosi(frame3);
                self->footSounds[footSound].foot = 1;
                self->footSounds[footSound].motion = motion2;
                return;
            }
        }
    }

    // void CCharacter::SetRotation(float, float, float): the rotation set on the character and its frame.
    DC_FUNCTION(0x139150, "SetRotation__10CCharacterFfff", void, CCharacter_SetRotation3, (Pointer<CCharacter> self, Float x, Float y, Float z))
    {
        CObject_SetRotation3(self, x, y, z);
        Pointer<CFrame> rootFrame = self->rootFrame;
        if (rootFrame)
            CFrame_SetRotation(rootFrame, x, y, z);
        Pointer<CFrame> partFrame = self->partFrame;
        if (partFrame)
            CFrame_SetRotation(partFrame, x, y, z);
    }

    // void CCharacter::SetScale(float, float, float): the scale set on the character and its frame.
    DC_FUNCTION(0x139250, "SetScale__10CCharacterFfff", void, CCharacter_SetScale2, (Pointer<CCharacter> self, Float x, Float y, Float z))
    {
        CObject_SetScale2(self, x, y, z);
        Pointer<CFrame> rootFrame = self->rootFrame;
        if (rootFrame)
            CFrame_SetScale2(rootFrame, x, y, z);
        Pointer<CFrame> partFrame = self->partFrame;
        if (partFrame)
            CFrame_SetScale2(partFrame, x, y, z);
    }

    // void CCharacter::ClearEvent(int): an event slot (or all of them) cleared.
    DC_FUNCTION(0x138300, "ClearEvent__10CCharacterFi", void, CCharacter_ClearEvent, (Pointer<CCharacter> self, int motion2))
    {
        for (int event2 = 0; turn(event2 < 32); event2++)
        {
            if (motion2 < 0 || self->events[event2].motion == motion2)
            {
                self->events[event2].sound = -1;
                self->events[event2].frame = -1;
                self->events[event2].word10 = 0;
            }
        }
    }

    // void CCharacter::ClearPointLight(): the point lights cleared.
    DC_FUNCTION(0x137ea0, "ClearPointLight__10CCharacterFv", void, CCharacter_ClearPointLight, (Pointer<CCharacter> self))
    {
        for (int pointLight2 = 0; turn(pointLight2 < 2); pointLight2++)
        {
            self->pointLights[pointLight2].active = 0;
            self->pointLights[pointLight2].positionW = Float(-1.0f).bits;
        }
    }

    // CNPCharacter::CNPCharacter(): a villager set up (CCharacter's), then its own fields and vtable.
    DC_FUNCTION(0x156a70, "__ct__12CNPCharacterFv", void, CNPCharacter_construct, (Pointer<CNPCharacter> self))
    {
        CObject_construct2(self, 1.0f);
        self->vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(self, gap0C8[20]), 0, 0);
        game_construct_array(AddressOf(self, gap0C8[856]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(self, gap0C8[1880]), 0x143610, 0, 128, 8);
        game_construct_array(AddressOf(self, gapCF0[16]), 0x156b60, 0, 48, 2);
        self->vtable->initialize(self);
        self->vtable = CNPCharacterVtable.as<CCharacterVtbl>();
        self->vtable->initialize(self);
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
        for (int seq = 0; turn(seq < 8); seq++)
            self->seqs[seq].kind = 0;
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
    DC_FUNCTION(0x157010, "__ct__7CObjectFf", void, CObject_construct2, (Pointer<CObject> self, Float mass))
    {
        self->vtable = CObjectVtable.address;
        CObject_Initialize(self, mass);
    }

    // void CCharacter::TexAnimeOn(int): its texture animation's slot started (CTextureAnime at + 0xDC). (The port's
    // probe hook (DC_PROBE_COPIES) wraps it and runs it as its original.)
    DC_FUNCTION(0x138080, "TexAnimeOn__10CCharacterFi", void, CCharacter_TexAnimeOn, (Pointer<CCharacter> self, int params))
    {
        CTextureAnime_Enable(AddressOf(self, texAnime), params);
    }

    // void CCharacter::TexAnimeOff(int): its texture animation's slot stopped. (The port's probe hook (DC_PROBE_COPIES)
    // wraps it and runs it as its original.)
    DC_FUNCTION(0x1380b0, "TexAnimeOff__10CCharacterFi", void, CCharacter_TexAnimeOff, (Pointer<CCharacter> self, int params))
    {
        CTextureAnime_Disable(AddressOf(self, texAnime), params);
    }

    // void CCharacter::ClearTexAnime(): every slot of its texture animation stopped. (The port's probe hook
    // (DC_PROBE_COPIES) wraps it and runs it as its original.)
    DC_FUNCTION(0x138020, "ClearTexAnime__10CCharacterFv", void, CCharacter_ClearTexAnime, (Pointer<CCharacter> self))
    {
        CTextureAnime_DisableAll(AddressOf(self, texAnime));
    }

    // zcross(float, float *, float *, float *): a leaf (no calls).
    DC_FUNCTION(0x1373e0, "zcross__FfPfPfPf", void, zcross, (Float z, Pointer<FVector> vector, Pointer<FVector> vector2, Pointer<FVector> vector3))
    {
        Float x = vector->x;
        Float z2 = vector->z;
        Float z3 = (z - z2) / (vector2->z - z2);
        vector3->x = x + z3 * (vector2->x - x);
        vector3->y = vector->y + z3 * (vector2->y - vector->y);
        vector3->z = z;
        vector3->w = 1.0f;
    }

    // scissior(float (*)[4], float (*)[4], float (*)[4], float): it calls zcross, printf.
    DC_FUNCTION(0x137440, "scissior__FPA4_fPA4_fPA4_ff", int, scissior, (Pointer<FMatrix> matrix, Pointer<FMatrix> matrix2, Pointer<FMatrix> matrix3, Float z))
    {
        Frame<0x110> frame;
        Pointer<ScissiorFrame> scissiorFrame(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x0);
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
            scissiorFrame->depthA[i9] = asFloat(*Pointer<uint32_t>(i9 * 16 + matrix2.address + 8)) - z;
            scissiorFrame->depthB[i9] = asFloat(*Pointer<uint32_t>(i9 * 16 + matrix3.address + 8)) - z;
            if (scissiorFrame->depthA[i9] <= 0.0f)
                i4++;
            else
                i2++;
            if (scissiorFrame->depthB[i9] <= 0.0f)
                i5++;
            else
                i3++;
        }
        Float depthA = scissiorFrame->depthA[1];
        Float depthA2 = scissiorFrame->depthA[0] * depthA;
        if (depthA2 < 0.0f)
            i6 = 1;
        Float depthA3 = scissiorFrame->depthA[2];
        Float f = depthA * depthA3;
        if (f < 0.0f)
            i6++;
        Float depthA4 = depthA3 * scissiorFrame->depthA[0];
        if (depthA4 < 0.0f)
            i6++;
        Float depthB = scissiorFrame->depthB[1];
        Float depthB2 = scissiorFrame->depthB[0] * depthB;
        if (depthB2 < 0.0f)
            i8 = 1;
        Float depthB3 = scissiorFrame->depthB[2];
        Float f2 = depthB * depthB3;
        if (f2 < 0.0f)
            i8++;
        Float depthB4 = depthB3 * scissiorFrame->depthB[0];
        if (depthB4 < 0.0f)
            i8++;
        Float f3 = scissiorFrame->depthA[0] * scissiorFrame->depthB[0];
        if (f3 < 0.0f)
            i7 = 1;
        Float f4 = depthA * depthB;
        if (f4 < 0.0f)
            i7++;
        Float f5 = depthA3 * depthB3;
        if (f5 < 0.0f)
            i7++;
        int n = i7 + (i6 + i8);
        int n2;
        if (!n)
        {
            for (int i10 = 0; turn(i10 < 5); i10++)
                *Pointer<Quad>(matrix.address + i10 * 16) = *matrix2.as<Quad>();
            n2 = 0;
        }
        else
        {
            if (n == 4 && !i7)
            {
                if (depthA2 < 0.0f)
                {
                    i = 1;
                    zcross(z, matrix2, AddressOf(matrix2, m10), matrix);
                }
                if (f < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m10), AddressOf(matrix2, m20), matrix.address + (n3 << 4));
                }
                if (depthA4 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m20), matrix2, matrix.address + (n3 << 4));
                }
                if (scissiorFrame->depthB[0] * depthB3 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, matrix3, AddressOf(matrix3, m20), matrix.address + (n3 << 4));
                }
                if (depthB3 * depthB < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix3, m20), AddressOf(matrix3, m10), matrix.address + (n3 << 4));
                }
                if (depthB * scissiorFrame->depthB[0] < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix3, m10), matrix3, matrix.address + (n3 << 4));
                }
            }
            else if (uint32_t(n - 3) < 2)
            {
                if (f3 < 0.0f)
                {
                    i = 1;
                    zcross(z, matrix2, matrix3, matrix);
                }
                if (depthA2 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, matrix2, AddressOf(matrix2, m10), matrix.address + (n3 << 4));
                }
                if (depthB2 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, matrix3, AddressOf(matrix3, m10), matrix.address + (n3 << 4));
                }
                if (f4 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m10), AddressOf(matrix3, m10), matrix.address + (n3 << 4));
                }
                if (f2 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix3, m10), AddressOf(matrix3, m20), matrix.address + (n3 << 4));
                }
                if (f < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m10), AddressOf(matrix2, m20), matrix.address + (n3 << 4));
                }
                if (f5 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m20), AddressOf(matrix3, m20), matrix.address + (n3 << 4));
                }
                if (depthA4 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m20), matrix2, matrix.address + (n3 << 4));
                }
                if (depthB4 < 0.0f)
                {
                    int n3 = i;
                    i++;
                    zcross(z, AddressOf(matrix3, m20), matrix3, matrix.address + (n3 << 4));
                }
            }
            else if (n == 5)
            {
                int i10 = 0;
                int flag = 0;
                if (f3 < 0.0f)
                {
                    i = 1;
                    zcross(z, matrix2, matrix3, matrix);
                }
                else if (f4 < 0.0f)
                {
                    i = 1;
                    zcross(z, AddressOf(matrix2, m10), AddressOf(matrix3, m10), matrix);
                    i10 = 1;
                }
                else if (f5 < 0.0f)
                {
                    i = 1;
                    zcross(z, AddressOf(matrix2, m20), AddressOf(matrix3, m20), matrix);
                    i10 = 2;
                }
                for (int i11 = 0; turn(i11 < 3); i11++)
                {
                    int n3 = i10 + 1;
                    if (n3 >= 3)
                        n3 = 0;
                    if (!flag)
                    {
                        values[52] = n3 << 2;
                        if (scissiorFrame->depthA[i10] * asFloat(*Pointer<uint32_t>(values[52] + values.address + 240)) < 0.0f)
                        {
                            int n4 = i;
                            i++;
                            zcross(z, matrix2.address + (i10 << 4), matrix2.address + (n3 << 4), matrix.address + (n4 << 4));
                            flag = 0;
                        }
                        if (scissiorFrame->depthB[i10] * asFloat(*Pointer<uint32_t>(values[52] + values.address + 256)) < 0.0f)
                        {
                            int n4 = i;
                            i++;
                            zcross(z, matrix3.address + (i10 << 4), matrix3.address + (n3 << 4), matrix.address + (n4 << 4));
                            flag = 1;
                        }
                    }
                    else
                    {
                        values[56] = n3 << 2;
                        if (scissiorFrame->depthB[i10] * asFloat(*Pointer<uint32_t>(values[56] + values.address + 256)) < 0.0f)
                        {
                            int n4 = i;
                            i++;
                            zcross(z, matrix3.address + (i10 << 4), matrix3.address + (n3 << 4), matrix.address + (n4 << 4));
                            flag = 1;
                        }
                        if (scissiorFrame->depthA[i10] * asFloat(*Pointer<uint32_t>(values[56] + values.address + 240)) < 0.0f)
                        {
                            int n4 = i;
                            i++;
                            zcross(z, matrix2.address + (i10 << 4), matrix2.address + (n3 << 4), matrix.address + (n4 << 4));
                            flag = 0;
                        }
                    }
                    i10++;
                    if (i10 >= 3)
                        i10 = 0;
                }
            }
            else
                printf(0x298f18 /* "%d*******\n" */, n, i4, i5, i6, i7, i8, i9);
            if (!i)
            {
                for (int i10 = 0; turn(i10 < 5); i10++)
                    *Pointer<Quad>(matrix.address + i10 * 16) = *matrix2.as<Quad>();
            }
            else
            {
                for (int i10 = i; turn(i10 < 5); i10++)
                    *Pointer<Quad>(matrix.address + i10 * 16) = *Pointer<Quad>(matrix.address + ((i10 - i) << 4));
            }
            n2 = i;
        }
        return n2;
    }

    // CVisualVu1::SetMDTDataAddress(unsigned int *): a leaf (no calls).
    DC_FUNCTION(0x137e80, "SetMDTDataAddress__10CVisualVu1FPUi", void, CVisualVu1_SetMDTDataAddress, (Pointer<CVisualVu1> self, Pointer<int> a1))
    {
    }

    // CVisualVu1::GetMDTDataAddress(): a leaf (no calls).
    DC_FUNCTION(0x137e90, "GetMDTDataAddress__10CVisualVu1Fv", int, CVisualVu1_GetMDTDataAddress, (Pointer<CVisualVu1> self))
    {
        return 0;
    }

    // CCharacter::SetPointLight(float *, float, float, float, float, float, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x137ee0, "SetPointLight__10CCharacterFPfffffff", int, CCharacter_SetPointLight, (Pointer<CCharacter> self, Pointer<Float> a1, Float nearDist, Float farDist, Float colorR, Float colorG, Float colorB, Float colorA))
    {
        for (int pointLight2 = 0; turn(pointLight2 < 2); pointLight2++)
        {
            if (!self->pointLights[pointLight2].active)
            {
                self->pointLights[pointLight2].active = 1;
                sceVu0CopyVector(AddressOf(self, pointLights[pointLight2]), a1);
                self->pointLights[pointLight2].positionW = a1[3].bits;
                self->pointLights[pointLight2].nearDist = nearDist;
                self->pointLights[pointLight2].farDist = farDist;
                self->pointLights[pointLight2].colorR = colorR;
                self->pointLights[pointLight2].colorG = colorG;
                self->pointLights[pointLight2].colorB = colorB;
                self->pointLights[pointLight2].colorA = colorA;
                return 1;
            }
        }
        return 0;
    }

    // CCharacter::InitializeTexAnime(CTexAnimeData *, int): it calls CTextureAnime::Initialize.
    DC_FUNCTION(0x137ff0, "InitializeTexAnime__10CCharacterFP13CTexAnimeDatai", void, CCharacter_InitializeTexAnime, (Pointer<CCharacter> self, Pointer<CTexAnimeData> texAnimeData, int playerTexAnimeCount))
    {
        CTextureAnime_Initialize(AddressOf(self, texAnime), texAnimeData, playerTexAnimeCount);
    }

    // CCharacter::SetFootSoundID(int): a leaf (no calls).
    DC_FUNCTION(0x138210, "SetFootSoundID__10CCharacterFi", void, CCharacter_SetFootSoundID, (Pointer<CCharacter> self, int footSoundId))
    {
        self->footSoundId = footSoundId;
    }

    // CCharacter::EventEnable(int): a leaf (no calls).
    DC_FUNCTION(0x138230, "EventEnable__10CCharacterFi", void, CCharacter_EventEnable, (Pointer<CCharacter> self, int eventsOn))
    {
        self->eventsOn = eventsOn;
    }

    // CCharacter::SetEvent(float, int, int, int): it calls fptosi.
    DC_FUNCTION(0x138240, "SetEvent__10CCharacterFfiii", void, CCharacter_SetEvent, (Pointer<CCharacter> self, Float frame2, int kind, int sound2, int motion2))
    {
        int event2 = 0;
        for (;;)
        {
            if (event2 >= 32)
                return;
            loopTurned();
            if (Float(self->events[event2].frame) < 0.0f)
                break;
            event2++;
        }
        self->events[event2].frame = fptosi(frame2);
        self->events[event2].kind = kind;
        self->events[event2].sound = sound2;
        self->events[event2].motion = motion2;
    }

    // CCharacter::SetMotionCamera(CCamera *): a leaf (no calls).
    DC_FUNCTION(0x138370, "SetMotionCamera__10CCharacterFP7CCamera", void, CCharacter_SetMotionCamera, (Pointer<CCharacter> self, Pointer<CCamera> camera2))
    {
        for (int motionType = 0; turn(motionType < 8); motionType++)
        {
            Pointer<MotionSlot> motionTypes = self->motionTypes[motionType];
            if (motionTypes)
                motionTypes->state.camera = camera2;
        }
    }

    // CCharacter::GetMotionInfo(int): it calls CCharacter::GetMotionParam.
    DC_FUNCTION(0x138470, "GetMotionInfo__10CCharacterFi", Pointer<MotionInfo>, CCharacter_GetMotionInfo, (Pointer<CCharacter> self, int frame2))
    {
        Frame<0x20> frame;
        Pointer<int> offset2(frame + 0x1c);
        Pointer<MotionSlot> motionParam = CCharacter_GetMotionParam(self, frame2, offset2, 0, 0, 0);
        if (!motionParam)
            return nullptr;
        Pointer<MotionInfo> motionInfo = motionParam->motionInfo;
        if (!motionInfo)
            return nullptr;
        return motionInfo + *offset2;
    }

    // CCharacter::GetNowTime(): it calls CCharacter::GetMotionParam.
    DC_FUNCTION(0x1384e0, "GetNowTime__10CCharacterFv", Float, CCharacter_GetNowTime, (Pointer<CCharacter> self))
    {
        Frame<0x20> frame;
        Pointer<int> offset2(frame + 0x1c);
        Pointer<MotionSlot> motionParam = CCharacter_GetMotionParam(self, self->motionNo, offset2, 0, 0, 0);
        if (motionParam)
            return motionParam->state.time;
        return Float(0.0f);
    }

    // CCharacter::ClothFloor(int): a leaf (no calls).
    DC_FUNCTION(0x138f70, "ClothFloor__10CCharacterFi", void, CCharacter_ClothFloor, (Pointer<CCharacter> self, int floorOn))
    {
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<CCloth> clothSlots = Element(CCharacter, clothSlots, int((self->cloths + i).address));
            if (clothSlots)
                clothSlots->floorOn = floorOn;
        }
    }

    // CCharacter::SetPosition(float *): it calls CCharacter::SetPosition.
    DC_FUNCTION(0x1390e0, "SetPosition__10CCharacterFPf", void, CCharacter_SetPosition, (Pointer<CCharacter> self, Pointer<FVector> vector))
    {
        CCharacter_SetPosition3(self, vector->x, vector->y, vector->z);
    }

    // CCharacter::SetRotation(float *): it calls CCharacter::SetRotation.
    DC_FUNCTION(0x1391e0, "SetRotation__10CCharacterFPf", void, CCharacter_SetRotation, (Pointer<CCharacter> self, Pointer<FVector> vector))
    {
        CCharacter_SetRotation3(self, vector->x, vector->y, vector->z);
    }

    // CCharacter::SetScale(float *): it calls CCharacter::SetScale.
    DC_FUNCTION(0x1392e0, "SetScale__10CCharacterFPf", void, CCharacter_SetScale, (Pointer<CCharacter> self, Pointer<FVector> vector))
    {
        CCharacter_SetScale2(self, vector->x, vector->y, vector->z);
    }

    // CCharacter::DrawShadow(): it calls CFrame::SetScale, CFrame::SetRotation, CFrame::SetPosition, MGDrawShadowFast.
    DC_FUNCTION(0x139700, "DrawShadow__10CCharacterFv", void, CCharacter_DrawShadow, (Pointer<CCharacter> self))
    {
        Frame<0x50> frame;
        Pointer<FVector> out(frame + 0x30);
        Pointer<FVector> vector(frame + 0x40);
        if (!self->partFrame)
            return;
        copyBytes(vector, 0x250f40, 16);
        CFrame_SetScale2(self->partFrame, self->scaleX, self->scaleY, self->scaleZ);
        self->vtable->getRotationPtr(self, out);
        CFrame_SetRotation(self->partFrame, out->x, out->y, out->z);
        self->vtable->getPositionPtr(self, out);
        CFrame_SetPosition(self->partFrame, out);
        out->y -= 12.8f;
        MGDrawShadowFast(self->partFrame, out, vector);
    }

    // CCharacter::DeleteExtendTexture(int): it calls CTextureAnime::LoadCFGFile, CTextureManager::DeleteTextureBlock,
    // CTextureManager::LoadTextureBlockEX.
    DC_FUNCTION(0x1398d0, "DeleteExtendTexture__10CCharacterFi", void, CCharacter_DeleteExtendTexture, (Pointer<CCharacter> self, int slot))
    {
        Frame<0x50> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x30);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x3c);
        int infoCopy = self->infoCopy;
        if (infoCopy)
            CTextureAnime_LoadCFGFile(AddressOf(self, texAnime), infoCopy, self->infoSize);
        if (!self->texName1 && !self->texName2 && !self->texName3)
            return;
        textureFileEntry->slot = slot;
        textureFileEntry->value = 0;
        textureFileEntry->name = self->texName0;
        textureFileEntry2->slot = 0;
        textureFileEntry2->value = 0;
        textureFileEntry2->name = 0;
        CTextureManager_DeleteTextureBlock(TexManager, slot);
        CTextureManager_LoadTextureBlockEX(TexManager, slot, textureFileEntry);
    }

    // CCharacter::DeleteExtendMotion(): a leaf (no calls).
    DC_FUNCTION(0x139990, "DeleteExtendMotion__10CCharacterFv", void, CCharacter_DeleteExtendMotion, (Pointer<CCharacter> self))
    {
        for (int motionType = 1; turn(motionType < 8); motionType++)
        {
            self->motionTypes[motionType] = nullptr;
            self->shadowMotionTypes[motionType] = nullptr;
            self->motionKeyStart[motionType] = -1;
            self->motionKeyEnd[motionType] = -1;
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
    DC_FUNCTION(0x154fc0, "SetPos__10CActionSeqFPf", void, CActionSeq_SetPos, (Pointer<CActionSeq> self, Pointer<Float> a1))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 1;
        sceVu0CopyVector(AddressOf(nextMoveSeq, params[0]), a1);
        sceVu0CopyVector(AddressOf(self, gap008[40]), a1);
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::RotRefSeq(float *, float): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x155040, "RotRefSeq__10CActionSeqFPff", void, CActionSeq_RotRefSeq, (Pointer<CActionSeq> self, Pointer<Float> a1, Float params))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 4;
        sceVu0CopyVector(AddressOf(nextMoveSeq, params[0]), a1);
        nextMoveSeq->params[3] = params;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::RotAngleSeq(float, float): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1550b0, "RotAngleSeq__10CActionSeqFff", void, CActionSeq_RotAngleSeq, (Pointer<CActionSeq> self, Float params, Float params2))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 6;
        nextMoveSeq->params[0] = 0.0f;
        nextMoveSeq->params[1] = params;
        nextMoveSeq->params[2] = 0.0f;
        nextMoveSeq->params[3] = params2;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::RotMoveSeq(float): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155110, "RotMoveSeq__10CActionSeqFf", void, CActionSeq_RotMoveSeq, (Pointer<CActionSeq> self, Float params))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 5;
        nextMoveSeq->params[3] = params;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::ClearRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155160, "ClearRotSeq__10CActionSeqFv", void, CActionSeq_ClearRotSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 7;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::WaitRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1551a0, "WaitRotSeq__10CActionSeqFv", void, CActionSeq_WaitRotSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 8;
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::SetRot(float *): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x1551e0, "SetRot__10CActionSeqFPf", void, CActionSeq_SetRot, (Pointer<CActionSeq> self, Pointer<Float> a1))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 10;
        sceVu0CopyVector(AddressOf(nextMoveSeq, params[0]), a1);
        nextMoveSeq->frames = 0;
    }

    // CActionSeq::SetDelayRot(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155240, "SetDelayRot__10CActionSeqFi", void, CActionSeq_SetDelayRot, (Pointer<CActionSeq> self, int frames))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 11;
        nextMoveSeq->frames = frames;
    }

    // CActionSeq::MotionTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155280, "MotionTrg__10CActionSeqFi", void, CActionSeq_MotionTrg, (Pointer<CActionSeq> self, int frames))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 14;
        nextMoveSeq->frames = frames;
    }

    // CActionSeq::AnimeTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1552c0, "AnimeTrg__10CActionSeqFi", void, CActionSeq_AnimeTrg, (Pointer<CActionSeq> self, int frames))
    {
        Pointer<ActSeq> nextMoveSeq = CActionSeq_NextMoveSeq(self);
        if (!nextMoveSeq)
            return;
        nextMoveSeq->kind = 18;
        nextMoveSeq->frames = frames;
    }

    // CActionSeq::MotionSeq(int, int, float, int): it calls CActionSeq::NextMotionSeq.
    DC_FUNCTION(0x155300, "MotionSeq__10CActionSeqFiifi", void, CActionSeq_MotionSeq, (Pointer<CActionSeq> self, int params, int params2, Float params3, int a4))
    {
        Pointer<ActSeq> nextMotionSeq = CActionSeq_NextMotionSeq(self);
        if (!nextMotionSeq)
            return;
        nextMotionSeq->kind = 12;
        nextMotionSeq->frames = 0;
        nextMotionSeq->params[0].bits = params;
        nextMotionSeq->params[1].bits = params2;
        nextMotionSeq->params[2] = params3;
        nextMotionSeq->params[3].bits = a4 & 4;
    }

    // CActionSeq::AnimeSeq(int, int, int, int): it calls CActionSeq::NextAnimeSeq.
    DC_FUNCTION(0x155380, "AnimeSeq__10CActionSeqFiiii", void, CActionSeq_AnimeSeq, (Pointer<CActionSeq> self, int params, int params2, int frames, int params3))
    {
        Pointer<ActSeq> nextAnimeSeq = CActionSeq_NextAnimeSeq(self);
        if (!nextAnimeSeq)
            return;
        nextAnimeSeq->kind = 15;
        nextAnimeSeq->frames = frames;
        nextAnimeSeq->params[0].bits = params;
        nextAnimeSeq->params[1].bits = params2;
        nextAnimeSeq->params[2] = 0.0f;
        if (frames <= 0)
            return;
        nextAnimeSeq->params[2].bits = params3;
    }

    // CActionSeq::CheckEnd(): a leaf (no calls).
    DC_FUNCTION(0x155400, "CheckEnd__10CActionSeqFv", int, CActionSeq_CheckEnd, (Pointer<CActionSeq> self))
    {
        int flag = 0;
        Pointer<ActSeq> motionHead = self->motionHead;
        if (!motionHead)
            flag = 1;
        else if (motionHead->params[1].bits != 7)
            flag = 1;
        int moveHead = !self->moveHead && flag;
        if (moveHead)
            return !self->animeHead;
        return moveHead & 255;
    }

    // DeleteSeq(ACT_SEQ *): a leaf (no calls).
    DC_FUNCTION(0x155470, "DeleteSeq__FP7ACT_SEQ", int, DeleteSeq, (Pointer<ActSeq> actSeq))
    {
        if (!actSeq)
            return 0;
        Pointer<ActSeq> next = actSeq->next;
        actSeq->kind = 0;
        actSeq->next = nullptr;
        return next.address;
    }

    // CNPCharacter::PlaySeq(): it calls CNPCharacter::CheckSeq, CNPCharacter::GetNowSeq, sceVu0SubVector,
    // sceVu0Normalize, sceVu0ScaleVector, sceVu0CopyVector, DistVector, CNPCharacter::NextSeq and others.
    DC_FUNCTION(0x156140, "PlaySeq__12CNPCharacterFv", void, CNPCharacter_PlaySeq, (Pointer<CNPCharacter> self))
    {
        Frame<0x70> frame;
        Pointer<FVector> out(frame + 0x30);
        Pointer<FVector> delta(frame + 0x40);
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        if (!CNPCharacter_CheckSeq(self))
            return;
        if (!self->seqOn)
            return;
        Pointer<NpcSeq> nowSeq = CNPCharacter_GetNowSeq(self);
        self->vtable->getPositionPtr(self, out);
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
        sceVu0SubVector(delta, AddressOf(nowSeq, target), out);
        delta->y = 0.0f;
        sceVu0Normalize(delta, delta);
        sceVu0ScaleVector(delta, delta, nowSeq->speed);
        sceVu0CopyVector(vector2, out);
        vector2->y = nowSeq->target.y;
        Float distVector = DistVector2(AddressOf(nowSeq, target), vector2);
        if (distVector <= nowSeq->speed)
        {
            sceVu0CopyVector(vector, AddressOf(nowSeq, target));
            CNPCharacter_NextSeq(self);
            self->motionNo = 0;
            self->motionFlags = 0;
            self->motionOverride = -1.0f;
        }
        else
            sceVu0AddVector(vector, out, delta);
        Float atan2f2 = atan2f(delta->x, delta->z);
        Float angleInterpolate = AngleInterpolate(self->rotY, atan2f2, 0.1f, 0);
        self->vtable->setRotationXyz(self, 0.0f, angleInterpolate, 0.0f);
        self->vtable->setPositionPtr(self, vector);
        self->motionNo = 1;
        self->motionFlags = 0;
        self->motionOverride = -1.0f;
    }

    // CNPCharacter::SetSeq(float *, float): it calls CNPCharacter::GetNextSeq, sceVu0CopyVector.
    DC_FUNCTION(0x1563a0, "SetSeq__12CNPCharacterFPff", void, CNPCharacter_SetSeq, (Pointer<CNPCharacter> self, Pointer<Float> a1, Float speed2))
    {
        Pointer<NpcSeq> nextSeq = CNPCharacter_GetNextSeq(self);
        nextSeq->kind = 1;
        sceVu0CopyVector(AddressOf(nextSeq, target), a1);
        nextSeq->speed = speed2;
        nextSeq->speed2 = speed2;
        nextSeq->speed3 = speed2;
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
    DC_FUNCTION(0x1566d0, "PickUpPoly__12CNPCharacterFPfP6CCPoly", int, CNPCharacter_PickUpPoly, (Pointer<CNPCharacter> self, Pointer<Float> pos, int poly))
    {
        if (self->on)
            return CCharacter_PickUpPoly(self, pos, poly);
        return 0;
    }

    // CCharacter::PickUpPoly(float *, CCPoly *): it calls sceVu0SubVector, DistVector, sceVu0Normalize,
    // sceVu0CopyVector, sceVu0ScaleVector, sceVu0AddVector.
    DC_FUNCTION(0x156710, "PickUpPoly__10CCharacterFPfP6CCPoly", int, CCharacter_PickUpPoly, (Pointer<CCharacter> self, Pointer<Float> pos, int poly))
    {
        Frame<0xc0> frame;
        Pointer<FVector> out(frame + 0x50);
        Pointer<FVector> delta(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FVector> vector3(frame + 0x90);
        Pointer<FVector> vector4(frame + 0xa0);
        Pointer<FVector> vector5(frame + 0xb0);
        self->vtable->getPositionPtr(self, out);
        Float bodyRadius = self->bodyRadius;
        if (bodyRadius < 2.0f)
            bodyRadius = 2.0f;
        sceVu0SubVector(delta, pos, out);
        delta->y = 0.0f;
        Float distVector = DistVector(delta);
        if (distVector > 4.0f * bodyRadius || distVector < bodyRadius)
            return 0;
        Float shopTalkScale = self->shopTalkScale;
        Float y = out->y;
        Float f = pos[1];
        if (y + shopTalkScale < f)
            return 0;
        if (y - shopTalkScale > f)
            return 0;
        sceVu0Normalize(delta, delta);
        *vector2 = {20.0f * -delta->z, 30.0f, 20.0f * delta->x, 1.0f};
        sceVu0CopyVector(vector3, vector2);
        vector3->x = -vector2->x;
        vector3->z = -vector2->z;
        sceVu0CopyVector(vector4, vector2);
        vector4->y = -30.0f;
        sceVu0CopyVector(vector5, vector3);
        vector5->y = -30.0f;
        sceVu0ScaleVector(vector, delta, bodyRadius);
        sceVu0AddVector(vector, vector, out);
        sceVu0AddVector(vector2, vector2, vector);
        sceVu0AddVector(vector3, vector3, vector);
        sceVu0AddVector(vector4, vector4, vector);
        sceVu0AddVector(vector5, vector5, vector);
        sceVu0CopyVector(poly, vector2);
        sceVu0CopyVector(poly + 16, vector3);
        sceVu0CopyVector(poly + 32, vector4);
        sceVu0CopyVector(poly + 48, delta);
        sceVu0CopyVector(poly + 80, vector4);
        sceVu0CopyVector(poly + 96, vector3);
        sceVu0CopyVector(poly + 112, vector5);
        sceVu0CopyVector(poly + 128, delta);
        return 2;
    }

    // CCharacter::SetPosition(CVector3<f>): it calls CCharacter::SetPosition.
    DC_FUNCTION(0x139110, "SetPosition__10CCharacterF11CVector3<f>", int, CCharacter_SetPosition2, (Pointer<CCharacter> self, int a1))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        Quad quad = *Pointer<Quad>(a1);
        *vector.as<Quad>() = quad;
        CCharacter_SetPosition3(self, vector->x, vector->y, vector->z);
        return quad.low;
    }

    // CCharacter::SetRotation(CVector3<f>): it calls CCharacter::SetRotation.
    DC_FUNCTION(0x139210, "SetRotation__10CCharacterF11CVector3<f>", int, CCharacter_SetRotation2, (Pointer<CCharacter> self, int a1))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        Quad quad = *Pointer<Quad>(a1);
        *vector.as<Quad>() = quad;
        CCharacter_SetRotation3(self, vector->x, vector->y, vector->z);
        return quad.low;
    }

    // CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *): a leaf (no calls).
    DC_FUNCTION(0x1397f0, "LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>", int, CCharacter_LoadPackData, (Pointer<CCharacter> self, Pointer<int> readBuffer, Pointer<char> packNames, int a3, int a4))
    {
        return callAt<int>(self->vtable->loadPackDataAlloc3, self, readBuffer, packNames, a3, a3, a4);
    }

    // CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *, CDataAlloc2<1> *): it calls
    // ReadInfo.
    DC_FUNCTION(0x139820, "LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P14CDataAlloc2<1>", void, CCharacter_LoadPackData2, (Pointer<CCharacter> self, Pointer<int> pack, Pointer<char> name, int alloc, int motionAlloc, int c))
    {
        ReadInfo(self, pack, name, alloc, motionAlloc, c, 0, 0, 0, 0);
    }

    // CCharacter::LoadPackData2(unsigned int *, char *, CDataAlloc2<1> *, int, CDataAlloc2<1> *, int): it calls
    // ReadInfo.
    DC_FUNCTION(0x139850, "LoadPackData2__10CCharacterFPUiPcP14CDataAlloc2<1>iP14CDataAlloc2<1>i", void, CCharacter_LoadPackData23, (Pointer<CCharacter> self, Pointer<int> pack, Pointer<char> name, int alloc, int textureBlock, int d, int flags))
    {
        ReadInfo(self, pack, name, alloc, alloc, alloc, textureBlock, d, flags, 0);
    }

    // CCharacter::LoadPackData3(unsigned int *, char *, CDataAlloc2<1> *, int, CDataAlloc2<1> *, int, int): it calls
    // ReadInfo.
    DC_FUNCTION(0x139890, "LoadPackData3__10CCharacterFPUiPcP14CDataAlloc2<1>iP14CDataAlloc2<1>ii", void, CCharacter_LoadPackData3, (Pointer<CCharacter> self, Pointer<int> pack, Pointer<char> name, int alloc, int textureBlock, int d, int keepTextures, int flags))
    {
        ReadInfo(self, pack, name, alloc, alloc, alloc, textureBlock, d, flags, keepTextures);
    }

    // CActionSeq::Play(): it calls DeleteSeq, sceVu0CopyVector, sceVu0SubVector, sceVu0ScaleVector, sceVu0AddVector,
    // AngleInterpolate, AngleCmp, atan2f and others.
    DC_FUNCTION(0x1554a0, "Play__10CActionSeqFv", void, CActionSeq_Play, (Pointer<CActionSeq> self))
    {
        Frame<0xa0> frame;
        Pointer<FVector> delta(frame + 0x50);
        Pointer<FVector> delta2(frame + 0x60);
        Pointer<FVector> delta3(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<int> offset2(frame + 0x9c);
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
                    sceVu0CopyVector(AddressOf(self, gap008[8]), AddressOf(moveHead, params[0]));
                    sceVu0CopyVector(AddressOf(self, gap008[24]), AddressOf(moveHead, params[0]));
                    self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                    self->moveFrame = 0;
                }
                else
                {
                    sceVu0SubVector(delta, AddressOf(moveHead, params[0]), AddressOf(self, gap008[24]));
                    sceVu0ScaleVector(delta, delta, Float(self->moveFrame) / Float(moveHead->frames));
                    sceVu0AddVector(AddressOf(self, gap008[8]), AddressOf(self, gap008[24]), delta);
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
                                        sceVu0CopyVector(AddressOf(self, gap008[8]), AddressOf(moveHead, params[0]));
                                        sceVu0CopyVector(AddressOf(self, gap008[24]), AddressOf(moveHead, params[0]));
                                        self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                                        self->moveFrame = 0;
                                    }
                                }
                                else
                                {
                                    sceVu0CopyVector(AddressOf(self, rotX), AddressOf(moveHead, params[0]));
                                    sceVu0CopyVector(AddressOf(self, rotX), AddressOf(moveHead, params[0]));
                                    self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                                    self->moveFrame = 0;
                                }
                            }
                            else
                            {
                                self->rotMode = 1;
                                self->rotDone = 0;
                                sceVu0CopyVector(AddressOf(self, gap064[12]), AddressOf(moveHead, params[0]));
                                self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                            }
                        }
                        else
                        {
                            self->rotMode = 3;
                            self->rotDone = 0;
                            sceVu0CopyVector(AddressOf(self, gap064[12]), AddressOf(moveHead, params[0]));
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
                    sceVu0CopyVector(AddressOf(self, gap064[12]), AddressOf(moveHead, params[0]));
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
                    sceVu0CopyVector(AddressOf(self, rotX), AddressOf(rotQueue, params[0]));
                    sceVu0CopyVector(AddressOf(self, gap09C[4]), AddressOf(rotQueue, params[0]));
                    self->rotQueue = Pointer<ActSeq>(DeleteSeq(rotQueue));
                    self->rotFrame = 0;
                }
                else
                {
                    sceVu0SubVector(delta2, AddressOf(rotQueue, params[0]), AddressOf(self, gap09C[4]));
                    sceVu0ScaleVector(delta2, delta2, Float(self->rotFrame) / Float(rotQueue->frames));
                    sceVu0AddVector(AddressOf(self, rotX), AddressOf(self, gap09C[4]), delta2);
                }
                break;
            }
            sceVu0CopyVector(AddressOf(self, rotX), AddressOf(rotQueue, params[0]));
            sceVu0CopyVector(AddressOf(self, gap09C[4]), AddressOf(rotQueue, params[0]));
            self->rotQueue = Pointer<ActSeq>(DeleteSeq(rotQueue));
            self->rotFrame = 0;
        }
        if (self->rotMode && !self->rotDelay)
        {
            copyBytes(delta3, 0x2540b0, 16);
            if (self->rotMode == 1)
                sceVu0SubVector(delta3, AddressOf(self, gap064[12]), AddressOf(self, gap008[8]));
            if (self->rotMode == 4)
                sceVu0CopyVector(delta3, AddressOf(self, gap064[12]));
            if (self->rotMode == 2)
                sceVu0SubVector(delta3, AddressOf(self, gap008[8]), AddressOf(self, gap008[24]));
            if (self->rotMode == 3)
            {
                Float angleInterpolate = AngleInterpolate(self->rotY, self->rotTargetY, self->rotSpeed, 0);
                self->rotY = angleInterpolate;
                if (!AngleCmp(angleInterpolate, self->rotTargetY, 0.001f))
                    self->rotDone = 1;
            }
            else
            {
                Float x = delta3->x;
                if (0.0f == x && 0.0f == delta3->z)
                    self->rotDone = 1;
                else
                {
                    Float atan2f2 = atan2f(x, delta3->z);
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
        Pointer<CCharacter> chara2 = self->chara;
        if (chara2)
        {
            Float nowTime = CCharacter_GetNowTime(chara2);
            Pointer<ActSeq> motionHead = self->motionHead;
            if (motionHead)
            {
                int param = motionHead->params[0].bits;
                Pointer<CCharacter> chara3 = self->chara;
                if (param == chara3->motionNo)
                {
                    Pointer<MotionInfo> motionInfo = CCharacter_GetMotionInfo(chara3, param);
                    if (motionInfo && self->motionHead->params[1].bits == 7)
                    {
                        Float endFrame = Float(motionInfo->endFrame);
                        if (endFrame > nowTime && Float(motionInfo->startFrame) < nowTime && endFrame - motionInfo->step - 0.01f <= nowTime)
                        {
                            Pointer<CCharacter> chara4 = self->chara;
                            Pointer<MotionSlot> motionParam = CCharacter_GetMotionParam(chara4, chara4->motionNo, offset2, 0, 0, 0);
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
                    int motionFlags = 0;
                    int param = motionHead->params[1].bits;
                    if (param == 7 || param == 6)
                        motionFlags = 2;
                    int param2 = motionHead->params[0].bits;
                    if (chara3->motionNo != param2)
                        motionFlags = motionFlags | motionHead->params[3].bits;
                    chara3->motionNo = param2;
                    chara3->motionFlags = motionFlags;
                    chara3->motionOverride = -1.0f;
                    self->chara->motionOverride = motionHead->params[2];
                }
            }
        }
        if (self->animeTrigger && self->animeTriggerWait <= 0 && self->chara)
        {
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
                    }
                    else
                    {
                        if (self->animeFrame < frames)
                        {
                            if (animeHead->params[0].bits == 0xffffffff && !animeHead->params[1].bits)
                                CCharacter_ClearTexAnime(self->chara);
                            if (animeHead->params[1].bits)
                                CCharacter_TexAnimeOn(self->chara, animeHead->params[0].bits);
                            else
                                CCharacter_TexAnimeOff(self->chara, animeHead->params[0].bits);
                            break;
                        }
                        if (animeHead->params[2].bits)
                            CCharacter_TexAnimeOff(self->chara, animeHead->params[0].bits);
                        self->animeHead = Pointer<ActSeq>(DeleteSeq(animeHead));
                        self->animeFrame = 0;
                    }
                }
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
        chara3->vtable->setPositionPtr(chara3, AddressOf(self, gap008[8]));
        *vector = {self->rotX, self->rotY, self->rotZ, 0.0f};
        Float y = vector->y / 6.2831855f;
        fptosi(y);
        Float f = Float(fptosi(y));
        Float y2 = vector->y - 3.1415927f * (2.0f * f);
        vector->y = y2;
        if (y2 > 3.1415927f)
            vector->y -= 6.2831855f;
        Float y3 = vector->y;
        if (y3 < -3.1415927f)
            vector->y = y3 + 6.2831855f;
        Pointer<CCharacter> chara4 = self->chara;
        chara4->vtable->setRotationPtr(chara4, vector);
    }

    // CVisualPolyVu1::__as(const CVisualPolyVu1 &): it calls CVisualVu1::__as.
    DC_FUNCTION(0x143360, "__as__14CVisualPolyVu1FRC14CVisualPolyVu1", void, CVisualPolyVu1_assign, (Pointer<CVisualVu1> self, Pointer<CVisualVu1> visual))
    {
        CVisualVu1_assign(self, visual);
    }

    // CVisualVu1::__as(const CVisualVu1 &): it calls CVisual::__as.
    DC_FUNCTION(0x143390, "__as__10CVisualVu1FRC10CVisualVu1", void, CVisualVu1_assign, (Pointer<CVisualVu1> self, Pointer<CVisualVu1> visual))
    {
        CVisual_assign(self, visual);
        self->word10 = visual->word10;
        self->word14 = visual->word14;
        self->vuData = visual->vuData;
        self->vuDataSize = visual->vuDataSize;
    }

    // CVisual::__as(const CVisual &): a leaf (no calls).
    DC_FUNCTION(0x1433f0, "__as__7CVisualFRC7CVisual", void, CVisual_assign, (Pointer<CVisual> self, Pointer<CVisual> visual))
    {
        self->word00 = visual->word00;
        self->word04 = visual->word04;
    }

    // CategoryAttr::CategoryAttr(): it calls CategoryAttr::Initialize.
    DC_FUNCTION(0x143410, "__ct__12CategoryAttrFv", Pointer<CategoryAttr>, CategoryAttr_construct, (Pointer<CategoryAttr> self))
    {
        CategoryAttr_Initialize(self);
        return self;
    }

    // CBombEffect::CBombEffect(): it calls CBombEffect::Initialize.
    DC_FUNCTION(0x143460, "__ct__11CBombEffectFv", Pointer<CBombEffect>, CBombEffect_construct, (Pointer<CBombEffect> self))
    {
        CBombEffect_Initialize(self);
        return self;
    }

    // CMajinBeem::CMajinBeem(): it calls CMajinBeem::Initialize.
    DC_FUNCTION(0x1434c0, "__ct__10CMajinBeemFv", Pointer<CMajinBeem>, CMajinBeem_construct, (Pointer<CMajinBeem> self))
    {
        CMajinBeem_Initialize(self);
        return self;
    }

    // MAP_NPC_MODEL::MAP_NPC_MODEL(): it calls CCharacter::CCharacter.
    DC_FUNCTION(0x143500, "__ct__13MAP_NPC_MODELFv", Pointer<MAP_NPC_MODEL>, MAP_NPC_MODEL_construct, (Pointer<MAP_NPC_MODEL> self))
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
    DC_FUNCTION(0x143620, "__ct__13CTextureAnimeFv", void, CTextureAnime_construct, (Pointer<CTextureAnime> self))
    {
        CTextureAnime_construct2(self, 0, 0);
    }
}
