// CRunEffect::Draw: the dust a running character kicks up, drawn as 3D sprites (set3DSprite, set3DSpriteFog,
// MGRotTransPers3DSprite; the port draws them natively).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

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

    // void CRunEffect::Draw(): the run's dust drawn.
    DC_FUNCTION(0x163480, "Draw__10CRunEffectFv", void, CRunEffect_Draw, (Pointer<CRunEffect> self))
    {
        Frame<0x100> frame;
        World &w = world();
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29a0f0, -1);
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x29a0f8, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        int n = frame + 0xc0;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x266910);
        MGCalcColor(frame + 0xb0, n);
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) + 80.0f).bits;
        int n2 = frame + 0xb4;
        Member(FVector, y, uint32_t(n2)) = (asFloat(Member(FVector, y, uint32_t(n2))) + 60.0f).bits;
        int n3 = frame + 0xb8;
        Member(FVector, z, uint32_t(n3)) = (asFloat(Member(FVector, z, uint32_t(n3))) + 40.0f).bits;
        if (asFloat(Pointer<FVector>(frame + 0xb0)->x) > 255.0f)
            Pointer<FVector>(frame + 0xb0)->x = Float(255.0f).bits;
        if (asFloat(Member(FVector, y, uint32_t(n2))) > 255.0f)
            Member(FVector, y, uint32_t(n2)) = Float(255.0f).bits;
        if (asFloat(Member(FVector, z, uint32_t(n3))) > 255.0f)
            Member(FVector, z, uint32_t(n3)) = Float(255.0f).bits;
        if (self->lit)
        {
            Pointer<SpriteRgba>(frame + 0xfc)->red = fptosi(asFloat(Pointer<FVector>(frame + 0xb0)->x));
            Member(SpriteRgba, green, frame + 0xfd) = fptosi(asFloat(Member(FVector, y, uint32_t(n2))));
            Member(SpriteRgba, blue, frame + 0xfe) = fptosi(asFloat(Member(FVector, z, uint32_t(n3))));
            Member(SpriteRgba, alpha, frame + 0xff) = 128;
        }
        else
        {
            Pointer<SpriteRgba>(frame + 0xfc)->red = 128;
            Member(SpriteRgba, green, frame + 0xfd) = 128;
            Member(SpriteRgba, blue, frame + 0xfe) = 128;
            Member(SpriteRgba, alpha, frame + 0xff) = 128;
        }
        w.runDustSide = w.runDustSide ^ 1;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            Pointer<CRunEffect> runEffect((i << 2) + self.address);
            int n4 = runEffect.address + 176;
            int framesLeft = runEffect->framesLeft[0];
            if (framesLeft)
            {
                Float f = Float(framesLeft);
                if (MGRotTransPers3DSprite(frame + 0x70, frame + 0x80, self.address + (i << 4) + 16, 12.0f - 0.5f * f, 5.5f - 0.25f * f, 0) == 1)
                {
                    Pointer<IntVector>(frame + 0x90)->x = Pointer<IntVector>(frame + 0x80)->x;
                    Member(IntVector, y, frame + 0x94) = Member(IntVector, y, frame + 0x74);
                    Member(IntVector, z, frame + 0x98) = Member(IntVector, z, frame + 0x78);
                    Member(IntVector4, w, frame + 0x9c) = Member(IntVector4, w, frame + 0x7c);
                    Pointer<IntVector>(frame + 0xa0)->x = Pointer<IntVector>(frame + 0x70)->x;
                    Member(IntVector, y, frame + 0xa4) = Member(IntVector, y, frame + 0x84);
                    Member(IntVector, z, frame + 0xa8) = Member(IntVector, z, frame + 0x88);
                    Member(IntVector4, w, frame + 0xac) = Member(IntVector4, w, frame + 0x8c);
                    int framesLeft2 = uint8_t(Element(CRunEffect, framesLeft, uint32_t(n4)));
                    Member(SpriteRgba, alpha, frame + 0xff) = framesLeft2 * 10;
                    if (w.runDustSide)
                    {
                        Pointer<IntRect>(frame + 0xd0)->x = 0;
                        Member(IntRect, y, frame + 0xd4) = 0;
                        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x20)).bits;
                        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x20)).bits;
                        set3DSprite3(0, texture2, frame + 0xd0, frame + 0x70, frame + 0x90, frame + 0xa0, frame + 0x80, frame + 0xfc);
                    }
                    else
                    {
                        Pointer<IntRect>(frame + 0xe0)->x = 0;
                        Member(IntRect, y, frame + 0xe4) = 0;
                        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x20)).bits;
                        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x20)).bits;
                        set3DSprite3(0, texture22, frame + 0xe0, frame + 0x70, frame + 0x90, frame + 0xa0, frame + 0x80, frame + 0xfc);
                    }
                }
            }
            i++;
        }
    }

    // initBlendCnt(int, float): it calls sinf.
    DC_FUNCTION(0x162cc0, "initBlendCnt__Fif", void, initBlendCnt, (int a0, Float a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= a0)
                return;
            loopTurned();
            *Pointer<uint32_t>((i << 2) + 0x1d18980) = (sinf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * (360.0f / Float(a0) * Float(i)) / 180.0f) * a1).bits;
            i++;
        }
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
        Pointer<CRunEffect> runEffect((n << 4) + self.address);
        runEffect->places[0].x = a1->x;
        runEffect->places[0].y = a1->y;
        runEffect->places[0].z = a1->z;
        runEffect->places[0].w = Float(1.0f).bits;
        Pointer<CRunEffect> runEffect2((n << 2) + self.address);
        runEffect2->rises[0] = *Pointer<uint32_t>(0x2a186c);
        runEffect2->framesLeft[0] = 16;
    }

    // CRunEffect::Step(): a leaf (no calls).
    DC_FUNCTION(0x163980, "Step__10CRunEffectFv", void, CRunEffect_Step, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            Pointer<CRunEffect> runEffect((i << 2) + self);
            int n = runEffect.address + 176;
            if (runEffect->framesLeft[0])
            {
                Element(CRunEffect, framesLeft, uint32_t(n))--;
                runEffect->rises[0] = (asFloat(runEffect->rises[0]) - asFloat(*Pointer<uint32_t>(0x2a19e0))).bits;
                Pointer<CRunEffect> runEffect2((i << 4) + self);
                runEffect2->places[0].y = (asFloat(runEffect2->places[0].y) + asFloat(runEffect->rises[0])).bits;
            }
            i++;
        }
    }

    // CCandleEffect::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x163a30, "Initialize__13CCandleEffectFv", void, CCandleEffect_Initialize, (Pointer<CCandleEffect> self))
    {
        self->active = 1;
        self->animFrame = 0;
        self->scaleY = Float(1.0f).bits;
        self->scaleX = Float(1.0f).bits;
        self->texture = 0;
    }

    // CCandleEffect::SetTexture(CTexture *): a leaf (no calls).
    DC_FUNCTION(0x163a90, "SetTexture__13CCandleEffectFP8CTexture", void, CCandleEffect_SetTexture, (Pointer<CCandleEffect> self, int a1))
    {
        self->texture = a1;
    }

    // CCandleEffect::SetScale(float, float): a leaf (no calls).
    DC_FUNCTION(0x163aa0, "SetScale__13CCandleEffectFff", void, CCandleEffect_SetScale, (Pointer<CCandleEffect> self, Float a1, Float a2))
    {
        self->scaleX = a1.bits;
        self->scaleY = a2.bits;
    }

    // CCandleEffect::SetPosition(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x163ab0, "SetPosition__13CCandleEffectFPf", void, CCandleEffect_SetPosition, (int self, int a1))
    {
        sceVu0CopyVector(self + 16, a1);
    }

    // CCandleEffect::Step(): a leaf (no calls).
    DC_FUNCTION(0x163ae0, "Step__13CCandleEffectFv", void, CCandleEffect_Step, (Pointer<CCandleEffect> self))
    {
        Float f = asFloat(self->animFrame) + asFloat(*Pointer<uint32_t>(0x2a1a80));
        self->animFrame = f.bits;
        if (f <= 8.0f)
            return;
        self->animFrame = 0;
    }

    // C3DSprite::Draw(): it calls MGRotTransPers3DSprite, MGSetGsALPHA, MGSetGsZBUF, GetVif1Packet, set3DSprite.
    DC_FUNCTION(0x163d20, "Draw__9C3DSpriteFv", void, C3DSprite_Draw, (Pointer<C3DSprite> self))
    {
        Frame<0x50> frame;
        if (!self->texture)
            return;
        self->posW = 0x3f800000;
        if (!MGRotTransPers3DSprite(frame + 0x20, frame + 0x30, self, asFloat(self->width), asFloat(self->height), 0))
            return;
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0x40);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        if (int(self->alphaBlend) > 0)
        {
            Pointer<GsAlphaFields>(frame + 0x40)->blend &= -4;
            Pointer<GsAlphaFields>(frame + 0x40)->blend = (Pointer<GsAlphaFields>(frame + 0x40)->blend & -13) | 8;
            Pointer<GsAlphaFields>(frame + 0x40)->blend &= -49;
            Pointer<GsAlphaFields>(frame + 0x40)->blend = (Pointer<GsAlphaFields>(frame + 0x40)->blend & -193) | 64;
            MGSetGsALPHA(gsAlphaReg);
        }
        if (self->zBuffer)
        {
            Pointer<GsZbufReg> gsZbufReg(frame + 0x48);
            gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
            Member(GsZbufFields, mask, frame + 0x4c) = (Member(GsZbufFields, mask, frame + 0x4c) & -2) | 1;
            MGSetGsZBUF(gsZbufReg);
        }
        int vif1Packet = GetVif1Packet();
        set3DSprite(vif1Packet, self->texture, self.address + 32, frame + 0x20, frame + 0x30, self.address + 48);
        if (self->alphaBlend)
            MGSetGsALPHA(0x2a23e8);
        if (!self->zBuffer)
            return;
        MGSetGsZBUF(0x2a23e0);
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
        *Pointer<Quad>(self.address + 32) = *Pointer<Quad>(frame + 0);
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
        sceVu0CopyVector(self.address + 32, a1.address + 32);
        self->posW = 0x3f800000;
        sceVu0CopyVector(self.address + 48, a1.address + 48);
        sceVu0CopyVector(self.address + 64, a1.address + 64);
        sceVu0CopyVector(self.address + 80, a1.address + 80);
        sceVu0CopyVector(self.address + 96, a1.address + 96);
        sceVu0CopyVector(self.address + 128, a1.address + 112);
        sceVu0CopyVector(self.address + 144, a1.address + 128);
        sceVu0CopyVector(self.address + 160, a1.address + 144);
        sceVu0CopyVector(self.address + 176, a1.address + 160);
        self->fadeMode = a1->fadeMode;
        self->blendFlags = a1->blend;
        self->texture = a1->texture;
        *Pointer<Quad>(self.address + 224) = *Pointer<Quad>(a1.address + 192);
        self->animList = a1->texAnime;
        self->animPeriod = a1->texAnimeLoop;
        int fadeMode = self->fadeMode;
        if (fadeMode == 2)
        {
            self->alpha = a1->alpha;
            self->alphaStep = (-asFloat(a1->alpha) / Float(int16_t(self->life))).bits;
            return;
        }
        if (fadeMode == 1)
        {
            self->alpha = a1->alpha;
            self->alphaStep = ((1.0f - asFloat(a1->alpha)) / Float(int16_t(self->life))).bits;
            return;
        }
        if (fadeMode)
            return;
        self->alpha = a1->alpha;
        self->alphaStep = 0;
    }

    // CCandleEffect::Draw(): it calls MGRotTransPers3DSprite, MGSetGsZBUF, fptosi, MGSetGsALPHA, GetVif1Packet,
    // set3DSprite.
    DC_FUNCTION(0x163b20, "Draw__13CCandleEffectFv", void, CCandleEffect_Draw, (Pointer<CCandleEffect> self))
    {
        Frame<0xa0> frame;
        if (!self->texture)
            return;
        if (!self->active)
            return;
        Pointer<FVector>(frame + 0x40)->x = self->posX;
        Member(FVector, y, frame + 0x44) = self->posY;
        Member(FVector, z, frame + 0x48) = self->posZ;
        Member(FVector, w, frame + 0x4c) = Float(1.0f).bits;
        if (!MGRotTransPers3DSprite(frame + 0x50, frame + 0x60, frame + 0x40, asFloat(self->scaleX), asFloat(self->scaleY), 0))
            return;
        int n = frame + 0x64;
        int n2 = *Pointer<uint32_t>(frame + 0x54);
        *Pointer<uint32_t>(n) = n2 + ((int(*Pointer<uint32_t>(n) - n2)) >> 1);
        *Pointer<uint32_t>(frame + 0x9c) = *Pointer<uint32_t>(0x2a1efc);
        *Pointer<uint64_t>(frame + 0x88) = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x88)->blend &= -4;
        Pointer<GsAlphaFields>(frame + 0x88)->blend = (Pointer<GsAlphaFields>(frame + 0x88)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0x88)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0x88)->blend = (Pointer<GsAlphaFields>(frame + 0x88)->blend & -193) | 64;
        Pointer<GsZbufReg> gsZbufReg(frame + 0x90);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x94) = (Member(GsZbufFields, mask, frame + 0x94) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        int n3 = 7 - fptosi(asFloat(self->animFrame));
        int i = n3 & 3;
        if (n3 < 0 && i)
            i -= 4;
        MGSetGsALPHA(frame + 0x88);
        Pointer<IntRect>(frame + 0x70)->x = i << 5;
        Member(IntRect, y, frame + 0x74) = (n3 >> 2) << 5;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x20)).bits;
        int vif1Packet = GetVif1Packet();
        set3DSprite(vif1Packet, self->texture, frame + 0x70, frame + 0x50, frame + 0x60, frame + 0x9c);
        MGSetGsALPHA(0x2a23e8);
        MGSetGsZBUF(0x2a23e0);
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
            Pointer<CRunEffect> runEffect((i << 2) + self.address);
            runEffect->rises[0] = 0;
            runEffect->framesLeft[0] = 0;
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
        uint32_t n = a5;
        *Pointer<uint32_t>(frame + 0xdc) = 0x3f800000;
        MGGetFBuffTex(frame + 0xb8);
        Float f = a8 / Float(10000);
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 63, 0);
        sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(frame + 0xb8));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 76, (uint64_t(a3) << 24) | (uint64_t(a1 >> 5) | (uint64_t(a2) << 16)));
        int n2 = frame + 0xc0;
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0xc0)->alphaTest &= -2;
        int n3 = frame + 0xc2;
        Member(GsTestFields, depthTest, uint32_t(n3)) = (Member(GsTestFields, depthTest, uint32_t(n3)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n3)) = (Member(GsTestFields, depthTest, uint32_t(n3)) & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n2));
        int n4 = frame + 0xc8;
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0xcc) = (Member(GsZbufFields, mask, frame + 0xcc) & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(n4));
        uint32_t n5 = 0;
        int i = 0;
        int i2 = 0;
        Float f2 = 0.0f;
        for (int i3 = 0; turn(i3 < int(a4->h)); i3 += 2)
        {
            int i4 = i2 + fptosi(a9);
            if (i4 >= 8)
                i4 -= 8;
            int fptosi2 = fptosi(16.0f * (f * (f2 * asFloat(*Pointer<uint32_t>((i4 << 2) + 0x1d18980)))));
            i += 2;
            int x = a4->x;
            int n6 = (x << 4) + fptosi2;
            if (n6 < 0)
                n6 = 0;
            int n7 = fptosi2 + ((x + a4->w) << 4);
            if (n7 >= 10225)
                n7 = 10224;
            sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(frame + 0xb8));
            sceVif1PkAddGsAD(a0, 0, 278);
            sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xdc)) << 32) | 0x80808080);
            sceVif1PkAddGsAD(a0, 3, uint64_t(n6) | (uint64_t(int((a4->y + n5) << 4)) << 16));
            sceVif1PkAddGsAD(a0, 4, (uint64_t((i3 << 4) + 30976) << 16) | 27648);
            sceVif1PkAddGsAD(a0, 3, uint64_t(n7) | (uint64_t(int((a4->y + i) << 4)) << 16));
            sceVif1PkAddGsAD(a0, 4, uint64_t(int((a4->w << 4) + 27648)) | (uint64_t(((i3 + 2) << 4) + 30976) << 16));
            n5 = i;
            i2++;
            if (i2 >= 8)
            {
                int rand2 = rand();
                f2 = asFloat(*Pointer<uint32_t>(0x2a1da8)) * Float(rand2) / 2.1474836e+09f;
            }
            if (i2 >= 8)
                i2 = 0;
        }
        sceVif1PkAddGsAD(a0, 63, 0);
        int n8 = frame + 0xd0;
        *Pointer<uint64_t>(n8) = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0xd0)->blend = (Pointer<GsAlphaFields>(frame + 0xd0)->blend & -4) | 2;
        Pointer<GsAlphaFields>(frame + 0xd0)->blend = (Pointer<GsAlphaFields>(frame + 0xd0)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0xd0)->blend = (Pointer<GsAlphaFields>(frame + 0xd0)->blend & -49) | 32;
        Pointer<GsAlphaFields>(frame + 0xd0)->blend = (Pointer<GsAlphaFields>(frame + 0xd0)->blend & -193) | 64;
        sceVif1PkAddGsAD(a0, 66, *Pointer<uint64_t>(n8));
        sceVif1PkAddGsAD(a0, 0, 342);
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xdc)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(n + 40));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a7->x << 4)) | (uint64_t(int(a7->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a6->x << 4) + 27648)) | (uint64_t(int((a6->y << 4) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a7->x + a7->w) << 4)) | (uint64_t(int((a7->y + a7->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((a6->x + a6->w) << 4) + 27648)) | (uint64_t(int(((a6->y + a6->h) << 4) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0xba)) << 54) >> 58) << 24) | (uint64_t((*Pointer<uint16_t>(frame + 0xb8) & 16383) >> 5) | (((*Pointer<uint64_t>(frame + 0xb8) << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkAddGsAD(a0, 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkAddGsAD(a0, 63, 0);
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x162d80);
}
