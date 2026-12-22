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
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29a0c0 /* "d01e02" */, -1));
        if (!texture2)
            return;
        if (texture2->kind != 1)
        {
            Pointer<CTexture> texture22(CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1));
            *Pointer<uint64_t>(frame + 0xd8) = texture22->tex0;
            int fptosi2 = fptosi(self->flameFrame);
            intRect8->x = 0;
            intRect8->y = fptosi2 << 6;
            intRect8->w = 64;
            intRect8->h = 64;
            intRect7->x = 0;
            intRect7->y = 0;
            intRect7->w = 128;
            intRect7->h = 128;
            int fptosi3 = fptosi(self->scroll);
            intRect6->x = 0;
            intRect6->y = fptosi3;
            intRect6->w = 128;
            intRect6->h = 64;
            intRect5->x = 0;
            intRect5->y = 0;
            intRect5->w = 128;
            intRect5->h = 128;
            int texture23 = CTextureManager_GetTexture2(TexManager, 0x29a0d0 /* "d01e03" */, -1);
            int texture24 = CTextureManager_GetTexture2(TexManager, 0x29a0c0 /* "d01e02" */, -1);
            blendTextuer(0, *Pointer<uint16_t>(frame + 0xd8) & 16383, (*Pointer<uint64_t>(frame + 0xd8) << 44) >> 58, (uint64_t(*Pointer<uint16_t>(frame + 0xda)) << 54) >> 58, texture23, intRect5, intRect6, texture24, intRect7, intRect8);
            return;
        }
        int fptosi2 = fptosi(self->flameFrame);
        int i = fptosi2 & 3;
        if (fptosi2 < 0 && i)
            i -= 4;
        Pointer<CTexture> texture22(CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1));
        *Pointer<uint64_t>(frame + 0xd0) = texture22->tex0;
        intRect4->x = i << 6;
        intRect4->y = (fptosi2 >> 2) << 6;
        intRect4->w = 64;
        intRect4->h = 64;
        intRect3->x = 0;
        intRect3->y = 0;
        intRect3->w = 128;
        intRect3->h = 128;
        int fptosi3 = fptosi(self->scroll);
        intRect2->x = 0;
        intRect2->y = fptosi3;
        intRect2->w = 128;
        intRect2->h = 64;
        intRect->x = 0;
        intRect->y = 0;
        intRect->w = 128;
        intRect->h = 128;
        int texture23 = CTextureManager_GetTexture2(TexManager, 0x29a0d0 /* "d01e03" */, -1);
        int texture24 = CTextureManager_GetTexture2(TexManager, 0x29a0c0 /* "d01e02" */, -1);
        blendTextuer(0, *Pointer<uint16_t>(frame + 0xd0) & 16383, (*Pointer<uint64_t>(frame + 0xd0) << 44) >> 58, (uint64_t(*Pointer<uint16_t>(frame + 0xd2)) << 54) >> 58, texture23, intRect, intRect2, texture24, intRect3, intRect4);
    }

    // void CFireOmni::DrawRaster(): the fire's flames drawn as sprites.
    DC_FUNCTION(0x162310, "DrawRaster__9CFireOmniFv", void, CFireOmni_DrawRaster, (Pointer<CFireOmni> self))
    {
        Frame<0xf0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<IntVector> intVector(frame + 0x70);
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xb0);
        Pointer<IntRect> intRect4(frame + 0xc0);
        Pointer<IntRect> intRect5(frame + 0xd0);
        vector->x = self->posX;
        vector->y = 3.0f + self->posY;
        vector->z = self->posZ;
        vector->w = 1.0f;
        if (MGRotTransPers3DSprite(intVector, frame + 0x80, vector, 15.0f, 16.0f, 0) != 1)
            return;
        int x4 = intVector->x;
        int n = (x4 - 27648) >> 4;
        int y4 = intVector->y;
        int n2 = (y4 - 30976) >> 3;
        int n3 = (int(*Pointer<uint32_t>(frame + 0x80) - x4)) >> 4;
        int i = (int(*Pointer<uint32_t>(frame + 0x84) - y4)) >> 4 >> 1;
        if (n + n3 >= 640 && n < 640)
            n3 = 639 - n;
        if (n < 0)
        {
            int n4 = n + n3;
            if (n4 > 0)
            {
                n3 = n4;
                n = 0;
            }
        }
        if (n2 <= 0)
        {
            i += n2 >> 1;
            n2 = 0;
        }
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1));
        *Pointer<uint64_t>(frame + 0xe8) = texture2->tex0;
        intRect3->x = 0;
        intRect3->y = 0;
        intRect3->w = 64;
        intRect3->h = 64;
        intRect2->x = 0;
        intRect2->y = 0;
        intRect2->w = n3;
        intRect2->h = i;
        intRect->x = n;
        intRect->y = n2 >> 1;
        intRect->w = n3;
        intRect->h = i;
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x29a0e8 /* "alpha01" */, -1);
        blendTextuerTest(0, *Pointer<uint16_t>(frame + 0xe8) & 16383, (*Pointer<uint64_t>(frame + 0xe8) << 44) >> 58, (uint64_t(*Pointer<uint16_t>(frame + 0xea)) << 54) >> 58, intRect, texture22, intRect2, intRect3, Float(intVector->z >> 4), self->rasterPhase);
        intRect5->x = 1;
        intRect5->y = 1;
        intRect5->w = n3 - 2;
        intRect5->h = i - 2;
        intRect4->x = n;
        intRect4->y = n2;
        intRect4->w = n3;
        intRect4->h = i << 1;
        set2DSprite(0, CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1), intRect4, intRect5);
    }

    // void CFireOmni::DrawFire(int, int, CCamera *, float *, float, int, float): the fire drawn: its flames as 3D
    // sprites with fog, their blend (blendTextuer) and the GS registers set in the packet.
    DC_FUNCTION(0x161ac0, "DrawFire__9CFireOmniFiiP7CCameraPffif", void, CFireOmni_DrawFire, (Pointer<CFireOmni> self, int a1, int a2, int a3, int a4, Float a5, int a6, Float a7))
    {
        Frame<0x170> frame;
        Pointer<FireOmniDrawFireFrame> fireOmniDrawFireFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> vector2(frame + 0xd0);
        Pointer<IntVector4> intVector4(frame + 0xe0);
        Pointer<IntVector4> intVector42(frame + 0xf0);
        Pointer<IntVector4> intVector43(frame + 0x100);
        Pointer<IntVector4> intVector44(frame + 0x110);
        Pointer<IntRect> intRect(frame + 0x120);
        Pointer<IntRect> intRect2(frame + 0x130);
        Pointer<IntRect> intRect3(frame + 0x140);
        if (!self->texSet)
        {
            if (!self->texture0)
                self->texture0 = CTextureManager_GetTexture2(TexManager, 0x29a0d8 /* "lightling" */, -1);
            if (!self->texture1)
                self->texture1 = CTextureManager_GetTexture2(TexManager, 0x29a0c8 /* "blender" */, -1);
        }
        CCamera_GetPos(a3, vector);
        CCamera_GetRef(a3, frame + 0xa0);
        sceVu0SubVector(vector.address, vector.address, frame + 0xa0);
        sceVu0Normalize(vector.address, vector.address);
        sceVu0ScaleVector(vector.address, vector.address, a7);
        fireOmniDrawFireFrame->fog.bits = *Pointer<uint32_t>(0x2a1ef8);
        if (a6 & 1)
        {
            vector2->x = self->posX;
            vector2->y = 4.6f + self->posY;
            vector2->z = self->posZ;
            vector2->w = 1.0f;
            if (MGRotTransPers3DSprite(intVector4, intVector42, vector2, 18.0f * a5, 9.0f * a5, 1) == 1)
            {
                intRect->x = 0;
                intRect->y = 0;
                intRect->w = 64;
                intRect->h = 64;
                set3DSpriteFog(0, self->texture0, intRect, intVector4, intVector42, frame + 0x16c);
                intRect2->x = 2;
                intRect2->y = 2;
                intRect2->w = 124;
                intRect2->h = 124;
                set3DSpriteFog(0, self->texture1, intRect2, intVector4, intVector42, frame + 0x16c);
            }
        }
        if (a6 & 2)
        {
            self->drawCount++;
            srand(self->seed);
            if (self->drawCount >= 5)
            {
                Float f2 = 1.0f + 0.1f * Float(rand()) / 2.1474836e+09f;
                self->flickerW = f2;
                self->flickerH = f2;
                self->drawCount = 0;
            }
            vector2->x = self->posX;
            vector2->y = 4.6f + self->posY;
            vector2->z = self->posZ;
            vector2->w = 1.0f;
            if (MGRotTransPers3DSprite(intVector4, intVector42, vector2, 45.0f * self->flickerW * a5, 45.0f * self->flickerH * a5 / 2.0f, 1) == 1)
            {
                fireOmniDrawFireFrame->cornerB.x = fireOmniDrawFireFrame->spriteMax.x;
                fireOmniDrawFireFrame->cornerB.y = fireOmniDrawFireFrame->spriteMin.y;
                fireOmniDrawFireFrame->cornerB.z = fireOmniDrawFireFrame->spriteMin.z;
                intVector43->w = intVector4->w;
                fireOmniDrawFireFrame->cornerC.x = fireOmniDrawFireFrame->spriteMin.x;
                fireOmniDrawFireFrame->cornerC.y = fireOmniDrawFireFrame->spriteMax.y;
                fireOmniDrawFireFrame->cornerC.z = fireOmniDrawFireFrame->spriteMax.z;
                intVector44->w = intVector42->w;
                vector2->x += vector->x;
                vector2->y += vector->y;
                vector2->z += vector->z;
                Float f2 = 45.0f * a5;
                if (MGRotTransPers3DSprite(frame + 0xb0, frame + 0xc0, vector2, f2 + self->flickerW, (f2 + self->flickerH) / 2.0f, 0) == 1)
                {
                    int z = fireOmniDrawFireFrame->innerMin.z;
                    fireOmniDrawFireFrame->spriteMax.z = z;
                    fireOmniDrawFireFrame->cornerC.z = z;
                    fireOmniDrawFireFrame->spriteMin.z = z;
                    fireOmniDrawFireFrame->cornerB.z = z;
                }
                intRect3->x = 0;
                intRect3->y = 0;
                intRect3->w = 64;
                intRect3->h = 64;
                set3DSpriteFog2(0, self->texture0, intRect3, intVector4, intVector43, intVector44, intVector42, 128);
            }
        }
    }

    // CFireOmni::FireStep(): it calls rand, fptosi.
    DC_FUNCTION(0x1616f0, "FireStep__9CFireOmniFv", void, CFireOmni_FireStep, (Pointer<CFireOmni> self))
    {
        Float f2 = self->flameFrame - 0.4f;
        self->flameFrame = f2;
        if (f2 <= 0.0f)
            self->flameFrame = 14.8f;
        Float f3 = self->scroll + 1.0f;
        self->scroll = f3;
        if (f3 >= 128.0f)
            self->scroll = 0.0f;
        self->seed = fptosi(Float(60000) * Float(rand()) / 2.1474836e+09f);
    }

    // CFireOmni::SetTexture(CTexture *, CTexture *): a leaf (no calls).
    DC_FUNCTION(0x161aa0, "SetTexture__9CFireOmniFP8CTextureP8CTexture", void, CFireOmni_SetTexture, (Pointer<CFireOmni> self, int a1, int a2))
    {
        self->texture0 = a1;
        self->texture1 = a2;
        self->texSet = 1;
    }

    // CFireOmni::RasterStep(): it calls rand.
    DC_FUNCTION(0x162280, "RasterStep__9CFireOmniFv", void, CFireOmni_RasterStep, (Pointer<CFireOmni> self))
    {
        Float f2 = 2.0f * Float(rand()) / 2.1474836e+09f;
        Float f3 = self->rasterPhase + f2;
        self->rasterPhase = f3;
        if (f3 < 8.0f)
            return;
        self->rasterPhase = 0.0f;
    }

    // CWater::CWater(): it calls CVisualVu1::CVisualVu1, CFrameVu1::CFrameVu1.
    DC_FUNCTION(0x1615c0, "__ct__6CWaterFv", void, CWater_construct, (Pointer<CWater> self))
    {
        CVisualVu1_construct(AddressOf(self, gap06C[4]));
        self->visualVtable = CVisualPolyVu1Vtable.as<CVisualVu1Vtbl>();
        CFrameVu1_construct(self.address + 176);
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
        self->texture1 = 0;
        self->texture0 = 0;
        self->texSet = 0;
    }

    // blendTextuer(sceVif1Packet *, int, int, int, CTexture *, const CRect<i> &, const CRect<i> &, CTexture *, const
    // CRect<i> &, const CRect<i> &): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x162580, "blendTextuer__FP13sceVif1PacketiiiP8CTextureRC8CRect<i>RC8CRect<i>P8CTextureRC8CRect<i>RC8CRect<i>", void, blendTextuer, (int a0, int a1, int a2, int a3, Pointer<CTexture> a4, Pointer<IntRect> a5, Pointer<IntRect> a6, int a7, int a8, int a9))
    {
        Frame<0xd0> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0xb0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xb8);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xc0);
        *Pointer<uint32_t>(frame + 0xcc) = 0x3f800000;
        MGGetFBuffTex(frame + 0xa8);
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 63, 0);
        sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(frame + 0xa8));
        sceVif1PkAddGsAD(a0, 76, (uint64_t(a3) << 24) | (uint64_t(a1 >> 5) | (uint64_t(a2) << 16)));
        *Pointer<uint64_t>(gsTestFields.address) = *mgPixelTest;
        gsTestFields->alphaTest &= -2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(gsTestFields.address));
        *Pointer<uint64_t>(gsZbufFields.address) = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(gsZbufFields.address));
        sceVif1PkAddGsAD(a0, 0, 262);
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xcc)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, a4->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(a6->x << 4) | (uint64_t(a6->y << 4) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t((a5->x << 4) + 27648) | (uint64_t((a5->y << 4) + 30976) << 16));
        int x4 = a6->x;
        sceVif1PkAddGsAD(a0, 3, uint64_t((x4 + a6->w) << 4) | (uint64_t((x4 + a6->h) << 4) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(((a5->x + a5->w) << 4) + 27648) | (uint64_t(((a5->y + a5->h) << 4) + 30976) << 16));
        sceVif1PkAddGsAD(a0, 0, 342);
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xcc)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, a4->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(a6->x << 4) | (uint64_t(a6->y << 4) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t((a5->x << 4) + 27648) | (uint64_t((a5->y << 4) + 30976) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t((a6->x + a6->w) << 4) | (uint64_t((a6->y + a6->h) << 4) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(((a5->x + a5->w) << 4) + 27648) | (uint64_t(((a5->y + a5->h) << 4) + 30976) << 16));
        sceVif1PkAddGsAD(a0, 63, 0);
        *Pointer<uint64_t>(gsZbufFields.address) = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(gsZbufFields.address));
        *Pointer<uint64_t>(gsAlphaFields.address) = *mgAlpha;
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 1;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend &= -193;
        sceVif1PkAddGsAD(a0, 66, *Pointer<uint64_t>(gsAlphaFields.address));
        sceVif1PkAddGsAD(a0, 0, 342);
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xcc)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(a7 + 40));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(*Pointer<uint32_t>(a9) << 4)) | (uint64_t(int(*Pointer<uint32_t>(a9 + 4) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((*Pointer<uint32_t>(a8) << 4) + 27648)) | (uint64_t(int((*Pointer<uint32_t>(a8 + 4) << 4) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((*Pointer<uint32_t>(a9) + *Pointer<uint32_t>(a9 + 8)) << 4)) | (uint64_t(int((*Pointer<uint32_t>(a9 + 4) + *Pointer<uint32_t>(a9 + 12)) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((*Pointer<uint32_t>(a8) + *Pointer<uint32_t>(a8 + 8)) << 4) + 27648)) | (uint64_t(int(((*Pointer<uint32_t>(a8 + 4) + *Pointer<uint32_t>(a8 + 12)) << 4) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0xaa)) << 54) >> 58) << 24) | (uint64_t((*Pointer<uint16_t>(frame + 0xa8) & 16383) >> 5) | (((*Pointer<uint64_t>(frame + 0xa8) << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(a0, 71, *mgPixelTest);
        sceVif1PkAddGsAD(a0, 78, *mgZBuffer);
        sceVif1PkAddGsAD(a0, 66, *mgAlpha);
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x162580);
}
