// CFireOmni: the fire effect's set-up (FireCreate: its flames' textures and blend tables, made once from the texture
// manager's) and its raster draw (DrawRaster: the flame sprites, set3DSprite and MGRotTransPers3DSprite, with the GS
// alpha and Z registers set in the draw packet: GS packets the original writes in RAM).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

    // void CFireOmni::FireCreate(): the fire's textures and their blend made.
    DC_ROUTINE(0x1617c0, "FireCreate__9CFireOmniFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1617f4: goto L1617f4;
        case 0x161818: goto L161818;
        case 0x161850: goto L161850;
        case 0x161898: goto L161898;
        case 0x1618dc: goto L1618dc;
        case 0x1618fc: goto L1618fc;
        case 0x161950: goto L161950;
        case 0x161974: goto L161974;
        case 0x16198c: goto L16198c;
        case 0x1619c4: goto L1619c4;
        case 0x161a08: goto L161a08;
        case 0x161a28: goto L161a28;
        case 0x161a7c: goto L161a7c;
        default: break;
        }
        call.open(0xe0, saves);
        r[18] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a0c0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1617f4)) // CTextureManager::GetTexture
            return;
    L1617f4:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[12] = DC_FIELD(CFireOmni, flameFrame, call.ram, r[18].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x161818)) // fptosi
                    return;
            L161818:
                r[16].ud[0] = r[2].ud[0] & 0x3;
                if (sd(r[2].ud[0]) < 0)
                {
                    if (r[16].ud[0] != 0)
                    {
                        r[16].ud[0] = sx(r[16].uw[0] - 0x4);
                    }
                }
                r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a0c8;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x161850)) // CTextureManager::GetTexture
                    return;
            L161850:
                r[3].ud[0] = sx(call.sp() + 0xd0);
                r[2].ud[0] = dword(call, r[2].uw[0] + 0x28);
                dword(call, r[3].uw[0]) = r[2].ud[0];
                r[2].ud[0] = sx(r[16].uw[0] << 6);
                word(call, call.sp() + 0x80) = r[2].uw[0];
                r[2].ud[0] = sx(r[17].uw[0] << 6);
                word(call, call.sp() + 0x84) = r[2].uw[0];
                r[2].ud[0] = 0x40;
                word(call, call.sp() + 0x88) = r[2].uw[0];
                word(call, call.sp() + 0x8c) = r[2].uw[0];
                word(call, call.sp() + 0x70) = 0;
                word(call, call.sp() + 0x74) = 0;
                r[2].ud[0] = 0x80;
                word(call, call.sp() + 0x78) = r[2].uw[0];
                word(call, call.sp() + 0x7c) = r[2].uw[0];
                f[12] = DC_FIELD(CFireOmni, scroll, call.ram, r[18].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x161898)) // fptosi
                    return;
            L161898:
                word(call, call.sp() + 0x60) = 0;
                word(call, call.sp() + 0x64) = r[2].uw[0];
                r[3].ud[0] = 0x80;
                word(call, call.sp() + 0x68) = r[3].uw[0];
                r[2].ud[0] = 0x40;
                word(call, call.sp() + 0x6c) = r[2].uw[0];
                word(call, call.sp() + 0x50) = 0;
                word(call, call.sp() + 0x54) = 0;
                word(call, call.sp() + 0x58) = r[3].uw[0];
                word(call, call.sp() + 0x5c) = r[3].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a0d0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1618dc)) // CTextureManager::GetTexture
                    return;
            L1618dc:
                r[16] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a0c0;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1618fc)) // CTextureManager::GetTexture
                    return;
            L1618fc:
                r[3].ud[0] = sx(call.sp() + 0x70);
                dword(call, call.sp()) = r[3].ud[0];
                r[3].ud[0] = sx(call.sp() + 0x80);
                dword(call, call.sp() + 0x8) = r[3].ud[0];
                r[3].ud[0] = half(call, call.sp() + 0xd0);
                r[5].ud[0] = r[3].ud[0] & 0x3fff;
                r[3].ud[0] = dword(call, call.sp() + 0xd0);
                r[3].ud[0] = r[3].ud[0] << 44;
                r[3].ud[0] = r[3].ud[0] >> 58;
                r[6].ud[0] = r[3].ud[0] << 32;
                r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 32);
                r[3].ud[0] = half(call, call.sp() + 0xd2);
                r[3].ud[0] = r[3].ud[0] << 54;
                r[7].ud[0] = r[3].ud[0] >> 58;
                r[4].ud[0] = 0;
                r[8] = r[16];
                r[9].ud[0] = sx(call.sp() + 0x50);
                r[10].ud[0] = sx(call.sp() + 0x60);
                r[11] = r[2];
                if (call.callGuest(8, 0x162580, 0x161950)) // blendTextuer
                    return;
            L161950:
                goto L161a7c;
            }
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a0c8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x161974)) // CTextureManager::GetTexture
                return;
        L161974:
            r[3].ud[0] = sx(call.sp() + 0xd8);
            r[2].ud[0] = dword(call, r[2].uw[0] + 0x28);
            dword(call, r[3].uw[0]) = r[2].ud[0];
            f[12] = DC_FIELD(CFireOmni, flameFrame, call.ram, r[18].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x16198c)) // fptosi
                return;
        L16198c:
            r[2].ud[0] = sx(r[2].uw[0] << 6);
            word(call, call.sp() + 0xc0) = 0;
            word(call, call.sp() + 0xc4) = r[2].uw[0];
            r[2].ud[0] = 0x40;
            word(call, call.sp() + 0xc8) = r[2].uw[0];
            word(call, call.sp() + 0xcc) = r[2].uw[0];
            word(call, call.sp() + 0xb0) = 0;
            word(call, call.sp() + 0xb4) = 0;
            r[2].ud[0] = 0x80;
            word(call, call.sp() + 0xb8) = r[2].uw[0];
            word(call, call.sp() + 0xbc) = r[2].uw[0];
            f[12] = DC_FIELD(CFireOmni, scroll, call.ram, r[18].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1619c4)) // fptosi
                return;
        L1619c4:
            word(call, call.sp() + 0xa0) = 0;
            word(call, call.sp() + 0xa4) = r[2].uw[0];
            r[3].ud[0] = 0x80;
            word(call, call.sp() + 0xa8) = r[3].uw[0];
            r[2].ud[0] = 0x40;
            word(call, call.sp() + 0xac) = r[2].uw[0];
            word(call, call.sp() + 0x90) = 0;
            word(call, call.sp() + 0x94) = 0;
            word(call, call.sp() + 0x98) = r[3].uw[0];
            word(call, call.sp() + 0x9c) = r[3].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a0d0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x161a08)) // CTextureManager::GetTexture
                return;
        L161a08:
            r[16] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a0c0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x161a28)) // CTextureManager::GetTexture
                return;
        L161a28:
            r[3].ud[0] = sx(call.sp() + 0xb0);
            dword(call, call.sp()) = r[3].ud[0];
            r[3].ud[0] = sx(call.sp() + 0xc0);
            dword(call, call.sp() + 0x8) = r[3].ud[0];
            r[3].ud[0] = half(call, call.sp() + 0xd8);
            r[5].ud[0] = r[3].ud[0] & 0x3fff;
            r[3].ud[0] = dword(call, call.sp() + 0xd8);
            r[3].ud[0] = r[3].ud[0] << 44;
            r[3].ud[0] = r[3].ud[0] >> 58;
            r[6].ud[0] = r[3].ud[0] << 32;
            r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 32);
            r[3].ud[0] = half(call, call.sp() + 0xda);
            r[3].ud[0] = r[3].ud[0] << 54;
            r[7].ud[0] = r[3].ud[0] >> 58;
            r[4].ud[0] = 0;
            r[8] = r[16];
            r[9].ud[0] = sx(call.sp() + 0x90);
            r[10].ud[0] = sx(call.sp() + 0xa0);
            r[11] = r[2];
            if (call.callGuest(8, 0x162580, 0x161a7c)) // blendTextuer
                return;
        }
    L161a7c:
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1617c0, 0x1617f4, 0x161818, 0x161850, 0x161898, 0x1618dc, 0x1618fc, 0x161950, 0x161974, 0x16198c,
               0x1619c4, 0x161a08, 0x161a28, 0x161a7c);

    // void CFireOmni::DrawRaster(): the fire's flames drawn as sprites.
    DC_ROUTINE(0x162310, "DrawRaster__9CFireOmniFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x162388: goto L162388;
        case 0x162438: goto L162438;
        case 0x162498: goto L162498;
        case 0x1624f4: goto L1624f4;
        case 0x162540: goto L162540;
        case 0x162558: goto L162558;
        default: break;
        }
        call.open(0xf0, saves);
        r[20] = r[4];
        f[0] = DC_FIELD(CFireOmni, posX, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0x60) = f[0];
        f[1] = DC_FIELD(CFireOmni, posY, call.ram, r[4].uw[0]);
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x64) = f[0];
        f[0] = DC_FIELD(CFireOmni, posZ, call.ram, r[4].uw[0]);
        word(call, call.sp() + 0x68) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[2].ud[0] = 0x41700000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41800000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x162388)) // MGRotTransPers3DSprite
            return;
    L162388:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(word(call, call.sp() + 0x70));
            r[2].ud[0] = sx(r[3].uw[0] - 0x6c00);
            r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[4].ud[0] = sx(word(call, call.sp() + 0x74));
            r[2].ud[0] = sx(r[4].uw[0] - 0x7900);
            r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 3));
            r[2].ud[0] = sx(word(call, call.sp() + 0x80));
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[18].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[2].ud[0] = sx(word(call, call.sp() + 0x84));
            r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
            r[19].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[19].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[19].uw[0]) >> 1));
            r[2].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
            r[1].ud[0] = sd(r[2].ud[0]) < 640 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 640 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x27f;
                    r[18].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
                }
            }
            if (sd(r[16].ud[0]) < 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
                if (sd(r[2].ud[0]) > 0)
                {
                    r[18] = r[2];
                    r[16] = {};
                }
            }
            if (sd(r[17].ud[0]) <= 0)
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 1));
                r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[17] = {};
            }
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a0c8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x162438)) // CTextureManager::GetTexture
                return;
        L162438:
            r[3].ud[0] = sx(call.sp() + 0xe8);
            r[2].ud[0] = dword(call, r[2].uw[0] + 0x28);
            dword(call, r[3].uw[0]) = r[2].ud[0];
            word(call, call.sp() + 0xb0) = 0;
            word(call, call.sp() + 0xb4) = 0;
            r[2].ud[0] = 0x40;
            word(call, call.sp() + 0xb8) = r[2].uw[0];
            word(call, call.sp() + 0xbc) = r[2].uw[0];
            word(call, call.sp() + 0xa0) = 0;
            word(call, call.sp() + 0xa4) = 0;
            word(call, call.sp() + 0xa8) = r[18].uw[0];
            word(call, call.sp() + 0xac) = r[19].uw[0];
            word(call, call.sp() + 0x90) = r[16].uw[0];
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 1));
            word(call, call.sp() + 0x94) = r[2].uw[0];
            word(call, call.sp() + 0x98) = r[18].uw[0];
            word(call, call.sp() + 0x9c) = r[19].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a0e8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x162498)) // CTextureManager::GetTexture
                return;
        L162498:
            r[3].ud[0] = sx(word(call, call.sp() + 0x78));
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 4));
            f[0] = r[3].uw[0];
            f[12] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = half(call, call.sp() + 0xe8);
            r[5].ud[0] = r[3].ud[0] & 0x3fff;
            r[3].ud[0] = dword(call, call.sp() + 0xe8);
            r[3].ud[0] = r[3].ud[0] << 44;
            r[3].ud[0] = r[3].ud[0] >> 58;
            r[6].ud[0] = r[3].ud[0] << 32;
            r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 32);
            r[3].ud[0] = half(call, call.sp() + 0xea);
            r[3].ud[0] = r[3].ud[0] << 54;
            r[7].ud[0] = r[3].ud[0] >> 58;
            r[4].ud[0] = 0;
            r[8].ud[0] = sx(call.sp() + 0x90);
            r[9] = r[2];
            r[10].ud[0] = sx(call.sp() + 0xa0);
            r[11].ud[0] = sx(call.sp() + 0xb0);
            f[13] = DC_FIELD(CFireOmni, rasterPhase, call.ram, r[20].uw[0]);
            if (call.callGuest(8, 0x162d80, 0x1624f4)) // blendTextuerTest
                return;
        L1624f4:
            r[2].ud[0] = 1;
            word(call, call.sp() + 0xd0) = r[2].uw[0];
            word(call, call.sp() + 0xd4) = r[2].uw[0];
            r[2].ud[0] = sx(r[18].uw[0] - 0x2);
            word(call, call.sp() + 0xd8) = r[2].uw[0];
            r[2].ud[0] = sx(r[19].uw[0] - 0x2);
            word(call, call.sp() + 0xdc) = r[2].uw[0];
            word(call, call.sp() + 0xc0) = r[16].uw[0];
            word(call, call.sp() + 0xc4) = r[17].uw[0];
            word(call, call.sp() + 0xc8) = r[18].uw[0];
            r[2].ud[0] = sx(r[19].uw[0] << 1);
            word(call, call.sp() + 0xcc) = r[2].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a0c8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x162540)) // CTextureManager::GetTexture
                return;
        L162540:
            r[4].ud[0] = 0;
            r[5] = r[2];
            r[6].ud[0] = sx(call.sp() + 0xc0);
            r[7].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x15c000, 0x162558)) // set2DSprite
                return;
        }
    L162558:
        goto out;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x162310, 0x162388, 0x162438, 0x162498, 0x1624f4, 0x162540, 0x162558);

    // void CFireOmni::DrawFire(int, int, CCamera *, float *, float, int, float): the fire drawn: its flames as 3D
    // sprites with fog, their blend (blendTextuer) and the GS registers set in the packet.
    DC_ROUTINE(0x161ac0, "DrawFire__9CFireOmniFiiP7CCameraPffif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x161b34: goto L161b34;
        case 0x161b60: goto L161b60;
        case 0x161b74: goto L161b74;
        case 0x161b84: goto L161b84;
        case 0x161b98: goto L161b98;
        case 0x161ba8: goto L161ba8;
        case 0x161bbc: goto L161bbc;
        case 0x161be4: goto L161be4;
        case 0x161bf4: goto L161bf4;
        case 0x161c0c: goto L161c0c;
        case 0x161c20: goto L161c20;
        case 0x161c6c: goto L161c6c;
        case 0x161ca4: goto L161ca4;
        case 0x161d24: goto L161d24;
        case 0x161d30: goto L161d30;
        case 0x161d3c: goto L161d3c;
        case 0x161d9c: goto L161d9c;
        case 0x161ddc: goto L161ddc;
        case 0x161e14: goto L161e14;
        case 0x161e30: goto L161e30;
        case 0x161e40: goto L161e40;
        case 0x161e58: goto L161e58;
        case 0x161e6c: goto L161e6c;
        case 0x161eb8: goto L161eb8;
        case 0x161ef0: goto L161ef0;
        case 0x161f70: goto L161f70;
        case 0x161f7c: goto L161f7c;
        case 0x161f88: goto L161f88;
        case 0x161fa0: goto L161fa0;
        case 0x161fb8: goto L161fb8;
        case 0x162070: goto L162070;
        case 0x162144: goto L162144;
        case 0x1621a0: goto L1621a0;
        case 0x1621b0: goto L1621b0;
        case 0x1621c0: goto L1621c0;
        case 0x1621d8: goto L1621d8;
        case 0x1621ec: goto L1621ec;
        case 0x162204: goto L162204;
        case 0x16221c: goto L16221c;
        case 0x162234: goto L162234;
        case 0x162240: goto L162240;
        case 0x16224c: goto L16224c;
        default: break;
        }
        call.open(0x170, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[17] = r[7];
        f[20] = f[12];
        r[16] = r[9];
        f[21] = f[13];
        r[2].ud[0] = sx(DC_FIELD(CFireOmni, texSet, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(DC_FIELD(CFireOmni, texture0, call.ram, r[21].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a0d8;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x161b34)) // CTextureManager::GetTexture
                    return;
            L161b34:
                DC_FIELD(CFireOmni, texture0, call.ram, r[21].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CFireOmni, texture1, call.ram, r[21].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29a0c8;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x161b60)) // CTextureManager::GetTexture
                    return;
            L161b60:
                DC_FIELD(CFireOmni, texture1, call.ram, r[21].uw[0]) = r[2].uw[0];
            }
        }
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x124670, 0x161b74)) // CCamera::GetPos
            return;
    L161b74:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1246a0, 0x161b84)) // CCamera::GetRef
            return;
    L161b84:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        r[6].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1217b8, 0x161b98)) // sceVu0SubVector
            return;
    L161b98:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x161ba8)) // sceVu0Normalize
            return;
    L161ba8:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        f[12] = f[21];
        if (call.callGuest(8, 0x1217e8, 0x161bbc)) // sceVu0ScaleVector
            return;
    L161bbc:
        r[2].ud[0] = sx(call.sp() + 0x16c);
        f[0] = gpWord(call, -0x78f8);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = r[16].ud[0] & 0x1;
        if (r[2].ud[0] != 0)
        {
            r[5] = {};
            goto L161d3c;
            if (call.callGuest(8, 0x120c80, 0x161be4)) // sceVif1PkCnt
                return;
        L161be4:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x161bf4)) // sceVif1PkOpenDirectCode
                return;
        L161bf4:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x161c0c)) // sceVif1PkOpenGifTag
                return;
        L161c0c:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x14;
            r[6].ud[0] = 0x61;
            if (call.callGuest(8, 0x121028, 0x161c20)) // sceVif1PkAddGsAD
                return;
        L161c20:
            r[6].ud[0] = sx(call.sp() + 0x150);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[2].ud[0] = byte(call, call.sp() + 0x150);
            r[3].ud[0] = 0 & 0x1;
            r[4].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x150) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = byte(call, call.sp() + 0x152);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x152) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[6].uw[0]);
            if (call.callGuest(8, 0x121028, 0x161c6c)) // sceVif1PkAddGsAD
                return;
        L161c6c:
            r[6].ud[0] = sx(call.sp() + 0x158);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x15c);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x15c) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[6].uw[0]);
            if (call.callGuest(8, 0x121028, 0x161ca4)) // sceVif1PkAddGsAD
                return;
        L161ca4:
            r[2].ud[0] = sx(call.sp() + 0x160);
            r[3].ud[0] = dword(call, call.gpRelative(-0x7408));
            dword(call, r[2].uw[0]) = r[3].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x160);
            r[6].ud[0] = 0 & 0x3;
            r[3].ud[0] = sx(0xfffffffc);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[6].ud[0];
            byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0x160);
            r[4].ud[0] = 0 + 0x8;
            r[3].ud[0] = sx(0xfffffff3);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0x160);
            r[4].ud[0] = sx(r[6].uw[0] << 4);
            r[3].ud[0] = sx(0xffffffcf);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0x160);
            r[4].ud[0] = 0 + 0x40;
            r[3].ud[0] = sx(0xffffff3f);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[3].uw[0]);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x42;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x161d24)) // sceVif1PkAddGsAD
                return;
        L161d24:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120ed8, 0x161d30)) // sceVif1PkCloseGifTag
                return;
        L161d30:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120e90, 0x161d3c)) // sceVif1PkCloseDirectCode
                return;
        L161d3c:
            f[0] = DC_FIELD(CFireOmni, posX, call.ram, r[21].uw[0]);
            word(call, call.sp() + 0xd0) = f[0];
            f[1] = DC_FIELD(CFireOmni, posY, call.ram, r[21].uw[0]);
            f[0] = gpWord(call, -0x7e14);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0xd4) = f[0];
            f[0] = DC_FIELD(CFireOmni, posZ, call.ram, r[21].uw[0]);
            word(call, call.sp() + 0xd8) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0xdc) = r[2].uw[0];
            r[2].ud[0] = 0x41900000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            r[2].ud[0] = 0x41100000;
            f[0] = r[2].uw[0];
            f[13] = bozo::fmul(call.ctx, f[0], f[20]);
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = 1;
            if (call.callGuest(8, 0x12e740, 0x161d9c)) // MGRotTransPers3DSprite
                return;
        L161d9c:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == r[3].ud[0])
            {
                word(call, call.sp() + 0x120) = 0;
                word(call, call.sp() + 0x124) = 0;
                r[2].ud[0] = 0x40;
                word(call, call.sp() + 0x128) = r[2].uw[0];
                word(call, call.sp() + 0x12c) = r[2].uw[0];
                r[4].ud[0] = 0;
                r[5].ud[0] = sx(DC_FIELD(CFireOmni, texture0, call.ram, r[21].uw[0]));
                r[6].ud[0] = sx(call.sp() + 0x120);
                r[7].ud[0] = sx(call.sp() + 0xe0);
                r[8].ud[0] = sx(call.sp() + 0xf0);
                r[9].ud[0] = sx(call.sp() + 0x16c);
                if (call.callGuest(8, 0x15dca0, 0x161ddc)) // set3DSpriteFog
                    return;
            L161ddc:
                r[2].ud[0] = 2;
                word(call, call.sp() + 0x130) = r[2].uw[0];
                word(call, call.sp() + 0x134) = r[2].uw[0];
                r[2].ud[0] = 0x7c;
                word(call, call.sp() + 0x138) = r[2].uw[0];
                word(call, call.sp() + 0x13c) = r[2].uw[0];
                r[4].ud[0] = 0;
                r[5].ud[0] = sx(DC_FIELD(CFireOmni, texture1, call.ram, r[21].uw[0]));
                r[6].ud[0] = sx(call.sp() + 0x130);
                r[7].ud[0] = sx(call.sp() + 0xe0);
                r[8].ud[0] = sx(call.sp() + 0xf0);
                r[9].ud[0] = sx(call.sp() + 0x16c);
                if (call.callGuest(8, 0x15dca0, 0x161e14)) // set3DSpriteFog
                    return;
            }
        }
    L161e14:
        r[2].ud[0] = r[16].ud[0] & 0x2;
        if (r[2].ud[0] != 0)
        {
            r[5] = {};
            goto L161f88;
            if (call.callGuest(8, 0x120c80, 0x161e30)) // sceVif1PkCnt
                return;
        L161e30:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x161e40)) // sceVif1PkOpenDirectCode
                return;
        L161e40:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x161e58)) // sceVif1PkOpenGifTag
                return;
        L161e58:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x14;
            r[6].ud[0] = 0x61;
            if (call.callGuest(8, 0x121028, 0x161e6c)) // sceVif1PkAddGsAD
                return;
        L161e6c:
            r[6].ud[0] = sx(call.sp() + 0x150);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[2].ud[0] = byte(call, call.sp() + 0x150);
            r[3].ud[0] = 0 & 0x1;
            r[4].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x150) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = byte(call, call.sp() + 0x152);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x152) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[6].uw[0]);
            if (call.callGuest(8, 0x121028, 0x161eb8)) // sceVif1PkAddGsAD
                return;
        L161eb8:
            r[6].ud[0] = sx(call.sp() + 0x158);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
            dword(call, r[6].uw[0]) = r[2].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x15c);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x15c) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[6].uw[0]);
            if (call.callGuest(8, 0x121028, 0x161ef0)) // sceVif1PkAddGsAD
                return;
        L161ef0:
            r[2].ud[0] = sx(call.sp() + 0x160);
            r[3].ud[0] = dword(call, call.gpRelative(-0x7408));
            dword(call, r[2].uw[0]) = r[3].ud[0];
            r[4].ud[0] = byte(call, call.sp() + 0x160);
            r[6].ud[0] = 0 & 0x3;
            r[3].ud[0] = sx(0xfffffffc);
            r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[6].ud[0];
            byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0x160);
            r[4].ud[0] = 0 + 0x8;
            r[3].ud[0] = sx(0xfffffff3);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0x160);
            r[4].ud[0] = sx(r[6].uw[0] << 4);
            r[3].ud[0] = sx(0xffffffcf);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0x160);
            r[4].ud[0] = 0 + 0x40;
            r[3].ud[0] = sx(0xffffff3f);
            r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
            r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
            byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[3].uw[0]);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x42;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x161f70)) // sceVif1PkAddGsAD
                return;
        L161f70:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120ed8, 0x161f7c)) // sceVif1PkCloseGifTag
                return;
        L161f7c:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120e90, 0x161f88)) // sceVif1PkCloseDirectCode
                return;
        L161f88:
            r[2].ud[0] = sx(DC_FIELD(CFireOmni, drawCount, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            DC_FIELD(CFireOmni, drawCount, call.ram, r[21].uw[0]) = r[2].uw[0];
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CFireOmni, seed, call.ram, r[21].uw[0])));
            if (call.callGuest(8, 0x1046e8, 0x161fa0)) // srand
                return;
        L161fa0:
            r[2].ud[0] = sx(DC_FIELD(CFireOmni, drawCount, call.ram, r[21].uw[0]));
            r[2].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x1046f8, 0x161fb8)) // rand
                    return;
            L161fb8:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7f80);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                DC_FIELD(CFireOmni, flickerW, call.ram, r[21].uw[0]) = f[0];
                DC_FIELD(CFireOmni, flickerH, call.ram, r[21].uw[0]) = f[0];
                DC_FIELD(CFireOmni, drawCount, call.ram, r[21].uw[0]) = 0;
            }
            f[0] = DC_FIELD(CFireOmni, posX, call.ram, r[21].uw[0]);
            word(call, call.sp() + 0xd0) = f[0];
            f[1] = DC_FIELD(CFireOmni, posY, call.ram, r[21].uw[0]);
            f[0] = gpWord(call, -0x7e14);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            r[16].ud[0] = sx(call.sp() + 0xd4);
            word(call, r[16].uw[0]) = f[0];
            f[0] = DC_FIELD(CFireOmni, posZ, call.ram, r[21].uw[0]);
            r[17].ud[0] = sx(call.sp() + 0xd8);
            word(call, r[17].uw[0]) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0xdc) = r[2].uw[0];
            r[2].ud[0] = 0x42340000;
            f[1] = r[2].uw[0];
            f[0] = DC_FIELD(CFireOmni, flickerW, call.ram, r[21].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            f[0] = DC_FIELD(CFireOmni, flickerH, call.ram, r[21].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            f[1] = bozo::fmul(call.ctx, f[0], f[20]);
            r[2].ud[0] = 0x40000000;
            f[0] = r[2].uw[0];
            f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = 1;
            if (call.callGuest(8, 0x12e740, 0x162070)) // MGRotTransPers3DSprite
                return;
        L162070:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
                word(call, call.sp() + 0x100) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0xe4));
                word(call, call.sp() + 0x104) = r[2].uw[0];
                r[19].ud[0] = sx(call.sp() + 0xe8);
                r[2].ud[0] = sx(word(call, r[19].uw[0]));
                r[20].ud[0] = sx(call.sp() + 0x108);
                word(call, r[20].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0xec));
                word(call, call.sp() + 0x10c) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
                word(call, call.sp() + 0x110) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0xf4));
                word(call, call.sp() + 0x114) = r[2].uw[0];
                r[22].ud[0] = sx(call.sp() + 0xf8);
                r[2].ud[0] = sx(word(call, r[22].uw[0]));
                r[18].ud[0] = sx(call.sp() + 0x118);
                word(call, r[18].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0xfc));
                word(call, call.sp() + 0x11c) = r[2].uw[0];
                f[1] = word(call, call.sp() + 0xd0);
                f[0] = word(call, call.sp() + 0x90);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0xd0) = f[0];
                f[1] = word(call, r[16].uw[0]);
                f[0] = word(call, call.sp() + 0x94);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[16].uw[0]) = f[0];
                f[1] = word(call, r[17].uw[0]);
                f[0] = word(call, call.sp() + 0x98);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[17].uw[0]) = f[0];
                r[2].ud[0] = 0x42340000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[20]);
                f[0] = DC_FIELD(CFireOmni, flickerW, call.ram, r[21].uw[0]);
                f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                f[0] = DC_FIELD(CFireOmni, flickerH, call.ram, r[21].uw[0]);
                f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0xd0);
                r[7] = {};
                if (call.callGuest(8, 0x12e740, 0x162144)) // MGRotTransPers3DSprite
                    return;
            L162144:
                r[3].ud[0] = 1;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0xb8));
                    word(call, r[22].uw[0]) = r[2].uw[0];
                    word(call, r[18].uw[0]) = r[2].uw[0];
                    word(call, r[19].uw[0]) = r[2].uw[0];
                    word(call, r[20].uw[0]) = r[2].uw[0];
                }
                word(call, call.sp() + 0x140) = 0;
                word(call, call.sp() + 0x144) = 0;
                r[2].ud[0] = 0x40;
                word(call, call.sp() + 0x148) = r[2].uw[0];
                word(call, call.sp() + 0x14c) = r[2].uw[0];
                r[4].ud[0] = 0;
                r[5].ud[0] = sx(DC_FIELD(CFireOmni, texture0, call.ram, r[21].uw[0]));
                r[6].ud[0] = sx(call.sp() + 0x140);
                r[7].ud[0] = sx(call.sp() + 0xe0);
                r[8].ud[0] = sx(call.sp() + 0x100);
                r[9].ud[0] = sx(call.sp() + 0x110);
                r[10].ud[0] = sx(call.sp() + 0xf0);
                r[11].ud[0] = 0x80;
                if (call.callGuest(8, 0x15d9a0, 0x1621a0)) // set3DSpriteFog
                    return;
            }
        }
    L1621a0:
        r[5] = {};
        goto L16224c;
        if (call.callGuest(8, 0x120c80, 0x1621b0)) // sceVif1PkCnt
            return;
    L1621b0:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1621c0)) // sceVif1PkOpenDirectCode
            return;
    L1621c0:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1621d8)) // sceVif1PkOpenGifTag
            return;
    L1621d8:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x14;
        r[6].ud[0] = 0x61;
        if (call.callGuest(8, 0x121028, 0x1621ec)) // sceVif1PkAddGsAD
            return;
    L1621ec:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162204)) // sceVif1PkAddGsAD
            return;
    L162204:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x16221c)) // sceVif1PkAddGsAD
            return;
    L16221c:
        r[2].ud[0] = sx(call.gpRelative(-0x7408));
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162234)) // sceVif1PkAddGsAD
            return;
    L162234:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x162240)) // sceVif1PkCloseGifTag
            return;
    L162240:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x16224c)) // sceVif1PkCloseDirectCode
            return;
    L16224c:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x170, saves);
    }
    DC_RESUMES(0x161ac0, 0x161b34, 0x161b60, 0x161b74, 0x161b84, 0x161b98, 0x161ba8, 0x161bbc, 0x161be4, 0x161bf4,
               0x161c0c, 0x161c20, 0x161c6c, 0x161ca4, 0x161d24, 0x161d30, 0x161d3c, 0x161d9c, 0x161ddc, 0x161e14,
               0x161e30, 0x161e40, 0x161e58, 0x161e6c, 0x161eb8, 0x161ef0, 0x161f70, 0x161f7c, 0x161f88, 0x161fa0,
               0x161fb8, 0x162070, 0x162144, 0x1621a0, 0x1621b0, 0x1621c0, 0x1621d8, 0x1621ec, 0x162204, 0x16221c,
               0x162234, 0x162240, 0x16224c);

    // CFireOmni::FireStep(): it calls rand, fptosi.
    DC_ROUTINE(0x1616f0, "FireStep__9CFireOmniFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x161770: goto L161770;
        case 0x1617a8: goto L1617a8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        f[1] = DC_FIELD(CFireOmni, flameFrame, call.ram, r[4].uw[0]);
        f[0] = gpWord(call, -0x7e2c);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        DC_FIELD(CFireOmni, flameFrame, call.ram, r[4].uw[0]) = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L161730;
        }
        f[0] = gpWord(call, -0x7e18);
        DC_FIELD(CFireOmni, flameFrame, call.ram, r[16].uw[0]) = f[0];
    L161730:
        f[1] = DC_FIELD(CFireOmni, scroll, call.ram, r[16].uw[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        DC_FIELD(CFireOmni, scroll, call.ram, r[16].uw[0]) = f[1];
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L161768;
        }
        DC_FIELD(CFireOmni, scroll, call.ram, r[16].uw[0]) = 0;
    L161768:
        if (call.callGuest(8, 0x1046f8, 0x161770)) // rand
            return;
    L161770:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0xea60;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1617a8)) // fptosi
            return;
    L1617a8:
        DC_FIELD(CFireOmni, seed, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1616f0, 0x161770, 0x1617a8);

    // CFireOmni::SetTexture(CTexture *, CTexture *): a leaf (no calls).
    DC_ROUTINE(0x161aa0, "SetTexture__9CFireOmniFP8CTextureP8CTexture", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CFireOmni, texture0, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CFireOmni, texture1, call.ram, r[4].uw[0]) = r[6].uw[0];
        r[3].ud[0] = 1;
        DC_FIELD(CFireOmni, texSet, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CFireOmni::RasterStep(): it calls rand.
    DC_ROUTINE(0x162280, "RasterStep__9CFireOmniFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x162298: goto L162298;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1046f8, 0x162298)) // rand
            return;
    L162298:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = 0x40000000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x4f000000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = DC_FIELD(CFireOmni, rasterPhase, call.ram, r[16].uw[0]);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        DC_FIELD(CFireOmni, rasterPhase, call.ram, r[16].uw[0]) = f[1];
        r[3].ud[0] = 0x41000000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1622f0;
        }
        DC_FIELD(CFireOmni, rasterPhase, call.ram, r[16].uw[0]) = 0;
    L1622f0:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x162280, 0x162298);

    // CWater::CWater(): it calls CVisualVu1::CVisualVu1, CFrameVu1::CFrameVu1.
    DC_ROUTINE(0x1615c0, "__ct__6CWaterFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1615dc: goto L1615dc;
        case 0x1615f4: goto L1615f4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(r[16].uw[0] + 0x70);
        if (call.callGuest(8, 0x134f00, 0x1615dc)) // CVisualVu1::__ct
            return;
    L1615dc:
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a1660;
        DC_FIELD(CWater, visualVtable, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0xb0);
        if (call.callGuest(8, 0x12a260, 0x1615f4)) // C::__ct
            return;
    L1615f4:
        DC_FIELD(CWater, rows, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWater, columns, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWater, vuDataB, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWater, vuDataA, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWater, word60, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = 0x80;
        byte(call, r[16].uw[0] + 0x90) = static_cast<uint8_t>(r[2].uw[0]);
        byte(call, r[16].uw[0] + 0x91) = static_cast<uint8_t>(r[2].uw[0]);
        byte(call, r[16].uw[0] + 0x92) = static_cast<uint8_t>(r[2].uw[0]);
        byte(call, r[16].uw[0] + 0x93) = static_cast<uint8_t>(r[2].uw[0]);
        f[0] = gpWord(call, -0x7f80);
        DC_FIELD(CWater, ripple, call.ram, r[16].uw[0]) = f[0];
        f[0] = gpWord(call, -0x7f08);
        DC_FIELD(CWater, damping, call.ram, r[16].uw[0]) = f[0];
        DC_FIELD(CWater, heightScale, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CWater, slopeScale, call.ram, r[16].uw[0]) = 0;
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1615c0, 0x1615dc, 0x1615f4);

    // CFireOmni::CFireOmni(): it calls rand, fptosi.
    DC_ROUTINE(0x161650, "__ct__9CFireOmniFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x161680: goto L161680;
        case 0x1616b4: goto L1616b4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        DC_FIELD(CFireOmni, rasterPhase, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFireOmni, scroll, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 0x41700000;
        DC_FIELD(CFireOmni, flameFrame, call.ram, r[4].uw[0]) = r[2].uw[0];
        DC_FIELD(CFireOmni, flickerW, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CFireOmni, flickerH, call.ram, r[4].uw[0]) = 0;
        if (call.callGuest(8, 0x1046f8, 0x161680)) // rand
            return;
    L161680:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1616b4)) // fptosi
            return;
    L1616b4:
        DC_FIELD(CFireOmni, drawCount, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(CFireOmni, seed, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CFireOmni, word00, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFireOmni, texture1, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFireOmni, texture0, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CFireOmni, texSet, call.ram, r[16].uw[0]) = 0;
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x161650, 0x161680, 0x1616b4);

    // blendTextuer(sceVif1Packet *, int, int, int, CTexture *, const CRect<i> &, const CRect<i> &, CTexture *, const
    // CRect<i> &, const CRect<i> &): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x162580,
               "blendTextuer__FP13sceVif1PacketiiiP8CTextureRC8CRect<i>RC8CRect<i>"
               "P8CTextureRC8CRect<i>RC8CRect<i>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1625e8: goto L1625e8;
        case 0x1625f8: goto L1625f8;
        case 0x162608: goto L162608;
        case 0x162620: goto L162620;
        case 0x162634: goto L162634;
        case 0x162648: goto L162648;
        case 0x162660: goto L162660;
        case 0x16269c: goto L16269c;
        case 0x162704: goto L162704;
        case 0x162740: goto L162740;
        case 0x162754: goto L162754;
        case 0x162780: goto L162780;
        case 0x162794: goto L162794;
        case 0x1627bc: goto L1627bc;
        case 0x1627fc: goto L1627fc;
        case 0x162830: goto L162830;
        case 0x162880: goto L162880;
        case 0x162894: goto L162894;
        case 0x1628c0: goto L1628c0;
        case 0x1628d4: goto L1628d4;
        case 0x1628fc: goto L1628fc;
        case 0x16293c: goto L16293c;
        case 0x162974: goto L162974;
        case 0x1629c4: goto L1629c4;
        case 0x1629d8: goto L1629d8;
        case 0x162a10: goto L162a10;
        case 0x162a94: goto L162a94;
        case 0x162aa8: goto L162aa8;
        case 0x162ad4: goto L162ad4;
        case 0x162aec: goto L162aec;
        case 0x162b14: goto L162b14;
        case 0x162b54: goto L162b54;
        case 0x162b8c: goto L162b8c;
        case 0x162bdc: goto L162bdc;
        case 0x162c28: goto L162c28;
        case 0x162c40: goto L162c40;
        case 0x162c58: goto L162c58;
        case 0x162c70: goto L162c70;
        case 0x162c7c: goto L162c7c;
        case 0x162c88: goto L162c88;
        default: break;
        }
        call.open(0xd0, saves);
        r[21] = r[4];
        r[22] = r[5];
        r[23] = r[6];
        r[30] = r[7];
        r[20] = r[8];
        r[19] = r[9];
        r[18] = r[10];
        word(call, call.sp() + 0xa4) = r[11].uw[0];
        r[17].ud[0] = sx(word(call, call.sp() + 0xd0));
        r[16].ud[0] = sx(word(call, call.sp() + 0xd8));
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xa8);
        if (call.callGuest(8, 0x12f130, 0x1625e8)) // MGGetFBuffTex
            return;
    L1625e8:
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x1625f8)) // sceVif1PkCnt
            return;
    L1625f8:
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x162608)) // sceVif1PkOpenDirectCode
            return;
    L162608:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[21];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x162620)) // sceVif1PkOpenGifTag
            return;
    L162620:
        r[4] = r[21];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = 0x61;
        if (call.callGuest(8, 0x121028, 0x162634)) // sceVif1PkAddGsAD
            return;
    L162634:
        r[4] = r[21];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x162648)) // sceVif1PkAddGsAD
            return;
    L162648:
        r[2].ud[0] = sx(call.sp() + 0xa8);
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162660)) // sceVif1PkAddGsAD
            return;
    L162660:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[22].uw[0]) >> 5));
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = r[23].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[30].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x16269c)) // sceVif1PkAddGsAD
            return;
    L16269c:
        r[2].ud[0] = sx(call.sp() + 0xb0);
        r[3].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[2].uw[0]) = r[3].ud[0];
        r[3].ud[0] = byte(call, call.sp() + 0xb0);
        r[4].ud[0] = 0 & 0x1;
        r[5].ud[0] = sx(0xfffffffe);
        r[3].ud[0] = r[3].ud[0] & r[5].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0xb0) = static_cast<uint8_t>(r[3].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0xb2);
        r[3].ud[0] = byte(call, r[6].uw[0]);
        r[4].ud[0] = 0 + 0x1;
        r[3].ud[0] = r[3].ud[0] & r[5].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, r[6].uw[0]);
        r[4].ud[0] = 0 + 0x2;
        r[3].ud[0] = sx(0xfffffff9);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162704)) // sceVif1PkAddGsAD
            return;
    L162704:
        r[6].ud[0] = sx(call.sp() + 0xb8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[6].uw[0]) = r[2].ud[0];
        r[22].ud[0] = sx(call.sp() + 0xbc);
        r[4].ud[0] = byte(call, r[22].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, r[22].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162740)) // sceVif1PkAddGsAD
            return;
    L162740:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x106;
        if (call.callGuest(8, 0x121028, 0x162754)) // sceVif1PkAddGsAD
            return;
    L162754:
        r[2].ud[0] = sx(call.sp() + 0xcc);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0x8080;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x162780)) // sceVif1PkAddGsAD
            return;
    L162780:
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162794)) // sceVif1PkAddGsAD
            return;
    L162794:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x1627bc)) // sceVif1PkAddGsAD
            return;
    L1627bc:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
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
        if (call.callGuest(8, 0x121028, 0x1627fc)) // sceVif1PkAddGsAD
            return;
    L1627fc:
        r[4].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x162830)) // sceVif1PkAddGsAD
            return;
    L162830:
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x162880)) // sceVif1PkAddGsAD
            return;
    L162880:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x156;
        if (call.callGuest(8, 0x121028, 0x162894)) // sceVif1PkAddGsAD
            return;
    L162894:
        r[2].ud[0] = sx(call.sp() + 0xcc);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0x8080;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x1628c0)) // sceVif1PkAddGsAD
            return;
    L1628c0:
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[6].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1628d4)) // sceVif1PkAddGsAD
            return;
    L1628d4:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x1628fc)) // sceVif1PkAddGsAD
            return;
    L1628fc:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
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
        if (call.callGuest(8, 0x121028, 0x16293c)) // sceVif1PkAddGsAD
            return;
    L16293c:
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
        if (call.callGuest(8, 0x121028, 0x162974)) // sceVif1PkAddGsAD
            return;
    L162974:
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x1629c4)) // sceVif1PkAddGsAD
            return;
    L1629c4:
        r[4] = r[21];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1629d8)) // sceVif1PkAddGsAD
            return;
    L1629d8:
        r[6].ud[0] = sx(call.sp() + 0xb8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[6].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, r[22].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, r[22].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162a10)) // sceVif1PkAddGsAD
            return;
    L162a10:
        r[2].ud[0] = sx(call.sp() + 0xc0);
        r[3].ud[0] = dword(call, call.gpRelative(-0x7408));
        dword(call, r[2].uw[0]) = r[3].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0xc0);
        r[4].ud[0] = 0 + 0x1;
        r[3].ud[0] = sx(0xfffffffc);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0xc0) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0xc0);
        r[4].ud[0] = 0 + 0x8;
        r[3].ud[0] = sx(0xfffffff3);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0xc0) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0xc0);
        r[6].ud[0] = 0 & 0x3;
        r[4].ud[0] = sx(r[6].uw[0] << 4);
        r[3].ud[0] = sx(0xffffffcf);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0xc0) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0xc0);
        r[4].ud[0] = sx(r[6].uw[0] << 6);
        r[3].ud[0] = sx(0xffffff3f);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0xc0) = static_cast<uint8_t>(r[3].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162a94)) // sceVif1PkAddGsAD
            return;
    L162a94:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x156;
        if (call.callGuest(8, 0x121028, 0x162aa8)) // sceVif1PkAddGsAD
            return;
    L162aa8:
        r[2].ud[0] = sx(call.sp() + 0xcc);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0x8080;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x162ad4)) // sceVif1PkAddGsAD
            return;
    L162ad4:
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[2].ud[0] = sx(word(call, call.sp() + 0xa4));
        r[6].ud[0] = dword(call, r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x121028, 0x162aec)) // sceVif1PkAddGsAD
            return;
    L162aec:
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x162b14)) // sceVif1PkAddGsAD
            return;
    L162b14:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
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
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x162b54)) // sceVif1PkAddGsAD
            return;
    L162b54:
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
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x162b8c)) // sceVif1PkAddGsAD
            return;
    L162b8c:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x162bdc)) // sceVif1PkAddGsAD
            return;
    L162bdc:
        r[2].ud[0] = half(call, call.sp() + 0xa8);
        r[2].ud[0] = r[2].ud[0] & 0x3fff;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 5));
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = dword(call, call.sp() + 0xa8);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = half(call, call.sp() + 0xaa);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x162c28)) // sceVif1PkAddGsAD
            return;
    L162c28:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[21];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162c40)) // sceVif1PkAddGsAD
            return;
    L162c40:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162c58)) // sceVif1PkAddGsAD
            return;
    L162c58:
        r[2].ud[0] = sx(call.gpRelative(-0x7408));
        r[4] = r[21];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162c70)) // sceVif1PkAddGsAD
            return;
    L162c70:
        r[4] = r[21];
        if (call.callGuest(8, 0x120ed8, 0x162c7c)) // sceVif1PkCloseGifTag
            return;
    L162c7c:
        r[4] = r[21];
        if (call.callGuest(8, 0x120e90, 0x162c88)) // sceVif1PkCloseDirectCode
            return;
    L162c88:
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x162580, 0x1625e8, 0x1625f8, 0x162608, 0x162620, 0x162634, 0x162648, 0x162660, 0x16269c, 0x162704,
               0x162740, 0x162754, 0x162780, 0x162794, 0x1627bc, 0x1627fc, 0x162830, 0x162880, 0x162894, 0x1628c0,
               0x1628d4, 0x1628fc, 0x16293c, 0x162974, 0x1629c4, 0x1629d8, 0x162a10, 0x162a94, 0x162aa8, 0x162ad4,
               0x162aec, 0x162b14, 0x162b54, 0x162b8c, 0x162bdc, 0x162c28, 0x162c40, 0x162c58, 0x162c70, 0x162c7c,
               0x162c88);
    DC_REPLACED(0x162580);
}
