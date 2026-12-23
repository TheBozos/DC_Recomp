// CFireOmni: the fire effect's set-up (FireCreate: its flames' textures and blend tables, made once from the texture
// manager's) and its raster draw (DrawRaster: the flame sprites, set3DSprite and MGRotTransPers3DSprite, with the GS
// alpha and Z registers set in the draw packet: GS packets the original writes in RAM).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void CFireOmni::FireCreate(): the fire's textures and their blend made.
    DC_FUNCTION(0x1617c0, "FireCreate__9CFireOmniFv", void, CFireOmni_FireCreate, (Pointer<CFireOmni> self))
    {
        Frame<0xe0> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        Pointer<IntRect> intRect3(frame + 0x70);
        Pointer<IntRect> intRect4(frame + 0x80);
        Pointer<IntRect> intRect5(frame + 0x90);
        Pointer<IntRect> intRect6(frame + 0xa0);
        Pointer<IntRect> intRect7(frame + 0xb0);
        Pointer<IntRect> intRect8(frame + 0xc0);
        Pointer<uint16_t> values(frame + 0xd0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29a0c0 /* "d01e02" */, -1);
        if (!texture)
            return;
        if (texture->kind != 1)
        {
            Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1);
            *Pointer<uint64_t>(frame + 0xd8) = texture2->tex0;
            int flameFrame = fptosi(self->flameFrame);
            *intRect8 = {0, flameFrame << 6, 64, 64};
            *intRect7 = {0, 0, 128, 128};
            int y = fptosi(self->scroll);
            *intRect6 = {0, y, 128, 64};
            *intRect5 = {0, 0, 128, 128};
            Pointer<CTexture> texture3 = CTextureManager_GetTexture2(TexManager, 0x29a0d0 /* "d01e03" */, -1);
            Pointer<CTexture> texture4 = CTextureManager_GetTexture2(TexManager, 0x29a0c0 /* "d01e02" */, -1);
            blendTextuer(0, values[4] & 16383, (*Pointer<uint64_t>(frame + 0xd8) << 44) >> 58, (uint64_t(values[5]) << 54) >> 58, texture3, intRect5, intRect6, texture4, intRect7, intRect8);
            return;
        }
        int flameFrame = fptosi(self->flameFrame);
        int i = flameFrame & 3;
        if (flameFrame < 0 && i)
            i -= 4;
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1);
        *values.as<uint64_t>() = texture2->tex0;
        *intRect4 = {i << 6, (flameFrame >> 2) << 6, 64, 64};
        *intRect3 = {0, 0, 128, 128};
        int y = fptosi(self->scroll);
        *intRect2 = {0, y, 128, 64};
        *intRect = {0, 0, 128, 128};
        Pointer<CTexture> texture3 = CTextureManager_GetTexture2(TexManager, 0x29a0d0 /* "d01e03" */, -1);
        Pointer<CTexture> texture4 = CTextureManager_GetTexture2(TexManager, 0x29a0c0 /* "d01e02" */, -1);
        blendTextuer(0, values[0] & 16383, (*values.as<uint64_t>() << 44) >> 58, (uint64_t(values[1]) << 54) >> 58, texture3, intRect, intRect2, texture4, intRect3, intRect4);
    }

    // void CFireOmni::DrawRaster(): the fire's flames drawn as sprites.
    DC_FUNCTION(0x162310, "DrawRaster__9CFireOmniFv", void, CFireOmni_DrawRaster, (Pointer<CFireOmni> self))
    {
        Frame<0xf0> frame;
        Pointer<IntVector> intVector(frame + 0x70);
        Pointer<int> values(frame + 0x80);
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xb0);
        Pointer<uint16_t> values2(frame + 0xe8);
        if (MGRotTransPers3DSprite(intVector, values, Vector(self->position.x, 3.0f + self->position.y, self->position.z, 1.0f), 15.0f, 16.0f, 0) != 1)
            return;
        int x = intVector->x;
        int x2 = (x - 27648) >> 4;
        int y = intVector->y;
        int y2 = (y - 30976) >> 3;
        int w = (values[0] - x) >> 4;
        int h = (values[1] - y) >> 4 >> 1;
        if (x2 + w >= 640 && x2 < 640)
            w = 639 - x2;
        if (x2 < 0)
        {
            int n = x2 + w;
            if (n > 0)
            {
                w = n;
                x2 = 0;
            }
        }
        if (y2 <= 0)
        {
            h += y2 >> 1;
            y2 = 0;
        }
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1);
        *values2.as<uint64_t>() = texture->tex0;
        *intRect3 = {0, 0, 64, 64};
        *intRect2 = {0, 0, w, h};
        *intRect = {x2, y2 >> 1, w, h};
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x29a0e8 /* "alpha01" */, -1);
        blendTextuerTest(0, values2[0] & 16383, (*values2.as<uint64_t>() << 44) >> 58, (uint64_t(values2[1]) << 54) >> 58, intRect, texture2, intRect2, intRect3, Float(intVector->z >> 4), self->rasterPhase);
        set2DSprite(0, CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1), Rect(x2, y2, w, h << 1), Rect(1, 1, w - 2, h - 2));
    }

    // void CFireOmni::DrawFire(int, int, CCamera *, float *, float, int, float): the fire drawn: its flames as 3D
    // sprites with fog, their blend (blendTextuer) and the GS registers set in the packet.
    DC_FUNCTION(0x161ac0, "DrawFire__9CFireOmniFiiP7CCameraPffif", void, CFireOmni_DrawFire, (Pointer<CFireOmni> self, int a1, int a2, Pointer<CCamera> camera2, Pointer<Float> a4, Float size, int pointKind, Float a7))
    {
        Frame<0x170> frame;
        Pointer<FireOmniDrawFireFrame> fireOmniDrawFireFrame(frame + 0x0);
        Pointer<FVector> pos(frame + 0x90);
        Pointer<FVector> ref(frame + 0xa0);
        Pointer<FVector> pos2(frame + 0xd0);
        Pointer<IntVector4> intVector4(frame + 0xe0);
        Pointer<IntVector4> intVector42(frame + 0xf0);
        Pointer<IntVector4> intVector43(frame + 0x100);
        Pointer<IntVector4> intVector44(frame + 0x110);
        Pointer<SpriteRgba> spriteRgba(frame + 0x16c);
        if (!self->texSet)
        {
            if (!self->texture0)
                self->texture0 = CTextureManager_GetTexture2(TexManager, 0x29a0d8 /* "lightling" */, -1);
            if (!self->texture1)
                self->texture1 = CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1);
        }
        CCamera_GetPos(camera2, pos);
        CCamera_GetRef(camera2, ref);
        sceVu0SubVector(pos, pos, ref);
        sceVu0Normalize(pos, pos);
        sceVu0ScaleVector(pos, pos, a7);
        fireOmniDrawFireFrame->fog.bits = *Pointer<uint32_t>(0x2a1ef8);
        if (pointKind & 1)
        {
            *pos2 = {self->position.x, 4.6f + self->position.y, self->position.z, 1.0f};
            if (MGRotTransPers3DSprite(intVector4, intVector42, pos2, 18.0f * size, 9.0f * size, 1) == 1)
            {
                set3DSpriteFog(0, self->texture0, Rect(0, 0, 64, 64), intVector4, intVector42, spriteRgba);
                set3DSpriteFog(0, self->texture1, Rect(2, 2, 124, 124), intVector4, intVector42, spriteRgba);
            }
        }
        if (pointKind & 2)
        {
            self->drawCount++;
            srand(self->seed);
            if (self->drawCount >= 5)
            {
                Float flickerH = 1.0f + 0.1f * Float(rand()) / 2.1474836e+09f;
                self->flickerW = flickerH;
                self->flickerH = flickerH;
                self->drawCount = 0;
            }
            *pos2 = {self->position.x, 4.6f + self->position.y, self->position.z, 1.0f};
            if (MGRotTransPers3DSprite(intVector4, intVector42, pos2, 45.0f * self->flickerW * size, 45.0f * self->flickerH * size / 2.0f, 1) == 1)
            {
                fireOmniDrawFireFrame->cornerB.x = fireOmniDrawFireFrame->spriteMax.x;
                fireOmniDrawFireFrame->cornerB.y = fireOmniDrawFireFrame->spriteMin.y;
                fireOmniDrawFireFrame->cornerB.z = fireOmniDrawFireFrame->spriteMin.z;
                intVector43->w = intVector4->w;
                fireOmniDrawFireFrame->cornerC.x = fireOmniDrawFireFrame->spriteMin.x;
                fireOmniDrawFireFrame->cornerC.y = fireOmniDrawFireFrame->spriteMax.y;
                fireOmniDrawFireFrame->cornerC.z = fireOmniDrawFireFrame->spriteMax.z;
                intVector44->w = intVector42->w;
                pos2->x += pos->x;
                pos2->y += pos->y;
                pos2->z += pos->z;
                Float f = 45.0f * size;
                if (MGRotTransPers3DSprite(AddressOf(fireOmniDrawFireFrame, innerMin), AddressOf(fireOmniDrawFireFrame, innerMax), pos2, f + self->flickerW, (f + self->flickerH) / 2.0f, 0) == 1)
                {
                    int z = fireOmniDrawFireFrame->innerMin.z;
                    fireOmniDrawFireFrame->spriteMax.z = z;
                    fireOmniDrawFireFrame->cornerC.z = z;
                    fireOmniDrawFireFrame->spriteMin.z = z;
                    fireOmniDrawFireFrame->cornerB.z = z;
                }
                set3DSpriteFog2(0, self->texture0, Rect(0, 0, 64, 64), intVector4, intVector43, intVector44, intVector42, 128);
            }
        }
    }

    // CFireOmni::FireStep(): it calls rand, fptosi.
    DC_FUNCTION(0x1616f0, "FireStep__9CFireOmniFv", void, CFireOmni_FireStep, (Pointer<CFireOmni> self))
    {
        Float flameFrame = self->flameFrame - 0.4f;
        self->flameFrame = flameFrame;
        if (flameFrame <= 0.0f)
            self->flameFrame = 14.8f;
        Float scroll = self->scroll + 1.0f;
        self->scroll = scroll;
        if (scroll >= 128.0f)
            self->scroll = 0.0f;
        self->seed = fptosi(Float(60000) * Float(rand()) / 2.1474836e+09f);
    }

    // CFireOmni::SetTexture(CTexture *, CTexture *): a leaf (no calls).
    DC_FUNCTION(0x161aa0, "SetTexture__9CFireOmniFP8CTextureP8CTexture", void, CFireOmni_SetTexture, (Pointer<CFireOmni> self, Pointer<CTexture> texture0, Pointer<CTexture> texture1))
    {
        self->texture0 = texture0;
        self->texture1 = texture1;
        self->texSet = 1;
    }

    // CFireOmni::RasterStep(): it calls rand.
    DC_FUNCTION(0x162280, "RasterStep__9CFireOmniFv", void, CFireOmni_RasterStep, (Pointer<CFireOmni> self))
    {
        Float f = 2.0f * Float(rand()) / 2.1474836e+09f;
        Float rasterPhase = self->rasterPhase + f;
        self->rasterPhase = rasterPhase;
        if (rasterPhase < 8.0f)
            return;
        self->rasterPhase = 0.0f;
    }

    // CWater::CWater(): it calls CVisualVu1::CVisualVu1, CFrameVu1::CFrameVu1.
    DC_FUNCTION(0x1615c0, "__ct__6CWaterFv", void, CWater_construct, (Pointer<CWater> self))
    {
        CVisualVu1_construct(AddressOf(self, visual));
        self->visual.vtable = CVisualPolyVu1Vtable.as<CVisualVu1Vtbl>();
        CFrameVu1_construct(AddressOf(self, frame));
        self->rows = 0;
        self->columns = 0;
        self->vuDataB = 0;
        self->vuDataA = 0;
        self->word60 = 0;
        self->red = 128;
        self->green = 128;
        self->blue = 128;
        self->alpha = 128;
        self->ripple = 0.1f;
        self->damping = 0.015f;
        self->heightScale = 0.0f;
        self->slopeScale = 0.0f;
    }

    // CFireOmni::CFireOmni(): it calls rand, fptosi.
    DC_FUNCTION(0x161650, "__ct__9CFireOmniFv", void, CFireOmni_construct, (Pointer<CFireOmni> self))
    {
        self->rasterPhase = 0.0f;
        self->scroll = 0.0f;
        self->flameFrame = 15.0f;
        self->flickerW = 0.0f;
        self->flickerH = 0.0f;
        self->drawCount = fptosi(4.0f * Float(rand()) / 2.1474836e+09f);
        self->seed = 0;
        self->word00 = 0;
        self->texture1 = nullptr;
        self->texture0 = nullptr;
        self->texSet = 0;
    }

    // blendTextuer(sceVif1Packet *, int, int, int, CTexture *, const CRect<i> &, const CRect<i> &, CTexture *, const
    // CRect<i> &, const CRect<i> &): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x162580, "blendTextuer__FP13sceVif1PacketiiiP8CTextureRC8CRect<i>RC8CRect<i>P8CTextureRC8CRect<i>RC8CRect<i>", void, blendTextuer, (int vif1Packet, int a1, int a2, int a3, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, Pointer<CTexture> texture2, Pointer<IntRect> intRect3, Pointer<IntRect> intRect4))
    {
        Frame<0xd0> frame;
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0xa8);
        Pointer<GsTestFields> gsTestFields(frame + 0xb0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xb8);
        Pointer<uint64_t> values(frame + 0xb8);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xc0);
        Pointer<Float> value(frame + 0xcc);
        *value = 1.0f;
        MGGetFBuffTex(gsTex0Reg);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, 97);
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 6, gsTex0Reg->value);
        sceVif1PkAddGsAD(vif1Packet, 76, (uint64_t(a3) << 24) | (uint64_t(a1 >> 5) | (uint64_t(a2) << 16)));
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        sceVif1PkAddGsAD(vif1Packet, 0, 262);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 4) + 30976) << 16));
        int x = intRect2->x;
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((x + intRect2->w) << 4) | (uint64_t((x + intRect2->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27648) | (uint64_t(((intRect->y + intRect->h) << 4) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 4) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27648) | (uint64_t(((intRect->y + intRect->h) << 4) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        copyBytes(gsAlphaFields, mgAlpha, 8);
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 1;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend &= -193;
        sceVif1PkAddGsAD(vif1Packet, 66, *gsAlphaFields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 6, texture2->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect4->x << 4) | (uint64_t(intRect4->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect3->x << 4) + 27648) | (uint64_t((intRect3->y << 4) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect4->x + intRect4->w) << 4) | (uint64_t((intRect4->y + intRect4->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect3->x + intRect3->w) << 4) + 27648) | (uint64_t(((intRect3->y + intRect3->h) << 4) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0xaa)) << 54) >> 58) << 24) | (uint64_t((*gsTex0Reg.as<uint16_t>() & 16383) >> 5) | (((gsTex0Reg->value << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x162580);
}
