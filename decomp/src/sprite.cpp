// The sprite layer of the game's graphics library: 2D sprites (plain, cut from a texture rectangle, tinted, with four
// corner colours, rotated), 3D sprites with and without fog, flat-coloured quads, the CLUT upload and the alpha-blend
// setting, each written as GS packets into a VIF1 packet. The port draws them natively (its own overrides: these are
// DC_REPLACED where it does); the original's code all the same.
#include "dc/decomp/ps2float.h"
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
    DC_ROUTINE(0x14c220, "set2DSprite_Start__FP13sceVif1PacketP8CTexture", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14c248: goto L14c248;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (r[16].ud[0] != 0)
        {
            if (call.callGuest(8, 0x120c28, 0x14c248)) // sceVif1PkTerminate
                return;
        L14c248:
            r[3].ud[0] = sx(DC_FIELD(Vif1Packet, current, call.ram, r[17].uw[0]));
            gpWord(call, -0x7244) = r[3].uw[0];
            r[3].ud[0] = sx(gpWord(call, -0x7244));
            gpWord(call, -0x7240) = r[3].uw[0];
            r[5].ud[0] = sx(gpWord(call, -0x7240));
            gpWord(call, -0x723c) = r[5].uw[0];
            r[4].ud[0] = 0x10000000;
            r[3].ud[0] = r[4].ud[0] | 0x5;
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = 0;
            word(call, r[5].uw[0] + 0x8) = 0;
            r[3].ud[0] = 0x50000000;
            r[3].ud[0] = r[3].ud[0] | 0x5;
            word(call, r[5].uw[0] + 0xc) = r[3].uw[0];
            r[3].ud[0] = 0x8004;
            word(call, r[5].uw[0] + 0x10) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x14) = r[4].uw[0];
            r[3].ud[0] = 0xe;
            word(call, r[5].uw[0] + 0x18) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x1c) = 0;
            r[6].ud[0] = sx(r[5].uw[0] + 0x20);
            dword(call, r[5].uw[0] + 0x20) = 0;
            r[3].ud[0] = 0x3f;
            dword(call, r[5].uw[0] + 0x28) = r[3].ud[0];
            r[3].ud[0] = sx(gpWord(call, -0x7248));
            r[3].ud[0] = r[3].ud[0] << 5;
            r[3].ud[0] = r[3].ud[0] | 0x41;
            dword(call, r[5].uw[0] + 0x30) = r[3].ud[0];
            r[3].ud[0] = 0x14;
            dword(call, r[5].uw[0] + 0x38) = r[3].ud[0];
            r[3].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]);
            dword(call, r[5].uw[0] + 0x40) = r[3].ud[0];
            r[3].ud[0] = 6;
            dword(call, r[5].uw[0] + 0x48) = r[3].ud[0];
            r[3].ud[0] = 0x1d6;
            dword(call, r[5].uw[0] + 0x50) = r[3].ud[0];
            dword(call, r[5].uw[0] + 0x58) = 0;
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[3].ud[0] = dword(call, call.gpRelative(-0x7418));
            dword(call, r[4].uw[0]) = r[3].ud[0];
            r[7].ud[0] = byte(call, call.sp() + 0x30);
            r[8].ud[0] = 0 & 0x1;
            r[3].ud[0] = sx(0xfffffffe);
            r[7].ud[0] = r[7].ud[0] & r[3].ud[0];
            r[7].ud[0] = r[7].ud[0] | r[8].ud[0];
            byte(call, call.sp() + 0x30) = static_cast<uint8_t>(r[7].uw[0]);
            r[9].ud[0] = half(call, call.sp() + 0x30);
            r[7].ud[0] = 0 & 0xff;
            r[8].ud[0] = sx(r[7].uw[0] << 4);
            r[7].ud[0] = sx(0xfffff00f);
            r[7].ud[0] = r[9].ud[0] & r[7].ud[0];
            r[7].ud[0] = r[7].ud[0] | r[8].ud[0];
            half(call, call.sp() + 0x30) = static_cast<uint16_t>(r[7].uw[0]);
            r[8].ud[0] = byte(call, call.sp() + 0x30);
            r[10].ud[0] = 0 + 0x2;
            r[7].ud[0] = sx(0xfffffff1);
            r[7].ud[0] = r[8].ud[0] & r[7].ud[0];
            r[7].ud[0] = r[7].ud[0] | r[10].ud[0];
            byte(call, call.sp() + 0x30) = static_cast<uint8_t>(r[7].uw[0]);
            r[11].ud[0] = sx(call.sp() + 0x32);
            r[7].ud[0] = byte(call, r[11].uw[0]);
            r[9].ud[0] = 0 + 0x1;
            r[7].ud[0] = r[7].ud[0] & r[3].ud[0];
            r[7].ud[0] = r[7].ud[0] | r[9].ud[0];
            byte(call, r[11].uw[0]) = static_cast<uint8_t>(r[7].uw[0]);
            r[8].ud[0] = byte(call, r[11].uw[0]);
            r[7].ud[0] = sx(0xfffffff9);
            r[7].ud[0] = r[8].ud[0] & r[7].ud[0];
            r[7].ud[0] = r[7].ud[0] | r[10].ud[0];
            byte(call, r[11].uw[0]) = static_cast<uint8_t>(r[7].uw[0]);
            r[4].ud[0] = dword(call, r[4].uw[0]);
            dword(call, r[5].uw[0] + 0x60) = r[4].ud[0];
            r[4].ud[0] = 0x47;
            dword(call, r[5].uw[0] + 0x68) = r[4].ud[0];
            r[7].ud[0] = sx(call.sp() + 0x38);
            r[4].ud[0] = dword(call, call.gpRelative(-0x7410));
            dword(call, r[7].uw[0]) = r[4].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x3c);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[9].ud[0];
            byte(call, call.sp() + 0x3c) = static_cast<uint8_t>(r[3].uw[0]);
            r[3].ud[0] = dword(call, r[7].uw[0]);
            dword(call, r[5].uw[0] + 0x70) = r[3].ud[0];
            r[3].ud[0] = 0x4e;
            dword(call, r[5].uw[0] + 0x78) = r[3].ud[0];
            r[3].ud[0] = sx(r[6].uw[0] + 0x60);
            gpWord(call, -0x7240) = r[3].uw[0];
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x14c220, 0x14c248);
    DC_REPLACED(0x14c220);

    // set2DSprite_Core(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char, unsigned char,
    // unsigned char, unsigned char): a leaf (no calls).
    DC_ROUTINE(0x14c3c0, "set2DSprite_Core__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[5].ud[0] != 0)
        {
            r[5].ud[0] = sx(gpWord(call, -0x7240));
            r[4].ud[0] = r[8].ud[0] & 0xff;
            r[3].ud[0] = r[9].ud[0] & 0xff;
            r[3].ud[0] = r[3].ud[0] << 8;
            r[4].ud[0] = r[4].ud[0] | r[3].ud[0];
            r[3].ud[0] = r[10].ud[0] & 0xff;
            r[3].ud[0] = r[3].ud[0] << 16;
            r[4].ud[0] = r[3].ud[0] | r[4].ud[0];
            r[3].ud[0] = r[11].ud[0] & 0xff;
            r[3].ud[0] = r[3].ud[0] << 24;
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            dword(call, r[5].uw[0]) = r[3].ud[0];
            r[3].ud[0] = 1;
            dword(call, r[5].uw[0] + 0x8) = r[3].ud[0];
            r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[4].ud[0] = r[3].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[7].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
            r[4].ud[0] = 3;
            dword(call, r[5].uw[0] + 0x18) = r[4].ud[0];
            r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + 0x7900);
            r[3].ud[0] = r[3].ud[0] << 32;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
            r[8].ud[0] = r[3].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + 0x6c00);
            r[3].ud[0] = r[3].ud[0] << 32;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
            r[3].ud[0] = r[3].ud[0] | r[8].ud[0];
            dword(call, r[5].uw[0] + 0x20) = r[3].ud[0];
            r[3].ud[0] = 4;
            dword(call, r[5].uw[0] + 0x28) = r[3].ud[0];
            r[9].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
            r[8].ud[0] = sx(word(call, r[7].uw[0] + 0xc));
            r[8].ud[0] = sx(r[9].uw[0] + r[8].uw[0]);
            r[8].ud[0] = sx(r[8].uw[0] << 4);
            r[9].ud[0] = r[8].ud[0] << 16;
            r[8].ud[0] = sx(word(call, r[7].uw[0]));
            r[7].ud[0] = sx(word(call, r[7].uw[0] + 0x8));
            r[7].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
            r[7].ud[0] = sx(r[7].uw[0] << 4);
            r[7].ud[0] = r[7].ud[0] | r[9].ud[0];
            dword(call, r[5].uw[0] + 0x30) = r[7].ud[0];
            dword(call, r[5].uw[0] + 0x38) = r[4].ud[0];
            r[7].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[4].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
            r[4].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] << 3);
            r[4].ud[0] = sx(r[4].uw[0] + 0x7900);
            r[4].ud[0] = r[4].ud[0] << 32;
            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
            r[8].ud[0] = r[4].ud[0] << 16;
            r[7].ud[0] = sx(word(call, r[6].uw[0]));
            r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
            r[4].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] << 4);
            r[4].ud[0] = sx(r[4].uw[0] + 0x6bff);
            r[4].ud[0] = r[4].ud[0] << 32;
            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
            r[4].ud[0] = r[4].ud[0] | r[8].ud[0];
            dword(call, r[5].uw[0] + 0x40) = r[4].ud[0];
            dword(call, r[5].uw[0] + 0x48) = r[3].ud[0];
            r[3].ud[0] = sx(r[5].uw[0] + 0x50);
            gpWord(call, -0x7240) = r[3].uw[0];
        }
        return;
    }
    DC_REPLACED(0x14c3c0);

    // set2DSprite_End(sceVif1Packet *, CTexture *): it calls sceVif1PkReserve.
    DC_ROUTINE(0x14c4f0, "set2DSprite_End__FP13sceVif1PacketP8CTexture", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x14c584: goto L14c584;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(gpWord(call, -0x7240));
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[2].ud[0] = dword(call, r[2].uw[0]);
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[2].ud[0] = 0x47;
        dword(call, r[3].uw[0] + 0x8) = r[2].ud[0];
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[2].ud[0] = dword(call, r[2].uw[0]);
        dword(call, r[3].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = 0x4e;
        dword(call, r[3].uw[0] + 0x18) = r[2].ud[0];
        r[2].ud[0] = sx(r[3].uw[0] + 0x20);
        gpWord(call, -0x7240) = r[2].uw[0];
        r[5].ud[0] = sx(gpWord(call, -0x723c));
        r[3].ud[0] = sx(gpWord(call, -0x7240));
        r[2].ud[0] = sx(gpWord(call, -0x7244));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[3].ud[0] = sx(r[2].uw[0] - 0x1);
        r[2].ud[0] = 0x10000000;
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        word(call, r[5].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x50000000;
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        word(call, r[5].uw[0] + 0xc) = r[2].uw[0];
        r[2].ud[0] = sx(r[3].uw[0] - 0x1);
        r[2].ud[0] = r[2].ud[0] | 0x8000;
        word(call, r[5].uw[0] + 0x10) = r[2].uw[0];
        r[3].ud[0] = sx(gpWord(call, -0x7240));
        r[2].ud[0] = sx(gpWord(call, -0x7244));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[5].ud[0] = sx(r[2].uw[0] << 2);
        if (call.callGuest(8, 0x120f78, 0x14c584)) // sceVif1PkReserve
            return;
    L14c584:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x14c4f0, 0x14c584);
    DC_REPLACED(0x14c4f0);

    // SetClut(...): it calls sceVif1PkRefLoadImage.
    DC_ROUTINE(0x14c5a0, "SetClut__FP13sceVif1PacketP8CTextureP1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x14c5f0: goto L14c5f0;
        default: break;
        }
        call.open(0x30, saves);
        r[8] = r[6];
        r[3].ud[0] = sx(call.sp() + 0x28);
        r[2].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[5].uw[0]);
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[2].ud[0] = 0x10;
        dword(call, call.sp()) = r[2].ud[0];
        dword(call, call.sp() + 0x8) = r[2].ud[0];
        r[2].ud[0] = dword(call, call.sp() + 0x28);
        r[2].ud[0] = r[2].ud[0] << 13;
        r[2].ud[0] = r[2].ud[0] >> 50;
        r[5].ud[0] = r[2].ud[0] & 0xffff;
        r[6] = {};
        r[7].ud[0] = 1;
        r[9].ud[0] = 0x40;
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x121058, 0x14c5f0)) // sceVif1PkRefLoadImage
            return;
    L14c5f0:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x14c5a0, 0x14c5f0);
    DC_REPLACED(0x14c5a0);

    // Myset2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char, unsigned char,
    // unsigned char, unsigned char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x14cd80, "Myset2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x14cddc: goto L14cddc;
        case 0x14cdec: goto L14cdec;
        case 0x14ce04: goto L14ce04;
        case 0x14ce18: goto L14ce18;
        case 0x14ce2c: goto L14ce2c;
        case 0x14ce4c: goto L14ce4c;
        case 0x14ce94: goto L14ce94;
        case 0x14cea8: goto L14cea8;
        case 0x14ced0: goto L14ced0;
        case 0x14cf10: goto L14cf10;
        case 0x14cf48: goto L14cf48;
        case 0x14cf98: goto L14cf98;
        case 0x14cfa4: goto L14cfa4;
        case 0x14cfb0: goto L14cfb0;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        r[22] = r[10];
        r[23] = r[11];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x14cddc)) // sceVif1PkCnt
            return;
    L14cddc:
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x14cdec)) // sceVif1PkOpenDirectCode
            return;
    L14cdec:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[21];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x14ce04)) // sceVif1PkOpenGifTag
            return;
    L14ce04:
        r[4] = r[21];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = 0x61;
        if (call.callGuest(8, 0x121028, 0x14ce18)) // sceVif1PkAddGsAD
            return;
    L14ce18:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x1d6;
        if (call.callGuest(8, 0x121028, 0x14ce2c)) // sceVif1PkAddGsAD
            return;
    L14ce2c:
        r[3].ud[0] = sx(call.sp() + 0x90);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[3].uw[0]);
        if (call.callGuest(8, 0x121028, 0x14ce4c)) // sceVif1PkAddGsAD
            return;
    L14ce4c:
        r[3].ud[0] = r[17].ud[0] & 0xff;
        r[2].ud[0] = r[16].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] << 8;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[22].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[23].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0x9c);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x14ce94)) // sceVif1PkAddGsAD
            return;
    L14ce94:
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x121028, 0x14cea8)) // sceVif1PkAddGsAD
            return;
    L14cea8:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x14ced0)) // sceVif1PkAddGsAD
            return;
    L14ced0:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x14cf10)) // sceVif1PkAddGsAD
            return;
    L14cf10:
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x14cf48)) // sceVif1PkAddGsAD
            return;
    L14cf48:
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x14cf98)) // sceVif1PkAddGsAD
            return;
    L14cf98:
        r[4] = r[21];
        if (call.callGuest(8, 0x120ed8, 0x14cfa4)) // sceVif1PkCloseGifTag
            return;
    L14cfa4:
        r[4] = r[21];
        if (call.callGuest(8, 0x120e90, 0x14cfb0)) // sceVif1PkCloseDirectCode
            return;
    L14cfb0:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x14cd80, 0x14cddc, 0x14cdec, 0x14ce04, 0x14ce18, 0x14ce2c, 0x14ce4c, 0x14ce94, 0x14cea8, 0x14ced0,
               0x14cf10, 0x14cf48, 0x14cf98, 0x14cfa4, 0x14cfb0);
    DC_REPLACED(0x14cd80);

    // setAlphaFlag(sceVif1Packet *, sceGsAlpha *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15bc20, "setAlphaFlag__FP13sceVif1PacketP10sceGsAlpha", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15bc94: goto L15bc94;
        case 0x15bca4: goto L15bca4;
        case 0x15bcb8: goto L15bcb8;
        case 0x15bccc: goto L15bccc;
        case 0x15bcd8: goto L15bcd8;
        case 0x15bce4: goto L15bce4;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = sx(call.sp() + 0x30);
        sq(call.ram, r[2].uw[0], &r[0]); // the zero register
        r[5].ud[0] = byte(call, call.sp() + 0x31);
        r[3].ud[0] = 0 + 0x80;
        r[2].ud[0] = sx(0xffffff7f);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x31) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x37);
        r[3].ud[0] = 0 + 0x10;
        r[2].ud[0] = sx(0xffffff0f);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x37) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x38);
        r[3].ud[0] = 0 + 0xe;
        r[2].ud[0] = sx(0xfffffff0);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x38) = static_cast<uint8_t>(r[2].uw[0]);
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x15bc94)) // sceVif1PkCnt
            return;
    L15bc94:
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x15bca4)) // sceVif1PkOpenDirectCode
            return;
    L15bca4:
        r[2].ud[0] = sx(call.sp() + 0x30);
        r[4] = r[17];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x15bcb8)) // sceVif1PkOpenGifTag
            return;
    L15bcb8:
        r[4] = r[17];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = DC_FIELD(GsAlphaReg, value, call.ram, r[16].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15bccc)) // sceVif1PkAddGsAD
            return;
    L15bccc:
        r[4] = r[17];
        if (call.callGuest(8, 0x120ed8, 0x15bcd8)) // sceVif1PkCloseGifTag
            return;
    L15bcd8:
        r[4] = r[17];
        if (call.callGuest(8, 0x120e90, 0x15bce4)) // sceVif1PkCloseDirectCode
            return;
    L15bce4:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x15bc20, 0x15bc94, 0x15bca4, 0x15bcb8, 0x15bccc, 0x15bcd8, 0x15bce4);
    DC_REPLACED(0x15bc20);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int, int): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15bd00, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>ii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15bd4c: goto L15bd4c;
        case 0x15bd5c: goto L15bd5c;
        case 0x15bd74: goto L15bd74;
        case 0x15bd90: goto L15bd90;
        case 0x15bda4: goto L15bda4;
        case 0x15be3c: goto L15be3c;
        case 0x15be74: goto L15be74;
        case 0x15bea0: goto L15bea0;
        case 0x15beb4: goto L15beb4;
        case 0x15bed4: goto L15bed4;
        case 0x15bf14: goto L15bf14;
        case 0x15bf44: goto L15bf44;
        case 0x15bf94: goto L15bf94;
        case 0x15bfac: goto L15bfac;
        case 0x15bfc4: goto L15bfc4;
        case 0x15bfd0: goto L15bfd0;
        case 0x15bfdc: goto L15bfdc;
        default: break;
        }
        call.open(0x80, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        if (r[19].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x7c) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15bd4c)) // sceVif1PkCnt
                return;
        L15bd4c:
            r[4] = r[20];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15bd5c)) // sceVif1PkOpenDirectCode
                return;
        L15bd5c:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[20];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15bd74)) // sceVif1PkOpenGifTag
                return;
        L15bd74:
            r[2].ud[0] = sx(gpWord(call, -0x7908));
            r[2].ud[0] = r[2].ud[0] << 5;
            r[6].ud[0] = r[2].ud[0] | 0x41;
            r[4] = r[20];
            r[5].ud[0] = 0x14;
            if (call.callGuest(8, 0x121028, 0x15bd90)) // sceVif1PkAddGsAD
                return;
        L15bd90:
            r[4] = r[20];
            r[5] = {};
            r[6].ud[0] = 0x156;
            if (call.callGuest(8, 0x121028, 0x15bda4)) // sceVif1PkAddGsAD
                return;
        L15bda4:
            r[2].ud[0] = sx(call.sp() + 0x68);
            r[3].ud[0] = dword(call, call.gpRelative(-0x7418));
            dword(call, r[2].uw[0]) = r[3].ud[0];
            r[3].ud[0] = byte(call, call.sp() + 0x68);
            r[4].ud[0] = 0 & 0x1;
            r[6].ud[0] = sx(0xfffffffe);
            r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0x68) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = half(call, call.sp() + 0x68);
            r[3].ud[0] = 0 & 0xff;
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(0xfffff00f);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            half(call, call.sp() + 0x68) = static_cast<uint16_t>(r[3].uw[0]);
            r[4].ud[0] = byte(call, call.sp() + 0x68);
            r[5].ud[0] = 0 + 0x2;
            r[3].ud[0] = sx(0xfffffff1);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
            byte(call, call.sp() + 0x68) = static_cast<uint8_t>(r[3].uw[0]);
            r[7].ud[0] = sx(call.sp() + 0x6a);
            r[3].ud[0] = byte(call, r[7].uw[0]);
            r[4].ud[0] = 0 + 0x1;
            r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[4].ud[0] = byte(call, r[7].uw[0]);
            r[3].ud[0] = sx(0xfffffff9);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[4] = r[20];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15be3c)) // sceVif1PkAddGsAD
                return;
        L15be3c:
            r[6].ud[0] = sx(call.sp() + 0x70);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x74);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x74) = static_cast<uint8_t>(r[2].uw[0]);
            r[4] = r[20];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[6].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15be74)) // sceVif1PkAddGsAD
                return;
        L15be74:
            r[2].ud[0] = sx(call.sp() + 0x7c);
            r[2].ud[0] = word(call, r[2].uw[0]);
            r[3].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = 0x8080;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] | 0x8080;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x121028, 0x15bea0)) // sceVif1PkAddGsAD
                return;
        L15bea0:
            r[4] = r[20];
            r[5].ud[0] = 6;
            r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[19].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15beb4)) // sceVif1PkAddGsAD
                return;
        L15beb4:
            r[3].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15bed4)) // sceVif1PkAddGsAD
                return;
        L15bed4:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15bf14)) // sceVif1PkAddGsAD
                return;
        L15bf14:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15bf44)) // sceVif1PkAddGsAD
                return;
        L15bf44:
            r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[18].uw[0]));
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15bf94)) // sceVif1PkAddGsAD
                return;
        L15bf94:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[20];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15bfac)) // sceVif1PkAddGsAD
                return;
        L15bfac:
            r[2].ud[0] = sx(call.gpRelative(-0x7410));
            r[4] = r[20];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15bfc4)) // sceVif1PkAddGsAD
                return;
        L15bfc4:
            r[4] = r[20];
            if (call.callGuest(8, 0x120ed8, 0x15bfd0)) // sceVif1PkCloseGifTag
                return;
        L15bfd0:
            r[4] = r[20];
            if (call.callGuest(8, 0x120e90, 0x15bfdc)) // sceVif1PkCloseDirectCode
                return;
        }
    L15bfdc:
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x15bd00, 0x15bd4c, 0x15bd5c, 0x15bd74, 0x15bd90, 0x15bda4, 0x15be3c, 0x15be74, 0x15bea0, 0x15beb4,
               0x15bed4, 0x15bf14, 0x15bf44, 0x15bf94, 0x15bfac, 0x15bfc4, 0x15bfd0, 0x15bfdc);
    DC_REPLACED(0x15bd00);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15c000, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x15c044: goto L15c044;
        case 0x15c054: goto L15c054;
        case 0x15c06c: goto L15c06c;
        case 0x15c088: goto L15c088;
        case 0x15c09c: goto L15c09c;
        case 0x15c134: goto L15c134;
        case 0x15c16c: goto L15c16c;
        case 0x15c198: goto L15c198;
        case 0x15c1ac: goto L15c1ac;
        case 0x15c1d4: goto L15c1d4;
        case 0x15c214: goto L15c214;
        case 0x15c24c: goto L15c24c;
        case 0x15c29c: goto L15c29c;
        case 0x15c2b4: goto L15c2b4;
        case 0x15c2cc: goto L15c2cc;
        case 0x15c2d8: goto L15c2d8;
        case 0x15c2e4: goto L15c2e4;
        default: break;
        }
        call.open(0x70, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        if (r[18].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x6c) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15c044)) // sceVif1PkCnt
                return;
        L15c044:
            r[4] = r[19];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15c054)) // sceVif1PkOpenDirectCode
                return;
        L15c054:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[19];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15c06c)) // sceVif1PkOpenGifTag
                return;
        L15c06c:
            r[2].ud[0] = sx(gpWord(call, -0x7908));
            r[2].ud[0] = r[2].ud[0] << 5;
            r[6].ud[0] = r[2].ud[0] | 0x41;
            r[4] = r[19];
            r[5].ud[0] = 0x14;
            if (call.callGuest(8, 0x121028, 0x15c088)) // sceVif1PkAddGsAD
                return;
        L15c088:
            r[4] = r[19];
            r[5] = {};
            r[6].ud[0] = 0x1d6;
            if (call.callGuest(8, 0x121028, 0x15c09c)) // sceVif1PkAddGsAD
                return;
        L15c09c:
            r[2].ud[0] = sx(call.sp() + 0x58);
            r[3].ud[0] = dword(call, call.gpRelative(-0x7418));
            dword(call, r[2].uw[0]) = r[3].ud[0];
            r[3].ud[0] = byte(call, call.sp() + 0x58);
            r[4].ud[0] = 0 & 0x1;
            r[6].ud[0] = sx(0xfffffffe);
            r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0x58) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = half(call, call.sp() + 0x58);
            r[3].ud[0] = 0 & 0xff;
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(0xfffff00f);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            half(call, call.sp() + 0x58) = static_cast<uint16_t>(r[3].uw[0]);
            r[4].ud[0] = byte(call, call.sp() + 0x58);
            r[5].ud[0] = 0 + 0x2;
            r[3].ud[0] = sx(0xfffffff1);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
            byte(call, call.sp() + 0x58) = static_cast<uint8_t>(r[3].uw[0]);
            r[7].ud[0] = sx(call.sp() + 0x5a);
            r[3].ud[0] = byte(call, r[7].uw[0]);
            r[4].ud[0] = 0 + 0x1;
            r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[4].ud[0] = byte(call, r[7].uw[0]);
            r[3].ud[0] = sx(0xfffffff9);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[4] = r[19];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c134)) // sceVif1PkAddGsAD
                return;
        L15c134:
            r[6].ud[0] = sx(call.sp() + 0x60);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x64);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x64) = static_cast<uint8_t>(r[2].uw[0]);
            r[4] = r[19];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[6].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c16c)) // sceVif1PkAddGsAD
                return;
        L15c16c:
            r[2].ud[0] = sx(call.sp() + 0x6c);
            r[2].ud[0] = word(call, r[2].uw[0]);
            r[3].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = 0x8080;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] | 0x8080;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x121028, 0x15c198)) // sceVif1PkAddGsAD
                return;
        L15c198:
            r[4] = r[19];
            r[5].ud[0] = 6;
            r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[18].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c1ac)) // sceVif1PkAddGsAD
                return;
        L15c1ac:
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15c1d4)) // sceVif1PkAddGsAD
                return;
        L15c1d4:
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15c214)) // sceVif1PkAddGsAD
                return;
        L15c214:
            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[16].uw[0]));
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15c24c)) // sceVif1PkAddGsAD
                return;
        L15c24c:
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[17].uw[0]));
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15c29c)) // sceVif1PkAddGsAD
                return;
        L15c29c:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[19];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c2b4)) // sceVif1PkAddGsAD
                return;
        L15c2b4:
            r[2].ud[0] = sx(call.gpRelative(-0x7410));
            r[4] = r[19];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c2cc)) // sceVif1PkAddGsAD
                return;
        L15c2cc:
            r[4] = r[19];
            if (call.callGuest(8, 0x120ed8, 0x15c2d8)) // sceVif1PkCloseGifTag
                return;
        L15c2d8:
            r[4] = r[19];
            if (call.callGuest(8, 0x120e90, 0x15c2e4)) // sceVif1PkCloseDirectCode
                return;
        }
    L15c2e4:
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x15c000, 0x15c044, 0x15c054, 0x15c06c, 0x15c088, 0x15c09c, 0x15c134, 0x15c16c, 0x15c198, 0x15c1ac,
               0x15c1d4, 0x15c214, 0x15c24c, 0x15c29c, 0x15c2b4, 0x15c2cc, 0x15c2d8, 0x15c2e4);
    DC_REPLACED(0x15c000);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15c310, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>Uc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15c35c: goto L15c35c;
        case 0x15c36c: goto L15c36c;
        case 0x15c384: goto L15c384;
        case 0x15c3a0: goto L15c3a0;
        case 0x15c3b4: goto L15c3b4;
        case 0x15c44c: goto L15c44c;
        case 0x15c484: goto L15c484;
        case 0x15c4b8: goto L15c4b8;
        case 0x15c4cc: goto L15c4cc;
        case 0x15c4f4: goto L15c4f4;
        case 0x15c534: goto L15c534;
        case 0x15c56c: goto L15c56c;
        case 0x15c5bc: goto L15c5bc;
        case 0x15c5d4: goto L15c5d4;
        case 0x15c5ec: goto L15c5ec;
        case 0x15c5f8: goto L15c5f8;
        case 0x15c604: goto L15c604;
        default: break;
        }
        call.open(0x80, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        if (r[19].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x7c) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15c35c)) // sceVif1PkCnt
                return;
        L15c35c:
            r[4] = r[20];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15c36c)) // sceVif1PkOpenDirectCode
                return;
        L15c36c:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[20];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15c384)) // sceVif1PkOpenGifTag
                return;
        L15c384:
            r[2].ud[0] = sx(gpWord(call, -0x7908));
            r[2].ud[0] = r[2].ud[0] << 5;
            r[6].ud[0] = r[2].ud[0] | 0x41;
            r[4] = r[20];
            r[5].ud[0] = 0x14;
            if (call.callGuest(8, 0x121028, 0x15c3a0)) // sceVif1PkAddGsAD
                return;
        L15c3a0:
            r[4] = r[20];
            r[5] = {};
            r[6].ud[0] = 0x1d6;
            if (call.callGuest(8, 0x121028, 0x15c3b4)) // sceVif1PkAddGsAD
                return;
        L15c3b4:
            r[2].ud[0] = sx(call.sp() + 0x68);
            r[3].ud[0] = dword(call, call.gpRelative(-0x7418));
            dword(call, r[2].uw[0]) = r[3].ud[0];
            r[3].ud[0] = byte(call, call.sp() + 0x68);
            r[4].ud[0] = 0 & 0x1;
            r[6].ud[0] = sx(0xfffffffe);
            r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0x68) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = half(call, call.sp() + 0x68);
            r[3].ud[0] = 0 & 0xff;
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(0xfffff00f);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            half(call, call.sp() + 0x68) = static_cast<uint16_t>(r[3].uw[0]);
            r[4].ud[0] = byte(call, call.sp() + 0x68);
            r[5].ud[0] = 0 + 0x2;
            r[3].ud[0] = sx(0xfffffff1);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
            byte(call, call.sp() + 0x68) = static_cast<uint8_t>(r[3].uw[0]);
            r[7].ud[0] = sx(call.sp() + 0x6a);
            r[3].ud[0] = byte(call, r[7].uw[0]);
            r[4].ud[0] = 0 + 0x1;
            r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[4].ud[0] = byte(call, r[7].uw[0]);
            r[3].ud[0] = sx(0xfffffff9);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[4] = r[20];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c44c)) // sceVif1PkAddGsAD
                return;
        L15c44c:
            r[6].ud[0] = sx(call.sp() + 0x70);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x74);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x74) = static_cast<uint8_t>(r[2].uw[0]);
            r[4] = r[20];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[6].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c484)) // sceVif1PkAddGsAD
                return;
        L15c484:
            r[2].ud[0] = r[16].ud[0] & 0xff;
            r[3].ud[0] = r[2].ud[0] << 24;
            r[2].ud[0] = 0x800000;
            r[2].ud[0] = r[2].ud[0] | 0x8080;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[2].ud[0] = sx(call.sp() + 0x7c);
            r[2].ud[0] = word(call, r[2].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x121028, 0x15c4b8)) // sceVif1PkAddGsAD
                return;
        L15c4b8:
            r[4] = r[20];
            r[5].ud[0] = 6;
            r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[19].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c4cc)) // sceVif1PkAddGsAD
                return;
        L15c4cc:
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15c4f4)) // sceVif1PkAddGsAD
                return;
        L15c4f4:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15c534)) // sceVif1PkAddGsAD
                return;
        L15c534:
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[17].uw[0]));
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15c56c)) // sceVif1PkAddGsAD
                return;
        L15c56c:
            r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[18].uw[0]));
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15c5bc)) // sceVif1PkAddGsAD
                return;
        L15c5bc:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[20];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c5d4)) // sceVif1PkAddGsAD
                return;
        L15c5d4:
            r[2].ud[0] = sx(call.gpRelative(-0x7410));
            r[4] = r[20];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c5ec)) // sceVif1PkAddGsAD
                return;
        L15c5ec:
            r[4] = r[20];
            if (call.callGuest(8, 0x120ed8, 0x15c5f8)) // sceVif1PkCloseGifTag
                return;
        L15c5f8:
            r[4] = r[20];
            if (call.callGuest(8, 0x120e90, 0x15c604)) // sceVif1PkCloseDirectCode
                return;
        }
    L15c604:
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x15c310, 0x15c35c, 0x15c36c, 0x15c384, 0x15c3a0, 0x15c3b4, 0x15c44c, 0x15c484, 0x15c4b8, 0x15c4cc,
               0x15c4f4, 0x15c534, 0x15c56c, 0x15c5bc, 0x15c5d4, 0x15c5ec, 0x15c5f8, 0x15c604);
    DC_REPLACED(0x15c310);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, unsigned char, unsigned char,
    // unsigned char, unsigned char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15c630, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x15c694: goto L15c694;
        case 0x15c6a4: goto L15c6a4;
        case 0x15c6bc: goto L15c6bc;
        case 0x15c6d8: goto L15c6d8;
        case 0x15c6ec: goto L15c6ec;
        case 0x15c784: goto L15c784;
        case 0x15c7bc: goto L15c7bc;
        case 0x15c804: goto L15c804;
        case 0x15c818: goto L15c818;
        case 0x15c840: goto L15c840;
        case 0x15c880: goto L15c880;
        case 0x15c8b8: goto L15c8b8;
        case 0x15c908: goto L15c908;
        case 0x15c920: goto L15c920;
        case 0x15c938: goto L15c938;
        case 0x15c944: goto L15c944;
        case 0x15c950: goto L15c950;
        default: break;
        }
        call.open(0xb0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        r[22] = r[10];
        r[23] = r[11];
        if (r[20].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0xac) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15c694)) // sceVif1PkCnt
                return;
        L15c694:
            r[4] = r[21];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15c6a4)) // sceVif1PkOpenDirectCode
                return;
        L15c6a4:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[21];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15c6bc)) // sceVif1PkOpenGifTag
                return;
        L15c6bc:
            r[2].ud[0] = sx(gpWord(call, -0x7908));
            r[2].ud[0] = r[2].ud[0] << 5;
            r[6].ud[0] = r[2].ud[0] | 0x41;
            r[4] = r[21];
            r[5].ud[0] = 0x14;
            if (call.callGuest(8, 0x121028, 0x15c6d8)) // sceVif1PkAddGsAD
                return;
        L15c6d8:
            r[4] = r[21];
            r[5] = {};
            r[6].ud[0] = 0x1d6;
            if (call.callGuest(8, 0x121028, 0x15c6ec)) // sceVif1PkAddGsAD
                return;
        L15c6ec:
            r[3].ud[0] = sx(call.sp() + 0x98);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x98);
            r[5].ud[0] = 0 & 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
            byte(call, call.sp() + 0x98) = static_cast<uint8_t>(r[4].uw[0]);
            r[6].ud[0] = half(call, call.sp() + 0x98);
            r[4].ud[0] = 0 & 0xff;
            r[5].ud[0] = sx(r[4].uw[0] << 4);
            r[4].ud[0] = sx(0xfffff00f);
            r[4].ud[0] = r[6].ud[0] & r[4].ud[0];
            r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
            half(call, call.sp() + 0x98) = static_cast<uint16_t>(r[4].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0x98);
            r[6].ud[0] = 0 + 0x2;
            r[4].ud[0] = sx(0xfffffff1);
            r[4].ud[0] = r[5].ud[0] & r[4].ud[0];
            r[4].ud[0] = r[4].ud[0] | r[6].ud[0];
            byte(call, call.sp() + 0x98) = static_cast<uint8_t>(r[4].uw[0]);
            r[7].ud[0] = sx(call.sp() + 0x9a);
            r[5].ud[0] = byte(call, r[7].uw[0]);
            r[4].ud[0] = 0 + 0x1;
            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = byte(call, r[7].uw[0]);
            r[2].ud[0] = sx(0xfffffff9);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[4] = r[21];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[3].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c784)) // sceVif1PkAddGsAD
                return;
        L15c784:
            r[6].ud[0] = sx(call.sp() + 0xa0);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0xa4);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0xa4) = static_cast<uint8_t>(r[2].uw[0]);
            r[4] = r[21];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[6].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c7bc)) // sceVif1PkAddGsAD
                return;
        L15c7bc:
            r[3].ud[0] = r[17].ud[0] & 0xff;
            r[2].ud[0] = r[16].ud[0] & 0xff;
            r[2].ud[0] = r[2].ud[0] << 8;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[2].ud[0] = r[22].ud[0] & 0xff;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = r[23].ud[0] & 0xff;
            r[2].ud[0] = r[2].ud[0] << 24;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(call.sp() + 0xac);
            r[2].ud[0] = word(call, r[2].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x121028, 0x15c804)) // sceVif1PkAddGsAD
                return;
        L15c804:
            r[4] = r[21];
            r[5].ud[0] = 6;
            r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[20].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c818)) // sceVif1PkAddGsAD
                return;
        L15c818:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15c840)) // sceVif1PkAddGsAD
                return;
        L15c840:
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15c880)) // sceVif1PkAddGsAD
                return;
        L15c880:
            r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[18].uw[0]));
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15c8b8)) // sceVif1PkAddGsAD
                return;
        L15c8b8:
            r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[19].uw[0]));
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15c908)) // sceVif1PkAddGsAD
                return;
        L15c908:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[21];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c920)) // sceVif1PkAddGsAD
                return;
        L15c920:
            r[2].ud[0] = sx(call.gpRelative(-0x7410));
            r[4] = r[21];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15c938)) // sceVif1PkAddGsAD
                return;
        L15c938:
            r[4] = r[21];
            if (call.callGuest(8, 0x120ed8, 0x15c944)) // sceVif1PkCloseGifTag
                return;
        L15c944:
            r[4] = r[21];
            if (call.callGuest(8, 0x120e90, 0x15c950)) // sceVif1PkCloseDirectCode
                return;
        }
    L15c950:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x15c630, 0x15c694, 0x15c6a4, 0x15c6bc, 0x15c6d8, 0x15c6ec, 0x15c784, 0x15c7bc, 0x15c804, 0x15c818,
               0x15c840, 0x15c880, 0x15c8b8, 0x15c908, 0x15c920, 0x15c938, 0x15c944, 0x15c950);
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
            r[2].ud[0] = sx(gpWord(call, -0x7908));
            r[2].ud[0] = r[2].ud[0] << 5;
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
            r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x98);
            r[5].ud[0] = 0 & 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
            byte(call, call.sp() + 0x98) = static_cast<uint8_t>(r[4].uw[0]);
            r[6].ud[0] = half(call, call.sp() + 0x98);
            r[4].ud[0] = 0 & 0xff;
            r[5].ud[0] = sx(r[4].uw[0] << 4);
            r[4].ud[0] = sx(0xfffff00f);
            r[4].ud[0] = r[6].ud[0] & r[4].ud[0];
            r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
            half(call, call.sp() + 0x98) = static_cast<uint16_t>(r[4].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0x98);
            r[6].ud[0] = 0 + 0x2;
            r[4].ud[0] = sx(0xfffffff1);
            r[4].ud[0] = r[5].ud[0] & r[4].ud[0];
            r[4].ud[0] = r[4].ud[0] | r[6].ud[0];
            byte(call, call.sp() + 0x98) = static_cast<uint8_t>(r[4].uw[0]);
            r[7].ud[0] = sx(call.sp() + 0x9a);
            r[5].ud[0] = byte(call, r[7].uw[0]);
            r[4].ud[0] = 0 + 0x1;
            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = byte(call, r[7].uw[0]);
            r[2].ud[0] = sx(0xfffffff9);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[4] = r[21];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[3].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15cad4)) // sceVif1PkAddGsAD
                return;
        L15cad4:
            r[6].ud[0] = sx(call.sp() + 0xa0);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0xa4);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0xa4) = static_cast<uint8_t>(r[2].uw[0]);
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
            r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x1);
                r[3].ud[0] = r[2].ud[0] << 8;
                r[2].ud[0] = byte(call, r[18].uw[0]);
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x2);
                r[2].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x3);
                r[2].ud[0] = r[2].ud[0] << 24;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = sx(call.sp() + 0xac);
                r[2].ud[0] = word(call, r[2].uw[0]);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cb74)) // sceVif1PkAddGsAD
                    return;
            L15cb74:
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = r[2].ud[0] << 16;
                r[2].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cb9c)) // sceVif1PkAddGsAD
                    return;
            L15cb9c:
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[3].ud[0] = r[2].ud[0] << 16;
                r[2].ud[0] = sx(word(call, r[20].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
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
                r[2].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[17].uw[0] + 0x3);
                r[2].ud[0] = r[2].ud[0] << 24;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = sx(call.sp() + 0xac);
                r[2].ud[0] = word(call, r[2].uw[0]);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cc24)) // sceVif1PkAddGsAD
                    return;
            L15cc24:
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[4].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cc54)) // sceVif1PkAddGsAD
                    return;
            L15cc54:
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[4].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = sx(word(call, r[20].uw[0]));
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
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
                r[2].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[16].uw[0] + 0x3);
                r[2].ud[0] = r[2].ud[0] << 24;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = sx(call.sp() + 0xac);
                r[2].ud[0] = word(call, r[2].uw[0]);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cce4)) // sceVif1PkAddGsAD
                    return;
            L15cce4:
                r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = r[2].ud[0] << 16;
                r[2].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cd14)) // sceVif1PkAddGsAD
                    return;
            L15cd14:
                r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[3].ud[0] = r[2].ud[0] << 16;
                r[2].ud[0] = sx(word(call, r[20].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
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
                r[2].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[22].uw[0] + 0x3);
                r[2].ud[0] = r[2].ud[0] << 24;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = sx(call.sp() + 0xac);
                r[2].ud[0] = word(call, r[2].uw[0]);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cda4)) // sceVif1PkAddGsAD
                    return;
            L15cda4:
                r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[4].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cddc)) // sceVif1PkAddGsAD
                    return;
            L15cddc:
                r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[4].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = sx(word(call, r[20].uw[0]));
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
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
                r[2].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[17].uw[0] + 0x3);
                r[2].ud[0] = r[2].ud[0] << 24;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = sx(call.sp() + 0xac);
                r[2].ud[0] = word(call, r[2].uw[0]);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15ce7c)) // sceVif1PkAddGsAD
                    return;
            L15ce7c:
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[4].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15ceac)) // sceVif1PkAddGsAD
                    return;
            L15ceac:
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[4].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = sx(word(call, r[20].uw[0]));
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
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
                r[2].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[18].uw[0] + 0x3);
                r[2].ud[0] = r[2].ud[0] << 24;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = sx(call.sp() + 0xac);
                r[2].ud[0] = word(call, r[2].uw[0]);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cf3c)) // sceVif1PkAddGsAD
                    return;
            L15cf3c:
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = r[2].ud[0] << 16;
                r[2].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15cf64)) // sceVif1PkAddGsAD
                    return;
            L15cf64:
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[3].ud[0] = r[2].ud[0] << 16;
                r[2].ud[0] = sx(word(call, r[20].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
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
                r[2].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[22].uw[0] + 0x3);
                r[2].ud[0] = r[2].ud[0] << 24;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = sx(call.sp() + 0xac);
                r[2].ud[0] = word(call, r[2].uw[0]);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15cfec)) // sceVif1PkAddGsAD
                    return;
            L15cfec:
                r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[4].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15d024)) // sceVif1PkAddGsAD
                    return;
            L15d024:
                r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[4].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = sx(word(call, r[20].uw[0]));
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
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
                r[2].ud[0] = r[2].ud[0] << 16;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = byte(call, r[16].uw[0] + 0x3);
                r[2].ud[0] = r[2].ud[0] << 24;
                r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[2].ud[0] = sx(call.sp() + 0xac);
                r[2].ud[0] = word(call, r[2].uw[0]);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x15d0bc)) // sceVif1PkAddGsAD
                    return;
            L15d0bc:
                r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = r[2].ud[0] << 16;
                r[2].ud[0] = sx(word(call, r[19].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[21];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x15d0ec)) // sceVif1PkAddGsAD
                    return;
            L15d0ec:
                r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
                r[3].ud[0] = r[2].ud[0] << 16;
                r[2].ud[0] = sx(word(call, r[20].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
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
        goto out;
    out:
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
    DC_ROUTINE(0x15d1b0, "set3DColSprite__FP13sceVif1PacketPiPiPiPiP6spRGBAP6spRGBAP6spRGBAP6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15d214: goto L15d214;
        case 0x15d224: goto L15d224;
        case 0x15d23c: goto L15d23c;
        case 0x15d250: goto L15d250;
        case 0x15d298: goto L15d298;
        case 0x15d2c4: goto L15d2c4;
        case 0x15d30c: goto L15d30c;
        case 0x15d338: goto L15d338;
        case 0x15d380: goto L15d380;
        case 0x15d3ac: goto L15d3ac;
        case 0x15d3f4: goto L15d3f4;
        case 0x15d420: goto L15d420;
        case 0x15d42c: goto L15d42c;
        case 0x15d438: goto L15d438;
        default: break;
        }
        call.open(0xb0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[23] = r[8];
        r[18] = r[9];
        r[17] = r[10];
        r[16] = r[11];
        r[30].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xac) = r[2].uw[0];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x15d214)) // sceVif1PkCnt
            return;
    L15d214:
        r[4] = r[22];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x15d224)) // sceVif1PkOpenDirectCode
            return;
    L15d224:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[22];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x15d23c)) // sceVif1PkOpenGifTag
            return;
    L15d23c:
        r[4] = r[22];
        r[5] = {};
        r[6].ud[0] = 0x14c;
        if (call.callGuest(8, 0x121028, 0x15d250)) // sceVif1PkAddGsAD
            return;
    L15d250:
        r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[18].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 8;
        r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[18].uw[0]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[18].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[18].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0xac);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15d298)) // sceVif1PkAddGsAD
            return;
    L15d298:
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[21].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15d2c4)) // sceVif1PkAddGsAD
            return;
    L15d2c4:
        r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[17].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 8;
        r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[17].uw[0]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[17].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[17].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0xac);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15d30c)) // sceVif1PkAddGsAD
            return;
    L15d30c:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15d338)) // sceVif1PkAddGsAD
            return;
    L15d338:
        r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[16].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 8;
        r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[16].uw[0]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[16].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[16].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0xac);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15d380)) // sceVif1PkAddGsAD
            return;
    L15d380:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15d3ac)) // sceVif1PkAddGsAD
            return;
    L15d3ac:
        r[2].ud[0] = byte(call, r[30].uw[0] + 0x1);
        r[3].ud[0] = r[2].ud[0] << 8;
        r[2].ud[0] = byte(call, r[30].uw[0]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = byte(call, r[30].uw[0] + 0x2);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = byte(call, r[30].uw[0] + 0x3);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0xac);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15d3f4)) // sceVif1PkAddGsAD
            return;
    L15d3f4:
        r[2].ud[0] = sx(word(call, r[23].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[23].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[23].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15d420)) // sceVif1PkAddGsAD
            return;
    L15d420:
        r[4] = r[22];
        if (call.callGuest(8, 0x120ed8, 0x15d42c)) // sceVif1PkCloseGifTag
            return;
    L15d42c:
        r[4] = r[22];
        if (call.callGuest(8, 0x120e90, 0x15d438)) // sceVif1PkCloseDirectCode
            return;
    L15d438:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x15d1b0, 0x15d214, 0x15d224, 0x15d23c, 0x15d250, 0x15d298, 0x15d2c4, 0x15d30c, 0x15d338, 0x15d380,
               0x15d3ac, 0x15d3f4, 0x15d420, 0x15d42c, 0x15d438);
    DC_REPLACED(0x15d1b0);

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, spRGBA *): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15d4b0, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiP6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x15d514: goto L15d514;
        case 0x15d524: goto L15d524;
        case 0x15d53c: goto L15d53c;
        case 0x15d550: goto L15d550;
        case 0x15d564: goto L15d564;
        case 0x15d5ac: goto L15d5ac;
        case 0x15d5c0: goto L15d5c0;
        case 0x15d5e8: goto L15d5e8;
        case 0x15d614: goto L15d614;
        case 0x15d644: goto L15d644;
        case 0x15d670: goto L15d670;
        case 0x15d6a0: goto L15d6a0;
        case 0x15d6cc: goto L15d6cc;
        case 0x15d704: goto L15d704;
        case 0x15d730: goto L15d730;
        case 0x15d748: goto L15d748;
        case 0x15d754: goto L15d754;
        case 0x15d760: goto L15d760;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[23] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[22] = r[10];
        r[16] = r[11];
        if (r[23].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x9c) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15d514)) // sceVif1PkCnt
                return;
        L15d514:
            r[4] = r[21];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15d524)) // sceVif1PkOpenDirectCode
                return;
        L15d524:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[21];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15d53c)) // sceVif1PkOpenGifTag
                return;
        L15d53c:
            r[4] = r[21];
            r[5].ud[0] = 0x14;
            r[6].ud[0] = 0x61;
            if (call.callGuest(8, 0x121028, 0x15d550)) // sceVif1PkAddGsAD
                return;
        L15d550:
            r[4] = r[21];
            r[5] = {};
            r[6].ud[0] = 0x154;
            if (call.callGuest(8, 0x121028, 0x15d564)) // sceVif1PkAddGsAD
                return;
        L15d564:
            r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[16].uw[0]);
            r[3].ud[0] = r[2].ud[0] << 8;
            r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[16].uw[0]);
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[16].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[16].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 24;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(call.sp() + 0x9c);
            r[2].ud[0] = word(call, r[2].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x121028, 0x15d5ac)) // sceVif1PkAddGsAD
                return;
        L15d5ac:
            r[4] = r[21];
            r[5].ud[0] = 6;
            r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[23].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15d5c0)) // sceVif1PkAddGsAD
                return;
        L15d5c0:
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15d5e8)) // sceVif1PkAddGsAD
                return;
        L15d5e8:
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15d614)) // sceVif1PkAddGsAD
                return;
        L15d614:
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15d644)) // sceVif1PkAddGsAD
                return;
        L15d644:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15d670)) // sceVif1PkAddGsAD
                return;
        L15d670:
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15d6a0)) // sceVif1PkAddGsAD
                return;
        L15d6a0:
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15d6cc)) // sceVif1PkAddGsAD
                return;
        L15d6cc:
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15d704)) // sceVif1PkAddGsAD
                return;
        L15d704:
            r[2].ud[0] = sx(word(call, r[22].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[22].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[22].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15d730)) // sceVif1PkAddGsAD
                return;
        L15d730:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[21];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15d748)) // sceVif1PkAddGsAD
                return;
        L15d748:
            r[4] = r[21];
            if (call.callGuest(8, 0x120ed8, 0x15d754)) // sceVif1PkCloseGifTag
                return;
        L15d754:
            r[4] = r[21];
            if (call.callGuest(8, 0x120e90, 0x15d760)) // sceVif1PkCloseDirectCode
                return;
        }
    L15d760:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x15d4b0, 0x15d514, 0x15d524, 0x15d53c, 0x15d550, 0x15d564, 0x15d5ac, 0x15d5c0, 0x15d5e8, 0x15d614,
               0x15d644, 0x15d670, 0x15d6a0, 0x15d6cc, 0x15d704, 0x15d730, 0x15d748, 0x15d754, 0x15d760);
    DC_REPLACED(0x15d4b0);

    // set3DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, spRGBA *): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15d790, "set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiP6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15d7e4: goto L15d7e4;
        case 0x15d7f4: goto L15d7f4;
        case 0x15d80c: goto L15d80c;
        case 0x15d820: goto L15d820;
        case 0x15d834: goto L15d834;
        case 0x15d87c: goto L15d87c;
        case 0x15d890: goto L15d890;
        case 0x15d8b8: goto L15d8b8;
        case 0x15d8e4: goto L15d8e4;
        case 0x15d91c: goto L15d91c;
        case 0x15d948: goto L15d948;
        case 0x15d960: goto L15d960;
        case 0x15d96c: goto L15d96c;
        case 0x15d978: goto L15d978;
        default: break;
        }
        call.open(0x80, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        if (r[20].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x7c) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15d7e4)) // sceVif1PkCnt
                return;
        L15d7e4:
            r[4] = r[21];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15d7f4)) // sceVif1PkOpenDirectCode
                return;
        L15d7f4:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[21];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15d80c)) // sceVif1PkOpenGifTag
                return;
        L15d80c:
            r[4] = r[21];
            r[5].ud[0] = 0x14;
            r[6].ud[0] = 0x61;
            if (call.callGuest(8, 0x121028, 0x15d820)) // sceVif1PkAddGsAD
                return;
        L15d820:
            r[4] = r[21];
            r[5] = {};
            r[6].ud[0] = 0x156;
            if (call.callGuest(8, 0x121028, 0x15d834)) // sceVif1PkAddGsAD
                return;
        L15d834:
            r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[16].uw[0]);
            r[3].ud[0] = r[2].ud[0] << 8;
            r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[16].uw[0]);
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[16].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[16].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 24;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(call.sp() + 0x7c);
            r[2].ud[0] = word(call, r[2].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x121028, 0x15d87c)) // sceVif1PkAddGsAD
                return;
        L15d87c:
            r[4] = r[21];
            r[5].ud[0] = 6;
            r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[20].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15d890)) // sceVif1PkAddGsAD
                return;
        L15d890:
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15d8b8)) // sceVif1PkAddGsAD
                return;
        L15d8b8:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15d8e4)) // sceVif1PkAddGsAD
                return;
        L15d8e4:
            r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[19].uw[0]));
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15d91c)) // sceVif1PkAddGsAD
                return;
        L15d91c:
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15d948)) // sceVif1PkAddGsAD
                return;
        L15d948:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[21];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15d960)) // sceVif1PkAddGsAD
                return;
        L15d960:
            r[4] = r[21];
            if (call.callGuest(8, 0x120ed8, 0x15d96c)) // sceVif1PkCloseGifTag
                return;
        L15d96c:
            r[4] = r[21];
            if (call.callGuest(8, 0x120e90, 0x15d978)) // sceVif1PkCloseDirectCode
                return;
        }
    L15d978:
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x15d790, 0x15d7e4, 0x15d7f4, 0x15d80c, 0x15d820, 0x15d834, 0x15d87c, 0x15d890, 0x15d8b8, 0x15d8e4,
               0x15d91c, 0x15d948, 0x15d960, 0x15d96c, 0x15d978);
    DC_REPLACED(0x15d790);

    // set3DSpriteFog(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, int *, int *, unsigned char): it
    // calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15d9a0, "set3DSpriteFog__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x15da04: goto L15da04;
        case 0x15da14: goto L15da14;
        case 0x15da2c: goto L15da2c;
        case 0x15da40: goto L15da40;
        case 0x15da54: goto L15da54;
        case 0x15da88: goto L15da88;
        case 0x15da9c: goto L15da9c;
        case 0x15dac4: goto L15dac4;
        case 0x15dafc: goto L15dafc;
        case 0x15db2c: goto L15db2c;
        case 0x15db64: goto L15db64;
        case 0x15db94: goto L15db94;
        case 0x15dbcc: goto L15dbcc;
        case 0x15dc04: goto L15dc04;
        case 0x15dc3c: goto L15dc3c;
        case 0x15dc54: goto L15dc54;
        case 0x15dc60: goto L15dc60;
        case 0x15dc6c: goto L15dc6c;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[22] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[23] = r[11];
        if (r[22].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x9c) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15da04)) // sceVif1PkCnt
                return;
        L15da04:
            r[4] = r[21];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15da14)) // sceVif1PkOpenDirectCode
                return;
        L15da14:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[21];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15da2c)) // sceVif1PkOpenGifTag
                return;
        L15da2c:
            r[4] = r[21];
            r[5].ud[0] = 0x14;
            r[6].ud[0] = 0x61;
            if (call.callGuest(8, 0x121028, 0x15da40)) // sceVif1PkAddGsAD
                return;
        L15da40:
            r[4] = r[21];
            r[5] = {};
            r[6].ud[0] = 0x174;
            if (call.callGuest(8, 0x121028, 0x15da54)) // sceVif1PkAddGsAD
                return;
        L15da54:
            r[2].ud[0] = r[23].ud[0] & 0xff;
            r[3].ud[0] = r[2].ud[0] << 24;
            r[2].ud[0] = 0x800000;
            r[2].ud[0] = r[2].ud[0] | 0x8080;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[2].ud[0] = sx(call.sp() + 0x9c);
            r[2].ud[0] = word(call, r[2].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x121028, 0x15da88)) // sceVif1PkAddGsAD
                return;
        L15da88:
            r[4] = r[21];
            r[5].ud[0] = 6;
            r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[22].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15da9c)) // sceVif1PkAddGsAD
                return;
        L15da9c:
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15dac4)) // sceVif1PkAddGsAD
                return;
        L15dac4:
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
            r[2].ud[0] = r[2].ud[0] << 56;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15dafc)) // sceVif1PkAddGsAD
                return;
        L15dafc:
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15db2c)) // sceVif1PkAddGsAD
                return;
        L15db2c:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
            r[2].ud[0] = r[2].ud[0] << 56;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15db64)) // sceVif1PkAddGsAD
                return;
        L15db64:
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15db94)) // sceVif1PkAddGsAD
                return;
        L15db94:
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
            r[2].ud[0] = r[2].ud[0] << 56;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15dbcc)) // sceVif1PkAddGsAD
                return;
        L15dbcc:
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15dc04)) // sceVif1PkAddGsAD
                return;
        L15dc04:
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[16].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
            r[2].ud[0] = r[2].ud[0] << 56;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15dc3c)) // sceVif1PkAddGsAD
                return;
        L15dc3c:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[21];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15dc54)) // sceVif1PkAddGsAD
                return;
        L15dc54:
            r[4] = r[21];
            if (call.callGuest(8, 0x120ed8, 0x15dc60)) // sceVif1PkCloseGifTag
                return;
        L15dc60:
            r[4] = r[21];
            if (call.callGuest(8, 0x120e90, 0x15dc6c)) // sceVif1PkCloseDirectCode
                return;
        }
    L15dc6c:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x15d9a0, 0x15da04, 0x15da14, 0x15da2c, 0x15da40, 0x15da54, 0x15da88, 0x15da9c, 0x15dac4, 0x15dafc,
               0x15db2c, 0x15db64, 0x15db94, 0x15dbcc, 0x15dc04, 0x15dc3c, 0x15dc54, 0x15dc60, 0x15dc6c);
    DC_REPLACED(0x15d9a0);

    // set3DSpriteFog(sceVif1Packet *, CTexture *, const CRect<i> &, int *, int *, spRGBA *): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15dca0, "set3DSpriteFog__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiP6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15dcf4: goto L15dcf4;
        case 0x15dd04: goto L15dd04;
        case 0x15dd1c: goto L15dd1c;
        case 0x15dd30: goto L15dd30;
        case 0x15dd44: goto L15dd44;
        case 0x15dd8c: goto L15dd8c;
        case 0x15dda0: goto L15dda0;
        case 0x15ddc8: goto L15ddc8;
        case 0x15de00: goto L15de00;
        case 0x15de38: goto L15de38;
        case 0x15de70: goto L15de70;
        case 0x15de88: goto L15de88;
        case 0x15de94: goto L15de94;
        case 0x15dea0: goto L15dea0;
        default: break;
        }
        call.open(0x80, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        if (r[20].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x7c) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15dcf4)) // sceVif1PkCnt
                return;
        L15dcf4:
            r[4] = r[21];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15dd04)) // sceVif1PkOpenDirectCode
                return;
        L15dd04:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[21];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15dd1c)) // sceVif1PkOpenGifTag
                return;
        L15dd1c:
            r[4] = r[21];
            r[5].ud[0] = 0x14;
            r[6].ud[0] = 0x61;
            if (call.callGuest(8, 0x121028, 0x15dd30)) // sceVif1PkAddGsAD
                return;
        L15dd30:
            r[4] = r[21];
            r[5] = {};
            r[6].ud[0] = 0x176;
            if (call.callGuest(8, 0x121028, 0x15dd44)) // sceVif1PkAddGsAD
                return;
        L15dd44:
            r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[16].uw[0]);
            r[3].ud[0] = r[2].ud[0] << 8;
            r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[16].uw[0]);
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[16].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[16].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 24;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(call.sp() + 0x7c);
            r[2].ud[0] = word(call, r[2].uw[0]);
            r[2].ud[0] = r[2].ud[0] << 32;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x121028, 0x15dd8c)) // sceVif1PkAddGsAD
                return;
        L15dd8c:
            r[4] = r[21];
            r[5].ud[0] = 6;
            r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[20].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15dda0)) // sceVif1PkAddGsAD
                return;
        L15dda0:
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15ddc8)) // sceVif1PkAddGsAD
                return;
        L15ddc8:
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
            r[2].ud[0] = r[2].ud[0] << 56;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15de00)) // sceVif1PkAddGsAD
                return;
        L15de00:
            r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[19].uw[0]));
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15de38)) // sceVif1PkAddGsAD
                return;
        L15de38:
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[2].ud[0] = r[2].ud[0] << 32;
            r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
            r[2].ud[0] = r[2].ud[0] << 56;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[21];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15de70)) // sceVif1PkAddGsAD
                return;
        L15de70:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[21];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15de88)) // sceVif1PkAddGsAD
                return;
        L15de88:
            r[4] = r[21];
            if (call.callGuest(8, 0x120ed8, 0x15de94)) // sceVif1PkCloseGifTag
                return;
        L15de94:
            r[4] = r[21];
            if (call.callGuest(8, 0x120e90, 0x15dea0)) // sceVif1PkCloseDirectCode
                return;
        }
    L15dea0:
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x15dca0, 0x15dcf4, 0x15dd04, 0x15dd1c, 0x15dd30, 0x15dd44, 0x15dd8c, 0x15dda0, 0x15ddc8, 0x15de00,
               0x15de38, 0x15de70, 0x15de88, 0x15de94, 0x15dea0);
    DC_REPLACED(0x15dca0);

    // setColSprite(sceVif1Packet *, int *, int *, int *, int *, unsigned char, unsigned char, unsigned char, unsigned
    // char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15ded0, "setColSprite__FP13sceVif1PacketPiPiPiPiUcUcUcUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x15df2c: goto L15df2c;
        case 0x15df3c: goto L15df3c;
        case 0x15df54: goto L15df54;
        case 0x15df68: goto L15df68;
        case 0x15df7c: goto L15df7c;
        case 0x15dfc4: goto L15dfc4;
        case 0x15dff0: goto L15dff0;
        case 0x15e01c: goto L15e01c;
        case 0x15e048: goto L15e048;
        case 0x15e074: goto L15e074;
        case 0x15e080: goto L15e080;
        case 0x15e08c: goto L15e08c;
        case 0x15e09c: goto L15e09c;
        case 0x15e0ac: goto L15e0ac;
        case 0x15e0c4: goto L15e0c4;
        case 0x15e0d8: goto L15e0d8;
        case 0x15e0e4: goto L15e0e4;
        case 0x15e0f0: goto L15e0f0;
        default: break;
        }
        call.open(0xa0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[23] = r[11];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x15df2c)) // sceVif1PkCnt
            return;
    L15df2c:
        r[4] = r[22];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x15df3c)) // sceVif1PkOpenDirectCode
            return;
    L15df3c:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[22];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x15df54)) // sceVif1PkOpenGifTag
            return;
    L15df54:
        r[4] = r[22];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = 0x61;
        if (call.callGuest(8, 0x121028, 0x15df68)) // sceVif1PkAddGsAD
            return;
    L15df68:
        r[4] = r[22];
        r[5] = {};
        r[6].ud[0] = 0x44;
        if (call.callGuest(8, 0x121028, 0x15df7c)) // sceVif1PkAddGsAD
            return;
    L15df7c:
        r[3].ud[0] = r[17].ud[0] & 0xff;
        r[2].ud[0] = r[16].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] << 8;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[23].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = byte(call, call.sp() + 0xa0);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0x9c);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15dfc4)) // sceVif1PkAddGsAD
            return;
    L15dfc4:
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[21].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x15dff0)) // sceVif1PkAddGsAD
            return;
    L15dff0:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x15e01c)) // sceVif1PkAddGsAD
            return;
    L15e01c:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x15e048)) // sceVif1PkAddGsAD
            return;
    L15e048:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x15e074)) // sceVif1PkAddGsAD
            return;
    L15e074:
        r[4] = r[22];
        if (call.callGuest(8, 0x120ed8, 0x15e080)) // sceVif1PkCloseGifTag
            return;
    L15e080:
        r[4] = r[22];
        if (call.callGuest(8, 0x120e90, 0x15e08c)) // sceVif1PkCloseDirectCode
            return;
    L15e08c:
        r[4] = r[22];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x15e09c)) // sceVif1PkCnt
            return;
    L15e09c:
        r[4] = r[22];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x15e0ac)) // sceVif1PkOpenDirectCode
            return;
    L15e0ac:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[22];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x15e0c4)) // sceVif1PkOpenGifTag
            return;
    L15e0c4:
        r[4] = r[22];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x15e0d8)) // sceVif1PkAddGsAD
            return;
    L15e0d8:
        r[4] = r[22];
        if (call.callGuest(8, 0x120ed8, 0x15e0e4)) // sceVif1PkCloseGifTag
            return;
    L15e0e4:
        r[4] = r[22];
        if (call.callGuest(8, 0x120e90, 0x15e0f0)) // sceVif1PkCloseDirectCode
            return;
    L15e0f0:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x15ded0, 0x15df2c, 0x15df3c, 0x15df54, 0x15df68, 0x15df7c, 0x15dfc4, 0x15dff0, 0x15e01c, 0x15e048,
               0x15e074, 0x15e080, 0x15e08c, 0x15e09c, 0x15e0ac, 0x15e0c4, 0x15e0d8, 0x15e0e4, 0x15e0f0);
    DC_REPLACED(0x15ded0);

    // set2DSpriteC4(sceVif1Packet *, const CRect<i> &, spRGBA *, spRGBA *, spRGBA *, spRGBA *): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x15e120, "set2DSpriteC4__FP13sceVif1PacketRC8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15e16c: goto L15e16c;
        case 0x15e17c: goto L15e17c;
        case 0x15e194: goto L15e194;
        case 0x15e1a8: goto L15e1a8;
        case 0x15e1bc: goto L15e1bc;
        case 0x15e254: goto L15e254;
        case 0x15e28c: goto L15e28c;
        case 0x15e2d4: goto L15e2d4;
        case 0x15e314: goto L15e314;
        case 0x15e35c: goto L15e35c;
        case 0x15e3a4: goto L15e3a4;
        case 0x15e3ec: goto L15e3ec;
        case 0x15e434: goto L15e434;
        case 0x15e47c: goto L15e47c;
        case 0x15e4cc: goto L15e4cc;
        case 0x15e4e4: goto L15e4e4;
        case 0x15e4fc: goto L15e4fc;
        case 0x15e508: goto L15e508;
        case 0x15e514: goto L15e514;
        default: break;
        }
        call.open(0x90, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x8c) = r[2].uw[0];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x15e16c)) // sceVif1PkCnt
            return;
    L15e16c:
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x15e17c)) // sceVif1PkOpenDirectCode
            return;
    L15e17c:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[21];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x15e194)) // sceVif1PkOpenGifTag
            return;
    L15e194:
        r[4] = r[21];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = 0x61;
        if (call.callGuest(8, 0x121028, 0x15e1a8)) // sceVif1PkAddGsAD
            return;
    L15e1a8:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x15e1bc)) // sceVif1PkAddGsAD
            return;
    L15e1bc:
        r[2].ud[0] = sx(call.sp() + 0x78);
        r[3].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[2].uw[0]) = r[3].ud[0];
        r[3].ud[0] = byte(call, call.sp() + 0x78);
        r[4].ud[0] = 0 & 0x1;
        r[6].ud[0] = sx(0xfffffffe);
        r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0x78) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = half(call, call.sp() + 0x78);
        r[3].ud[0] = 0 & 0xff;
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(0xfffff00f);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        half(call, call.sp() + 0x78) = static_cast<uint16_t>(r[3].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x78);
        r[5].ud[0] = 0 + 0x2;
        r[3].ud[0] = sx(0xfffffff1);
        r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
        byte(call, call.sp() + 0x78) = static_cast<uint8_t>(r[3].uw[0]);
        r[7].ud[0] = sx(call.sp() + 0x7a);
        r[3].ud[0] = byte(call, r[7].uw[0]);
        r[4].ud[0] = 0 + 0x1;
        r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[4].ud[0] = byte(call, r[7].uw[0]);
        r[3].ud[0] = sx(0xfffffff9);
        r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15e254)) // sceVif1PkAddGsAD
            return;
    L15e254:
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[6].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0x84);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x84) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15e28c)) // sceVif1PkAddGsAD
            return;
    L15e28c:
        r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[19].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 8;
        r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[19].uw[0]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[19].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[19].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0x8c);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15e2d4)) // sceVif1PkAddGsAD
            return;
    L15e2d4:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15e314)) // sceVif1PkAddGsAD
            return;
    L15e314:
        r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[18].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 8;
        r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[18].uw[0]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[18].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[18].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0x8c);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15e35c)) // sceVif1PkAddGsAD
            return;
    L15e35c:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[20].uw[0]));
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15e3a4)) // sceVif1PkAddGsAD
            return;
    L15e3a4:
        r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[17].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 8;
        r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[17].uw[0]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[17].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[17].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0x8c);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15e3ec)) // sceVif1PkAddGsAD
            return;
    L15e3ec:
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15e434)) // sceVif1PkAddGsAD
            return;
    L15e434:
        r[2].ud[0] = DC_FIELD(SpriteRgba, green, call.ram, r[16].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 8;
        r[2].ud[0] = DC_FIELD(SpriteRgba, red, call.ram, r[16].uw[0]);
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, blue, call.ram, r[16].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(SpriteRgba, alpha, call.ram, r[16].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0x8c);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15e47c)) // sceVif1PkAddGsAD
            return;
    L15e47c:
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[20].uw[0]));
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6bff);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15e4cc)) // sceVif1PkAddGsAD
            return;
    L15e4cc:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[21];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15e4e4)) // sceVif1PkAddGsAD
            return;
    L15e4e4:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15e4fc)) // sceVif1PkAddGsAD
            return;
    L15e4fc:
        r[4] = r[21];
        if (call.callGuest(8, 0x120ed8, 0x15e508)) // sceVif1PkCloseGifTag
            return;
    L15e508:
        r[4] = r[21];
        if (call.callGuest(8, 0x120e90, 0x15e514)) // sceVif1PkCloseDirectCode
            return;
    L15e514:
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x15e120, 0x15e16c, 0x15e17c, 0x15e194, 0x15e1a8, 0x15e1bc, 0x15e254, 0x15e28c, 0x15e2d4, 0x15e314,
               0x15e35c, 0x15e3a4, 0x15e3ec, 0x15e434, 0x15e47c, 0x15e4cc, 0x15e4e4, 0x15e4fc, 0x15e508, 0x15e514);
    DC_REPLACED(0x15e120);

    // set2DSprite(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, int, int, float): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, cosf, sinf, fptosi, __fixunssfdi
    // and others.
    DC_ROUTINE(0x15e540, "set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x15e5b8: goto L15e5b8;
        case 0x15e5c8: goto L15e5c8;
        case 0x15e5e0: goto L15e5e0;
        case 0x15e5fc: goto L15e5fc;
        case 0x15e610: goto L15e610;
        case 0x15e6a8: goto L15e6a8;
        case 0x15e788: goto L15e788;
        case 0x15e7a4: goto L15e7a4;
        case 0x15e7c4: goto L15e7c4;
        case 0x15e7d4: goto L15e7d4;
        case 0x15e7e8: goto L15e7e8;
        case 0x15e814: goto L15e814;
        case 0x15e778: goto L15e778;
        case 0x15e85c: goto L15e85c;
        case 0x15e888: goto L15e888;
        case 0x15e89c: goto L15e89c;
        case 0x15e8c4: goto L15e8c4;
        case 0x15e8d0: goto L15e8d0;
        case 0x15e8e0: goto L15e8e0;
        case 0x15e8f8: goto L15e8f8;
        case 0x15e928: goto L15e928;
        case 0x15e938: goto L15e938;
        case 0x15e94c: goto L15e94c;
        case 0x15e964: goto L15e964;
        case 0x15e994: goto L15e994;
        case 0x15e9a4: goto L15e9a4;
        case 0x15e9b8: goto L15e9b8;
        case 0x15e9d0: goto L15e9d0;
        case 0x15ea08: goto L15ea08;
        case 0x15ea14: goto L15ea14;
        case 0x15ea24: goto L15ea24;
        case 0x15ea3c: goto L15ea3c;
        case 0x15ea54: goto L15ea54;
        case 0x15ea6c: goto L15ea6c;
        case 0x15ea78: goto L15ea78;
        case 0x15ea84: goto L15ea84;
        default: break;
        }
        call.open(0x100, saves);
        word(call, call.sp() + 0x10) = f[24];
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[21] = r[8];
        r[20] = r[9];
        f[20] = f[12];
        if (r[18].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0xfc) = r[2].uw[0];
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x15e5b8)) // sceVif1PkCnt
                return;
        L15e5b8:
            r[4] = r[19];
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x15e5c8)) // sceVif1PkOpenDirectCode
                return;
        L15e5c8:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4] = r[19];
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15e5e0)) // sceVif1PkOpenGifTag
                return;
        L15e5e0:
            r[2].ud[0] = sx(gpWord(call, -0x7908));
            r[2].ud[0] = r[2].ud[0] << 5;
            r[6].ud[0] = r[2].ud[0] | 0x41;
            r[4] = r[19];
            r[5].ud[0] = 0x14;
            if (call.callGuest(8, 0x121028, 0x15e5fc)) // sceVif1PkAddGsAD
                return;
        L15e5fc:
            r[4] = r[19];
            r[5] = {};
            r[6].ud[0] = 0x1d4;
            if (call.callGuest(8, 0x121028, 0x15e610)) // sceVif1PkAddGsAD
                return;
        L15e610:
            r[2].ud[0] = sx(call.sp() + 0xe8);
            r[3].ud[0] = dword(call, call.gpRelative(-0x7418));
            dword(call, r[2].uw[0]) = r[3].ud[0];
            r[3].ud[0] = byte(call, call.sp() + 0xe8);
            r[4].ud[0] = 0 & 0x1;
            r[6].ud[0] = sx(0xfffffffe);
            r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0xe8) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = half(call, call.sp() + 0xe8);
            r[3].ud[0] = 0 & 0xff;
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(0xfffff00f);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            half(call, call.sp() + 0xe8) = static_cast<uint16_t>(r[3].uw[0]);
            r[4].ud[0] = byte(call, call.sp() + 0xe8);
            r[5].ud[0] = 0 + 0x2;
            r[3].ud[0] = sx(0xfffffff1);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
            byte(call, call.sp() + 0xe8) = static_cast<uint8_t>(r[3].uw[0]);
            r[7].ud[0] = sx(call.sp() + 0xea);
            r[3].ud[0] = byte(call, r[7].uw[0]);
            r[4].ud[0] = 0 + 0x1;
            r[3].ud[0] = r[3].ud[0] & r[6].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[4].ud[0] = byte(call, r[7].uw[0]);
            r[3].ud[0] = sx(0xfffffff9);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
            byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[4] = r[19];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15e6a8)) // sceVif1PkAddGsAD
                return;
        L15e6a8:
            r[3].ud[0] = sx(call.sp() + 0xf0);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0xf4);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0xf4) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = sx(0 - r[21].uw[0]);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = sx(call.sp() + 0xc8);
            word(call, r[2].uw[0]) = f[0];
            word(call, call.sp() + 0xc0) = f[0];
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[23].ud[0] = sx(call.sp() + 0xcc);
            word(call, r[23].uw[0]) = f[0];
            r[2].ud[0] = sx(call.sp() + 0xc4);
            word(call, r[2].uw[0]) = f[0];
            r[2].ud[0] = sx(0 - r[20].uw[0]);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = sx(call.sp() + 0xd4);
            word(call, r[2].uw[0]) = f[0];
            word(call, call.sp() + 0xd0) = f[0];
            r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[30].ud[0] = sx(call.sp() + 0xdc);
            word(call, r[30].uw[0]) = f[0];
            r[2].ud[0] = sx(call.sp() + 0xd8);
            word(call, r[2].uw[0]) = f[0];
            r[20] = {};
            goto L15e838;
        L15e778:
            r[21].ud[0] = sx(r[20].uw[0] << 2);
            f[12] = f[20];
            if (call.callGuest(8, 0x11d6b0, 0x15e788)) // cosf
                return;
        L15e788:
            r[2].ud[0] = sx(r[21].uw[0] + call.sp());
            r[22].ud[0] = sx(r[2].uw[0] + 0xd0);
            f[23] = word(call, r[22].uw[0]);
            f[21] = bozo::fmul(call.ctx, f[23], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x11d8a0, 0x15e7a4)) // sinf
                return;
        L15e7a4:
            r[2].ud[0] = sx(r[21].uw[0] + call.sp());
            r[21].ud[0] = sx(r[2].uw[0] + 0xc0);
            f[24] = word(call, r[21].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[24], f[0]);
            f[22] = bozo::fadd(call.ctx, f[21], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x11d6b0, 0x15e7c4)) // cosf
                return;
        L15e7c4:
            f[21] = bozo::fmul(call.ctx, f[24], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x11d8a0, 0x15e7d4)) // sinf
                return;
        L15e7d4:
            f[0] = bozo::fmul(call.ctx, f[23], f[0]);
            f[21] = bozo::fsub(call.ctx, f[21], f[0]);
            f[12] = f[22];
            if (call.callGuest(8, 0x1110b0, 0x15e7e8)) // fptosi
                return;
        L15e7e8:
            r[3].ud[0] = sx(word(call, r[17].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            word(call, r[21].uw[0]) = f[0];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x15e814)) // fptosi
                return;
        L15e814:
            r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            word(call, r[22].uw[0]) = f[0];
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L15e838:
            r[2].ud[0] = sd(r[20].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x15e778))
                    return;
                goto L15e778;
            }
            r[2].ud[0] = sx(call.sp() + 0xf0);
            r[4] = r[19];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15e85c)) // sceVif1PkAddGsAD
                return;
        L15e85c:
            r[2].ud[0] = sx(call.sp() + 0xfc);
            r[2].ud[0] = word(call, r[2].uw[0]);
            r[3].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = 0x8080;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] | 0x8080;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x121028, 0x15e888)) // sceVif1PkAddGsAD
                return;
        L15e888:
            r[4] = r[19];
            r[5].ud[0] = 6;
            r[6].ud[0] = dword(call, r[18].uw[0] + 0x28);
            if (call.callGuest(8, 0x121028, 0x15e89c)) // sceVif1PkAddGsAD
                return;
        L15e89c:
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15e8c4)) // sceVif1PkAddGsAD
                return;
        L15e8c4:
            f[12] = word(call, call.sp() + 0xc0);
            if (call.callGuest(8, 0x10e640, 0x15e8d0)) // __fixunssfdi
                return;
        L15e8d0:
            r[18] = r[2];
            f[12] = word(call, call.sp() + 0xd0);
            if (call.callGuest(8, 0x10e640, 0x15e8e0)) // __fixunssfdi
                return;
        L15e8e0:
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[18].ud[0] | r[2].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15e8f8)) // sceVif1PkAddGsAD
                return;
        L15e8f8:
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[16].uw[0]));
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15e928)) // sceVif1PkAddGsAD
                return;
        L15e928:
            r[2].ud[0] = sx(call.sp() + 0xc4);
            f[12] = word(call, r[2].uw[0]);
            if (call.callGuest(8, 0x10e640, 0x15e938)) // __fixunssfdi
                return;
        L15e938:
            r[17] = r[2];
            r[2].ud[0] = sx(call.sp() + 0xd4);
            f[12] = word(call, r[2].uw[0]);
            if (call.callGuest(8, 0x10e640, 0x15e94c)) // __fixunssfdi
                return;
        L15e94c:
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[17].ud[0] | r[2].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15e964)) // sceVif1PkAddGsAD
                return;
        L15e964:
            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = sx(word(call, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15e994)) // sceVif1PkAddGsAD
                return;
        L15e994:
            r[2].ud[0] = sx(call.sp() + 0xc8);
            f[12] = word(call, r[2].uw[0]);
            if (call.callGuest(8, 0x10e640, 0x15e9a4)) // __fixunssfdi
                return;
        L15e9a4:
            r[17] = r[2];
            r[2].ud[0] = sx(call.sp() + 0xd8);
            f[12] = word(call, r[2].uw[0]);
            if (call.callGuest(8, 0x10e640, 0x15e9b8)) // __fixunssfdi
                return;
        L15e9b8:
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[17].ud[0] | r[2].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15e9d0)) // sceVif1PkAddGsAD
                return;
        L15e9d0:
            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = r[2].ud[0] << 16;
            r[3].ud[0] = sx(word(call, r[16].uw[0]));
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x121028, 0x15ea08)) // sceVif1PkAddGsAD
                return;
        L15ea08:
            f[12] = word(call, r[23].uw[0]);
            if (call.callGuest(8, 0x10e640, 0x15ea14)) // __fixunssfdi
                return;
        L15ea14:
            r[16] = r[2];
            f[12] = word(call, r[30].uw[0]);
            if (call.callGuest(8, 0x10e640, 0x15ea24)) // __fixunssfdi
                return;
        L15ea24:
            r[2].ud[0] = r[2].ud[0] << 16;
            r[6].ud[0] = r[16].ud[0] | r[2].ud[0];
            r[4] = r[19];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15ea3c)) // sceVif1PkAddGsAD
                return;
        L15ea3c:
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[19];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15ea54)) // sceVif1PkAddGsAD
                return;
        L15ea54:
            r[2].ud[0] = sx(call.gpRelative(-0x7410));
            r[4] = r[19];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x15ea6c)) // sceVif1PkAddGsAD
                return;
        L15ea6c:
            r[4] = r[19];
            if (call.callGuest(8, 0x120ed8, 0x15ea78)) // sceVif1PkCloseGifTag
                return;
        L15ea78:
            r[4] = r[19];
            if (call.callGuest(8, 0x120e90, 0x15ea84)) // sceVif1PkCloseDirectCode
                return;
        }
    L15ea84:
        f[24] = word(call, call.sp() + 0x10);
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x15e540, 0x15e5b8, 0x15e5c8, 0x15e5e0, 0x15e5fc, 0x15e610, 0x15e6a8, 0x15e788, 0x15e7a4, 0x15e7c4,
               0x15e7d4, 0x15e7e8, 0x15e814, 0x15e778, 0x15e85c, 0x15e888, 0x15e89c, 0x15e8c4, 0x15e8d0, 0x15e8e0,
               0x15e8f8, 0x15e928, 0x15e938, 0x15e94c, 0x15e964, 0x15e994, 0x15e9a4, 0x15e9b8, 0x15e9d0, 0x15ea08,
               0x15ea14, 0x15ea24, 0x15ea3c, 0x15ea54, 0x15ea6c, 0x15ea78, 0x15ea84);
    DC_REPLACED(0x15e540);

    // set2DSpriteRot(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, int, int, float, unsigned char,
    // unsigned char, unsigned char, unsigned char): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sinf, cosf, fptosi, __fixunssfdi and others.
    DC_ROUTINE(0x15ead0, "set2DSpriteRot__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iifUcUcUcUc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x15eb48: goto L15eb48;
        case 0x15eb58: goto L15eb58;
        case 0x15eb70: goto L15eb70;
        case 0x15eb8c: goto L15eb8c;
        case 0x15eba0: goto L15eba0;
        case 0x15ec38: goto L15ec38;
        case 0x15ed10: goto L15ed10;
        case 0x15ed30: goto L15ed30;
        case 0x15ed50: goto L15ed50;
        case 0x15ed64: goto L15ed64;
        case 0x15ed78: goto L15ed78;
        case 0x15edb8: goto L15edb8;
        case 0x15ed00: goto L15ed00;
        case 0x15edf8: goto L15edf8;
        case 0x15ee40: goto L15ee40;
        case 0x15ee54: goto L15ee54;
        case 0x15ee7c: goto L15ee7c;
        case 0x15ee88: goto L15ee88;
        case 0x15ee98: goto L15ee98;
        case 0x15eeb0: goto L15eeb0;
        case 0x15eee0: goto L15eee0;
        case 0x15eef0: goto L15eef0;
        case 0x15ef04: goto L15ef04;
        case 0x15ef1c: goto L15ef1c;
        case 0x15ef4c: goto L15ef4c;
        case 0x15ef5c: goto L15ef5c;
        case 0x15ef70: goto L15ef70;
        case 0x15ef88: goto L15ef88;
        case 0x15efc0: goto L15efc0;
        case 0x15efd0: goto L15efd0;
        case 0x15efe4: goto L15efe4;
        case 0x15effc: goto L15effc;
        case 0x15f014: goto L15f014;
        case 0x15f02c: goto L15f02c;
        case 0x15f038: goto L15f038;
        case 0x15f044: goto L15f044;
        default: break;
        }
        call.open(0x100, saves);
        word(call, call.sp() + 0x10) = f[24];
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[22] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[20] = r[8];
        r[16] = r[9];
        f[20] = f[12];
        r[23] = r[10];
        r[30] = r[11];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xfc) = r[2].uw[0];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x15eb48)) // sceVif1PkCnt
            return;
    L15eb48:
        r[4] = r[19];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x15eb58)) // sceVif1PkOpenDirectCode
            return;
    L15eb58:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[19];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x15eb70)) // sceVif1PkOpenGifTag
            return;
    L15eb70:
        r[2].ud[0] = sx(gpWord(call, -0x7908));
        r[2].ud[0] = r[2].ud[0] << 5;
        r[6].ud[0] = r[2].ud[0] | 0x41;
        r[4] = r[19];
        r[5].ud[0] = 0x14;
        if (call.callGuest(8, 0x121028, 0x15eb8c)) // sceVif1PkAddGsAD
            return;
    L15eb8c:
        r[4] = r[19];
        r[5] = {};
        r[6].ud[0] = 0x1d4;
        if (call.callGuest(8, 0x121028, 0x15eba0)) // sceVif1PkAddGsAD
            return;
    L15eba0:
        r[3].ud[0] = sx(call.sp() + 0xe8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0xe8);
        r[5].ud[0] = 0 & 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
        byte(call, call.sp() + 0xe8) = static_cast<uint8_t>(r[4].uw[0]);
        r[6].ud[0] = half(call, call.sp() + 0xe8);
        r[4].ud[0] = 0 & 0xff;
        r[5].ud[0] = sx(r[4].uw[0] << 4);
        r[4].ud[0] = sx(0xfffff00f);
        r[4].ud[0] = r[6].ud[0] & r[4].ud[0];
        r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
        half(call, call.sp() + 0xe8) = static_cast<uint16_t>(r[4].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0xe8);
        r[6].ud[0] = 0 + 0x2;
        r[4].ud[0] = sx(0xfffffff1);
        r[4].ud[0] = r[5].ud[0] & r[4].ud[0];
        r[4].ud[0] = r[4].ud[0] | r[6].ud[0];
        byte(call, call.sp() + 0xe8) = static_cast<uint8_t>(r[4].uw[0]);
        r[7].ud[0] = sx(call.sp() + 0xea);
        r[5].ud[0] = byte(call, r[7].uw[0]);
        r[4].ud[0] = 0 + 0x1;
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, r[7].uw[0]);
        r[2].ud[0] = sx(0xfffffff9);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[19];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[3].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15ec38)) // sceVif1PkAddGsAD
            return;
    L15ec38:
        r[3].ud[0] = sx(call.sp() + 0xf0);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0xf4);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0xf4) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sx(0 - r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(call.sp() + 0xc8);
        word(call, r[2].uw[0]) = f[0];
        word(call, call.sp() + 0xc0) = f[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(call.sp() + 0xcc);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = sx(call.sp() + 0xc4);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = sx(0 - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(call.sp() + 0xd4);
        word(call, r[2].uw[0]) = f[0];
        word(call, call.sp() + 0xd0) = f[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(call.sp() + 0xdc);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = sx(call.sp() + 0xd8);
        word(call, r[2].uw[0]) = f[0];
        r[21] = {};
        goto L15edd4;
    L15ed00:
        r[20].ud[0] = sx(r[21].uw[0] << 2);
        f[12] = f[20];
        if (call.callGuest(8, 0x11d8a0, 0x15ed10)) // sinf
            return;
    L15ed10:
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        r[16].ud[0] = sx(r[2].uw[0] + 0xd0);
        f[23] = word(call, r[16].uw[0]);
        f[1] = f[23] ^ 0x80000000;
        f[21] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x11d6b0, 0x15ed30)) // cosf
            return;
    L15ed30:
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        r[20].ud[0] = sx(r[2].uw[0] + 0xc0);
        f[24] = word(call, r[20].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[24], f[0]);
        f[22] = bozo::fsub(call.ctx, f[21], f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x11d8a0, 0x15ed50)) // sinf
            return;
    L15ed50:
        f[1] = f[24] ^ 0x80000000;
        f[21] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x11d6b0, 0x15ed64)) // cosf
            return;
    L15ed64:
        f[0] = bozo::fmul(call.ctx, f[23], f[0]);
        f[21] = bozo::fadd(call.ctx, f[21], f[0]);
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x15ed78)) // fptosi
            return;
    L15ed78:
        r[3].ud[0] = sx(word(call, r[18].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[20].uw[0]) = f[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[20].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[21]);
        if (call.callGuest(8, 0x1110b0, 0x15edb8)) // fptosi
            return;
    L15edb8:
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[16].uw[0]) = f[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
    L15edd4:
        r[2].ud[0] = sd(r[21].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x15ed00))
                return;
            goto L15ed00;
        }
        r[2].ud[0] = sx(call.sp() + 0xf0);
        r[4] = r[19];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15edf8)) // sceVif1PkAddGsAD
            return;
    L15edf8:
        r[3].ud[0] = r[23].ud[0] & 0xff;
        r[2].ud[0] = r[30].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] << 8;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = byte(call, call.sp() + 0x100);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = byte(call, call.sp() + 0x108);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(call.sp() + 0xfc);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x15ee40)) // sceVif1PkAddGsAD
            return;
    L15ee40:
        r[4] = r[19];
        r[5].ud[0] = 6;
        r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[22].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15ee54)) // sceVif1PkAddGsAD
            return;
    L15ee54:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x15ee7c)) // sceVif1PkAddGsAD
            return;
    L15ee7c:
        f[12] = word(call, call.sp() + 0xc0);
        if (call.callGuest(8, 0x10e640, 0x15ee88)) // __fixunssfdi
            return;
    L15ee88:
        r[16] = r[2];
        f[12] = word(call, call.sp() + 0xd0);
        if (call.callGuest(8, 0x10e640, 0x15ee98)) // __fixunssfdi
            return;
    L15ee98:
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[16].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15eeb0)) // sceVif1PkAddGsAD
            return;
    L15eeb0:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x15eee0)) // sceVif1PkAddGsAD
            return;
    L15eee0:
        r[2].ud[0] = sx(call.sp() + 0xc4);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x15eef0)) // __fixunssfdi
            return;
    L15eef0:
        r[16] = r[2];
        r[2].ud[0] = sx(call.sp() + 0xd4);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x15ef04)) // __fixunssfdi
            return;
    L15ef04:
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[16].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15ef1c)) // sceVif1PkAddGsAD
            return;
    L15ef1c:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x15ef4c)) // sceVif1PkAddGsAD
            return;
    L15ef4c:
        r[2].ud[0] = sx(call.sp() + 0xc8);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x15ef5c)) // __fixunssfdi
            return;
    L15ef5c:
        r[16] = r[2];
        r[2].ud[0] = sx(call.sp() + 0xd8);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x15ef70)) // __fixunssfdi
            return;
    L15ef70:
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[16].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15ef88)) // sceVif1PkAddGsAD
            return;
    L15ef88:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x15efc0)) // sceVif1PkAddGsAD
            return;
    L15efc0:
        r[2].ud[0] = sx(call.sp() + 0xcc);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x15efd0)) // __fixunssfdi
            return;
    L15efd0:
        r[16] = r[2];
        r[2].ud[0] = sx(call.sp() + 0xdc);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x15efe4)) // __fixunssfdi
            return;
    L15efe4:
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[16].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x15effc)) // sceVif1PkAddGsAD
            return;
    L15effc:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[19];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15f014)) // sceVif1PkAddGsAD
            return;
    L15f014:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[19];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x15f02c)) // sceVif1PkAddGsAD
            return;
    L15f02c:
        r[4] = r[19];
        if (call.callGuest(8, 0x120ed8, 0x15f038)) // sceVif1PkCloseGifTag
            return;
    L15f038:
        r[4] = r[19];
        if (call.callGuest(8, 0x120e90, 0x15f044)) // sceVif1PkCloseDirectCode
            return;
    L15f044:
        f[24] = word(call, call.sp() + 0x10);
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x15ead0, 0x15eb48, 0x15eb58, 0x15eb70, 0x15eb8c, 0x15eba0, 0x15ec38, 0x15ed10, 0x15ed30, 0x15ed50,
               0x15ed64, 0x15ed78, 0x15edb8, 0x15ed00, 0x15edf8, 0x15ee40, 0x15ee54, 0x15ee7c, 0x15ee88, 0x15ee98,
               0x15eeb0, 0x15eee0, 0x15eef0, 0x15ef04, 0x15ef1c, 0x15ef4c, 0x15ef5c, 0x15ef70, 0x15ef88, 0x15efc0,
               0x15efd0, 0x15efe4, 0x15effc, 0x15f014, 0x15f02c, 0x15f038, 0x15f044);
    DC_REPLACED(0x15ead0);

    // set2DSpriteRot(sceVif1Packet *, CTexture *, const CRect<i> &, const CRect<i> &, int, int, float, unsigned char):
    // it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, cosf, sinf, fptosi,
    // __fixunssfdi and others.
    DC_ROUTINE(0x1831d0, "set2DSpriteRot__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iifUc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x183244: goto L183244;
        case 0x183254: goto L183254;
        case 0x18326c: goto L18326c;
        case 0x183280: goto L183280;
        case 0x183294: goto L183294;
        case 0x18332c: goto L18332c;
        case 0x183404: goto L183404;
        case 0x183420: goto L183420;
        case 0x183440: goto L183440;
        case 0x183450: goto L183450;
        case 0x183464: goto L183464;
        case 0x1834a4: goto L1834a4;
        case 0x1833f4: goto L1833f4;
        case 0x1834e4: goto L1834e4;
        case 0x183518: goto L183518;
        case 0x18352c: goto L18352c;
        case 0x183554: goto L183554;
        case 0x183560: goto L183560;
        case 0x183570: goto L183570;
        case 0x183588: goto L183588;
        case 0x1835b8: goto L1835b8;
        case 0x1835c8: goto L1835c8;
        case 0x1835dc: goto L1835dc;
        case 0x1835f4: goto L1835f4;
        case 0x183624: goto L183624;
        case 0x183634: goto L183634;
        case 0x183648: goto L183648;
        case 0x183660: goto L183660;
        case 0x183698: goto L183698;
        case 0x1836a8: goto L1836a8;
        case 0x1836b8: goto L1836b8;
        case 0x1836d0: goto L1836d0;
        case 0x1836e8: goto L1836e8;
        case 0x183700: goto L183700;
        case 0x18370c: goto L18370c;
        case 0x183718: goto L183718;
        default: break;
        }
        call.open(0x100, saves);
        word(call, call.sp() + 0x10) = f[24];
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[22] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[20] = r[8];
        r[16] = r[9];
        f[20] = f[12];
        r[23] = r[10];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xfc) = r[2].uw[0];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x183244)) // sceVif1PkCnt
            return;
    L183244:
        r[4] = r[19];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x183254)) // sceVif1PkOpenDirectCode
            return;
    L183254:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[19];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x18326c)) // sceVif1PkOpenGifTag
            return;
    L18326c:
        r[4] = r[19];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = 0x41;
        if (call.callGuest(8, 0x121028, 0x183280)) // sceVif1PkAddGsAD
            return;
    L183280:
        r[4] = r[19];
        r[5] = {};
        r[6].ud[0] = 0x1d4;
        if (call.callGuest(8, 0x121028, 0x183294)) // sceVif1PkAddGsAD
            return;
    L183294:
        r[3].ud[0] = sx(call.sp() + 0xe8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0xe8);
        r[5].ud[0] = 0 & 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
        byte(call, call.sp() + 0xe8) = static_cast<uint8_t>(r[4].uw[0]);
        r[6].ud[0] = half(call, call.sp() + 0xe8);
        r[4].ud[0] = 0 & 0xff;
        r[5].ud[0] = sx(r[4].uw[0] << 4);
        r[4].ud[0] = sx(0xfffff00f);
        r[4].ud[0] = r[6].ud[0] & r[4].ud[0];
        r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
        half(call, call.sp() + 0xe8) = static_cast<uint16_t>(r[4].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0xe8);
        r[6].ud[0] = 0 + 0x2;
        r[4].ud[0] = sx(0xfffffff1);
        r[4].ud[0] = r[5].ud[0] & r[4].ud[0];
        r[4].ud[0] = r[4].ud[0] | r[6].ud[0];
        byte(call, call.sp() + 0xe8) = static_cast<uint8_t>(r[4].uw[0]);
        r[7].ud[0] = sx(call.sp() + 0xea);
        r[5].ud[0] = byte(call, r[7].uw[0]);
        r[4].ud[0] = 0 + 0x1;
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[4].ud[0];
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, r[7].uw[0]);
        r[2].ud[0] = sx(0xfffffff9);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[19];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[3].uw[0]);
        if (call.callGuest(8, 0x121028, 0x18332c)) // sceVif1PkAddGsAD
            return;
    L18332c:
        r[3].ud[0] = sx(call.sp() + 0xf0);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0xf4);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0xf4) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sx(0 - r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(call.sp() + 0xc8);
        word(call, r[2].uw[0]) = f[0];
        word(call, call.sp() + 0xc0) = f[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(call.sp() + 0xcc);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = sx(call.sp() + 0xc4);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = sx(0 - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(call.sp() + 0xd4);
        word(call, r[2].uw[0]) = f[0];
        word(call, call.sp() + 0xd0) = f[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[30].ud[0] = sx(call.sp() + 0xdc);
        word(call, r[30].uw[0]) = f[0];
        r[2].ud[0] = sx(call.sp() + 0xd8);
        word(call, r[2].uw[0]) = f[0];
        r[21] = {};
        goto L1834c0;
    L1833f4:
        r[20].ud[0] = sx(r[21].uw[0] << 2);
        f[12] = f[20];
        if (call.callGuest(8, 0x11d6b0, 0x183404)) // cosf
            return;
    L183404:
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        r[16].ud[0] = sx(r[2].uw[0] + 0xd0);
        f[23] = word(call, r[16].uw[0]);
        f[21] = bozo::fmul(call.ctx, f[23], f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x11d8a0, 0x183420)) // sinf
            return;
    L183420:
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        r[20].ud[0] = sx(r[2].uw[0] + 0xc0);
        f[24] = word(call, r[20].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[24], f[0]);
        f[22] = bozo::fadd(call.ctx, f[21], f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x11d6b0, 0x183440)) // cosf
            return;
    L183440:
        f[21] = bozo::fmul(call.ctx, f[24], f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x11d8a0, 0x183450)) // sinf
            return;
    L183450:
        f[0] = bozo::fmul(call.ctx, f[23], f[0]);
        f[21] = bozo::fsub(call.ctx, f[21], f[0]);
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x183464)) // fptosi
            return;
    L183464:
        r[3].ud[0] = sx(word(call, r[18].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[20].uw[0]) = f[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[20].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[21]);
        if (call.callGuest(8, 0x1110b0, 0x1834a4)) // fptosi
            return;
    L1834a4:
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[16].uw[0]) = f[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
    L1834c0:
        r[2].ud[0] = sd(r[21].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1833f4))
                return;
            goto L1833f4;
        }
        r[2].ud[0] = sx(call.sp() + 0xf0);
        r[4] = r[19];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1834e4)) // sceVif1PkAddGsAD
            return;
    L1834e4:
        r[2].ud[0] = r[23].ud[0] & 0xff;
        r[3].ud[0] = r[2].ud[0] << 24;
        r[2].ud[0] = 0x800000;
        r[2].ud[0] = r[2].ud[0] | 0x8080;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = sx(call.sp() + 0xfc);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x183518)) // sceVif1PkAddGsAD
            return;
    L183518:
        r[4] = r[19];
        r[5].ud[0] = 6;
        r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[22].uw[0]);
        if (call.callGuest(8, 0x121028, 0x18352c)) // sceVif1PkAddGsAD
            return;
    L18352c:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x183554)) // sceVif1PkAddGsAD
            return;
    L183554:
        f[12] = word(call, call.sp() + 0xc0);
        if (call.callGuest(8, 0x10e640, 0x183560)) // __fixunssfdi
            return;
    L183560:
        r[16] = r[2];
        f[12] = word(call, call.sp() + 0xd0);
        if (call.callGuest(8, 0x10e640, 0x183570)) // __fixunssfdi
            return;
    L183570:
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[16].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x183588)) // sceVif1PkAddGsAD
            return;
    L183588:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x1835b8)) // sceVif1PkAddGsAD
            return;
    L1835b8:
        r[2].ud[0] = sx(call.sp() + 0xc4);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x1835c8)) // __fixunssfdi
            return;
    L1835c8:
        r[16] = r[2];
        r[2].ud[0] = sx(call.sp() + 0xd4);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x1835dc)) // __fixunssfdi
            return;
    L1835dc:
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[16].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x1835f4)) // sceVif1PkAddGsAD
            return;
    L1835f4:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x183624)) // sceVif1PkAddGsAD
            return;
    L183624:
        r[2].ud[0] = sx(call.sp() + 0xc8);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x183634)) // __fixunssfdi
            return;
    L183634:
        r[16] = r[2];
        r[2].ud[0] = sx(call.sp() + 0xd8);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x183648)) // __fixunssfdi
            return;
    L183648:
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[16].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x183660)) // sceVif1PkAddGsAD
            return;
    L183660:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x183698)) // sceVif1PkAddGsAD
            return;
    L183698:
        r[2].ud[0] = sx(call.sp() + 0xcc);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x1836a8)) // __fixunssfdi
            return;
    L1836a8:
        r[16] = r[2];
        f[12] = word(call, r[30].uw[0]);
        if (call.callGuest(8, 0x10e640, 0x1836b8)) // __fixunssfdi
            return;
    L1836b8:
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[16].ud[0] | r[2].ud[0];
        r[4] = r[19];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x1836d0)) // sceVif1PkAddGsAD
            return;
    L1836d0:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[19];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1836e8)) // sceVif1PkAddGsAD
            return;
    L1836e8:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[19];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x183700)) // sceVif1PkAddGsAD
            return;
    L183700:
        r[4] = r[19];
        if (call.callGuest(8, 0x120ed8, 0x18370c)) // sceVif1PkCloseGifTag
            return;
    L18370c:
        r[4] = r[19];
        if (call.callGuest(8, 0x120e90, 0x183718)) // sceVif1PkCloseDirectCode
            return;
    L183718:
        f[24] = word(call, call.sp() + 0x10);
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1831d0, 0x183244, 0x183254, 0x18326c, 0x183280, 0x183294, 0x18332c, 0x183404, 0x183420, 0x183440,
               0x183450, 0x183464, 0x1834a4, 0x1833f4, 0x1834e4, 0x183518, 0x18352c, 0x183554, 0x183560, 0x183570,
               0x183588, 0x1835b8, 0x1835c8, 0x1835dc, 0x1835f4, 0x183624, 0x183634, 0x183648, 0x183660, 0x183698,
               0x1836a8, 0x1836b8, 0x1836d0, 0x1836e8, 0x183700, 0x18370c, 0x183718);
    DC_REPLACED(0x1831d0);
}
