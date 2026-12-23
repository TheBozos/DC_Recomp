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
        sceVu0CopyVector(out, AddressOf(self, position));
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
        if (self->ambientAlpha <= 0.0f)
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
        int motionOffset = -1;
        int slots = 0;
        for (int motionType = 0; turn(motionType < 8); motionType++)
        {
            if (self->motionTypes[motionType])
            {
                if (frame2 >= self->motionKeyStart[motionType] && frame2 < self->motionKeyEnd[motionType])
                {
                    motionOffset = frame2 - self->motionKeyStart[motionType];
                    slots = self->motionTypes[motionType].address;
                    if (start)
                        *start = self->motionKeyStart[motionType];
                    if (end)
                        *end = self->motionKeyEnd[motionType];
                    if (index)
                        *index = motionType;
                    break;
                }
            }
        }
        if (motionOffset < 0)
            return nullptr;
        *offset2 = motionOffset;
        return Pointer<MotionSlot>(slots);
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
        if (self->rootFrame)
            CFrame_SetPosition2(self->rootFrame, x, y, z);
        if (self->partFrame)
            CFrame_SetPosition2(self->partFrame, x, y, z);
    }

    // void CCharacter::GetWorldPosition(float *out): its position from its virtual (vtable + 0xA0: GetPosition),
    // w 1, then through its frame's (+ 0xBC, + 0x110, when there) CFrame::GetWorldPosition. s1 this, s0 out; t9 the
    // virtual.
    DC_FUNCTION(0x139040, "GetWorldPosition__10CCharacterFPf", void, CCharacter_GetWorldPosition, (Pointer<CCharacter> self, Pointer<Float> out))
    {
        self->vtable->getPositionPtr(self, out);
        out[3] = 1.0f;
        if (!self->rootFrame->parent)
            return;
        CFrame_GetWorldPosition(self->rootFrame->parent, out, out);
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
                motionIndex = characterStepFrame->motionIndex;
                motionInfo = motionParam->motionInfo;
                Float step = motionInfo[motionIndex].step;
                Float blendStep = motionParam->state.blendStep;
                if (self->motionOverride > 0.0f)
                    motionInfo[motionIndex].step = self->motionOverride;
                if (self->motionFlags & 1 || world().charaStepHold)
                {
                    motionParam->motionInfo[int(characterStepFrame->motionIndex)].step = 0.0f;
                    motionParam->state.blendStep = 0.0f;
                }
                if (self->motionFlags & 2)
                {
                    motionIndex = characterStepFrame->motionIndex;
                    motionInfo = motionParam->motionInfo;
                    if (0.01f + (motionParam->state.time + step) >= Float(motionInfo[motionIndex].endFrame))
                        motionInfo[motionIndex].step = 0.0f;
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
                if (motionParam->motionInfo)
                {
                    motionParam->motionInfo[int(characterStepFrame->motionIndex)].step = step;
                    motionParam->state.blendStep = blendStep;
                }
                if (self->lightDim)
                {
                    Float lightScale = self->lightScale - 0.08f;
                    self->lightScale = lightScale;
                    if (lightScale < self->lightScaleMin)
                        self->lightScale = self->lightScaleMin;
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
                Float toEnd = time - time2;
                Float toEnd2;
                if (toEnd < 0.0f)
                    toEnd2 = -toEnd;
                else
                    toEnd2 = toEnd;
                if (toEnd2 < 1.0f)
                {
                    for (int footSound = 0; footSound < 6 && self->footSoundOn; footSound++)
                    {
                        int footSoundId = self->footSoundId;
                        if (footSoundId < 0 || self->footSoundWait)
                            break;
                        loopTurned();
                        toEnd2 = Float(self->footSounds[footSound].frame);
                        if (toEnd2 >= 0.0f && self->footSounds[footSound].motion == characterStepFrame->motionSlot && toEnd2 >= time && toEnd2 < time2)
                        {
                            SndPlayFootSound(footSoundId, self->footSounds[footSound].foot, out);
                            self->footSoundWait = 5;
                        }
                    }
                }
                if (toEnd < 0.0f)
                    toEnd = -toEnd;
                if (toEnd < 1.0f)
                {
                    for (int event = 0; turn(event < 32 && self->eventsOn); event++)
                    {
                        toEnd = Float(self->events[event].frame);
                        if (toEnd >= 0.0f && self->events[event].motion == characterStepFrame->motionSlot && toEnd >= time && toEnd < time2)
                        {
                            if (self->events[event].kind == 1)
                                SndSePlay(self->events[event].sound, -1, 0);
                            else if (!self->events[event].kind && self->footSoundOn)
                                SndPlayFootSound(self->footSoundId, self->events[event].sound, out);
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
        int keyNo = -1;
        Pointer<MotionSlot> shadowMotionTypes(nullptr);
        Pointer<MotionSlot> motionSlot(nullptr);
        for (int motionType = 0; turn(motionType < 8); motionType++)
        {
            if (self->motionTypes[motionType])
            {
                int motionKeyStart = self->motionKeyStart[motionType];
                if (motionNo >= motionKeyStart && motionNo < self->motionKeyEnd[motionType])
                {
                    keyNo = motionNo - motionKeyStart;
                    shadowMotionTypes = self->shadowMotionTypes[motionType];
                    motionSlot = self->motionTypes[motionType];
                }
            }
        }
        if (!shadowMotionTypes)
            return;
        if (keyNo < 0)
            return;
        Pointer<MotionInfo> motionInfo = motionSlot->motionInfo;
        if (!motionInfo)
            return;
        Pointer<MotionInfo> motionInfo2 = shadowMotionTypes->motionInfo;
        if (!motionInfo2)
            return;
        Float step = motionInfo[keyNo].step;
        if (self->motionFlags & 1 || world().charaStepHold)
            motionInfo2[keyNo].step = 0.0f;
        if (self->motionFlags & 2)
        {
            if (0.001f + (shadowMotionTypes->state.time + step) >= Float(shadowMotionTypes->motionInfo[keyNo].endFrame))
                shadowMotionTypes->motionInfo[keyNo].step = 0.0f;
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
        shadowMotionTypes->motionInfo[keyNo].step = step;
    }

    // void CCharacter::ClothStep(int): its cloth stepped.
    DC_FUNCTION(0x138e50, "ClothStep__10CCharacterFi", void, CCharacter_ClothStep, (Pointer<CCharacter> self, int steps))
    {
        Frame<0x50> frame;
        Pointer<FVector> position(frame + 0x40);
        if (world().charaStepHold)
            return;
        sceVu0CopyVector(position, AddressOf(self, position));
        if (self->rootFrame)
        {
            CFrame_SetPosition2(self->rootFrame, self->position.x, self->position.y, self->position.z);
            CFrame_SetRotation(self->rootFrame, self->rotation.x, self->rotation.y, self->rotation.z);
            Pointer<CFrame> parent = self->rootFrame->parent;
            if (parent)
            {
                self->position.w = 1.0f;
                CFrame_GetWorldPosition(parent, position, AddressOf(self, position));
            }
        }
        for (int i = 0; turn(i < 4); i++)
        {
            Pointer<CCloth> clothSlots = Element(CCharacter, clothSlots, int((self->cloths + i).address));
            if (clothSlots)
            {
                clothSlots->wind = Pointer<CWind>(self->clothWind);
                Element(CCharacter, clothSlots, int((self->cloths + i).address))->floorY = position->y;
                CCloth_Step(self->cloths[i], steps);
            }
        }
    }

    // CCharacter::CCharacter(): the base set up (CObject's), then its own fields and vtable.
    DC_FUNCTION(0x143530, "__ct__10CCharacterFv", void, CCharacter_construct, (Pointer<CCharacter> self))
    {
        CObject_construct(self);
        self->vtable = CCharacterVtable;
        CTextureAnime_construct(AddressOf(self, texAnime));
        MotionParam_construct(AddressOf(self, motion));
        MotionParam_construct(AddressOf(self, shadowMotion));
        game_construct_array(AddressOf(self, motions), MotionParam_construct.address, 0, 128, 8);
        game_construct_array(AddressOf(self, shadowMotions), MotionParam_construct.address, 0, 128, 8);
        game_construct_array(AddressOf(self, pointLights[0]), CFakePointLight_construct.address, 0, 48, 2);
        self->vtable->initialize(self);
    }

    // void CCharacter::Initialize(): a character reset: its frames, motions, events, lights, foot sounds and texture
    // animations.
    DC_FUNCTION(0x1399d0, "Initialize__10CCharacterFv", int, CCharacter_Initialize, (Pointer<CCharacter> self))
    {
        Frame<0x50> frame;
        Pointer<FVector> tint(frame + 0x40);
        CObject_Initialize(self, 1.0f);
        self->rootFrame = nullptr;
        self->motionNo = 0;
        self->partFrame = nullptr;
        self->motionOverride = -1.0f;
        self->frameData = 0;
        self->shadowFrameData = 0;
        self->motion.motionInfo = nullptr;
        self->wordC6C = 0;
        self->motion.word78 = 0;
        self->motion.frameInf = 0;
        self->motion.word6C = 0;
        self->motion.word68 = 0;
        self->motion.word70 = 0;
        self->motion.word74 = 0;
        copyBlock(AddressOf(self, shadowMotion), AddressOf(self, motion), 128, 32);
        self->shadowMotion.frameInf = 0;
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
            int address = self.address + (motionType << 7);
            memset(address + 1056, 0, 128);
            memset(address + 2080, 0, 128);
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
        *tint = {0.0f, 0.0f, 0.0f, 0.0f};
        for (int i = 0; turn(i < 2); i++)
            sceVu0CopyVector(self.address + (i << 4) + 3248, tint);
        sceVu0CopyVector(AddressOf(self, tint[0]), tint);
        self->motionTypes[0] = AddressOf(self, motion);
        self->shadowMotionTypes[0] = AddressOf(self, shadowMotion);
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
        Pointer<FVector> color(frame + 0x90);
        Pointer<FVector> color2(frame + 0xa0);
        Pointer<FMatrix> light(frame + 0xb0);
        Pointer<FMatrix> color3(frame + 0xf0);
        Pointer<FMatrix> color4(frame + 0x130);
        Pointer<FMatrix> light2(frame + 0x170);
        Pointer<FVector> position(frame + 0x1b0);
        Pointer<FVector> delta(frame + 0x1c0);
        if (self->rootFrame)
        {
            CFrame_SetPosition2(self->rootFrame, self->position.x, self->position.y, self->position.z);
            CFrame_SetRotation(self->rootFrame, self->rotation.x, self->rotation.y, self->rotation.z);
            CFrame_SetScale2(self->rootFrame, self->scale.x, self->scale.y, self->scale.z);
        }
        int flag = 1;
        if (self->lightScale >= 1.0f)
            flag = 0;
        int light3 = flag & 255;
        MGGetAmbient(color);
        MGGetPLight(light, color3);
        sceVu0CopyMatrix(color4, color3);
        sceVu0CopyMatrix(light2, light);
        sceVu0CopyVector(color2, color);
        int i = 3;
        for (int pointLight = 0; turn(pointLight < 2); pointLight++)
        {
            if (0.0f != titleLightSet->dirX[i + 92] || 0.0f != titleLightSet->dirY[i + 92] || 0.0f != titleLightSet->dirZ[i + 92])
                break;
            if (self->pointLights[pointLight].active)
            {
                self->vtable->getPositionPtr(self, position);
                sceVu0SubVector(delta, AddressOf(self, pointLights[pointLight]), position);
                Float distance = DistVector(delta);
                if (distance <= self->pointLights[pointLight].farDist)
                {
                    sceVu0Normalize(delta, delta);
                    titleLightSet->dirX[i + 44] = delta->x;
                    titleLightSet->dirY[i + 44] = delta->y;
                    titleLightSet->dirZ[i + 44] = delta->z;
                    Float farDist = 1.0f;
                    Float nearDist = self->pointLights[pointLight].nearDist;
                    if (distance > nearDist)
                        farDist = 1.0f - (distance - nearDist) / (self->pointLights[pointLight].farDist - nearDist);
                    titleLightSet->colours[i + 11].x = self->pointLights[pointLight].colorR * farDist;
                    titleLightSet->colours[i + 11].y = self->pointLights[pointLight].colorG * farDist;
                    titleLightSet->colours[i + 11].z = self->pointLights[pointLight].colorB * farDist;
                    titleLightSet->colours[i + 11].w = self->pointLights[pointLight].colorA;
                    i--;
                    if (i < 3)
                        break;
                }
            }
        }
        if (light3)
        {
            sceVu0ScaleVectorXYZ(color, color, self->lightScale);
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                light3 = int(AddressOf(titleLightSet, dirX[i2 * 4]).address) + 240;
                sceVu0ScaleVectorXYZ(light3, light3, self->lightScale);
            }
        }
        color->x += self->ambientAddR + self->tint[0];
        color->y += self->ambientAddG + self->tint[1];
        color->z += self->ambientAddB + self->tint[2];
        if (self->ambientAlpha >= 0.0f)
            color->w = self->ambientAlpha;
        MGSetAmbient(color);
        MGSetPLight(light, color3);
        MGDraw(self->rootFrame);
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            Pointer<CCloth> cloth(self->cloths[i2]);
            if (cloth)
                CCloth_Draw(cloth);
        }
        MGSetAmbient(color2);
        MGSetPLight(light2, color4);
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
        if (self->rootFrame)
            CFrame_SetRotation(self->rootFrame, x, y, z);
        if (self->partFrame)
            CFrame_SetRotation(self->partFrame, x, y, z);
    }

    // void CCharacter::SetScale(float, float, float): the scale set on the character and its frame.
    DC_FUNCTION(0x139250, "SetScale__10CCharacterFfff", void, CCharacter_SetScale2, (Pointer<CCharacter> self, Float x, Float y, Float z))
    {
        CObject_SetScale2(self, x, y, z);
        if (self->rootFrame)
            CFrame_SetScale2(self->rootFrame, x, y, z);
        if (self->partFrame)
            CFrame_SetScale2(self->partFrame, x, y, z);
    }

    // void CCharacter::ClearEvent(int): an event slot (or all of them) cleared.
    DC_FUNCTION(0x138300, "ClearEvent__10CCharacterFi", void, CCharacter_ClearEvent, (Pointer<CCharacter> self, int motion2))
    {
        for (int event = 0; turn(event < 32); event++)
        {
            if (motion2 < 0 || self->events[event].motion == motion2)
            {
                self->events[event].sound = -1;
                self->events[event].frame = -1;
                self->events[event].word10 = 0;
            }
        }
    }

    // void CCharacter::ClearPointLight(): the point lights cleared.
    DC_FUNCTION(0x137ea0, "ClearPointLight__10CCharacterFv", void, CCharacter_ClearPointLight, (Pointer<CCharacter> self))
    {
        for (int pointLight = 0; turn(pointLight < 2); pointLight++)
        {
            self->pointLights[pointLight].active = 0;
            self->pointLights[pointLight].positionW = Float(-1.0f).bits;
        }
    }

    // CNPCharacter::CNPCharacter(): a villager set up (CCharacter's), then its own fields and vtable.
    DC_FUNCTION(0x156a70, "__ct__12CNPCharacterFv", void, CNPCharacter_construct, (Pointer<CNPCharacter> self))
    {
        CObject_construct2(self, 1.0f);
        self->vtable = CCharacterVtable;
        CTextureAnime_construct2(AddressOf(self, texAnime), 0, 0);
        game_construct_array(AddressOf(self, motions), MotionParam_construct.address, 0, 128, 8);
        game_construct_array(AddressOf(self, shadowMotions), MotionParam_construct.address, 0, 128, 8);
        game_construct_array(AddressOf(self, pointLights[0]), CFakePointLight_construct.address, 0, 48, 2);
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
        self->ambientAddR = 0.0f;
        self->ambientAddG = 0.0f;
        self->ambientAddB = 0.0f;
        self->ambientAlpha = 0.0f;
        self->fadeStep = 0;
        self->fadeStepOnce = -1;
        self->bodyRadius = 7.0f;
        self->textureGroup = 0;
        self->word1468 = 0;
        self->talkVariants = 0;
        self->homeReady = 0;
        self->name[0] = 0;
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
            self->ambientAlpha += Float(fadeStep);
        else
            self->ambientAlpha -= Float(fadeStep);
        if (self->ambientAlpha < 0.0f)
            self->ambientAlpha = 0.0f;
        if (self->ambientAlpha > 128.0f)
            self->ambientAlpha = 128.0f;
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
        Float z2 = (z - vector->z) / (vector2->z - vector->z);
        vector3->x = x + z2 * (vector2->x - x);
        vector3->y = vector->y + z2 * (vector2->y - vector->y);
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
        int count = 0;
        int count2 = 0;
        int count3 = 0;
        int i6 = 0;
        int i7 = 0;
        int i8 = 0;
        int i9;
        for (i9 = 0; turn(i9 < 3); i9++)
        {
            scissiorFrame->depthA[i9] = matrix2.as<FVector>()[i9].z - z;
            scissiorFrame->depthB[i9] = matrix3.as<FVector>()[i9].z - z;
            if (scissiorFrame->depthA[i9] <= 0.0f)
                count2++;
            else
                i2++;
            if (scissiorFrame->depthB[i9] <= 0.0f)
                count3++;
            else
                count++;
        }
        Float depthA = scissiorFrame->depthA[1];
        Float depthA2 = scissiorFrame->depthA[0] * depthA;
        if (depthA2 < 0.0f)
            i6 = 1;
        Float depthA3 = scissiorFrame->depthA[2];
        Float productAC = depthA * depthA3;
        if (productAC < 0.0f)
            i6++;
        Float depthA4 = depthA3 * scissiorFrame->depthA[0];
        if (depthA4 < 0.0f)
            i6++;
        Float depthB = scissiorFrame->depthB[1];
        Float depthB2 = scissiorFrame->depthB[0] * depthB;
        if (depthB2 < 0.0f)
            i8 = 1;
        Float depthB3 = scissiorFrame->depthB[2];
        Float productBC = depthB * depthB3;
        if (productBC < 0.0f)
            i8++;
        Float depthB4 = depthB3 * scissiorFrame->depthB[0];
        if (depthB4 < 0.0f)
            i8++;
        Float productAB = scissiorFrame->depthA[0] * scissiorFrame->depthB[0];
        if (productAB < 0.0f)
            i7 = 1;
        Float productA = depthA * depthB;
        if (productA < 0.0f)
            i7++;
        Float productC = depthA3 * depthB3;
        if (productC < 0.0f)
            i7++;
        int clippedCount = i7 + (i6 + i8);
        int result;
        if (!clippedCount)
        {
            for (int i10 = 0; turn(i10 < 5); i10++)
                matrix.as<Quad>()[i10] = *matrix2.as<Quad>();
            result = 0;
        }
        else
        {
            if (clippedCount == 4 && !i7)
            {
                if (depthA2 < 0.0f)
                {
                    i = 1;
                    zcross(z, matrix2, AddressOf(matrix2, m10), matrix);
                }
                if (productAC < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m10), AddressOf(matrix2, m20), matrix.as<FVector>() + vertex);
                }
                if (depthA4 < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m20), matrix2, matrix.as<FVector>() + vertex);
                }
                if (scissiorFrame->depthB[0] * depthB3 < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, matrix3, AddressOf(matrix3, m20), matrix.as<FVector>() + vertex);
                }
                if (depthB3 * depthB < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix3, m20), AddressOf(matrix3, m10), matrix.as<FVector>() + vertex);
                }
                if (depthB * scissiorFrame->depthB[0] < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix3, m10), matrix3, matrix.as<FVector>() + vertex);
                }
            }
            else if (uint32_t(clippedCount - 3) < 2)
            {
                if (productAB < 0.0f)
                {
                    i = 1;
                    zcross(z, matrix2, matrix3, matrix);
                }
                if (depthA2 < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, matrix2, AddressOf(matrix2, m10), matrix.as<FVector>() + vertex);
                }
                if (depthB2 < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, matrix3, AddressOf(matrix3, m10), matrix.as<FVector>() + vertex);
                }
                if (productA < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m10), AddressOf(matrix3, m10), matrix.as<FVector>() + vertex);
                }
                if (productBC < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix3, m10), AddressOf(matrix3, m20), matrix.as<FVector>() + vertex);
                }
                if (productAC < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m10), AddressOf(matrix2, m20), matrix.as<FVector>() + vertex);
                }
                if (productC < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m20), AddressOf(matrix3, m20), matrix.as<FVector>() + vertex);
                }
                if (depthA4 < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix2, m20), matrix2, matrix.as<FVector>() + vertex);
                }
                if (depthB4 < 0.0f)
                {
                    int vertex = i;
                    i++;
                    zcross(z, AddressOf(matrix3, m20), matrix3, matrix.as<FVector>() + vertex);
                }
            }
            else if (clippedCount == 5)
            {
                i2 = 0;
                int flag = 0;
                if (productAB < 0.0f)
                {
                    i = 1;
                    zcross(z, matrix2, matrix3, matrix);
                }
                else if (productA < 0.0f)
                {
                    i = 1;
                    zcross(z, AddressOf(matrix2, m10), AddressOf(matrix3, m10), matrix);
                    i2 = 1;
                }
                else if (productC < 0.0f)
                {
                    i = 1;
                    zcross(z, AddressOf(matrix2, m20), AddressOf(matrix3, m20), matrix);
                    i2 = 2;
                }
                for (int i10 = 0; turn(i10 < 3); i10++)
                {
                    int next = i2 + 1;
                    if (next >= 3)
                        next = 0;
                    if (!flag)
                    {
                        values[52] = next << 2;
                        if (scissiorFrame->depthA[i2] * asFloat(*Pointer<uint32_t>(values[52] + values.address + 240)) < 0.0f)
                        {
                            int vertex = i;
                            i++;
                            zcross(z, matrix2.as<FVector>() + i2, matrix2.as<FVector>() + next, matrix.as<FVector>() + vertex);
                            flag = 0;
                        }
                        if (scissiorFrame->depthB[i2] * asFloat(*Pointer<uint32_t>(values[52] + values.address + 256)) < 0.0f)
                        {
                            int vertex = i;
                            i++;
                            zcross(z, matrix3.as<FVector>() + i2, matrix3.as<FVector>() + next, matrix.as<FVector>() + vertex);
                            flag = 1;
                        }
                    }
                    else
                    {
                        values[56] = next << 2;
                        if (scissiorFrame->depthB[i2] * asFloat(*Pointer<uint32_t>(values[56] + values.address + 256)) < 0.0f)
                        {
                            int vertex = i;
                            i++;
                            zcross(z, matrix3.as<FVector>() + i2, matrix3.as<FVector>() + next, matrix.as<FVector>() + vertex);
                            flag = 1;
                        }
                        if (scissiorFrame->depthA[i2] * asFloat(*Pointer<uint32_t>(values[56] + values.address + 240)) < 0.0f)
                        {
                            int vertex = i;
                            i++;
                            zcross(z, matrix2.as<FVector>() + i2, matrix2.as<FVector>() + next, matrix.as<FVector>() + vertex);
                            flag = 0;
                        }
                    }
                    i2++;
                    if (i2 >= 3)
                        i2 = 0;
                }
            }
            else
                printf("%d*******\n", clippedCount, count2, count3, i6, i7, i8, i9);
            if (!i)
            {
                for (int i10 = 0; turn(i10 < 5); i10++)
                    matrix.as<Quad>()[i10] = *matrix2.as<Quad>();
            }
            else
            {
                for (int i10 = i; turn(i10 < 5); i10++)
                    matrix.as<Quad>()[i10] = matrix.as<Quad>()[i10 - i];
            }
            result = i;
        }
        return result;
    }

    // CVisualVu1::SetMDTDataAddress(unsigned int *): a leaf (no calls).
    DC_FUNCTION(0x137e80, "SetMDTDataAddress__10CVisualVu1FPUi", void, CVisualVu1_SetMDTDataAddress, (Pointer<CVisualVu1> self, Pointer<int> unused))
    {
    }

    // CVisualVu1::GetMDTDataAddress(): a leaf (no calls).
    DC_FUNCTION(0x137e90, "GetMDTDataAddress__10CVisualVu1Fv", int, CVisualVu1_GetMDTDataAddress, (Pointer<CVisualVu1> self))
    {
        return 0;
    }

    // CCharacter::SetPointLight(float *, float, float, float, float, float, float): it calls sceVu0CopyVector.
    DC_FUNCTION(0x137ee0, "SetPointLight__10CCharacterFPfffffff", int, CCharacter_SetPointLight, (Pointer<CCharacter> self, Pointer<Float> lightParams, Float nearDist, Float farDist, Float colorR, Float colorG, Float colorB, Float colorA))
    {
        for (int pointLight = 0; turn(pointLight < 2); pointLight++)
        {
            if (!self->pointLights[pointLight].active)
            {
                self->pointLights[pointLight].active = 1;
                sceVu0CopyVector(AddressOf(self, pointLights[pointLight]), lightParams);
                self->pointLights[pointLight].positionW = lightParams[3].bits;
                self->pointLights[pointLight].nearDist = nearDist;
                self->pointLights[pointLight].farDist = farDist;
                self->pointLights[pointLight].colorR = colorR;
                self->pointLights[pointLight].colorG = colorG;
                self->pointLights[pointLight].colorB = colorB;
                self->pointLights[pointLight].colorA = colorA;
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
        int event = 0;
        for (;;)
        {
            if (event >= 32)
                return;
            loopTurned();
            if (Float(self->events[event].frame) < 0.0f)
                break;
            event++;
        }
        self->events[event].frame = fptosi(frame2);
        self->events[event].kind = kind;
        self->events[event].sound = sound2;
        self->events[event].motion = motion2;
    }

    // CCharacter::SetMotionCamera(CCamera *): a leaf (no calls).
    DC_FUNCTION(0x138370, "SetMotionCamera__10CCharacterFP7CCamera", void, CCharacter_SetMotionCamera, (Pointer<CCharacter> self, Pointer<CCamera> camera2))
    {
        for (int motionType = 0; turn(motionType < 8); motionType++)
        {
            if (self->motionTypes[motionType])
                self->motionTypes[motionType]->state.camera = camera2;
        }
    }

    // CCharacter::GetMotionInfo(int): it calls CCharacter::GetMotionParam.
    DC_FUNCTION(0x138470, "GetMotionInfo__10CCharacterFi", Pointer<MotionInfo>, CCharacter_GetMotionInfo, (Pointer<CCharacter> self, int frame2))
    {
        Frame<0x20> frame;
        Pointer<int> offset(frame + 0x1c);
        Pointer<MotionSlot> motionParam = CCharacter_GetMotionParam(self, frame2, offset, 0, 0, 0);
        if (!motionParam)
            return nullptr;
        if (!motionParam->motionInfo)
            return nullptr;
        return motionParam->motionInfo + *offset;
    }

    // CCharacter::GetNowTime(): it calls CCharacter::GetMotionParam.
    DC_FUNCTION(0x1384e0, "GetNowTime__10CCharacterFv", Float, CCharacter_GetNowTime, (Pointer<CCharacter> self))
    {
        Frame<0x20> frame;
        Pointer<int> offset(frame + 0x1c);
        Pointer<MotionSlot> motionParam = CCharacter_GetMotionParam(self, self->motionNo, offset, 0, 0, 0);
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
        Pointer<FVector> position(frame + 0x30);
        Pointer<FVector> vector(frame + 0x40);
        if (!self->partFrame)
            return;
        *vector = {0.0f, 1.0f, 0.0f, 0.0f};
        CFrame_SetScale2(self->partFrame, self->scale.x, self->scale.y, self->scale.z);
        self->vtable->getRotationPtr(self, position);
        CFrame_SetRotation(self->partFrame, position->x, position->y, position->z);
        self->vtable->getPositionPtr(self, position);
        CFrame_SetPosition(self->partFrame, position);
        position->y -= 12.8f;
        MGDrawShadowFast(self->partFrame, position, vector);
    }

    // CCharacter::DeleteExtendTexture(int): it calls CTextureAnime::LoadCFGFile, CTextureManager::DeleteTextureBlock,
    // CTextureManager::LoadTextureBlockEX.
    DC_FUNCTION(0x1398d0, "DeleteExtendTexture__10CCharacterFi", void, CCharacter_DeleteExtendTexture, (Pointer<CCharacter> self, int slot))
    {
        Frame<0x50> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x30);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x3c);
        if (self->infoCopy)
            CTextureAnime_LoadCFGFile(AddressOf(self, texAnime), self->infoCopy, self->infoSize);
        if (!self->texNames[1] && !self->texNames[2] && !self->texNames[3])
            return;
        textureFileEntry->slot = slot;
        textureFileEntry->value = 0;
        textureFileEntry->name = self->texNames[0];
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
    DC_FUNCTION(0x154fc0, "SetPos__10CActionSeqFPf", void, CActionSeq_SetPos, (Pointer<CActionSeq> self, Pointer<Float> target))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 1;
        sceVu0CopyVector(AddressOf(nextStep, params[0]), target);
        sceVu0CopyVector(AddressOf(self, lastTarget), target);
        nextStep->frames = 0;
    }

    // CActionSeq::RotRefSeq(float *, float): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x155040, "RotRefSeq__10CActionSeqFPff", void, CActionSeq_RotRefSeq, (Pointer<CActionSeq> self, Pointer<Float> target, Float params))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 4;
        sceVu0CopyVector(AddressOf(nextStep, params[0]), target);
        nextStep->params[3] = params;
        nextStep->frames = 0;
    }

    // CActionSeq::RotAngleSeq(float, float): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1550b0, "RotAngleSeq__10CActionSeqFff", void, CActionSeq_RotAngleSeq, (Pointer<CActionSeq> self, Float params, Float params2))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 6;
        nextStep->params[0] = 0.0f;
        nextStep->params[1] = params;
        nextStep->params[2] = 0.0f;
        nextStep->params[3] = params2;
        nextStep->frames = 0;
    }

    // CActionSeq::RotMoveSeq(float): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155110, "RotMoveSeq__10CActionSeqFf", void, CActionSeq_RotMoveSeq, (Pointer<CActionSeq> self, Float params))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 5;
        nextStep->params[3] = params;
        nextStep->frames = 0;
    }

    // CActionSeq::ClearRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155160, "ClearRotSeq__10CActionSeqFv", void, CActionSeq_ClearRotSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 7;
        nextStep->frames = 0;
    }

    // CActionSeq::WaitRotSeq(): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1551a0, "WaitRotSeq__10CActionSeqFv", void, CActionSeq_WaitRotSeq, (Pointer<CActionSeq> self))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 8;
        nextStep->frames = 0;
    }

    // CActionSeq::SetRot(float *): it calls CActionSeq::NextMoveSeq, sceVu0CopyVector.
    DC_FUNCTION(0x1551e0, "SetRot__10CActionSeqFPf", void, CActionSeq_SetRot, (Pointer<CActionSeq> self, Pointer<Float> angles))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 10;
        sceVu0CopyVector(AddressOf(nextStep, params[0]), angles);
        nextStep->frames = 0;
    }

    // CActionSeq::SetDelayRot(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155240, "SetDelayRot__10CActionSeqFi", void, CActionSeq_SetDelayRot, (Pointer<CActionSeq> self, int frames))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 11;
        nextStep->frames = frames;
    }

    // CActionSeq::MotionTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x155280, "MotionTrg__10CActionSeqFi", void, CActionSeq_MotionTrg, (Pointer<CActionSeq> self, int frames))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 14;
        nextStep->frames = frames;
    }

    // CActionSeq::AnimeTrg(int): it calls CActionSeq::NextMoveSeq.
    DC_FUNCTION(0x1552c0, "AnimeTrg__10CActionSeqFi", void, CActionSeq_AnimeTrg, (Pointer<CActionSeq> self, int frames))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMoveSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 18;
        nextStep->frames = frames;
    }

    // CActionSeq::MotionSeq(int, int, float, int): it calls CActionSeq::NextMotionSeq.
    DC_FUNCTION(0x155300, "MotionSeq__10CActionSeqFiifi", void, CActionSeq_MotionSeq, (Pointer<CActionSeq> self, int params, int params2, Float params3, int motionFlags))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextMotionSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 12;
        nextStep->frames = 0;
        nextStep->params[0].bits = params;
        nextStep->params[1].bits = params2;
        nextStep->params[2] = params3;
        nextStep->params[3].bits = motionFlags & 4;
    }

    // CActionSeq::AnimeSeq(int, int, int, int): it calls CActionSeq::NextAnimeSeq.
    DC_FUNCTION(0x155380, "AnimeSeq__10CActionSeqFiiii", void, CActionSeq_AnimeSeq, (Pointer<CActionSeq> self, int params, int params2, int frames, int params3))
    {
        Pointer<ActSeq> nextStep = CActionSeq_NextAnimeSeq(self);
        if (!nextStep)
            return;
        nextStep->kind = 15;
        nextStep->frames = frames;
        nextStep->params[0].bits = params;
        nextStep->params[1].bits = params2;
        nextStep->params[2] = 0.0f;
        if (frames <= 0)
            return;
        nextStep->params[2].bits = params3;
    }

    // CActionSeq::CheckEnd(): a leaf (no calls).
    DC_FUNCTION(0x155400, "CheckEnd__10CActionSeqFv", int, CActionSeq_CheckEnd, (Pointer<CActionSeq> self))
    {
        int flag = 0;
        if (!self->motionHead)
            flag = 1;
        else if (self->motionHead->params[1].bits != 7)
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
        Pointer<FVector> position(frame + 0x30);
        Pointer<FVector> delta(frame + 0x40);
        Pointer<FVector> target(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        if (!CNPCharacter_CheckSeq(self))
            return;
        if (!self->seqOn)
            return;
        Pointer<NpcSeq> nowSeq = CNPCharacter_GetNowSeq(self);
        self->vtable->getPositionPtr(self, position);
        if (nowSeq->kind == 2)
        {
            nowSeq->waitFrames--;
            if (nowSeq->waitFrames < 0)
                CNPCharacter_NextSeq(self);
            self->motionNo = 0;
            self->motionFlags = 0;
            self->motionOverride = -1.0f;
            return;
        }
        if (nowSeq->kind != 1)
            return;
        sceVu0SubVector(delta, AddressOf(nowSeq, target), position);
        delta->y = 0.0f;
        sceVu0Normalize(delta, delta);
        sceVu0ScaleVector(delta, delta, nowSeq->speed);
        sceVu0CopyVector(vector, position);
        vector->y = nowSeq->target.y;
        Float distance = DistVector2(AddressOf(nowSeq, target), vector);
        if (distance <= nowSeq->speed)
        {
            sceVu0CopyVector(target, AddressOf(nowSeq, target));
            CNPCharacter_NextSeq(self);
            self->motionNo = 0;
            self->motionFlags = 0;
            self->motionOverride = -1.0f;
        }
        else
            sceVu0AddVector(target, position, delta);
        Float angle = atan2f(delta->x, delta->z);
        Float turned = AngleInterpolate(self->rotation.y, angle, 0.1f, 0);
        self->vtable->setRotationXyz(self, 0.0f, turned, 0.0f);
        self->vtable->setPositionPtr(self, target);
        self->motionNo = 1;
        self->motionFlags = 0;
        self->motionOverride = -1.0f;
    }

    // CNPCharacter::SetSeq(float *, float): it calls CNPCharacter::GetNextSeq, sceVu0CopyVector.
    DC_FUNCTION(0x1563a0, "SetSeq__12CNPCharacterFPff", void, CNPCharacter_SetSeq, (Pointer<CNPCharacter> self, Pointer<Float> goal, Float speed2))
    {
        Pointer<NpcSeq> nextSeq = CNPCharacter_GetNextSeq(self);
        nextSeq->kind = 1;
        sceVu0CopyVector(AddressOf(nextSeq, target), goal);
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
        Pointer<FVector> position(frame + 0x50);
        Pointer<FVector> delta(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> sum(frame + 0x80);
        Pointer<FVector> sum2(frame + 0x90);
        Pointer<FVector> sum3(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        self->vtable->getPositionPtr(self, position);
        Float bodyRadius = self->bodyRadius;
        if (bodyRadius < 2.0f)
            bodyRadius = 2.0f;
        sceVu0SubVector(delta, pos, position);
        delta->y = 0.0f;
        Float distance = DistVector(delta);
        if (distance > 4.0f * bodyRadius || distance < bodyRadius)
            return 0;
        Float shopTalkScale = self->shopTalkScale;
        Float y = position->y;
        Float posY = pos[1];
        if (y + shopTalkScale < posY)
            return 0;
        if (y - shopTalkScale > posY)
            return 0;
        sceVu0Normalize(delta, delta);
        *sum = {20.0f * -delta->z, 30.0f, 20.0f * delta->x, 1.0f};
        sceVu0CopyVector(sum2, sum);
        sum2->x = -sum->x;
        sum2->z = -sum->z;
        sceVu0CopyVector(sum3, sum);
        sum3->y = -30.0f;
        sceVu0CopyVector(vector2, sum2);
        vector2->y = -30.0f;
        sceVu0ScaleVector(vector, delta, bodyRadius);
        sceVu0AddVector(vector, vector, position);
        sceVu0AddVector(sum, sum, vector);
        sceVu0AddVector(sum2, sum2, vector);
        sceVu0AddVector(sum3, sum3, vector);
        sceVu0AddVector(vector2, vector2, vector);
        sceVu0CopyVector(poly, sum);
        sceVu0CopyVector(poly + 16, sum2);
        sceVu0CopyVector(poly + 32, sum3);
        sceVu0CopyVector(poly + 48, delta);
        sceVu0CopyVector(poly + 80, sum3);
        sceVu0CopyVector(poly + 96, sum2);
        sceVu0CopyVector(poly + 112, vector2);
        sceVu0CopyVector(poly + 128, delta);
        return 2;
    }

    // CCharacter::SetPosition(CVector3<f>): it calls CCharacter::SetPosition.
    DC_FUNCTION(0x139110, "SetPosition__10CCharacterF11CVector3<f>", int, CCharacter_SetPosition2, (Pointer<CCharacter> self, int pos))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        Quad quad = *Pointer<Quad>(pos);
        *vector.as<Quad>() = quad;
        CCharacter_SetPosition3(self, vector->x, vector->y, vector->z);
        return quad.low;
    }

    // CCharacter::SetRotation(CVector3<f>): it calls CCharacter::SetRotation.
    DC_FUNCTION(0x139210, "SetRotation__10CCharacterF11CVector3<f>", int, CCharacter_SetRotation2, (Pointer<CCharacter> self, int angles))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        Quad quad = *Pointer<Quad>(angles);
        *vector.as<Quad>() = quad;
        CCharacter_SetRotation3(self, vector->x, vector->y, vector->z);
        return quad.low;
    }

    // CCharacter::LoadPackData(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *): a leaf (no calls).
    DC_FUNCTION(0x1397f0, "LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>", int, CCharacter_LoadPackData, (Pointer<CCharacter> self, Pointer<int> readBuffer, Pointer<char> packNames, int alloc, int alloc2))
    {
        return callAt<int>(self->vtable->loadPackDataAlloc3, self, readBuffer, packNames, alloc, alloc, alloc2);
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
        Pointer<int> offset(frame + 0x9c);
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
                    sceVu0CopyVector(AddressOf(self, position), AddressOf(moveHead, params[0]));
                    sceVu0CopyVector(AddressOf(self, moveStart), AddressOf(moveHead, params[0]));
                    self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                    self->moveFrame = 0;
                }
                else
                {
                    sceVu0SubVector(delta, AddressOf(moveHead, params[0]), AddressOf(self, moveStart));
                    sceVu0ScaleVector(delta, delta, Float(self->moveFrame) / Float(moveHead->frames));
                    sceVu0AddVector(AddressOf(self, position), AddressOf(self, moveStart), delta);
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
                                        sceVu0CopyVector(AddressOf(self, position), AddressOf(moveHead, params[0]));
                                        sceVu0CopyVector(AddressOf(self, moveStart), AddressOf(moveHead, params[0]));
                                        self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                                        self->moveFrame = 0;
                                    }
                                }
                                else
                                {
                                    sceVu0CopyVector(AddressOf(self, rotation), AddressOf(moveHead, params[0]));
                                    sceVu0CopyVector(AddressOf(self, rotation), AddressOf(moveHead, params[0]));
                                    self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                                    self->moveFrame = 0;
                                }
                            }
                            else
                            {
                                self->rotMode = 1;
                                self->rotDone = 0;
                                sceVu0CopyVector(AddressOf(self, turnTarget), AddressOf(moveHead, params[0]));
                                self->moveHead = Pointer<ActSeq>(DeleteSeq(moveHead));
                            }
                        }
                        else
                        {
                            self->rotMode = 3;
                            self->rotDone = 0;
                            sceVu0CopyVector(AddressOf(self, turnTarget), AddressOf(moveHead, params[0]));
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
                    sceVu0CopyVector(AddressOf(self, turnTarget), AddressOf(moveHead, params[0]));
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
                    sceVu0CopyVector(AddressOf(self, rotation), AddressOf(rotQueue, params[0]));
                    sceVu0CopyVector(AddressOf(self, turnStart), AddressOf(rotQueue, params[0]));
                    self->rotQueue = Pointer<ActSeq>(DeleteSeq(rotQueue));
                    self->rotFrame = 0;
                }
                else
                {
                    sceVu0SubVector(delta2, AddressOf(rotQueue, params[0]), AddressOf(self, turnStart));
                    sceVu0ScaleVector(delta2, delta2, Float(self->rotFrame) / Float(rotQueue->frames));
                    sceVu0AddVector(AddressOf(self, rotation), AddressOf(self, turnStart), delta2);
                }
                break;
            }
            sceVu0CopyVector(AddressOf(self, rotation), AddressOf(rotQueue, params[0]));
            sceVu0CopyVector(AddressOf(self, turnStart), AddressOf(rotQueue, params[0]));
            self->rotQueue = Pointer<ActSeq>(DeleteSeq(rotQueue));
            self->rotFrame = 0;
        }
        if (self->rotMode && !self->rotDelay)
        {
            *delta3 = {0.0f, 0.0f, 0.0f, 0.0f};
            if (self->rotMode == 1)
                sceVu0SubVector(delta3, AddressOf(self, turnTarget), AddressOf(self, position));
            if (self->rotMode == 4)
                sceVu0CopyVector(delta3, AddressOf(self, turnTarget));
            if (self->rotMode == 2)
                sceVu0SubVector(delta3, AddressOf(self, position), AddressOf(self, moveStart));
            if (self->rotMode == 3)
            {
                Float turned = AngleInterpolate(self->rotation.y, self->turnTarget.y, self->turnTarget.w, 0);
                self->rotation.y = turned;
                if (!AngleCmp(turned, self->turnTarget.y, 0.001f))
                    self->rotDone = 1;
            }
            else
            {
                if (0.0f == delta3->x && 0.0f == delta3->z)
                    self->rotDone = 1;
                else
                {
                    Float angle = atan2f(delta3->x, delta3->z);
                    Float turned = AngleInterpolate(self->rotation.y, angle, self->turnTarget.w, 0);
                    self->rotation.y = turned;
                    if (!AngleCmp(turned, angle, 0.001f))
                        self->rotDone = 1;
                }
            }
        }
        self->rotDelay--;
        if (self->rotDelay < 0)
            self->rotDelay = 0;
        if (self->chara)
        {
            Float nowTime = CCharacter_GetNowTime(self->chara);
            if (self->motionHead)
            {
                int param = self->motionHead->params[0].bits;
                if (param == self->chara->motionNo)
                {
                    Pointer<MotionInfo> motionInfo = CCharacter_GetMotionInfo(self->chara, param);
                    if (motionInfo && self->motionHead->params[1].bits == 7)
                    {
                        Float endFrame = Float(motionInfo->endFrame);
                        if (endFrame > nowTime && Float(motionInfo->startFrame) < nowTime && endFrame - motionInfo->step - 0.01f <= nowTime)
                        {
                            Pointer<MotionSlot> motionParam = CCharacter_GetMotionParam(self->chara, self->chara->motionNo, offset, 0, 0, 0);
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
                Pointer<CCharacter> chara = self->chara;
                if (chara)
                {
                    int motionFlags = 0;
                    int param = motionHead->params[1].bits;
                    if (param == 7 || param == 6)
                        motionFlags = 2;
                    param = motionHead->params[0].bits;
                    if (chara->motionNo != param)
                        motionFlags = motionFlags | motionHead->params[3].bits;
                    chara->motionNo = param;
                    chara->motionFlags = motionFlags;
                    chara->motionOverride = -1.0f;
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
        Pointer<CCharacter> chara = self->chara;
        if (!chara)
            return;
        chara->vtable->setPositionPtr(chara, AddressOf(self, position));
        *vector = {self->rotation.x, self->rotation.y, self->rotation.z, 0.0f};
        Float y = vector->y / 6.2831855f;
        fptosi(y);
        Float wholeTurns = Float(fptosi(y));
        y = vector->y - 3.1415927f * (2.0f * wholeTurns);
        vector->y = y;
        if (y > 3.1415927f)
            vector->y -= 6.2831855f;
        if (vector->y < -3.1415927f)
            vector->y += 6.2831855f;
        chara = self->chara;
        chara->vtable->setRotationPtr(chara, vector);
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
    DC_FUNCTION(0x143500, "__ct__13MAP_NPC_MODELFv", Pointer<DngNpc>, MAP_NPC_MODEL_construct, (Pointer<DngNpc> self))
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
