// The map's small effects (smoke, water spray, ripples: CEffectGroup particles a map's script or parts emit), and the
// frame counter that paces them. The counter and the three effects' textures left guest RAM for the native world
// (world.h: effect...), so the routines that read or write them are here, written register by register and resumable
// at each of their calls. The particles (CEffectParam, CEffectGroup) stay the original's.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"
#include "bozo/runtime_api.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void EffectMacroStep(float *pos): the effects' origin copied (0x266920), the frame counted, and the three
    // textures found (GetTexture(name, -1)).
    DC_FUNCTION(0x164b30, "EffectMacroStep__FPf", void, EffectMacroStep, (Address position))
    {
        World &w = world();
        sceVu0CopyVector(0x266920, int(position.address));
        ++w.effectFrame;
        w.effectSmokeTex = CTextureManager_GetTexture2(0x1c75870, 0x29a108, -1);
        w.effectSprayTex = CTextureManager_GetTexture2(0x1c75870, 0x29a110, -1);
        w.effectHamonTex = CTextureManager_GetTexture2(0x1c75870, 0x29a118, -1);
    }

    // void EffectSmoke(CEffectGroup *group, float *pos, float size, int every): every `every` frames, a smoke puff
    // (CEffectParam at sp + 0x50, kind 0x78) at pos, raised and scaled, half of them drifting (a random speed and
    // life on x and z), with the smoke texture's random quarter (64 x 64 of 128 x 128) and size by size. s2 pos,
    // s1 group, s0 the window (sp + 0x110); f20 size.
    DC_FUNCTION(0x164bd0, "EffectSmoke__FP12CEffectGroupPffi", void, EffectSmoke, (int group, int pos3, Float size, int every))
    {
        Frame<0x170> frame;
        Pointer<CEffectParam> effectParam(frame + 0x50);
        Pointer<FVector> vector(frame + 0x80);
        World &w = world();
        if (w.effectFrame % every)
            return;
        effectParam->texH = 0;
        effectParam->texW = 0;
        effectParam->texV = 0;
        effectParam->texU = 0;
        CEffectParam_Initialize(effectParam);
        sceVu0CopyVector(frame + 0x70, pos3);
        int rand2 = rand();
        int i = rand2 & 1;
        if (rand2 < 0 && i)
            i -= 2;
        if (i)
        {
            effectParam->swayFlags = 1;
            effectParam->waveAmpX = 0.3f * Float(rand()) / 2.1474836e+09f;
            int rand3 = rand();
            effectParam->waveFreqX = 3.1415927f / (30.0f + Float(rand3 * 20) / 2.1474836e+09f);
            effectParam->waveAmpZ = 0.3f * Float(rand()) / 2.1474836e+09f;
            int rand4 = rand();
            effectParam->waveFreqZ = 3.1415927f / (30.0f + Float(rand4 * 20) / 2.1474836e+09f);
        }
        effectParam->fadeMode = 2;
        effectParam->blend = 1;
        effectParam->alpha = 0.1f;
        sceVu0ScaleVector(vector.address, vector.address, 0.4f);
        Float f2 = Float(rand());
        vector->y += 0.2f + 0.2f * f2 / 2.1474836e+09f;
        effectParam->scaleVelX = 0.02f;
        effectParam->scaleVelY = 0.02f;
        effectParam->sizeX = size;
        effectParam->sizeY = size;
        effectParam->life = 120;
        effectParam->texture = w.effectSmokeTex;
        int rand3 = rand();
        int i2 = rand3 & 3;
        if (rand3 < 0 && i2)
            i2 -= 4;
        if (i2 == 3)
        {
            *Pointer<uint32_t>(frame + 0x160) = 64;
            *Pointer<uint32_t>(frame + 0x164) = 64;
            *Pointer<uint32_t>(frame + 0x168) = 64;
            *Pointer<uint32_t>(frame + 0x16c) = 64;
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(frame + 0x160);
        }
        else if (i2 == 2)
        {
            *Pointer<uint32_t>(frame + 0x150) = 0;
            *Pointer<uint32_t>(frame + 0x154) = 64;
            *Pointer<uint32_t>(frame + 0x158) = 64;
            *Pointer<uint32_t>(frame + 0x15c) = 64;
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(frame + 0x150);
        }
        else if (i2 == 1)
        {
            *Pointer<uint32_t>(frame + 0x140) = 64;
            *Pointer<uint32_t>(frame + 0x144) = 0;
            *Pointer<uint32_t>(frame + 0x148) = 64;
            *Pointer<uint32_t>(frame + 0x14c) = 64;
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(frame + 0x140);
        }
        else if (!i2)
        {
            *Pointer<uint32_t>(frame + 0x130) = 0;
            *Pointer<uint32_t>(frame + 0x134) = 0;
            *Pointer<uint32_t>(frame + 0x138) = 64;
            *Pointer<uint32_t>(frame + 0x13c) = 64;
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(frame + 0x130);
        }
        effectParam->width = 10.0f;
        effectParam->height = 10.0f;
        CEffectGroup_EnterEffect(group, effectParam);
    }

    // void EffectWaterSpray(CEffectGroup *group, float *pos, float *dir, int every, int phase): every `every` frames
    // (counted from phase), a drop (kind 0x28) at pos, thrown along dir with a random spread and lift, with the spray
    // texture's top-left 64 x 64. s3 group, s2 pos, s1 dir, s0 the window (sp + 0x120); f20/f21 the spread on x/z,
    // f22/f23 the speed's x/y.
    DC_FUNCTION(0x164f20, "EffectWaterSpray__FP12CEffectGroupPfPfii", void, EffectWaterSpray, (int group, int pos3, int dir2, int every, int phase))
    {
        Frame<0x150> frame;
        Pointer<CEffectParam> effectParam(frame + 0x60);
        World &w = world();
        if (!((w.effectFrame + phase) % every))
        {
            effectParam->texH = 0;
            effectParam->texW = 0;
            effectParam->texV = 0;
            effectParam->texU = 0;
            CEffectParam_Initialize(effectParam);
            sceVu0CopyVector(frame + 0x80, pos3);
            effectParam->fadeMode = 2;
            effectParam->blend = 1;
            effectParam->alpha = 0.5f;
            Float f2 = 0.2f * asFloat(*Pointer<uint32_t>(dir2));
            Float f3 = 0.2f * asFloat(*Pointer<uint32_t>(dir2 + 8));
            int rand2 = rand();
            Float f4 = asFloat(*Pointer<uint32_t>(dir2 + 4));
            Float f5 = 0.1f * f4 * (1.0f + Float(rand2) / 2.1474836e+09f);
            Float f6 = f5 + 0.5f * (asFloat(*Pointer<uint32_t>(dir2)) + asFloat(*Pointer<uint32_t>(dir2 + 8)));
            Float f7 = f4 + f5;
            effectParam->velX = f2 * Float(rand()) / 2.1474836e+09f - 0.5f * f2;
            effectParam->velZ = f2 * Float(rand()) / 2.1474836e+09f - 0.5f * f3 - 0.5f;
            effectParam->velY = 1.0f + 0.5f * Float(rand()) / 2.1474836e+09f;
            effectParam->accelY = -0.03f;
            effectParam->scaleVelX = f6 / 30.0f;
            effectParam->scaleVelY = f7 / 30.0f;
            effectParam->sizeX = 0.2f * f6;
            effectParam->sizeY = 0.2f * f7;
            effectParam->life = 40;
            effectParam->texture = w.effectSprayTex;
            *Pointer<uint32_t>(frame + 0x140) = 0;
            *Pointer<uint32_t>(frame + 0x144) = 0;
            *Pointer<uint32_t>(frame + 0x148) = 64;
            *Pointer<uint32_t>(frame + 0x14c) = 64;
            *Pointer<Quad>(frame + 0x120) = *Pointer<Quad>(frame + 0x140);
            effectParam->width = 10.0f;
            effectParam->height = 10.0f;
            CEffectGroup_EnterEffect(group, effectParam);
        }
    }

    // void EffectHamon(CEffectGroup *group, float *pos, float size): a ripple (kind 0x28, flat) at pos, grown from
    // size, with the ripple texture's 32 x 32. s2 pos, s1 group, s0 the window (sp + 0x110); f20 size.
    DC_FUNCTION(0x1651c0, "EffectHamon__FP12CEffectGroupPff", void, EffectHamon, (int group, int pos3, Float size))
    {
        Frame<0x140> frame;
        Pointer<CEffectParam> effectParam(frame + 0x50);
        effectParam->texH = 0;
        effectParam->texW = 0;
        effectParam->texV = 0;
        effectParam->texU = 0;
        CEffectParam_Initialize(effectParam);
        sceVu0CopyVector(frame + 0x70, pos3);
        effectParam->fadeMode = 2;
        effectParam->blend = 1;
        effectParam->alpha = 1.0f;
        effectParam->flat = 1;
        effectParam->life = 40;
        effectParam->scaleVelX = 0.025f;
        effectParam->scaleVelY = 0.025f;
        *Pointer<uint32_t>(frame + 0xd8) = 0x3ccccccd;
        effectParam->sizeX = 0.0f;
        effectParam->sizeY = 0.0f;
        *Pointer<uint32_t>(frame + 0xc8) = 0;
        effectParam->texture = world().effectHamonTex;
        *Pointer<uint32_t>(frame + 0x130) = 0;
        *Pointer<uint32_t>(frame + 0x134) = 0;
        *Pointer<uint32_t>(frame + 0x138) = 32;
        *Pointer<uint32_t>(frame + 0x13c) = 32;
        *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(frame + 0x130);
        effectParam->width = size;
        effectParam->height = size;
        CEffectGroup_EnterEffect(group, effectParam);
    }

    // CEffect::Step(int): it calls sceVu0AddVector, Sinf.
    DC_FUNCTION(0x1640c0, "Step__7CEffectFi", void, CEffect_Step, (Pointer<CEffect> self, int a1))
    {
        if (!self->active)
            return;
        self->frame++;
        if (self->life < self->frame)
        {
            self->frame = 0;
            self->active = 0;
        }
        int n = int(AddressOf(self, posX).address);
        sceVu0AddVector(n, n, int(AddressOf(self, gap030[0]).address));
        int n2 = int(AddressOf(self, gap030[0]).address);
        sceVu0AddVector(n2, n2, int(AddressOf(self, gap030[16]).address));
        if (self->posWaveFlags & 1)
        {
            Float f2 = Float(self->frame);
            if (self->waveAmpX > 0.0f)
            {
                Float sinf2 = Sinf(f2 * self->waveFreqX);
                self->posX += self->waveAmpX * sinf2;
            }
            if (self->waveAmpY > 0.0f)
            {
                Float sinf2 = Sinf(f2 * self->waveFreqY);
                self->posY += self->waveAmpY * sinf2;
            }
            if (self->waveAmpZ > 0.0f)
            {
                Float sinf2 = Sinf(f2 * self->waveFreqZ);
                self->posZ += self->waveAmpZ * sinf2;
            }
        }
        self->scaleX += self->scaleVelX;
        self->scaleY += self->scaleVelY;
        if (self->scaleWaveFlags & 1)
        {
            Float f2 = Float(self->frame);
            if (self->scaleWaveAmpX > 0.0f)
            {
                Float sinf2 = Sinf(f2 * self->scaleWaveFreqX);
                self->scaleX += self->scaleWaveAmpX * sinf2;
            }
            if (self->scaleWaveAmpY > 0.0f)
            {
                Float sinf2 = Sinf(f2 * self->scaleWaveFreqY);
                self->scaleY += self->scaleWaveAmpY * sinf2;
            }
        }
        Float f2 = self->alpha + self->alphaStep;
        self->alpha = f2;
        if (f2 < 0.0f)
            self->alpha = 0.0f;
        if (self->alpha <= 1.0f)
            return;
        self->alpha = 1.0f;
    }

    // CEffectParam::Initialize(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x164770, "Initialize__12CEffectParamFv", int, CEffectParam_Initialize, (Pointer<CEffectParam> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        self->life = 0;
        self->flat = 0;
        self->swayFlags = 0;
        self->sizeSwayFlags = 0;
        self->fadeMode = 0;
        self->alpha = 1.0f;
        self->blend = 0;
        self->height = 0.0f;
        self->width = 0.0f;
        self->posW = 0.0f;
        self->posZ = 0.0f;
        self->posY = 0.0f;
        self->posX = 0.0f;
        sceVu0CopyVector(int(AddressOf(self, velX).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, accelX).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, waveAmpX).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, waveFreqX).address), int(AddressOf(self, posX).address));
        self->sizeY = 1.0f;
        self->sizeX = 1.0f;
        sceVu0CopyVector(int(AddressOf(self, scaleVelX).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, scaleWaveAmpX).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, scaleWaveFreqX).address), int(AddressOf(self, posX).address));
        self->texture = 0;
        vector->x = 0.0f;
        vector->y = 0.0f;
        vector->z = 0.0f;
        vector->w = 0.0f;
        *Pointer<Quad>(int(AddressOf(self, texU).address)) = *Pointer<Quad>(vector.address);
        self->texAnimeLoop = 0;
        self->texAnime = 0;
        return 0x3f800000;
    }

    // CEffect::Initialize(): it calls sceVu0CopyVector.
    DC_FUNCTION(0x164870, "Initialize__7CEffectFv", void, CEffect_Initialize, (Pointer<CEffect> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        self->active = 0;
        self->frame = 0;
        self->life = 0;
        self->flat = 0;
        self->posWaveFlags = 0;
        self->scaleWaveFlags = 0;
        self->fadeMode = 0;
        self->alpha = 1.0f;
        self->blendFlags = 0;
        self->alphaStep = 0.0f;
        self->height = 0.0f;
        self->width = 0.0f;
        self->posW = 0.0f;
        self->posZ = 0.0f;
        self->posY = 0.0f;
        self->posX = 0.0f;
        sceVu0CopyVector(int(AddressOf(self, gap030[0]).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, gap030[16]).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, waveAmpX).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, waveFreqX).address), int(AddressOf(self, posX).address));
        self->scaleY = 1.0f;
        self->scaleX = 1.0f;
        sceVu0CopyVector(int(AddressOf(self, scaleVelX).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, scaleWaveAmpX).address), int(AddressOf(self, posX).address));
        sceVu0CopyVector(int(AddressOf(self, scaleWaveFreqX).address), int(AddressOf(self, posX).address));
        self->texture = 0;
        vector->x = 0.0f;
        vector->y = 0.0f;
        vector->z = 0.0f;
        vector->w = 0.0f;
        *Pointer<Quad>(int(AddressOf(self, texRectX).address)) = *Pointer<Quad>(vector.address);
        self->animList = 0;
        self->animPeriod = 0;
    }

    // CEffectGroup::EnterEffect(CEffectParam *): it calls CEffect::SetEffect.
    DC_FUNCTION(0x164980, "EnterEffect__12CEffectGroupFP12CEffectParam", int, CEffectGroup_EnterEffect, (int self, int a1))
    {
        for (int i = 0; turn(i < int(*Pointer<uint32_t>(self + 4))); i++)
        {
            Pointer<CEffect> effect(*Pointer<uint32_t>(self) + (i << 8));
            if (!effect->active)
            {
                CEffect_SetEffect(effect, a1);
                return 1;
            }
        }
        return 0;
    }

    // CEffectGroup::Step(int): it calls CEffect::Step.
    DC_FUNCTION(0x1649f0, "Step__12CEffectGroupFi", void, CEffectGroup_Step, (Pointer<CEffectGroup> self, int a1))
    {
        for (int i = 0; turn(i < self->count); i++)
            CEffect_Step(self->effects.address + (i << 8), 1);
    }

    // CEffectGroup::Draw(): it calls CEffect::Draw.
    DC_FUNCTION(0x164a60, "Draw__12CEffectGroupFv", void, CEffectGroup_Draw, (Pointer<CEffectGroup> self))
    {
        for (int i = 0; turn(i < self->count); i++)
            CEffect_Draw(self->effects.address + (i << 8));
    }

    // CEffectGroup::Clear(): it calls CEffect::Initialize.
    DC_FUNCTION(0x164ac0, "Clear__12CEffectGroupFv", void, CEffectGroup_Clear, (Pointer<CEffectGroup> self))
    {
        for (int i = 0; turn(i < self->count); i++)
            CEffect_Initialize(self->effects.address + (i << 8));
    }

    // CEffectGroup::Initialize(CEffect *, int): a leaf (no calls).
    DC_FUNCTION(0x164b20, "Initialize__12CEffectGroupFP7CEffecti", void, CEffectGroup_Initialize, (Pointer<CEffectGroup> self, int a1, int a2))
    {
        self->effects = Pointer<CEffect>(a1);
        self->count = a2;
    }

    // CEffect::Draw(): it calls sceVu0CopyVector, MGRotTransPers, MGRotTransPers3DSprite, MGSetGsZBUF, MGSetGsALPHA,
    // fptosi, GetVif1Packet, set3DSprite.
    DC_FUNCTION(0x164340, "Draw__7CEffectFv", void, CEffect_Draw, (Pointer<CEffect> self))
    {
        Frame<0x110> frame;
        Pointer<EffectDrawFrame> effectDrawFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xe0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xf8);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x100);
        if (!self->active)
            return;
        if (!self->texture)
            return;
        self->posW = 1.0f;
        Float f2 = self->scaleX * self->width;
        Float f3 = self->scaleY * self->height;
        if (self->flat)
        {
            for (int i = 0; turn(i < 4); i++)
                sceVu0CopyVector((i << 4) + effectDrawFrame.address + 160, int(AddressOf(self, posX).address));
            Float f4 = f2 / 2.0f;
            effectDrawFrame->worldCorners[0].x -= f4;
            Float f5 = f3 / 2.0f;
            effectDrawFrame->worldCorners[0].z -= f5;
            effectDrawFrame->worldCorners[1].x += f4;
            effectDrawFrame->worldCorners[1].z -= f5;
            effectDrawFrame->worldCorners[2].x -= f4;
            effectDrawFrame->worldCorners[2].z += f5;
            effectDrawFrame->worldCorners[3].x += f4;
            effectDrawFrame->worldCorners[3].z += f5;
            for (int i = 0; turn(i < 4); i++)
            {
                int n = (i << 4) + effectDrawFrame.address;
                if (!MGRotTransPers(n + 96, n + 160, 0))
                    return;
            }
        }
        else if (!MGRotTransPers3DSprite(frame + 0x40, frame + 0x50, AddressOf(self, posX), f2, f3, 0))
            return;
        if (self->blendFlags)
        {
            Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
            *Pointer<uint64_t>(gsAlphaFields.address) = *mgAlpha;
            gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
            MGSetGsZBUF(gsZbufFields);
            if (self->blendFlags & 1)
            {
                gsAlphaFields->blend &= -4;
                gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
                gsAlphaFields->blend &= -49;
                gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
            }
            if (self->blendFlags & 2)
            {
                gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
                gsAlphaFields->blend &= -13;
                gsAlphaFields->blend &= -49;
                gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
            }
            MGSetGsALPHA(gsAlphaFields);
        }
        int texture = self->texture;
        intRect->x = self->texRectX;
        intRect->y = self->texRectY;
        intRect->w = self->texRectW;
        intRect->h = self->texRectH;
        int animList = self->animList;
        if (animList)
        {
            int frame2 = self->frame;
            int animPeriod = self->animPeriod;
            if (animPeriod > 0)
                frame2 = frame2 % animPeriod;
            while (turn(animList))
            {
                if (frame2 < int(*Pointer<uint32_t>(animList)))
                {
                    self->texture = *Pointer<uint32_t>(animList + 4);
                    *Pointer<Quad>(intRect.address) = *Pointer<Quad>(animList + 16);
                    break;
                }
                animList = *Pointer<uint32_t>(animList + 32);
            }
        }
        *Pointer<uint32_t>(frame + 0x10c) = *Pointer<uint32_t>(0x2a1f00);
        effectDrawFrame->color.alpha = fptosi(128.0f * self->alpha);
        if (self->flat)
            set3DSprite3(GetVif1Packet(), texture, intRect, frame + 0x60, frame + 0x70, frame + 0x80, frame + 0x90, frame + 0x10c);
        else
            set3DSprite(GetVif1Packet(), texture, intRect, frame + 0x40, frame + 0x50, frame + 0x10c);
        if (!self->blendFlags)
            return;
        MGSetGsZBUF(0);
        MGSetGsALPHA(0);
    }

    // DepthOfField(float *, int, int, int): it calls MGGetFBuffTex, CTextureManager::GetTexture, MGStretchMoveImage,
    // sceVu0ApplyMatrix, fptosi, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag and others.
    DC_FUNCTION(0x1652c0, "DepthOfField__FPfiii", int, DepthOfField, (int a0, int a1, int a2, int a3))
    {
        Frame<0x1c0> frame;
        Pointer<DepthOfFieldFrame> depthOfFieldFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xd8);
        Pointer<IntRect> intRect(frame + 0x160);
        Pointer<IntRect> intRect2(frame + 0x170);
        Pointer<IntRect> intRect3(frame + 0x180);
        Pointer<IntRect> intRect4(frame + 0x190);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x1a8);
        Pointer<GsTestFields> gsTestFields(frame + 0x1b0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x1b8);
        argSpills->r5 = a1;
        depthOfFieldFrame->focusPoint = a2;
        MGGetFBuffTex(frame + 0x1a0);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29a120 /* "frame_image" */, -1));
        gsTex0Reg->value = texture2->tex0;
        *Pointer<uint16_t>(frame + 0x1a2) = (*Pointer<uint16_t>(frame + 0x1a2) & -1009) | 16;
        intRect2->x = 0;
        intRect2->y = 0;
        intRect2->w = 5120;
        intRect2->h = 3584;
        intRect->x = 0;
        intRect->y = 0;
        intRect->w = 10240;
        intRect->h = 3584;
        MGStretchMoveImage(frame + 0x1a0, intRect, gsTex0Reg, intRect2);
        intRect4->x = 5120;
        intRect4->y = 0;
        intRect4->w = 2560;
        intRect4->h = 3584;
        intRect3->x = 0;
        intRect3->y = 0;
        intRect3->w = 5120;
        intRect3->h = 3584;
        MGStretchMoveImage(gsTex0Reg, intRect3, gsTex0Reg, intRect4);
        int i = 0x266930;
        int i2 = frame + 0xe0;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        depthOfFieldFrame->points[0].z.bits = *Pointer<uint32_t>(a0);
        depthOfFieldFrame->points[1].z = 30.0f + asFloat(*Pointer<uint32_t>(a0));
        depthOfFieldFrame->points[2].z.bits = *Pointer<uint32_t>(a0 + 4);
        depthOfFieldFrame->points[3].z = 20.0f + asFloat(*Pointer<uint32_t>(a0 + 4));
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            int n = i4 * 16 + depthOfFieldFrame.address + 224;
            sceVu0ApplyMatrix(n, 0x1c75570, n);
            Float f2 = asFloat(*Pointer<uint32_t>(i4 * 16 + depthOfFieldFrame.address + 232)) / depthOfFieldFrame->points[i4].w;
            *Pointer<uint32_t>(i4 * 16 + depthOfFieldFrame.address + 232) = f2.bits;
            *Pointer<uint32_t>(i4 * 16 + depthOfFieldFrame.address + 296) = fptosi(f2);
        }
        sceVif1PkCnt(*g_Vif1Packet, 0);
        sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
        sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(*g_Vif1Packet, 20, 97);
        sceVif1PkAddGsAD(*g_Vif1Packet, 6, *Pointer<uint64_t>(gsTex0Reg.address));
        *Pointer<uint64_t>(gsTestFields.address) = *mgPixelTest;
        gsTestFields->alphaTest &= -2;
        *Pointer<uint16_t>(gsTestFields.address) &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 4;
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *Pointer<uint64_t>(gsTestFields.address));
        *Pointer<uint64_t>(gsZbufFields.address) = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, *Pointer<uint64_t>(gsZbufFields.address));
        sceVif1PkAddGsAD(*g_Vif1Packet, 1, 0x80808080);
        sceVif1PkCloseGifTag(*g_Vif1Packet);
        sceVif1PkCloseDirectCode(*g_Vif1Packet);
        for (int i4 = 0; turn(i4 <= 0); i4++)
        {
            sceVif1PkCnt(*g_Vif1Packet, 0);
            sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
            sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
            for (int i5 = 0; turn(i5 < 8); i5++)
            {
                sceVif1PkAddGsAD(*g_Vif1Packet, 0, 348);
                for (int i6 = 0; turn(i6 < 41); i6++)
                {
                    *Pointer<uint32_t>(frame + 0xa0) = (i6 << 8) + 27648;
                    int n = i5 << 9;
                    int n2 = n + 30976;
                    int n3 = i6 << 7;
                    sceVif1PkAddGsAD(*g_Vif1Packet, 1, (uint64_t(depthOfFieldFrame->focusPoint) << 24) | 0x808080);
                    sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(n3) | (uint64_t(n) << 16));
                    int n4 = i6 + i4;
                    int i7 = n4 & 1;
                    if (n4 < 0 && i7)
                        i7 -= 2;
                    int n5 = *Pointer<uint32_t>(frame + 0xa0);
                    sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(n5) | (uint64_t(n2) << 16) | (uint64_t(int(*Pointer<uint32_t>(i7 * 16 + depthOfFieldFrame.address + 296))) << 32));
                    sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(n3) | (uint64_t(n + 512) << 16));
                    sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(n5) | (uint64_t(n2 + 512) << 16) | (uint64_t(int(*Pointer<uint32_t>(i7 * 16 + depthOfFieldFrame.address + 296))) << 32));
                }
            }
            sceVif1PkCloseGifTag(*g_Vif1Packet);
            sceVif1PkCloseDirectCode(*g_Vif1Packet);
        }
        sceVif1PkCnt(*g_Vif1Packet, 0);
        sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
        sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
        if (argSpills->r5 >= 2)
        {
            if (a3 > 0)
            {
                for (int i4 = 0; turn(i4 < 21); i4++)
                {
                    for (int i5 = 0; turn(i5 < 15); i5++)
                    {
                        if (a3 > 0)
                        {
                            Float f2 = Float(a3) * (Float(rand()) / 2.1474836e+09f - 0.5f);
                            Float f3 = asFloat(rd[i5 + i4 * 15]) + 0.2f * f2;
                            rd[i5 + i4 * 15] = f3.bits;
                            if (f3 < 0.0f)
                                rd[i5 + i4 * 15] = 0;
                            Float f4 = Float(a3);
                            if (asFloat(rd[i5 + i4 * 15]) > f4)
                                rd[i5 + i4 * 15] = f4.bits;
                        }
                        else
                            rd[i5 + i4 * 15] = 0;
                    }
                }
            }
            if (a3 > 0)
                depthOfFieldFrame->focusPoint = 128;
            for (int i4 = 0; turn(i4 < 14); i4++)
            {
                sceVif1PkAddGsAD(*g_Vif1Packet, 0, 348);
                sceVif1PkAddGsAD(*g_Vif1Packet, 1, (uint64_t(depthOfFieldFrame->focusPoint) << 24) | 0x808080);
                for (int i5 = 0; turn(i5 < 21); i5++)
                {
                    int n = (i5 << 9) + 27648;
                    int n2 = i4 << 8;
                    int n3 = n2 + 30976;
                    *Pointer<uint32_t>(frame + 0xb0) = n3 + 256;
                    int n4 = (i5 << 7) + 5120;
                    int n5 = n2 + 256;
                    if (a3 > 0)
                    {
                        sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(n4) | (uint64_t(n2) << 16));
                        uint64_t n6 = (uint64_t(n3) << 16) | uint64_t(n - fptosi(asFloat(rd[i4 + i5 * 15])));
                        int i6 = i5 & 1;
                        if (i5 < 0 && i6)
                            i6 -= 2;
                        sceVif1PkAddGsAD(*g_Vif1Packet, 4, (uint64_t(int(*Pointer<uint32_t>(i6 * 16 + depthOfFieldFrame.address + 328))) << 32) | n6);
                        sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(n4) | (uint64_t(n5) << 16));
                        int n7 = n - fptosi(asFloat(rd[i4 + i5 * 15 + 1]));
                        sceVif1PkAddGsAD(*g_Vif1Packet, 4, (uint64_t(int(*Pointer<uint32_t>(i6 * 16 + depthOfFieldFrame.address + 328))) << 32) | ((uint64_t(int(*Pointer<uint32_t>(frame + 0xb0))) << 16) | uint64_t(n7)));
                    }
                    else
                    {
                        sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(n4) | (uint64_t(n2) << 16));
                        int i6 = i5 & 1;
                        if (i5 < 0 && i6)
                            i6 -= 2;
                        sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(n) | (uint64_t(n3) << 16) | (uint64_t(int(*Pointer<uint32_t>(i6 * 16 + depthOfFieldFrame.address + 328))) << 32));
                        sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(n4) | (uint64_t(n5) << 16));
                        sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(n) | (uint64_t(int(*Pointer<uint32_t>(frame + 0xb0))) << 16) | (uint64_t(int(*Pointer<uint32_t>(i6 * 16 + depthOfFieldFrame.address + 328))) << 32));
                    }
                }
            }
        }
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(*g_Vif1Packet);
        return sceVif1PkCloseDirectCode(*g_Vif1Packet);
    }
    DC_REPLACED(0x1652c0);
}
