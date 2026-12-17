// CTextureManager's set-up and loading (texture.cpp has its lookups): the manager's buffer and blocks, a block's entry
// begun and ended, a texture entered (EnterTextureEX: its record, its pixels and palette, the GS page it is sent to by
// the port's ReloadTexture), a picture file's textures (EnterIMGFile), a texture file's and a block's loads, a block
// deleted, the buffer cleaned up, and the CTexture and CTextureBlock records' set-up. The texture records stay in
// guest RAM (TexManager), which the port's native lookups (SearchTextureName, EnterFixTexture, CleanUpTextureList)
// read.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

    // CTexture::CTexture(): a texture record set up (its vtable, Initialize).
    DC_ROUTINE(0x130ef0, "__ct__8CTextureFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x130f08: goto L130f08;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x130f20, 0x130f08)) // CTexture::Initialize
            return;
    L130f08:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x130ef0, 0x130f08);

    // void CTexture::Initialize(): a texture record cleared (no name, no pixels).
    DC_ROUTINE(0x130f20, "Initialize__8CTextureFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        byte(call, r[4].uw[0] + 0x8) = static_cast<uint8_t>(0);
        half(call, r[4].uw[0]) = static_cast<uint16_t>(0);
        word(call, r[4].uw[0] + 0x44) = 0;
        word(call, r[4].uw[0] + 0x40) = 0;
        word(call, r[4].uw[0] + 0x3c) = 0;
        word(call, r[4].uw[0] + 0x38) = 0;
        word(call, r[4].uw[0] + 0x48) = 0;
        dword(call, r[4].uw[0] + 0x30) = 0;
        dword(call, r[4].uw[0] + 0x28) = 0;
        half(call, r[4].uw[0] + 0x6) = static_cast<uint16_t>(0);
        half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(0);
        half(call, r[4].uw[0] + 0x2) = static_cast<uint16_t>(0);
        word(call, r[4].uw[0] + 0x4c) = 0;
        return;
    }

    // CTextureBlock::CTextureBlock(): a texture block set up.
    DC_ROUTINE(0x130f60, "__ct__13CTextureBlockFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x130f78: goto L130f78;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x130f90, 0x130f78)) // CTextureBlock::Initialize
            return;
    L130f78:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x130f60, 0x130f78);

    // void CTextureBlock::Initialize(): a texture block cleared.
    DC_ROUTINE(0x130f90, "Initialize__13CTextureBlockFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(0);
        word(call, r[4].uw[0] + 0x24) = 0;
        word(call, r[4].uw[0] + 0x20) = 0;
        word(call, r[4].uw[0] + 0x30) = 0;
        word(call, r[4].uw[0] + 0x38) = 0;
        word(call, r[4].uw[0] + 0x34) = 0;
        word(call, r[4].uw[0] + 0x28) = 0;
        word(call, r[4].uw[0] + 0x2c) = 0;
        return;
    }

    // void CTextureManager::Initialize(int): the manager set up for so many textures (the records, the blocks).
    DC_ROUTINE(0x130fc0, "Initialize__15CTextureManagerFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13100c: goto L13100c;
        case 0x131034: goto L131034;
        case 0x131018: goto L131018;
        case 0x13106c: goto L13106c;
        case 0x131050: goto L131050;
        case 0x131098: goto L131098;
        case 0x1310e8: goto L1310e8;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[1].ud[0] = 0x2b0000;
        word(call, 0x2ab038) = 0;
        r[1].ud[0] = 0x2b0000;
        r[6].ud[0] = sx(word(call, 0x2ab03c));
        r[1].ud[0] = 0x2b0000;
        r[2].ud[0] = sx(word(call, 0x2ab038));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x2b0000;
        r[2].ud[0] = sx(word(call, 0x2ab030));
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x131130, 0x13100c)) // CTextureManager::SetBuffer
            return;
    L13100c:
        r[16] = {};
        goto L131038;
    L131018:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x18);
        if (call.callGuest(8, 0x130f90, 0x131034)) // CTextureBlock::Initialize
            return;
    L131034:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L131038:
        r[2].ud[0] = sd(r[16].ud[0]) < 72 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x131018))
                return;
            goto L131018;
        }
        r[16] = {};
        goto L131070;
    L131050:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x10f8);
        if (call.callGuest(8, 0x130f20, 0x13106c)) // CTexture::Initialize
            return;
    L13106c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L131070:
        r[2].ud[0] = sd(r[16].ud[0]) < 196 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x131050))
                return;
            goto L131050;
        }
        r[2].ud[0] = 1;
        word(call, r[18].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x2300;
        word(call, r[18].uw[0] + 0x4) = r[2].uw[0];
        r[16] = {};
        goto L1310b8;
    L131098:
        r[3].ud[0] = 0x1a40;
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0] + 0x38) = r[3].uw[0];
        word(call, r[2].uw[0] + 0x3c) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1310b8:
        r[2].ud[0] = sd(r[16].ud[0]) < 72 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x131098))
                return;
            goto L131098;
        }
        word(call, r[18].uw[0] + 0x8) = r[17].uw[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        word(call, r[18].uw[0] + 0x10) = r[2].uw[0];
        word(call, r[18].uw[0] + 0x14) = r[17].uw[0];
        r[4].ud[0] = sx(r[18].uw[0] + 0x1100);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x298e98;
        if (call.callGuest(8, 0x105568, 0x1310e8)) // strcpy
            return;
    L1310e8:
        r[3].ud[0] = 6;
        r[4].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = 0x28020000;
        r[3].ud[0] = r[3].ud[0] | 0x9a40;
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        dword(call, r[18].uw[0] + 0x1120) = r[3].ud[0];
        r[3].ud[0] = sx(0xffffffff);
        half(call, r[18].uw[0] + 0x10f8) = static_cast<uint16_t>(r[3].uw[0]);
        word(call, r[18].uw[0] + 0xc) = r[3].uw[0];
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x130fc0, 0x13100c, 0x131034, 0x131018, 0x13106c, 0x131050, 0x131098, 0x1310e8);

    // void CTextureManager::SetBuffer(unsigned char *, int): the buffer the pixels are kept in.
    DC_ROUTINE(0x131130, "SetBuffer__15CTextureManagerFP1i", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0] + 0x4e38) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x4e40) = r[6].uw[0];
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4e38));
        r[5].ud[0] = r[6].ud[0] & 0x7f;
        if (r[5].ud[0] == 0)
            goto L13116c;
        r[3].ud[0] = 0x80;
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 4));
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        word(call, r[4].uw[0] + 0x4e38) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e40));
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        word(call, r[4].uw[0] + 0x4e40) = r[3].uw[0];
    L13116c:
        word(call, r[4].uw[0] + 0x4e3c) = 0;
        return;
    }

    // CTexture *CTextureManager::SearchTexture(char *): a texture by name (SearchTextureName, then GetTexture).
    DC_ROUTINE(0x131320, "SearchTexture__15CTextureManagerFPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x131358: goto L131358;
        case 0x13133c: goto L13133c;
        case 0x13138c: goto L13138c;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x1148);
        r[3].ud[0] = 1;
        goto L131374;
    L13133c:
        r[2].ud[0] = 0xc4;
        if (r[3].ud[0] != r[2].ud[0])
            goto L131360;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x298ea0;
        if (call.callGuest(8, 0x104698, 0x131358)) // printf
            return;
    L131358:
        if (call.checkpoint(32, 0x131358))
            return;
        goto L131358;
    L131360:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0] + 0x8)));
        if (r[2].ud[0] == 0)
            goto L131380;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[16].ud[0] = sx(r[16].uw[0] + 0x50);
    L131374:
        r[2].ud[0] = sd(r[3].ud[0]) < 196 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13133c))
                return;
            goto L13133c;
        }
    L131380:
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x131180, 0x13138c)) // CTextureManager::SearchTextureName
            return;
    L13138c:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x131320, 0x131358, 0x13133c, 0x13138c);

    // int CTextureManager::EnterTextureEX(int, char *, unsigned char *, ...): a texture entered at a given record: its
    // name, size, kind, pixels and palette, and its GS place.
    DC_ROUTINE(0x131b60, "EnterTextureEX__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x131bc4: goto L131bc4;
        case 0x131c4c: goto L131c4c;
        case 0x131c70: goto L131c70;
        case 0x131c9c: goto L131c9c;
        case 0x131cc0: goto L131cc0;
        case 0x131ff8: goto L131ff8;
        case 0x132010: goto L132010;
        case 0x132028: goto L132028;
        default: break;
        }
        call.open(0xb0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[23] = r[6];
        r[20] = r[7];
        r[19] = r[8];
        r[18] = r[9];
        r[17] = r[10];
        word(call, call.sp() + 0xac) = r[11].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0])));
        if (r[3].ud[0] == 0)
            goto L1320a8;
        r[5] = r[23];
        if (call.callGuest(8, 0x131320, 0x131bc4)) // CTextureManager::SearchTexture
            return;
    L131bc4:
        r[16] = r[2];
        if (r[20].ud[0] == 0)
            goto L131bdc;
        r[3].ud[0] = sx(word(call, call.sp() + 0xc0));
        if (r[3].ud[0] != 0)
            goto L131be0;
    L131bdc:
        word(call, call.sp() + 0xb8) = 0;
    L131be0:
        r[3].ud[0] = 4;
        if (r[17].ud[0] == r[3].ud[0])
            goto L131c24;
        r[3].ud[0] = 3;
        if (r[17].ud[0] == r[3].ud[0])
            goto L131c18;
        r[3].ud[0] = 1;
        if (r[17].ud[0] == r[3].ud[0])
            goto L131c0c;
        goto L131c30;
    L131c0c:
        r[2].ud[0] = 0x13;
        goto L131c38;
    L131c18:
        r[2].ud[0] = 1;
        goto L131c38;
    L131c24:
        r[2] = {};
        goto L131c38;
    L131c30:
        goto L1320a8;
    L131c38:
        r[3] = {};
        r[4] = {};
        r[6] = r[19];
        goto L131c54;
    L131c4c:
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 1));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L131c54:
        r[1].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x131c4c))
                return;
            goto L131c4c;
        }
        r[6].ud[0] = 1;
        r[7] = {};
        goto L131c78;
    L131c70:
        r[6].ud[0] = sx(r[6].uw[0] << 1);
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L131c78:
        r[5].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[5].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x131c70))
                return;
            goto L131c70;
        }
        if (r[19].ud[0] == r[6].ud[0])
            goto L131c90;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L131c90:
        r[6] = r[18];
        goto L131ca4;
    L131c9c:
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 1));
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L131ca4:
        r[1].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x131c9c))
                return;
            goto L131c9c;
        }
        r[6].ud[0] = 1;
        r[7] = {};
        goto L131cc8;
    L131cc0:
        r[6].ud[0] = sx(r[6].uw[0] << 1);
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L131cc8:
        r[5].ud[0] = sd(r[7].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[5].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x131cc0))
                return;
            goto L131cc0;
        }
        if (r[18].ud[0] == r[6].ud[0])
            goto L131ce0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L131ce0:
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[19].uw[0]) >> 6));
        if (sd(r[5].ud[0]) > 0)
            goto L131cf0;
        r[5].ud[0] = 1;
    L131cf0:
        r[6] = {};
        r[7] = {};
        r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[18].uw[0]);
        r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[8].uw[0]);
        r[8].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 8));
        r[9].ud[0] = sx(r[21].uw[0] << 4);
        r[9].ud[0] = sx(r[9].uw[0] - r[21].uw[0]);
        r[9].ud[0] = sx(r[9].uw[0] << 2);
        r[12].ud[0] = sx(r[9].uw[0] + r[22].uw[0]);
        r[11].ud[0] = sx(r[12].uw[0] + 0x38);
        r[9].ud[0] = sx(word(call, r[12].uw[0] + 0x38));
        r[30].ud[0] = sx(r[12].uw[0] + 0x3c);
        r[10].ud[0] = sx(word(call, r[12].uw[0] + 0x3c));
        r[13].ud[0] = 1;
        word(call, r[12].uw[0] + 0x44) = r[13].uw[0];
        r[12].ud[0] = 0x13;
        if (r[2].ud[0] == r[12].ud[0])
            goto L131d50;
        if (r[2].ud[0] == 0)
            goto L131d50;
        if (r[2].ud[0] == r[13].ud[0])
            goto L131d50;
        goto L131eb8;
    L131d50:
        r[6] = r[10];
        if (r[20].ud[0] != 0)
            goto L131d90;
        r[9].ud[0] = sx(r[9].uw[0] + r[8].uw[0]);
        r[10] = r[9];
        r[7].ud[0] = 0x13;
        if (r[2].ud[0] != r[7].ud[0])
            goto L131d84;
        r[7] = r[9];
        r[9].ud[0] = sx(r[9].uw[0] + 0x4);
        r[10] = r[9];
        goto L131eb8;
    L131d84:
        r[7] = {};
        goto L131eb8;
    L131d90:
        word(call, r[16].uw[0] + 0x38) = r[20].uw[0];
        r[10].ud[0] = sx(r[10].uw[0] + r[8].uw[0]);
        r[12].ud[0] = sx(word(call, call.sp() + 0xb8));
        if (r[12].ud[0] == 0)
            goto L131dc4;
        r[12].ud[0] = sx(word(call, call.sp() + 0xc0));
        word(call, r[16].uw[0] + 0x3c) = r[12].uw[0];
        r[12].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 2));
        r[10].ud[0] = sx(r[10].uw[0] + r[12].uw[0]);
        r[8].ud[0] = sx(word(call, call.sp() + 0xc8));
        word(call, r[16].uw[0] + 0x40) = r[8].uw[0];
        r[8].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[12].uw[0]) >> 2));
        r[10].ud[0] = sx(r[10].uw[0] + r[8].uw[0]);
    L131dc4:
        r[8].ud[0] = 0x13;
        if (r[2].ud[0] != r[8].ud[0])
            goto L131e5c;
        r[7] = r[10];
        r[8].ud[0] = sx(word(call, call.sp() + 0xac));
        word(call, r[16].uw[0] + 0x48) = r[8].uw[0];
        r[10].ud[0] = sx(r[10].uw[0] + 0x4);
        r[12].ud[0] = r[6].ud[0] << 32;
        r[12].ud[0] = static_cast<uint64_t>(sd(r[12].ud[0]) >> 32);
        r[8].ud[0] = r[5].ud[0] << 32;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[8].ud[0] = r[8].ud[0] << 14;
        r[12].ud[0] = r[12].ud[0] | r[8].ud[0];
        r[8].ud[0] = r[2].ud[0] << 32;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[8].ud[0] = r[8].ud[0] << 20;
        r[12].ud[0] = r[8].ud[0] | r[12].ud[0];
        r[8].ud[0] = r[3].ud[0] << 32;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[8].ud[0] = r[8].ud[0] << 26;
        r[12].ud[0] = r[8].ud[0] | r[12].ud[0];
        r[8].ud[0] = r[4].ud[0] << 32;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[8].ud[0] = r[8].ud[0] << 30;
        r[12].ud[0] = r[8].ud[0] | r[12].ud[0];
        r[8].ud[0] = 4;
        r[8].ud[0] = r[8].ud[0] << 32;
        r[12].ud[0] = r[12].ud[0] | r[8].ud[0];
        r[8].ud[0] = r[7].ud[0] << 32;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[8].ud[0] = r[8].ud[0] << 37;
        r[12].ud[0] = r[8].ud[0] | r[12].ud[0];
        r[8].ud[0] = 0x20000000;
        r[8].ud[0] = r[8].ud[0] << 32;
        r[8].ud[0] = r[12].ud[0] | r[8].ud[0];
        dword(call, r[16].uw[0] + 0x28) = r[8].ud[0];
        goto L131eb8;
    L131e5c:
        word(call, r[16].uw[0] + 0x48) = 0;
        r[12].ud[0] = r[6].ud[0] << 32;
        r[12].ud[0] = static_cast<uint64_t>(sd(r[12].ud[0]) >> 32);
        r[8].ud[0] = r[5].ud[0] << 32;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[8].ud[0] = r[8].ud[0] << 14;
        r[12].ud[0] = r[12].ud[0] | r[8].ud[0];
        r[8].ud[0] = r[2].ud[0] << 32;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[8].ud[0] = r[8].ud[0] << 20;
        r[12].ud[0] = r[8].ud[0] | r[12].ud[0];
        r[8].ud[0] = r[3].ud[0] << 32;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[8].ud[0] = r[8].ud[0] << 26;
        r[12].ud[0] = r[8].ud[0] | r[12].ud[0];
        r[8].ud[0] = r[4].ud[0] << 32;
        r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 32);
        r[8].ud[0] = r[8].ud[0] << 30;
        r[12].ud[0] = r[8].ud[0] | r[12].ud[0];
        r[8].ud[0] = 4;
        r[8].ud[0] = r[8].ud[0] << 32;
        r[8].ud[0] = r[12].ud[0] | r[8].ud[0];
        dword(call, r[16].uw[0] + 0x28) = r[8].ud[0];
    L131eb8:
        if (r[20].ud[0] != 0)
            goto L131fa0;
        r[8].ud[0] = 0x13;
        if (r[2].ud[0] == r[8].ud[0])
            goto L131f2c;
        r[6].ud[0] = r[6].ud[0] << 32;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 32);
        r[5].ud[0] = r[5].ud[0] << 32;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 32);
        r[5].ud[0] = r[5].ud[0] << 14;
        r[5].ud[0] = r[6].ud[0] | r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 20;
        r[5].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[2].ud[0] = r[3].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 26;
        r[3].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[2].ud[0] = r[4].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 30;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = 4;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        dword(call, r[16].uw[0] + 0x28) = r[2].ud[0];
        goto L131fa0;
    L131f2c:
        r[6].ud[0] = r[6].ud[0] << 32;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 32);
        r[5].ud[0] = r[5].ud[0] << 32;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 32);
        r[5].ud[0] = r[5].ud[0] << 14;
        r[5].ud[0] = r[6].ud[0] | r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 20;
        r[5].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[2].ud[0] = r[3].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 26;
        r[3].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[2].ud[0] = r[4].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 30;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = 4;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[7].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 37;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = 0x20000000;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = r[3].ud[0] | r[2].ud[0];
        dword(call, r[16].uw[0] + 0x28) = r[2].ud[0];
    L131fa0:
        r[3].ud[0] = r[10].ud[0] & 0x1f;
        if (sd(r[10].ud[0]) >= 0)
            goto L131fb8;
        if (r[3].ud[0] == 0)
            goto L131fb8;
        r[3].ud[0] = sx(r[3].uw[0] - 0x20);
    L131fb8:
        if (r[3].ud[0] == 0)
            goto L131fcc;
        r[2].ud[0] = 0x20;
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[10].ud[0] = sx(r[10].uw[0] + r[2].uw[0]);
    L131fcc:
        word(call, r[11].uw[0]) = r[9].uw[0];
        word(call, r[30].uw[0]) = r[10].uw[0];
        r[3].ud[0] = sx(word(call, r[30].uw[0]));
        r[2].ud[0] = sx(word(call, r[22].uw[0] + 0x10));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L132018;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x298ed0;
        if (call.callGuest(8, 0x104698, 0x131ff8)) // printf
            return;
    L131ff8:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x298ee8;
        r[5] = r[23];
        r[6].ud[0] = sx(word(call, r[30].uw[0]));
        if (call.callGuest(8, 0x104698, 0x132010)) // printf
            return;
    L132010:
        if (call.checkpoint(32, 0x132010))
            return;
        goto L132010;
    L132018:
        r[4].ud[0] = sx(r[16].uw[0] + 0x8);
        r[5] = r[23];
        if (call.callGuest(8, 0x105568, 0x132028)) // strcpy
            return;
    L132028:
        half(call, r[16].uw[0] + 0x2) = static_cast<uint16_t>(r[19].uw[0]);
        half(call, r[16].uw[0] + 0x4) = static_cast<uint16_t>(r[18].uw[0]);
        half(call, r[16].uw[0] + 0x6) = static_cast<uint16_t>(r[17].uw[0]);
        half(call, r[16].uw[0]) = static_cast<uint16_t>(r[21].uw[0]);
        r[3].ud[0] = sx(word(call, call.sp() + 0xe0));
        word(call, r[16].uw[0] + 0x4c) = r[3].uw[0];
        if (sd(r[17].ud[0]) <= 0)
            goto L1320a0;
        r[3].ud[0] = sx(word(call, call.sp() + 0xb8));
        if (r[3].ud[0] == 0)
            goto L1320a0;
        r[3].ud[0] = sx(0xffffff88);
        r[4].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = 0x368;
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        dword(call, r[16].uw[0] + 0x30) = r[3].ud[0];
        r[3].ud[0] = dword(call, call.sp() + 0xd8);
        if (r[3].ud[0] == 0)
            goto L1320a0;
        r[5].ud[0] = sx(call.sp() + 0xd8);
        r[3].ud[0] = byte(call, r[5].uw[0] + 0x2);
        r[3].ud[0] = r[3].ud[0] << 59;
        r[3].ud[0] = r[3].ud[0] >> 62;
        r[3].ud[0] = r[3].ud[0] << 19;
        r[4].ud[0] = r[3].ud[0] | 0x368;
        r[3].ud[0] = half(call, r[5].uw[0] + 0x4);
        r[3].ud[0] = r[3].ud[0] & 0xfff;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = r[4].ud[0] | r[3].ud[0];
        dword(call, r[16].uw[0] + 0x30) = r[3].ud[0];
    L1320a0:
        r[3].ud[0] = 0xc3;
        word(call, r[22].uw[0]) = r[3].uw[0];
    L1320a8:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x131b60, 0x131bc4, 0x131c4c, 0x131c70, 0x131c9c, 0x131cc0, 0x131ff8, 0x132010, 0x132028);

    // int CTextureManager::EnterIMGFile(unsigned char *, int, int, int): the textures of a picture file (IMG) entered,
    // each by its header.
    DC_ROUTINE(0x132ba0, "EnterIMGFile__15CTextureManagerFPUciii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xc0}, {23, 0xb0}, {22, 0xa0}, {21, 0x90},
                                                                    {20, 0x80}, {19, 0x70}, {18, 0x60}, {17, 0x50},
                                                                    {16, 0x40}};
        switch (call.from)
        {
        case 0x132c00: goto L132c00;
        case 0x132d10: goto L132d10;
        case 0x132d8c: goto L132d8c;
        case 0x132de8: goto L132de8;
        case 0x132e3c: goto L132e3c;
        case 0x132c1c: goto L132c1c;
        default: break;
        }
        call.open(0xe0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[23] = r[8];
        if (r[21].ud[0] == 0)
            goto L132e54;
        r[17] = {};
        r[4] = r[21];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x298ef0;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x103318, 0x132c00)) // memcmp
            return;
    L132c00:
        if (r[2].ud[0] != 0)
            goto L132c0c;
        r[17].ud[0] = 1;
    L132c0c:
        r[18].ud[0] = sx(r[21].uw[0] + 0x10);
        r[16] = {};
        goto L132e44;
    L132c1c:
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x20));
        r[4].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + 0x10);
        r[8].ud[0] = half(call, r[4].uw[0] + 0x24);
        r[9].ud[0] = half(call, r[4].uw[0] + 0x26);
        r[5].ud[0] = byte(call, r[4].uw[0] + 0x23);
        r[4].ud[0] = 5;
        if (r[5].ud[0] == r[4].ud[0])
            goto L132ca0;
        r[10].ud[0] = 4;
        if (r[5].ud[0] == r[10].ud[0])
            goto L132c94;
        r[4].ud[0] = 3;
        if (r[5].ud[0] == r[4].ud[0])
            goto L132c8c;
        r[10].ud[0] = 2;
        if (r[5].ud[0] == r[10].ud[0])
            goto L132c80;
        r[4].ud[0] = 1;
        if (r[5].ud[0] == r[4].ud[0])
            goto L132c78;
        goto L132cac;
    L132c78:
        goto L132cb8;
    L132c80:
        r[10] = r[4];
        goto L132cb8;
    L132c8c:
        goto L132cb8;
    L132c94:
        r[10] = {};
        goto L132cb8;
    L132ca0:
        r[10].ud[0] = 1;
        goto L132cb8;
    L132cac:
        r[18].ud[0] = sx(r[18].uw[0] + 0x30);
        goto L132e40;
    L132cb8:
        r[11] = {};
        r[4].ud[0] = half(call, r[3].uw[0] + 0xc);
        r[7].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = sd(r[10].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L132cd8;
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[11].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
    L132cd8:
        r[4].ud[0] = 0x250000;
        r[4].ud[0] = 0x250b70;
        r[5].ud[0] = sx(call.sp() + 0xd0);
        lq(call.ram, r[4].uw[0], &r[4]);
        sq(call.ram, r[5].uw[0], &r[4]);
        r[13].ud[0] = byte(call, r[3].uw[0] + 0x11);
        r[1].ud[0] = sd(r[13].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L132d38;
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x40));
        r[5].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        r[6].ud[0] = 1;
        goto L132d2c;
    L132d10:
        r[12].ud[0] = sx(r[6].uw[0] << 2);
        r[4].ud[0] = sx(r[12].uw[0] + call.sp());
        word(call, r[4].uw[0] + 0xd0) = r[5].uw[0];
        r[4].ud[0] = sx(r[12].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x40));
        r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L132d2c:
        r[4].ud[0] = sd(r[6].ud[0]) < sd(r[13].ud[0]) ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x132d10))
                return;
            goto L132d10;
        }
    L132d38:
        if (r[23].ud[0] != 0)
            goto L132df0;
        if (sd(r[20].ud[0]) < 0)
            goto L132d94;
        r[2].ud[0] = half(call, r[3].uw[0] + 0xe);
        dword(call, call.sp()) = r[2].ud[0];
        dword(call, call.sp() + 0x8) = r[19].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xd4));
        dword(call, call.sp() + 0x10) = r[2].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xd8));
        dword(call, call.sp() + 0x18) = r[2].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
        dword(call, call.sp() + 0x20) = r[2].ud[0];
        r[2].ud[0] = dword(call, r[3].uw[0] + 0x20);
        dword(call, call.sp() + 0x28) = r[2].ud[0];
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        r[4] = r[22];
        r[5] = r[20];
        r[6] = r[18];
        if (call.callGuest(8, 0x1313b0, 0x132d8c)) // CTextureManager::EnterTexture
            return;
    L132d8c:
        goto L132e3c;
    L132d94:
        dword(call, call.sp()) = r[19].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xd4));
        dword(call, call.sp() + 0x8) = r[2].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xd8));
        dword(call, call.sp() + 0x10) = r[2].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
        dword(call, call.sp() + 0x18) = r[2].ud[0];
        r[2].ud[0] = dword(call, r[3].uw[0] + 0x20);
        dword(call, call.sp() + 0x20) = r[2].ud[0];
        dword(call, call.sp() + 0x28) = r[17].ud[0];
        r[2].ud[0] = half(call, r[3].uw[0] + 0xe);
        r[4] = r[22];
        r[5] = r[18];
        r[6] = r[7];
        r[7] = r[8];
        r[8] = r[9];
        r[9] = r[10];
        r[10] = r[11];
        r[11] = r[2];
        if (call.callGuest(8, 0x1320e0, 0x132de8)) // CTextureManager::EnterFixTexture
            return;
    L132de8:
        goto L132e3c;
    L132df0:
        if (sd(r[20].ud[0]) < 0)
            goto L132e3c;
        r[2].ud[0] = half(call, r[3].uw[0] + 0xe);
        dword(call, call.sp()) = r[2].ud[0];
        dword(call, call.sp() + 0x8) = r[19].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xd4));
        dword(call, call.sp() + 0x10) = r[2].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xd8));
        dword(call, call.sp() + 0x18) = r[2].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
        dword(call, call.sp() + 0x20) = r[2].ud[0];
        r[2].ud[0] = dword(call, r[3].uw[0] + 0x20);
        dword(call, call.sp() + 0x28) = r[2].ud[0];
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        r[4] = r[22];
        r[5] = r[20];
        r[6] = r[18];
        if (call.callGuest(8, 0x131b60, 0x132e3c)) // CTextureManager::EnterTextureEX
            return;
    L132e3c:
        r[18].ud[0] = sx(r[18].uw[0] + 0x30);
    L132e40:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L132e44:
        r[3].ud[0] = sx(word(call, r[21].uw[0] + 0x4));
        r[3].ud[0] = r[16].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x132c1c))
                return;
            goto L132c1c;
        }
    L132e54:
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x132ba0, 0x132c00, 0x132d10, 0x132d8c, 0x132de8, 0x132e3c, 0x132c1c);

    // void CTextureManager::BeginEnterTextureBlock(int): a block's textures begin (the record count kept).
    DC_ROUTINE(0x133580, "BeginEnterTextureBlock__15CTextureManagerFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L133594;
        r[3].ud[0] = sd(r[5].ud[0]) < 72 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L13359c;
    L133594:
        goto L133610;
    L13359c:
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[6].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + 0x38);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x38));
        if (r[3].ud[0] != 0)
            goto L1335c4;
        r[3].ud[0] = 0x1a40;
        word(call, r[5].uw[0]) = r[3].uw[0];
    L1335c4:
        r[3].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + 0x3c);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x3c));
        if (r[3].ud[0] != 0)
            goto L1335e0;
        r[3].ud[0] = 0x1a40;
        word(call, r[5].uw[0]) = r[3].uw[0];
    L1335e0:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e3c));
        r[5].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e38));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        word(call, r[6].uw[0] + 0x4c) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e3c));
        r[5].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e38));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[6].uw[0] + 0x50) = r[3].uw[0];
        word(call, r[6].uw[0] + 0x40) = 0;
    L133610:
        return;
    }

    // void CTextureManager::EndEnterTextureBlock(int): a block's textures end (its count and size).
    DC_ROUTINE(0x133620, "EndEnterTextureBlock__15CTextureManagerFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1336ac: goto L1336ac;
        case 0x1336dc: goto L1336dc;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[5].ud[0]) < 0)
            goto L13363c;
        r[3].ud[0] = sd(r[5].ud[0]) < 72 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L133644;
    L13363c:
        goto L1336e4;
    L133644:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e3c));
        r[6].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e38));
        r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[7].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        r[8].ud[0] = sx(r[3].uw[0] + 0x50);
        word(call, r[3].uw[0] + 0x50) = r[6].uw[0];
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x50));
        r[6].ud[0] = sx(r[3].uw[0] + 0x4c);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x4c));
        if (r[5].ud[0] != r[3].ud[0])
            goto L133688;
        word(call, r[6].uw[0]) = 0;
        word(call, r[8].uw[0]) = 0;
    L133688:
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x4e3c));
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e40));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1336b4;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x298eb0;
        if (call.callGuest(8, 0x104698, 0x1336ac)) // printf
            return;
    L1336ac:
        if (call.checkpoint(32, 0x1336ac))
            return;
        goto L1336ac;
    L1336b4:
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x14));
        r[3].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x3c));
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1336e4;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x298f00;
        if (call.callGuest(8, 0x104698, 0x1336dc)) // printf
            return;
    L1336dc:
        if (call.checkpoint(32, 0x1336dc))
            return;
        goto L1336dc;
    L1336e4:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x133620, 0x1336ac, 0x1336dc);

    // void CTextureManager::DeleteTextureBlock(int): a block's textures cleared.
    DC_ROUTINE(0x133700, "DeleteTextureBlock__15CTextureManagerFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x133764: goto L133764;
        case 0x1337bc: goto L1337bc;
        case 0x13377c: goto L13377c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[2].ud[0] = sd(r[17].ud[0]) < 72 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L133734;
        r[2] = {};
        goto L1337d0;
    L133734:
        if (sd(r[17].ud[0]) < 0)
            goto L133764;
        r[1].ud[0] = sd(r[17].ud[0]) < 72 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L133764;
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x18);
        if (call.callGuest(8, 0x130f90, 0x133764)) // CTextureBlock::Initialize
            return;
    L133764:
        if (sd(r[17].ud[0]) >= 0)
            goto L133770;
        r[17].ud[0] = sx(0xffffffff);
    L133770:
        r[16] = {};
        goto L1337c0;
    L13377c:
        if (sd(r[17].ud[0]) < 0)
            goto L1337a0;
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x10f8)));
        if (r[2].ud[0] != r[17].ud[0])
            goto L1337bc;
    L1337a0:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x10f8);
        if (call.callGuest(8, 0x130f20, 0x1337bc)) // CTexture::Initialize
            return;
    L1337bc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1337c0:
        r[2].ud[0] = sd(r[16].ud[0]) < 196 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13377c))
                return;
            goto L13377c;
        }
        r[2].ud[0] = 1;
    L1337d0:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x133700, 0x133764, 0x1337bc, 0x13377c);

    // void CTextureManager::CleanUpBuffer(): the buffer packed, the blocks after a deleted one moved down.
    DC_ROUTINE(0x1337f0, "CleanUpBuffer__15CTextureManagerFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x133800: goto L133800;
        case 0x13384c: goto L13384c;
        case 0x133840: goto L133840;
        case 0x133940: goto L133940;
        case 0x133998: goto L133998;
        case 0x13396c: goto L13396c;
        case 0x1338c8: goto L1338c8;
        default: break;
        }
        call.open(0x240, saves);
        r[2] = {};
        goto L133828;
    L133800:
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x4c));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        word(call, r[3].uw[0]) = r[5].uw[0];
        word(call, r[3].uw[0] + 0x120) = r[2].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L133828:
        r[3].ud[0] = sd(r[2].ud[0]) < 72 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x133800))
                return;
            goto L133800;
        }
        r[2] = {};
        goto L1338ac;
    L133840:
        r[8].ud[0] = sx(r[2].uw[0] + 0x1);
        goto L13389c;
    L13384c:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
        r[6].ud[0] = sx(r[5].uw[0] + 0x0);
        r[3].ud[0] = sx(r[8].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[7].ud[0] = sx(r[3].uw[0] + 0x0);
        r[5].ud[0] = sx(r[5].uw[0] + 0x120);
        r[9].ud[0] = sx(r[3].uw[0] + 0x120);
        r[11].ud[0] = sx(word(call, r[6].uw[0]));
        r[3].ud[0] = sx(word(call, r[7].uw[0]));
        r[1].ud[0] = r[3].ud[0] < r[11].ud[0] ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L133898;
        r[10].ud[0] = sx(word(call, r[5].uw[0]));
        word(call, r[6].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[9].uw[0]));
        word(call, r[5].uw[0]) = r[3].uw[0];
        word(call, r[7].uw[0]) = r[11].uw[0];
        word(call, r[9].uw[0]) = r[10].uw[0];
    L133898:
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L13389c:
        r[3].ud[0] = sd(r[8].ud[0]) < 72 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13384c))
                return;
            goto L13384c;
        }
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1338ac:
        r[3].ud[0] = sd(r[2].ud[0]) < 71 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x133840))
                return;
            goto L133840;
        }
        word(call, r[4].uw[0] + 0x4e3c) = 0;
        r[2] = {};
        goto L133a3c;
    L1338c8:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x120));
        if (sd(r[3].ud[0]) <= 0)
            goto L133a38;
        r[10].ud[0] = sx(word(call, r[5].uw[0]));
        if (r[10].ud[0] == 0)
            goto L133a38;
        r[5].ud[0] = sx(r[3].uw[0] << 4);
        r[5].ud[0] = sx(r[5].uw[0] - r[3].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 2);
        r[8].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(word(call, r[8].uw[0] + 0x50));
        r[5].ud[0] = sx(word(call, r[8].uw[0] + 0x4c));
        r[5].ud[0] = sx(r[6].uw[0] - r[5].uw[0]);
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 4));
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4e3c));
        r[7].ud[0] = sx(r[6].uw[0] << 4);
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4e38));
        r[9].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(r[10].uw[0] - r[9].uw[0]);
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 4));
        r[6].ud[0] = sx(r[6].uw[0] << 4);
        word(call, r[8].uw[0] + 0x4c) = r[9].uw[0];
        r[7].ud[0] = sx(r[5].uw[0] << 4);
        r[7].ud[0] = sx(r[9].uw[0] + r[7].uw[0]);
        word(call, r[8].uw[0] + 0x50) = r[7].uw[0];
        r[8] = {};
        goto L133954;
    L133940:
        lq(call.ram, r[10].uw[0], &r[7]);
        sq(call.ram, r[9].uw[0], &r[7]);
        r[10].ud[0] = sx(r[10].uw[0] + 0x10);
        r[9].ud[0] = sx(r[9].uw[0] + 0x10);
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L133954:
        r[7].ud[0] = sd(r[8].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x133940))
                return;
            goto L133940;
        }
        r[8] = {};
        goto L1339e4;
    L13396c:
        r[7].ud[0] = sx(r[8].uw[0] << 2);
        r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
        r[7].ud[0] = sx(r[7].uw[0] << 4);
        r[7].ud[0] = sx(r[4].uw[0] + r[7].uw[0]);
        r[9].ud[0] = sx(r[7].uw[0] + 0x10f8);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x10f8)));
        if (r[7].ud[0] != r[3].ud[0])
            goto L1339e0;
        r[10] = {};
        goto L1339c0;
    L133998:
        r[7].ud[0] = sx(r[10].uw[0] << 2);
        r[7].ud[0] = sx(r[7].uw[0] + r[9].uw[0]);
        r[11].ud[0] = sx(r[7].uw[0] + 0x38);
        r[7].ud[0] = sx(word(call, r[7].uw[0] + 0x38));
        if (r[7].ud[0] == 0)
            goto L1339bc;
        r[7].ud[0] = sx(word(call, r[11].uw[0]));
        r[7].ud[0] = sx(r[7].uw[0] - r[6].uw[0]);
        word(call, r[11].uw[0]) = r[7].uw[0];
    L1339bc:
        r[10].ud[0] = sx(r[10].uw[0] + 0x1);
    L1339c0:
        r[7].ud[0] = sd(r[10].ud[0]) < 4 ? 1 : 0;
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x133998))
                return;
            goto L133998;
        }
        r[7].ud[0] = sx(word(call, r[9].uw[0] + 0x48));
        if (r[7].ud[0] == 0)
            goto L1339e0;
        r[7].ud[0] = sx(r[7].uw[0] - r[6].uw[0]);
        word(call, r[9].uw[0] + 0x48) = r[7].uw[0];
    L1339e0:
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1339e4:
        r[1].ud[0] = sd(r[8].ud[0]) < 196 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1339f8;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13396c))
                return;
            goto L13396c;
        }
    L1339f8:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e3c));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[4].uw[0] + 0x4e3c) = r[3].uw[0];
        r[6].ud[0] = r[5].ud[0] & 0x7;
        if (sd(r[5].ud[0]) >= 0)
            goto L133a1c;
        if (r[6].ud[0] == 0)
            goto L133a1c;
        r[6].ud[0] = sx(r[6].uw[0] - 0x8);
    L133a1c:
        if (r[6].ud[0] == 0)
            goto L133a38;
        r[3].ud[0] = 8;
        r[5].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4e3c));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[4].uw[0] + 0x4e3c) = r[3].uw[0];
    L133a38:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L133a3c:
        r[3].ud[0] = sd(r[2].ud[0]) < 72 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1338c8))
                return;
            goto L1338c8;
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x240, saves);
    }
    DC_RESUMES(0x1337f0, 0x133800, 0x13384c, 0x133840, 0x133940, 0x133998, 0x13396c, 0x1338c8);

    // int CTextureManager::EnterTextureFile(LOADTEXTURE_INFO *): a texture file's textures entered.
    DC_ROUTINE(0x134260, "EnterTextureFile__15CTextureManagerFP16LOADTEXTURE_INFO", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0] + 0x4e44) = r[5].uw[0];
        r[2].ud[0] = 1;
        return;
    }

    // int CTextureManager::LoadTextureBlockEX(int, LOADTEXTURE_INFO2 *): a block loaded from a list of files.
    DC_ROUTINE(0x1340c0, "LoadTextureBlockEX__15CTextureManagerFiP17LOADTEXTURE_INFO2", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {21, 0x90}, {20, 0x80}, {19, 0x70},
                                                                    {18, 0x60}, {17, 0x50}, {16, 0x40}};
        switch (call.from)
        {
        case 0x13414c: goto L13414c;
        case 0x134180: goto L134180;
        case 0x1341d0: goto L1341d0;
        case 0x1341f4: goto L1341f4;
        case 0x134110: goto L134110;
        case 0x134218: goto L134218;
        case 0x1340f8: goto L1340f8;
        default: break;
        }
        call.open(0xe0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[17] = {};
        goto L13421c;
    L1340f8:
        if (sd(r[20].ud[0]) < 0)
            goto L134108;
        if (r[20].ud[0] != r[17].ud[0])
            goto L134218;
    L134108:
        r[16] = r[19];
        r[18] = {};
    L134110:
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        if (r[2].ud[0] == 0)
            goto L134200;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[2].ud[0] == 0)
            goto L134200;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        if (r[2].ud[0] != r[17].ud[0])
            goto L1341f4;
        if (r[18].ud[0] != 0)
            goto L13414c;
        r[4] = r[21];
        r[5] = r[17];
        if (call.callGuest(8, 0x133580, 0x13414c)) // CTextureManager::BeginEnterTextureBlock
            return;
    L13414c:
        r[18].ud[0] = 1;
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0xd4) = r[2].uw[0];
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0xd4);
        r[7].ud[0] = sx(call.sp() + 0xd8);
        r[8].ud[0] = sx(call.sp() + 0xdc);
        if (call.callGuest(8, 0x133bb0, 0x134180)) // GetDummyInfo
            return;
    L134180:
        if (r[2].ud[0] == 0)
            goto L1341d8;
        dword(call, call.sp()) = 0;
        dword(call, call.sp() + 0x8) = 0;
        dword(call, call.sp() + 0x10) = 0;
        dword(call, call.sp() + 0x18) = 0;
        dword(call, call.sp() + 0x20) = 0;
        dword(call, call.sp() + 0x28) = 0;
        dword(call, call.sp() + 0x30) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = {};
        r[8].ud[0] = sx(word(call, call.sp() + 0xd4));
        r[9].ud[0] = sx(word(call, call.sp() + 0xd8));
        r[10].ud[0] = sx(word(call, call.sp() + 0xdc));
        r[11] = {};
        if (call.callGuest(8, 0x131b60, 0x1341d0)) // CTextureManager::EnterTextureEX
            return;
    L1341d0:
        goto L1341f4;
    L1341d8:
        r[7].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        r[6].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[5].ud[0] = sx(word(call, r[16].uw[0]));
        r[4] = r[21];
        r[8] = r[18];
        if (call.callGuest(8, 0x132ba0, 0x1341f4)) // CTextureManager::EnterIMGFile
            return;
    L1341f4:
        r[16].ud[0] = sx(r[16].uw[0] + 0xc);
        if (call.checkpoint(32, 0x134110))
            return;
        goto L134110;
    L134200:
        if (r[18].ud[0] == 0)
            goto L134218;
        r[4] = r[21];
        r[5] = r[17];
        if (call.callGuest(8, 0x133620, 0x134218)) // CTextureManager::EndEnterTextureBlock
            return;
    L134218:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L13421c:
        r[2].ud[0] = sd(r[17].ud[0]) < 72 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1340f8))
                return;
            goto L1340f8;
        }
        r[2] = {};
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1340c0, 0x13414c, 0x134180, 0x1341d0, 0x1341f4, 0x134110, 0x134218, 0x1340f8);

    // int CTextureManager::LoadTextureBlock(int, LOADTEXTURE_INFO *, unsigned int *): a block loaded from a list of
    // files.
    DC_ROUTINE(0x133d60, "LoadTextureBlock__15CTextureManagerFiP16LOADTEXTURE_INFOPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {22, 0xa0}, {21, 0x90}, {20, 0x80},
                                                                    {19, 0x70}, {18, 0x60}, {17, 0x50}, {16, 0x40}};
        switch (call.from)
        {
        case 0x133df4: goto L133df4;
        case 0x133e28: goto L133e28;
        case 0x133e78: goto L133e78;
        case 0x133e98: goto L133e98;
        case 0x133ebc: goto L133ebc;
        case 0x133db8: goto L133db8;
        case 0x133ee0: goto L133ee0;
        case 0x133da0: goto L133da0;
        default: break;
        }
        call.open(0xf0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[17] = {};
        goto L133ee4;
    L133da0:
        if (sd(r[21].ud[0]) < 0)
            goto L133db0;
        if (r[21].ud[0] != r[17].ud[0])
            goto L133ee0;
    L133db0:
        r[16] = r[20];
        r[18] = {};
    L133db8:
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        if (r[2].ud[0] == 0)
            goto L133ec8;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[2].ud[0] == 0)
            goto L133ec8;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        if (r[2].ud[0] != r[17].ud[0])
            goto L133ebc;
        if (r[18].ud[0] != 0)
            goto L133df4;
        r[4] = r[22];
        r[5] = r[17];
        if (call.callGuest(8, 0x133580, 0x133df4)) // CTextureManager::BeginEnterTextureBlock
            return;
    L133df4:
        r[18].ud[0] = 1;
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0xe4) = r[2].uw[0];
        word(call, call.sp() + 0xe8) = r[2].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0xec) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xe4);
        r[7].ud[0] = sx(call.sp() + 0xe8);
        r[8].ud[0] = sx(call.sp() + 0xec);
        if (call.callGuest(8, 0x133bb0, 0x133e28)) // GetDummyInfo
            return;
    L133e28:
        if (r[2].ud[0] == 0)
            goto L133e80;
        dword(call, call.sp()) = 0;
        dword(call, call.sp() + 0x8) = 0;
        dword(call, call.sp() + 0x10) = 0;
        dword(call, call.sp() + 0x18) = 0;
        dword(call, call.sp() + 0x20) = 0;
        dword(call, call.sp() + 0x28) = 0;
        dword(call, call.sp() + 0x30) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7] = {};
        r[8].ud[0] = sx(word(call, call.sp() + 0xe4));
        r[9].ud[0] = sx(word(call, call.sp() + 0xe8));
        r[10].ud[0] = sx(word(call, call.sp() + 0xec));
        r[11] = {};
        if (call.callGuest(8, 0x1313b0, 0x133e78)) // CTextureManager::EnterTexture
            return;
    L133e78:
        goto L133ebc;
    L133e80:
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        r[5] = r[19];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x133e98)) // LoadFile2
            return;
    L133e98:
        if (r[2].ud[0] == 0)
            goto L133ebc;
        r[4] = r[22];
        r[5] = r[19];
        r[6].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[7].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        r[8] = {};
        if (call.callGuest(8, 0x132ba0, 0x133ebc)) // CTextureManager::EnterIMGFile
            return;
    L133ebc:
        r[16].ud[0] = sx(r[16].uw[0] + 0xc);
        if (call.checkpoint(32, 0x133db8))
            return;
        goto L133db8;
    L133ec8:
        if (r[18].ud[0] == 0)
            goto L133ee0;
        r[4] = r[22];
        r[5] = r[17];
        if (call.callGuest(8, 0x133620, 0x133ee0)) // CTextureManager::EndEnterTextureBlock
            return;
    L133ee0:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L133ee4:
        r[2].ud[0] = sd(r[17].ud[0]) < 72 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x133da0))
                return;
            goto L133da0;
        }
        r[2] = {};
        goto out;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x133d60, 0x133df4, 0x133e28, 0x133e78, 0x133e98, 0x133ebc, 0x133db8, 0x133ee0, 0x133da0);

    // int CTextureManager::LoadTextureBlock(int, LOADTEXTURE_INFO2 *): a block loaded from a list of files.
    DC_ROUTINE(0x133f20, "LoadTextureBlock__15CTextureManagerFiP17LOADTEXTURE_INFO2", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {21, 0x90}, {20, 0x80}, {19, 0x70},
                                                                    {18, 0x60}, {17, 0x50}, {16, 0x40}};
        switch (call.from)
        {
        case 0x133fac: goto L133fac;
        case 0x133fe0: goto L133fe0;
        case 0x134030: goto L134030;
        case 0x134054: goto L134054;
        case 0x133f70: goto L133f70;
        case 0x134078: goto L134078;
        case 0x133f58: goto L133f58;
        default: break;
        }
        call.open(0xe0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[17] = {};
        goto L13407c;
    L133f58:
        if (sd(r[20].ud[0]) < 0)
            goto L133f68;
        if (r[20].ud[0] != r[17].ud[0])
            goto L134078;
    L133f68:
        r[16] = r[19];
        r[18] = {};
    L133f70:
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        if (r[2].ud[0] == 0)
            goto L134060;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (r[2].ud[0] == 0)
            goto L134060;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        if (r[2].ud[0] != r[17].ud[0])
            goto L134054;
        if (r[18].ud[0] != 0)
            goto L133fac;
        r[4] = r[21];
        r[5] = r[17];
        if (call.callGuest(8, 0x133580, 0x133fac)) // CTextureManager::BeginEnterTextureBlock
            return;
    L133fac:
        r[18].ud[0] = 1;
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0xd4) = r[2].uw[0];
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0xd4);
        r[7].ud[0] = sx(call.sp() + 0xd8);
        r[8].ud[0] = sx(call.sp() + 0xdc);
        if (call.callGuest(8, 0x133bb0, 0x133fe0)) // GetDummyInfo
            return;
    L133fe0:
        if (r[2].ud[0] == 0)
            goto L134038;
        dword(call, call.sp()) = 0;
        dword(call, call.sp() + 0x8) = 0;
        dword(call, call.sp() + 0x10) = 0;
        dword(call, call.sp() + 0x18) = 0;
        dword(call, call.sp() + 0x20) = 0;
        dword(call, call.sp() + 0x28) = 0;
        dword(call, call.sp() + 0x30) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = {};
        r[8].ud[0] = sx(word(call, call.sp() + 0xd4));
        r[9].ud[0] = sx(word(call, call.sp() + 0xd8));
        r[10].ud[0] = sx(word(call, call.sp() + 0xdc));
        r[11] = {};
        if (call.callGuest(8, 0x1313b0, 0x134030)) // CTextureManager::EnterTexture
            return;
    L134030:
        goto L134054;
    L134038:
        r[5].ud[0] = sx(word(call, r[16].uw[0]));
        r[4] = r[21];
        r[6].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[7].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        r[8] = {};
        if (call.callGuest(8, 0x132ba0, 0x134054)) // CTextureManager::EnterIMGFile
            return;
    L134054:
        r[16].ud[0] = sx(r[16].uw[0] + 0xc);
        if (call.checkpoint(32, 0x133f70))
            return;
        goto L133f70;
    L134060:
        if (r[18].ud[0] == 0)
            goto L134078;
        r[4] = r[21];
        r[5] = r[17];
        if (call.callGuest(8, 0x133620, 0x134078)) // CTextureManager::EndEnterTextureBlock
            return;
    L134078:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L13407c:
        r[2].ud[0] = sd(r[17].ud[0]) < 72 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x133f58))
                return;
            goto L133f58;
        }
        r[2] = {};
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x133f20, 0x133fac, 0x133fe0, 0x134030, 0x134054, 0x133f70, 0x134078, 0x133f58);

    // int CTextureManager::LoadTextureBlock(int, unsigned int *): a block loaded (the default list).
    DC_ROUTINE(0x133d30, "LoadTextureBlock__15CTextureManagerFiPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x133d48: goto L133d48;
        default: break;
        }
        call.open(0x10, saves);
        r[7] = r[6];
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x4e44));
        if (call.callGuest(8, 0x133d60, 0x133d48)) // CTextureManager::LoadTextureBlock
            return;
    L133d48:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x133d30, 0x133d48);

    // void CTextureTexAnime::Copy(CTexture *): an animated texture's record copied from a texture.
    DC_ROUTINE(0x167060, "Copy__16CTextureTexAnimeFP8CTexture", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[5].ud[0] == 0)
            goto L167098;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
        half(call, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x2)));
        half(call, r[4].uw[0] + 0x2) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x4)));
        half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x6)));
        half(call, r[4].uw[0] + 0x6) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = dword(call, r[5].uw[0] + 0x28);
        dword(call, r[4].uw[0] + 0x8) = r[3].ud[0];
        r[3].ud[0] = dword(call, r[5].uw[0] + 0x30);
        dword(call, r[4].uw[0] + 0x10) = r[3].ud[0];
    L167098:
        return;
    }

    // void CTextureManager::CleanUpTextureList(): the texture records packed (the cleared ones taken out).
    DC_ROUTINE(0x133a60, "CleanUpTextureList__15CTextureManagerFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x133ad4: goto L133ad4;
        case 0x133b00: goto L133b00;
        case 0x133aac: goto L133aac;
        case 0x133a80: goto L133a80;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16].ud[0] = 1;
        goto L133b1c;
    L133a80:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[7].ud[0] = sx(r[2].uw[0] + 0x10f8);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x1100)));
        if (r[2].ud[0] != 0)
            goto L133b18;
        r[3].ud[0] = sx(r[16].uw[0] + 0x1);
        goto L133b0c;
    L133aac:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x10f8);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x1100)));
        if (r[2].ud[0] == 0)
            goto L133b08;
        r[5].ud[0] = 5;
        r[6] = r[4];
    L133ad4:
        r[3].ud[0] = dword(call, r[6].uw[0]);
        r[2].ud[0] = dword(call, r[6].uw[0] + 0x8);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        dword(call, r[7].uw[0]) = r[3].ud[0];
        dword(call, r[7].uw[0] + 0x8) = r[2].ud[0];
        r[7].ud[0] = sx(r[7].uw[0] + 0x10);
        if (sd(r[5].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x133ad4))
                return;
            goto L133ad4;
        }
        if (call.callGuest(8, 0x130f20, 0x133b00)) // CTexture::Initialize
            return;
    L133b00:
        goto L133b18;
    L133b08:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L133b0c:
        r[2].ud[0] = sd(r[3].ud[0]) < 196 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x133aac))
                return;
            goto L133aac;
        }
    L133b18:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L133b1c:
        r[2].ud[0] = sd(r[16].ud[0]) < 195 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x133a80))
                return;
            goto L133a80;
        }
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x133a60, 0x133ad4, 0x133b00, 0x133aac, 0x133a80);

    // GetStr(char *, char *): a leaf (no calls).
    DC_ROUTINE(0x133b50, "GetStr__FPcPc", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x133b6c: goto L133b6c;
        default: break;
        }
        r[3] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[2].ud[0] != 0)
            goto L133b88;
        r[2] = {};
        goto L133ba4;
    L133b6c:
        r[2].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[2].ud[0] == 0)
            goto L133b98;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L133b88:
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[2].ud[0] = 0x23;
        if (r[6].ud[0] != r[2].ud[0])
        {
            if (call.checkpoint(32, 0x133b6c))
                return;
            goto L133b6c;
        }
    L133b98:
        r[2].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(0);
        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
    L133ba4:
        return;
    }
    DC_RESUMES(0x133b50, 0x133b6c);

    // GetDummyInfo(char *, char *, int *, int *, int *): it calls GetStr, atoi, strcpy.
    DC_ROUTINE(0x133bb0, "GetDummyInfo__FPcPcPiPiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x133c40: goto L133c40;
        case 0x133c64: goto L133c64;
        case 0x133c80: goto L133c80;
        case 0x133c94: goto L133c94;
        case 0x133cb0: goto L133cb0;
        case 0x133cc4: goto L133cc4;
        case 0x133cdc: goto L133cdc;
        case 0x133cf0: goto L133cf0;
        default: break;
        }
        call.open(0xd0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[23] = r[8];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[2].ud[0] = 0x23;
        if (r[3].ud[0] == r[2].ud[0])
            goto L133c08;
        r[2] = {};
        goto L133d00;
    L133c08:
        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
        r[16].ud[0] = 0x20;
        r[17] = r[16];
        r[18].ud[0] = 4;
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250b80;
        r[5].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[2].uw[0], &r[3]);
        lq(call.ram, (r[2].uw[0] + 0x10), &r[2]);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[4] = r[22];
        if (call.callGuest(8, 0x133b50, 0x133c40)) // GetStr
            return;
    L133c40:
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L133c50;
        byte(call, call.sp() + 0x90) = static_cast<uint8_t>(0);
    L133c50:
        r[22].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0xb8);
        if (call.callGuest(8, 0x133b50, 0x133c64)) // GetStr
            return;
    L133c64:
        r[22].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L133c84;
        r[4] = r[5];
        if (call.callGuest(8, 0x100238, 0x133c80)) // atoi
            return;
    L133c80:
        r[16] = r[2];
    L133c84:
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x133b50, 0x133c94)) // GetStr
            return;
    L133c94:
        r[22].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L133cb4;
        r[4] = r[5];
        if (call.callGuest(8, 0x100238, 0x133cb0)) // atoi
            return;
    L133cb0:
        r[17] = r[2];
    L133cb4:
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0xc8);
        if (call.callGuest(8, 0x133b50, 0x133cc4)) // GetStr
            return;
    L133cc4:
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L133ce0;
        r[4] = r[5];
        if (call.callGuest(8, 0x100238, 0x133cdc)) // atoi
            return;
    L133cdc:
        r[18] = r[2];
    L133ce0:
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x105568, 0x133cf0)) // strcpy
            return;
    L133cf0:
        word(call, r[20].uw[0]) = r[16].uw[0];
        word(call, r[19].uw[0]) = r[17].uw[0];
        word(call, r[23].uw[0]) = r[18].uw[0];
        r[2].ud[0] = 1;
    L133d00:
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x133bb0, 0x133c40, 0x133c64, 0x133c80, 0x133c94, 0x133cb0, 0x133cc4, 0x133cdc, 0x133cf0);

    // PageConv8to32(int, int, unsigned char *, unsigned char *): it calls memset, memcpy, BlockConv8to32.
    DC_ROUTINE(0x134270, "PageConv8to32__FiiPUcPUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1342c0: goto L1342c0;
        case 0x1342b4: goto L1342b4;
        case 0x134328: goto L134328;
        case 0x13433c: goto L13433c;
        case 0x1343a4: goto L1343a4;
        case 0x134390: goto L134390;
        case 0x1343cc: goto L1343cc;
        case 0x134410: goto L134410;
        case 0x1343fc: goto L1343fc;
        case 0x134354: goto L134354;
        case 0x134348: goto L134348;
        default: break;
        }
        call.open(0x3b0, saves);
        r[22] = r[6];
        r[30] = r[7];
        r[6] = {};
        r[18] = {};
        goto L1342fc;
    L1342b4:
        r[19] = {};
        goto L1342ec;
    L1342c0:
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250c20;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0xb0) = r[19].uw[0];
        word(call, r[2].uw[0] + 0x130) = r[18].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L1342ec:
        r[2].ud[0] = sd(r[19].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1342c0))
                return;
            goto L1342c0;
        }
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1342fc:
        r[2].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1342b4))
                return;
            goto L1342b4;
        }
        r[21].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 4));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 4));
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x1b0);
        r[5] = {};
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x103568, 0x134328)) // memset
            return;
    L134328:
        r[4].ud[0] = sx(call.sp() + 0x2b0);
        r[5] = {};
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x103568, 0x13433c)) // memset
            return;
    L13433c:
        r[18] = {};
        goto L13443c;
    L134348:
        r[19] = {};
        goto L13442c;
    L134354:
        r[16].ud[0] = sx(call.sp() + 0x1b0);
        r[2].ud[0] = sx(r[18].uw[0] << 11);
        r[3].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[19].uw[0] << 4);
        r[17].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[21].uw[0]);
        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250ba0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[23].ud[0] = sx(word(call, r[2].uw[0]));
        r[20] = {};
        goto L1343b0;
    L134390:
        r[4] = r[16];
        r[5] = r[17];
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x1033b0, 0x1343a4)) // memcpy
            return;
    L1343a4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x10);
        r[17].ud[0] = sx(r[17].uw[0] + 0x80);
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L1343b0:
        r[2].ud[0] = sd(r[20].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x134390))
                return;
            goto L134390;
        }
        r[4].ud[0] = sx(call.sp() + 0x1b0);
        r[5].ud[0] = sx(call.sp() + 0x2b0);
        if (call.callGuest(8, 0x134490, 0x1343cc)) // BlockConv8to32
            return;
    L1343cc:
        r[16].ud[0] = sx(call.sp() + 0x2b0);
        r[2].ud[0] = sx(r[23].uw[0] << 2);
        r[4].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x130));
        r[2].ud[0] = sx(r[2].uw[0] << 11);
        r[3].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0xb0));
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[17].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[20] = {};
        goto L13441c;
    L1343fc:
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x134410)) // memcpy
            return;
    L134410:
        r[16].ud[0] = sx(r[16].uw[0] + 0x20);
        r[17].ud[0] = sx(r[17].uw[0] + 0x100);
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L13441c:
        r[2].ud[0] = sd(r[20].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1343fc))
                return;
            goto L1343fc;
        }
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L13442c:
        r[2].ud[0] = sd(r[19].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x134354))
                return;
            goto L134354;
        }
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L13443c:
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x134348))
                return;
            goto L134348;
        }
        r[2] = {};
        goto out;
    out:
        call.close(0x3b0, saves);
    }
    DC_RESUMES(0x134270, 0x1342c0, 0x1342b4, 0x134328, 0x13433c, 0x1343a4, 0x134390, 0x1343cc, 0x134410, 0x1343fc,
               0x134354, 0x134348);

    // BlockConv8to32(unsigned char *, unsigned char *): a leaf (no calls).
    DC_ROUTINE(0x134490, "BlockConv8to32__FPUcPUc", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1344c0: goto L1344c0;
        case 0x1344b4: goto L1344b4;
        case 0x1344a0: goto L1344a0;
        default: break;
        }
        r[10] = {};
        r[8] = {};
        goto L134514;
    L1344a0:
        r[2].ud[0] = r[8].ud[0] & 0x1;
        r[9].ud[0] = sx(r[2].uw[0] << 6);
        r[6] = {};
        goto L134500;
    L1344b4:
        r[7] = {};
        goto L1344f0;
    L1344c0:
        r[3].ud[0] = sx(r[9].uw[0] << 2);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250ca0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[3].ud[0] = byte(call, r[2].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] + r[10].uw[0]);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[10].ud[0] = sx(r[10].uw[0] + 0x1);
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1344f0:
        r[2].ud[0] = r[7].ud[0] < 0x4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1344c0))
                return;
            goto L1344c0;
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L134500:
        r[2].ud[0] = r[6].ud[0] < 0x10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1344b4))
                return;
            goto L1344b4;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x40);
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L134514:
        r[2].ud[0] = r[8].ud[0] < 0x4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1344a0))
                return;
            goto L1344a0;
        }
        r[2] = {};
        return;
    }
    DC_RESUMES(0x134490, 0x1344c0, 0x1344b4, 0x1344a0);

    // Conv8to32(int, int, unsigned char *, unsigned char *): it calls memset, memcpy, PageConv8to32.
    DC_ROUTINE(0x134530, "Conv8to32__FiiPUcPUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x134580: goto L134580;
        case 0x134594: goto L134594;
        case 0x134654: goto L134654;
        case 0x134640: goto L134640;
        case 0x134688: goto L134688;
        case 0x1346cc: goto L1346cc;
        case 0x1346b8: goto L1346b8;
        case 0x134614: goto L134614;
        case 0x134608: goto L134608;
        default: break;
        }
        call.open(0x40d0, saves);
        r[22] = r[4];
        r[21] = r[5];
        word(call, call.sp() + 0xcc) = r[6].uw[0];
        word(call, call.sp() + 0xc8) = r[7].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5] = {};
        r[6].ud[0] = 0x2000;
        if (call.callGuest(8, 0x103568, 0x134580)) // memset
            return;
    L134580:
        r[4].ud[0] = sx(call.sp() + 0x20d0);
        r[5] = {};
        r[6].ud[0] = 0x2000;
        if (call.callGuest(8, 0x103568, 0x134594)) // memset
            return;
    L134594:
        r[2].ud[0] = sx(r[22].uw[0] - 0x1);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
        r[19].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[21].uw[0] - 0x1);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = 1;
        if (r[19].ud[0] != r[2].ud[0])
            goto L1345c8;
        r[20].ud[0] = sx(r[22].uw[0] << 1);
        goto L1345d0;
    L1345c8:
        r[22].ud[0] = 0x80;
        r[20].ud[0] = 0x100;
    L1345d0:
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        if (r[2].ud[0] != r[3].ud[0])
            goto L1345f0;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0]) >> 1));
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        goto L1345fc;
    L1345f0:
        r[21].ud[0] = 0x40;
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0xb0) = r[2].uw[0];
    L1345fc:
        r[16] = {};
        goto L134700;
    L134608:
        r[17] = {};
        goto L1346f0;
    L134614:
        r[2].ud[0] = sx(r[22].uw[0] << 6);
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[22].uw[0], r[17].uw[0]);
        r[30].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[23].ud[0] = sx(call.sp() + 0xd0);
        r[18] = {};
        goto L134664;
    L134640:
        r[4] = r[23];
        r[5] = r[30];
        r[6] = r[22];
        if (call.callGuest(8, 0x1033b0, 0x134654)) // memcpy
            return;
    L134654:
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[19].uw[0]);
        r[30].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
        r[23].ud[0] = sx(r[23].uw[0] + 0x80);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L134664:
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x134640))
                return;
            goto L134640;
        }
        r[4].ud[0] = 0x80;
        r[5].ud[0] = 0x40;
        r[6].ud[0] = sx(call.sp() + 0xd0);
        r[7].ud[0] = sx(call.sp() + 0x20d0);
        if (call.callGuest(8, 0x134270, 0x134688)) // PageConv8to32
            return;
    L134688:
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(word(call, call.sp() + 0xc8));
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[20].uw[0], r[17].uw[0]);
        r[30].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[23].ud[0] = sx(call.sp() + 0x20d0);
        r[18] = {};
        goto L1346dc;
    L1346b8:
        r[4] = r[30];
        r[5] = r[23];
        r[6] = r[20];
        if (call.callGuest(8, 0x1033b0, 0x1346cc)) // memcpy
            return;
    L1346cc:
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[19].uw[0]);
        r[30].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
        r[23].ud[0] = sx(r[23].uw[0] + 0x100);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1346dc:
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1346b8))
                return;
            goto L1346b8;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1346f0:
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x134614))
                return;
            goto L134614;
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L134700:
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x134608))
                return;
            goto L134608;
        }
        r[2] = {};
        goto out;
    out:
        call.close(0x40d0, saves);
    }
    DC_RESUMES(0x134530, 0x134580, 0x134594, 0x134654, 0x134640, 0x134688, 0x1346cc, 0x1346b8, 0x134614, 0x134608);

    // CTextureManager::print_buff_info(): a leaf (no calls).
    DC_ROUTINE(0x134750, "print_buff_info__15CTextureManagerFv", leaf, v0)
    {
        return;
    }

    // DrawEditEffect(EDIT_EFFECT_INFO *, CCamera *, CEffectGroup *): it calls CFrame::GetWorldPosition, setbilinear,
    // CCandleEffect::SetPosition, CCandleEffect::SetScale, CCandleEffect::Draw, CFireOmni::DrawFire, EffectSmoke.
    DC_ROUTINE(0x166e10, "DrawEditEffect__FP16EDIT_EFFECT_INFOP7CCameraP12CEffectGroup", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x166e68: goto L166e68;
        case 0x166ec0: goto L166ec0;
        case 0x166ed4: goto L166ed4;
        case 0x166eec: goto L166eec;
        case 0x166efc: goto L166efc;
        case 0x166fe4: goto L166fe4;
        case 0x167014: goto L167014;
        case 0x167038: goto L167038;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        if (r[19].ud[0] == 0)
            goto L167038;
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
        if (sd(r[3].ud[0]) <= 0)
            goto L167038;
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x20));
        if (r[4].ud[0] == 0)
            goto L167038;
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(r[19].uw[0] + 0x30);
        if (call.callGuest(8, 0x128d60, 0x166e68)) // CFrame::GetWorldPosition
            return;
    L166e68:
        f[12] = word(call, r[19].uw[0] + 0x50);
        f[20] = f[12];
        r[5].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
        r[3].ud[0] = 4;
        if (r[5].ud[0] == r[3].ud[0])
            goto L16701c;
        r[3].ud[0] = 3;
        if (r[5].ud[0] == r[3].ud[0])
            goto L166f38;
        r[3].ud[0] = 2;
        if (r[5].ud[0] == r[3].ud[0])
            goto L166f38;
        r[4].ud[0] = 1;
        if (r[5].ud[0] == r[4].ud[0])
            goto L166f38;
        r[3].ud[0] = 6;
        if (r[5].ud[0] == r[3].ud[0])
            goto L166eb8;
        goto L167038;
    L166eb8:
        if (call.callGuest(8, 0x15bc10, 0x166ec0)) // setbilinear
            return;
    L166ec0:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18f30;
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x163ab0, 0x166ed4)) // CCandleEffect::SetPosition
            return;
    L166ed4:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18f30;
        f[12] = word(call, r[19].uw[0] + 0x50);
        f[13] = word(call, r[19].uw[0] + 0x54);
        if (call.callGuest(8, 0x163aa0, 0x166eec)) // CCandleEffect::SetScale
            return;
    L166eec:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18f30;
        if (call.callGuest(8, 0x163b20, 0x166efc)) // CCandleEffect::Draw
            return;
    L166efc:
        f[0] = gpWord(call, -0x7f80);
        f[20] = bozo::fmul(call.ctx, f[20], f[0]);
        f[1] = word(call, call.sp() + 0x64);
        r[3].ud[0] = 0x40800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x64) = f[0];
        f[1] = word(call, r[19].uw[0] + 0x60);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L167038;
        }
    L166f38:
        f[1] = gpWord(call, -0x7f80);
        f[0] = word(call, call.sp() + 0x68);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x64);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x60);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d18f10) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[2]);
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d18f14) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[3]);
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d18f18) = f[0];
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d18f1c) = r[2].uw[0];
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L166fa8;
        r[16].ud[0] = 3;
    L166fa8:
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
            goto L166fb8;
        r[16].ud[0] = 1;
    L166fb8:
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
            goto L166fc8;
        r[16].ud[0] = 2;
    L166fc8:
        r[2].ud[0] = 6;
        if (r[3].ud[0] != r[2].ud[0])
            goto L166fd8;
        r[16].ud[0] = 2;
    L166fd8:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x166fe4)) // setbilinear
            return;
    L166fe4:
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d18ef0;
        r[5].ud[0] = 1;
        r[6] = r[5];
        r[7] = r[18];
        r[8].ud[0] = sx(call.sp() + 0x60);
        f[12] = f[20];
        r[9] = r[16];
        if (call.callGuest(8, 0x161ac0, 0x167014)) // CFireOmni::DrawFire
            return;
    L167014:
        goto L167038;
    L16701c:
        if (r[17].ud[0] == 0)
            goto L167038;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = 0xd;
        if (call.callGuest(8, 0x164bd0, 0x167038)) // EffectSmoke
            return;
    L167038:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x166e10, 0x166e68, 0x166ec0, 0x166ed4, 0x166eec, 0x166efc, 0x166fe4, 0x167014, 0x167038);

    // CTextureManager::SearchTextureName(char *, int): a leaf (no calls).
    DC_ROUTINE(0x131180, "SearchTextureName__15CTextureManagerFPci", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1311d0: goto L1311d0;
        case 0x1311a0: goto L1311a0;
        default: break;
        }
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[7].ud[0] = sx(r[3].uw[0] + 0x10f8);
        goto L131234;
    L1311a0:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0] + 0x8)));
        if (r[3].ud[0] == 0)
            goto L13122c;
        if (sd(r[6].ud[0]) < 0)
            goto L1311c0;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
        if (r[6].ud[0] != r[3].ud[0])
            goto L13122c;
    L1311c0:
        r[8] = r[5];
        r[9].ud[0] = sx(r[7].uw[0] + 0x8);
        goto L1311f0;
    L1311d0:
        r[4].ud[0] = r[10].ud[0] << 56;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
        r[3].ud[0] = r[3].ud[0] << 56;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
        if (r[4].ud[0] != r[3].ud[0])
            goto L131208;
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
    L1311f0:
        r[10].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[8].uw[0])));
        if (r[10].ud[0] == 0)
            goto L131208;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[9].uw[0])));
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1311d0))
                return;
            goto L1311d0;
        }
    L131208:
        r[3].ud[0] = r[10].ud[0] << 56;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
        if (r[3].ud[0] != 0)
            goto L13122c;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[9].uw[0])));
        if (r[3].ud[0] != 0)
            goto L13122c;
        goto L131240;
    L13122c:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[7].ud[0] = sx(r[7].uw[0] - 0x50);
    L131234:
        if (sd(r[2].ud[0]) >= 0)
        {
            if (call.checkpoint(32, 0x1311a0))
                return;
            goto L1311a0;
        }
        r[2].ud[0] = sx(0xffffffff);
    L131240:
        return;
    }
    DC_RESUMES(0x131180, 0x1311d0, 0x1311a0);

    // MGDrawShadowFast(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST, sceVif1PkCall,
    // MGDraw.
    DC_ROUTINE(0x1303b0, "MGDrawShadowFast__FP6CFramePfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1303e0: goto L1303e0;
        case 0x1303f4: goto L1303f4;
        case 0x13042c: goto L13042c;
        case 0x130468: goto L130468;
        case 0x130480: goto L130480;
        case 0x130498: goto L130498;
        case 0x1304b8: goto L1304b8;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        r[17] = r[6];
        if (r[16].ud[0] == 0)
            goto L1304b8;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c757d0;
        if (call.callGuest(8, 0x121830, 0x1303e0)) // sceVu0CopyVector
            return;
    L1303e0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c757e0;
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x1303f4)) // sceVu0CopyVector
            return;
    L1303f4:
        goto L130480;
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = sx(call.sp() + 0x38);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0x34);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x34) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x13042c)) // MGSetGsZBUF
            return;
    L13042c:
        r[4].ud[0] = byte(call, call.sp() + 0x38);
        r[3].ud[0] = 0 & 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x38) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x39);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        r[2].ud[0] = sx(0xffffffbf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x39) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x38);
        if (call.callGuest(8, 0x12edf0, 0x130468)) // MGSetGsTEST
            return;
    L130468:
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x249900;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x130480)) // sceVif1PkCall
            return;
    L130480:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1c70000;
        word(call, 0x1c75840) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12ed80, 0x130498)) // MGDraw
            return;
    L130498:
        r[1].ud[0] = 0x1c70000;
        word(call, 0x1c75840) = 0;
        goto L1304b8;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1304b8)) // sceVif1PkCall
            return;
    L1304b8:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1303b0, 0x1303e0, 0x1303f4, 0x13042c, 0x130468, 0x130480, 0x130498, 0x1304b8);

    // MGDrawShadowFast2(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST,
    // sceVif1PkCall, MGDraw.
    DC_ROUTINE(0x1304d0, "MGDrawShadowFast2__FP6CFramePfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x130500: goto L130500;
        case 0x130514: goto L130514;
        case 0x13054c: goto L13054c;
        case 0x130588: goto L130588;
        case 0x1305a0: goto L1305a0;
        case 0x1305b8: goto L1305b8;
        case 0x1305d8: goto L1305d8;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        r[17] = r[6];
        if (r[16].ud[0] == 0)
            goto L1305d8;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c757d0;
        if (call.callGuest(8, 0x121830, 0x130500)) // sceVu0CopyVector
            return;
    L130500:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c757e0;
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x130514)) // sceVu0CopyVector
            return;
    L130514:
        goto L1305a0;
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = sx(call.sp() + 0x38);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0x34);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x34) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x13054c)) // MGSetGsZBUF
            return;
    L13054c:
        r[4].ud[0] = byte(call, call.sp() + 0x38);
        r[3].ud[0] = 0 & 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x38) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x39);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        r[2].ud[0] = sx(0xffffffbf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x39) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x38);
        if (call.callGuest(8, 0x12edf0, 0x130588)) // MGSetGsTEST
            return;
    L130588:
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x24dbf0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1305a0)) // sceVif1PkCall
            return;
    L1305a0:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1c70000;
        word(call, 0x1c75840) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12ed80, 0x1305b8)) // MGDraw
            return;
    L1305b8:
        r[1].ud[0] = 0x1c70000;
        word(call, 0x1c75840) = 0;
        goto L1305d8;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1305d8)) // sceVif1PkCall
            return;
    L1305d8:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1304d0, 0x130500, 0x130514, 0x13054c, 0x130588, 0x1305a0, 0x1305b8, 0x1305d8);

    // MGDrawShadow(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST, sceVif1PkCall,
    // sceVu0CopyMatrix, MGDraw.
    DC_ROUTINE(0x1305f0, "MGDrawShadow__FP6CFramePfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x130620: goto L130620;
        case 0x130634: goto L130634;
        case 0x13066c: goto L13066c;
        case 0x1306a8: goto L1306a8;
        case 0x1306c0: goto L1306c0;
        case 0x1306e0: goto L1306e0;
        case 0x1306f4: goto L1306f4;
        case 0x130700: goto L130700;
        case 0x130714: goto L130714;
        case 0x130728: goto L130728;
        case 0x130748: goto L130748;
        default: break;
        }
        call.open(0xc0, saves);
        r[16] = r[4];
        r[17] = r[6];
        if (r[16].ud[0] == 0)
            goto L130748;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c757d0;
        if (call.callGuest(8, 0x121830, 0x130620)) // sceVu0CopyVector
            return;
    L130620:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c757e0;
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x130634)) // sceVu0CopyVector
            return;
    L130634:
        goto L1306c0;
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = sx(call.sp() + 0xb8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0xb4);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0xb4) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x13066c)) // MGSetGsZBUF
            return;
    L13066c:
        r[4].ud[0] = byte(call, call.sp() + 0xb8);
        r[3].ud[0] = 0 & 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0xb8) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0xb9);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        r[2].ud[0] = sx(0xffffffbf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0xb9) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xb8);
        if (call.callGuest(8, 0x12edf0, 0x1306a8)) // MGSetGsTEST
            return;
    L1306a8:
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x24b670;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1306c0)) // sceVif1PkCall
            return;
    L1306c0:
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1c70000;
        word(call, 0x1c75840) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x1c70000;
        r[5].ud[0] = 0x1c75750;
        if (call.callGuest(8, 0x121840, 0x1306e0)) // sceVu0CopyMatrix
            return;
    L1306e0:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[2].ud[0] = 0x1c70000;
        r[5].ud[0] = 0x1c75790;
        if (call.callGuest(8, 0x121840, 0x1306f4)) // sceVu0CopyMatrix
            return;
    L1306f4:
        r[4] = r[16];
        if (call.callGuest(8, 0x12ed80, 0x130700)) // MGDraw
            return;
    L130700:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75750;
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x121840, 0x130714)) // sceVu0CopyMatrix
            return;
    L130714:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75790;
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121840, 0x130728)) // sceVu0CopyMatrix
            return;
    L130728:
        r[1].ud[0] = 0x1c70000;
        word(call, 0x1c75840) = 0;
        goto L130748;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x130748)) // sceVif1PkCall
            return;
    L130748:
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1305f0, 0x130620, 0x130634, 0x13066c, 0x1306a8, 0x1306c0, 0x1306e0, 0x1306f4, 0x130700, 0x130714,
               0x130728, 0x130748);

    // MGDrawShade(CFrame *): it calls MGSetGsZBUF, MGSetGsTEST, MGSetGsALPHA, MGDraw.
    DC_ROUTINE(0x130760, "MGDrawShade__FP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1307b0: goto L1307b0;
        case 0x1307ec: goto L1307ec;
        case 0x130864: goto L130864;
        case 0x13087c: goto L13087c;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        if (r[16].ud[0] == 0)
            goto L130884;
        r[4].ud[0] = sx(call.sp() + 0x28);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0x2c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x2c) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x1307b0)) // MGSetGsZBUF
            return;
    L1307b0:
        r[4].ud[0] = byte(call, call.sp() + 0x30);
        r[3].ud[0] = 0 & 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x30) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x31);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        r[2].ud[0] = sx(0xffffffbf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x31) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x12edf0, 0x1307ec)) // MGSetGsTEST
            return;
    L1307ec:
        r[4].ud[0] = sx(call.sp() + 0x38);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0x38);
        r[3].ud[0] = 0 + 0x2;
        r[2].ud[0] = sx(0xfffffffc);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x38) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x38);
        r[3].ud[0] = 0 + 0x8;
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x38) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x38);
        r[3].ud[0] = 0 + 0x20;
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x38) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x38);
        r[2].ud[0] = 0 & 0x3;
        r[3].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x38) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12ef90, 0x130864)) // MGSetGsALPHA
            return;
    L130864:
        r[2].ud[0] = 8;
        r[1].ud[0] = 0x1c70000;
        word(call, 0x1c75840) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12ed80, 0x13087c)) // MGDraw
            return;
    L13087c:
        r[1].ud[0] = 0x1c70000;
        word(call, 0x1c75840) = 0;
    L130884:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x130760, 0x1307b0, 0x1307ec, 0x130864, 0x13087c);

    // SetTextureInfo(CTexture *, char *, TM2_head *): it calls strcpy.
    DC_ROUTINE(0x134760, "SetTextureInfo__FP8CTexturePcP8TM2_head", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13487c: goto L13487c;
        case 0x1348b0: goto L1348b0;
        case 0x1348cc: goto L1348cc;
        case 0x134908: goto L134908;
        case 0x13492c: goto L13492c;
        case 0x134958: goto L134958;
        case 0x13497c: goto L13497c;
        default: break;
        }
        call.open(0x90, saves);
        r[22] = r[4];
        r[2].ud[0] = sx(r[6].uw[0] + 0x10);
        r[16].ud[0] = half(call, r[6].uw[0] + 0x24);
        r[17].ud[0] = half(call, r[6].uw[0] + 0x26);
        r[19] = {};
        r[6].ud[0] = byte(call, r[6].uw[0] + 0x23);
        r[3].ud[0] = 5;
        if (r[6].ud[0] == r[3].ud[0])
            goto L13481c;
        r[4].ud[0] = 4;
        if (r[6].ud[0] == r[4].ud[0])
            goto L13480c;
        r[3].ud[0] = 3;
        if (r[6].ud[0] == r[3].ud[0])
            goto L134800;
        r[4].ud[0] = 2;
        if (r[6].ud[0] == r[4].ud[0])
            goto L1347f0;
        r[3].ud[0] = 1;
        if (r[6].ud[0] == r[3].ud[0])
            goto L1347e0;
        goto L134824;
    L1347e0:
        r[19] = r[4];
        r[18] = r[4];
        goto L134824;
    L1347f0:
        r[19].ud[0] = 1;
        r[18] = r[3];
        goto L134824;
    L134800:
        r[18] = r[4];
        goto L134824;
    L13480c:
        r[19].ud[0] = 0x14;
        r[18] = {};
        goto L134824;
    L13481c:
        r[19].ud[0] = 0x13;
        r[18].ud[0] = 1;
    L134824:
        r[20] = {};
        r[3].ud[0] = half(call, r[2].uw[0] + 0xc);
        r[21].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L134844;
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
        r[20].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
    L134844:
        r[3].ud[0] = 0x250000;
        r[3].ud[0] = 0x250ea0;
        r[4].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[8].ud[0] = byte(call, r[2].uw[0] + 0x11);
        r[1].ud[0] = sd(r[8].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1348a4;
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x40));
        r[4].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
        r[6].ud[0] = 1;
        goto L134898;
    L13487c:
        r[7].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[7].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0x80) = r[4].uw[0];
        r[3].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x40));
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L134898:
        r[3].ud[0] = sd(r[6].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13487c))
                return;
            goto L13487c;
        }
    L1348a4:
        r[4].ud[0] = sx(r[22].uw[0] + 0x8);
        if (call.callGuest(8, 0x105568, 0x1348b0)) // strcpy
            return;
    L1348b0:
        half(call, r[22].uw[0] + 0x2) = static_cast<uint16_t>(r[16].uw[0]);
        half(call, r[22].uw[0] + 0x4) = static_cast<uint16_t>(r[17].uw[0]);
        half(call, r[22].uw[0] + 0x6) = static_cast<uint16_t>(r[18].uw[0]);
        word(call, r[22].uw[0] + 0x38) = r[21].uw[0];
        r[5].ud[0] = 1;
        goto L1348e4;
    L1348cc:
        r[6].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[6].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x80));
        r[3].ud[0] = sx(r[6].uw[0] + r[22].uw[0]);
        word(call, r[3].uw[0] + 0x38) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1348e4:
        r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1348cc))
                return;
            goto L1348cc;
        }
        word(call, r[22].uw[0] + 0x48) = r[20].uw[0];
        r[6] = {};
        r[3] = {};
        r[5] = r[16];
        goto L134910;
    L134908:
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 1));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L134910:
        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x134908))
                return;
            goto L134908;
        }
        r[5].ud[0] = 1;
        r[7] = {};
        goto L134934;
    L13492c:
        r[5].ud[0] = sx(r[5].uw[0] << 1);
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L134934:
        r[4].ud[0] = sd(r[7].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13492c))
                return;
            goto L13492c;
        }
        if (r[16].ud[0] == r[5].ud[0])
            goto L13494c;
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L13494c:
        r[5] = r[17];
        goto L134960;
    L134958:
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 1));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L134960:
        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x134958))
                return;
            goto L134958;
        }
        r[5].ud[0] = 1;
        r[7] = {};
        goto L134984;
    L13497c:
        r[5].ud[0] = sx(r[5].uw[0] << 1);
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L134984:
        r[4].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x13497c))
                return;
            goto L13497c;
        }
        if (r[17].ud[0] == r[5].ud[0])
            goto L13499c;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L13499c:
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 6));
        if (sd(r[5].ud[0]) > 0)
            goto L1349ac;
        r[5].ud[0] = 1;
    L1349ac:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[22].uw[0] + 0x6)));
        r[1].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L134a10;
        r[4].ud[0] = r[5].ud[0] << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[5].ud[0] = r[4].ud[0] << 14;
        r[4].ud[0] = r[19].ud[0] << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[4].ud[0] = r[4].ud[0] << 20;
        r[5].ud[0] = r[5].ud[0] | r[4].ud[0];
        r[4].ud[0] = r[6].ud[0] << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[4].ud[0] = r[4].ud[0] << 26;
        r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[3].ud[0] = r[3].ud[0] << 30;
        r[4].ud[0] = r[3].ud[0] | r[4].ud[0];
        r[3].ud[0] = 4;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = r[4].ud[0] | r[3].ud[0];
        dword(call, r[22].uw[0] + 0x28) = r[3].ud[0];
        goto L134a60;
    L134a10:
        r[4].ud[0] = r[5].ud[0] << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[5].ud[0] = r[4].ud[0] << 14;
        r[4].ud[0] = r[19].ud[0] << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[4].ud[0] = r[4].ud[0] << 20;
        r[5].ud[0] = r[5].ud[0] | r[4].ud[0];
        r[4].ud[0] = r[6].ud[0] << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[4].ud[0] = r[4].ud[0] << 26;
        r[4].ud[0] = r[4].ud[0] | r[5].ud[0];
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[3].ud[0] = r[3].ud[0] << 30;
        r[4].ud[0] = r[3].ud[0] | r[4].ud[0];
        r[3].ud[0] = 0x20000000;
        r[3].ud[0] = r[3].ud[0] | 0x4;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = r[4].ud[0] | r[3].ud[0];
        dword(call, r[22].uw[0] + 0x28) = r[3].ud[0];
    L134a60:
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x134760, 0x13487c, 0x1348b0, 0x1348cc, 0x134908, 0x13492c, 0x134958, 0x13497c);
}
