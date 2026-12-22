// CTextureManager's set-up and loading (texture.cpp has its lookups): the manager's buffer and blocks, a block's entry
// begun and ended, a texture entered (EnterTextureEX: its record, its pixels and palette, the GS page it is sent to by
// the port's ReloadTexture), a picture file's textures (EnterIMGFile), a texture file's and a block's loads, a block
// deleted, the buffer cleaned up, and the CTexture and CTextureBlock records' set-up. The texture records stay in
// guest RAM (TexManager), which the port's native lookups (SearchTextureName, EnterFixTexture, CleanUpTextureList)
// read.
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

    // CTexture::CTexture(): a texture record set up (its vtable, Initialize).
    DC_FUNCTION(0x130ef0, "__ct__8CTextureFv", int, CTexture_construct, (int self))
    {
        CTexture_Initialize(self);
        return self;
    }

    // void CTexture::Initialize(): a texture record cleared (no name, no pixels).
    DC_FUNCTION(0x130f20, "Initialize__8CTextureFv", void, CTexture_Initialize, (Pointer<CTexture> self))
    {
        self->name = 0;
        self->group = 0;
        self->pixels3 = 0;
        self->pixels2 = 0;
        self->pixels1 = 0;
        self->pixels = 0;
        self->palette = 0;
        self->tex1 = 0;
        self->tex0 = 0;
        self->kind = 0;
        self->height = 0;
        self->width = 0;
        self->preSwizzled = 0;
    }

    // CTextureBlock::CTextureBlock(): a texture block set up.
    DC_FUNCTION(0x130f60, "__ct__13CTextureBlockFv", int, CTextureBlock_construct, (int self))
    {
        CTextureBlock_Initialize(self);
        return self;
    }

    // void CTextureBlock::Initialize(): a texture block cleared.
    DC_FUNCTION(0x130f90, "Initialize__13CTextureBlockFv", void, CTextureBlock_Initialize, (Pointer<CTextureBlock> self))
    {
        self->byte00 = 0;
        self->vramEnd = 0;
        self->vramStart = 0;
        self->overwrittenTo = 0;
        self->pixelEnd = 0;
        self->pixelStart = 0;
        self->loaded = 0;
        self->exEntered = 0;
    }

    // void CTextureManager::Initialize(int): the manager set up for so many textures (the records, the blocks).
    DC_FUNCTION(0x130fc0, "Initialize__15CTextureManagerFi", int, CTextureManager_Initialize, (Pointer<CTextureManager> self, int a1))
    {
        textureData().used = 0;
        CTextureManager_SetBuffer(self, textureData().base + (textureData().used << 4), textureData().size);
        for (int i = 0; turn(i < 72); i++)
            CTextureBlock_Initialize(self.address + i * 60 + 24);
        for (int i2 = 0; turn(i2 < 196); i2++)
            CTexture_Initialize(self.address + i2 * 80 + 4344);
        self->lastRecord = 1;
        self->word04 = 8960;
        for (int i3 = 0; turn(i3 < 72); i3++)
        {
            int n = i3 * 60 + self.address;
            Member(CTextureBlock, vramStart, uint32_t(n + 56)) = 6720;
            Member(CTextureBlock, vramEnd, uint32_t(n + 60)) = 6720;
        }
        self->vramTop = a1;
        self->vramLimit = self->vramTop;
        self->fixVramTop = a1;
        int strcpy2 = strcpy(self.address + 4352, 0x298e98);
        self->textures[0].tex0 = 0x628029a40;
        self->textures[0].group = 65535;
        self->reloadedBlock = -1;
        return strcpy2;
    }

    // void CTextureManager::SetBuffer(unsigned char *, int): the buffer the pixels are kept in.
    DC_FUNCTION(0x131130, "SetBuffer__15CTextureManagerFP1i", void, CTextureManager_SetBuffer, (Pointer<CTextureManager> self, int a1, int a2))
    {
        self->bufBase = a1;
        self->bufSize = a2;
        int bufBase = self->bufBase;
        int n = bufBase & 127;
        if (n)
        {
            int n2 = (128 - n) >> 4;
            self->bufBase = bufBase + (n2 << 4);
            self->bufSize -= n2;
        }
        self->bufUsed = 0;
    }

    // CTexture *CTextureManager::SearchTexture(char *): a texture by name (SearchTextureName, then GetTexture).
    DC_FUNCTION(0x131320, "SearchTexture__15CTextureManagerFPc", int, CTextureManager_SearchTexture, (int self, int a1))
    {
        Pointer<CTexture> texture;
        int i;
        texture = Pointer<CTexture>(self + 4424);
        i = 1;
        while (turn(i < 196))
        {
            if (i == 196)
                goto L1;
            if (!texture->name)
                break;
            i++;
            texture = Pointer<CTexture>(texture.address + 80);
        }
        CTextureManager_SearchTextureName(self, a1, -1);
        return texture.address;
    L1:
        printf(int(0x298ea0), a1);
        do
        {
        } while (turn(true));
    }

    // int CTextureManager::EnterTextureEX(int, char *, unsigned char *, ...): a texture entered at a given record: its
    // name, size, kind, pixels and palette, and its GS place.
    DC_ROUTINE(0x131b60, "EnterTextureEX__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli", calls, none)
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
        DC_MEMBER(ArgSpills, r11, call.ram, call.sp() + 0xac) = r[11].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[5] = r[23];
            if (call.callGuest(8, 0x131320, 0x131bc4)) // CTextureManager::SearchTexture
                return;
        L131bc4:
            r[16] = r[2];
            if (r[20].ud[0] == 0)
                goto L131bdc;
            r[3].ud[0] = sx(DC_MEMBER(StackArgWords, arg11, call.ram, call.sp() + 0xc0));
            if (r[3].ud[0] == 0)
            {
            L131bdc:
                DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0xb8) = 0;
            }
            r[3].ud[0] = 4;
            if (r[17].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 3;
                if (r[17].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[17].ud[0] != r[3].ud[0])
                    {
                        goto L131c30;
                    }
                    r[2].ud[0] = 0x13;
                    goto L131c38;
                }
                r[2].ud[0] = 1;
            }
            else
            {
                r[2] = {};
                goto L131c38;
            L131c30:
                goto L1320a8;
            }
        L131c38:
            r[3] = {};
            r[4] = {};
            r[6] = r[19];
            goto L131c54;
            for (;;)
            {
            L131c4c:
                r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 1));
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L131c54:
                r[1].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    break;
                if (call.checkpoint(32, 0x131c4c))
                    return;
            }
            r[6].ud[0] = 1;
            r[7] = {};
            goto L131c78;
            for (;;)
            {
            L131c70:
                r[6].ud[0] = sx(r[6].uw[0] << 1);
                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            L131c78:
                r[5].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[5].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x131c70))
                    return;
            }
            if (r[19].ud[0] != r[6].ud[0])
            {
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            }
            r[6] = r[18];
            goto L131ca4;
            for (;;)
            {
            L131c9c:
                r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 1));
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L131ca4:
                r[1].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    break;
                if (call.checkpoint(32, 0x131c9c))
                    return;
            }
            r[6].ud[0] = 1;
            r[7] = {};
            goto L131cc8;
            for (;;)
            {
            L131cc0:
                r[6].ud[0] = sx(r[6].uw[0] << 1);
                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            L131cc8:
                r[5].ud[0] = sd(r[7].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                if (r[5].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x131cc0))
                    return;
            }
            if (r[18].ud[0] != r[6].ud[0])
            {
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            }
            r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[19].uw[0]) >> 6));
            if (sd(r[5].ud[0]) <= 0)
            {
                r[5].ud[0] = 1;
            }
            r[6] = {};
            r[7] = {};
            r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[18].uw[0]);
            r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[8].uw[0]);
            r[8].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 8));
            r[12].ud[0] = sx((((r[21].uw[0] << 4) - r[21].uw[0]) << 2) + r[22].uw[0]);
            r[11].ud[0] = sx(r[12].uw[0] + 0x38);
            r[9].ud[0] = sx(DC_MEMBER(CTextureBlock, vramStart, call.ram, r[12].uw[0] + 0x38));
            r[30].ud[0] = sx(r[12].uw[0] + 0x3c);
            r[10].ud[0] = sx(DC_MEMBER(CTextureBlock, vramEnd, call.ram, r[12].uw[0] + 0x3c));
            r[13].ud[0] = 1;
            DC_MEMBER(CTextureBlock, exEntered, call.ram, r[12].uw[0] + 0x44) = r[13].uw[0];
            r[12].ud[0] = 0x13;
            if (r[2].ud[0] != r[12].ud[0])
            {
                if (r[2].ud[0] != 0)
                {
                    if (r[2].ud[0] != r[13].ud[0])
                    {
                        goto L131eb8;
                    }
                }
            }
            r[6] = r[10];
            if (r[20].ud[0] == 0)
            {
                r[9].ud[0] = sx(r[9].uw[0] + r[8].uw[0]);
                r[10] = r[9];
                r[7].ud[0] = 0x13;
                if (r[2].ud[0] == r[7].ud[0])
                {
                    r[7] = r[9];
                    r[9].ud[0] = sx(r[9].uw[0] + 0x4);
                    r[10] = r[9];
                    goto L131eb8;
                }
                r[7] = {};
            }
            else
            {
                DC_FIELD(CTexture, pixels, call.ram, r[16].uw[0]) = r[20].uw[0];
                r[10].ud[0] = sx(r[10].uw[0] + r[8].uw[0]);
                r[12].ud[0] = sx(DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0xb8));
                if (r[12].ud[0] != 0)
                {
                    DC_FIELD(CTexture, pixels1, call.ram, r[16].uw[0]) = DC_MEMBER(StackArgWords, arg11, call.ram, call.sp() + 0xc0);
                    r[12].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 2));
                    DC_FIELD(CTexture, pixels2, call.ram, r[16].uw[0]) = DC_MEMBER(StackArgWords, arg12, call.ram, call.sp() + 0xc8);
                    r[8].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[12].uw[0]) >> 2));
                    r[10].ud[0] = sx((r[10].uw[0] + r[12].uw[0]) + r[8].uw[0]);
                }
                r[8].ud[0] = 0x13;
                if (r[2].ud[0] == r[8].ud[0])
                {
                    r[7] = r[10];
                    DC_FIELD(CTexture, palette, call.ram, r[16].uw[0]) = DC_MEMBER(ArgSpills, r11, call.ram, call.sp() + 0xac);
                    r[10].ud[0] = sx(r[10].uw[0] + 0x4);
                    r[8].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0] << 32) >> 32) << 14;
                    r[12].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0] << 32) >> 32) | r[8].ud[0];
                    r[8].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 32) >> 32) << 26;
                    r[12].ud[0] = r[8].ud[0] | ((static_cast<uint64_t>(sd(r[2].ud[0] << 32) >> 32) << 20) | r[12].ud[0]);
                    r[8].ud[0] = 4;
                    r[12].ud[0] = ((static_cast<uint64_t>(sd(r[4].ud[0] << 32) >> 32) << 30) | r[12].ud[0]) | (r[8].ud[0] << 32);
                    r[12].ud[0] = (static_cast<uint64_t>(sd(r[7].ud[0] << 32) >> 32) << 37) | r[12].ud[0];
                    r[8].ud[0] = 0x20000000;
                    r[8].ud[0] = r[12].ud[0] | (r[8].ud[0] << 32);
                    DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) = r[8].ud[0];
                    goto L131eb8;
                }
                DC_FIELD(CTexture, palette, call.ram, r[16].uw[0]) = 0;
                r[12].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0] << 32) >> 32) | (static_cast<uint64_t>(sd(r[5].ud[0] << 32) >> 32) << 14);
                r[8].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 32) >> 32) << 26;
                r[12].ud[0] = r[8].ud[0] | ((static_cast<uint64_t>(sd(r[2].ud[0] << 32) >> 32) << 20) | r[12].ud[0]);
                r[12].ud[0] = (static_cast<uint64_t>(sd(r[4].ud[0] << 32) >> 32) << 30) | r[12].ud[0];
                r[8].ud[0] = 4;
                r[8].ud[0] = r[12].ud[0] | (r[8].ud[0] << 32);
                DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) = r[8].ud[0];
            }
        L131eb8:
            if (r[20].ud[0] == 0)
            {
                r[8].ud[0] = 0x13;
                if (r[2].ud[0] != r[8].ud[0])
                {
                    r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0] << 32) >> 32);
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 32) >> 32) << 20;
                    r[5].ud[0] = r[2].ud[0] | (r[6].ud[0] | (static_cast<uint64_t>(sd(r[5].ud[0] << 32) >> 32) << 14));
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 32) >> 32) << 30;
                    r[3].ud[0] = r[2].ud[0] | ((static_cast<uint64_t>(sd(r[3].ud[0] << 32) >> 32) << 26) | r[5].ud[0]);
                    r[2].ud[0] = 4;
                    r[2].ud[0] = r[3].ud[0] | (r[2].ud[0] << 32);
                    DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) = r[2].ud[0];
                    goto L131fa0;
                }
                r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0] << 32) >> 32);
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 32) >> 32) << 20;
                r[5].ud[0] = r[2].ud[0] | (r[6].ud[0] | (static_cast<uint64_t>(sd(r[5].ud[0] << 32) >> 32) << 14));
                r[2].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 32) >> 32) << 30;
                r[3].ud[0] = r[2].ud[0] | ((static_cast<uint64_t>(sd(r[3].ud[0] << 32) >> 32) << 26) | r[5].ud[0]);
                r[2].ud[0] = 4;
                r[3].ud[0] = r[3].ud[0] | (r[2].ud[0] << 32);
                r[3].ud[0] = (static_cast<uint64_t>(sd(r[7].ud[0] << 32) >> 32) << 37) | r[3].ud[0];
                r[2].ud[0] = 0x20000000;
                r[2].ud[0] = r[3].ud[0] | (r[2].ud[0] << 32);
                DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) = r[2].ud[0];
            }
        L131fa0:
            r[3].ud[0] = r[10].ud[0] & 0x1f;
            if (sd(r[10].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x20);
                }
            }
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = sx(0x20u - r[3].uw[0]);
                r[10].ud[0] = sx(r[10].uw[0] + r[2].uw[0]);
            }
            DC_MEMBER(CTextureBlock, vramStart, call.ram, r[11].uw[0]) = r[9].uw[0];
            DC_MEMBER(CTextureBlock, vramEnd, call.ram, r[30].uw[0]) = r[10].uw[0];
            r[3].ud[0] = sx(DC_MEMBER(CTextureBlock, vramEnd, call.ram, r[30].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CTextureManager, vramLimit, call.ram, r[22].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x298ed0;
                if (call.callGuest(8, 0x104698, 0x131ff8)) // printf
                    return;
            L131ff8:
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x298ee8;
                r[5] = r[23];
                r[6].ud[0] = sx(DC_MEMBER(CTextureBlock, vramEnd, call.ram, r[30].uw[0]));
                if (call.callGuest(8, 0x104698, 0x132010)) // printf
                    return;
            L132010:
                if (call.checkpoint(32, 0x132010))
                    return;
                goto L132010;
            }
            r[4].ud[0] = sx(r[16].uw[0] + 0x8);
            r[5] = r[23];
            if (call.callGuest(8, 0x105568, 0x132028)) // strcpy
                return;
        L132028:
            DC_FIELD(CTexture, width, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
            DC_FIELD(CTexture, height, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
            DC_FIELD(CTexture, kind, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[17].uw[0]);
            DC_FIELD(CTexture, group, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[21].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(StackArgWords, arg15, call.ram, call.sp() + 0xe0));
            DC_FIELD(CTexture, preSwizzled, call.ram, r[16].uw[0]) = r[3].uw[0];
            if (sd(r[17].ud[0]) > 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0xb8));
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(0xffffff88) << 32;
                    r[3].ud[0] = 0x368;
                    DC_FIELD(CTexture, tex1, call.ram, r[16].uw[0]) = r[3].ud[0] | r[4].ud[0];
                    r[3].ud[0] = dword(call, call.sp() + 0xd8);
                    if (r[3].ud[0] != 0)
                    {
                        r[5].ud[0] = sx(call.sp() + 0xd8);
                        r[3].ud[0] = byte(call, r[5].uw[0] + 0x2);
                        r[4].ud[0] = (((r[3].ud[0] << 59) >> 62) << 19) | 0x368;
                        r[3].ud[0] = half(call, r[5].uw[0] + 0x4);
                        r[3].ud[0] = r[4].ud[0] | ((r[3].ud[0] & 0xfff) << 32);
                        DC_FIELD(CTexture, tex1, call.ram, r[16].uw[0]) = r[3].ud[0];
                    }
                }
            }
            r[3].ud[0] = 0xc3;
            DC_FIELD(CTextureManager, lastRecord, call.ram, r[22].uw[0]) = r[3].uw[0];
        }
    L1320a8:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x131b60, 0x131bc4, 0x131c4c, 0x131c70, 0x131c9c, 0x131cc0, 0x131ff8, 0x132010, 0x132028);

    // int CTextureManager::EnterIMGFile(unsigned char *, int, int, int): the textures of a picture file (IMG) entered,
    // each by its header.
    DC_FUNCTION(0x132ba0, "EnterIMGFile__15CTextureManagerFPUciii", void, CTextureManager_EnterIMGFile, (int self, int a1, int a2, int a3, int a4))
    {
        Frame<0xe0> frame;
        int n, i, i2, n2, imageWidth, imageHeight, imageType, n3, n4, n5;
        int mipMapCount, i3, i4, n6;
        Pointer<Tim2Header> tim2Header;
        if (!a1)
            return;
        n = 0;
        if (!memcmp(a1, 0x298ef0, 3))
            n = 1;
        i = a1 + 16;
        i2 = 0;
        for (;;)
        {
            if (uint32_t(i2) >= *Pointer<uint32_t>(a1 + 4))
                return;
            loopTurned();
            tim2Header = Pointer<Tim2Header>(a1 + *Pointer<uint32_t>(i + 32));
            n2 = tim2Header.address + 16;
            imageWidth = tim2Header->imageWidth;
            imageHeight = tim2Header->imageHeight;
            imageType = tim2Header->imageType;
            if (imageType != 5)
            {
                n3 = 4;
                if (imageType != 4)
                {
                    if (imageType != 3)
                    {
                        n3 = 2;
                        if (imageType != 2)
                        {
                            if (imageType != 1)
                            {
                                i += 48;
                                goto L1;
                            }
                        }
                        else
                            n3 = 3;
                    }
                }
                else
                    n3 = 0;
            }
            else
                n3 = 1;
            n4 = 0;
            n5 = n2 + Member(Tim2Header, headerSize, uint32_t(n2 + 12));
            if (n3 < 2)
                n4 = n5 + Member(Tim2Header, imageSize, uint32_t(n2 + 8));
            *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x250b70);
            mipMapCount = Member(Tim2Header, mipMapCount, uint32_t(n2 + 17));
            if (mipMapCount >= 2)
            {
                i3 = n5 + *Pointer<uint32_t>(n2 + 64);
                for (i4 = 1; turn(i4 < mipMapCount); i4++)
                {
                    n6 = i4 << 2;
                    Pointer<EnterIMGFileFrame>(n6 + (frame + 0))->mipImages[0] = i3;
                    i3 += int(*Pointer<uint32_t>(n6 + n2 + 64));
                }
            }
            if (!a4)
            {
                if (a2 >= 0)
                {
                    Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(Member(Tim2Header, clutColors, uint32_t(n2 + 14)));
                    Member(StackArgs, arg10, frame + 0x8) = uint64_t(a3);
                    Member(StackArgs, arg11, frame + 0x10) = uint64_t(int(Member(EnterIMGFileFrame, mipImages[1], frame + 0xd4)));
                    Member(StackArgs, arg12, frame + 0x18) = uint64_t(int(Member(EnterIMGFileFrame, mipImages[2], frame + 0xd8)));
                    Member(StackArgs, arg13, frame + 0x20) = uint64_t(int(Member(EnterIMGFileFrame, mipImages[3], frame + 0xdc)));
                    Member(StackArgs, arg14, frame + 0x28) = *Pointer<uint64_t>(n2 + 32);
                    Member(StackArgs, arg15, frame + 0x30) = uint64_t(n);
                    CTextureManager_EnterTexture(self, a2, i, n5, imageWidth, imageHeight, n3, n4, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10), *Pointer<uint32_t>(frame + 0x18), *Pointer<uint32_t>(frame + 0x20), uint64_t(*Pointer<uint32_t>(frame + 0x28)), *Pointer<uint32_t>(frame + 0x30));
                }
                else
                {
                    Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(a3);
                    Member(StackArgs, arg10, frame + 0x8) = uint64_t(int(Member(EnterIMGFileFrame, mipImages[1], frame + 0xd4)));
                    Member(StackArgs, arg11, frame + 0x10) = uint64_t(int(Member(EnterIMGFileFrame, mipImages[2], frame + 0xd8)));
                    Member(StackArgs, arg12, frame + 0x18) = uint64_t(int(Member(EnterIMGFileFrame, mipImages[3], frame + 0xdc)));
                    Member(StackArgs, arg13, frame + 0x20) = *Pointer<uint64_t>(n2 + 32);
                    Member(StackArgs, arg14, frame + 0x28) = uint64_t(n);
                    CTextureManager_EnterFixTexture(self, i, n5, imageWidth, imageHeight, n3, n4, Member(Tim2Header, clutColors, uint32_t(n2 + 14)), *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10), *Pointer<uint32_t>(frame + 0x18), uint64_t(*Pointer<uint32_t>(frame + 0x20)), *Pointer<uint32_t>(frame + 0x28));
                }
            }
            else if (a2 >= 0)
            {
                Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(Member(Tim2Header, clutColors, uint32_t(n2 + 14)));
                Member(StackArgs, arg10, frame + 0x8) = uint64_t(a3);
                Member(StackArgs, arg11, frame + 0x10) = uint64_t(int(Member(EnterIMGFileFrame, mipImages[1], frame + 0xd4)));
                Member(StackArgs, arg12, frame + 0x18) = uint64_t(int(Member(EnterIMGFileFrame, mipImages[2], frame + 0xd8)));
                Member(StackArgs, arg13, frame + 0x20) = uint64_t(int(Member(EnterIMGFileFrame, mipImages[3], frame + 0xdc)));
                Member(StackArgs, arg14, frame + 0x28) = *Pointer<uint64_t>(n2 + 32);
                Member(StackArgs, arg15, frame + 0x30) = uint64_t(n);
                CTextureManager_EnterTextureEX(self, a2, i, n5, imageWidth, imageHeight, n3, n4, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10), *Pointer<uint32_t>(frame + 0x18), *Pointer<uint32_t>(frame + 0x20), uint64_t(*Pointer<uint32_t>(frame + 0x28)), *Pointer<uint32_t>(frame + 0x30));
            }
            i += 48;
        L1:
            i2++;
        }
    }

    // void CTextureManager::BeginEnterTextureBlock(int): a block's textures begin (the record count kept).
    DC_FUNCTION(0x133580, "BeginEnterTextureBlock__15CTextureManagerFi", void, CTextureManager_BeginEnterTextureBlock, (Pointer<CTextureManager> self, int a1))
    {
        if (a1 < 0)
            return;
        if (a1 >= 72)
            return;
        int n = a1 * 60;
        int n2 = n + self.address;
        int n3 = n2 + 56;
        if (!Member(CTextureBlock, vramStart, uint32_t(n2 + 56)))
            Member(CTextureBlock, vramStart, uint32_t(n3)) = 6720;
        int n4 = n + self.address;
        int n5 = n4 + 60;
        if (!Member(CTextureBlock, vramEnd, uint32_t(n4 + 60)))
            Member(CTextureBlock, vramEnd, uint32_t(n5)) = 6720;
        int n6 = n + self.address;
        Member(CTextureBlock, pixelStart, uint32_t(n6 + 76)) = self->bufBase + (self->bufUsed << 4);
        Member(CTextureBlock, pixelEnd, uint32_t(n6 + 80)) = self->bufBase + (self->bufUsed << 4);
        Member(CTextureBlock, loaded, uint32_t(n6 + 64)) = 0;
    }

    // void CTextureManager::EndEnterTextureBlock(int): a block's textures end (its count and size).
    DC_FUNCTION(0x133620, "EndEnterTextureBlock__15CTextureManagerFi", void, CTextureManager_EndEnterTextureBlock, (Pointer<CTextureManager> self, int a1))
    {
        if (a1 < 0)
            return;
        if (a1 >= 72)
            return;
        int n = a1 * 60;
        int n2 = n + self.address;
        int n3 = n2 + 80;
        Member(CTextureBlock, pixelEnd, uint32_t(n2 + 80)) = self->bufBase + (self->bufUsed << 4);
        int n4 = n2 + 76;
        if (Member(CTextureBlock, pixelEnd, uint32_t(n2 + 80)) == Member(CTextureBlock, pixelStart, uint32_t(n2 + 76)))
        {
            Member(CTextureBlock, pixelStart, uint32_t(n4)) = 0;
            Member(CTextureBlock, pixelEnd, uint32_t(n3)) = 0;
        }
        int bufUsed = self->bufUsed;
        if (int(self->bufSize) < bufUsed)
        {
            printf(int(0x298eb0), bufUsed, n4, n, n3);
            do
            {
            } while (turn(true));
        }
        int fixVramTop = self->fixVramTop;
        if (fixVramTop >= int(Member(CTextureBlock, vramEnd, uint32_t(n + self.address + 60))))
            return;
        printf(int(0x298f00), fixVramTop, n4, n, n3);
        do
        {
        } while (turn(true));
    }

    // void CTextureManager::DeleteTextureBlock(int): a block's textures cleared.
    DC_FUNCTION(0x133700, "DeleteTextureBlock__15CTextureManagerFi", int, CTextureManager_DeleteTextureBlock, (int self, int a1))
    {
        int n = a1;
        if (n >= 72)
            return 0;
        if (n >= 0 && n < 72)
            CTextureBlock_Initialize(self + n * 60 + 24);
        if (n < 0)
            n = -1;
        int i = 0;
        for (;;)
        {
            if (i >= 196)
                return 1;
            loopTurned();
            if (n < 0 || int16_t(Pointer<CTexture>(i * 80 + self + 4344)->group) == n)
                CTexture_Initialize(self + i * 80 + 4344);
            i++;
        }
    }

    // void CTextureManager::CleanUpBuffer(): the buffer packed, the blocks after a deleted one moved down.
    DC_FUNCTION(0x1337f0, "CleanUpBuffer__15CTextureManagerFv", int, CTextureManager_CleanUpBuffer, (Pointer<CTextureManager> self))
    {
        Frame<0x240> frame;
        for (int i = 0; turn(i < 72); i++)
        {
            Pointer<CleanUpBufferFrame> cleanUpBufferFrame((i << 2) + (frame + 0));
            cleanUpBufferFrame->starts[0] = Member(CTextureBlock, pixelStart, uint32_t(i * 60 + self.address + 76));
            cleanUpBufferFrame->blocks[0] = i;
        }
        Pointer<CleanUpBufferFrame> cleanUpBufferFrame2;
        Pointer<CleanUpBufferFrame> cleanUpBufferFrame3;
        int n;
        int n2;
        int starts;
        int starts2;
        int blocks;
        for (int i2 = 0; turn(i2 < 71); i2++)
        {
            for (int i3 = i2 + 1; turn(i3 < 72); i3++)
            {
                cleanUpBufferFrame2 = Pointer<CleanUpBufferFrame>((i2 << 2) + (frame + 0));
                cleanUpBufferFrame3 = Pointer<CleanUpBufferFrame>((i3 << 2) + (frame + 0));
                n = cleanUpBufferFrame2.address + 288;
                n2 = cleanUpBufferFrame3.address + 288;
                starts = cleanUpBufferFrame2->starts[0];
                starts2 = cleanUpBufferFrame3->starts[0];
                if (uint32_t(starts2) < uint32_t(starts))
                {
                    blocks = Element(CleanUpBufferFrame, blocks, uint32_t(n));
                    cleanUpBufferFrame2->starts[0] = starts2;
                    Element(CleanUpBufferFrame, blocks, uint32_t(n)) = Element(CleanUpBufferFrame, blocks, uint32_t(n2));
                    cleanUpBufferFrame3->starts[0] = starts;
                    Element(CleanUpBufferFrame, blocks, uint32_t(n2)) = blocks;
                }
            }
        }
        self->bufUsed = 0;
        int i4 = 0;
        int n6;
        Pointer<CTexture> texture;
        int i8;
        int n7;
        int n8;
        int palette;
        for (;;)
        {
            if (i4 >= 72)
                return 1;
            loopTurned();
            Pointer<CleanUpBufferFrame> cleanUpBufferFrame4((i4 << 2) + (frame + 0));
            int blocks2 = cleanUpBufferFrame4->blocks[0];
            if (blocks2 > 0)
            {
                int starts3 = cleanUpBufferFrame4->starts[0];
                if (starts3)
                {
                    int n3 = blocks2 * 60 + self.address;
                    int n4 = int(Member(CTextureBlock, pixelEnd, uint32_t(n3 + 80)) - Member(CTextureBlock, pixelStart, uint32_t(n3 + 76))) >> 4;
                    int i5 = self->bufBase + (self->bufUsed << 4);
                    int n5 = ((starts3 - i5) >> 4) << 4;
                    Member(CTextureBlock, pixelStart, uint32_t(n3 + 76)) = i5;
                    Member(CTextureBlock, pixelEnd, uint32_t(n3 + 80)) = i5 + (n4 << 4);
                    for (int i6 = 0; turn(i6 < n4); i6++)
                    {
                        *Pointer<Quad>(i5) = *Pointer<Quad>(starts3);
                        starts3 += 16;
                        i5 += 16;
                    }
                    for (int i7 = 0; turn(i7 < 196 && n5); i7++)
                    {
                        n6 = self.address + i7 * 80;
                        texture = Pointer<CTexture>(n6 + 4344);
                        if (int16_t(Pointer<CTexture>(n6 + 4344)->group) == blocks2)
                        {
                            for (i8 = 0; turn(i8 < 4); i8++)
                            {
                                n7 = (i8 << 2) + texture.address;
                                n8 = n7 + 56;
                                if (*Pointer<uint32_t>(n7 + 56))
                                    *Pointer<uint32_t>(n8) -= n5;
                            }
                            palette = texture->palette;
                            if (palette)
                                texture->palette = palette - n5;
                        }
                    }
                    self->bufUsed += n4;
                    int i9 = n4 & 7;
                    if (n4 < 0 && i9)
                        i9 -= 8;
                    if (i9)
                        self->bufUsed += 8 - i9;
                }
            }
            i4++;
        }
    }

    // int CTextureManager::EnterTextureFile(LOADTEXTURE_INFO *): a texture file's textures entered.
    DC_FUNCTION(0x134260, "EnterTextureFile__15CTextureManagerFP16LOADTEXTURE_INFO", void, CTextureManager_EnterTextureFile, (Pointer<CTextureManager> self, int a1))
    {
        self->defaultLoadList = a1;
    }

    // int CTextureManager::LoadTextureBlockEX(int, LOADTEXTURE_INFO2 *): a block loaded from a list of files.
    DC_FUNCTION(0x1340c0, "LoadTextureBlockEX__15CTextureManagerFiP17LOADTEXTURE_INFO2", int, CTextureManager_LoadTextureBlockEX, (int self, int a1, int a2))
    {
        Frame<0xe0> frame;
        int i = 0;
        for (;;)
        {
            if (i >= 72)
                return 0;
            loopTurned();
            if (a1 < 0 || a1 == i)
            {
                Pointer<TextureFileEntry> textureFileEntry(a2);
                int n = 0;
                do
                {
                    int name = textureFileEntry->name;
                    if (!name || !*Pointer<uint8_t>(name))
                        break;
                    if (textureFileEntry->slot == i)
                    {
                        if (!n)
                            CTextureManager_BeginEnterTextureBlock(self, i);
                        n = 1;
                        Member(LoadTextureBlockEXFrame, dummyWidth, frame + 0xd4) = 32;
                        Member(LoadTextureBlockEXFrame, dummyHeight, frame + 0xd8) = 32;
                        Member(LoadTextureBlockEXFrame, dummyKind, frame + 0xdc) = 4;
                        if (GetDummyInfo(textureFileEntry->name, frame + 0xb0, frame + 0xd4, frame + 0xd8, frame + 0xdc))
                        {
                            Pointer<StackArgs>(frame + 0)->arg9 = 0;
                            Member(StackArgs, arg10, frame + 0x8) = 0;
                            Member(StackArgs, arg11, frame + 0x10) = 0;
                            Member(StackArgs, arg12, frame + 0x18) = 0;
                            Member(StackArgs, arg13, frame + 0x20) = 0;
                            Member(StackArgs, arg14, frame + 0x28) = 0;
                            Member(StackArgs, arg15, frame + 0x30) = 0;
                            CTextureManager_EnterTextureEX(0x1c75870, textureFileEntry->slot, frame + 0xb0, 0, Member(LoadTextureBlockEXFrame, dummyWidth, frame + 0xd4), Member(LoadTextureBlockEXFrame, dummyHeight, frame + 0xd8), Member(LoadTextureBlockEXFrame, dummyKind, frame + 0xdc), 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10), *Pointer<uint32_t>(frame + 0x18), *Pointer<uint32_t>(frame + 0x20), uint64_t(*Pointer<uint32_t>(frame + 0x28)), *Pointer<uint32_t>(frame + 0x30));
                        }
                        else
                            CTextureManager_EnterIMGFile(self, textureFileEntry->name, textureFileEntry->slot, textureFileEntry->value, 1);
                    }
                    textureFileEntry = Pointer<TextureFileEntry>(textureFileEntry.address + 12);
                } while (turn(true));
                if (n)
                    CTextureManager_EndEnterTextureBlock(self, i);
            }
            i++;
        }
    }

    // int CTextureManager::LoadTextureBlock(int, LOADTEXTURE_INFO *, unsigned int *): a block loaded from a list of
    // files.
    DC_FUNCTION(0x133d60, "LoadTextureBlock__15CTextureManagerFiP16LOADTEXTURE_INFOPUi", void, CTextureManager_LoadTextureBlock3, (int self, int a1, int a2, int a3))
    {
        Frame<0xf0> frame;
        int i = 0;
        for (;;)
        {
            if (i >= 72)
                return;
            loopTurned();
            if (a1 < 0 || a1 == i)
            {
                Pointer<TextureFileEntry> textureFileEntry(a2);
                int n = 0;
                do
                {
                    int name = textureFileEntry->name;
                    if (!name || !*Pointer<uint8_t>(name))
                        break;
                    if (textureFileEntry->slot == i)
                    {
                        if (!n)
                            CTextureManager_BeginEnterTextureBlock(self, i);
                        n = 1;
                        Member(LoadTextureBlockFrame, dummyWidth, frame + 0xe4) = 32;
                        Member(LoadTextureBlockFrame, dummyHeight, frame + 0xe8) = 32;
                        Member(LoadTextureBlockFrame, dummyKind, frame + 0xec) = 4;
                        if (GetDummyInfo(textureFileEntry->name, frame + 0xc0, frame + 0xe4, frame + 0xe8, frame + 0xec))
                        {
                            Pointer<StackArgs>(frame + 0)->arg9 = 0;
                            Member(StackArgs, arg10, frame + 0x8) = 0;
                            Member(StackArgs, arg11, frame + 0x10) = 0;
                            Member(StackArgs, arg12, frame + 0x18) = 0;
                            Member(StackArgs, arg13, frame + 0x20) = 0;
                            Member(StackArgs, arg14, frame + 0x28) = 0;
                            Member(StackArgs, arg15, frame + 0x30) = 0;
                            CTextureManager_EnterTexture(0x1c75870, textureFileEntry->slot, frame + 0xc0, 0, Member(LoadTextureBlockFrame, dummyWidth, frame + 0xe4), Member(LoadTextureBlockFrame, dummyHeight, frame + 0xe8), Member(LoadTextureBlockFrame, dummyKind, frame + 0xec), 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10), *Pointer<uint32_t>(frame + 0x18), *Pointer<uint32_t>(frame + 0x20), uint64_t(*Pointer<uint32_t>(frame + 0x28)), *Pointer<uint32_t>(frame + 0x30));
                        }
                        else if (LoadFile2(textureFileEntry->name, a3, 0, 0))
                            CTextureManager_EnterIMGFile(self, a3, textureFileEntry->slot, textureFileEntry->value, 0);
                    }
                    textureFileEntry = Pointer<TextureFileEntry>(textureFileEntry.address + 12);
                } while (turn(true));
                if (n)
                    CTextureManager_EndEnterTextureBlock(self, i);
            }
            i++;
        }
    }

    // int CTextureManager::LoadTextureBlock(int, LOADTEXTURE_INFO2 *): a block loaded from a list of files.
    DC_FUNCTION(0x133f20, "LoadTextureBlock__15CTextureManagerFiP17LOADTEXTURE_INFO2", int, CTextureManager_LoadTextureBlock2, (int self, int a1, int a2))
    {
        Frame<0xe0> frame;
        int i = 0;
        for (;;)
        {
            if (i >= 72)
                return 0;
            loopTurned();
            if (a1 < 0 || a1 == i)
            {
                Pointer<TextureFileEntry> textureFileEntry(a2);
                int n = 0;
                do
                {
                    int name = textureFileEntry->name;
                    if (!name || !*Pointer<uint8_t>(name))
                        break;
                    if (textureFileEntry->slot == i)
                    {
                        if (!n)
                            CTextureManager_BeginEnterTextureBlock(self, i);
                        n = 1;
                        Member(LoadTextureBlock2Frame, dummyWidth, frame + 0xd4) = 32;
                        Member(LoadTextureBlock2Frame, dummyHeight, frame + 0xd8) = 32;
                        Member(LoadTextureBlock2Frame, dummyKind, frame + 0xdc) = 4;
                        if (GetDummyInfo(textureFileEntry->name, frame + 0xb0, frame + 0xd4, frame + 0xd8, frame + 0xdc))
                        {
                            Pointer<StackArgs>(frame + 0)->arg9 = 0;
                            Member(StackArgs, arg10, frame + 0x8) = 0;
                            Member(StackArgs, arg11, frame + 0x10) = 0;
                            Member(StackArgs, arg12, frame + 0x18) = 0;
                            Member(StackArgs, arg13, frame + 0x20) = 0;
                            Member(StackArgs, arg14, frame + 0x28) = 0;
                            Member(StackArgs, arg15, frame + 0x30) = 0;
                            CTextureManager_EnterTexture(0x1c75870, textureFileEntry->slot, frame + 0xb0, 0, Member(LoadTextureBlock2Frame, dummyWidth, frame + 0xd4), Member(LoadTextureBlock2Frame, dummyHeight, frame + 0xd8), Member(LoadTextureBlock2Frame, dummyKind, frame + 0xdc), 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10), *Pointer<uint32_t>(frame + 0x18), *Pointer<uint32_t>(frame + 0x20), uint64_t(*Pointer<uint32_t>(frame + 0x28)), *Pointer<uint32_t>(frame + 0x30));
                        }
                        else
                            CTextureManager_EnterIMGFile(self, textureFileEntry->name, textureFileEntry->slot, textureFileEntry->value, 0);
                    }
                    textureFileEntry = Pointer<TextureFileEntry>(textureFileEntry.address + 12);
                } while (turn(true));
                if (n)
                    CTextureManager_EndEnterTextureBlock(self, i);
            }
            i++;
        }
    }

    // int CTextureManager::LoadTextureBlock(int, unsigned int *): a block loaded (the default list).
    DC_FUNCTION(0x133d30, "LoadTextureBlock__15CTextureManagerFiPUi", void, CTextureManager_LoadTextureBlock, (Pointer<CTextureManager> self, int a1, int a2))
    {
        CTextureManager_LoadTextureBlock3(self, a1, self->defaultLoadList, a2);
    }

    // void CTextureTexAnime::Copy(CTexture *): an animated texture's record copied from a texture.
    DC_FUNCTION(0x167060, "Copy__16CTextureTexAnimeFP8CTexture", void, CTextureTexAnime_Copy, (Pointer<CTextureTexAnime> self, Pointer<CTexture> a1))
    {
        if (!a1)
            return;
        self->textureId = a1->group;
        self->width = a1->width;
        self->height = a1->height;
        self->kind = a1->kind;
        self->tex0 = a1->tex0;
        self->mipTbp1 = a1->tex1;
    }

    // void CTextureManager::CleanUpTextureList(): the texture records packed (the cleared ones taken out).
    DC_FUNCTION(0x133a60, "CleanUpTextureList__15CTextureManagerFv", int, CTextureManager_CleanUpTextureList, (int self))
    {
        int i, n, i2, i3, n2, n3, i4, i5;
        uint64_t n4, n5;
        i = 1;
        for (;;)
        {
            if (i >= 195)
                return 1;
            loopTurned();
            n = self + i * 80;
            i2 = n + 4344;
            if (!Member(CTexture, name, uint32_t(n + 4352)))
            {
                i3 = i + 1;
                for (;;)
                {
                    if (i3 >= 196)
                        goto L1;
                    loopTurned();
                    n2 = self + i3 * 80;
                    n3 = n2 + 4344;
                    if (Member(CTexture, name, uint32_t(n2 + 4352)))
                        break;
                    i3++;
                }
                i4 = 5;
                i5 = n3;
                do
                {
                    n4 = *Pointer<uint64_t>(i5);
                    n5 = *Pointer<uint64_t>(i5 + 8);
                    i5 += 16;
                    i4--;
                    *Pointer<uint64_t>(i2) = n4;
                    *Pointer<uint64_t>(i2 + 8) = n5;
                    i2 += 16;
                } while (turn(i4 > 0));
                CTexture_Initialize(n3);
            }
        L1:
            i++;
        }
    }

    // GetStr(char *, char *): a leaf (no calls).
    DC_FUNCTION(0x133b50, "GetStr__FPcPc", int, GetStr, (int a0, int a1))
    {
        int i = 0;
        if (!*Pointer<uint8_t>(a0))
            return 0;
        for (;;)
        {
            int n = int8_t(*Pointer<uint8_t>(a0));
            if (n == 35)
                break;
            loopTurned();
            *Pointer<uint8_t>(a1 + i) = n;
            i++;
            if (!*Pointer<uint8_t>(a0))
                break;
            a0++;
        }
        *Pointer<uint8_t>(a1 + i) = 0;
        return i + 1;
    }

    // GetDummyInfo(char *, char *, int *, int *, int *): it calls GetStr, atoi, strcpy.
    DC_FUNCTION(0x133bb0, "GetDummyInfo__FPcPcPiPiPi", int, GetDummyInfo, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xd0> frame;
        if (int8_t(*Pointer<uint8_t>(a0)) != 35)
            return 0;
        int n = a0 + 1;
        int atoi2 = 32;
        int atoi3 = 32;
        int atoi4 = 4;
        int n2 = frame + 0x90;
        Quad quad = *Pointer<Quad>(0x250b90);
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x250b80);
        *Pointer<Quad>(n2 + 16) = quad;
        int str = GetStr(n, n2);
        if (str < 2)
            *Pointer<uint8_t>(frame + 0x90) = 0;
        int n3 = n + str;
        int n4 = frame + 0xb8;
        int str2 = GetStr(n3, n4);
        int n5 = n3 + str2;
        if (str2 >= 2)
            atoi2 = atoi(n4);
        int n6 = frame + 0xc0;
        int str3 = GetStr(n5, n6);
        int n7 = n5 + str3;
        if (str3 >= 2)
            atoi3 = atoi(n6);
        int n8 = frame + 0xc8;
        if (GetStr(n7, n8) >= 2)
            atoi4 = atoi(n8);
        strcpy(a1, frame + 0x90);
        *Pointer<uint32_t>(a2) = atoi2;
        *Pointer<uint32_t>(a3) = atoi3;
        *Pointer<uint32_t>(a4) = atoi4;
        return 1;
    }

    // PageConv8to32(int, int, unsigned char *, unsigned char *): it calls memset, memcpy, BlockConv8to32.
    DC_FUNCTION(0x134270, "PageConv8to32__FiiPUcPUc", void, PageConv8to32, (int a0, int a1, int a2, int a3))
    {
        Frame<0x3b0> frame;
        int i = 0;
        int n;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            for (int i3 = 0; turn(i3 < 8); i3++)
            {
                n = (*Pointer<uint32_t>((i << 2) + 0x250c20) << 2) + (frame + 0);
                *Pointer<uint32_t>(n + 176) = i3;
                *Pointer<uint32_t>(n + 304) = i2;
                i++;
            }
        }
        int n2 = a0 >> 4;
        *Pointer<uint32_t>(frame + 0xa0) = a1 >> 4;
        memset(frame + 0x1b0, 0, 256);
        memset(frame + 0x2b0, 0, 256);
        int i4 = 0;
        int i6;
        int i7;
        int n3;
        int i8;
        int i9;
        int n4;
        int i10;
        int i11;
        for (;;)
        {
            if (i4 >= int(*Pointer<uint32_t>(frame + 0xa0)))
                return;
            loopTurned();
            for (int i5 = 0; turn(i5 < n2); i5++)
            {
                i6 = frame + 0x1b0;
                i7 = a2 + (i4 << 11) + (i5 << 4);
                n3 = *Pointer<uint32_t>(((i5 + i4 * n2) << 2) + 0x250ba0);
                for (i8 = 0; turn(i8 < 16); i8++)
                {
                    memcpy(i6, i7, 16);
                    i6 += 16;
                    i7 += 128;
                }
                BlockConv8to32(frame + 0x1b0, frame + 0x2b0);
                i9 = frame + 0x2b0;
                n4 = (n3 << 2) + (frame + 0);
                i10 = a3 + (*Pointer<uint32_t>(n4 + 304) << 11) + (*Pointer<uint32_t>(n4 + 176) << 5);
                for (i11 = 0; turn(i11 < 8); i11++)
                {
                    memcpy(i10, i9, 32);
                    i9 += 32;
                    i10 += 256;
                }
            }
            i4++;
        }
    }

    // BlockConv8to32(unsigned char *, unsigned char *): a leaf (no calls).
    DC_FUNCTION(0x134490, "BlockConv8to32__FPUcPUc", void, BlockConv8to32, (int a0, int a1))
    {
        int i = 0;
        int i2 = 0;
        int i5;
        int n;
        for (;;)
        {
            if (uint32_t(i2) >= 4)
                return;
            loopTurned();
            int i3 = (i2 & 1) << 6;
            for (int i4 = 0; turn(uint32_t(i4) < 16); i4++)
            {
                for (i5 = 0; turn(uint32_t(i5) < 4); i5++)
                {
                    n = (i3 << 2) + 0x250ca0;
                    i3++;
                    *Pointer<uint8_t>(a1 + i) = *Pointer<uint8_t>(a0 + *Pointer<uint32_t>(n));
                    i++;
                }
            }
            a0 += 64;
            i2++;
        }
    }

    // Conv8to32(int, int, unsigned char *, unsigned char *): it calls memset, memcpy, PageConv8to32.
    DC_FUNCTION(0x134530, "Conv8to32__FiiPUcPUc", int, Conv8to32, (int a0, int a1, int a2, int a3))
    {
        Frame<0x40d0> frame;
        int n = a0;
        int n2 = a1;
        uint32_t n3 = a2;
        uint32_t n4 = a3;
        memset(frame + 0xd0, 0, 8192);
        memset(frame + 0x20d0, 0, 8192);
        int n5 = ((n - 1) >> 7) + 1;
        uint32_t n6 = ((n2 - 1) >> 6) + 1;
        int n7;
        if (n5 == 1)
            n7 = n << 1;
        else
        {
            n = 128;
            n7 = 256;
        }
        uint32_t n8;
        if (n6 == 1)
            n8 = n2 >> 1;
        else
        {
            n2 = 64;
            n8 = 32;
        }
        int i = 0;
        int i3;
        int i4;
        int i5;
        int i6;
        int i7;
        int i8;
        for (;;)
        {
            if (i >= int(n6))
                return 0;
            loopTurned();
            for (int i2 = 0; turn(i2 < n5); i2++)
            {
                i3 = n3 + i * (n5 * (n << 6)) + n * i2;
                i4 = frame + 0xd0;
                for (i5 = 0; turn(i5 < n2); i5++)
                {
                    memcpy(i4, i3, n);
                    i3 += n * n5;
                    i4 += 128;
                }
                PageConv8to32(128, 64, frame + 0xd0, frame + 0x20d0);
                i6 = n4 + i * (n5 * (n7 * n8)) + n7 * i2;
                i7 = frame + 0x20d0;
                for (i8 = 0; turn(i8 < int(n8)); i8++)
                {
                    memcpy(i6, i7, n7);
                    i6 += n7 * n5;
                    i7 += 256;
                }
            }
            i++;
        }
    }

    // CTextureManager::print_buff_info(): a leaf (no calls).
    DC_FUNCTION(0x134750, "print_buff_info__15CTextureManagerFv", void, CTextureManager_print_buff_info, (int self))
    {

    }

    // DrawEditEffect(EDIT_EFFECT_INFO *, CCamera *, CEffectGroup *): it calls CFrame::GetWorldPosition, setbilinear,
    // CCandleEffect::SetPosition, CCandleEffect::SetScale, CCandleEffect::Draw, CFireOmni::DrawFire, EffectSmoke.
    DC_FUNCTION(0x166e10, "DrawEditEffect__FP16EDIT_EFFECT_INFOP7CCameraP12CEffectGroup", void, DrawEditEffect, (Pointer<EditEffectInfo> a0, int a1, int a2))
    {
        Frame<0x70> frame;
        if (!a0)
            return;
        if (int(a0->kind) <= 0)
            return;
        int frame2 = a0->frame;
        if (!frame2)
            return;
        CFrame_GetWorldPosition(frame2, frame + 0x60, a0.address + 48);
        Float scaleX = asFloat(a0->scaleX);
        Float f = scaleX;
        int kind = a0->kind;
        if (kind == 4)
        {
            if (!a2)
                return;
            EffectSmoke(a2, frame + 0x60, scaleX, 13);
            return;
        }
        if (kind != 3 && kind != 2 && kind != 1)
        {
            if (kind != 6)
                return;
            setbilinear(1);
            CCandleEffect_SetPosition(0x1d18f30, frame + 0x60);
            CCandleEffect_SetScale(0x1d18f30, asFloat(a0->scaleX), asFloat(a0->scaleY));
            CCandleEffect_Draw(0x1d18f30);
            f *= asFloat(*Pointer<uint32_t>(0x2a1870));
            Member(FVector, y, frame + 0x64) = (asFloat(Member(FVector, y, frame + 0x64)) - 4.0f).bits;
            if (asFloat(a0->word60) > 0.0f)
                return;
        }
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a1870));
        Float f3 = f2 * asFloat(Member(FVector, z, frame + 0x68));
        Float f4 = f2 * asFloat(Member(FVector, y, frame + 0x64));
        editFire().posX = (10.0f * (f2 * asFloat(Pointer<FVector>(frame + 0x60)->x))).bits;
        editFire().posY = (10.0f * f4).bits;
        editFire().posZ = (10.0f * f3).bits;
        editFire().posW = 0x3f800000;
        Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
        int kind2 = a0->kind;
        int n = 0;
        if (kind2 == 1)
            n = 3;
        if (kind2 == 2)
            n = 1;
        if (kind2 == 3)
            n = 2;
        if (kind2 == 6)
            n = 2;
        setbilinear(1);
        CFireOmni_DrawFire(0x1d18ef0, 1, 1, a1, frame + 0x60, f, n, 15.0f);
    }

    // CTextureManager::SearchTextureName(char *, int): a leaf (no calls).
    DC_FUNCTION(0x131180, "SearchTextureName__15CTextureManagerFPci", int, CTextureManager_SearchTextureName, (Pointer<CTextureManager> self, int a1, int a2))
    {
        int lastRecord = self->lastRecord;
        Pointer<CTexture> texture(self.address + lastRecord * 80 + 4344);
        int n;
        int n2;
        for (;;)
        {
            if (lastRecord < 0)
                return -1;
            loopTurned();
            if (texture->name && (a2 < 0 || a2 == int16_t(texture->group)))
            {
                int i = a1;
                int i2 = texture.address + 8;
                for (;;)
                {
                    n = int8_t(*Pointer<uint8_t>(i));
                    if (!n)
                        break;
                    n2 = int8_t(*Pointer<uint8_t>(i2));
                    if (!n2)
                        break;
                    loopTurned();
                    if (int8_t(n) != int8_t(n2))
                        break;
                    i++;
                    i2++;
                }
                if (!int8_t(n) && !*Pointer<uint8_t>(i2))
                    return lastRecord;
            }
            lastRecord--;
            texture = Pointer<CTexture>(texture.address - 80);
        }
    }

    // MGDrawShadowFast(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST, sceVif1PkCall,
    // MGDraw.
    DC_FUNCTION(0x1303b0, "MGDrawShadowFast__FP6CFramePfPf", void, MGDrawShadowFast, (int a0, int a1, int a2))
    {
        if (!a0)
            return;
        sceVu0CopyVector(0x1c757d0, a1);
        sceVu0CopyVector(0x1c757e0, a2);
        mgRenderInfo().drawMode = 1;
        MGDraw(a0);
        mgRenderInfo().drawMode = 0;
    }

    // MGDrawShadowFast2(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST,
    // sceVif1PkCall, MGDraw.
    DC_FUNCTION(0x1304d0, "MGDrawShadowFast2__FP6CFramePfPf", void, MGDrawShadowFast2, (int a0, int a1, int a2))
    {
        if (!a0)
            return;
        sceVu0CopyVector(0x1c757d0, a1);
        sceVu0CopyVector(0x1c757e0, a2);
        mgRenderInfo().drawMode = 1;
        MGDraw(a0);
        mgRenderInfo().drawMode = 0;
    }

    // MGDrawShadow(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST, sceVif1PkCall,
    // sceVu0CopyMatrix, MGDraw.
    DC_FUNCTION(0x1305f0, "MGDrawShadow__FP6CFramePfPf", void, MGDrawShadow, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        if (!a0)
            return;
        sceVu0CopyVector(0x1c757d0, a1);
        sceVu0CopyVector(0x1c757e0, a2);
        mgRenderInfo().drawMode = 2;
        sceVu0CopyMatrix(frame + 0x30, 0x1c75750);
        sceVu0CopyMatrix(frame + 0x70, 0x1c75790);
        MGDraw(a0);
        sceVu0CopyMatrix(0x1c75750, frame + 0x30);
        sceVu0CopyMatrix(0x1c75790, frame + 0x70);
        mgRenderInfo().drawMode = 0;
    }

    // MGDrawShade(CFrame *): it calls MGSetGsZBUF, MGSetGsTEST, MGSetGsALPHA, MGDraw.
    DC_FUNCTION(0x130760, "MGDrawShade__FP6CFrame", void, MGDrawShade, (int a0))
    {
        Frame<0x40> frame;
        if (!a0)
            return;
        Pointer<GsZbufReg> gsZbufReg(frame + 0x28);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        *Pointer<uint64_t>(frame + 0x30) = *Pointer<uint64_t>(0x2a23d8);
        Member(GsZbufFields, mask, frame + 0x2c) = (Member(GsZbufFields, mask, frame + 0x2c) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        Pointer<GsTestFields>(frame + 0x30)->alphaTest &= -2;
        Member(GsTestFields, alphaFail, frame + 0x31) &= -65;
        MGSetGsTEST(frame + 0x30);
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0x38);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -4) | 2;
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -49) | 32;
        Pointer<GsAlphaFields>(frame + 0x38)->blend &= -193;
        MGSetGsALPHA(gsAlphaReg);
        mgRenderInfo().drawMode = 8;
        MGDraw(a0);
        mgRenderInfo().drawMode = 0;
    }

    // SetTextureInfo(CTexture *, char *, TM2_head *): it calls strcpy.
    DC_FUNCTION(0x134760, "SetTextureInfo__FP8CTexturePcP8TM2_head", void, SetTextureInfo, (Pointer<CTexture> a0, int a1, Pointer<Tim2Header> a2))
    {
        Frame<0x90> frame;
        int n = a2.address + 16;
        int imageWidth = a2->imageWidth;
        int imageHeight = a2->imageHeight;
        int n2 = 0;
        int imageType = a2->imageType;
        int n3 = 0;
        if (imageType != 5)
        {
            if (imageType != 4)
            {
                if (imageType != 3)
                {
                    if (imageType != 2)
                    {
                        if (imageType == 1)
                        {
                            n2 = 2;
                            n3 = 2;
                        }
                    }
                    else
                    {
                        n2 = 1;
                        n3 = 3;
                    }
                }
                else
                    n3 = 4;
            }
            else
            {
                n2 = 20;
                n3 = 0;
            }
        }
        else
        {
            n2 = 19;
            n3 = 1;
        }
        int n4 = 0;
        int n5 = n + Member(Tim2Header, headerSize, uint32_t(n + 12));
        if (n3 < 2)
            n4 = n5 + Member(Tim2Header, imageSize, uint32_t(n + 8));
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x250ea0);
        int mipMapCount = Member(Tim2Header, mipMapCount, uint32_t(n + 17));
        if (mipMapCount >= 2)
        {
            int i = n5 + *Pointer<uint32_t>(n + 64);
            for (int i2 = 1; turn(i2 < mipMapCount); i2++)
            {
                int n6 = i2 << 2;
                Pointer<SetTextureInfoFrame>(n6 + (frame + 0))->mipPixels[0] = i;
                i += int(*Pointer<uint32_t>(n6 + n + 64));
            }
        }
        strcpy(a0.address + 8, a1);
        a0->width = imageWidth;
        a0->height = imageHeight;
        a0->kind = n3;
        a0->pixels = n5;
        for (int i3 = 1; turn(i3 < 4); i3++)
        {
            int n7 = i3 << 2;
            *Pointer<uint32_t>(n7 + a0.address + 56) = Pointer<SetTextureInfoFrame>(n7 + (frame + 0))->mipPixels[0];
        }
        a0->palette = n4;
        int i4 = 0;
        int i5 = 0;
        int n8 = imageWidth;
        while (turn(n8 >= 2))
        {
            n8 = n8 >> 1;
            i4++;
        }
        int n9 = 1;
        for (int i6 = 0; turn(i6 < i4); i6++)
            n9 = n9 << 1;
        if (imageWidth != n9)
            i4++;
        int n10 = imageHeight;
        while (turn(n10 >= 2))
        {
            n10 = n10 >> 1;
            i5++;
        }
        int n11 = 1;
        for (int i7 = 0; turn(i7 < i5); i7++)
            n11 = n11 << 1;
        if (imageHeight != n11)
            i5++;
        int n12 = imageWidth >> 6;
        if (n12 <= 0)
            n12 = 1;
        if (int16_t(a0->kind) >= 2)
        {
            a0->tex0 = (uint64_t(i5) << 30) | ((uint64_t(i4) << 26) | ((uint64_t(n12) << 14) | (uint64_t(n2) << 20))) | 0x400000000;
            return;
        }
        a0->tex0 = (uint64_t(i5) << 30) | ((uint64_t(i4) << 26) | ((uint64_t(n12) << 14) | (uint64_t(n2) << 20))) | 0x2000000400000000;
    }

    // MGMoveFrameBuffImage(sceGsTex0 *, int, int, int): it calls MGGetFBuffTex, MGGetFBuffBackTex, MGMoveImage.
    DC_FUNCTION(0x12f970, "MGMoveFrameBuffImage__FP9sceGsTex0iii", void, MGMoveFrameBuffImage, (int a0, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        MGGetFBuffTex(frame + 0x40);
        MGGetFBuffBackTex(frame + 0x48);
        int i = 0;
        for (;;)
        {
            if (i >= 224)
                return;
            loopTurned();
            Pointer<IntRect>(frame + 0x50)->x = 0;
            Member(IntRect, y, frame + 0x54) = i;
            Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x280)).bits;
            Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x1)).bits;
            int n = i << 1;
            MGMoveImage((((*Pointer<uint32_t>(0x2a23c8) != 0 ^ 1) & 255) << 3) + (frame + 0) + 64, frame + 0x50, a0, 0, n, 0);
            Pointer<IntRect>(frame + 0x60)->x = 0;
            Member(IntRect, y, frame + 0x64) = i;
            Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x280)).bits;
            Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x1)).bits;
            MGMoveImage((*Pointer<uint32_t>(0x2a23c8) << 3) + (frame + 0) + 64, frame + 0x60, a0, 0, n + 1, 0);
            i++;
        }
    }
    DC_REPLACED(0x12f970);

    // MGFillBox(const CRect<i> &, unsigned char, unsigned char, unsigned char, unsigned char): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12fa70, "MGFillBox__FRC8CRect<i>UcUcUcUc", int, MGFillBox, (Pointer<IntRect> a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        *Pointer<uint32_t>(frame + 0x7c) = 0x3f800000;
        sceVif1PkCnt(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenDirectCode(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenGifTag(*Pointer<uint32_t>(0x2a23c4), *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 63, 0);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 20, 1);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 0, 326);
        int n = frame + 0x68;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x68)->alphaTest = (Pointer<GsTestFields>(frame + 0x68)->alphaTest & -2) | 1;
        *Pointer<uint16_t>(frame + 0x68) &= -4081;
        Pointer<GsTestFields>(frame + 0x68)->alphaTest = (Pointer<GsTestFields>(frame + 0x68)->alphaTest & -15) | 2;
        int n2 = frame + 0x6a;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 71, *Pointer<uint64_t>(n));
        int n3 = frame + 0x70;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x74) = (Member(GsZbufFields, mask, frame + 0x74) & -2) | 1;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 78, *Pointer<uint64_t>(n3));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 1, (uint64_t(*Pointer<uint32_t>(frame + 0x7c)) << 32) | ((uint64_t(a4 & 255) << 24) | ((uint64_t(a3 & 255) << 16) | (uint64_t(a1 & 255) | (uint64_t(a2 & 255) << 8)))));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, uint64_t(int(a0->x + 27648)) | (uint64_t(int(a0->y + 30976)) << 16));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, uint64_t(int(a0->x + 27648 + a0->w)) | (uint64_t(int(a0->y + 30976 + a0->h)) << 16));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 63, 0);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(*Pointer<uint32_t>(0x2a23c4));
        return sceVif1PkCloseDirectCode(*Pointer<uint32_t>(0x2a23c4));
    }
    DC_REPLACED(0x12fa70);

    // MGClearZBuffer(int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12fd30, "MGClearZBuffer__Fi", void, MGClearZBuffer, (int a0))
    {
        Frame<0x40> frame;
        sceVif1PkCnt(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenDirectCode(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenGifTag(*Pointer<uint32_t>(0x2a23c4), *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 20, 1);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 0, 324);
        int n = frame + 0x28;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x28)->alphaTest &= -2;
        int n2 = frame + 0x2a;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        Member(GsTestFields, alphaFail, frame + 0x29) &= -65;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 71, *Pointer<uint64_t>(n));
        int n3 = frame + 0x30;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x34) &= -2;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 78, *Pointer<uint64_t>(n3));
        int n4 = frame + 0x38;
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -4) | 2;
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -49) | 32;
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -193) | 64;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 66, *Pointer<uint64_t>(n4));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 1, 0x80808080);
        uint64_t n5 = uint64_t(a0) << 32;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, n5 | 0x79006c00);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, n5 | 0x79009400);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, n5 | 0x87006c00);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, n5 | 0x87009400);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 63, 0);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkCloseGifTag(*Pointer<uint32_t>(0x2a23c4));
        sceVif1PkCloseDirectCode(*Pointer<uint32_t>(0x2a23c4));
    }
    DC_REPLACED(0x12fd30);

    // MGClearScreen(unsigned char, unsigned char, unsigned char, unsigned char): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x130000, "MGClearScreen__FUcUcUcUc", int, MGClearScreen, (int a0, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        sceVif1PkCnt(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenDirectCode(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenGifTag(*Pointer<uint32_t>(0x2a23c4), *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 63, 0);
        sceVif1PkCloseGifTag(*Pointer<uint32_t>(0x2a23c4));
        sceVif1PkCloseDirectCode(*Pointer<uint32_t>(0x2a23c4));
        sceVif1PkCnt(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenDirectCode(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenGifTag(*Pointer<uint32_t>(0x2a23c4), *Pointer<Quad>(0x1c752c0));
        int n = frame + 0x58;
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x58)->alphaTest &= -2;
        int n2 = frame + 0x5a;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        Member(GsTestFields, alphaFail, frame + 0x59) &= -65;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 71, *Pointer<uint64_t>(n));
        int n3 = frame + 0x60;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x64) &= -2;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 78, *Pointer<uint64_t>(n3));
        int n4 = frame + 0x68;
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x68)->blend = (Pointer<GsAlphaFields>(frame + 0x68)->blend & -4) | 2;
        Pointer<GsAlphaFields>(frame + 0x68)->blend = (Pointer<GsAlphaFields>(frame + 0x68)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0x68)->blend = (Pointer<GsAlphaFields>(frame + 0x68)->blend & -49) | 32;
        Pointer<GsAlphaFields>(frame + 0x68)->blend &= -193;
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 66, *Pointer<uint64_t>(n4));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 20, 1);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 0, 326);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 1, (uint64_t(a3 & 255) << 24) | ((uint64_t(a2 & 255) << 16) | (uint64_t(a0 & 255) | (uint64_t(a1 & 255) << 8))));
        for (int i = 0; turn(i < 10240); i += 256)
        {
            sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, uint64_t((i + 27648) | 0x79000000));
            sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 4, uint64_t(i + 27904) | 0x87000000);
        }
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 63, 0);
        sceVif1PkCloseGifTag(*Pointer<uint32_t>(0x2a23c4));
        sceVif1PkCloseDirectCode(*Pointer<uint32_t>(0x2a23c4));
        sceVif1PkCnt(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenDirectCode(*Pointer<uint32_t>(0x2a23c4), 0);
        sceVif1PkOpenGifTag(*Pointer<uint32_t>(0x2a23c4), *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkCloseGifTag(*Pointer<uint32_t>(0x2a23c4));
        return sceVif1PkCloseDirectCode(*Pointer<uint32_t>(0x2a23c4));
    }
    DC_REPLACED(0x130000);

    // MGBeginDrawShadow(sceGsTex0): it calls GetVif1Packet, MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x1308a0, "MGBeginDrawShadow__F9sceGsTex0", void, MGBeginDrawShadow, (int a0))
    {
        Frame<0x50> frame;
        *Pointer<uint64_t>(frame + 0x38) = uint64_t(a0);
        *Pointer<uint64_t>(frame + 0x40) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x40)->alphaTest = (Pointer<GsTestFields>(frame + 0x40)->alphaTest & -2) | 1;
        *Pointer<uint16_t>(frame + 0x40) &= -4081;
        Pointer<GsTestFields>(frame + 0x40)->alphaTest = (Pointer<GsTestFields>(frame + 0x40)->alphaTest & -15) | 2;
        int n = frame + 0x42;
        Member(GsTestFields, depthTest, uint32_t(n)) = (Member(GsTestFields, depthTest, uint32_t(n)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n)) = (Member(GsTestFields, depthTest, uint32_t(n)) & -7) | 2;
        *Pointer<uint64_t>(frame + 0x48) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x4c) = (Member(GsZbufFields, mask, frame + 0x4c) & -2) | 1;
        int n2 = frame + 0x3a;
        *Pointer<uint16_t>(n2) = (*Pointer<uint16_t>(n2) & -1009) | 16;
        int vif1Packet = GetVif1Packet();
        MGGetFBuffTex(0x2a2460);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(n2)) << 54) >> 58) << 24) | (uint64_t((*Pointer<uint16_t>(frame + 0x38) & 16383) >> 5) | (((*Pointer<uint64_t>(frame + 0x38) << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 71, *Pointer<uint64_t>(frame + 0x40));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 78, *Pointer<uint64_t>(frame + 0x48));
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 20, 1);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 0, 326);
        sceVif1PkAddGsAD(*Pointer<uint32_t>(0x2a23c4), 1, 0x80000000);
        sceVif1PkAddGsAD(vif1Packet, 4, 0x79006c00);
        sceVif1PkAddGsAD(vif1Packet, 4, 0x86ff93ff);
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
        *Pointer<uint64_t>(0x2a2468) = *Pointer<uint64_t>(frame + 0x38);
    }
    DC_REPLACED(0x1308a0);

    // MGEndDrawShadow(unsigned char): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x130b30, "MGEndDrawShadow__FUc", void, MGEndDrawShadow, (int a0))
    {
        Frame<0x60> frame;
        int vif1Packet = GetVif1Packet();
        *Pointer<uint64_t>(frame + 0x38) = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -4) | 2;
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -13) | 4;
        Pointer<GsAlphaFields>(frame + 0x38)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0x38)->blend = (Pointer<GsAlphaFields>(frame + 0x38)->blend & -193) | 64;
        Member(GsAlphaFields, fix, frame + 0x3c) = 64;
        *Pointer<uint64_t>(frame + 0x40) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0x40)->alphaTest &= -2;
        int n = frame + 0x41;
        Member(GsTestFields, alphaFail, uint32_t(n)) &= -65;
        Member(GsTestFields, alphaFail, uint32_t(n)) = (Member(GsTestFields, alphaFail, uint32_t(n)) & -129) | 128;
        int n2 = frame + 0x42;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n2)) = (Member(GsTestFields, depthTest, uint32_t(n2)) & -7) | 2;
        *Pointer<uint64_t>(frame + 0x48) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x4c) = (Member(GsZbufFields, mask, frame + 0x4c) & -2) | 1;
        *Pointer<uint64_t>(frame + 0x50) = *Pointer<uint64_t>(0x2a23f0);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(0x2a2462)) << 54) >> 58) << 24) | (uint64_t((*Pointer<uint16_t>(0x2a2460) & 16383) >> 5) | (((*Pointer<uint64_t>(0x2a2460) << 44) >> 58) << 16)));
        *Pointer<uint8_t>(frame + 0x51) = (*Pointer<uint8_t>(frame + 0x51) & -129) | 128;
        *Pointer<uint8_t>(frame + 0x50) = a0;
        *Pointer<uint32_t>(frame + 0x5c) = 0x3f800000;
        sceVif1PkAddGsAD(vif1Packet, 59, *Pointer<uint64_t>(frame + 0x50));
        sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(frame + 0x38));
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(frame + 0x40));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(frame + 0x48));
        sceVif1PkAddGsAD(vif1Packet, 20, 1);
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x5c)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 6, *Pointer<uint64_t>(0x2a2468));
        sceVif1PkAddGsAD(vif1Packet, 3, 0);
        sceVif1PkAddGsAD(vif1Packet, 4, 0x79006c00);
        sceVif1PkAddGsAD(vif1Packet, 3, 0xe002800);
        sceVif1PkAddGsAD(vif1Packet, 4, 0x86ff93ff);
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x130b30);

    // CTextureManager::EnterFixTexture(char *, unsigned char *, int, int, int, unsigned char *, int, int, unsigned char
    // *, unsigned char *, unsigned char *, unsigned long, int): it calls CTextureManager::SearchTexture, sceGifPkInit,
    // sceDmaGetChan, sceGifPkReset, sceGifPkRefLoadImage, sceGifPkCnt, sceGifPkOpenGifTag, sceGifPkAddGsAD and others.
    DC_ROUTINE(0x1320e0, "EnterFixTexture__15CTextureManagerFPcPUciiiPUciiPUcPUcPUcUli", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x13213c: goto L13213c;
        case 0x1321c8: goto L1321c8;
        case 0x1321ec: goto L1321ec;
        case 0x13221c: goto L13221c;
        case 0x132240: goto L132240;
        case 0x132378: goto L132378;
        case 0x132384: goto L132384;
        case 0x1323ac: goto L1323ac;
        case 0x13246c: goto L13246c;
        case 0x1324b0: goto L1324b0;
        case 0x132518: goto L132518;
        case 0x132578: goto L132578;
        case 0x1325d0: goto L1325d0;
        case 0x1327ac: goto L1327ac;
        case 0x1327c4: goto L1327c4;
        case 0x1327d8: goto L1327d8;
        case 0x1327e4: goto L1327e4;
        case 0x1327fc: goto L1327fc;
        case 0x132808: goto L132808;
        case 0x132814: goto L132814;
        case 0x132850: goto L132850;
        case 0x132860: goto L132860;
        case 0x132870: goto L132870;
        default: break;
        }
        call.open(0x190, saves);
        r[22] = r[4];
        DC_MEMBER(EnterFixTextureFrame, name, call.ram, call.sp() + 0x17c) = r[5].uw[0];
        DC_MEMBER(EnterFixTextureFrame, image, call.ram, call.sp() + 0x178) = r[6].uw[0];
        DC_MEMBER(EnterFixTextureFrame, width, call.ram, call.sp() + 0x174) = r[7].uw[0];
        DC_MEMBER(EnterFixTextureFrame, height, call.ram, call.sp() + 0x170) = r[8].uw[0];
        r[23] = r[9];
        DC_MEMBER(EnterFixTextureFrame, clut, call.ram, call.sp() + 0x16c) = r[10].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
        if (r[3].ud[0] != 0)
        {
            if (call.callGuest(8, 0x131320, 0x13213c)) // CTextureManager::SearchTexture
                return;
        L13213c:
            r[16] = r[2];
            r[3].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, image, call.ram, call.sp() + 0x178));
            if (r[3].ud[0] == 0)
                goto L132158;
            r[3].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip1Image, call.ram, call.sp() + 0x198));
            if (r[3].ud[0] == 0)
            {
            L132158:
                DC_MEMBER(EnterFixTextureFrame, mipmaps, call.ram, call.sp() + 0x190) = 0;
            }
            r[3].ud[0] = 4;
            if (r[23].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 3;
                if (r[23].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[23].ud[0] != r[3].ud[0])
                    {
                        goto L1321ac;
                    }
                    r[17].ud[0] = 0x13;
                    goto L1321b4;
                }
                r[17].ud[0] = 1;
            }
            else
            {
                r[17] = {};
                goto L1321b4;
            L1321ac:
                goto L1328f4;
            }
        L1321b4:
            r[18] = {};
            r[19] = {};
            r[3].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, width, call.ram, call.sp() + 0x174));
            goto L1321d0;
            for (;;)
            {
            L1321c8:
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1321d0:
                r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    break;
                if (call.checkpoint(32, 0x1321c8))
                    return;
            }
            r[3].ud[0] = 1;
            r[4] = {};
            goto L1321f4;
            for (;;)
            {
            L1321ec:
                r[3].ud[0] = sx(r[3].uw[0] << 1);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1321f4:
                r[2].ud[0] = sd(r[4].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1321ec))
                    return;
            }
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, width, call.ram, call.sp() + 0x174));
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            }
            r[3].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, height, call.ram, call.sp() + 0x170));
            goto L132224;
            for (;;)
            {
            L13221c:
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L132224:
                r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    break;
                if (call.checkpoint(32, 0x13221c))
                    return;
            }
            r[3].ud[0] = 1;
            r[4] = {};
            goto L132248;
            for (;;)
            {
            L132240:
                r[3].ud[0] = sx(r[3].uw[0] << 1);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L132248:
                r[2].ud[0] = sd(r[4].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x132240))
                    return;
            }
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, height, call.ram, call.sp() + 0x170));
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            }
            DC_MEMBER(EnterFixTextureFrame, mip1Width, call.ram, call.sp() + 0x130) = static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(EnterFixTextureFrame, width, call.ram, call.sp() + 0x174)) >> 1);
            DC_MEMBER(EnterFixTextureFrame, mip1Height, call.ram, call.sp() + 0x120) = static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(EnterFixTextureFrame, height, call.ram, call.sp() + 0x170)) >> 1);
            DC_MEMBER(EnterFixTextureFrame, mip2Width, call.ram, call.sp() + 0xb0) = static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(EnterFixTextureFrame, mip1Width, call.ram, call.sp() + 0x130)) >> 1);
            DC_MEMBER(EnterFixTextureFrame, mip2Height, call.ram, call.sp() + 0xc0) = static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(EnterFixTextureFrame, mip1Height, call.ram, call.sp() + 0x120)) >> 1);
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, width, call.ram, call.sp() + 0x174));
            r[30].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            if (sd(r[30].ud[0]) <= 0)
            {
                r[30].ud[0] = 1;
            }
            DC_MEMBER(EnterFixTextureFrame, halfBufferWidth, call.ram, call.sp() + 0x150) = static_cast<uint32_t>(static_cast<int32_t>(r[30].uw[0]) >> 1);
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, halfBufferWidth, call.ram, call.sp() + 0x150));
            DC_MEMBER(EnterFixTextureFrame, mip1BufferWidth, call.ram, call.sp() + 0xd0) = r[2].uw[0];
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2].ud[0] = 1;
                DC_MEMBER(EnterFixTextureFrame, mip1BufferWidth, call.ram, call.sp() + 0xd0) = r[2].uw[0];
            }
            DC_MEMBER(EnterFixTextureFrame, mip2BufferWidth, call.ram, call.sp() + 0xe0) = static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(EnterFixTextureFrame, mip1BufferWidth, call.ram, call.sp() + 0xd0)) >> 1);
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip2BufferWidth, call.ram, call.sp() + 0xe0));
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2].ud[0] = 1;
                DC_MEMBER(EnterFixTextureFrame, mip2BufferWidth, call.ram, call.sp() + 0xe0) = r[2].uw[0];
            }
            DC_MEMBER(EnterFixTextureFrame, vramAddress, call.ram, call.sp() + 0xfc) = 0;
            DC_MEMBER(EnterFixTextureFrame, clutAddress, call.ram, call.sp() + 0x100) = 0;
            r[3].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, width, call.ram, call.sp() + 0x174));
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, height, call.ram, call.sp() + 0x170));
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[23].uw[0], r[2].uw[0]);
            DC_MEMBER(EnterFixTextureFrame, imageBytes, call.ram, call.sp() + 0x140) = r[2].uw[0];
            r[20].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(EnterFixTextureFrame, imageBytes, call.ram, call.sp() + 0x140)) >> 8));
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mipmaps, call.ram, call.sp() + 0x190));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[20].uw[0]) >> 2));
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[20].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            }
            r[3].ud[0] = r[20].ud[0] & 0x1f;
            if (sd(r[20].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x20);
                }
            }
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = sx(0x20u - r[3].uw[0]);
                r[20].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
            }
            r[2].ud[0] = sx(DC_FIELD(CTextureManager, fixVramTop, call.ram, r[22].uw[0]) - r[20].uw[0]);
            DC_FIELD(CTextureManager, fixVramTop, call.ram, r[22].uw[0]) = r[2].uw[0];
            r[21].ud[0] = sx(DC_FIELD(CTextureManager, fixVramTop, call.ram, r[22].uw[0]));
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[2].ud[0] = 0x1c80000;
            r[5].ud[0] = 0x1c7a830;
            if (call.callGuest(8, 0x120750, 0x132378)) // sceGifPkInit
                return;
        L132378:
            r[4].ud[0] = 2;
            if (call.callGuest(8, 0x10c3a8, 0x132384)) // sceDmaGetChan
                return;
        L132384:
            DC_MEMBER(EnterFixTextureFrame, dmaChannel, call.ram, call.sp() + 0x11c) = r[2].uw[0];
            r[5].ud[0] = 0;
            r[4].ud[0] = 0 + 0x40;
            r[3].ud[0] = (r[5].ud[0] & sx(0xffffffbf)) | r[4].ud[0];
            r[4].ud[0] = sx(call.sp() + 0x180);
            if (call.callGuest(8, 0x120760, 0x1323ac)) // sceGifPkReset
                return;
        L1323ac:
            r[2].ud[0] = 0x13;
            if (r[17].ud[0] != r[2].ud[0])
            {
                if (r[17].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    if (r[17].ud[0] != r[2].ud[0])
                    {
                        goto L1326a8;
                    }
                }
            }
            DC_MEMBER(EnterFixTextureFrame, vramAddress, call.ram, call.sp() + 0xfc) = r[21].uw[0];
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, image, call.ram, call.sp() + 0x178));
            if (r[2].ud[0] == 0)
            {
                if (r[17].ud[0] != 0)
                {
                    DC_MEMBER(EnterFixTextureFrame, clutAddress, call.ram, call.sp() + 0x100) = DC_FIELD(CTextureManager, fixVramTop, call.ram, r[22].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, clutAddress, call.ram, call.sp() + 0x100) - 0x20);
                    DC_FIELD(CTextureManager, fixVramTop, call.ram, r[22].uw[0]) = r[2].uw[0];
                    goto L1326a8;
                }
                DC_MEMBER(EnterFixTextureFrame, clutAddress, call.ram, call.sp() + 0x100) = 0;
            }
            else
            {
                r[2].ud[0] = 0x13;
                if (r[17].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, upload32, call.ram, call.sp() + 0x1b8));
                    if (r[2].ud[0] != 0)
                    {
                        DC_MEMBER(EnterFixTextureFrame, loadWidth, call.ram, call.sp()) = sx(DC_MEMBER(EnterFixTextureFrame, mip1Width, call.ram, call.sp() + 0x130));
                        DC_MEMBER(EnterFixTextureFrame, loadHeight, call.ram, call.sp() + 0x8) = sx(DC_MEMBER(EnterFixTextureFrame, mip1Height, call.ram, call.sp() + 0x120));
                        r[5].ud[0] = r[21].ud[0] & 0xffff;
                        r[2].ud[0] = static_cast<uint16_t>(DC_MEMBER(EnterFixTextureFrame, halfBufferWidth, call.ram, call.sp() + 0x150));
                        r[7] = r[2];
                        r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, imageBytes, call.ram, call.sp() + 0x140));
                        r[9].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                        r[4].ud[0] = sx(call.sp() + 0x180);
                        r[6] = {};
                        r[8].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, image, call.ram, call.sp() + 0x178));
                        r[10] = {};
                        r[11] = {};
                        if (call.callGuest(8, 0x120a48, 0x13246c)) // sceGifPkRefLoadImage
                            return;
                    L13246c:
                        goto L1324b0;
                    }
                }
                DC_MEMBER(EnterFixTextureFrame, loadWidth, call.ram, call.sp()) = sx(DC_MEMBER(EnterFixTextureFrame, width, call.ram, call.sp() + 0x174));
                DC_MEMBER(EnterFixTextureFrame, loadHeight, call.ram, call.sp() + 0x8) = sx(DC_MEMBER(EnterFixTextureFrame, height, call.ram, call.sp() + 0x170));
                r[5].ud[0] = r[21].ud[0] & 0xffff;
                r[6].ud[0] = r[17].ud[0] & 0xff;
                r[7].ud[0] = r[30].ud[0] & 0xffff;
                r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, imageBytes, call.ram, call.sp() + 0x140));
                r[9].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[4].ud[0] = sx(call.sp() + 0x180);
                r[8].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, image, call.ram, call.sp() + 0x178));
                r[10] = {};
                r[11] = {};
                if (call.callGuest(8, 0x120a48, 0x1324b0)) // sceGifPkRefLoadImage
                    return;
            L1324b0:
                r[21].ud[0] = sx(r[21].uw[0] + r[20].uw[0]);
                r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mipmaps, call.ram, call.sp() + 0x190));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip1Image, call.ram, call.sp() + 0x198));
                    if (r[2].ud[0] != 0)
                    {
                        DC_MEMBER(EnterFixTextureFrame, loadWidth, call.ram, call.sp()) = sx(DC_MEMBER(EnterFixTextureFrame, mip1Width, call.ram, call.sp() + 0x130));
                        DC_MEMBER(EnterFixTextureFrame, loadHeight, call.ram, call.sp() + 0x8) = sx(DC_MEMBER(EnterFixTextureFrame, mip1Height, call.ram, call.sp() + 0x120));
                        r[5].ud[0] = r[21].ud[0] & 0xffff;
                        r[6].ud[0] = r[17].ud[0] & 0xff;
                        r[2].ud[0] = static_cast<uint16_t>(DC_MEMBER(EnterFixTextureFrame, mip1BufferWidth, call.ram, call.sp() + 0xd0));
                        r[7] = r[2];
                        r[3].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip1Width, call.ram, call.sp() + 0x130));
                        r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip1Height, call.ram, call.sp() + 0x120));
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[23].uw[0], r[2].uw[0]);
                        r[9].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                        r[4].ud[0] = sx(call.sp() + 0x180);
                        r[8].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip1Image, call.ram, call.sp() + 0x198));
                        r[10] = {};
                        r[11] = {};
                        if (call.callGuest(8, 0x120a48, 0x132518)) // sceGifPkRefLoadImage
                            return;
                    }
                L132518:
                    r[21].ud[0] = sx(r[21].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[20].uw[0]) >> 2));
                    r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip2Image, call.ram, call.sp() + 0x1a0));
                    if (r[2].ud[0] != 0)
                    {
                        DC_MEMBER(EnterFixTextureFrame, loadWidth, call.ram, call.sp()) = sx(DC_MEMBER(EnterFixTextureFrame, mip2Width, call.ram, call.sp() + 0xb0));
                        DC_MEMBER(EnterFixTextureFrame, loadHeight, call.ram, call.sp() + 0x8) = sx(DC_MEMBER(EnterFixTextureFrame, mip2Height, call.ram, call.sp() + 0xc0));
                        r[5].ud[0] = r[21].ud[0] & 0xffff;
                        r[6].ud[0] = r[17].ud[0] & 0xff;
                        r[2].ud[0] = static_cast<uint16_t>(DC_MEMBER(EnterFixTextureFrame, mip2BufferWidth, call.ram, call.sp() + 0xe0));
                        r[7] = r[2];
                        r[3].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip2Width, call.ram, call.sp() + 0xb0));
                        r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip2Height, call.ram, call.sp() + 0xc0));
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[23].uw[0], r[2].uw[0]);
                        r[9].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                        r[4].ud[0] = sx(call.sp() + 0x180);
                        r[8].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mip2Image, call.ram, call.sp() + 0x1a0));
                        r[10] = {};
                        r[11] = {};
                        if (call.callGuest(8, 0x120a48, 0x132578)) // sceGifPkRefLoadImage
                            return;
                    }
                }
            L132578:
                r[2].ud[0] = 0x13;
                if (r[17].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(DC_FIELD(CTextureManager, fixVramTop, call.ram, r[22].uw[0]) - 0x20);
                    DC_FIELD(CTextureManager, fixVramTop, call.ram, r[22].uw[0]) = r[2].uw[0];
                    DC_MEMBER(EnterFixTextureFrame, clutAddress, call.ram, call.sp() + 0x100) = DC_FIELD(CTextureManager, fixVramTop, call.ram, r[22].uw[0]);
                    r[2].ud[0] = 0x10;
                    DC_MEMBER(EnterFixTextureFrame, loadWidth, call.ram, call.sp()) = r[2].ud[0];
                    DC_MEMBER(EnterFixTextureFrame, loadHeight, call.ram, call.sp() + 0x8) = r[2].ud[0];
                    r[2].ud[0] = static_cast<uint16_t>(DC_MEMBER(EnterFixTextureFrame, clutAddress, call.ram, call.sp() + 0x100));
                    r[5] = r[2];
                    r[4].ud[0] = sx(call.sp() + 0x180);
                    r[6] = {};
                    r[7].ud[0] = 1;
                    r[8].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, clut, call.ram, call.sp() + 0x16c));
                    r[9].ud[0] = 0x40;
                    r[10] = {};
                    r[11] = {};
                    if (call.callGuest(8, 0x120a48, 0x1325d0)) // sceGifPkRefLoadImage
                        return;
                L1325d0:
                    r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, vramAddress, call.ram, call.sp() + 0xfc));
                    r[3] = r[2];
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0] << 32) >> 32) << 20;
                    r[3].ud[0] = r[2].ud[0] | (r[3].ud[0] | (static_cast<uint64_t>(sd(r[30].ud[0] << 32) >> 32) << 14));
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 32) >> 32) << 30;
                    r[3].ud[0] = r[2].ud[0] | ((static_cast<uint64_t>(sd(r[18].ud[0] << 32) >> 32) << 26) | r[3].ud[0]);
                    r[2].ud[0] = 4;
                    r[3].ud[0] = r[3].ud[0] | (r[2].ud[0] << 32);
                    r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, clutAddress, call.ram, call.sp() + 0x100));
                    r[2] = r[2];
                    r[3].ud[0] = (r[2].ud[0] << 37) | r[3].ud[0];
                    r[2].ud[0] = 0x20000000;
                    r[2].ud[0] = r[3].ud[0] | (r[2].ud[0] << 32);
                    DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) = r[2].ud[0];
                    goto L1326a8;
                }
                DC_FIELD(CTexture, palette, call.ram, r[16].uw[0]) = 0;
                r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, vramAddress, call.ram, call.sp() + 0xfc));
                r[3] = r[2];
                r[2].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0] << 32) >> 32) << 20;
                r[3].ud[0] = r[2].ud[0] | (r[3].ud[0] | (static_cast<uint64_t>(sd(r[30].ud[0] << 32) >> 32) << 14));
                r[2].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 32) >> 32) << 30;
                r[3].ud[0] = r[2].ud[0] | ((static_cast<uint64_t>(sd(r[18].ud[0] << 32) >> 32) << 26) | r[3].ud[0]);
                r[2].ud[0] = 4;
                r[2].ud[0] = r[3].ud[0] | (r[2].ud[0] << 32);
                DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) = r[2].ud[0];
            }
        L1326a8:
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, image, call.ram, call.sp() + 0x178));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x13;
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, vramAddress, call.ram, call.sp() + 0xfc));
                    r[3] = r[2];
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0] << 32) >> 32) << 20;
                    r[3].ud[0] = r[2].ud[0] | (r[3].ud[0] | (static_cast<uint64_t>(sd(r[30].ud[0] << 32) >> 32) << 14));
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 32) >> 32) << 30;
                    r[3].ud[0] = r[2].ud[0] | ((static_cast<uint64_t>(sd(r[18].ud[0] << 32) >> 32) << 26) | r[3].ud[0]);
                    r[2].ud[0] = 4;
                    r[2].ud[0] = r[3].ud[0] | (r[2].ud[0] << 32);
                    DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) = r[2].ud[0];
                    goto L132794;
                }
                r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, vramAddress, call.ram, call.sp() + 0xfc));
                r[3] = r[2];
                r[2].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0] << 32) >> 32) << 20;
                r[3].ud[0] = r[2].ud[0] | (r[3].ud[0] | (static_cast<uint64_t>(sd(r[30].ud[0] << 32) >> 32) << 14));
                r[2].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 32) >> 32) << 30;
                r[3].ud[0] = r[2].ud[0] | ((static_cast<uint64_t>(sd(r[18].ud[0] << 32) >> 32) << 26) | r[3].ud[0]);
                r[2].ud[0] = 4;
                r[3].ud[0] = r[3].ud[0] | (r[2].ud[0] << 32);
                r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, clutAddress, call.ram, call.sp() + 0x100));
                r[2] = r[2];
                r[3].ud[0] = (r[2].ud[0] << 37) | r[3].ud[0];
                r[2].ud[0] = 0x20000000;
                r[2].ud[0] = r[3].ud[0] | (r[2].ud[0] << 32);
                DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) = r[2].ud[0];
            }
        L132794:
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[5] = {};
            r[6] = {};
            r[7] = {};
            if (call.callGuest(8, 0x1207c8, 0x1327ac)) // sceGifPkCnt
                return;
        L1327ac:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4].ud[0] = sx(call.sp() + 0x180);
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120968, 0x1327c4)) // sceGifPkOpenGifTag
                return;
        L1327c4:
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[5].ud[0] = 0x3f;
            r[6] = {};
            if (call.callGuest(8, 0x120a20, 0x1327d8)) // sceGifPkAddGsAD
                return;
        L1327d8:
            r[4].ud[0] = sx(call.sp() + 0x180);
            if (call.callGuest(8, 0x120980, 0x1327e4)) // sceGifPkCloseGifTag
                return;
        L1327e4:
            r[4].ud[0] = sx(call.sp() + 0x180);
            r[5] = {};
            r[6] = {};
            r[7] = {};
            if (call.callGuest(8, 0x1208d8, 0x1327fc)) // sceGifPkEnd
                return;
        L1327fc:
            r[4].ud[0] = sx(call.sp() + 0x180);
            if (call.callGuest(8, 0x120770, 0x132808)) // sceGifPkTerminate
                return;
        L132808:
            r[4] = {};
            if (call.callGuest(8, 0x1145a0, 0x132814)) // FlushCache
                return;
        L132814:
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, dmaChannel, call.ram, call.sp() + 0x11c));
            r[4].ud[0] = 0;
            r[3].ud[0] = 0 + 0x40;
            r[3].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | r[3].ud[0];
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, dmaChannel, call.ram, call.sp() + 0x11c));
            r[2].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, image, call.ram, call.sp() + 0x178));
            if (r[2].ud[0] != 0)
            {
                r[5].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, packet.base, call.ram, call.sp() + 0x184));
                r[4].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, dmaChannel, call.ram, call.sp() + 0x11c));
                if (call.callGuest(8, 0x10c6f8, 0x132850)) // sceDmaSend
                    return;
            }
        L132850:
            r[4] = {};
            r[5] = {};
            if (call.callGuest(8, 0x112f98, 0x132860)) // sceGsSyncPath
                return;
        L132860:
            r[4].ud[0] = sx(r[16].uw[0] + 0x8);
            r[5].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, name, call.ram, call.sp() + 0x17c));
            if (call.callGuest(8, 0x105568, 0x132870)) // strcpy
                return;
        L132870:
            DC_FIELD(CTexture, width, call.ram, r[16].uw[0]) = static_cast<uint16_t>(DC_MEMBER(EnterFixTextureFrame, width, call.ram, call.sp() + 0x174));
            DC_FIELD(CTexture, height, call.ram, r[16].uw[0]) = static_cast<uint16_t>(DC_MEMBER(EnterFixTextureFrame, height, call.ram, call.sp() + 0x170));
            DC_FIELD(CTexture, kind, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[23].uw[0]);
            r[3].ud[0] = sx(0xffffffff);
            DC_FIELD(CTexture, group, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            if (sd(r[23].ud[0]) > 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(EnterFixTextureFrame, mipmaps, call.ram, call.sp() + 0x190));
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(0xffffff88) << 32;
                    r[3].ud[0] = 0x368;
                    DC_FIELD(CTexture, tex1, call.ram, r[16].uw[0]) = r[3].ud[0] | r[4].ud[0];
                    r[3].ud[0] = DC_MEMBER(EnterFixTextureFrame, tex1, call.ram, call.sp() + 0x1b0);
                    if (r[3].ud[0] != 0)
                    {
                        r[5].ud[0] = sx(call.sp() + 0x1b0);
                        r[3].ud[0] = byte(call, r[5].uw[0] + 0x2);
                        r[4].ud[0] = (((r[3].ud[0] << 59) >> 62) << 19) | 0x368;
                        r[3].ud[0] = half(call, r[5].uw[0] + 0x4);
                        r[3].ud[0] = r[4].ud[0] | ((r[3].ud[0] & 0xfff) << 32);
                        DC_FIELD(CTexture, tex1, call.ram, r[16].uw[0]) = r[3].ud[0];
                    }
                }
            }
            r[3].ud[0] = 0xc3;
            DC_FIELD(CTextureManager, lastRecord, call.ram, r[22].uw[0]) = r[3].uw[0];
        }
    L1328f4:
        call.close(0x190, saves);
    }
    DC_RESUMES(0x1320e0, 0x13213c, 0x1321c8, 0x1321ec, 0x13221c, 0x132240, 0x132378, 0x132384, 0x1323ac, 0x13246c,
               0x1324b0, 0x132518, 0x132578, 0x1325d0, 0x1327ac, 0x1327c4, 0x1327d8, 0x1327e4, 0x1327fc, 0x132808,
               0x132814, 0x132850, 0x132860, 0x132870);
    DC_REPLACED(0x1320e0);

    // CTextureManager::EnterFixTextureZ(unsigned char *): it calls CTextureManager::SearchTexture, strcpy,
    // sceGifPkInit, sceDmaGetChan, sceGifPkReset, sceGifPkRefLoadImage, sceGifPkCnt, sceGifPkOpenGifTag and others.
    DC_FUNCTION(0x132930, "EnterFixTextureZ__15CTextureManagerFPUc", void, CTextureManager_EnterFixTextureZ, (int self, int a1))
    {
        Frame<0xa0> frame;
        int n = a1 + 16;
        int n2 = a1 + *Pointer<uint32_t>(a1 + 48);
        int n3 = n2 + 16;
        int n4 = *Pointer<uint16_t>(n2 + 36);
        int n5 = *Pointer<uint16_t>(n2 + 38);
        if (n4 != 640)
            return;
        if (n5 != 224)
            return;
        if (*Pointer<uint8_t>(n3 + 19) != 5)
            return;
        int n6 = n3 + *Pointer<uint16_t>(n3 + 12);
        int n7 = n6 + *Pointer<uint32_t>(n3 + 8);
        Pointer<CTexture> texture(CTextureManager_SearchTexture(self, n));
        strcpy(texture.address + 8, n);
        texture->width = n4;
        texture->height = n5;
        texture->kind = 1;
        texture->group = 73;
        texture->tex0 = 0x2007fc0629b29180;
        sceGifPkInit(frame + 0x90, 0x1c7a830);
        int sceDmaGetChan2 = sceDmaGetChan(2);
        sceGifPkReset(frame + 0x90);
        Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(n4);
        Member(StackArgs, arg10, frame + 0x8) = uint64_t(n5);
        sceGifPkRefLoadImage(frame + 0x90, 4480, 27, 10, n6, (n4 * n5) >> 4, 0, 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8));
        Pointer<StackArgs>(frame + 0)->arg9 = 16;
        Member(StackArgs, arg10, frame + 0x8) = 16;
        sceGifPkRefLoadImage(frame + 0x90, 16352, 0, 1, n7, 64, 0, 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8));
        sceGifPkCnt(frame + 0x90, 0, 0, 0);
        sceGifPkOpenGifTag(frame + 0x90, *Pointer<Quad>(0x1c752c0));
        sceGifPkAddGsAD(frame + 0x90, 63, 0);
        sceGifPkCloseGifTag(frame + 0x90);
        sceGifPkEnd(frame + 0x90, 0, 0, 0);
        sceGifPkTerminate(frame + 0x90);
        FlushCache();
        if (n6)
            sceDmaSend(sceDmaGetChan2, *Pointer<uint32_t>(frame + 0x94));
        sceGsSyncPath(0);
    }
    DC_REPLACED(0x132930);

    // LoadImage(unsigned int *, int, int, int, i *, int, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x132e90, "LoadImage__FPUiiiiP1iiiii", int, LoadImage, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9))
    {
        *Pointer<uint32_t>(a0) = 0x10000005;
        *Pointer<uint32_t>(a0 + 4) = 0;
        *Pointer<uint32_t>(a0 + 8) = 0;
        *Pointer<uint32_t>(a0 + 12) = 0x50000005;
        *Pointer<uint32_t>(a0 + 16) = 4;
        *Pointer<uint32_t>(a0 + 20) = 0x10000000;
        *Pointer<uint32_t>(a0 + 24) = 14;
        *Pointer<uint32_t>(a0 + 28) = 0;
        uint64_t n = (uint64_t(a2) << 56) | ((uint64_t(a1) << 32) | (uint64_t(a3) << 48));
        *Pointer<uint32_t>(a0 + 32) = n;
        *Pointer<uint32_t>(a0 + 36) = int(n >> 32) & -1;
        *Pointer<uint32_t>(a0 + 40) = 80;
        *Pointer<uint32_t>(a0 + 44) = 0;
        uint64_t n2 = (uint64_t(a6) << 32) | (uint64_t(a7) << 48);
        *Pointer<uint32_t>(a0 + 48) = n2;
        *Pointer<uint32_t>(a0 + 52) = int(n2 >> 32) & -1;
        *Pointer<uint32_t>(a0 + 56) = 81;
        *Pointer<uint32_t>(a0 + 60) = 0;
        uint64_t n3 = uint64_t(a8) | (uint64_t(a9) << 32);
        *Pointer<uint32_t>(a0 + 64) = n3;
        *Pointer<uint32_t>(a0 + 68) = int(n3 >> 32) & -1;
        *Pointer<uint32_t>(a0 + 72) = 82;
        *Pointer<uint32_t>(a0 + 76) = 0;
        *Pointer<uint32_t>(a0 + 80) = 0;
        *Pointer<uint32_t>(a0 + 84) = 0;
        *Pointer<uint32_t>(a0 + 88) = 83;
        *Pointer<uint32_t>(a0 + 92) = 0;
        int i = a0 + 96;
        for (;;)
        {
            if (a5 <= 0)
                return (i - a0) >> 2;
            loopTurned();
            int n4 = 16384;
            if (a5 < 16384)
                n4 = a5;
            *Pointer<uint32_t>(i) = 0x10000001;
            *Pointer<uint32_t>(i + 4) = 0;
            *Pointer<uint32_t>(i + 8) = 0;
            *Pointer<uint32_t>(i + 12) = 0x50000001;
            *Pointer<uint32_t>(i + 16) = n4 | 32768;
            *Pointer<uint32_t>(i + 20) = 0x8000000;
            *Pointer<uint32_t>(i + 24) = 0;
            *Pointer<uint32_t>(i + 28) = 0;
            *Pointer<uint32_t>(i + 32) = n4 | 0x30000000;
            *Pointer<uint32_t>(i + 36) = a4;
            *Pointer<uint32_t>(i + 40) = 0;
            *Pointer<uint32_t>(i + 44) = n4 | 0x50000000;
            i += 48;
            a4 += n4 << 4;
            a5 -= 16384;
        }
    }

    // CTextureManager::ReloadTexture(sceVif1Packet *, int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, sceVif1PkTerminate,
    // LoadImage and others.
    DC_FUNCTION(0x133070, "ReloadTexture__15CTextureManagerFP13sceVif1Packeti", void, CTextureManager_ReloadTexture, (Pointer<CTextureManager> self, Pointer<Vif1Packet> a1, int a2))
    {
        Frame<0x110> frame;
        if (a2 < 0 || a2 >= 72)
        {
            self->reloadedBlock = -1;
            return;
        }
        if (self->reloadedBlock == a2 && Member(CTextureBlock, loaded, uint32_t(a2 * 60 + self.address + 64)))
            return;
        sceVif1PkCnt(a1.address, 0);
        sceVif1PkOpenDirectCode(a1.address, 0);
        sceVif1PkOpenGifTag(a1.address, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a1.address, 63, 0);
        sceVif1PkCloseGifTag(a1.address);
        sceVif1PkCloseDirectCode(a1.address);
        sceVif1PkTerminate(a1.address);
        int current = a1->current;
        uint32_t n = current;
        self->reloadedBlock = a2;
        for (int i = 0; turn(i < 72); i++)
        {
            if (i != a2)
            {
                int n2 = i * 60 + self.address;
                int n3 = n2 + 72;
                int vramEnd = Member(CTextureBlock, vramEnd, uint32_t(a2 * 60 + self.address + 60));
                if (int(Member(CTextureBlock, overwrittenTo, uint32_t(n2 + 72))) < vramEnd)
                    Member(CTextureBlock, overwrittenTo, uint32_t(n3)) = vramEnd;
            }
        }
        int n4 = a2 * 60;
        int n5 = n4 + self.address;
        int n6 = n5 + 72;
        int overwrittenTo = Member(CTextureBlock, overwrittenTo, uint32_t(n5 + 72));
        int vramEnd2 = Member(CTextureBlock, vramEnd, uint32_t(n5 + 60));
        if (vramEnd2 >= overwrittenTo && overwrittenTo > 0)
        {
            if (int(Member(CTextureBlock, vramStart, uint32_t(n5 + 56))) >= overwrittenTo)
                overwrittenTo = vramEnd2;
        }
        else
            overwrittenTo = vramEnd2;
        Member(CTextureBlock, overwrittenTo, uint32_t(n6)) = 0;
        uint32_t n7 = n4 + self.address + 64;
        Pointer<CTexture> texture(self.address + 4424);
        int i2 = 1;
        int n9;
        int n10;
        uint64_t tex02;
        uint32_t n11;
        int tex03;
        uint64_t tex04;
        while (turn(i2 < int(self->lastRecord)))
        {
            if (int16_t(texture->group) == a2)
            {
                Member(ReloadTextureFrame, tex0, frame + 0x108) = texture->tex0;
                if (overwrittenTo >= (uint16_t(Member(ReloadTextureFrame, tex0, frame + 0x108)) & 16383) || !*Pointer<uint32_t>(n7))
                {
                    int width = int16_t(texture->width);
                    int height = int16_t(texture->height);
                    uint32_t kind = int16_t(texture->kind);
                    if (kind == 1)
                    {
                        if (texture->preSwizzled)
                        {
                            width = width >> 1;
                            height = height >> 1;
                            kind = 4;
                            *Pointer<uint16_t>(frame + 0x10a) &= -1009;
                            uint64_t tex0 = Member(ReloadTextureFrame, tex0, frame + 0x108);
                            Member(ReloadTextureFrame, tex0, frame + 0x108) = (tex0 & 0xfffffffffff03fffull) | (uint64_t(int((tex0 << 44) >> 58 >> 1) & 63) << 14);
                        }
                        int palette = texture->palette;
                        if (palette)
                        {
                            Pointer<StackArgs>(frame + 0)->arg9 = 16;
                            Member(StackArgs, arg10, frame + 0x8) = 16;
                            current += LoadImage(current, (Member(ReloadTextureFrame, tex0, frame + 0x108) << 13) >> 50, (uint64_t(*Pointer<uint8_t>(frame + 0x10e)) << 57) >> 60, 1, palette, 64, 0, 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8)) << 2;
                        }
                    }
                    for (uint32_t n8 = 0; turn(int(n8) < 4); n8++)
                    {
                        n9 = (n8 << 2) + texture.address;
                        n10 = n9 + 56;
                        if (!*Pointer<uint32_t>(n9 + 56))
                            break;
                        tex02 = Member(ReloadTextureFrame, tex0, frame + 0x108);
                        if (!((tex02 << 44) >> 58))
                            Member(ReloadTextureFrame, tex0, frame + 0x108) = (tex02 & 0xfffffffffff03fffull) | 16384;
                        Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(width);
                        Member(StackArgs, arg10, frame + 0x8) = uint64_t(height);
                        n11 = width * height;
                        current += LoadImage(current, uint16_t(Member(ReloadTextureFrame, tex0, frame + 0x108)) & 16383, (uint64_t(*Pointer<uint16_t>(frame + 0x10a)) << 54) >> 58, (Member(ReloadTextureFrame, tex0, frame + 0x108) << 44) >> 58, *Pointer<uint32_t>(n10), int(kind * n11) >> 4, 0, 0, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8)) << 2;
                        tex03 = uint16_t(Member(ReloadTextureFrame, tex0, frame + 0x108));
                        *Pointer<uint16_t>(frame + 0x108) = (tex03 & -16384) | ((tex03 & 16383) + ((int(n11) >> 6) & 65535) & 16383);
                        tex04 = Member(ReloadTextureFrame, tex0, frame + 0x108);
                        Member(ReloadTextureFrame, tex0, frame + 0x108) = (tex04 & 0xfffffffffff03fffull) | (uint64_t(int((tex04 << 44) >> 58 >> 1) & 63) << 14);
                        width = width >> 1;
                        height = height >> 1;
                    }
                }
            }
            i2++;
            texture = Pointer<CTexture>(texture.address + 80);
        }
        sceVif1PkReserve(a1.address, (int(current - n)) >> 2);
        *Pointer<uint32_t>(n7) = 1;
        sceVif1PkCnt(a1.address, 0);
        sceVif1PkOpenDirectCode(a1.address, 0);
        sceVif1PkOpenGifTag(a1.address, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(a1.address, 63, 0);
        sceVif1PkCloseGifTag(a1.address);
        sceVif1PkCloseDirectCode(a1.address);
    }
    DC_REPLACED(0x133070);
}
