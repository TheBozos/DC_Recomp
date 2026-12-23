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
        w.effectSmokeTex = CTextureManager_GetTexture2(0x1c75870, 0x29a108, -1).address;
        w.effectSprayTex = CTextureManager_GetTexture2(0x1c75870, 0x29a110, -1).address;
        w.effectHamonTex = CTextureManager_GetTexture2(0x1c75870, 0x29a118, -1).address;
    }

    // void EffectSmoke(CEffectGroup *group, float *pos, float size, int every): every `every` frames, a smoke puff
    // (CEffectParam at sp + 0x50, kind 0x78) at pos, raised and scaled, half of them drifting (a random speed and
    // life on x and z), with the smoke texture's random quarter (64 x 64 of 128 x 128) and size by size. s2 pos,
    // s1 group, s0 the window (sp + 0x110); f20 size.
    DC_FUNCTION(0x164bd0, "EffectSmoke__FP12CEffectGroupPffi", void, EffectSmoke, (Pointer<CEffectGroup> group, Pointer<Float> pos, Float size, int every))
    {
        Frame<0x170> frame;
        Pointer<CEffectParam> effectParam(frame + 0x50);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> scaled(frame + 0x80);
        Pointer<uint32_t> values(frame + 0x130);
        World &w = world();
        if (w.effectFrame % every)
            return;
        effectParam->texH = 0;
        effectParam->texW = 0;
        effectParam->texV = 0;
        effectParam->texU = 0;
        CEffectParam_Initialize(effectParam);
        sceVu0CopyVector(vector, pos);
        int roll = rand();
        int i = roll & 1;
        if (roll < 0 && i)
            i -= 2;
        if (i)
        {
            effectParam->swayFlags = 1;
            effectParam->waveAmpX = 0.3f * Float(rand()) / 2.1474836e+09f;
            roll = rand();
            effectParam->waveFreqX = 3.1415927f / (30.0f + Float(roll * 20) / 2.1474836e+09f);
            effectParam->waveAmpZ = 0.3f * Float(rand()) / 2.1474836e+09f;
            roll = rand();
            effectParam->waveFreqZ = 3.1415927f / (30.0f + Float(roll * 20) / 2.1474836e+09f);
        }
        effectParam->fadeMode = 2;
        effectParam->blend = 1;
        effectParam->alpha = 0.1f;
        sceVu0ScaleVector(scaled, scaled, 0.4f);
        Float roll2 = Float(rand());
        scaled->y += 0.2f + 0.2f * roll2 / 2.1474836e+09f;
        effectParam->scaleVelX = 0.02f;
        effectParam->scaleVelY = 0.02f;
        effectParam->sizeX = size;
        effectParam->sizeY = size;
        effectParam->life = 120;
        effectParam->texture = w.effectSmokeTex;
        roll = rand();
        i = roll & 3;
        if (roll < 0 && i)
            i -= 4;
        switch (i)
        {
        case 0:
            values[0] = 0;
            values[1] = 0;
            values[2] = 64;
            values[3] = 64;
            *Pointer<Quad>(frame + 0x110) = *values.as<Quad>();
            break;
        case 1:
            values[4] = 64;
            values[5] = 0;
            values[6] = 64;
            values[7] = 64;
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(frame + 0x140);
            break;
        case 2:
            values[8] = 0;
            values[9] = 64;
            values[10] = 64;
            values[11] = 64;
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(frame + 0x150);
            break;
        case 3:
            values[12] = 64;
            values[13] = 64;
            values[14] = 64;
            values[15] = 64;
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(frame + 0x160);
            break;
        }
        effectParam->width = 10.0f;
        effectParam->height = 10.0f;
        CEffectGroup_EnterEffect(group, effectParam);
    }

    // void EffectWaterSpray(CEffectGroup *group, float *pos, float *dir, int every, int phase): every `every` frames
    // (counted from phase), a drop (kind 0x28) at pos, thrown along dir with a random spread and lift, with the spray
    // texture's top-left 64 x 64. s3 group, s2 pos, s1 dir, s0 the window (sp + 0x120); f20/f21 the spread on x/z,
    // f22/f23 the speed's x/y.
    DC_FUNCTION(0x164f20, "EffectWaterSpray__FP12CEffectGroupPfPfii", void, EffectWaterSpray, (Pointer<CEffectGroup> group, Pointer<Float> pos, Pointer<Float> dir, int every, int phase))
    {
        Frame<0x150> frame;
        Pointer<CEffectParam> effectParam(frame + 0x60);
        Pointer<FVector> vector(frame + 0x80);
        Pointer<uint32_t> values(frame + 0x140);
        World &w = world();
        if (!((w.effectFrame + phase) % every))
        {
            effectParam->texH = 0;
            effectParam->texW = 0;
            effectParam->texV = 0;
            effectParam->texU = 0;
            CEffectParam_Initialize(effectParam);
            sceVu0CopyVector(vector, pos);
            effectParam->fadeMode = 2;
            effectParam->blend = 1;
            effectParam->alpha = 0.5f;
            Float speedX = 0.2f * *dir;
            Float speedZ = 0.2f * dir[2];
            int roll = rand();
            Float speedY = dir[1];
            Float spread = 0.1f * speedY * (1.0f + Float(roll) / 2.1474836e+09f);
            Float size = spread + 0.5f * (*dir + dir[2]);
            speedY += spread;
            effectParam->velX = speedX * Float(rand()) / 2.1474836e+09f - 0.5f * speedX;
            effectParam->velZ = speedX * Float(rand()) / 2.1474836e+09f - 0.5f * speedZ - 0.5f;
            effectParam->velY = 1.0f + 0.5f * Float(rand()) / 2.1474836e+09f;
            effectParam->accelY = -0.03f;
            effectParam->scaleVelX = size / 30.0f;
            effectParam->scaleVelY = speedY / 30.0f;
            effectParam->sizeX = 0.2f * size;
            effectParam->sizeY = 0.2f * speedY;
            effectParam->life = 40;
            effectParam->texture = w.effectSprayTex;
            values[0] = 0;
            values[1] = 0;
            values[2] = 64;
            values[3] = 64;
            *Pointer<Quad>(frame + 0x120) = *values.as<Quad>();
            effectParam->width = 10.0f;
            effectParam->height = 10.0f;
            CEffectGroup_EnterEffect(group, effectParam);
        }
    }

    // void EffectHamon(CEffectGroup *group, float *pos, float size): a ripple (kind 0x28, flat) at pos, grown from
    // size, with the ripple texture's 32 x 32. s2 pos, s1 group, s0 the window (sp + 0x110); f20 size.
    DC_FUNCTION(0x1651c0, "EffectHamon__FP12CEffectGroupPff", void, EffectHamon, (Pointer<CEffectGroup> group, Pointer<Float> pos, Float size))
    {
        Frame<0x140> frame;
        Pointer<CEffectParam> effectParam(frame + 0x50);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<uint32_t> noTurn(frame + 0xc8);
        Pointer<Float> growth(frame + 0xd8);
        Pointer<uint32_t> values(frame + 0x130);
        effectParam->texH = 0;
        effectParam->texW = 0;
        effectParam->texV = 0;
        effectParam->texU = 0;
        CEffectParam_Initialize(effectParam);
        sceVu0CopyVector(vector, pos);
        effectParam->fadeMode = 2;
        effectParam->blend = 1;
        effectParam->alpha = 1.0f;
        effectParam->flat = 1;
        effectParam->life = 40;
        effectParam->scaleVelX = 0.025f;
        effectParam->scaleVelY = 0.025f;
        *growth = 0.025f;
        effectParam->sizeX = 0.0f;
        effectParam->sizeY = 0.0f;
        *noTurn = 0;
        effectParam->texture = world().effectHamonTex;
        values[0] = 0;
        values[1] = 0;
        values[2] = 32;
        values[3] = 32;
        *Pointer<Quad>(frame + 0x110) = *values.as<Quad>();
        effectParam->width = size;
        effectParam->height = size;
        CEffectGroup_EnterEffect(group, effectParam);
    }

    // CEffect::Step(int): it calls sceVu0AddVector, Sinf.
    DC_FUNCTION(0x1640c0, "Step__7CEffectFi", void, CEffect_Step, (Pointer<CEffect> self, int unused))
    {
        if (!self->active)
            return;
        self->frame++;
        if (self->life < self->frame)
        {
            self->frame = 0;
            self->active = 0;
        }
        int address = int(AddressOf(self, position).address);
        sceVu0AddVector(address, address, AddressOf(self, velocity));
        address = int(AddressOf(self, velocity).address);
        sceVu0AddVector(address, address, AddressOf(self, acceleration));
        if (self->posWaveFlags & 1)
        {
            Float frame = Float(self->frame);
            if (self->waveAmp.x > 0.0f)
            {
                Float sine = Sinf(frame * self->waveFreq.x);
                self->position.x += self->waveAmp.x * sine;
            }
            if (self->waveAmp.y > 0.0f)
            {
                Float sine = Sinf(frame * self->waveFreq.y);
                self->position.y += self->waveAmp.y * sine;
            }
            if (self->waveAmp.z > 0.0f)
            {
                Float sine = Sinf(frame * self->waveFreq.z);
                self->position.z += self->waveAmp.z * sine;
            }
        }
        self->scaleX += self->scaleVelX;
        self->scaleY += self->scaleVelY;
        if (self->scaleWaveFlags & 1)
        {
            Float frame = Float(self->frame);
            if (self->scaleWaveAmpX > 0.0f)
            {
                Float sine = Sinf(frame * self->scaleWaveFreqX);
                self->scaleX += self->scaleWaveAmpX * sine;
            }
            if (self->scaleWaveAmpY > 0.0f)
            {
                Float sine = Sinf(frame * self->scaleWaveFreqY);
                self->scaleY += self->scaleWaveAmpY * sine;
            }
        }
        Float alpha = self->alpha + self->alphaStep;
        self->alpha = alpha;
        if (alpha < 0.0f)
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
        sceVu0CopyVector(AddressOf(self, velX), AddressOf(self, posX));
        sceVu0CopyVector(AddressOf(self, accelX), AddressOf(self, posX));
        sceVu0CopyVector(AddressOf(self, waveAmpX), AddressOf(self, posX));
        sceVu0CopyVector(AddressOf(self, waveFreqX), AddressOf(self, posX));
        self->sizeY = 1.0f;
        self->sizeX = 1.0f;
        sceVu0CopyVector(AddressOf(self, scaleVelX), AddressOf(self, posX));
        sceVu0CopyVector(AddressOf(self, scaleWaveAmpX), AddressOf(self, posX));
        sceVu0CopyVector(AddressOf(self, scaleWaveFreqX), AddressOf(self, posX));
        self->texture = 0;
        *vector = {0.0f, 0.0f, 0.0f, 0.0f};
        *AddressOf(self, texU).as<Quad>() = *vector.as<Quad>();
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
        self->position.w = 0.0f;
        self->position.z = 0.0f;
        self->position.y = 0.0f;
        self->position.x = 0.0f;
        sceVu0CopyVector(AddressOf(self, velocity), AddressOf(self, position));
        sceVu0CopyVector(AddressOf(self, acceleration), AddressOf(self, position));
        sceVu0CopyVector(AddressOf(self, waveAmp), AddressOf(self, position));
        sceVu0CopyVector(AddressOf(self, waveFreq), AddressOf(self, position));
        self->scaleY = 1.0f;
        self->scaleX = 1.0f;
        sceVu0CopyVector(AddressOf(self, scaleVelX), AddressOf(self, position));
        sceVu0CopyVector(AddressOf(self, scaleWaveAmpX), AddressOf(self, position));
        sceVu0CopyVector(AddressOf(self, scaleWaveFreqX), AddressOf(self, position));
        self->texture = nullptr;
        *vector = {0.0f, 0.0f, 0.0f, 0.0f};
        *AddressOf(self, texRectX).as<Quad>() = *vector.as<Quad>();
        self->animList = nullptr;
        self->animPeriod = 0;
    }

    // CEffectGroup::EnterEffect(CEffectParam *): it calls CEffect::SetEffect.
    DC_FUNCTION(0x164980, "EnterEffect__12CEffectGroupFP12CEffectParam", int, CEffectGroup_EnterEffect, (Pointer<CEffectGroup> self, Pointer<CEffectParam> effectParam))
    {
        for (int count = 0; turn(count < self->count); count++)
        {
            if (!Pointer<CEffect>(self->effects.address + count * 256)->active)
            {
                CEffect_SetEffect(self->effects.address + count * 256, effectParam);
                return 1;
            }
        }
        return 0;
    }

    // CEffectGroup::Step(int): it calls CEffect::Step.
    DC_FUNCTION(0x1649f0, "Step__12CEffectGroupFi", void, CEffectGroup_Step, (Pointer<CEffectGroup> self, int unused))
    {
        for (int count = 0; turn(count < self->count); count++)
            CEffect_Step(self->effects.address + (count << 8), 1);
    }

    // CEffectGroup::Draw(): it calls CEffect::Draw.
    DC_FUNCTION(0x164a60, "Draw__12CEffectGroupFv", void, CEffectGroup_Draw, (Pointer<CEffectGroup> self))
    {
        for (int count = 0; turn(count < self->count); count++)
            CEffect_Draw(self->effects.address + (count << 8));
    }

    // CEffectGroup::Clear(): it calls CEffect::Initialize.
    DC_FUNCTION(0x164ac0, "Clear__12CEffectGroupFv", void, CEffectGroup_Clear, (Pointer<CEffectGroup> self))
    {
        for (int count = 0; turn(count < self->count); count++)
            CEffect_Initialize(self->effects.address + (count << 8));
    }

    // CEffectGroup::Initialize(CEffect *, int): a leaf (no calls).
    DC_FUNCTION(0x164b20, "Initialize__12CEffectGroupFP7CEffecti", void, CEffectGroup_Initialize, (Pointer<CEffectGroup> self, Pointer<CEffect> effects, int count2))
    {
        self->effects = effects;
        self->count = count2;
    }

    // CEffect::Draw(): it calls sceVu0CopyVector, MGRotTransPers, MGRotTransPers3DSprite, MGSetGsZBUF, MGSetGsALPHA,
    // fptosi, GetVif1Packet, set3DSprite.
    DC_FUNCTION(0x164340, "Draw__7CEffectFv", void, CEffect_Draw, (Pointer<CEffect> self))
    {
        Frame<0x110> frame;
        Pointer<EffectDrawFrame> effectDrawFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xe0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xf8);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x100);
        Pointer<SpriteRgba> spriteRgba(frame + 0x10c);
        if (!self->active)
            return;
        if (!self->texture)
            return;
        self->position.w = 1.0f;
        Float width = self->scaleX * self->width;
        Float height = self->scaleY * self->height;
        if (self->flat)
        {
            for (int i = 0; turn(i < 4); i++)
                sceVu0CopyVector(AddressOf(effectDrawFrame, worldCorners[i]), AddressOf(self, position));
            Float halfWidth = width / 2.0f;
            effectDrawFrame->worldCorners[0].x -= halfWidth;
            Float halfHeight = height / 2.0f;
            effectDrawFrame->worldCorners[0].z -= halfHeight;
            effectDrawFrame->worldCorners[1].x += halfWidth;
            effectDrawFrame->worldCorners[1].z -= halfHeight;
            effectDrawFrame->worldCorners[2].x -= halfWidth;
            effectDrawFrame->worldCorners[2].z += halfHeight;
            effectDrawFrame->worldCorners[3].x += halfWidth;
            effectDrawFrame->worldCorners[3].z += halfHeight;
            for (int i = 0; turn(i < 4); i++)
            {
                int address = (i << 4) + bytes.address;
                if (!MGRotTransPers(address + 96, address + 160, 0))
                    return;
            }
        }
        else if (!MGRotTransPers3DSprite(AddressOf(effectDrawFrame, spriteMin), AddressOf(effectDrawFrame, spriteMax), AddressOf(self, position), width, height, 0))
            return;
        if (self->blendFlags)
        {
            gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
            copyBytes(gsAlphaFields, mgAlpha, 8);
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
        Pointer<CTexture> texture = self->texture;
        *intRect = {self->texRectX, self->texRectY, self->texRectW, self->texRectH};
        Pointer<int> animList = self->animList;
        if (animList)
        {
            int frame2 = self->frame;
            int animPeriod = self->animPeriod;
            if (animPeriod > 0)
                frame2 = frame2 % animPeriod;
            while (turn(animList))
            {
                if (frame2 < *animList)
                {
                    self->texture = Pointer<CTexture>(animList[1]);
                    *intRect = *(animList + 4).as<IntRect>();
                    break;
                }
                animList = Pointer<int>(animList[8]);
            }
        }
        *spriteRgba = {104, 128, 128, 0};
        effectDrawFrame->color.alpha = fptosi(128.0f * self->alpha);
        if (self->flat)
            set3DSprite3(GetVif1Packet(), texture, intRect, AddressOf(effectDrawFrame, corner0), AddressOf(effectDrawFrame, corner1), AddressOf(effectDrawFrame, corner2), AddressOf(effectDrawFrame, corner3), spriteRgba);
        else
            set3DSprite(GetVif1Packet(), texture, intRect, AddressOf(effectDrawFrame, spriteMin), AddressOf(effectDrawFrame, spriteMax), spriteRgba);
        if (!self->blendFlags)
            return;
        MGSetGsZBUF(0);
        MGSetGsALPHA(0);
    }

    // DepthOfField(float *, int, int, int): it calls MGGetFBuffTex, CTextureManager::GetTexture, MGStretchMoveImage,
    // sceVu0ApplyMatrix, fptosi, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag and others.
    DC_FUNCTION(0x1652c0, "DepthOfField__FPfiii", int, DepthOfField, (Pointer<Float> depths, int r5, int focusPoint, int level))
    {
        Frame<0x1c0> frame;
        Pointer<DepthOfFieldFrame> depthOfFieldFrame(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0xd8);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x1a0);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x1a8);
        Pointer<GsTestFields> gsTestFields(frame + 0x1b0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x1b8);
        Pointer<uint64_t> values2(frame + 0x1b8);
        argSpills->r5 = Pointer<VillagerInfo>(r5);
        depthOfFieldFrame->focusPoint = focusPoint;
        MGGetFBuffTex(gsTex0Reg);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "frame_image", -1);
        gsTex0Reg2->value = texture->tex0;
        *Pointer<uint16_t>(frame + 0x1a2) = (*Pointer<uint16_t>(frame + 0x1a2) & -1009) | 16;
        MGStretchMoveImage(gsTex0Reg, Rect(0, 0, 10240, 3584), gsTex0Reg2, Rect(0, 0, 5120, 3584));
        MGStretchMoveImage(gsTex0Reg2, Rect(0, 0, 5120, 3584), gsTex0Reg2, Rect(5120, 0, 2560, 3584));
        copyBlock(AddressOf(argSpills, r6), 0x266930, 64, 16);
        depthOfFieldFrame->points[0].z = *depths;
        depthOfFieldFrame->points[1].z = 30.0f + *depths;
        depthOfFieldFrame->points[2].z = depths[1];
        depthOfFieldFrame->points[3].z = 20.0f + depths[1];
        for (int point = 0; turn(point < 4); point++)
        {
            int address = point * 16 + values.address + 224;
            sceVu0ApplyMatrix(address, AddressOf(g_mgRenderInfo, projection3D), address);
            Float w = depthOfFieldFrame->points[point].z / depthOfFieldFrame->points[point].w;
            *Pointer<uint32_t>(point * 16 + values.address + 232) = w.bits;
            *Pointer<uint32_t>(point * 16 + values.address + 296) = fptosi(w);
        }
        sceVif1PkCnt(*g_Vif1Packet, 0);
        sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
        sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(*g_Vif1Packet, 20, 97);
        sceVif1PkAddGsAD(*g_Vif1Packet, 6, gsTex0Reg2->value);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 4;
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values2, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, values2[0]);
        sceVif1PkAddGsAD(*g_Vif1Packet, 1, 0x80808080);
        sceVif1PkCloseGifTag(*g_Vif1Packet);
        sceVif1PkCloseDirectCode(*g_Vif1Packet);
        for (int i = 0; turn(i <= 0); i++)
        {
            sceVif1PkCnt(*g_Vif1Packet, 0);
            sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
            sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
            for (int i2 = 0; turn(i2 < 8); i2++)
            {
                sceVif1PkAddGsAD(*g_Vif1Packet, 0, 348);
                for (int i3 = 0; turn(i3 < 41); i3++)
                {
                    values[40] = (i3 << 8) + 27648;
                    int texY = i2 << 9;
                    int screenY = texY + 30976;
                    int texX = i3 << 7;
                    sceVif1PkAddGsAD(*g_Vif1Packet, 1, (uint64_t(depthOfFieldFrame->focusPoint) << 24) | 0x808080);
                    sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(texX) | (uint64_t(texY) << 16));
                    int cellSum = i3 + i;
                    int i4 = cellSum & 1;
                    if (cellSum < 0 && i4)
                        i4 -= 2;
                    int screenX = values[40];
                    sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(screenX) | (uint64_t(screenY) << 16) | (uint64_t(int(*Pointer<uint32_t>(i4 * 16 + values.address + 296))) << 32));
                    sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(texX) | (uint64_t(texY + 512) << 16));
                    sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(screenX) | (uint64_t(screenY + 512) << 16) | (uint64_t(int(*Pointer<uint32_t>(i4 * 16 + values.address + 296))) << 32));
                }
            }
            sceVif1PkCloseGifTag(*g_Vif1Packet);
            sceVif1PkCloseDirectCode(*g_Vif1Packet);
        }
        sceVif1PkCnt(*g_Vif1Packet, 0);
        sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
        sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
        if (int(argSpills->r5.address) >= 2)
        {
            if (level > 0)
            {
                for (int i = 0; turn(i < 21); i++)
                {
                    for (int i2 = 0; turn(i2 < 15); i2++)
                    {
                        if (level > 0)
                        {
                            Float shake = Float(level) * (Float(rand()) / 2.1474836e+09f - 0.5f);
                            Float offset = rd[i2 + i * 15] + 0.2f * shake;
                            rd[i2 + i * 15] = offset;
                            if (offset < 0.0f)
                                rd[i2 + i * 15] = 0.0f;
                            Float maxOffset = Float(level);
                            if (rd[i2 + i * 15] > maxOffset)
                                rd[i2 + i * 15] = maxOffset;
                        }
                        else
                            rd[i2 + i * 15] = 0.0f;
                    }
                }
            }
            if (level > 0)
                depthOfFieldFrame->focusPoint = 128;
            for (int i = 0; turn(i < 14); i++)
            {
                sceVif1PkAddGsAD(*g_Vif1Packet, 0, 348);
                sceVif1PkAddGsAD(*g_Vif1Packet, 1, (uint64_t(depthOfFieldFrame->focusPoint) << 24) | 0x808080);
                for (int i2 = 0; turn(i2 < 21); i2++)
                {
                    int screenX = (i2 << 9) + 27648;
                    int texTop = i << 8;
                    int screenTop = texTop + 30976;
                    values[44] = screenTop + 256;
                    int texX = (i2 << 7) + 5120;
                    int texBottom = texTop + 256;
                    if (level > 0)
                    {
                        sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(texX) | (uint64_t(texTop) << 16));
                        uint64_t vertexTop = (uint64_t(screenTop) << 16) | uint64_t(screenX - fptosi(rd[i + i2 * 15]));
                        int i3 = i2 & 1;
                        if (i2 < 0 && i3)
                            i3 -= 2;
                        sceVif1PkAddGsAD(*g_Vif1Packet, 4, (uint64_t(int(*Pointer<uint32_t>(i3 * 16 + values.address + 328))) << 32) | vertexTop);
                        sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(texX) | (uint64_t(texBottom) << 16));
                        int vertexX = screenX - fptosi(rd[i + i2 * 15 + 1]);
                        sceVif1PkAddGsAD(*g_Vif1Packet, 4, (uint64_t(int(*Pointer<uint32_t>(i3 * 16 + values.address + 328))) << 32) | ((uint64_t(int(values[44])) << 16) | uint64_t(vertexX)));
                    }
                    else
                    {
                        sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(texX) | (uint64_t(texTop) << 16));
                        int i3 = i2 & 1;
                        if (i2 < 0 && i3)
                            i3 -= 2;
                        sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(screenX) | (uint64_t(screenTop) << 16) | (uint64_t(int(*Pointer<uint32_t>(i3 * 16 + values.address + 328))) << 32));
                        sceVif1PkAddGsAD(*g_Vif1Packet, 3, uint64_t(texX) | (uint64_t(texBottom) << 16));
                        sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(screenX) | (uint64_t(int(values[44])) << 16) | (uint64_t(int(*Pointer<uint32_t>(i3 * 16 + values.address + 328))) << 32));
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
