// CFireOmni: the fire effect's set-up (FireCreate: its flames' textures and blend tables, made once from the texture
// manager's) and its raster draw (DrawRaster: the flame sprites, set3DSprite and MGRotTransPers3DSprite, with the GS
// alpha and Z registers set in the draw packet: GS packets the original writes in RAM).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

    // void CFireOmni::FireCreate(): the fire's textures and their blend made.
    DC_FUNCTION(0x1617c0, "FireCreate__9CFireOmniFv", void, CFireOmni_FireCreate, (Pointer<CFireOmni> self))
    {
        Frame<0xe0> frame;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29a0c0, -1));
        if (!texture2)
            return;
        if (int16_t(texture2->kind) != 1)
        {
            Pointer<CTexture> texture22(CTextureManager_GetTexture2(0x1c75870, 0x29a0c8, -1));
            *Pointer<uint64_t>(frame + 0xd8) = texture22->tex0;
            int fptosi2 = fptosi(asFloat(self->flameFrame));
            Pointer<IntRect>(frame + 0xc0)->x = 0;
            Member(IntRect, y, frame + 0xc4) = fptosi2 << 6;
            Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x40)).bits;
            Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x40)).bits;
            Pointer<IntRect>(frame + 0xb0)->x = 0;
            Member(IntRect, y, frame + 0xb4) = 0;
            Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x80)).bits;
            Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x80)).bits;
            int fptosi3 = fptosi(asFloat(self->scroll));
            Pointer<IntRect>(frame + 0xa0)->x = 0;
            Member(IntRect, y, frame + 0xa4) = fptosi3;
            Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x80)).bits;
            Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x40)).bits;
            Pointer<IntRect>(frame + 0x90)->x = 0;
            Member(IntRect, y, frame + 0x94) = 0;
            Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x80)).bits;
            Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x80)).bits;
            int texture23 = CTextureManager_GetTexture2(0x1c75870, 0x29a0d0, -1);
            int texture24 = CTextureManager_GetTexture2(0x1c75870, 0x29a0c0, -1);
            blendTextuer(0, *Pointer<uint16_t>(frame + 0xd8) & 16383, (*Pointer<uint64_t>(frame + 0xd8) << 44) >> 58, (uint64_t(*Pointer<uint16_t>(frame + 0xda)) << 54) >> 58, texture23, frame + 0x90, frame + 0xa0, texture24, frame + 0xb0, frame + 0xc0);
            return;
        }
        int fptosi4 = fptosi(asFloat(self->flameFrame));
        int i = fptosi4 & 3;
        if (fptosi4 < 0 && i)
            i -= 4;
        Pointer<CTexture> texture25(CTextureManager_GetTexture2(0x1c75870, 0x29a0c8, -1));
        *Pointer<uint64_t>(frame + 0xd0) = texture25->tex0;
        Pointer<IntRect>(frame + 0x80)->x = i << 6;
        Member(IntRect, y, frame + 0x84) = (fptosi4 >> 2) << 6;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x40)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x40)).bits;
        Pointer<IntRect>(frame + 0x70)->x = 0;
        Member(IntRect, y, frame + 0x74) = 0;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x80)).bits;
        int fptosi5 = fptosi(asFloat(self->scroll));
        Pointer<IntRect>(frame + 0x60)->x = 0;
        Member(IntRect, y, frame + 0x64) = fptosi5;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x40)).bits;
        Pointer<IntRect>(frame + 0x50)->x = 0;
        Member(IntRect, y, frame + 0x54) = 0;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x80)).bits;
        int texture26 = CTextureManager_GetTexture2(0x1c75870, 0x29a0d0, -1);
        int texture27 = CTextureManager_GetTexture2(0x1c75870, 0x29a0c0, -1);
        blendTextuer(0, *Pointer<uint16_t>(frame + 0xd0) & 16383, (*Pointer<uint64_t>(frame + 0xd0) << 44) >> 58, (uint64_t(*Pointer<uint16_t>(frame + 0xd2)) << 54) >> 58, texture26, frame + 0x50, frame + 0x60, texture27, frame + 0x70, frame + 0x80);
    }

    // void CFireOmni::DrawRaster(): the fire's flames drawn as sprites.
    DC_FUNCTION(0x162310, "DrawRaster__9CFireOmniFv", void, CFireOmni_DrawRaster, (Pointer<CFireOmni> self))
    {
        Frame<0xf0> frame;
        Pointer<FVector>(frame + 0x60)->x = self->posX;
        Member(FVector, y, frame + 0x64) = (3.0f + asFloat(self->posY)).bits;
        Member(FVector, z, frame + 0x68) = self->posZ;
        Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
        if (MGRotTransPers3DSprite(frame + 0x70, frame + 0x80, frame + 0x60, 15.0f, 16.0f, 0) != 1)
            return;
        int x = Pointer<IntVector>(frame + 0x70)->x;
        int n = (x - 27648) >> 4;
        int y = Member(IntVector, y, frame + 0x74);
        int n2 = (y - 30976) >> 3;
        int n3 = (int(*Pointer<uint32_t>(frame + 0x80) - x)) >> 4;
        int i = (int(*Pointer<uint32_t>(frame + 0x84) - y)) >> 4 >> 1;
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
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29a0c8, -1));
        *Pointer<uint64_t>(frame + 0xe8) = texture2->tex0;
        Pointer<IntRect>(frame + 0xb0)->x = 0;
        Member(IntRect, y, frame + 0xb4) = 0;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x40)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x40)).bits;
        Pointer<IntRect>(frame + 0xa0)->x = 0;
        Member(IntRect, y, frame + 0xa4) = 0;
        Member(IntRect, w, frame + 0xa8) = n3;
        Member(IntRect, h, frame + 0xac) = i;
        Pointer<IntRect>(frame + 0x90)->x = n;
        Member(IntRect, y, frame + 0x94) = n2 >> 1;
        Member(IntRect, w, frame + 0x98) = n3;
        Member(IntRect, h, frame + 0x9c) = i;
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x29a0e8, -1);
        blendTextuerTest(0, *Pointer<uint16_t>(frame + 0xe8) & 16383, (*Pointer<uint64_t>(frame + 0xe8) << 44) >> 58, (uint64_t(*Pointer<uint16_t>(frame + 0xea)) << 54) >> 58, frame + 0x90, texture22, frame + 0xa0, frame + 0xb0, Float(int(Member(IntVector, z, frame + 0x78)) >> 4), asFloat(self->rasterPhase));
        Pointer<IntRect>(frame + 0xd0)->x = Float(Float::raw(0x1)).bits;
        Member(IntRect, y, frame + 0xd4) = Float(Float::raw(0x1)).bits;
        Member(IntRect, w, frame + 0xd8) = n3 - 2;
        Member(IntRect, h, frame + 0xdc) = i - 2;
        Pointer<IntRect>(frame + 0xc0)->x = n;
        Member(IntRect, y, frame + 0xc4) = n2;
        Member(IntRect, w, frame + 0xc8) = n3;
        Member(IntRect, h, frame + 0xcc) = i << 1;
        set2DSprite(0, CTextureManager_GetTexture2(0x1c75870, 0x29a0c8, -1), frame + 0xc0, frame + 0xd0);
    }

    // void CFireOmni::DrawFire(int, int, CCamera *, float *, float, int, float): the fire drawn: its flames as 3D
    // sprites with fog, their blend (blendTextuer) and the GS registers set in the packet.
    DC_FUNCTION(0x161ac0, "DrawFire__9CFireOmniFiiP7CCameraPffif", void, CFireOmni_DrawFire, (Pointer<CFireOmni> self, int a1, int a2, int a3, int a4, Float a5, int a6, Float a7))
    {
        Frame<0x170> frame;
        if (!self->texSet)
        {
            if (!self->texture0)
                self->texture0 = CTextureManager_GetTexture2(0x1c75870, 0x29a0d8, -1);
            if (!self->texture1)
                self->texture1 = CTextureManager_GetTexture2(0x1c75870, 0x29a0c8, -1);
        }
        CCamera_GetPos(a3, frame + 0x90);
        CCamera_GetRef(a3, frame + 0xa0);
        int n = frame + 0x90;
        sceVu0SubVector(n, n, frame + 0xa0);
        int n2 = frame + 0x90;
        sceVu0Normalize(n2, n2);
        int n3 = frame + 0x90;
        sceVu0ScaleVector(n3, n3, a7);
        Member(FireOmniDrawFireFrame, fog, frame + 0x16c) = *Pointer<uint32_t>(0x2a1ef8);
        if (a6 & 1)
        {
            Pointer<FVector>(frame + 0xd0)->x = self->posX;
            Member(FVector, y, frame + 0xd4) = (asFloat(*Pointer<uint32_t>(0x2a19dc)) + asFloat(self->posY)).bits;
            Member(FVector, z, frame + 0xd8) = self->posZ;
            Member(FVector, w, frame + 0xdc) = Float(1.0f).bits;
            if (MGRotTransPers3DSprite(frame + 0xe0, frame + 0xf0, frame + 0xd0, 18.0f * a5, 9.0f * a5, 1) == 1)
            {
                Pointer<IntRect>(frame + 0x120)->x = 0;
                Member(IntRect, y, frame + 0x124) = 0;
                Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x40)).bits;
                Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x40)).bits;
                set3DSpriteFog(0, self->texture0, frame + 0x120, frame + 0xe0, frame + 0xf0, frame + 0x16c);
                Pointer<IntRect>(frame + 0x130)->x = Float(Float::raw(0x2)).bits;
                Member(IntRect, y, frame + 0x134) = Float(Float::raw(0x2)).bits;
                Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x7c)).bits;
                Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x7c)).bits;
                set3DSpriteFog(0, self->texture1, frame + 0x130, frame + 0xe0, frame + 0xf0, frame + 0x16c);
            }
        }
        if (a6 & 2)
        {
            self->drawCount++;
            srand(int16_t(self->seed));
            if (int(self->drawCount) >= 5)
            {
                int rand2 = rand();
                Float f = 1.0f + asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(rand2) / 2.1474836e+09f;
                self->flickerW = f.bits;
                self->flickerH = f.bits;
                self->drawCount = 0;
            }
            Pointer<FVector>(frame + 0xd0)->x = self->posX;
            int n4 = frame + 0xd4;
            Member(FVector, y, uint32_t(n4)) = (asFloat(*Pointer<uint32_t>(0x2a19dc)) + asFloat(self->posY)).bits;
            int n5 = frame + 0xd8;
            Member(FVector, z, uint32_t(n5)) = self->posZ;
            Member(FVector, w, frame + 0xdc) = Float(1.0f).bits;
            if (MGRotTransPers3DSprite(frame + 0xe0, frame + 0xf0, frame + 0xd0, 45.0f * asFloat(self->flickerW) * a5, 45.0f * asFloat(self->flickerH) * a5 / 2.0f, 1) == 1)
            {
                Member(FireOmniDrawFireFrame, cornerB.x, frame + 0x100) = Member(FireOmniDrawFireFrame, spriteMax.x, frame + 0xf0);
                Member(FireOmniDrawFireFrame, cornerB.y, frame + 0x104) = Member(FireOmniDrawFireFrame, spriteMin.y, frame + 0xe4);
                int n6 = frame + 0xe8;
                int n7 = frame + 0x108;
                Member(FireOmniDrawFireFrame, cornerB.z, uint32_t(n7)) = Member(FireOmniDrawFireFrame, spriteMin.z, uint32_t(n6));
                Member(IntVector4, w, frame + 0x10c) = Member(IntVector4, w, frame + 0xec);
                Member(FireOmniDrawFireFrame, cornerC.x, frame + 0x110) = Member(FireOmniDrawFireFrame, spriteMin.x, frame + 0xe0);
                Member(FireOmniDrawFireFrame, cornerC.y, frame + 0x114) = Member(FireOmniDrawFireFrame, spriteMax.y, frame + 0xf4);
                int n8 = frame + 0xf8;
                int n9 = frame + 0x118;
                Member(FireOmniDrawFireFrame, cornerC.z, uint32_t(n9)) = Member(FireOmniDrawFireFrame, spriteMax.z, uint32_t(n8));
                Member(IntVector4, w, frame + 0x11c) = Member(IntVector4, w, frame + 0xfc);
                Pointer<FVector>(frame + 0xd0)->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + asFloat(Pointer<FVector>(frame + 0x90)->x)).bits;
                Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) + asFloat(Member(FVector, y, frame + 0x94))).bits;
                Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n5))) + asFloat(Member(FVector, z, frame + 0x98))).bits;
                Float f2 = 45.0f * a5;
                if (MGRotTransPers3DSprite(frame + 0xb0, frame + 0xc0, frame + 0xd0, f2 + asFloat(self->flickerW), (f2 + asFloat(self->flickerH)) / 2.0f, 0) == 1)
                {
                    int z = Member(FireOmniDrawFireFrame, innerMin.z, frame + 0xb8);
                    Member(FireOmniDrawFireFrame, spriteMax.z, uint32_t(n8)) = z;
                    Member(FireOmniDrawFireFrame, cornerC.z, uint32_t(n9)) = z;
                    Member(FireOmniDrawFireFrame, spriteMin.z, uint32_t(n6)) = z;
                    Member(FireOmniDrawFireFrame, cornerB.z, uint32_t(n7)) = z;
                }
                Pointer<IntRect>(frame + 0x140)->x = 0;
                Member(IntRect, y, frame + 0x144) = 0;
                Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x40)).bits;
                Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x40)).bits;
                set3DSpriteFog2(0, self->texture0, frame + 0x140, frame + 0xe0, frame + 0x100, frame + 0x110, frame + 0xf0, 128);
            }
        }
    }

    // CFireOmni::FireStep(): it calls rand, fptosi.
    DC_FUNCTION(0x1616f0, "FireStep__9CFireOmniFv", void, CFireOmni_FireStep, (Pointer<CFireOmni> self))
    {
        Float f = asFloat(self->flameFrame) - asFloat(*Pointer<uint32_t>(0x2a19c4));
        self->flameFrame = f.bits;
        if (f <= 0.0f)
            self->flameFrame = *Pointer<uint32_t>(0x2a19d8);
        Float f2 = asFloat(self->scroll) + 1.0f;
        self->scroll = f2.bits;
        if (f2 >= 128.0f)
            self->scroll = 0;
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
        Float f = 2.0f * Float(rand()) / 2.1474836e+09f;
        Float f2 = asFloat(self->rasterPhase) + f;
        self->rasterPhase = f2.bits;
        if (f2 < 8.0f)
            return;
        self->rasterPhase = 0;
    }

    // CWater::CWater(): it calls CVisualVu1::CVisualVu1, CFrameVu1::CFrameVu1.
    DC_FUNCTION(0x1615c0, "__ct__6CWaterFv", void, CWater_construct, (Pointer<CWater> self))
    {
        CVisualVu1_construct(self.address + 112);
        self->visualVtable = 0x2a1660;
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
        self->ripple = *Pointer<uint32_t>(0x2a1870);
        self->damping = *Pointer<uint32_t>(0x2a18e8);
        self->heightScale = 0;
        self->slopeScale = 0;
    }

    // CFireOmni::CFireOmni(): it calls rand, fptosi.
    DC_FUNCTION(0x161650, "__ct__9CFireOmniFv", void, CFireOmni_construct, (Pointer<CFireOmni> self))
    {
        self->rasterPhase = 0;
        self->scroll = 0;
        self->flameFrame = Float(15.0f).bits;
        self->flickerW = 0;
        self->flickerH = 0;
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
        *Pointer<uint32_t>(frame + 0xcc) = 0x3f800000;
        MGGetFBuffTex(frame + 0xa8);
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 63, 0);
        sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(frame + 0xa8));
        sceVif1PkAddGsAD(a0, 76, (uint64_t(a3) << 24) | (uint64_t(a1 >> 5) | (uint64_t(a2) << 16)));
        int n = frame + 0xb0;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0xb0)->alphaTest &= -2;
        int n2 = frame + 0xb2;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n));
        int n3 = frame + 0xb8;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a23e0);
        int n4 = frame + 0xbc;
        Member(GsZbufFields, mask, uint32_t(n4)) = (Member(GsZbufFields, mask, uint32_t(n4)) & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(n3));
        sceVif1PkAddGsAD(a0, 0, 262);
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xcc)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, a4->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a6->x << 4)) | (uint64_t(int(a6->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a5->x << 4) + 27648)) | (uint64_t(int((a5->y << 4) + 30976)) << 16));
        int x = a6->x;
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((x + a6->w) << 4)) | (uint64_t(int((x + a6->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((a5->x + a5->w) << 4) + 27648)) | (uint64_t(int(((a5->y + a5->h) << 4) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 0, 342);
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xcc)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, a4->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a6->x << 4)) | (uint64_t(int(a6->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a5->x << 4) + 27648)) | (uint64_t(int((a5->y << 4) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a6->x + a6->w) << 4)) | (uint64_t(int((a6->y + a6->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((a5->x + a5->w) << 4) + 27648)) | (uint64_t(int(((a5->y + a5->h) << 4) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 63, 0);
        int n5 = frame + 0xb8;
        *Pointer<uint64_t>(n5) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, uint32_t(n4)) = (Member(GsZbufFields, mask, uint32_t(n4)) & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(n5));
        int n6 = frame + 0xc0;
        *Pointer<uint64_t>(n6) = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0xc0)->blend = (Pointer<GsAlphaFields>(frame + 0xc0)->blend & -4) | 1;
        Pointer<GsAlphaFields>(frame + 0xc0)->blend = (Pointer<GsAlphaFields>(frame + 0xc0)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0xc0)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0xc0)->blend &= -193;
        sceVif1PkAddGsAD(a0, 66, *Pointer<uint64_t>(n6));
        sceVif1PkAddGsAD(a0, 0, 342);
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xcc)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, *Pointer<uint64_t>(a7 + 40));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(*Pointer<uint32_t>(a9) << 4)) | (uint64_t(int(*Pointer<uint32_t>(a9 + 4) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((*Pointer<uint32_t>(a8) << 4) + 27648)) | (uint64_t(int((*Pointer<uint32_t>(a8 + 4) << 4) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((*Pointer<uint32_t>(a9) + *Pointer<uint32_t>(a9 + 8)) << 4)) | (uint64_t(int((*Pointer<uint32_t>(a9 + 4) + *Pointer<uint32_t>(a9 + 12)) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((*Pointer<uint32_t>(a8) + *Pointer<uint32_t>(a8 + 8)) << 4) + 27648)) | (uint64_t(int(((*Pointer<uint32_t>(a8 + 4) + *Pointer<uint32_t>(a8 + 12)) << 4) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 76, (((uint64_t(*Pointer<uint16_t>(frame + 0xaa)) << 54) >> 58) << 24) | (uint64_t((*Pointer<uint16_t>(frame + 0xa8) & 16383) >> 5) | (((*Pointer<uint64_t>(frame + 0xa8) << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkAddGsAD(a0, 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x162580);
}
