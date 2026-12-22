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
            CTextureBlock_Initialize(self.address + (((i << 4) - i) << 2) + 24);
        for (int i2 = 0; turn(i2 < 196); i2++)
            CTexture_Initialize(self.address + (((i2 << 2) + i2) << 4) + 4344);
        self->lastRecord = 1;
        self->word04 = 8960;
        for (int i3 = 0; turn(i3 < 72); i3++)
        {
            int n = (((i3 << 4) - i3) << 2) + self.address;
            Member(CTextureBlock, vramStart, uint32_t(n + 56)) = 6720;
            Member(CTextureBlock, vramEnd, uint32_t(n + 60)) = 6720;
        }
        self->vramTop = a1;
        self->vramLimit = self->vramTop;
        self->fixVramTop = a1;
        int at_1055682 = at_105568(self.address + 4352);
        self->textures[0].tex0 = 0x628029a40;
        self->textures[0].group = 65535;
        self->reloadedBlock = -1;
        return at_1055682;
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
        at_104698(0x298ea0);
        while (turn(true))
        {
        }
    }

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
        if (r[21].ud[0] != 0)
        {
            r[17] = {};
            r[4] = r[21];
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x298ef0;
            r[6].ud[0] = 3;
            if (call.callGuest(8, 0x103318, 0x132c00)) // memcmp
                return;
        L132c00:
            if (r[2].ud[0] == 0)
            {
                r[17].ud[0] = 1;
            }
            r[18].ud[0] = sx(r[21].uw[0] + 0x10);
            r[16] = {};
            goto L132e44;
            for (;;)
            {
            L132c1c:
                r[4].ud[0] = sx(r[21].uw[0] + word(call, r[18].uw[0] + 0x20));
                r[3].ud[0] = sx(r[4].uw[0] + 0x10);
                r[8].ud[0] = DC_FIELD(Tim2Header, imageWidth, call.ram, r[4].uw[0]);
                r[9].ud[0] = DC_FIELD(Tim2Header, imageHeight, call.ram, r[4].uw[0]);
                r[5].ud[0] = DC_FIELD(Tim2Header, imageType, call.ram, r[4].uw[0]);
                r[4].ud[0] = 5;
                if (r[5].ud[0] != r[4].ud[0])
                {
                    r[10].ud[0] = 4;
                    if (r[5].ud[0] != r[10].ud[0])
                    {
                        r[4].ud[0] = 3;
                        if (r[5].ud[0] != r[4].ud[0])
                        {
                            r[10].ud[0] = 2;
                            if (r[5].ud[0] != r[10].ud[0])
                            {
                                r[4].ud[0] = 1;
                                if (r[5].ud[0] != r[4].ud[0])
                                {
                                    goto L132cac;
                                }
                                goto L132cb8;
                            }
                            r[10] = r[4];
                            goto L132cb8;
                        }
                        goto L132cb8;
                    }
                    r[10] = {};
                }
                else
                {
                    r[10].ud[0] = 1;
                    goto L132cb8;
                L132cac:
                    r[18].ud[0] = sx(r[18].uw[0] + 0x30);
                    goto L132e40;
                }
            L132cb8:
                r[11] = {};
                r[4].ud[0] = DC_MEMBER(Tim2Header, headerSize, call.ram, r[3].uw[0] + 0xc);
                r[7].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[1].ud[0] = sd(r[10].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(DC_MEMBER(Tim2Header, imageSize, call.ram, r[3].uw[0] + 0x8));
                    r[11].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
                }
                r[4].ud[0] = 0x250000;
                r[4].ud[0] = 0x250b70;
                r[5].ud[0] = sx(call.sp() + 0xd0);
                lq(call.ram, r[4].uw[0], &r[4]);
                sq(call.ram, r[5].uw[0], &r[4]);
                r[13].ud[0] = DC_MEMBER(Tim2Header, mipMapCount, call.ram, r[3].uw[0] + 0x11);
                r[1].ud[0] = sd(r[13].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x40));
                    r[5].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
                    r[6].ud[0] = 1;
                    goto L132d2c;
                    for (;;)
                    {
                    L132d10:
                        r[12].ud[0] = sx(r[6].uw[0] << 2);
                        DC_ELEMENT(EnterIMGFileFrame, mipImages, call.ram, (r[12].uw[0] + call.sp()) + 0xd0) = r[5].uw[0];
                        r[4].ud[0] = sx(word(call, (r[12].uw[0] + r[3].uw[0]) + 0x40));
                        r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                    L132d2c:
                        r[4].ud[0] = sd(r[6].ud[0]) < sd(r[13].ud[0]) ? 1 : 0;
                        if (r[4].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x132d10))
                            return;
                    }
                }
                if (r[23].ud[0] == 0)
                {
                    if (sd(r[20].ud[0]) >= 0)
                    {
                        r[2].ud[0] = DC_MEMBER(Tim2Header, clutColors, call.ram, r[3].uw[0] + 0xe);
                        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
                        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[19].ud[0];
                        DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = sx(DC_MEMBER(EnterIMGFileFrame, mipImages[1], call.ram, call.sp() + 0xd4));
                        DC_MEMBER(StackArgs, arg12, call.ram, call.sp() + 0x18) = sx(DC_MEMBER(EnterIMGFileFrame, mipImages[2], call.ram, call.sp() + 0xd8));
                        DC_MEMBER(StackArgs, arg13, call.ram, call.sp() + 0x20) = sx(DC_MEMBER(EnterIMGFileFrame, mipImages[3], call.ram, call.sp() + 0xdc));
                        r[2].ud[0] = dword(call, r[3].uw[0] + 0x20);
                        DC_MEMBER(StackArgs, arg14, call.ram, call.sp() + 0x28) = r[2].ud[0];
                        DC_MEMBER(StackArgs, arg15, call.ram, call.sp() + 0x30) = r[17].ud[0];
                        r[4] = r[22];
                        r[5] = r[20];
                        r[6] = r[18];
                        if (call.callGuest(8, 0x1313b0, 0x132d8c)) // CTextureManager::EnterTexture
                            return;
                    L132d8c:
                        goto L132e3c;
                    }
                    DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[19].ud[0];
                    DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = sx(DC_MEMBER(EnterIMGFileFrame, mipImages[1], call.ram, call.sp() + 0xd4));
                    DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = sx(DC_MEMBER(EnterIMGFileFrame, mipImages[2], call.ram, call.sp() + 0xd8));
                    DC_MEMBER(StackArgs, arg12, call.ram, call.sp() + 0x18) = sx(DC_MEMBER(EnterIMGFileFrame, mipImages[3], call.ram, call.sp() + 0xdc));
                    DC_MEMBER(StackArgs, arg13, call.ram, call.sp() + 0x20) = dword(call, r[3].uw[0] + 0x20);
                    DC_MEMBER(StackArgs, arg14, call.ram, call.sp() + 0x28) = r[17].ud[0];
                    r[2].ud[0] = DC_MEMBER(Tim2Header, clutColors, call.ram, r[3].uw[0] + 0xe);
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
                }
                else
                {
                    if (sd(r[20].ud[0]) >= 0)
                    {
                        r[2].ud[0] = DC_MEMBER(Tim2Header, clutColors, call.ram, r[3].uw[0] + 0xe);
                        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
                        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[19].ud[0];
                        DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = sx(DC_MEMBER(EnterIMGFileFrame, mipImages[1], call.ram, call.sp() + 0xd4));
                        DC_MEMBER(StackArgs, arg12, call.ram, call.sp() + 0x18) = sx(DC_MEMBER(EnterIMGFileFrame, mipImages[2], call.ram, call.sp() + 0xd8));
                        DC_MEMBER(StackArgs, arg13, call.ram, call.sp() + 0x20) = sx(DC_MEMBER(EnterIMGFileFrame, mipImages[3], call.ram, call.sp() + 0xdc));
                        r[2].ud[0] = dword(call, r[3].uw[0] + 0x20);
                        DC_MEMBER(StackArgs, arg14, call.ram, call.sp() + 0x28) = r[2].ud[0];
                        DC_MEMBER(StackArgs, arg15, call.ram, call.sp() + 0x30) = r[17].ud[0];
                        r[4] = r[22];
                        r[5] = r[20];
                        r[6] = r[18];
                        if (call.callGuest(8, 0x131b60, 0x132e3c)) // CTextureManager::EnterTextureEX
                            return;
                    }
                }
            L132e3c:
                r[18].ud[0] = sx(r[18].uw[0] + 0x30);
            L132e40:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L132e44:
                r[3].ud[0] = r[16].ud[0] < sx(word(call, r[21].uw[0] + 0x4)) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x132c1c))
                    return;
            }
        }
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x132ba0, 0x132c00, 0x132d10, 0x132d8c, 0x132de8, 0x132e3c, 0x132c1c);

    // void CTextureManager::BeginEnterTextureBlock(int): a block's textures begin (the record count kept).
    DC_FUNCTION(0x133580, "BeginEnterTextureBlock__15CTextureManagerFi", void, CTextureManager_BeginEnterTextureBlock, (Pointer<CTextureManager> self, int a1))
    {
        if (a1 < 0)
            return;
        if (a1 >= 72)
            return;
        int n = ((a1 << 4) - a1) << 2;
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
        int n = ((a1 << 4) - a1) << 2;
        int n2 = n + self.address;
        int n3 = n2 + 80;
        Member(CTextureBlock, pixelEnd, uint32_t(n2 + 80)) = self->bufBase + (self->bufUsed << 4);
        int n4 = n2 + 76;
        if (Member(CTextureBlock, pixelEnd, uint32_t(n2 + 80)) == Member(CTextureBlock, pixelStart, uint32_t(n2 + 76)))
        {
            Member(CTextureBlock, pixelStart, uint32_t(n4)) = 0;
            Member(CTextureBlock, pixelEnd, uint32_t(n3)) = 0;
        }
        if (int(self->bufSize) < int(self->bufUsed))
        {
            at_104698(0x298eb0);
            while (turn(true))
            {
            }
        }
        if (int(self->fixVramTop) >= int(Member(CTextureBlock, vramEnd, uint32_t(n + self.address + 60))))
            return;
        at_104698(0x298f00);
        while (turn(true))
        {
        }
    }

    // void CTextureManager::DeleteTextureBlock(int): a block's textures cleared.
    DC_FUNCTION(0x133700, "DeleteTextureBlock__15CTextureManagerFi", int, CTextureManager_DeleteTextureBlock, (int self, int a1))
    {
        int n = a1;
        if (n >= 72)
            return 0;
        if (n >= 0 && n < 72)
            CTextureBlock_Initialize(self + (((n << 4) - n) << 2) + 24);
        if (n < 0)
            n = -1;
        int i = 0;
        for (;;)
        {
            if (i >= 196)
                return 1;
            loopTurned();
            if (n < 0 || int16_t(Pointer<CTexture>((((i << 2) + i) << 4) + self + 4344)->group) == n)
                CTexture_Initialize(self + (((i << 2) + i) << 4) + 4344);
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
            cleanUpBufferFrame->starts[0] = Member(CTextureBlock, pixelStart, uint32_t((((i << 4) - i) << 2) + self.address + 76));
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
                    int n3 = (((blocks2 << 4) - blocks2) << 2) + self.address;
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
                        n6 = self.address + (((i7 << 2) + i7) << 4);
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
    DC_FUNCTION(0x134260, "EnterTextureFile__15CTextureManagerFP16LOADTEXTURE_INFO", int, CTextureManager_EnterTextureFile, (Pointer<CTextureManager> self, int a1))
    {
        self->defaultLoadList = a1;
        return 1;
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
        for (;;)
        {
        L1340f8:
            if (sd(r[20].ud[0]) >= 0)
            {
                if (r[20].ud[0] != r[17].ud[0])
                    goto L134218;
            }
            r[16] = r[19];
            r[18] = {};
        L134110:
            r[2].ud[0] = sx(DC_FIELD(TextureFileEntry, name, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(TextureFileEntry, slot, call.ram, r[16].uw[0]));
                    if (r[2].ud[0] == r[17].ud[0])
                    {
                        if (r[18].ud[0] == 0)
                        {
                            r[4] = r[21];
                            r[5] = r[17];
                            if (call.callGuest(8, 0x133580, 0x13414c)) // CTextureManager::BeginEnterTextureBlock
                                return;
                        }
                    L13414c:
                        r[18].ud[0] = 1;
                        r[2].ud[0] = 0x20;
                        DC_MEMBER(LoadTextureBlockEXFrame, dummyWidth, call.ram, call.sp() + 0xd4) = r[2].uw[0];
                        DC_MEMBER(LoadTextureBlockEXFrame, dummyHeight, call.ram, call.sp() + 0xd8) = r[2].uw[0];
                        r[2].ud[0] = 4;
                        DC_MEMBER(LoadTextureBlockEXFrame, dummyKind, call.ram, call.sp() + 0xdc) = r[2].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(TextureFileEntry, name, call.ram, r[16].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        r[6].ud[0] = sx(call.sp() + 0xd4);
                        r[7].ud[0] = sx(call.sp() + 0xd8);
                        r[8].ud[0] = sx(call.sp() + 0xdc);
                        if (call.callGuest(8, 0x133bb0, 0x134180)) // GetDummyInfo
                            return;
                    L134180:
                        if (r[2].ud[0] != 0)
                        {
                            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
                            DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = 0;
                            DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
                            DC_MEMBER(StackArgs, arg12, call.ram, call.sp() + 0x18) = 0;
                            DC_MEMBER(StackArgs, arg13, call.ram, call.sp() + 0x20) = 0;
                            DC_MEMBER(StackArgs, arg14, call.ram, call.sp() + 0x28) = 0;
                            DC_MEMBER(StackArgs, arg15, call.ram, call.sp() + 0x30) = 0;
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[5].ud[0] = sx(DC_FIELD(TextureFileEntry, slot, call.ram, r[16].uw[0]));
                            r[6].ud[0] = sx(call.sp() + 0xb0);
                            r[7] = {};
                            r[8].ud[0] = sx(DC_MEMBER(LoadTextureBlockEXFrame, dummyWidth, call.ram, call.sp() + 0xd4));
                            r[9].ud[0] = sx(DC_MEMBER(LoadTextureBlockEXFrame, dummyHeight, call.ram, call.sp() + 0xd8));
                            r[10].ud[0] = sx(DC_MEMBER(LoadTextureBlockEXFrame, dummyKind, call.ram, call.sp() + 0xdc));
                            r[11] = {};
                            if (call.callGuest(8, 0x131b60, 0x1341d0)) // CTextureManager::EnterTextureEX
                                return;
                        L1341d0:
                            goto L1341f4;
                        }
                        r[7].ud[0] = sx(DC_FIELD(TextureFileEntry, value, call.ram, r[16].uw[0]));
                        r[6].ud[0] = sx(DC_FIELD(TextureFileEntry, slot, call.ram, r[16].uw[0]));
                        r[5].ud[0] = sx(DC_FIELD(TextureFileEntry, name, call.ram, r[16].uw[0]));
                        r[4] = r[21];
                        r[8] = r[18];
                        if (call.callGuest(8, 0x132ba0, 0x1341f4)) // CTextureManager::EnterIMGFile
                            return;
                    }
                L1341f4:
                    r[16].ud[0] = sx(r[16].uw[0] + 0xc);
                    if (call.checkpoint(32, 0x134110))
                        return;
                    goto L134110;
                }
            }
            if (r[18].ud[0] != 0)
            {
                r[4] = r[21];
                r[5] = r[17];
                if (call.callGuest(8, 0x133620, 0x134218)) // CTextureManager::EndEnterTextureBlock
                    return;
            }
        L134218:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13421c:
            r[2].ud[0] = sd(r[17].ud[0]) < 72 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1340f8))
                return;
        }
        r[2] = {};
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
        for (;;)
        {
        L133da0:
            if (sd(r[21].ud[0]) >= 0)
            {
                if (r[21].ud[0] != r[17].ud[0])
                    goto L133ee0;
            }
            r[16] = r[20];
            r[18] = {};
        L133db8:
            r[2].ud[0] = sx(DC_FIELD(TextureFileEntry, name, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(TextureFileEntry, slot, call.ram, r[16].uw[0]));
                    if (r[2].ud[0] == r[17].ud[0])
                    {
                        if (r[18].ud[0] == 0)
                        {
                            r[4] = r[22];
                            r[5] = r[17];
                            if (call.callGuest(8, 0x133580, 0x133df4)) // CTextureManager::BeginEnterTextureBlock
                                return;
                        }
                    L133df4:
                        r[18].ud[0] = 1;
                        r[2].ud[0] = 0x20;
                        DC_MEMBER(LoadTextureBlockFrame, dummyWidth, call.ram, call.sp() + 0xe4) = r[2].uw[0];
                        DC_MEMBER(LoadTextureBlockFrame, dummyHeight, call.ram, call.sp() + 0xe8) = r[2].uw[0];
                        r[2].ud[0] = 4;
                        DC_MEMBER(LoadTextureBlockFrame, dummyKind, call.ram, call.sp() + 0xec) = r[2].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(TextureFileEntry, name, call.ram, r[16].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        r[6].ud[0] = sx(call.sp() + 0xe4);
                        r[7].ud[0] = sx(call.sp() + 0xe8);
                        r[8].ud[0] = sx(call.sp() + 0xec);
                        if (call.callGuest(8, 0x133bb0, 0x133e28)) // GetDummyInfo
                            return;
                    L133e28:
                        if (r[2].ud[0] != 0)
                        {
                            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
                            DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = 0;
                            DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
                            DC_MEMBER(StackArgs, arg12, call.ram, call.sp() + 0x18) = 0;
                            DC_MEMBER(StackArgs, arg13, call.ram, call.sp() + 0x20) = 0;
                            DC_MEMBER(StackArgs, arg14, call.ram, call.sp() + 0x28) = 0;
                            DC_MEMBER(StackArgs, arg15, call.ram, call.sp() + 0x30) = 0;
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[5].ud[0] = sx(DC_FIELD(TextureFileEntry, slot, call.ram, r[16].uw[0]));
                            r[6].ud[0] = sx(call.sp() + 0xc0);
                            r[7] = {};
                            r[8].ud[0] = sx(DC_MEMBER(LoadTextureBlockFrame, dummyWidth, call.ram, call.sp() + 0xe4));
                            r[9].ud[0] = sx(DC_MEMBER(LoadTextureBlockFrame, dummyHeight, call.ram, call.sp() + 0xe8));
                            r[10].ud[0] = sx(DC_MEMBER(LoadTextureBlockFrame, dummyKind, call.ram, call.sp() + 0xec));
                            r[11] = {};
                            if (call.callGuest(8, 0x1313b0, 0x133e78)) // CTextureManager::EnterTexture
                                return;
                        L133e78:
                            goto L133ebc;
                        }
                        r[4].ud[0] = sx(DC_FIELD(TextureFileEntry, name, call.ram, r[16].uw[0]));
                        r[5] = r[19];
                        r[6] = {};
                        r[7] = {};
                        if (call.callGuest(8, 0x13f3d0, 0x133e98)) // LoadFile2
                            return;
                    L133e98:
                        if (r[2].ud[0] != 0)
                        {
                            r[4] = r[22];
                            r[5] = r[19];
                            r[6].ud[0] = sx(DC_FIELD(TextureFileEntry, slot, call.ram, r[16].uw[0]));
                            r[7].ud[0] = sx(DC_FIELD(TextureFileEntry, value, call.ram, r[16].uw[0]));
                            r[8] = {};
                            if (call.callGuest(8, 0x132ba0, 0x133ebc)) // CTextureManager::EnterIMGFile
                                return;
                        }
                    }
                L133ebc:
                    r[16].ud[0] = sx(r[16].uw[0] + 0xc);
                    if (call.checkpoint(32, 0x133db8))
                        return;
                    goto L133db8;
                }
            }
            if (r[18].ud[0] != 0)
            {
                r[4] = r[22];
                r[5] = r[17];
                if (call.callGuest(8, 0x133620, 0x133ee0)) // CTextureManager::EndEnterTextureBlock
                    return;
            }
        L133ee0:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L133ee4:
            r[2].ud[0] = sd(r[17].ud[0]) < 72 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x133da0))
                return;
        }
        r[2] = {};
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
        for (;;)
        {
        L133f58:
            if (sd(r[20].ud[0]) >= 0)
            {
                if (r[20].ud[0] != r[17].ud[0])
                    goto L134078;
            }
            r[16] = r[19];
            r[18] = {};
        L133f70:
            r[2].ud[0] = sx(DC_FIELD(TextureFileEntry, name, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(TextureFileEntry, slot, call.ram, r[16].uw[0]));
                    if (r[2].ud[0] == r[17].ud[0])
                    {
                        if (r[18].ud[0] == 0)
                        {
                            r[4] = r[21];
                            r[5] = r[17];
                            if (call.callGuest(8, 0x133580, 0x133fac)) // CTextureManager::BeginEnterTextureBlock
                                return;
                        }
                    L133fac:
                        r[18].ud[0] = 1;
                        r[2].ud[0] = 0x20;
                        DC_MEMBER(LoadTextureBlock2Frame, dummyWidth, call.ram, call.sp() + 0xd4) = r[2].uw[0];
                        DC_MEMBER(LoadTextureBlock2Frame, dummyHeight, call.ram, call.sp() + 0xd8) = r[2].uw[0];
                        r[2].ud[0] = 4;
                        DC_MEMBER(LoadTextureBlock2Frame, dummyKind, call.ram, call.sp() + 0xdc) = r[2].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(TextureFileEntry, name, call.ram, r[16].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        r[6].ud[0] = sx(call.sp() + 0xd4);
                        r[7].ud[0] = sx(call.sp() + 0xd8);
                        r[8].ud[0] = sx(call.sp() + 0xdc);
                        if (call.callGuest(8, 0x133bb0, 0x133fe0)) // GetDummyInfo
                            return;
                    L133fe0:
                        if (r[2].ud[0] != 0)
                        {
                            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
                            DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = 0;
                            DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
                            DC_MEMBER(StackArgs, arg12, call.ram, call.sp() + 0x18) = 0;
                            DC_MEMBER(StackArgs, arg13, call.ram, call.sp() + 0x20) = 0;
                            DC_MEMBER(StackArgs, arg14, call.ram, call.sp() + 0x28) = 0;
                            DC_MEMBER(StackArgs, arg15, call.ram, call.sp() + 0x30) = 0;
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[5].ud[0] = sx(DC_FIELD(TextureFileEntry, slot, call.ram, r[16].uw[0]));
                            r[6].ud[0] = sx(call.sp() + 0xb0);
                            r[7] = {};
                            r[8].ud[0] = sx(DC_MEMBER(LoadTextureBlock2Frame, dummyWidth, call.ram, call.sp() + 0xd4));
                            r[9].ud[0] = sx(DC_MEMBER(LoadTextureBlock2Frame, dummyHeight, call.ram, call.sp() + 0xd8));
                            r[10].ud[0] = sx(DC_MEMBER(LoadTextureBlock2Frame, dummyKind, call.ram, call.sp() + 0xdc));
                            r[11] = {};
                            if (call.callGuest(8, 0x1313b0, 0x134030)) // CTextureManager::EnterTexture
                                return;
                        L134030:
                            goto L134054;
                        }
                        r[5].ud[0] = sx(DC_FIELD(TextureFileEntry, name, call.ram, r[16].uw[0]));
                        r[4] = r[21];
                        r[6].ud[0] = sx(DC_FIELD(TextureFileEntry, slot, call.ram, r[16].uw[0]));
                        r[7].ud[0] = sx(DC_FIELD(TextureFileEntry, value, call.ram, r[16].uw[0]));
                        r[8] = {};
                        if (call.callGuest(8, 0x132ba0, 0x134054)) // CTextureManager::EnterIMGFile
                            return;
                    }
                L134054:
                    r[16].ud[0] = sx(r[16].uw[0] + 0xc);
                    if (call.checkpoint(32, 0x133f70))
                        return;
                    goto L133f70;
                }
            }
            if (r[18].ud[0] != 0)
            {
                r[4] = r[21];
                r[5] = r[17];
                if (call.callGuest(8, 0x133620, 0x134078)) // CTextureManager::EndEnterTextureBlock
                    return;
            }
        L134078:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L13407c:
            r[2].ud[0] = sd(r[17].ud[0]) < 72 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x133f58))
                return;
        }
        r[2] = {};
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x133f20, 0x133fac, 0x133fe0, 0x134030, 0x134054, 0x133f70, 0x134078, 0x133f58);

    // int CTextureManager::LoadTextureBlock(int, unsigned int *): a block loaded (the default list).
    DC_FUNCTION(0x133d30, "LoadTextureBlock__15CTextureManagerFiPUi", int, CTextureManager_LoadTextureBlock, (Pointer<CTextureManager> self, int a1, int a2))
    {
        return CTextureManager_LoadTextureBlock3(self, a1, self->defaultLoadList, a2);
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
            n = self + (((i << 2) + i) << 4);
            i2 = n + 4344;
            if (!Member(CTexture, name, uint32_t(n + 4352)))
            {
                i3 = i + 1;
                for (;;)
                {
                    if (i3 >= 196)
                        goto L1;
                    loopTurned();
                    n2 = self + (((i3 << 2) + i3) << 4);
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
        at_105568(a1);
        *Pointer<uint32_t>(a2) = atoi2;
        *Pointer<uint32_t>(a3) = atoi3;
        *Pointer<uint32_t>(a4) = atoi4;
        return 1;
    }

    // PageConv8to32(int, int, unsigned char *, unsigned char *): it calls memset, memcpy, BlockConv8to32.
    DC_FUNCTION(0x134270, "PageConv8to32__FiiPUcPUc", int, PageConv8to32, (int a0, int a1, int a2, int a3))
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
        at_103568(frame + 0x1b0, 0, 256);
        at_103568(frame + 0x2b0, 0, 256);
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
                return 0;
            loopTurned();
            for (int i5 = 0; turn(i5 < n2); i5++)
            {
                i6 = frame + 0x1b0;
                i7 = a2 + (i4 << 11) + (i5 << 4);
                n3 = *Pointer<uint32_t>(((i5 + i4 * n2) << 2) + 0x250ba0);
                for (i8 = 0; turn(i8 < 16); i8++)
                {
                    at_1033b0(i6, i7, 16);
                    i6 += 16;
                    i7 += 128;
                }
                BlockConv8to32(frame + 0x1b0, frame + 0x2b0);
                i9 = frame + 0x2b0;
                n4 = (n3 << 2) + (frame + 0);
                i10 = a3 + (*Pointer<uint32_t>(n4 + 304) << 11) + (*Pointer<uint32_t>(n4 + 176) << 5);
                for (i11 = 0; turn(i11 < 8); i11++)
                {
                    at_1033b0(i10, i9, 32);
                    i9 += 32;
                    i10 += 256;
                }
            }
            i4++;
        }
    }

    // BlockConv8to32(unsigned char *, unsigned char *): a leaf (no calls).
    DC_FUNCTION(0x134490, "BlockConv8to32__FPUcPUc", int, BlockConv8to32, (int a0, int a1))
    {
        int i = 0;
        int i2 = 0;
        int i5;
        int n;
        for (;;)
        {
            if (uint32_t(i2) >= 4)
                return 0;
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
        at_103568(frame + 0xd0, 0, 8192);
        at_103568(frame + 0x20d0, 0, 8192);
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
                    at_1033b0(i4, i3, n);
                    i3 += n * n5;
                    i4 += 128;
                }
                PageConv8to32(128, 64, frame + 0xd0, frame + 0x20d0);
                i6 = n4 + i * (n5 * (n7 * n8)) + n7 * i2;
                i7 = frame + 0x20d0;
                for (i8 = 0; turn(i8 < int(n8)); i8++)
                {
                    at_1033b0(i6, i7, n7);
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
        Pointer<CTexture> texture(self.address + (((lastRecord << 2) + lastRecord) << 4) + 4344);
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
    DC_FUNCTION(0x134760, "SetTextureInfo__FP8CTexturePcP8TM2_head", int, SetTextureInfo, (Pointer<CTexture> a0, int a1, Pointer<Tim2Header> a2))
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
        int at_1055682 = at_105568(a0.address + 8);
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
            return at_1055682;
        }
        a0->tex0 = (uint64_t(i5) << 30) | ((uint64_t(i4) << 26) | ((uint64_t(n12) << 14) | (uint64_t(n2) << 20))) | 0x2000000400000000;
        return at_1055682;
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
            Member(IntRect, w, frame + 0x58) = 640;
            Member(IntRect, h, frame + 0x5c) = 1;
            int n = i << 1;
            MGMoveImage((((*Pointer<uint32_t>(0x2a23c8) ^ 1) & 255) << 3) + (frame + 0) + 64, frame + 0x50, a0, 0, n, 0);
            Pointer<IntRect>(frame + 0x60)->x = 0;
            Member(IntRect, y, frame + 0x64) = i;
            Member(IntRect, w, frame + 0x68) = 640;
            Member(IntRect, h, frame + 0x6c) = 1;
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
    DC_FUNCTION(0x12fd30, "MGClearZBuffer__Fi", int, MGClearZBuffer, (int a0))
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
        return sceVif1PkCloseDirectCode(*Pointer<uint32_t>(0x2a23c4));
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
    DC_FUNCTION(0x1308a0, "MGBeginDrawShadow__F9sceGsTex0", int, MGBeginDrawShadow, (int a0))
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
        int sceVif1PkCloseDirectCode2 = sceVif1PkCloseDirectCode(vif1Packet);
        *Pointer<uint64_t>(0x2a2468) = *Pointer<uint64_t>(frame + 0x38);
        return sceVif1PkCloseDirectCode2;
    }
    DC_REPLACED(0x1308a0);

    // MGEndDrawShadow(unsigned char): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x130b30, "MGEndDrawShadow__FUc", int, MGEndDrawShadow, (int a0))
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
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x130b30);

    // CTextureManager::EnterFixTexture(char *, unsigned char *, int, int, int, unsigned char *, int, int, unsigned char
    // *, unsigned char *, unsigned char *, unsigned long, int): it calls CTextureManager::SearchTexture, sceGifPkInit,
    // sceDmaGetChan, sceGifPkReset, sceGifPkRefLoadImage, sceGifPkCnt, sceGifPkOpenGifTag, sceGifPkAddGsAD and others.
    DC_ROUTINE(0x1320e0, "EnterFixTexture__15CTextureManagerFPcPUciiiPUciiPUcPUcPUcUli", calls, v0)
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
    DC_ROUTINE(0x132930, "EnterFixTextureZ__15CTextureManagerFPUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1329b4: goto L1329b4;
        case 0x1329c8: goto L1329c8;
        case 0x132a0c: goto L132a0c;
        case 0x132a18: goto L132a18;
        case 0x132a40: goto L132a40;
        case 0x132a74: goto L132a74;
        case 0x132aa8: goto L132aa8;
        case 0x132ac0: goto L132ac0;
        case 0x132ad8: goto L132ad8;
        case 0x132aec: goto L132aec;
        case 0x132af8: goto L132af8;
        case 0x132b10: goto L132b10;
        case 0x132b1c: goto L132b1c;
        case 0x132b28: goto L132b28;
        case 0x132b58: goto L132b58;
        case 0x132b68: goto L132b68;
        default: break;
        }
        call.open(0xa0, saves);
        r[16].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[5].uw[0] + word(call, r[5].uw[0] + 0x30));
        r[6].ud[0] = sx(r[3].uw[0] + 0x10);
        r[17].ud[0] = half(call, r[3].uw[0] + 0x24);
        r[18].ud[0] = half(call, r[3].uw[0] + 0x26);
        r[3].ud[0] = 0x280;
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0xe0;
            if (r[18].ud[0] == r[3].ud[0])
            {
                r[19].ud[0] = 1;
                r[5].ud[0] = byte(call, r[6].uw[0] + 0x13);
                r[3].ud[0] = 5;
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = half(call, r[6].uw[0] + 0xc);
                    r[21].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
                    r[20].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[5] = r[16];
                    if (call.callGuest(8, 0x131320, 0x1329b4)) // CTextureManager::SearchTexture
                        return;
                L1329b4:
                    r[22] = r[2];
                    r[4].ud[0] = sx(r[22].uw[0] + 0x8);
                    r[5] = r[16];
                    if (call.callGuest(8, 0x105568, 0x1329c8)) // strcpy
                        return;
                L1329c8:
                    DC_FIELD(CTexture, width, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[17].uw[0]);
                    DC_FIELD(CTexture, height, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                    DC_FIELD(CTexture, kind, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                    DC_FIELD(CTexture, group, call.ram, r[22].uw[0]) = static_cast<uint16_t>(0x49);
                    r[2].ud[0] = 0x20070000;
                    r[3].ud[0] = (r[2].ud[0] | 0xfc06) << 32;
                    r[2].ud[0] = 0x29b20000;
                    DC_FIELD(CTexture, tex0, call.ram, r[22].uw[0]) = (r[2].ud[0] | 0x9180) | r[3].ud[0];
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[2].ud[0] = 0x1c80000;
                    r[5].ud[0] = 0x1c7a830;
                    if (call.callGuest(8, 0x120750, 0x132a0c)) // sceGifPkInit
                        return;
                L132a0c:
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x10c3a8, 0x132a18)) // sceDmaGetChan
                        return;
                L132a18:
                    r[16] = r[2];
                    r[5].ud[0] = 0;
                    r[4].ud[0] = 0 + 0x40;
                    r[3].ud[0] = (r[5].ud[0] & sx(0xffffffbf)) | r[4].ud[0];
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x120760, 0x132a40)) // sceGifPkReset
                        return;
                L132a40:
                    DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[17].ud[0];
                    DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[18].ud[0];
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[18].uw[0]);
                    r[9].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[5].ud[0] = 0x1180;
                    r[6].ud[0] = 0x1b;
                    r[7].ud[0] = 0xa;
                    r[8] = r[21];
                    r[10] = {};
                    r[11] = {};
                    if (call.callGuest(8, 0x120a48, 0x132a74)) // sceGifPkRefLoadImage
                        return;
                L132a74:
                    r[2].ud[0] = 0x10;
                    DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
                    DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[2].ud[0];
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[5].ud[0] = 0x3fe0;
                    r[6] = {};
                    r[7] = r[19];
                    r[8] = r[20];
                    r[9].ud[0] = 0x40;
                    r[10] = {};
                    r[11] = {};
                    if (call.callGuest(8, 0x120a48, 0x132aa8)) // sceGifPkRefLoadImage
                        return;
                L132aa8:
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[5] = {};
                    r[6] = {};
                    r[7] = {};
                    if (call.callGuest(8, 0x1207c8, 0x132ac0)) // sceGifPkCnt
                        return;
                L132ac0:
                    r[2].ud[0] = 0x1c70000;
                    r[2].ud[0] = 0x1c752c0;
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    lq(call.ram, r[2].uw[0], &r[5]);
                    if (call.callGuest(8, 0x120968, 0x132ad8)) // sceGifPkOpenGifTag
                        return;
                L132ad8:
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[5].ud[0] = 0x3f;
                    r[6] = {};
                    if (call.callGuest(8, 0x120a20, 0x132aec)) // sceGifPkAddGsAD
                        return;
                L132aec:
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x120980, 0x132af8)) // sceGifPkCloseGifTag
                        return;
                L132af8:
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[5] = {};
                    r[6] = {};
                    r[7] = {};
                    if (call.callGuest(8, 0x1208d8, 0x132b10)) // sceGifPkEnd
                        return;
                L132b10:
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x120770, 0x132b1c)) // sceGifPkTerminate
                        return;
                L132b1c:
                    r[4] = {};
                    if (call.callGuest(8, 0x1145a0, 0x132b28)) // FlushCache
                        return;
                L132b28:
                    r[4].ud[0] = 0;
                    r[3].ud[0] = 0 + 0x40;
                    r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | r[3].ud[0];
                    if (r[21].ud[0] != 0)
                    {
                        r[5].ud[0] = sx(word(call, call.sp() + 0x94));
                        r[4] = r[16];
                        if (call.callGuest(8, 0x10c6f8, 0x132b58)) // sceDmaSend
                            return;
                    }
                L132b58:
                    r[4] = {};
                    r[5] = {};
                    if (call.callGuest(8, 0x112f98, 0x132b68)) // sceGsSyncPath
                        return;
                }
            }
        }
    L132b68:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x132930, 0x1329b4, 0x1329c8, 0x132a0c, 0x132a18, 0x132a40, 0x132a74, 0x132aa8, 0x132ac0, 0x132ad8,
               0x132aec, 0x132af8, 0x132b10, 0x132b1c, 0x132b28, 0x132b58, 0x132b68);
    DC_REPLACED(0x132930);

    // LoadImage(unsigned int *, int, int, int, i *, int, int, int, int): a leaf (no calls).
    DC_ROUTINE(0x132e90, "LoadImage__FPUiiiiP1iiiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x132fd4: goto L132fd4;
        default: break;
        }
        r[3] = r[4];
        r[12].ud[0] = 0x10000000;
        r[2].ud[0] = r[12].ud[0] | 0x5;
        word(call, r[4].uw[0]) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x4) = 0;
        word(call, r[4].uw[0] + 0x8) = 0;
        r[2].ud[0] = 0x50000000;
        r[2].ud[0] = r[2].ud[0] | 0x5;
        word(call, r[4].uw[0] + 0xc) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x10) = 4;
        word(call, r[4].uw[0] + 0x14) = r[12].uw[0];
        word(call, r[4].uw[0] + 0x18) = 0xe;
        word(call, r[4].uw[0] + 0x1c) = 0;
        r[5].ud[0] = (static_cast<uint64_t>(sd(r[5].ud[0] << 32) >> 32) << 32) | (static_cast<uint64_t>(sd(r[7].ud[0] << 32) >> 32) << 48);
        r[5].ud[0] = (static_cast<uint64_t>(sd(r[6].ud[0] << 32) >> 32) << 56) | r[5].ud[0];
        r[2].ud[0] = (r[5].ud[0] << 32) >> 32;
        word(call, r[4].uw[0] + 0x20) = r[2].uw[0];
        r[2].ud[0] = 0xffff;
        r[2].ud[0] = (r[2].ud[0] << 16) | 0xffff;
        r[5].ud[0] = static_cast<uint64_t>(sd(((r[5].ud[0] >> 32) & r[2].ud[0]) << 32) >> 32);
        word(call, r[4].uw[0] + 0x24) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x28) = 0x50;
        word(call, r[4].uw[0] + 0x2c) = 0;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[11].ud[0] << 32) >> 32) << 48;
        r[6].ud[0] = (static_cast<uint64_t>(sd(r[10].ud[0] << 32) >> 32) << 32) | r[5].ud[0];
        r[5].ud[0] = (r[6].ud[0] << 32) >> 32;
        word(call, r[4].uw[0] + 0x30) = r[5].uw[0];
        r[5].ud[0] = static_cast<uint64_t>(sd(((r[6].ud[0] >> 32) & r[2].ud[0]) << 32) >> 32);
        word(call, r[4].uw[0] + 0x34) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x38) = 0x51;
        word(call, r[4].uw[0] + 0x3c) = 0;
        r[6].ud[0] = sx(word(call, call.sp())) | (sx(word(call, call.sp() + 0x8)) << 32);
        r[5].ud[0] = (r[6].ud[0] << 32) >> 32;
        word(call, r[4].uw[0] + 0x40) = r[5].uw[0];
        r[5].ud[0] = r[6].ud[0] >> 32;
        r[2].ud[0] = static_cast<uint64_t>(sd((r[5].ud[0] & r[2].ud[0]) << 32) >> 32);
        word(call, r[4].uw[0] + 0x44) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x48) = 0x52;
        word(call, r[4].uw[0] + 0x4c) = 0;
        word(call, r[4].uw[0] + 0x50) = 0;
        word(call, r[4].uw[0] + 0x54) = 0;
        r[2].ud[0] = 0x53;
        word(call, r[4].uw[0] + 0x58) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x5c) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x60);
        goto L13304c;
        for (;;)
        {
        L132fd4:
            r[6].ud[0] = 0x4000;
            r[1].ud[0] = sd(r[9].ud[0]) < 16384 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[6] = r[9];
            }
            r[2].ud[0] = 0x10000000;
            r[2].ud[0] = r[2].ud[0] | 0x1;
            word(call, r[4].uw[0]) = r[2].uw[0];
            word(call, r[4].uw[0] + 0x4) = 0;
            word(call, r[4].uw[0] + 0x8) = 0;
            r[5].ud[0] = 0x50000000;
            r[2].ud[0] = r[5].ud[0] | 0x1;
            word(call, r[4].uw[0] + 0xc) = r[2].uw[0];
            r[2].ud[0] = r[6].ud[0] | 0x8000;
            word(call, r[4].uw[0] + 0x10) = r[2].uw[0];
            word(call, r[4].uw[0] + 0x14) = 0x8000000;
            word(call, r[4].uw[0] + 0x18) = 0;
            word(call, r[4].uw[0] + 0x1c) = 0;
            r[2].ud[0] = 0x30000000;
            r[2].ud[0] = r[6].ud[0] | r[2].ud[0];
            word(call, r[4].uw[0] + 0x20) = r[2].uw[0];
            word(call, r[4].uw[0] + 0x24) = r[8].uw[0];
            word(call, r[4].uw[0] + 0x28) = 0;
            r[2].ud[0] = r[6].ud[0] | r[5].ud[0];
            word(call, r[4].uw[0] + 0x2c) = r[2].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x30);
            r[2].ud[0] = sx(r[6].uw[0] << 4);
            r[8].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
            r[9].ud[0] = sx(r[9].uw[0] - 0x4000);
        L13304c:
            if (sd(r[9].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x132fd4))
                return;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0] - r[3].uw[0]) >> 2));
        return;
    }
    DC_RESUMES(0x132e90, 0x132fd4);

    // CTextureManager::ReloadTexture(sceVif1Packet *, int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, sceVif1PkTerminate,
    // LoadImage and others.
    DC_ROUTINE(0x133070, "ReloadTexture__15CTextureManagerFP13sceVif1Packeti", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x133104: goto L133104;
        case 0x133114: goto L133114;
        case 0x13312c: goto L13312c;
        case 0x133140: goto L133140;
        case 0x13314c: goto L13314c;
        case 0x133158: goto L133158;
        case 0x133164: goto L133164;
        case 0x13317c: goto L13317c;
        case 0x133368: goto L133368;
        case 0x133428: goto L133428;
        case 0x13337c: goto L13337c;
        case 0x133254: goto L133254;
        case 0x1334dc: goto L1334dc;
        case 0x1334f8: goto L1334f8;
        case 0x133508: goto L133508;
        case 0x133520: goto L133520;
        case 0x133534: goto L133534;
        case 0x133540: goto L133540;
        case 0x13354c: goto L13354c;
        default: break;
        }
        call.open(0x110, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        if (sd(r[20].ud[0]) >= 0)
        {
            r[3].ud[0] = sd(r[20].ud[0]) < 72 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L1330cc;
        }
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CTextureManager, reloadedBlock, call.ram, r[22].uw[0]) = r[3].uw[0];
        goto L13354c;
    L1330cc:
        r[3].ud[0] = sx(DC_FIELD(CTextureManager, reloadedBlock, call.ram, r[22].uw[0]));
        if (r[3].ud[0] == r[20].ud[0])
        {
            r[3].ud[0] = sx(DC_MEMBER(CTextureBlock, loaded, call.ram, ((((r[20].uw[0] << 4) - r[20].uw[0]) << 2) + r[22].uw[0]) + 0x40));
            if (r[3].ud[0] != 0)
                goto L13354c;
        }
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x133104)) // sceVif1PkCnt
            return;
    L133104:
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x133114)) // sceVif1PkOpenDirectCode
            return;
    L133114:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[21];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x13312c)) // sceVif1PkOpenGifTag
            return;
    L13312c:
        r[4] = r[21];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x133140)) // sceVif1PkAddGsAD
            return;
    L133140:
        r[4] = r[21];
        if (call.callGuest(8, 0x120ed8, 0x13314c)) // sceVif1PkCloseGifTag
            return;
    L13314c:
        r[4] = r[21];
        if (call.callGuest(8, 0x120e90, 0x133158)) // sceVif1PkCloseDirectCode
            return;
    L133158:
        r[4] = r[21];
        if (call.callGuest(8, 0x120c28, 0x133164)) // sceVif1PkTerminate
            return;
    L133164:
        r[16].ud[0] = sx(DC_FIELD(Vif1Packet, current, call.ram, r[21].uw[0]));
        DC_MEMBER(ReloadTextureFrame, packetStart, call.ram, call.sp() + 0xbc) = r[16].uw[0];
        DC_FIELD(CTextureManager, reloadedBlock, call.ram, r[22].uw[0]) = r[20].uw[0];
        r[17] = {};
        goto L1331c4;
        for (;;)
        {
        L13317c:
            if (r[17].ud[0] != r[20].ud[0])
            {
                r[2].ud[0] = sx((((r[17].uw[0] << 4) - r[17].uw[0]) << 2) + r[22].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x48);
                r[3].ud[0] = sx(DC_MEMBER(CTextureBlock, overwrittenTo, call.ram, r[2].uw[0] + 0x48));
                r[2].ud[0] = sx(DC_MEMBER(CTextureBlock, vramEnd, call.ram, ((((r[20].uw[0] << 4) - r[20].uw[0]) << 2) + r[22].uw[0]) + 0x3c));
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    DC_MEMBER(CTextureBlock, overwrittenTo, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1331c4:
            r[2].ud[0] = sd(r[17].ud[0]) < 72 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13317c))
                return;
        }
        r[4].ud[0] = sx(((r[20].uw[0] << 4) - r[20].uw[0]) << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[22].uw[0]);
        r[6].ud[0] = sx(r[3].uw[0] + 0x48);
        r[19].ud[0] = sx(DC_MEMBER(CTextureBlock, overwrittenTo, call.ram, r[3].uw[0] + 0x48));
        r[5].ud[0] = sx(DC_MEMBER(CTextureBlock, vramEnd, call.ram, r[3].uw[0] + 0x3c));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            if (sd(r[19].ud[0]) > 0)
                goto L13320c;
        }
        r[19] = r[5];
        goto L133220;
    L13320c:
        r[2].ud[0] = sx(DC_MEMBER(CTextureBlock, vramStart, call.ram, r[3].uw[0] + 0x38));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0) r[19].ud[0] = r[5].ud[0];
    L133220:
        DC_MEMBER(CTextureBlock, overwrittenTo, call.ram, r[6].uw[0]) = 0;
        r[3].ud[0] = sx(r[4].uw[0] + r[22].uw[0]);
        DC_MEMBER(ReloadTextureFrame, blockLoaded, call.ram, call.sp() + 0xe0) = r[3].uw[0] + 0x40;
        r[2].ud[0] = sx(DC_MEMBER(CTextureBlock, loaded, call.ram, r[3].uw[0] + 0x40));
        if (r[2].ud[0] == 0)
        {
            goto L133244;
        }
    L133244:
        r[18].ud[0] = sx(r[22].uw[0] + 0x1148); // &textures[1] (CTexture, 0x50 apart)
        r[17].ud[0] = 1;
        goto L1334b4;
        for (;;)
        {
        L133254:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[18].uw[0])));
            if (r[2].ud[0] == r[20].ud[0])
            {
                r[3].ud[0] = sx(call.sp() + 0x108);
                DC_MEMBER(ReloadTextureFrame, tex0, call.ram, r[3].uw[0]) = DC_FIELD(CTexture, tex0, call.ram, r[18].uw[0]);
                r[2].ud[0] = static_cast<uint16_t>(DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108));
                r[2].ud[0] = r[2].ud[0] & 0x3fff;
                r[1].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(word(call, DC_MEMBER(ReloadTextureFrame, blockLoaded, call.ram, call.sp() + 0xe0)));
                    if (r[2].ud[0] != 0)
                        goto L1334ac;
                }
                r[30].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, width, call.ram, r[18].uw[0])));
                r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, height, call.ram, r[18].uw[0])));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[18].uw[0])));
                DC_MEMBER(ReloadTextureFrame, texelBytes, call.ram, call.sp() + 0xd0) = r[2].uw[0];
                r[3].ud[0] = 1;
                r[2].ud[0] = sx(DC_MEMBER(ReloadTextureFrame, texelBytes, call.ram, call.sp() + 0xd0));
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = sx(DC_FIELD(CTexture, preSwizzled, call.ram, r[18].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        r[30].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[30].uw[0]) >> 1));
                        r[23].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[23].uw[0]) >> 1));
                        DC_MEMBER(ReloadTextureFrame, texelBytes, call.ram, call.sp() + 0xd0) = 4;
                        r[4].ud[0] = half(call, call.sp() + 0x10a);
                        r[2].ud[0] = 0 & 0x3f;
                        r[3].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffc0f)) | r[3].ud[0];
                        half(call, call.sp() + 0x10a) = static_cast<uint16_t>(r[2].uw[0]);
                        r[4].ud[0] = DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108);
                        r[3].ud[0] = ((((r[4].ud[0] << 44) >> 58) >> 1) & 0x3f) << 14;
                        r[2].ud[0] = 0xfffffffffff00000ull;
                        r[2].ud[0] = (r[4].ud[0] & (r[2].ud[0] | 0x3fff)) | r[3].ud[0];
                        DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108) = r[2].ud[0];
                    }
                    r[8].ud[0] = sx(DC_FIELD(CTexture, palette, call.ram, r[18].uw[0]));
                    if (r[8].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x10;
                        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
                        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[2].ud[0];
                        r[5].ud[0] = static_cast<uint64_t>(sd(((DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108) << 13) >> 50) << 32) >> 32);
                        r[2].ud[0] = byte(call, call.sp() + 0x10e);
                        r[2].ud[0] = r[2].ud[0] << 57;
                        r[6].ud[0] = r[2].ud[0] >> 60;
                        r[4] = r[16];
                        r[7].ud[0] = 1;
                        r[9].ud[0] = 0x40;
                        r[10] = {};
                        r[11] = {};
                        if (call.callGuest(8, 0x132e90, 0x133368)) // LoadImage
                            return;
                    L133368:
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                    }
                }
                DC_MEMBER(ReloadTextureFrame, mipLevel, call.ram, call.sp() + 0xc0) = 0;
                goto L13349c;
            L13337c:
                r[3].ud[0] = sx((DC_MEMBER(ReloadTextureFrame, mipLevel, call.ram, call.sp() + 0xc0) << 2) + r[18].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] + 0x38);
                r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x38));
                if (r[3].ud[0] != 0)
                {
                    r[5].ud[0] = DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108);
                    r[3].ud[0] = (r[5].ud[0] << 44) >> 58;
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = 0 + 0x1;
                        r[4].ud[0] = r[3].ud[0] << 14;
                        r[3].ud[0] = 0xfffffffffff00000ull;
                        r[3].ud[0] = (r[5].ud[0] & (r[3].ud[0] | 0x3fff)) | r[4].ud[0];
                        DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108) = r[3].ud[0];
                    }
                    DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[30].ud[0];
                    DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[23].ud[0];
                    r[3].ud[0] = static_cast<uint16_t>(DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108));
                    r[5].ud[0] = r[3].ud[0] & 0x3fff;
                    r[3].ud[0] = half(call, call.sp() + 0x10a);
                    r[6].ud[0] = (r[3].ud[0] << 54) >> 58;
                    r[3].ud[0] = (DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108) << 44) >> 58;
                    r[7].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 32) >> 32);
                    r[8].ud[0] = sx(word(call, r[2].uw[0]));
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[30].uw[0], r[23].uw[0]);
                    DC_MEMBER(ReloadTextureFrame, texels, call.ram, call.sp() + 0xf0) = r[2].uw[0];
                    r[3].ud[0] = sx(DC_MEMBER(ReloadTextureFrame, texelBytes, call.ram, call.sp() + 0xd0));
                    r[2].ud[0] = sx(DC_MEMBER(ReloadTextureFrame, texels, call.ram, call.sp() + 0xf0));
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[9].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                    r[4] = r[16];
                    r[10] = {};
                    r[11] = {};
                    if (call.callGuest(8, 0x132e90, 0x133428)) // LoadImage
                        return;
                L133428:
                    r[16].ud[0] = sx(r[16].uw[0] + (r[2].uw[0] << 2));
                    r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(ReloadTextureFrame, texels, call.ram, call.sp() + 0xf0)) >> 6)) & 0xffff;
                    r[4].ud[0] = static_cast<uint16_t>(DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108));
                    r[2].ud[0] = r[4].ud[0] & 0x3fff;
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]) & 0x3fff;
                    r[2].ud[0] = (r[4].ud[0] & sx(0xffffc000)) | r[3].ud[0];
                    half(call, call.sp() + 0x108) = static_cast<uint16_t>(r[2].uw[0]);
                    r[4].ud[0] = DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108);
                    r[3].ud[0] = ((((r[4].ud[0] << 44) >> 58) >> 1) & 0x3f) << 14;
                    r[2].ud[0] = 0xfffffffffff00000ull;
                    DC_MEMBER(ReloadTextureFrame, tex0, call.ram, call.sp() + 0x108) = (r[4].ud[0] & (r[2].ud[0] | 0x3fff)) | r[3].ud[0];
                    r[30].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[30].uw[0]) >> 1));
                    r[23].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[23].uw[0]) >> 1));
                    r[2].ud[0] = sx(DC_MEMBER(ReloadTextureFrame, mipLevel, call.ram, call.sp() + 0xc0) + 0x1);
                    DC_MEMBER(ReloadTextureFrame, mipLevel, call.ram, call.sp() + 0xc0) = r[2].uw[0];
                L13349c:
                    r[2].ud[0] = sd(sx(DC_MEMBER(ReloadTextureFrame, mipLevel, call.ram, call.sp() + 0xc0))) < 4 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x13337c))
                            return;
                        goto L13337c;
                    }
                }
            }
        L1334ac:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            r[18].ud[0] = sx(r[18].uw[0] + 0x50);
        L1334b4:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_FIELD(CTextureManager, lastRecord, call.ram, r[22].uw[0]))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x133254))
                return;
        }
        r[2].ud[0] = sx(r[16].uw[0] - DC_MEMBER(ReloadTextureFrame, packetStart, call.ram, call.sp() + 0xbc));
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[4] = r[21];
        if (call.callGuest(8, 0x120f78, 0x1334dc)) // sceVif1PkReserve
            return;
    L1334dc:
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(DC_MEMBER(ReloadTextureFrame, blockLoaded, call.ram, call.sp() + 0xe0));
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x1334f8)) // sceVif1PkCnt
            return;
    L1334f8:
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x133508)) // sceVif1PkOpenDirectCode
            return;
    L133508:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[21];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x133520)) // sceVif1PkOpenGifTag
            return;
    L133520:
        r[4] = r[21];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x133534)) // sceVif1PkAddGsAD
            return;
    L133534:
        r[4] = r[21];
        if (call.callGuest(8, 0x120ed8, 0x133540)) // sceVif1PkCloseGifTag
            return;
    L133540:
        r[4] = r[21];
        if (call.callGuest(8, 0x120e90, 0x13354c)) // sceVif1PkCloseDirectCode
            return;
    L13354c:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x133070, 0x133104, 0x133114, 0x13312c, 0x133140, 0x13314c, 0x133158, 0x133164, 0x13317c, 0x133368,
               0x133428, 0x13337c, 0x133254, 0x1334dc, 0x1334f8, 0x133508, 0x133520, 0x133534, 0x133540, 0x13354c);
    DC_REPLACED(0x133070);
}
