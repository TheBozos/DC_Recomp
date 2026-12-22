// The sprite layer of the game's graphics library: 2D sprites (plain, cut from a texture rectangle, tinted, with four
// corner colours, rotated), 3D sprites with and without fog, flat-coloured quads, the CLUT upload and the alpha-blend
// setting, each written as GS packets into a VIF1 packet. The port draws them natively (its own overrides: these are
// DC_REPLACED where it does); the original's code all the same.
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

    // set2DSprite_Start(sceVif1Packet *, CTexture *): it calls sceVif1PkTerminate.
    DC_FUNCTION(0x14c220, "set2DSprite_Start__FP13sceVif1PacketP8CTexture", void, set2DSprite_Start, (Pointer<Vif1Packet> vif1Packet, Pointer<CTexture> texture))
    {
        Frame<0x40> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x30);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x38);
        Pointer<uint64_t> values(frame + 0x38);
        if (!texture)
            return;
        sceVif1PkTerminate(vif1Packet.address);
        *data_top = vif1Packet->current;
        *pdata = *data_top;
        int n = *pdata;
        *dma_cnt = n;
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
        *Pointer<uint64_t>(n + 48) = (uint64_t(int(*linear_2)) << 5) | 65;
        *Pointer<uint64_t>(n + 56) = 20;
        *Pointer<uint64_t>(n + 64) = texture->tex0;
        *Pointer<uint64_t>(n + 72) = 6;
        *Pointer<uint64_t>(n + 80) = 470;
        *Pointer<uint64_t>(n + 88) = 0;
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        *Pointer<uint64_t>(n + 96) = *gsTestFields.as<uint64_t>();
        *Pointer<uint64_t>(n + 104) = 71;
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        *Pointer<uint64_t>(n + 112) = values[0];
        *Pointer<uint64_t>(n + 120) = 78;
        *pdata = n + 128;
    }
    DC_REPLACED(0x14c220);

    // set2DSprite_Core(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char, unsigned char,
    // unsigned char, unsigned char): a leaf (no calls).
    DC_FUNCTION(0x14c3c0, "set2DSprite_Core__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc", void, set2DSprite_Core, (int a0, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int red, int green, int blue, int a7))
    {
        if (!texture)
            return;
        Pointer<uint64_t> words(*pdata);
        *words = (uint64_t(a7 & 255) << 24) | ((uint64_t(blue & 255) << 16) | (uint64_t(red & 255) | (uint64_t(green & 255) << 8)));
        words[1] = 1;
        words[2] = uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16);
        words[3] = 3;
        words[4] = uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 3) + 30976) << 16);
        words[5] = 4;
        words[6] = uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16);
        words[7] = 3;
        words[8] = uint64_t(((intRect->x + intRect->w) << 4) + 27647) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16);
        words[9] = 4;
        *pdata = int((words + 10).address);
    }
    DC_REPLACED(0x14c3c0);

    // set2DSprite_End(sceVif1Packet *, CTexture *): it calls sceVif1PkReserve.
    DC_FUNCTION(0x14c4f0, "set2DSprite_End__FP13sceVif1PacketP8CTexture", void, set2DSprite_End, (int vif1Packet, Pointer<CTexture> a1))
    {
        Pointer<uint64_t> words(*pdata);
        *words = *mgPixelTest;
        words[1] = 71;
        words[2] = *mgZBuffer;
        words[3] = 78;
        *pdata = int((words + 4).address);
        Pointer<int> words2(*dma_cnt);
        int n = (int(*pdata - *data_top) >> 4) - 1;
        *words2 = n | 0x10000000;
        words2[3] = n | 0x50000000;
        words2[4] = (n - 1) | 32768;
        sceVif1PkReserve(vif1Packet, (int(*pdata - *data_top) >> 4) << 2);
    }
    DC_REPLACED(0x14c4f0);

    // SetClut(...): it calls sceVif1PkRefLoadImage.
    DC_FUNCTION(0x14c5a0, "SetClut__FP13sceVif1PacketP8CTextureP1", void, SetClut, (int a0, Pointer<CTexture> texture, int blinkClut))
    {
        Frame<0x30> frame;
        Pointer<uint64_t> value(frame + 0x28);
        *value = texture->tex0;
        sceVif1PkRefLoadImage(a0, int((*value << 13) >> 50) & 65535, 0, 1, blinkClut, 64, 0, 0, 16, 16);
    }
    DC_REPLACED(0x14c5a0);

    // Myset2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char, unsigned char,
    // unsigned char, unsigned char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x14cd80, "Myset2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc", void, Myset2DSprite, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int a4, int a5, int a6, int a7))
    {
        Frame<0xa0> frame;
        Pointer<Float> values(frame + 0x90);
        values[3] = 1.0f;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, 97);
        sceVif1PkAddGsAD(vif1Packet, 0, 470);
        copyBytes(values, mgZBuffer, 8);
        sceVif1PkAddGsAD(vif1Packet, 78, *values.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(values[3].bits) << 32) | ((uint64_t(a7 & 255) << 24) | ((uint64_t(a6 & 255) << 16) | (uint64_t(a4 & 255) | (uint64_t(a5 & 255) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27647) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x14cd80);

    // setAlphaFlag(sceVif1Packet *, sceGsAlpha *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15bc20, "setAlphaFlag__FP13sceVif1PacketP10sceGsAlpha", int, setAlphaFlag, (int vif1Packet, Pointer<GsAlphaReg> gsAlphaReg))
    {
        Frame<0x40> frame;
        Pointer<Quad> value(frame + 0x30);
        *value = Quad{};
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *value);
        sceVif1PkAddGsAD(vif1Packet, 66, gsAlphaReg->value);
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15bc20);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int, int): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15bd00, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>ii", void, set2DSprite2, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, int texU, int texV))
    {
        Frame<0x80> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x68);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x70);
        Pointer<uint64_t> values(frame + 0x70);
        Pointer<Float> value(frame + 0x7c);
        if (!texture)
            return;
        *value = 1.0f;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, (uint64_t(int(*linear)) << 5) | 65);
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(texU << 4) | (uint64_t(texV << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((texU + intRect->w) << 4) | (uint64_t((texV + intRect->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27647) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15bd00);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15c000, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>", void, set2DSprite, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2))
    {
        Frame<0x70> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x58);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x60);
        Pointer<uint64_t> values(frame + 0x60);
        Pointer<Float> value(frame + 0x6c);
        if (!texture)
            return;
        *value = 1.0f;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, (uint64_t(int(*linear)) << 5) | 65);
        sceVif1PkAddGsAD(vif1Packet, 0, 470);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27647) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15c000);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15c310, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>Uc", void, set2DSprite3, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int alpha))
    {
        Frame<0x80> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x68);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x70);
        Pointer<uint64_t> values(frame + 0x70);
        Pointer<Float> value(frame + 0x7c);
        if (!texture)
            return;
        *value = 1.0f;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, (uint64_t(int(*linear)) << 5) | 65);
        sceVif1PkAddGsAD(vif1Packet, 0, 470);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(alpha & 255) << 24) | 0x808080 | (uint64_t(value->bits) << 32));
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27647) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15c310);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char, unsigned char,
    // unsigned char, unsigned char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15c630, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc", void, set2DSprite6, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int cellValue, int cellValue2, int blue, int alpha))
    {
        Frame<0xb0> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x98);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xa0);
        Pointer<uint64_t> values(frame + 0xa0);
        Pointer<Float> value(frame + 0xac);
        if (!texture)
            return;
        *value = 1.0f;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, (uint64_t(int(*linear)) << 5) | 65);
        sceVif1PkAddGsAD(vif1Packet, 0, 470);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | ((uint64_t(alpha & 255) << 24) | ((uint64_t(blue & 255) << 16) | (uint64_t(cellValue & 255) | (uint64_t(cellValue2 & 255) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27647) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15c630);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, spRGBA *, spRGBA *, spRGBA *, spRGBA
    // *, int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15c980, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBAi", void, set2DSprite7, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, Pointer<SpriteRgba> spriteRgba, Pointer<SpriteRgba> spriteRgba2, Pointer<SpriteRgba> spriteRgba3, Pointer<SpriteRgba> spriteRgba4, int a8))
    {
        Frame<0xb0> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x98);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xa0);
        Pointer<uint64_t> values(frame + 0xa0);
        Pointer<Float> value(frame + 0xac);
        if (!texture)
            return;
        *value = 1.0f;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, (uint64_t(int(*linear)) << 5) | 65);
        sceVif1PkAddGsAD(vif1Packet, 0, 348);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        if (a8)
        {
            uint64_t tex = (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba->alpha) << 24) | ((uint64_t(spriteRgba->blue) << 16) | (uint64_t(spriteRgba->red) | (uint64_t(spriteRgba->green) << 8))));
            sceVif1PkAddGsAD(vif1Packet, 1, tex);
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 3) + 30976) << 16));
            uint64_t tex2 = (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba2->alpha) << 24) | ((uint64_t(spriteRgba2->blue) << 16) | (uint64_t(spriteRgba2->red) | (uint64_t(spriteRgba2->green) << 8))));
            sceVif1PkAddGsAD(vif1Packet, 1, tex2);
            sceVif1PkAddGsAD(vif1Packet, 3, (uint64_t(intRect2->y << 4) << 16) | uint64_t((intRect2->x + intRect2->w) << 4));
            sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t((intRect->y << 3) + 30976) << 16) | uint64_t(((intRect->x + intRect->w) << 4) + 27647));
            uint64_t tex3 = (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba3->alpha) << 24) | ((uint64_t(spriteRgba3->blue) << 16) | (uint64_t(spriteRgba3->red) | (uint64_t(spriteRgba3->green) << 8))));
            sceVif1PkAddGsAD(vif1Packet, 1, tex3);
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
            uint64_t tex4 = (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba4->alpha) << 24) | ((uint64_t(spriteRgba4->blue) << 16) | (uint64_t(spriteRgba4->red) | (uint64_t(spriteRgba4->green) << 8))));
            sceVif1PkAddGsAD(vif1Packet, 1, tex4);
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27647) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
        }
        else
        {
            uint64_t tex = (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba2->alpha) << 24) | ((uint64_t(spriteRgba2->blue) << 16) | (uint64_t(spriteRgba2->red) | (uint64_t(spriteRgba2->green) << 8))));
            sceVif1PkAddGsAD(vif1Packet, 1, tex);
            sceVif1PkAddGsAD(vif1Packet, 3, (uint64_t(intRect2->y << 4) << 16) | uint64_t((intRect2->x + intRect2->w) << 4));
            sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t((intRect->y << 3) + 30976) << 16) | uint64_t(((intRect->x + intRect->w) << 4) + 27647));
            uint64_t tex2 = (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba->alpha) << 24) | ((uint64_t(spriteRgba->blue) << 16) | (uint64_t(spriteRgba->red) | (uint64_t(spriteRgba->green) << 8))));
            sceVif1PkAddGsAD(vif1Packet, 1, tex2);
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 3) + 30976) << 16));
            uint64_t tex3 = (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba4->alpha) << 24) | ((uint64_t(spriteRgba4->blue) << 16) | (uint64_t(spriteRgba4->red) | (uint64_t(spriteRgba4->green) << 8))));
            sceVif1PkAddGsAD(vif1Packet, 1, tex3);
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27647) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
            uint64_t tex4 = (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba3->alpha) << 24) | ((uint64_t(spriteRgba3->blue) << 16) | (uint64_t(spriteRgba3->red) | (uint64_t(spriteRgba3->green) << 8))));
            sceVif1PkAddGsAD(vif1Packet, 1, tex4);
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
        }
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15c980);

    // set3DColSprite(sceVif1Packet *, int *, int *, int *, int *, spRGBA *, spRGBA *, spRGBA *, spRGBA *): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15d1b0, "set3DColSprite__FP13sceVif1PacketPiPiPiPiP6spRGBAP6spRGBAP6spRGBAP6spRGBA", void, set3DColSprite, (int vif1Packet, Pointer<IntVector> intVector, Pointer<IntVector> intVector2, Pointer<IntVector> intVector3, Pointer<IntVector> intVector4, Pointer<SpriteRgba> spriteRgba, Pointer<SpriteRgba> spriteRgba2, Pointer<SpriteRgba> spriteRgba3, Pointer<SpriteRgba> spriteRgba4))
    {
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 0, 332);
        sceVif1PkAddGsAD(vif1Packet, 1, 0x3f80000000000000 | ((uint64_t(spriteRgba->alpha) << 24) | ((uint64_t(spriteRgba->blue) << 16) | (uint64_t(spriteRgba->red) | (uint64_t(spriteRgba->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector->z) << 32) | (uint64_t(intVector->x) | (uint64_t(intVector->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 1, 0x3f80000000000000 | ((uint64_t(spriteRgba2->alpha) << 24) | ((uint64_t(spriteRgba2->blue) << 16) | (uint64_t(spriteRgba2->red) | (uint64_t(spriteRgba2->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector2->z) << 32) | (uint64_t(intVector2->x) | (uint64_t(intVector2->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 1, 0x3f80000000000000 | ((uint64_t(spriteRgba3->alpha) << 24) | ((uint64_t(spriteRgba3->blue) << 16) | (uint64_t(spriteRgba3->red) | (uint64_t(spriteRgba3->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector3->z) << 32) | (uint64_t(intVector3->x) | (uint64_t(intVector3->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 1, 0x3f80000000000000 | ((uint64_t(spriteRgba4->alpha) << 24) | ((uint64_t(spriteRgba4->blue) << 16) | (uint64_t(spriteRgba4->red) | (uint64_t(spriteRgba4->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector4->z) << 32) | (uint64_t(intVector4->x) | (uint64_t(intVector4->y) << 16)));
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15d1b0);

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, spRGBA *): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15d4b0, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiP6spRGBA", void, set3DSprite3, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntVector> intVector, Pointer<IntVector> intVector2, Pointer<IntVector> intVector3, Pointer<IntVector> intVector4, Pointer<SpriteRgba> spriteRgba))
    {
        if (!texture)
            return;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, 97);
        sceVif1PkAddGsAD(vif1Packet, 0, 340);
        sceVif1PkAddGsAD(vif1Packet, 1, 0x3f80000000000000 | ((uint64_t(spriteRgba->alpha) << 24) | ((uint64_t(spriteRgba->blue) << 16) | (uint64_t(spriteRgba->red) | (uint64_t(spriteRgba->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect->x << 4) | (uint64_t(intRect->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector->z) << 32) | (uint64_t(intVector->x) | (uint64_t(intVector->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 3, (uint64_t(intRect->y << 4) << 16) | uint64_t((intRect->x + intRect->w) << 4));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector2->z) << 32) | (uint64_t(intVector2->x) | (uint64_t(intVector2->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect->x << 4) | (uint64_t((intRect->y + intRect->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector3->z) << 32) | (uint64_t(intVector3->x) | (uint64_t(intVector3->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect->x + intRect->w) << 4) | (uint64_t((intRect->y + intRect->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector4->z) << 32) | (uint64_t(intVector4->x) | (uint64_t(intVector4->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15d4b0);

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, spRGBA *): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15d790, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiP6spRGBA", void, set3DSprite, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntVector> intVector, Pointer<IntVector> intVector2, Pointer<SpriteRgba> spriteRgba))
    {
        if (!texture)
            return;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, 97);
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        sceVif1PkAddGsAD(vif1Packet, 1, 0x3f80000000000000 | ((uint64_t(spriteRgba->alpha) << 24) | ((uint64_t(spriteRgba->blue) << 16) | (uint64_t(spriteRgba->red) | (uint64_t(spriteRgba->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect->x << 4) | (uint64_t(intRect->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector->z) << 32) | (uint64_t(intVector->x) | (uint64_t(intVector->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect->x + intRect->w) << 4) | (uint64_t((intRect->y + intRect->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(intVector2->z) << 32) | (uint64_t(intVector2->x) | (uint64_t(intVector2->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15d790);

    // set3DSpriteFog(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, unsigned char): it
    // calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15d9a0, "set3DSpriteFog__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiUc", void, set3DSpriteFog2, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<int> a3, Pointer<int> a4, Pointer<int> a5, Pointer<int> a6, int a7))
    {
        if (!texture)
            return;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, 97);
        sceVif1PkAddGsAD(vif1Packet, 0, 372);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(a7 & 255) << 24) | 0x808080 | 0x3f80000000000000);
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect->x << 4) | (uint64_t(intRect->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(a3[3]) << 56) | ((uint64_t(a3[2]) << 32) | (uint64_t(*a3) | (uint64_t(a3[1]) << 16))));
        sceVif1PkAddGsAD(vif1Packet, 3, (uint64_t(intRect->y << 4) << 16) | uint64_t((intRect->x + intRect->w) << 4));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(a4[3]) << 56) | ((uint64_t(a4[2]) << 32) | (uint64_t(*a4) | (uint64_t(a4[1]) << 16))));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect->x << 4) | (uint64_t((intRect->y + intRect->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(a5[3]) << 56) | ((uint64_t(a5[2]) << 32) | (uint64_t(*a5) | (uint64_t(a5[1]) << 16))));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect->x + intRect->w) << 4) | (uint64_t((intRect->y + intRect->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(a6[3]) << 56) | ((uint64_t(a6[2]) << 32) | (uint64_t(*a6) | (uint64_t(a6[1]) << 16))));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15d9a0);

    // set3DSpriteFog(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, spRGBA *): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15dca0, "set3DSpriteFog__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiP6spRGBA", void, set3DSpriteFog, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<int> a3, Pointer<int> a4, Pointer<SpriteRgba> spriteRgba))
    {
        if (!texture)
            return;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, 97);
        sceVif1PkAddGsAD(vif1Packet, 0, 374);
        sceVif1PkAddGsAD(vif1Packet, 1, 0x3f80000000000000 | ((uint64_t(spriteRgba->alpha) << 24) | ((uint64_t(spriteRgba->blue) << 16) | (uint64_t(spriteRgba->red) | (uint64_t(spriteRgba->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect->x << 4) | (uint64_t(intRect->y << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(a3[3]) << 56) | ((uint64_t(a3[2]) << 32) | (uint64_t(*a3) | (uint64_t(a3[1]) << 16))));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect->x + intRect->w) << 4) | (uint64_t((intRect->y + intRect->h) << 4) << 16));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t(a4[3]) << 56) | ((uint64_t(a4[2]) << 32) | (uint64_t(*a4) | (uint64_t(a4[1]) << 16))));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15dca0);

    // setColSprite(sceVif1Packet *, int *, int *, int *, int *, unsigned char, unsigned char, unsigned char, unsigned
    // char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15ded0, "setColSprite__FP13sceVif1PacketPiPiPiPiUcUcUcUc", void, setColSprite, (int vif1Packet, Pointer<IntVector> intVector, Pointer<IntVector> intVector2, Pointer<IntVector> intVector3, Pointer<IntVector> intVector4, int a5, int a6, int a7, int a8))
    {
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, 97);
        sceVif1PkAddGsAD(vif1Packet, 0, 68);
        sceVif1PkAddGsAD(vif1Packet, 1, 0x3f80000000000000 | ((uint64_t(uint8_t(a8)) << 24) | ((uint64_t(a7 & 255) << 16) | (uint64_t(a5 & 255) | (uint64_t(a6 & 255) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 5, (uint64_t(intVector->z) << 32) | (uint64_t(intVector->x) | (uint64_t(intVector->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 5, (uint64_t(intVector2->z) << 32) | (uint64_t(intVector2->x) | (uint64_t(intVector2->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 5, (uint64_t(intVector3->z) << 32) | (uint64_t(intVector3->x) | (uint64_t(intVector3->y) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 5, (uint64_t(intVector4->z) << 32) | (uint64_t(intVector4->x) | (uint64_t(intVector4->y) << 16)));
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15ded0);

    // set2DSpriteC4(sceVif1Packet *, const CRect<i> &, spRGBA *, spRGBA *, spRGBA *, spRGBA *): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x15e120, "set2DSpriteC4__FP13sceVif1PacketRC8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA", void, set2DSpriteC4, (int vif1Packet, Pointer<IntRect> intRect, Pointer<SpriteRgba> spriteRgba, Pointer<SpriteRgba> spriteRgba2, Pointer<SpriteRgba> spriteRgba3, Pointer<SpriteRgba> spriteRgba4))
    {
        Frame<0x90> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x78);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x80);
        Pointer<uint64_t> values(frame + 0x80);
        Pointer<Float> value(frame + 0x8c);
        *value = 1.0f;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, 97);
        sceVif1PkAddGsAD(vif1Packet, 0, 76);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba->alpha) << 24) | ((uint64_t(spriteRgba->blue) << 16) | (uint64_t(spriteRgba->red) | (uint64_t(spriteRgba->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t((intRect->y << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba2->alpha) << 24) | ((uint64_t(spriteRgba2->blue) << 16) | (uint64_t(spriteRgba2->red) | (uint64_t(spriteRgba2->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, (uint64_t((intRect->y << 3) + 30976) << 16) | uint64_t(((intRect->x + intRect->w) << 4) + 27647));
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba3->alpha) << 24) | ((uint64_t(spriteRgba3->blue) << 16) | (uint64_t(spriteRgba3->red) | (uint64_t(spriteRgba3->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((intRect->x << 4) + 27648) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | ((uint64_t(spriteRgba4->alpha) << 24) | ((uint64_t(spriteRgba4->blue) << 16) | (uint64_t(spriteRgba4->red) | (uint64_t(spriteRgba4->green) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((intRect->x + intRect->w) << 4) + 27647) | (uint64_t(((intRect->y + intRect->h) << 3) + 30976) << 16));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15e120);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, int, int, float): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, cosf, sinf, fptosi, __fixunssfdi
    // and others.
    DC_FUNCTION(0x15e540, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iif", void, set2DSprite5, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int a4, int a5, Float titleSpin))
    {
        Frame<0x100> frame;
        Pointer<uint32_t> values(frame + 0xc0);
        Pointer<uint32_t> values2(frame + 0xd0);
        Pointer<GsTestFields> gsTestFields(frame + 0xe8);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xf0);
        Pointer<uint64_t> values3(frame + 0xf0);
        Pointer<Float> value(frame + 0xfc);
        if (texture)
        {
            *value = 1.0f;
            sceVif1PkCnt(vif1Packet, 0);
            sceVif1PkOpenDirectCode(vif1Packet, 0);
            sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
            sceVif1PkAddGsAD(vif1Packet, 20, (uint64_t(int(*linear)) << 5) | 65);
            sceVif1PkAddGsAD(vif1Packet, 0, 468);
            copyBytes(gsTestFields, mgPixelTest, 8);
            gsTestFields->alphaTest &= -2;
            *gsTestFields.as<uint16_t>() &= -4081;
            gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
            gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
            gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
            sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
            copyBytes(values3, mgZBuffer, 8);
            gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
            Float f = Float(0 - a4);
            values[2] = f.bits;
            values[0] = f.bits;
            int x = intRect->x;
            Float w = Float(x + intRect->w + 1 - (x + a4));
            values[3] = w.bits;
            values[1] = w.bits;
            Float f2 = Float(0 - a5);
            values2[1] = f2.bits;
            values2[0] = f2.bits;
            int y = intRect->y;
            Float h = Float(y + intRect->h + 1 - (y + a5));
            values2[3] = h.bits;
            values2[2] = h.bits;
            for (int i = 0; turn(i < 4); i++)
            {
                Float cosf2 = cosf(titleSpin);
                Float f3 = asFloat(values2[i]);
                Float sinf2 = sinf(titleSpin);
                Float f4 = asFloat(values[i]);
                Float cosf3 = f4 * cosf(titleSpin);
                Float sinf3 = cosf3 - f3 * sinf(titleSpin);
                int n = fptosi(f3 * cosf2 + f4 * sinf2);
                values[i] = Float(((n + intRect->x) << 4) + 27648).bits;
                int n2 = fptosi(sinf3);
                values2[i] = Float(((n2 + intRect->y) << 3) + 30976).bits;
            }
            sceVif1PkAddGsAD(vif1Packet, 78, values3[0]);
            sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | 0x80808080);
            sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
            int game_fixunssfdi2 = game_fixunssfdi(asFloat(values[0]));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi2) | (uint64_t(game_fixunssfdi(asFloat(values2[0]))) << 16));
            sceVif1PkAddGsAD(vif1Packet, 3, (uint64_t(intRect2->y << 4) << 16) | uint64_t((intRect2->x + intRect->w) << 4));
            int game_fixunssfdi3 = game_fixunssfdi(asFloat(values[1]));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi3) | (uint64_t(game_fixunssfdi(asFloat(values2[1]))) << 16));
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
            int game_fixunssfdi4 = game_fixunssfdi(asFloat(values[2]));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi4) | (uint64_t(game_fixunssfdi(asFloat(values2[2]))) << 16));
            sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
            int game_fixunssfdi5 = game_fixunssfdi(asFloat(values[3]));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi5) | (uint64_t(game_fixunssfdi(asFloat(values2[3]))) << 16));
            sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
            sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
            sceVif1PkCloseGifTag(vif1Packet);
            sceVif1PkCloseDirectCode(vif1Packet);
        }
    }
    DC_REPLACED(0x15e540);

    // set2DSpriteRot(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, int, int, float, unsigned char,
    // unsigned char, unsigned char, unsigned char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sinf, cosf, fptosi, __fixunssfdi and others.
    DC_FUNCTION(0x15ead0, "set2DSpriteRot__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iifUcUcUcUc", void, set2DSpriteRot2, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int pivotX, int pivotY, Float angle2, int red, int green, int blue, int alpha))
    {
        Frame<0x100> frame;
        Pointer<uint32_t> values(frame + 0xc0);
        Pointer<uint32_t> values2(frame + 0xd0);
        Pointer<GsTestFields> gsTestFields(frame + 0xe8);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xf0);
        Pointer<uint64_t> values3(frame + 0xf0);
        Pointer<Float> value(frame + 0xfc);
        *value = 1.0f;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, (uint64_t(int(*linear)) << 5) | 65);
        sceVif1PkAddGsAD(vif1Packet, 0, 468);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values3, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        Float f = Float((0 - pivotX) << 4);
        values[2] = f.bits;
        values[0] = f.bits;
        Float w = Float(((intRect->w - pivotX) << 4) - 1);
        values[3] = w.bits;
        values[1] = w.bits;
        Float f2 = Float((0 - pivotY) << 4);
        values2[1] = f2.bits;
        values2[0] = f2.bits;
        Float h = Float(((intRect->h - pivotY) << 4) - 1);
        values2[3] = h.bits;
        values2[2] = h.bits;
        for (int i = 0; turn(i < 4); i++)
        {
            Float sinf2 = sinf(angle2);
            Float f3 = asFloat(values2[i]);
            Float cosf2 = cosf(angle2);
            Float f4 = asFloat(values[i]);
            Float sinf3 = -f4 * sinf(angle2);
            Float cosf3 = sinf3 + f3 * cosf(angle2);
            int n = fptosi(-f3 * sinf2 - f4 * cosf2);
            values[i] = Float(n + (intRect->x << 4) + 27648).bits;
            values2[i] = Float(fptosi(0.5f * cosf3) + (intRect->y << 3) + 30976).bits;
        }
        sceVif1PkAddGsAD(vif1Packet, 78, values3[0]);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(value->bits) << 32) | ((uint64_t(uint8_t(alpha)) << 24) | ((uint64_t(uint8_t(blue)) << 16) | (uint64_t(red & 255) | (uint64_t(green & 255) << 8)))));
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
        int game_fixunssfdi2 = game_fixunssfdi(asFloat(values[0]));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi2) | (uint64_t(game_fixunssfdi(asFloat(values2[0]))) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, (uint64_t(intRect2->y << 4) << 16) | uint64_t((intRect2->x + intRect->w) << 4));
        int game_fixunssfdi3 = game_fixunssfdi(asFloat(values[1]));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi3) | (uint64_t(game_fixunssfdi(asFloat(values2[1]))) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
        int game_fixunssfdi4 = game_fixunssfdi(asFloat(values[2]));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi4) | (uint64_t(game_fixunssfdi(asFloat(values2[2]))) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
        int game_fixunssfdi5 = game_fixunssfdi(asFloat(values[3]));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi5) | (uint64_t(game_fixunssfdi(asFloat(values2[3]))) << 16));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x15ead0);

    // set2DSpriteRot(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, int, int, float, unsigned char):
    // it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, cosf, sinf, fptosi,
    // __fixunssfdi and others.
    DC_FUNCTION(0x1831d0, "set2DSpriteRot__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iifUc", void, set2DSpriteRot, (int vif1Packet, Pointer<CTexture> texture, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int a4, int a5, Float editNowTime, int a7))
    {
        Frame<0x100> frame;
        Pointer<uint32_t> values(frame + 0xc0);
        Pointer<uint32_t> values2(frame + 0xd0);
        Pointer<GsTestFields> gsTestFields(frame + 0xe8);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xf0);
        Pointer<uint64_t> values3(frame + 0xf0);
        Pointer<Float> value(frame + 0xfc);
        *value = 1.0f;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 20, 65);
        sceVif1PkAddGsAD(vif1Packet, 0, 468);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values3, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        Float f = Float((0 - a4) << 4);
        values[2] = f.bits;
        values[0] = f.bits;
        Float w = Float(((intRect->w - a4) << 4) - 1);
        values[3] = w.bits;
        values[1] = w.bits;
        Float f2 = Float((0 - a5) << 4);
        values2[1] = f2.bits;
        values2[0] = f2.bits;
        Float h = Float(((intRect->h - a5) << 4) - 1);
        values2[3] = h.bits;
        values2[2] = h.bits;
        for (int i = 0; turn(i < 4); i++)
        {
            Float cosf2 = cosf(editNowTime);
            Float f3 = asFloat(values2[i]);
            Float sinf2 = sinf(editNowTime);
            Float f4 = asFloat(values[i]);
            Float cosf3 = f4 * cosf(editNowTime);
            Float sinf3 = cosf3 - f3 * sinf(editNowTime);
            int n = fptosi(f3 * cosf2 + f4 * sinf2);
            values[i] = Float(n + (intRect->x << 4) + 27648).bits;
            values2[i] = Float(fptosi(0.5f * sinf3) + (intRect->y << 3) + 30976).bits;
        }
        sceVif1PkAddGsAD(vif1Packet, 78, values3[0]);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(a7 & 255) << 24) | 0x808080 | (uint64_t(value->bits) << 32));
        sceVif1PkAddGsAD(vif1Packet, 6, texture->tex0);
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t(intRect2->y << 4) << 16));
        int game_fixunssfdi2 = game_fixunssfdi(asFloat(values[0]));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi2) | (uint64_t(game_fixunssfdi(asFloat(values2[0]))) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, (uint64_t(intRect2->y << 4) << 16) | uint64_t((intRect2->x + intRect->w) << 4));
        int game_fixunssfdi3 = game_fixunssfdi(asFloat(values[1]));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi3) | (uint64_t(game_fixunssfdi(asFloat(values2[1]))) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(intRect2->x << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
        int game_fixunssfdi4 = game_fixunssfdi(asFloat(values[2]));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi4) | (uint64_t(game_fixunssfdi(asFloat(values2[2]))) << 16));
        sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((intRect2->x + intRect2->w) << 4) | (uint64_t((intRect2->y + intRect2->h) << 4) << 16));
        int game_fixunssfdi5 = game_fixunssfdi(asFloat(values[3]));
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(game_fixunssfdi5) | (uint64_t(game_fixunssfdi(asFloat(values2[3]))) << 16));
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x1831d0);
}
