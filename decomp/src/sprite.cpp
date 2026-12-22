// The sprite layer of the game's graphics library: 2D sprites (plain, cut from a texture rectangle, tinted, with four
// corner colours, rotated), 3D sprites with and without fog, flat-coloured quads, the CLUT upload and the alpha-blend
// setting, each written as GS packets into a VIF1 packet. The port draws them natively (its own overrides: these are
// DC_REPLACED where it does); the original's code all the same.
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
    }

    // set2DSprite_Start(sceVif1Packet *, CTexture *): it calls sceVif1PkTerminate.
    DC_FUNCTION(0x14c220, "set2DSprite_Start__FP13sceVif1PacketP8CTexture", void, set2DSprite_Start, (Pointer<Vif1Packet> a0, Pointer<CTexture> a1))
    {
        Frame<0x40> frame;
        if (!a1)
            return;
        sceVif1PkTerminate(a0.address);
        *Pointer<uint32_t>(0x2a25ac) = a0->current;
        *Pointer<uint32_t>(0x2a25b0) = *Pointer<uint32_t>(0x2a25ac);
        int n = *Pointer<uint32_t>(0x2a25b0);
        *Pointer<uint32_t>(0x2a25b4) = n;
        *Pointer<uint32_t>(n) = 0x10000005;
        *Pointer<uint32_t>(n + 4) = 0;
        *Pointer<uint32_t>(n + 8) = 0;
        *Pointer<uint32_t>(n + 12) = 0x50000005;
        *Pointer<uint32_t>(n + 16) = 32772;
        *Pointer<uint32_t>(n + 20) = 0x10000000;
        *Pointer<uint32_t>(n + 24) = 14;
        *Pointer<uint32_t>(n + 28) = 0;
        *Pointer<uint64_t>(n + 32) = 0;
        *Pointer<uint64_t>(n + 40) = 63;
        *Pointer<uint64_t>(n + 48) = (uint64_t(int(*Pointer<uint32_t>(0x2a25a8))) << 5) | 65;
        *Pointer<uint64_t>(n + 56) = 20;
        *Pointer<uint64_t>(n + 64) = a1->tex0;
        *Pointer<uint64_t>(n + 72) = 6;
        *Pointer<uint64_t>(n + 80) = 470;
        *Pointer<uint64_t>(n + 88) = 0;
        int n2 = frame + 0x30;
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x30)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0x30) &= -4081;
        Pointer<GsTestFields>(frame + 0x30)->alphaTest = (Pointer<GsTestFields>(frame + 0x30)->alphaTest & -15) | 2;
        int n3 = frame + 0x32;
        Member(GsTestFields, depthTest, uint32_t(n3)) = (Member(GsTestFields, depthTest, uint32_t(n3)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n3)) = (Member(GsTestFields, depthTest, uint32_t(n3)) & -7) | 2;
        *Pointer<uint64_t>(n + 96) = *Pointer<uint64_t>(n2);
        *Pointer<uint64_t>(n + 104) = 71;
        int n4 = frame + 0x38;
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x3c) = (Member(GsZbufFields, mask, frame + 0x3c) & -2) | 1;
        *Pointer<uint64_t>(n + 112) = *Pointer<uint64_t>(n4);
        *Pointer<uint64_t>(n + 120) = 78;
        *Pointer<uint32_t>(0x2a25b0) = n + 128;
    }
    DC_REPLACED(0x14c220);

    // set2DSprite_Core(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char, unsigned char,
    // unsigned char, unsigned char): a leaf (no calls).
    DC_FUNCTION(0x14c3c0, "set2DSprite_Core__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc", void, set2DSprite_Core, (int a0, int a1, Pointer<IntRect> a2, Pointer<IntRect> a3, int a4, int a5, int a6, int a7))
    {
        if (!a1)
            return;
        int n = *Pointer<uint32_t>(0x2a25b0);
        *Pointer<uint64_t>(n) = (uint64_t(a7 & 255) << 24) | ((uint64_t(a6 & 255) << 16) | (uint64_t(a4 & 255) | (uint64_t(a5 & 255) << 8)));
        *Pointer<uint64_t>(n + 8) = 1;
        *Pointer<uint64_t>(n + 16) = uint64_t(int(a3->x << 4)) | (uint64_t(int(a3->y << 4)) << 16);
        *Pointer<uint64_t>(n + 24) = 3;
        *Pointer<uint64_t>(n + 32) = uint64_t(int((a2->x << 4) + 27648)) | (uint64_t(int((a2->y << 3) + 30976)) << 16);
        *Pointer<uint64_t>(n + 40) = 4;
        *Pointer<uint64_t>(n + 48) = uint64_t(int((a3->x + a3->w) << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16);
        *Pointer<uint64_t>(n + 56) = 3;
        *Pointer<uint64_t>(n + 64) = uint64_t(int(((a2->x + a2->w) << 4) + 27647)) | (uint64_t(int(((a2->y + a2->h) << 3) + 30976)) << 16);
        *Pointer<uint64_t>(n + 72) = 4;
        *Pointer<uint32_t>(0x2a25b0) = n + 80;
    }
    DC_REPLACED(0x14c3c0);

    // set2DSprite_End(sceVif1Packet *, CTexture *): it calls sceVif1PkReserve.
    DC_FUNCTION(0x14c4f0, "set2DSprite_End__FP13sceVif1PacketP8CTexture", void, set2DSprite_End, (int a0, int a1))
    {
        int n = *Pointer<uint32_t>(0x2a25b0);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        *Pointer<uint64_t>(n + 8) = 71;
        *Pointer<uint64_t>(n + 16) = *Pointer<uint64_t>(0x2a23e0);
        *Pointer<uint64_t>(n + 24) = 78;
        *Pointer<uint32_t>(0x2a25b0) = n + 32;
        int n2 = *Pointer<uint32_t>(0x2a25b4);
        int n3 = (int(*Pointer<uint32_t>(0x2a25b0) - *Pointer<uint32_t>(0x2a25ac)) >> 4) - 1;
        *Pointer<uint32_t>(n2) = n3 | 0x10000000;
        *Pointer<uint32_t>(n2 + 12) = n3 | 0x50000000;
        *Pointer<uint32_t>(n2 + 16) = (n3 - 1) | 32768;
        sceVif1PkReserve(a0, (int(*Pointer<uint32_t>(0x2a25b0) - *Pointer<uint32_t>(0x2a25ac)) >> 4) << 2);
    }
    DC_REPLACED(0x14c4f0);

    // SetClut(...): it calls sceVif1PkRefLoadImage.
    DC_FUNCTION(0x14c5a0, "SetClut__FP13sceVif1PacketP8CTextureP1", void, SetClut, (int a0, Pointer<CTexture> a1, int a2))
    {
        Frame<0x30> frame;
        *Pointer<uint64_t>(frame + 0x28) = a1->tex0;
        Pointer<StackArgs>(frame + 0)->arg9 = 16;
        Member(StackArgs, arg10, frame + 0x8) = 16;
        sceVif1PkRefLoadImage(a0, int((*Pointer<uint64_t>(frame + 0x28) << 13) >> 50) & 65535, 0, 1, a2, 64, 0, 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8));
    }
    DC_REPLACED(0x14c5a0);

    // Myset2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char, unsigned char,
    // unsigned char, unsigned char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x14cd80, "Myset2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc", void, Myset2DSprite, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, Pointer<IntRect> a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xa0> frame;
        *Pointer<uint32_t>(frame + 0x9c) = 0x3f800000;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 0, 470);
        int n = frame + 0x90;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23e0);
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(n));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x9c)) << 32) | ((uint64_t(a7 & 255) << 24) | ((uint64_t(a6 & 255) << 16) | (uint64_t(a4 & 255) | (uint64_t(a5 & 255) << 8)))));
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int(a3->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a2->x << 4) + 27648)) | (uint64_t(int((a2->y << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a3->x + a3->w) << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((a2->x + a2->w) << 4) + 27647)) | (uint64_t(int(((a2->y + a2->h) << 3) + 30976)) << 16));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x14cd80);

    // setAlphaFlag(sceVif1Packet *, sceGsAlpha *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15bc20, "setAlphaFlag__FP13sceVif1PacketP10sceGsAlpha", int, setAlphaFlag, (int a0, Pointer<GsAlphaReg> a1))
    {
        Frame<0x40> frame;
        *Pointer<Quad>(frame + 0x30) = Quad{};
        *Pointer<uint8_t>(frame + 0x31) = (*Pointer<uint8_t>(frame + 0x31) & -129) | 128;
        *Pointer<uint8_t>(frame + 0x37) = (*Pointer<uint8_t>(frame + 0x37) & -241) | 16;
        *Pointer<uint8_t>(frame + 0x38) = (*Pointer<uint8_t>(frame + 0x38) & -16) | 14;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(frame + 0x30));
        sceVif1PkAddGsAD(a0, 66, a1->value);
        sceVif1PkCloseGifTag(a0);
        return sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15bc20);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int, int): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15bd00, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>ii", void, set2DSprite2, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, int a3, int a4))
    {
        Frame<0x80> frame;
        if (!a1)
            return;
        *Pointer<uint32_t>(frame + 0x7c) = 0x3f800000;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, (uint64_t(int(*Pointer<uint32_t>(0x2a1ee8))) << 5) | 65);
        sceVif1PkAddGsAD(a0, 0, 342);
        int n = frame + 0x68;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x68)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0x68) &= -4081;
        Pointer<GsTestFields>(frame + 0x68)->alphaTest = (Pointer<GsTestFields>(frame + 0x68)->alphaTest & -15) | 2;
        int n2 = frame + 0x6a;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n));
        int n3 = frame + 0x70;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x74) = (Member(GsZbufFields, mask, frame + 0x74) & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(n3));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x7c)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(a3 << 4) | (uint64_t(a4 << 4) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a2->x << 4) + 27648)) | (uint64_t(int((a2->y << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a3 + a2->w) << 4)) | (uint64_t(int((a4 + a2->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((a2->x + a2->w) << 4) + 27647)) | (uint64_t(int(((a2->y + a2->h) << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15bd00);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15c000, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>", void, set2DSprite, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, Pointer<IntRect> a3))
    {
        Frame<0x70> frame;
        if (!a1)
            return;
        *Pointer<uint32_t>(frame + 0x6c) = 0x3f800000;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, (uint64_t(int(*Pointer<uint32_t>(0x2a1ee8))) << 5) | 65);
        sceVif1PkAddGsAD(a0, 0, 470);
        int n = frame + 0x58;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x58)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0x58) &= -4081;
        Pointer<GsTestFields>(frame + 0x58)->alphaTest = (Pointer<GsTestFields>(frame + 0x58)->alphaTest & -15) | 2;
        int n2 = frame + 0x5a;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n));
        int n3 = frame + 0x60;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x64) = (Member(GsZbufFields, mask, frame + 0x64) & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(n3));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x6c)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int(a3->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a2->x << 4) + 27648)) | (uint64_t(int((a2->y << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a3->x + a3->w) << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((a2->x + a2->w) << 4) + 27647)) | (uint64_t(int(((a2->y + a2->h) << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15c000);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15c310, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>Uc", void, set2DSprite3, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, Pointer<IntRect> a3, int a4))
    {
        Frame<0x80> frame;
        if (!a1)
            return;
        *Pointer<uint32_t>(frame + 0x7c) = 0x3f800000;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, (uint64_t(int(*Pointer<uint32_t>(0x2a1ee8))) << 5) | 65);
        sceVif1PkAddGsAD(a0, 0, 470);
        int n = frame + 0x68;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x68)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0x68) &= -4081;
        Pointer<GsTestFields>(frame + 0x68)->alphaTest = (Pointer<GsTestFields>(frame + 0x68)->alphaTest & -15) | 2;
        int n2 = frame + 0x6a;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n));
        int n3 = frame + 0x70;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x74) = (Member(GsZbufFields, mask, frame + 0x74) & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(n3));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(a4 & 255) << 24) | 0x808080 | (uint64_t(*Pointer<uint32_t>(frame + 0x7c)) << 32));
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int(a3->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a2->x << 4) + 27648)) | (uint64_t(int((a2->y << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a3->x + a3->w) << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((a2->x + a2->w) << 4) + 27647)) | (uint64_t(int(((a2->y + a2->h) << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15c310);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char, unsigned char,
    // unsigned char, unsigned char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15c630, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc", void, set2DSprite6, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, Pointer<IntRect> a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xb0> frame;
        if (!a1)
            return;
        *Pointer<uint32_t>(frame + 0xac) = 0x3f800000;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, (uint64_t(int(*Pointer<uint32_t>(0x2a1ee8))) << 5) | 65);
        sceVif1PkAddGsAD(a0, 0, 470);
        int n = frame + 0x98;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x98)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0x98) &= -4081;
        Pointer<GsTestFields>(frame + 0x98)->alphaTest = (Pointer<GsTestFields>(frame + 0x98)->alphaTest & -15) | 2;
        int n2 = frame + 0x9a;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n));
        int n3 = frame + 0xa0;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0xa4) = (Member(GsZbufFields, mask, frame + 0xa4) & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(n3));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xac)) << 32) | ((uint64_t(a7 & 255) << 24) | ((uint64_t(a6 & 255) << 16) | (uint64_t(a4 & 255) | (uint64_t(a5 & 255) << 8)))));
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int(a3->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a2->x << 4) + 27648)) | (uint64_t(int((a2->y << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a3->x + a3->w) << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((a2->x + a2->w) << 4) + 27647)) | (uint64_t(int(((a2->y + a2->h) << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15c630);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, spRGBA *, spRGBA *, spRGBA *, spRGBA
    // *, int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15c980,
               "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>"
               "P6spRGBAP6spRGBAP6spRGBAP6spRGBAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x15c9e4: goto L15c9e4;
        case 0x15c9f4: goto L15c9f4;
        case 0x15ca0c: goto L15ca0c;
        case 0x15ca28: goto L15ca28;
        case 0x15ca3c: goto L15ca3c;
        case 0x15cad4: goto L15cad4;
        case 0x15cb0c: goto L15cb0c;
        case 0x15cb20: goto L15cb20;
        case 0x15cb74: goto L15cb74;
        case 0x15cb9c: goto L15cb9c;
        case 0x15cbdc: goto L15cbdc;
        case 0x15cc24: goto L15cc24;
        case 0x15cc54: goto L15cc54;
        case 0x15cc9c: goto L15cc9c;
        case 0x15cce4: goto L15cce4;
        case 0x15cd14: goto L15cd14;
        case 0x15cd5c: goto L15cd5c;
        case 0x15cda4: goto L15cda4;
        case 0x15cddc: goto L15cddc;
        case 0x15ce2c: goto L15ce2c;
        case 0x15ce7c: goto L15ce7c;
        case 0x15ceac: goto L15ceac;
        case 0x15cef4: goto L15cef4;
        case 0x15cf3c: goto L15cf3c;
        case 0x15cf64: goto L15cf64;
        case 0x15cfa4: goto L15cfa4;
        case 0x15cfec: goto L15cfec;
        case 0x15d024: goto L15d024;
        case 0x15d074: goto L15d074;
        case 0x15d0bc: goto L15d0bc;
        case 0x15d0ec: goto L15d0ec;
        case 0x15d134: goto L15d134;
        case 0x15d14c: goto L15d14c;
        case 0x15d164: goto L15d164;
        case 0x15d170: goto L15d170;
        case 0x15d17c: goto L15d17c;
        default: break;
        }
        call.open(0xb0, saves);
        r[21] = r[4];
        r[23] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[22] = r[11];
        if (r[23].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0xac) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15c9e4)) // sceVif1PkCnt
                return;
        L15c9e4:
            r[4] = r[21];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15c9f4)) // sceVif1PkOpenDirectCode
                return;
        L15c9f4:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[21];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15ca0c)) // sceVif1PkOpenGifTag
                return;
        L15ca0c:
            r[2].ud[0] = sx(gpWord(call, -0x7908)) << 5;
            r[6].ud[0] = r[2].ud[0] | 0x41;
            r[4] = r[21];
            r[5].ud[0] = 0x14;
            if (call.callGuest(8, 0x121028, 0x15ca28)) // sceVif1PkAddGsAD
                return;
        L15ca28:
            r[4] = r[21];
            r[5] = {};
            r[6].ud[0] = 0x15c;
            if (call.callGuest(8, 0x121028, 0x15ca3c)) // sceVif1PkAddGsAD
                return;
        L15ca3c:
            r[3].ud[0] = sx(call.sp() + 0x98);
            dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x7418));
            r[4].ud[0] = DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0x98);
            r[5].ud[0] = 0 & 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[4].ud[0] = (r[4].ud[0] & r[2].ud[0]) | r[5].ud[0];
            DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0x98) = static_cast<uint8_t>(r[4].uw[0]);
            r[6].ud[0] = half(call, call.sp() + 0x98);
            r[4].ud[0] = 0 & 0xff;
            r[5].ud[0] = sx(r[4].uw[0] << 4);
            r[4].ud[0] = (r[6].ud[0] & sx(0xfffff00f)) | r[5].ud[0];
            half(call, call.sp() + 0x98) = static_cast<uint16_t>(r[4].uw[0]);
            r[5].ud[0] = DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0x98);
            r[6].ud[0] = 0 + 0x2;
            r[4].ud[0] = (r[5].ud[0] & sx(0xfffffff1)) | r[6].ud[0];
            DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0x98) = static_cast<uint8_t>(r[4].uw[0]);
            r[7].ud[0] = sx(call.sp() + 0x9a);
            r[5].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[7].uw[0]);
            r[4].ud[0] = 0 + 0x1;
            r[2].ud[0] = (r[5].ud[0] & r[2].ud[0]) | r[4].ud[0];
            DC_MEMBER(GsTestFields, depthTest, call.ram, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[7].uw[0]);
            r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff9)) | r[6].ud[0];
            DC_MEMBER(GsTestFields, depthTest, call.ram, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[4] = r[21];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[3].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15cad4)) // sceVif1PkAddGsAD
                return;
        L15cad4:
            r[6].ud[0] = sx(call.sp() + 0xa0);
            dword(call, r[6].uw[0]) = dword(call, call.gpRelative(-0x7410));
            r[4].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0xa4);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
            DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0xa4) = static_cast<uint8_t>(r[2].uw[0]);
            r[4] = r[21];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[6].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15cb0c)) // sceVif1PkAddGsAD
                return;
        L15cb0c:
            r[4] = r[21];
            r[5].ud[0] = 6;
            r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[23].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15cb20)) // sceVif1PkAddGsAD
                return;
        L15cb20:
            r[2].ud[0] = sx(DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0xb0));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x1);
                r[3].ud[0] = r[2].ud[0] << 8;
                r[2].ud[0] = byte(call, r[18].uw[0]);
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x2);
                r[3].ud[0] = (r[2].ud[0] << 16) | r[3].ud[0];
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x3);
                r[3].ud[0] = (r[2].ud[0] << 24) | r[3].ud[0];
                r[2].ud[0] = word(call, call.sp() + 0xac);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cb74)) // sceVif1PkAddGsAD
                    return;
            L15cb74:
                r[3].ud[0] = sx(DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) << 4) << 16;
                r[2].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) << 4);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cb9c)) // sceVif1PkAddGsAD
                    return;
            L15cb9c:
                r[3].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, y, call.ram, r[20].uw[0]) << 3) + 0x7900) << 32) >> 32) << 16;
                r[2].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, x, call.ram, r[20].uw[0]) << 4) + 0x6c00) << 32) >> 32);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x15cbdc)) // sceVif1PkAddGsAD
                    return;
            L15cbdc:
                r[2].ud[0] = byte(call, r[17].uw[0] + 0x1);
                r[3].ud[0] = r[2].ud[0] << 8;
                r[2].ud[0] = byte(call, r[17].uw[0]);
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[17].uw[0] + 0x2);
                r[3].ud[0] = (r[2].ud[0] << 16) | r[3].ud[0];
                r[2].ud[0] = byte(call, r[17].uw[0] + 0x3);
                r[3].ud[0] = (r[2].ud[0] << 24) | r[3].ud[0];
                r[2].ud[0] = word(call, call.sp() + 0xac);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cc24)) // sceVif1PkAddGsAD
                    return;
            L15cc24:
                r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]));
                r[2].ud[0] = sx((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[19].uw[0])) << 4);
                r[6].ud[0] = (sx(DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) << 4) << 16) | r[2].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cc54)) // sceVif1PkAddGsAD
                    return;
            L15cc54:
                r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[20].uw[0]));
                r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[20].uw[0])) << 4) + 0x6bff) << 32) >> 32);
                r[6].ud[0] = (static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, y, call.ram, r[20].uw[0]) << 3) + 0x7900) << 32) >> 32) << 16) | r[2].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x15cc9c)) // sceVif1PkAddGsAD
                    return;
            L15cc9c:
                r[2].ud[0] = byte(call, r[16].uw[0] + 0x1);
                r[3].ud[0] = r[2].ud[0] << 8;
                r[2].ud[0] = byte(call, r[16].uw[0]);
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[16].uw[0] + 0x2);
                r[3].ud[0] = (r[2].ud[0] << 16) | r[3].ud[0];
                r[2].ud[0] = byte(call, r[16].uw[0] + 0x3);
                r[3].ud[0] = (r[2].ud[0] << 24) | r[3].ud[0];
                r[2].ud[0] = word(call, call.sp() + 0xac);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cce4)) // sceVif1PkAddGsAD
                    return;
            L15cce4:
                r[3].ud[0] = sx((DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[19].uw[0])) << 4) << 16;
                r[2].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) << 4);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cd14)) // sceVif1PkAddGsAD
                    return;
            L15cd14:
                r[2].ud[0] = sx(((DC_FIELD(IntRect, y, call.ram, r[20].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[20].uw[0])) << 3) + 0x7900) << 32;
                r[3].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32) << 16;
                r[2].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, x, call.ram, r[20].uw[0]) << 4) + 0x6c00) << 32) >> 32);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x15cd5c)) // sceVif1PkAddGsAD
                    return;
            L15cd5c:
                r[2].ud[0] = byte(call, r[22].uw[0] + 0x1);
                r[3].ud[0] = r[2].ud[0] << 8;
                r[2].ud[0] = byte(call, r[22].uw[0]);
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[22].uw[0] + 0x2);
                r[3].ud[0] = (r[2].ud[0] << 16) | r[3].ud[0];
                r[2].ud[0] = byte(call, r[22].uw[0] + 0x3);
                r[3].ud[0] = (r[2].ud[0] << 24) | r[3].ud[0];
                r[2].ud[0] = word(call, call.sp() + 0xac);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cda4)) // sceVif1PkAddGsAD
                    return;
            L15cda4:
                r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]));
                r[2].ud[0] = sx((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[19].uw[0])) << 4);
                r[6].ud[0] = r[2].ud[0] | (sx((DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[19].uw[0])) << 4) << 16);
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cddc)) // sceVif1PkAddGsAD
                    return;
            L15cddc:
                r[2].ud[0] = sx(((DC_FIELD(IntRect, y, call.ram, r[20].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[20].uw[0])) << 3) + 0x7900) << 32;
                r[4].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32) << 16;
                r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[20].uw[0]));
                r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[20].uw[0])) << 4) + 0x6bff) << 32) >> 32);
                r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x15ce2c)) // sceVif1PkAddGsAD
                    return;
            L15ce2c:
            }
            else
            {
                r[2].ud[0] = byte(call, r[17].uw[0] + 0x1);
                r[3].ud[0] = r[2].ud[0] << 8;
                r[2].ud[0] = byte(call, r[17].uw[0]);
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[17].uw[0] + 0x2);
                r[3].ud[0] = (r[2].ud[0] << 16) | r[3].ud[0];
                r[2].ud[0] = byte(call, r[17].uw[0] + 0x3);
                r[3].ud[0] = (r[2].ud[0] << 24) | r[3].ud[0];
                r[2].ud[0] = word(call, call.sp() + 0xac);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15ce7c)) // sceVif1PkAddGsAD
                    return;
            L15ce7c:
                r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]));
                r[2].ud[0] = sx((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[19].uw[0])) << 4);
                r[6].ud[0] = (sx(DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) << 4) << 16) | r[2].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15ceac)) // sceVif1PkAddGsAD
                    return;
            L15ceac:
                r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[20].uw[0]));
                r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[20].uw[0])) << 4) + 0x6bff) << 32) >> 32);
                r[6].ud[0] = (static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, y, call.ram, r[20].uw[0]) << 3) + 0x7900) << 32) >> 32) << 16) | r[2].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x15cef4)) // sceVif1PkAddGsAD
                    return;
            L15cef4:
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x1);
                r[3].ud[0] = r[2].ud[0] << 8;
                r[2].ud[0] = byte(call, r[18].uw[0]);
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x2);
                r[3].ud[0] = (r[2].ud[0] << 16) | r[3].ud[0];
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x3);
                r[3].ud[0] = (r[2].ud[0] << 24) | r[3].ud[0];
                r[2].ud[0] = word(call, call.sp() + 0xac);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cf3c)) // sceVif1PkAddGsAD
                    return;
            L15cf3c:
                r[3].ud[0] = sx(DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) << 4) << 16;
                r[2].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) << 4);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cf64)) // sceVif1PkAddGsAD
                    return;
            L15cf64:
                r[3].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, y, call.ram, r[20].uw[0]) << 3) + 0x7900) << 32) >> 32) << 16;
                r[2].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, x, call.ram, r[20].uw[0]) << 4) + 0x6c00) << 32) >> 32);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x15cfa4)) // sceVif1PkAddGsAD
                    return;
            L15cfa4:
                r[2].ud[0] = byte(call, r[22].uw[0] + 0x1);
                r[3].ud[0] = r[2].ud[0] << 8;
                r[2].ud[0] = byte(call, r[22].uw[0]);
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[22].uw[0] + 0x2);
                r[3].ud[0] = (r[2].ud[0] << 16) | r[3].ud[0];
                r[2].ud[0] = byte(call, r[22].uw[0] + 0x3);
                r[3].ud[0] = (r[2].ud[0] << 24) | r[3].ud[0];
                r[2].ud[0] = word(call, call.sp() + 0xac);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cfec)) // sceVif1PkAddGsAD
                    return;
            L15cfec:
                r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]));
                r[2].ud[0] = sx((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[19].uw[0])) << 4);
                r[6].ud[0] = r[2].ud[0] | (sx((DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[19].uw[0])) << 4) << 16);
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15d024)) // sceVif1PkAddGsAD
                    return;
            L15d024:
                r[2].ud[0] = sx(((DC_FIELD(IntRect, y, call.ram, r[20].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[20].uw[0])) << 3) + 0x7900) << 32;
                r[4].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32) << 16;
                r[3].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[20].uw[0]));
                r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[3].uw[0] + DC_FIELD(IntRect, w, call.ram, r[20].uw[0])) << 4) + 0x6bff) << 32) >> 32);
                r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x15d074)) // sceVif1PkAddGsAD
                    return;
            L15d074:
                r[2].ud[0] = byte(call, r[16].uw[0] + 0x1);
                r[3].ud[0] = r[2].ud[0] << 8;
                r[2].ud[0] = byte(call, r[16].uw[0]);
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[16].uw[0] + 0x2);
                r[3].ud[0] = (r[2].ud[0] << 16) | r[3].ud[0];
                r[2].ud[0] = byte(call, r[16].uw[0] + 0x3);
                r[3].ud[0] = (r[2].ud[0] << 24) | r[3].ud[0];
                r[2].ud[0] = word(call, call.sp() + 0xac);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15d0bc)) // sceVif1PkAddGsAD
                    return;
            L15d0bc:
                r[3].ud[0] = sx((DC_FIELD(IntRect, y, call.ram, r[19].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[19].uw[0])) << 4) << 16;
                r[2].ud[0] = sx(DC_FIELD(IntRect, x, call.ram, r[19].uw[0]) << 4);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15d0ec)) // sceVif1PkAddGsAD
                    return;
            L15d0ec:
                r[2].ud[0] = sx(((DC_FIELD(IntRect, y, call.ram, r[20].uw[0]) + DC_FIELD(IntRect, h, call.ram, r[20].uw[0])) << 3) + 0x7900) << 32;
                r[3].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32) << 16;
                r[2].ud[0] = static_cast<uint64_t>(sd(sx((DC_FIELD(IntRect, x, call.ram, r[20].uw[0]) << 4) + 0x6c00) << 32) >> 32);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x15d134)) // sceVif1PkAddGsAD
                    return;
            }
        L15d134:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[21];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15d14c)) // sceVif1PkAddGsAD
                return;
        L15d14c:
            r[2].ud[0] = sx(call.gpRelative(-0x7410));
            r[4] = r[21];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15d164)) // sceVif1PkAddGsAD
                return;
        L15d164:
            r[4] = r[21];
            if (call.callGuest(8, 0x120ed8, 0x15d170)) // sceVif1PkCloseGifTag
                return;
        L15d170:
            r[4] = r[21];
            if (call.callGuest(8, 0x120e90, 0x15d17c)) // sceVif1PkCloseDirectCode
                return;
        }
    L15d17c:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x15c980, 0x15c9e4, 0x15c9f4, 0x15ca0c, 0x15ca28, 0x15ca3c, 0x15cad4, 0x15cb0c, 0x15cb20, 0x15cb74,
               0x15cb9c, 0x15cbdc, 0x15cc24, 0x15cc54, 0x15cc9c, 0x15cce4, 0x15cd14, 0x15cd5c, 0x15cda4, 0x15cddc,
               0x15ce2c, 0x15ce7c, 0x15ceac, 0x15cef4, 0x15cf3c, 0x15cf64, 0x15cfa4, 0x15cfec, 0x15d024, 0x15d074,
               0x15d0bc, 0x15d0ec, 0x15d134, 0x15d14c, 0x15d164, 0x15d170, 0x15d17c);
    DC_REPLACED(0x15c980);

    // set3DColSprite(sceVif1Packet *, int *, int *, int *, int *, spRGBA *, spRGBA *, spRGBA *, spRGBA *): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15d1b0, "set3DColSprite__FP13sceVif1PacketPiPiPiPiP6spRGBAP6spRGBAP6spRGBAP6spRGBA", void, set3DColSprite, (int a0, Pointer<IntVector> a1, Pointer<IntVector> a2, Pointer<IntVector> a3, Pointer<IntVector> a4, Pointer<SpriteRgba> a5, Pointer<SpriteRgba> a6, Pointer<SpriteRgba> a7, int a8))
    {
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 0, 332);
        sceVif1PkAddGsAD(a0, 1, 0x3f80000000000000 | ((uint64_t(a5->alpha) << 24) | ((uint64_t(a5->blue) << 16) | (uint64_t(a5->red) | (uint64_t(a5->green) << 8)))));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a1->z)) << 32) | (uint64_t(int(a1->x)) | (uint64_t(int(a1->y)) << 16)));
        sceVif1PkAddGsAD(a0, 1, 0x3f80000000000000 | ((uint64_t(a6->alpha) << 24) | ((uint64_t(a6->blue) << 16) | (uint64_t(a6->red) | (uint64_t(a6->green) << 8)))));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a2->z)) << 32) | (uint64_t(int(a2->x)) | (uint64_t(int(a2->y)) << 16)));
        sceVif1PkAddGsAD(a0, 1, 0x3f80000000000000 | ((uint64_t(a7->alpha) << 24) | ((uint64_t(a7->blue) << 16) | (uint64_t(a7->red) | (uint64_t(a7->green) << 8)))));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a3->z)) << 32) | (uint64_t(int(a3->x)) | (uint64_t(int(a3->y)) << 16)));
        sceVif1PkAddGsAD(a0, 1, 0x3f80000000000000 | ((uint64_t(*Pointer<uint8_t>(a8 + 3)) << 24) | ((uint64_t(*Pointer<uint8_t>(a8 + 2)) << 16) | (uint64_t(*Pointer<uint8_t>(a8)) | (uint64_t(*Pointer<uint8_t>(a8 + 1)) << 8)))));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a4->z)) << 32) | (uint64_t(int(a4->x)) | (uint64_t(int(a4->y)) << 16)));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15d1b0);

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, spRGBA *): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15d4b0, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiP6spRGBA", void, set3DSprite3, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, Pointer<IntVector> a3, Pointer<IntVector> a4, Pointer<IntVector> a5, Pointer<IntVector> a6, Pointer<SpriteRgba> a7))
    {
        if (!a1)
            return;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 0, 340);
        sceVif1PkAddGsAD(a0, 1, 0x3f80000000000000 | ((uint64_t(a7->alpha) << 24) | ((uint64_t(a7->blue) << 16) | (uint64_t(a7->red) | (uint64_t(a7->green) << 8)))));
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a2->x << 4)) | (uint64_t(int(a2->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a3->z)) << 32) | (uint64_t(int(a3->x)) | (uint64_t(int(a3->y)) << 16)));
        sceVif1PkAddGsAD(a0, 3, (uint64_t(int(a2->y << 4)) << 16) | uint64_t(int((a2->x + a2->w) << 4)));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a4->z)) << 32) | (uint64_t(int(a4->x)) | (uint64_t(int(a4->y)) << 16)));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a2->x << 4)) | (uint64_t(int((a2->y + a2->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a5->z)) << 32) | (uint64_t(int(a5->x)) | (uint64_t(int(a5->y)) << 16)));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a2->x + a2->w) << 4)) | (uint64_t(int((a2->y + a2->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a6->z)) << 32) | (uint64_t(int(a6->x)) | (uint64_t(int(a6->y)) << 16)));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15d4b0);

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, spRGBA *): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15d790, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiP6spRGBA", void, set3DSprite, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, Pointer<IntVector> a3, Pointer<IntVector> a4, Pointer<SpriteRgba> a5))
    {
        if (!a1)
            return;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 0, 342);
        sceVif1PkAddGsAD(a0, 1, 0x3f80000000000000 | ((uint64_t(a5->alpha) << 24) | ((uint64_t(a5->blue) << 16) | (uint64_t(a5->red) | (uint64_t(a5->green) << 8)))));
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a2->x << 4)) | (uint64_t(int(a2->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a3->z)) << 32) | (uint64_t(int(a3->x)) | (uint64_t(int(a3->y)) << 16)));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a2->x + a2->w) << 4)) | (uint64_t(int((a2->y + a2->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(a4->z)) << 32) | (uint64_t(int(a4->x)) | (uint64_t(int(a4->y)) << 16)));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15d790);

    // set3DSpriteFog(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, unsigned char): it
    // calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15d9a0, "set3DSpriteFog__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiUc", void, set3DSpriteFog2, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, int a3, int a4, int a5, int a6, int a7))
    {
        if (!a1)
            return;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 0, 372);
        sceVif1PkAddGsAD(a0, 1, (uint64_t(a7 & 255) << 24) | 0x808080 | 0x3f80000000000000);
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a2->x << 4)) | (uint64_t(int(a2->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(*Pointer<uint32_t>(a3 + 12))) << 56) | ((uint64_t(int(*Pointer<uint32_t>(a3 + 8))) << 32) | (uint64_t(int(*Pointer<uint32_t>(a3))) | (uint64_t(int(*Pointer<uint32_t>(a3 + 4))) << 16))));
        sceVif1PkAddGsAD(a0, 3, (uint64_t(int(a2->y << 4)) << 16) | uint64_t(int((a2->x + a2->w) << 4)));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(*Pointer<uint32_t>(a4 + 12))) << 56) | ((uint64_t(int(*Pointer<uint32_t>(a4 + 8))) << 32) | (uint64_t(int(*Pointer<uint32_t>(a4))) | (uint64_t(int(*Pointer<uint32_t>(a4 + 4))) << 16))));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a2->x << 4)) | (uint64_t(int((a2->y + a2->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(*Pointer<uint32_t>(a5 + 12))) << 56) | ((uint64_t(int(*Pointer<uint32_t>(a5 + 8))) << 32) | (uint64_t(int(*Pointer<uint32_t>(a5))) | (uint64_t(int(*Pointer<uint32_t>(a5 + 4))) << 16))));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a2->x + a2->w) << 4)) | (uint64_t(int((a2->y + a2->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(*Pointer<uint32_t>(a6 + 12))) << 56) | ((uint64_t(int(*Pointer<uint32_t>(a6 + 8))) << 32) | (uint64_t(int(*Pointer<uint32_t>(a6))) | (uint64_t(int(*Pointer<uint32_t>(a6 + 4))) << 16))));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15d9a0);

    // set3DSpriteFog(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, spRGBA *): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15dca0, "set3DSpriteFog__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiP6spRGBA", void, set3DSpriteFog, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, int a3, int a4, Pointer<SpriteRgba> a5))
    {
        if (!a1)
            return;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 0, 374);
        sceVif1PkAddGsAD(a0, 1, 0x3f80000000000000 | ((uint64_t(a5->alpha) << 24) | ((uint64_t(a5->blue) << 16) | (uint64_t(a5->red) | (uint64_t(a5->green) << 8)))));
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a2->x << 4)) | (uint64_t(int(a2->y << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(*Pointer<uint32_t>(a3 + 12))) << 56) | ((uint64_t(int(*Pointer<uint32_t>(a3 + 8))) << 32) | (uint64_t(int(*Pointer<uint32_t>(a3))) | (uint64_t(int(*Pointer<uint32_t>(a3 + 4))) << 16))));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a2->x + a2->w) << 4)) | (uint64_t(int((a2->y + a2->h) << 4)) << 16));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int(*Pointer<uint32_t>(a4 + 12))) << 56) | ((uint64_t(int(*Pointer<uint32_t>(a4 + 8))) << 32) | (uint64_t(int(*Pointer<uint32_t>(a4))) | (uint64_t(int(*Pointer<uint32_t>(a4 + 4))) << 16))));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15dca0);

    // setColSprite(sceVif1Packet *, int *, int *, int *, int *, unsigned char, unsigned char, unsigned char, unsigned
    // char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15ded0, "setColSprite__FP13sceVif1PacketPiPiPiPiUcUcUcUc", void, setColSprite, (int a0, Pointer<IntVector> a1, Pointer<IntVector> a2, Pointer<IntVector> a3, Pointer<IntVector> a4, int a5, int a6, int a7, int a8))
    {
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 0, 68);
        sceVif1PkAddGsAD(a0, 1, 0x3f80000000000000 | ((uint64_t(uint8_t(a8)) << 24) | ((uint64_t(a7 & 255) << 16) | (uint64_t(a5 & 255) | (uint64_t(a6 & 255) << 8)))));
        sceVif1PkAddGsAD(a0, 5, (uint64_t(int(a1->z)) << 32) | (uint64_t(int(a1->x)) | (uint64_t(int(a1->y)) << 16)));
        sceVif1PkAddGsAD(a0, 5, (uint64_t(int(a2->z)) << 32) | (uint64_t(int(a2->x)) | (uint64_t(int(a2->y)) << 16)));
        sceVif1PkAddGsAD(a0, 5, (uint64_t(int(a3->z)) << 32) | (uint64_t(int(a3->x)) | (uint64_t(int(a3->y)) << 16)));
        sceVif1PkAddGsAD(a0, 5, (uint64_t(int(a4->z)) << 32) | (uint64_t(int(a4->x)) | (uint64_t(int(a4->y)) << 16)));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 63, 0);
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15ded0);

    // set2DSpriteC4(sceVif1Packet *, const CRect<i> &, spRGBA *, spRGBA *, spRGBA *, spRGBA *): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15e120, "set2DSpriteC4__FP13sceVif1PacketRC8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA", void, set2DSpriteC4, (int a0, Pointer<IntRect> a1, Pointer<SpriteRgba> a2, Pointer<SpriteRgba> a3, Pointer<SpriteRgba> a4, Pointer<SpriteRgba> a5))
    {
        Frame<0x90> frame;
        *Pointer<uint32_t>(frame + 0x8c) = 0x3f800000;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, 97);
        sceVif1PkAddGsAD(a0, 0, 76);
        int n = frame + 0x78;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x78)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0x78) &= -4081;
        Pointer<GsTestFields>(frame + 0x78)->alphaTest = (Pointer<GsTestFields>(frame + 0x78)->alphaTest & -15) | 2;
        int n2 = frame + 0x7a;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n));
        int n3 = frame + 0x80;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x84) = (Member(GsZbufFields, mask, frame + 0x84) & -2) | 1;
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(n3));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x8c)) << 32) | ((uint64_t(a2->alpha) << 24) | ((uint64_t(a2->blue) << 16) | (uint64_t(a2->red) | (uint64_t(a2->green) << 8)))));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a1->x << 4) + 27648)) | (uint64_t(int((a1->y << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x8c)) << 32) | ((uint64_t(a3->alpha) << 24) | ((uint64_t(a3->blue) << 16) | (uint64_t(a3->red) | (uint64_t(a3->green) << 8)))));
        sceVif1PkAddGsAD(a0, 4, (uint64_t(int((a1->y << 3) + 30976)) << 16) | uint64_t(int(((a1->x + a1->w) << 4) + 27647)));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x8c)) << 32) | ((uint64_t(a4->alpha) << 24) | ((uint64_t(a4->blue) << 16) | (uint64_t(a4->red) | (uint64_t(a4->green) << 8)))));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int((a1->x << 4) + 27648)) | (uint64_t(int(((a1->y + a1->h) << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x8c)) << 32) | ((uint64_t(a5->alpha) << 24) | ((uint64_t(a5->blue) << 16) | (uint64_t(a5->red) | (uint64_t(a5->green) << 8)))));
        sceVif1PkAddGsAD(a0, 4, uint64_t(int(((a1->x + a1->w) << 4) + 27647)) | (uint64_t(int(((a1->y + a1->h) << 3) + 30976)) << 16));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15e120);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, int, int, float): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, cosf, sinf, fptosi, __fixunssfdi
    // and others.
    DC_FUNCTION(0x15e540, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iif", void, set2DSprite5, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, Pointer<IntRect> a3, int a4, int a5, Float a6))
    {
        Frame<0x100> frame;
        if (a1)
        {
            *Pointer<uint32_t>(frame + 0xfc) = 0x3f800000;
            sceVif1PkCnt(a0, 0);
            sceVif1PkOpenDirectCode(a0, 0);
            sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
            sceVif1PkAddGsAD(a0, 20, (uint64_t(int(*Pointer<uint32_t>(0x2a1ee8))) << 5) | 65);
            sceVif1PkAddGsAD(a0, 0, 468);
            int n = frame + 0xe8;
            *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
            Pointer<GsTestFields>(frame + 0xe8)->alphaTest &= -2;
            *Pointer<uint16_t>(frame + 0xe8) &= -4081;
            Pointer<GsTestFields>(frame + 0xe8)->alphaTest = (Pointer<GsTestFields>(frame + 0xe8)->alphaTest & -15) | 2;
            int n2 = frame + 0xea;
            Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
            Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
            sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n));
            *Pointer<uint64_t>(frame + 0xf0) = *Pointer<uint64_t>(0x2a23e0);
            Member(GsZbufFields, mask, frame + 0xf4) = (Member(GsZbufFields, mask, frame + 0xf4) & -2) | 1;
            Float f = Float(0 - a4);
            *Pointer<uint32_t>(frame + 0xc8) = f.bits;
            *Pointer<uint32_t>(frame + 0xc0) = f.bits;
            int x = a2->x;
            Float f2 = Float(int(x + a2->w + 1 - (x + a4)));
            int n3 = frame + 0xcc;
            *Pointer<uint32_t>(n3) = f2.bits;
            *Pointer<uint32_t>(frame + 0xc4) = f2.bits;
            Float f3 = Float(0 - a5);
            *Pointer<uint32_t>(frame + 0xd4) = f3.bits;
            *Pointer<uint32_t>(frame + 0xd0) = f3.bits;
            int y = a2->y;
            Float f4 = Float(int(y + a2->h + 1 - (y + a5)));
            int n4 = frame + 0xdc;
            *Pointer<uint32_t>(n4) = f4.bits;
            *Pointer<uint32_t>(frame + 0xd8) = f4.bits;
            for (int i = 0; turn(i < 4); i++)
            {
                int n5 = i << 2;
                Float cosf2 = cosf(a6);
                int n6 = n5 + (frame + 0) + 208;
                Float f5 = asFloat(*Pointer<uint32_t>(n6));
                Float sinf2 = sinf(a6);
                int n7 = n5 + (frame + 0) + 192;
                Float f6 = asFloat(*Pointer<uint32_t>(n7));
                Float f7 = f6 * cosf(a6);
                Float f8 = f7 - f5 * sinf(a6);
                int fptosi2 = fptosi(f5 * cosf2 + f6 * sinf2);
                *Pointer<uint32_t>(n7) = Float(int(((fptosi2 + a2->x) << 4) + 27648)).bits;
                int fptosi3 = fptosi(f8);
                *Pointer<uint32_t>(n6) = Float(int(((fptosi3 + a2->y) << 3) + 30976)).bits;
            }
            sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(frame + 0xf0));
            sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xfc)) << 32) | 0x80808080);
            sceVif1PkAddGsAD(a0, 6, a1->tex0);
            sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int(a3->y << 4)) << 16));
            int game_fixunssfdi2 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xc0)));
            sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi2) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xd0)))) << 16));
            sceVif1PkAddGsAD(a0, 3, (uint64_t(int(a3->y << 4)) << 16) | uint64_t(int((a3->x + a2->w) << 4)));
            int game_fixunssfdi3 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xc4)));
            sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi3) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xd4)))) << 16));
            sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
            int game_fixunssfdi4 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xc8)));
            sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi4) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xd8)))) << 16));
            sceVif1PkAddGsAD(a0, 3, uint64_t(int((a3->x + a3->w) << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
            int game_fixunssfdi5 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(n3)));
            sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi5) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(n4)))) << 16));
            sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
            sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
            sceVif1PkCloseGifTag(a0);
            sceVif1PkCloseDirectCode(a0);
        }
    }
    DC_REPLACED(0x15e540);

    // set2DSpriteRot(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, int, int, float, unsigned char,
    // unsigned char, unsigned char, unsigned char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sinf, cosf, fptosi, __fixunssfdi and others.
    DC_FUNCTION(0x15ead0, "set2DSpriteRot__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iifUcUcUcUc", void, set2DSpriteRot2, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, Pointer<IntRect> a3, int a4, int a5, Float a6, int a7, int a8, int a9, int a10))
    {
        Frame<0x100> frame;
        *Pointer<uint32_t>(frame + 0xfc) = 0x3f800000;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, (uint64_t(int(*Pointer<uint32_t>(0x2a1ee8))) << 5) | 65);
        sceVif1PkAddGsAD(a0, 0, 468);
        int n = frame + 0xe8;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0xe8)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0xe8) &= -4081;
        Pointer<GsTestFields>(frame + 0xe8)->alphaTest = (Pointer<GsTestFields>(frame + 0xe8)->alphaTest & -15) | 2;
        int n2 = frame + 0xea;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n));
        *Pointer<uint64_t>(frame + 0xf0) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0xf4) = (Member(GsZbufFields, mask, frame + 0xf4) & -2) | 1;
        Float f = Float((0 - a4) << 4);
        *Pointer<uint32_t>(frame + 0xc8) = f.bits;
        *Pointer<uint32_t>(frame + 0xc0) = f.bits;
        Float f2 = Float(int(((a2->w - a4) << 4) - 1));
        *Pointer<uint32_t>(frame + 0xcc) = f2.bits;
        *Pointer<uint32_t>(frame + 0xc4) = f2.bits;
        Float f3 = Float((0 - a5) << 4);
        *Pointer<uint32_t>(frame + 0xd4) = f3.bits;
        *Pointer<uint32_t>(frame + 0xd0) = f3.bits;
        Float f4 = Float(int(((a2->h - a5) << 4) - 1));
        *Pointer<uint32_t>(frame + 0xdc) = f4.bits;
        *Pointer<uint32_t>(frame + 0xd8) = f4.bits;
        for (int i = 0; turn(i < 4); i++)
        {
            int n3 = i << 2;
            Float sinf2 = sinf(a6);
            int n4 = n3 + (frame + 0) + 208;
            Float f5 = asFloat(*Pointer<uint32_t>(n4));
            Float cosf2 = cosf(a6);
            int n5 = n3 + (frame + 0) + 192;
            Float f6 = asFloat(*Pointer<uint32_t>(n5));
            Float f7 = -f6 * sinf(a6);
            Float f8 = f7 + f5 * cosf(a6);
            int fptosi2 = fptosi(-f5 * sinf2 - f6 * cosf2);
            *Pointer<uint32_t>(n5) = Float(int(fptosi2 + (a2->x << 4) + 27648)).bits;
            *Pointer<uint32_t>(n4) = Float(int(fptosi(0.5f * f8) + (a2->y << 3) + 30976)).bits;
        }
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(frame + 0xf0));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xfc)) << 32) | ((uint64_t(uint8_t(a10)) << 24) | ((uint64_t(uint8_t(a9)) << 16) | (uint64_t(a7 & 255) | (uint64_t(a8 & 255) << 8)))));
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int(a3->y << 4)) << 16));
        int game_fixunssfdi2 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xc0)));
        sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi2) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xd0)))) << 16));
        sceVif1PkAddGsAD(a0, 3, (uint64_t(int(a3->y << 4)) << 16) | uint64_t(int((a3->x + a2->w) << 4)));
        int game_fixunssfdi3 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xc4)));
        sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi3) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xd4)))) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
        int game_fixunssfdi4 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xc8)));
        sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi4) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xd8)))) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a3->x + a3->w) << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
        int game_fixunssfdi5 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xcc)));
        sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi5) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xdc)))) << 16));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x15ead0);

    // set2DSpriteRot(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, int, int, float, unsigned char):
    // it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, cosf, sinf, fptosi,
    // __fixunssfdi and others.
    DC_FUNCTION(0x1831d0, "set2DSpriteRot__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iifUc", void, set2DSpriteRot, (int a0, Pointer<CTexture> a1, Pointer<IntRect> a2, Pointer<IntRect> a3, int a4, int a5, Float a6, int a7))
    {
        Frame<0x100> frame;
        *Pointer<uint32_t>(frame + 0xfc) = 0x3f800000;
        sceVif1PkCnt(a0, 0);
        sceVif1PkOpenDirectCode(a0, 0);
        sceVif1PkOpenGifTag(a0, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a0, 20, 65);
        sceVif1PkAddGsAD(a0, 0, 468);
        int n = frame + 0xe8;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0xe8)->alphaTest &= -2;
        *Pointer<uint16_t>(frame + 0xe8) &= -4081;
        Pointer<GsTestFields>(frame + 0xe8)->alphaTest = (Pointer<GsTestFields>(frame + 0xe8)->alphaTest & -15) | 2;
        int n2 = frame + 0xea;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(n));
        *Pointer<uint64_t>(frame + 0xf0) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0xf4) = (Member(GsZbufFields, mask, frame + 0xf4) & -2) | 1;
        Float f = Float((0 - a4) << 4);
        *Pointer<uint32_t>(frame + 0xc8) = f.bits;
        *Pointer<uint32_t>(frame + 0xc0) = f.bits;
        Float f2 = Float(int(((a2->w - a4) << 4) - 1));
        *Pointer<uint32_t>(frame + 0xcc) = f2.bits;
        *Pointer<uint32_t>(frame + 0xc4) = f2.bits;
        Float f3 = Float((0 - a5) << 4);
        *Pointer<uint32_t>(frame + 0xd4) = f3.bits;
        *Pointer<uint32_t>(frame + 0xd0) = f3.bits;
        Float f4 = Float(int(((a2->h - a5) << 4) - 1));
        int n3 = frame + 0xdc;
        *Pointer<uint32_t>(n3) = f4.bits;
        *Pointer<uint32_t>(frame + 0xd8) = f4.bits;
        for (int i = 0; turn(i < 4); i++)
        {
            int n4 = i << 2;
            Float cosf2 = cosf(a6);
            int n5 = n4 + (frame + 0) + 208;
            Float f5 = asFloat(*Pointer<uint32_t>(n5));
            Float sinf2 = sinf(a6);
            int n6 = n4 + (frame + 0) + 192;
            Float f6 = asFloat(*Pointer<uint32_t>(n6));
            Float f7 = f6 * cosf(a6);
            Float f8 = f7 - f5 * sinf(a6);
            int fptosi2 = fptosi(f5 * cosf2 + f6 * sinf2);
            *Pointer<uint32_t>(n6) = Float(int(fptosi2 + (a2->x << 4) + 27648)).bits;
            *Pointer<uint32_t>(n5) = Float(int(fptosi(0.5f * f8) + (a2->y << 3) + 30976)).bits;
        }
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(frame + 0xf0));
        sceVif1PkAddGsAD(a0, 1, (uint64_t(a7 & 255) << 24) | 0x808080 | (uint64_t(*Pointer<uint32_t>(frame + 0xfc)) << 32));
        sceVif1PkAddGsAD(a0, 6, a1->tex0);
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int(a3->y << 4)) << 16));
        int game_fixunssfdi2 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xc0)));
        sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi2) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xd0)))) << 16));
        sceVif1PkAddGsAD(a0, 3, (uint64_t(int(a3->y << 4)) << 16) | uint64_t(int((a3->x + a2->w) << 4)));
        int game_fixunssfdi3 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xc4)));
        sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi3) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xd4)))) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int(a3->x << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
        int game_fixunssfdi4 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xc8)));
        sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi4) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xd8)))) << 16));
        sceVif1PkAddGsAD(a0, 3, uint64_t(int((a3->x + a3->w) << 4)) | (uint64_t(int((a3->y + a3->h) << 4)) << 16));
        int game_fixunssfdi5 = game_fixunssfdi(asFloat(*Pointer<uint32_t>(frame + 0xcc)));
        sceVif1PkAddGsAD(a0, 4, uint64_t(game_fixunssfdi5) | (uint64_t(game_fixunssfdi(asFloat(*Pointer<uint32_t>(n3)))) << 16));
        sceVif1PkAddGsAD(a0, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(a0, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(a0);
        sceVif1PkCloseDirectCode(a0);
    }
    DC_REPLACED(0x1831d0);
}
