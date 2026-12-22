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
        Pointer<FVector> out(frame + 0xb0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<SpriteRgba> spriteRgba(frame + 0xfc);
        World &w = world();
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29a0f0 /* "fx_foot" */, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x29a0f8 /* "fx_foot2" */, -1);
        if (!texture)
            return;
        if (!texture2)
            return;
        copyBytes(vector, 0x266910, 16);
        MGCalcColor(out, vector);
        out->x += 80.0f;
        out->y += 60.0f;
        out->z += 40.0f;
        if (out->x > 255.0f)
            out->x = 255.0f;
        if (out->y > 255.0f)
            out->y = 255.0f;
        if (out->z > 255.0f)
            out->z = 255.0f;
        if (self->lit)
        {
            *spriteRgba = {fptosi(out->x), fptosi(out->y), fptosi(out->z), 128};
        }
        else
        {
            *spriteRgba = {128, 128, 128, 128};
        }
        w.runDustSide = w.runDustSide ^ 1;
        for (int i = 0; turn(i < 8); i++)
        {
            int framesLeft = self->framesLeft[i];
            if (framesLeft && MGRotTransPers3DSprite(intVector, intVector2, AddressOf(self, places[i]), 12.0f - 0.5f * Float(framesLeft), 5.5f - 0.25f * Float(framesLeft), 0) == 1)
            {
                *intVector3 = {intVector2->x, intVector->y, intVector->z};
                intVector3.as<IntVector4>()->w = intVector.as<IntVector4>()->w;
                *intVector4 = {intVector->x, intVector2->y, intVector2->z};
                intVector4.as<IntVector4>()->w = intVector2.as<IntVector4>()->w;
                int framesLeft2 = uint8_t(self->framesLeft[i]);
                spriteRgba->alpha = framesLeft2 * 10;
                if (w.runDustSide)
                {
                    set3DSprite3(0, texture, Rect(0, 0, 32, 32), intVector, intVector3, intVector4, intVector2, spriteRgba);
                }
                else
                {
                    set3DSprite3(0, texture2, Rect(0, 0, 32, 32), intVector, intVector3, intVector4, intVector2, spriteRgba);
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
    DC_FUNCTION(0x163470, "Lighting__10CRunEffectFi", void, CRunEffect_Lighting, (Pointer<CRunEffect> self, int lit))
    {
        self->lit = lit;
    }

    // CRunEffect::Set(float *): a leaf (no calls).
    DC_FUNCTION(0x1638f0, "Set__10CRunEffectFPf", void, CRunEffect_Set, (Pointer<CRunEffect> self, Pointer<FVector> vector))
    {
        int place = -1;
        for (int i = 0; turn(i < 8); i++)
        {
            if (!self->framesLeft[i])
                place = i;
        }
        if (place == -1)
            return;
        self->places[place].x = vector->x;
        self->places[place].y = vector->y;
        self->places[place].z = vector->z;
        self->places[place].w = 1.0f;
        self->rises[place] = 0.3f;
        self->framesLeft[place] = 16;
    }

    // CRunEffect::Step(): a leaf (no calls).
    DC_FUNCTION(0x163980, "Step__10CRunEffectFv", void, CRunEffect_Step, (Pointer<CRunEffect> self))
    {
        for (int rise = 0; turn(rise < 8); rise++)
        {
            if (self->framesLeft[rise])
            {
                self->framesLeft[rise]--;
                self->rises[rise] -= 0.03f;
                self->places[rise].y += self->rises[rise];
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
    DC_FUNCTION(0x163a90, "SetTexture__13CCandleEffectFP8CTexture", void, CCandleEffect_SetTexture, (Pointer<CCandleEffect> self, Pointer<CTexture> texture))
    {
        self->texture = texture;
    }

    // CCandleEffect::SetScale(float, float): a leaf (no calls).
    DC_FUNCTION(0x163aa0, "SetScale__13CCandleEffectFff", void, CCandleEffect_SetScale, (Pointer<CCandleEffect> self, Float scaleX, Float scaleY))
    {
        self->scaleX = scaleX;
        self->scaleY = scaleY;
    }

    // CCandleEffect::SetPosition(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x163ab0, "SetPosition__13CCandleEffectFPf", void, CCandleEffect_SetPosition, (Pointer<CCandleEffect> self, Pointer<Float> a1))
    {
        sceVu0CopyVector(AddressOf(self, posX), a1);
    }

    // CCandleEffect::Step(): a leaf (no calls).
    DC_FUNCTION(0x163ae0, "Step__13CCandleEffectFv", void, CCandleEffect_Step, (Pointer<CCandleEffect> self))
    {
        Float animFrame = self->animFrame + 0.3f;
        self->animFrame = animFrame;
        if (animFrame <= 8.0f)
            return;
        self->animFrame = 0.0f;
    }

    // C3DSprite::Draw(): it calls MGRotTransPers3DSprite, MGSetGsALPHA, MGSetGsZBUF, GetVif1Packet, set3DSprite.
    DC_FUNCTION(0x163d20, "Draw__9C3DSpriteFv", void, C3DSprite_Draw, (Pointer<C3DSprite> self))
    {
        Frame<0x50> frame;
        Pointer<int> intVector(frame + 0x20);
        Pointer<int> intVector2(frame + 0x30);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x40);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x48);
        Pointer<uint8_t> gsZbufReg(frame + 0x48);
        if (!self->texture)
            return;
        self->posW = 1.0f;
        if (!MGRotTransPers3DSprite(intVector, intVector2, self, self->width, self->height, 0))
            return;
        gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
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
            gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
            gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
            MGSetGsZBUF(gsZbufReg);
        }
        int vif1Packet = GetVif1Packet();
        set3DSprite(vif1Packet, self->texture, AddressOf(self, texRectX), intVector, intVector2, AddressOf(self, colorR));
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
        Pointer<uint32_t> values(frame + 0x0);
        self->texture = 0;
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
        *AddressOf(self, texRectX).as<Quad>() = *values.as<Quad>();
        self->colorA = 128;
        self->colorG = 128;
        self->colorB = 128;
        self->colorR = 128;
        self->alphaBlend = 0;
        self->zBuffer = 0;
    }

    // CEffect::SetEffect(CEffectParam *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x163ee0, "SetEffect__7CEffectFP12CEffectParam", void, CEffect_SetEffect, (Pointer<CEffect> self, Pointer<CEffectParam> effectParam))
    {
        self->active = 1;
        self->frame = 0;
        self->flat = effectParam->flat;
        self->life = effectParam->life;
        self->posWaveFlags = effectParam->swayFlags;
        self->scaleWaveFlags = effectParam->sizeSwayFlags;
        self->width = effectParam->width;
        self->height = effectParam->height;
        sceVu0CopyVector(AddressOf(self, posX), AddressOf(effectParam, posX));
        self->posW = 1.0f;
        sceVu0CopyVector(AddressOf(self, gap030[0]), AddressOf(effectParam, velX));
        sceVu0CopyVector(AddressOf(self, gap030[16]), AddressOf(effectParam, accelX));
        sceVu0CopyVector(AddressOf(self, waveAmpX), AddressOf(effectParam, waveAmpX));
        sceVu0CopyVector(AddressOf(self, waveFreqX), AddressOf(effectParam, waveFreqX));
        sceVu0CopyVector(AddressOf(self, scaleX), AddressOf(effectParam, sizeX));
        sceVu0CopyVector(AddressOf(self, scaleVelX), AddressOf(effectParam, scaleVelX));
        sceVu0CopyVector(AddressOf(self, scaleWaveAmpX), AddressOf(effectParam, scaleWaveAmpX));
        sceVu0CopyVector(AddressOf(self, scaleWaveFreqX), AddressOf(effectParam, scaleWaveFreqX));
        self->fadeMode = effectParam->fadeMode;
        self->blendFlags = effectParam->blend;
        self->texture = Pointer<CTexture>(effectParam->texture);
        *AddressOf(self, texRectX).as<Quad>() = *AddressOf(effectParam, texU).as<Quad>();
        self->animList = Pointer<int>(effectParam->texAnime);
        self->animPeriod = effectParam->texAnimeLoop;
        int fadeMode = self->fadeMode;
        if (fadeMode == 2)
        {
            self->alpha = effectParam->alpha;
            self->alphaStep = -effectParam->alpha / Float(self->life);
            return;
        }
        if (fadeMode == 1)
        {
            self->alpha = effectParam->alpha;
            self->alphaStep = (1.0f - effectParam->alpha) / Float(self->life);
            return;
        }
        if (fadeMode)
            return;
        self->alpha = effectParam->alpha;
        self->alphaStep = 0.0f;
    }

    // CCandleEffect::Draw(): it calls MGRotTransPers3DSprite, MGSetGsZBUF, fptosi, MGSetGsALPHA, GetVif1Packet,
    // set3DSprite.
    DC_FUNCTION(0x163b20, "Draw__13CCandleEffectFv", void, CCandleEffect_Draw, (Pointer<CCandleEffect> self))
    {
        Frame<0xa0> frame;
        Pointer<int> intVector(frame + 0x50);
        Pointer<int> intVector2(frame + 0x60);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x88);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x90);
        Pointer<uint8_t> gsZbufReg(frame + 0x90);
        Pointer<SpriteRgba> spriteRgba(frame + 0x9c);
        if (!self->texture)
            return;
        if (!self->active)
            return;
        if (!MGRotTransPers3DSprite(intVector, intVector2, Vector(self->posX, self->posY, self->posZ, 1.0f), self->scaleX, self->scaleY, 0))
            return;
        int n = intVector[1];
        intVector2[1] = n + ((intVector2[1] - n) >> 1);
        *spriteRgba = *Pointer<SpriteRgba>(0x2a1efc);
        copyBytes(gsAlphaFields, mgAlpha, 8);
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        int animFrame = 7 - fptosi(self->animFrame);
        int i = animFrame & 3;
        if (animFrame < 0 && i)
            i -= 4;
        MGSetGsALPHA(gsAlphaFields);
        *intRect = {i << 5, (animFrame >> 2) << 5, 32, 32};
        int vif1Packet = GetVif1Packet();
        set3DSprite(vif1Packet, self->texture, intRect, intVector, intVector2, spriteRgba);
        MGSetGsALPHA(mgAlpha);
        MGSetGsZBUF(mgZBuffer);
    }

    // CRunEffect::CRunEffect(): a leaf (no calls).
    DC_FUNCTION(0x1639f0, "__ct__10CRunEffectFv", Pointer<CRunEffect>, CRunEffect_construct, (Pointer<CRunEffect> self))
    {
        int rise = 0;
        for (;;)
        {
            if (rise >= 8)
            {
                self->lit = 0;
                return self;
            }
            loopTurned();
            self->rises[rise] = 0.0f;
            self->framesLeft[rise] = 0;
            rise++;
        }
    }

    // CCandleEffect::CCandleEffect(): it calls CCandleEffect::Initialize.
    DC_FUNCTION(0x163a60, "__ct__13CCandleEffectFv", Pointer<CCandleEffect>, CCandleEffect_construct, (Pointer<CCandleEffect> self))
    {
        CCandleEffect_Initialize(self);
        return self;
    }

    // blendTextuerTest(sceVif1Packet *, int, int, int, const CRect<i> &, CTexture *, const CRect<i> &, const CRect<i>
    // &, float, float): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, fptosi, rand, sceVif1PkCloseGifTag and others.
    DC_FUNCTION(0x162d80, "blendTextuerTest__FP13sceVif1PacketiiiRC8CRect<i>P8CTextureRC8CRect<i>RC8CRect<i>ff", void, blendTextuerTest, (int vif1Packet, int a1, int a2, int a3, Pointer<IntRect> intRect, Pointer<CTexture> texture, Pointer<IntRect> intRect2, Pointer<IntRect> intRect3, Float a8, Float rasterPhase))
    {
        Frame<0xe0> frame;
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0xb8);
        Pointer<GsTestFields> gsTestFields(frame + 0xc0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xc8);
        Pointer<uint64_t> values(frame + 0xc8);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xd0);
        Pointer<Float> value(frame + 0xdc);
        *value = 1.0f;
        MGGetFBuffTex(gsTex0Reg);
        Float f = a8 / Float(10000);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 6, gsTex0Reg->value);
        sceVif1PkAddGsAD(vif1Packet, 20, 97);
        sceVif1PkAddGsAD(vif1Packet, 76, (uint64_t(a3) << 24) | (uint64_t(a1 >> 5) | (uint64_t(a2) << 16)));
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        uint32_t n = 0;
        int i = 0;
        int i2 = 0;
        Float f2 = 0.0f;
        for (int h = 0; turn(h < intRect->h); h += 2)
        {
            int i3 = i2 + fptosi(rasterPhase);
            if (i3 >= 8)
                i3 -= 8;
            int n2 = fptosi(16.0f * (f * (f2 * asFloat(waveAnimeCnt[i3]))));
            i += 2;
            int x = intRect->x;
            int n3 = (x << 4) + n2;
            if (n3 < 0)
                n3 = 0;
            int w = n2 + ((x + intRect->w) << 4);
            if (w >= 10225)
                w = 10224;
            sceVif1PkAddGsAD(vif1Packet, 6, gsTex0Reg->value);
            sceVif1PkAddGsAD(vif1Packet, 0, 278);
            sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | 0x80808080);
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(n3) | (uint64_t(int((intRect->y + n) << 4)) << 16));
            sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t((h << 4) + 30976) << 16) | 27648);
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(w) | (uint64_t((intRect->y + i) << 4) << 16));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->w << 4) + 27648) | (uint64_t(((h + 2) << 4) + 30976) << 16));
            n = i;
            i2++;
            if (i2 >= 8)
                f2 = 1.3f * Float(rand()) / 2.1474836e+09f;
            if (i2 >= 8)
                i2 = 0;
        }
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        copyBytes(gsAlphaFields, mgAlpha, 8);
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend = (gsAlphaFields->blend & -49) | 32;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        sceVif1PkAddGsAD(vif1Packet, 66, *gsAlphaFields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect3->x << 4) | (uint64_t(intRect3->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect2->x << 4) + 27648) | (uint64_t((intRect2->y << 4) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect3->x + intRect3->w) << 4) | (uint64_t((intRect3->y + intRect3->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect2->x + intRect2->w) << 4) + 27648) | (uint64_t(((intRect2->y + intRect2->h) << 4) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0xba)) << 54) >> 58) << 24) | (uint64_t((*gsTex0Reg.as<uint16_t>() & 16383) >> 5) | (((gsTex0Reg->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x162d80);
}
