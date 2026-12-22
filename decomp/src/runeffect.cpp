// CRunEffect::Draw: the dust a running character kicks up, drawn as 3D sprites (set3DSprite, set3DSpriteFog,
// MGRotTransPers3DSprite; the port draws them natively).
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

    // void CRunEffect::Draw(): the run's dust drawn.
    DC_FUNCTION(0x163480, "Draw__10CRunEffectFv", void, CRunEffect_Draw, (Pointer<CRunEffect> self))
    {
        Frame<0x100> frame;
        Pointer<IntVector> intVector(frame + 0x70);
        Pointer<IntVector> intVector2(frame + 0x80);
        Pointer<IntVector> intVector3(frame + 0x90);
        Pointer<IntVector> intVector4(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<IntRect> intRect2(frame + 0xe0);
        Pointer<SpriteRgba> spriteRgba(frame + 0xfc);
        World &w = world();
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29a0f0 /* "fx_foot" */, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x29a0f8 /* "fx_foot2" */, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x266910);
        MGCalcColor(vector, frame + 0xc0);
        vector->x += 80.0f;
        vector->y += 60.0f;
        vector->z += 40.0f;
        if (vector->x > 255.0f)
            vector->x = 255.0f;
        if (vector->y > 255.0f)
            vector->y = 255.0f;
        if (vector->z > 255.0f)
            vector->z = 255.0f;
        if (self->lit)
        {
            spriteRgba->red = fptosi(vector->x);
            spriteRgba->green = fptosi(vector->y);
            spriteRgba->blue = fptosi(vector->z);
            spriteRgba->alpha = 128;
        }
        else
        {
            spriteRgba->red = 128;
            spriteRgba->green = 128;
            spriteRgba->blue = 128;
            spriteRgba->alpha = 128;
        }
        w.runDustSide = w.runDustSide ^ 1;
        for (int i = 0; turn(i < 8); i++)
        {
            int framesLeft = self->framesLeft[i];
            if (framesLeft)
            {
                Float f2 = Float(framesLeft);
                if (MGRotTransPers3DSprite(intVector, intVector2, AddressOf(self, places[i]), 12.0f - 0.5f * f2, 5.5f - 0.25f * f2, 0) == 1)
                {
                    intVector3->x = intVector2->x;
                    intVector3->y = intVector->y;
                    intVector3->z = intVector->z;
                    Pointer<IntVector4>(intVector3.address)->w = Pointer<IntVector4>(intVector.address)->w;
                    intVector4->x = intVector->x;
                    intVector4->y = intVector2->y;
                    intVector4->z = intVector2->z;
                    Pointer<IntVector4>(intVector4.address)->w = Pointer<IntVector4>(intVector2.address)->w;
                    int framesLeft2 = uint8_t(self->framesLeft[i]);
                    spriteRgba->alpha = framesLeft2 * 10;
                    if (w.runDustSide)
                    {
                        intRect->x = 0;
                        intRect->y = 0;
                        intRect->w = 32;
                        intRect->h = 32;
                        set3DSprite3(0, texture2, intRect, intVector, intVector3, intVector4, intVector2, spriteRgba);
                    }
                    else
                    {
                        intRect2->x = 0;
                        intRect2->y = 0;
                        intRect2->w = 32;
                        intRect2->h = 32;
                        set3DSprite3(0, texture22, intRect2, intVector, intVector3, intVector4, intVector2, spriteRgba);
                    }
                }
            }
        }
    }

    // initBlendCnt(int, float): it calls sinf.
    DC_FUNCTION(0x162cc0, "initBlendCnt__Fif", void, initBlendCnt, (int a0, Float a1))
    {
        for (int i = 0; turn(i < a0); i++)
            waveAnimeCnt[i] = (sinf(3.1415927f * (360.0f / Float(a0) * Float(i)) / 180.0f) * a1).bits;
    }

    // CRunEffect::Lighting(int): a leaf (no calls).
    DC_FUNCTION(0x163470, "Lighting__10CRunEffectFi", void, CRunEffect_Lighting, (Pointer<CRunEffect> self, int a1))
    {
        self->lit = a1;
    }

    // CRunEffect::Set(float *): a leaf (no calls).
    DC_FUNCTION(0x1638f0, "Set__10CRunEffectFPf", void, CRunEffect_Set, (Pointer<CRunEffect> self, Pointer<FVector> a1))
    {
        int n = -1;
        for (int i = 0; turn(i < 8); i++)
        {
            if (!self->framesLeft[i])
                n = i;
        }
        if (n == -1)
            return;
        self->places[n].x = a1->x;
        self->places[n].y = a1->y;
        self->places[n].z = a1->z;
        self->places[n].w = 1.0f;
        self->rises[n] = 0.3f;
        self->framesLeft[n] = 16;
    }

    // CRunEffect::Step(): a leaf (no calls).
    DC_FUNCTION(0x163980, "Step__10CRunEffectFv", void, CRunEffect_Step, (Pointer<CRunEffect> self))
    {
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->framesLeft[i])
            {
                self->framesLeft[i]--;
                self->rises[i] -= 0.03f;
                self->places[i].y += self->rises[i];
            }
        }
    }

    // CCandleEffect::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x163a30, "Initialize__13CCandleEffectFv", void, CCandleEffect_Initialize, (Pointer<CCandleEffect> self))
    {
        self->active = 1;
        self->animFrame = 0.0f;
        self->scaleY = 1.0f;
        self->scaleX = 1.0f;
        self->texture = nullptr;
    }

    // CCandleEffect::SetTexture(CTexture *): a leaf (no calls).
    DC_FUNCTION(0x163a90, "SetTexture__13CCandleEffectFP8CTexture", void, CCandleEffect_SetTexture, (Pointer<CCandleEffect> self, int a1))
    {
        self->texture = Pointer<CTexture>(a1);
    }

    // CCandleEffect::SetScale(float, float): a leaf (no calls).
    DC_FUNCTION(0x163aa0, "SetScale__13CCandleEffectFff", void, CCandleEffect_SetScale, (Pointer<CCandleEffect> self, Float a1, Float a2))
    {
        self->scaleX = a1;
        self->scaleY = a2;
    }

    // CCandleEffect::SetPosition(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x163ab0, "SetPosition__13CCandleEffectFPf", void, CCandleEffect_SetPosition, (int self, int a1))
    {
        sceVu0CopyVector(self + 16, a1);
    }

    // CCandleEffect::Step(): a leaf (no calls).
    DC_FUNCTION(0x163ae0, "Step__13CCandleEffectFv", void, CCandleEffect_Step, (Pointer<CCandleEffect> self))
    {
        Float f2 = self->animFrame + 0.3f;
        self->animFrame = f2;
        if (f2 <= 8.0f)
            return;
        self->animFrame = 0.0f;
    }

    // C3DSprite::Draw(): it calls MGRotTransPers3DSprite, MGSetGsALPHA, MGSetGsZBUF, GetVif1Packet, set3DSprite.
    DC_FUNCTION(0x163d20, "Draw__9C3DSpriteFv", void, C3DSprite_Draw, (Pointer<C3DSprite> self))
    {
        Frame<0x50> frame;
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x40);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x48);
        if (!self->texture)
            return;
        self->posW = 1.0f;
        if (!MGRotTransPers3DSprite(frame + 0x20, frame + 0x30, self, self->width, self->height, 0))
            return;
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        if (self->alphaBlend > 0)
        {
            gsAlphaFields->blend &= -4;
            gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
            gsAlphaFields->blend &= -49;
            gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
            MGSetGsALPHA(gsAlphaFields);
        }
        if (self->zBuffer)
        {
            Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
            gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
            MGSetGsZBUF(gsZbufFields);
        }
        int vif1Packet = GetVif1Packet();
        set3DSprite(vif1Packet, self->texture, AddressOf(self, texRectX), frame + 0x20, frame + 0x30, AddressOf(self, colorR));
        if (self->alphaBlend)
            MGSetGsALPHA(mgAlpha);
        if (!self->zBuffer)
            return;
        MGSetGsZBUF(mgZBuffer);
    }

    // C3DSprite::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x163e90, "Initialize__9C3DSpriteFv", void, C3DSprite_Initialize, (Pointer<C3DSprite> self))
    {
        Frame<0x10> frame;
        self->texture = 0;
        *Pointer<uint32_t>(frame + 0) = 0;
        *Pointer<uint32_t>(frame + 0x4) = 0;
        *Pointer<uint32_t>(frame + 0x8) = 0;
        *Pointer<uint32_t>(frame + 0xc) = 0;
        *Pointer<Quad>(int(AddressOf(self, texRectX).address)) = *Pointer<Quad>(frame + 0);
        self->colorA = 128;
        self->colorG = 128;
        self->colorB = 128;
        self->colorR = 128;
        self->alphaBlend = 0;
        self->zBuffer = 0;
    }

    // CEffect::SetEffect(CEffectParam *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x163ee0, "SetEffect__7CEffectFP12CEffectParam", void, CEffect_SetEffect, (Pointer<CEffect> self, Pointer<CEffectParam> a1))
    {
        self->active = 1;
        self->frame = 0;
        self->flat = a1->flat;
        self->life = a1->life;
        self->posWaveFlags = a1->swayFlags;
        self->scaleWaveFlags = a1->sizeSwayFlags;
        self->width = a1->width;
        self->height = a1->height;
        sceVu0CopyVector(int(AddressOf(self, posX).address), int(AddressOf(a1, posX).address));
        self->posW = 1.0f;
        sceVu0CopyVector(int(AddressOf(self, gap030[0]).address), int(AddressOf(a1, velX).address));
        sceVu0CopyVector(int(AddressOf(self, gap030[16]).address), int(AddressOf(a1, accelX).address));
        sceVu0CopyVector(int(AddressOf(self, waveAmpX).address), int(AddressOf(a1, waveAmpX).address));
        sceVu0CopyVector(int(AddressOf(self, waveFreqX).address), int(AddressOf(a1, waveFreqX).address));
        sceVu0CopyVector(int(AddressOf(self, scaleX).address), int(AddressOf(a1, sizeX).address));
        sceVu0CopyVector(int(AddressOf(self, scaleVelX).address), int(AddressOf(a1, scaleVelX).address));
        sceVu0CopyVector(int(AddressOf(self, scaleWaveAmpX).address), int(AddressOf(a1, scaleWaveAmpX).address));
        sceVu0CopyVector(int(AddressOf(self, scaleWaveFreqX).address), int(AddressOf(a1, scaleWaveFreqX).address));
        self->fadeMode = a1->fadeMode;
        self->blendFlags = a1->blend;
        self->texture = a1->texture;
        *Pointer<Quad>(int(AddressOf(self, texRectX).address)) = *Pointer<Quad>(int(AddressOf(a1, texU).address));
        self->animList = a1->texAnime;
        self->animPeriod = a1->texAnimeLoop;
        int fadeMode = self->fadeMode;
        if (fadeMode == 2)
        {
            self->alpha = a1->alpha;
            self->alphaStep = -a1->alpha / Float(self->life);
            return;
        }
        if (fadeMode == 1)
        {
            self->alpha = a1->alpha;
            self->alphaStep = (1.0f - a1->alpha) / Float(self->life);
            return;
        }
        if (fadeMode)
            return;
        self->alpha = a1->alpha;
        self->alphaStep = 0.0f;
    }

    // CCandleEffect::Draw(): it calls MGRotTransPers3DSprite, MGSetGsZBUF, fptosi, MGSetGsALPHA, GetVif1Packet,
    // set3DSprite.
    DC_FUNCTION(0x163b20, "Draw__13CCandleEffectFv", void, CCandleEffect_Draw, (Pointer<CCandleEffect> self))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x88);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x90);
        if (!self->texture)
            return;
        if (!self->active)
            return;
        vector->x = self->posX;
        vector->y = self->posY;
        vector->z = self->posZ;
        vector->w = 1.0f;
        if (!MGRotTransPers3DSprite(frame + 0x50, frame + 0x60, vector, self->scaleX, self->scaleY, 0))
            return;
        int n = *Pointer<uint32_t>(frame + 0x54);
        *Pointer<uint32_t>(frame + 0x64) = n + ((int(*Pointer<uint32_t>(frame + 0x64) - n)) >> 1);
        *Pointer<uint32_t>(frame + 0x9c) = *Pointer<uint32_t>(0x2a1efc);
        *Pointer<uint64_t>(gsAlphaFields.address) = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        int n2 = 7 - fptosi(self->animFrame);
        int i = n2 & 3;
        if (n2 < 0 && i)
            i -= 4;
        MGSetGsALPHA(gsAlphaFields);
        intRect->x = i << 5;
        intRect->y = (n2 >> 2) << 5;
        intRect->w = 32;
        intRect->h = 32;
        int vif1Packet = GetVif1Packet();
        set3DSprite(vif1Packet, self->texture, intRect, frame + 0x50, frame + 0x60, frame + 0x9c);
        MGSetGsALPHA(mgAlpha);
        MGSetGsZBUF(mgZBuffer);
    }

    // CRunEffect::CRunEffect(): a leaf (no calls).
    DC_FUNCTION(0x1639f0, "__ct__10CRunEffectFv", int, CRunEffect_construct, (Pointer<CRunEffect> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                self->lit = 0;
                return self.address;
            }
            loopTurned();
            self->rises[i] = 0.0f;
            self->framesLeft[i] = 0;
            i++;
        }
    }

    // CCandleEffect::CCandleEffect(): it calls CCandleEffect::Initialize.
    DC_FUNCTION(0x163a60, "__ct__13CCandleEffectFv", int, CCandleEffect_construct, (int self))
    {
        CCandleEffect_Initialize(self);
        return self;
    }

    // blendTextuerTest(sceVif1Packet *, int, int, int, const CRect<i> &, CTexture *, const CRect<i> &, const CRect<i>
    // &, float, float): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, fptosi, rand, sceVif1PkCloseGifTag and others.
    DC_FUNCTION(0x162d80, "blendTextuerTest__FP13sceVif1PacketiiiRC8CRect<i>P8CTextureRC8CRect<i>RC8CRect<i>ff", void, blendTextuerTest, (int a0, int a1, int a2, int a3, Pointer<IntRect> a4, int a5, Pointer<IntRect> a6, Pointer<IntRect> a7, Float a8, Float a9))
    {
        Frame<0xe0> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0xc0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xc8);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xd0);
        *Pointer<uint32_t>(frame + 0xdc) = 0x3f800000;
        MGGetFBuffTex(frame + 0xb8);
        Float f2 = a8 / Float(10000);
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(a0, 63, 0);
        sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(frame + 0xb8));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 76, (uint64_t(a3) << 24) | (uint64_t(a1 >> 5) | (uint64_t(a2) << 16)));
        *Pointer<uint64_t>(gsTestFields.address) = *mgPixelTest;
        gsTestFields->alphaTest &= -2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(gsTestFields.address));
        *Pointer<uint64_t>(gsZbufFields.address) = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(gsZbufFields.address));
        uint32_t n = 0;
        int i = 0;
        int i2 = 0;
        Float f3 = 0.0f;
        for (int i3 = 0; turn(i3 < a4->h); i3 += 2)
        {
            int i4 = i2 + fptosi(a9);
            if (i4 >= 8)
                i4 -= 8;
            int fptosi2 = fptosi(16.0f * (f2 * (f3 * asFloat(waveAnimeCnt[i4]))));
            i += 2;
            int x4 = a4->x;
            int n2 = (x4 << 4) + fptosi2;
            if (n2 < 0)
                n2 = 0;
            int n3 = fptosi2 + ((x4 + a4->w) << 4);
            if (n3 >= 10225)
                n3 = 10224;
            sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(frame + 0xb8));
            sceVif1PkAddGsAD(a0, 0, 278);
            sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xdc)) << 32) | 0x80808080);
            sceVif1PkAddGsAD(a0, 3, uint64_t(n2) | (uint64_t(int((a4->y + n) << 4)) << 16));
            sceVif1PkAddGsAD(a0, 4, (uint64_t((i3 << 4) + 30976) << 16) | 27648);
            sceVif1PkAddGsAD(a0, 3, uint64_t(n3) | (uint64_t((a4->y + i) << 4) << 16));
            sceVif1PkAddGsAD(a0, 4, uint64_t((a4->w << 4) + 27648) | (uint64_t(((i3 + 2) << 4) + 30976) << 16));
            n = i;
            i2++;
            if (i2 >= 8)
                f3 = 1.3f * Float(rand()) / 2.1474836e+09f;
            if (i2 >= 8)
                i2 = 0;
        }
        sceVif1PkAddGsAD(a0, 63, 0);
        *Pointer<uint64_t>(gsAlphaFields.address) = *mgAlpha;
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend = (gsAlphaFields->blend & -49) | 32;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        sceVif1PkAddGsAD(a0, 66, *Pointer<uint64_t>(gsAlphaFields.address));
        sceVif1PkAddGsAD(a0, 0, 342);
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xdc)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(a5 + 40));
        sceVif1PkAddGsAD(a0, 3, uint64_t(a7->x << 4) | (uint64_t(a7->y << 4) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t((a6->x << 4) + 27648) | (uint64_t((a6->y << 4) + 30976) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t((a7->x + a7->w) << 4) | (uint64_t((a7->y + a7->h) << 4) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(((a6->x + a6->w) << 4) + 27648) | (uint64_t(((a6->y + a6->h) << 4) + 30976) << 16));
        sceVif1PkAddGsAD(a0, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0xba)) << 54) >> 58) << 24) | (uint64_t((*Pointer<uint16_t>(frame + 0xb8) & 16383) >> 5) | (((*Pointer<uint64_t>(frame + 0xb8) << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(a0, 71, *mgPixelTest);
        sceVif1PkAddGsAD(a0, 78, *mgZBuffer);
        sceVif1PkAddGsAD(a0, 66, *mgAlpha);
        sceVif1PkAddGsAD(a0, 63, 0);
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x162d80);
}
