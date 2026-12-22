// CTextureManager's set-up and loading (texture.cpp has its lookups): the manager's buffer and blocks, a block's entry
// begun and ended, a texture entered (EnterTextureEX: its record, its pixels and palette, the GS page it is sent to by
// the port's ReloadTexture), a picture file's textures (EnterIMGFile), a texture file's and a block's loads, a block
// deleted, the buffer cleaned up, and the CTexture and CTextureBlock records' set-up. The texture records stay in
// guest RAM (TexManager), which the port's native lookups (SearchTextureName, EnterFixTexture, CleanUpTextureList)
// read.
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
            CTextureBlock_Initialize(AddressOf(self, blocks[i]));
        for (int i = 0; turn(i < 196); i++)
            CTexture_Initialize(AddressOf(self, textures[i]));
        self->lastRecord = 1;
        self->word04 = 8960;
        for (int i = 0; turn(i < 72); i++)
        {
            self->blocks[i].vramStart = 6720;
            self->blocks[i].vramEnd = 6720;
        }
        self->vramTop = a1;
        self->vramLimit = self->vramTop;
        self->fixVramTop = a1;
        int strcpy2 = strcpy(AddressOf(self, textures[0].name), 0x298e98 /* "work" */);
        self->textures[0].tex0 = 0x628029a40;
        self->textures[0].group = -1;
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
        Pointer<CTexture> texture(self + 4424);
        int i = 1;
        while (turn(i < 196))
        {
            if (i == 196)
            {
                printf(0x298ea0 /* "Texture Over!!\n" */, a1);
                do
                {
                } while (turn(true));
            }
            if (!texture->name)
                break;
            i++;
            texture = Pointer<CTexture>(texture.address + 80);
        }
        CTextureManager_SearchTextureName(self, a1, -1);
        return texture.address;
    }

    // int CTextureManager::EnterTextureEX(int, char *, unsigned char *, ...): a texture entered at a given record: its
    // name, size, kind, pixels and palette, and its GS place.
    DC_FUNCTION(0x131b60, "EnterTextureEX__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli", void, CTextureManager_EnterTextureEX, (Pointer<CTextureBlock> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, uint64_t a13, int a14))
    {
        uint32_t n = a7;
        if (!*Pointer<uint8_t>(a2))
            return;
        Pointer<CTexture> texture(CTextureManager_SearchTexture(self, a2));
        if (!a3 || !a10)
            a9 = 0;
        int n2;
        if (a6 != 4)
        {
            if (a6 != 3)
            {
                if (a6 != 1)
                    return;
                n2 = 19;
            }
            else
                n2 = 1;
        }
        else
            n2 = 0;
        int i = 0;
        int i2 = 0;
        int n3 = a4;
        while (turn(n3 >= 2))
        {
            n3 = n3 >> 1;
            i++;
        }
        int n4 = 1;
        for (int i3 = 0; turn(i3 < i); i3++)
            n4 = n4 << 1;
        if (a4 != n4)
            i++;
        int n5 = a5;
        while (turn(n5 >= 2))
        {
            n5 = n5 >> 1;
            i2++;
        }
        int n6 = 1;
        for (int i3 = 0; turn(i3 < i2); i3++)
            n6 = n6 << 1;
        if (a5 != n6)
            i2++;
        uint64_t n7 = uint64_t(a4 >> 6);
        if (int64_t(n7) <= 0)
            n7 = 1;
        int n8 = 0;
        int n9 = 0;
        uint64_t n10 = uint64_t((a6 * (a4 * a5)) >> 8);
        int vramStart = Member(CTextureBlock, vramStart, a1 * 60 + self.address + 56);
        int vramEnd = Member(CTextureBlock, vramEnd, a1 * 60 + self.address + 60);
        Member(CTextureBlock, exEntered, a1 * 60 + self.address + 68) = 1;
        if (n2 == 19 || !n2 || n2 == 1)
        {
            n8 = vramEnd;
            if (!a3)
            {
                vramStart += int(uint32_t(n10));
                vramEnd = vramStart;
                if (n2 == 19)
                {
                    n9 = vramStart;
                    vramStart += 4;
                    vramEnd = vramStart;
                }
                else
                    n9 = 0;
            }
            else
            {
                texture->pixels = a3;
                vramEnd += int(uint32_t(n10));
                if (a9)
                {
                    texture->pixels1 = a10;
                    int n11 = int(uint32_t(n10)) >> 2;
                    texture->pixels2 = a11;
                    vramEnd = vramEnd + n11 + (n11 >> 2);
                }
                if (n2 == 19)
                {
                    n9 = vramEnd;
                    texture->palette = n;
                    vramEnd += 4;
                    n10 = (uint64_t(n9) << 37) | ((uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n2) << 20) | (uint64_t(n8) | (uint64_t(int(n7)) << 14)))) | 0x400000000) | 0x2000000000000000;
                    texture->tex0 = n10;
                }
                else
                {
                    texture->palette = 0;
                    n10 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n2) << 20) | (uint64_t(n8) | (uint64_t(int(n7)) << 14)))) | 0x400000000;
                    texture->tex0 = n10;
                }
            }
        }
        if (!a3)
        {
            n10 = 19;
            if (n2 != 19)
            {
                n8 = n8;
                n7 = (uint64_t(n2) << 20) | (uint64_t(n8) | (uint64_t(int(n7)) << 14));
                texture->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | n7) | 0x400000000;
            }
            else
            {
                n8 = n8;
                n7 = (uint64_t(n2) << 20) | (uint64_t(n8) | (uint64_t(int(n7)) << 14));
                texture->tex0 = (uint64_t(n9) << 37) | ((uint64_t(i2) << 30) | ((uint64_t(i) << 26) | n7) | 0x400000000) | 0x2000000000000000;
            }
        }
        int i3 = vramEnd & 31;
        if (vramEnd < 0 && i3)
            i3 -= 32;
        if (i3)
            vramEnd += 32 - i3;
        Member(CTextureBlock, vramStart, a1 * 60 + self.address + 56) = vramStart;
        Member(CTextureBlock, vramEnd, a1 * 60 + self.address + 60) = vramEnd;
        if (Pointer<CTextureManager>(self.address)->vramLimit < Member(CTextureBlock, vramEnd, a1 * 60 + self.address + 60))
        {
            printf(0x298ed0 /* "VRAM is not enough\n" */, n7, n8, n9, n10, vramStart, vramEnd, a1 * 60 + self.address + 56);
            printf(0x298ee8 /* "%s %d\n" */, a2, Member(CTextureBlock, vramEnd, a1 * 60 + self.address + 60));
            do
            {
            } while (turn(true));
        }
        strcpy(AddressOf(texture, name), a2);
        texture->width = a4;
        texture->height = a5;
        texture->kind = a6;
        texture->group = a1;
        texture->preSwizzled = a14;
        if (a6 > 0 && a9)
        {
            texture->tex1 = 0xffffff8800000368ull;
            if (a13)
                texture->tex1 = (((uint64_t(int(a13 >> 16) & 255) << 59) >> 62) << 19) | 872 | (uint64_t(int(a13 >> 32) & 65535 & 4095) << 32);
        }
        Pointer<CTextureManager>(self.address)->lastRecord = 195;
    }

    // int CTextureManager::EnterIMGFile(unsigned char *, int, int, int): the textures of a picture file (IMG) entered,
    // each by its header.
    DC_FUNCTION(0x132ba0, "EnterIMGFile__15CTextureManagerFPUciii", void, CTextureManager_EnterIMGFile, (int self, int a1, int a2, int a3, int a4))
    {
        Frame<0xe0> frame;
        Pointer<StackArgs> stackArgs(frame + 0x0);
        Pointer<uint32_t> values(frame + 0xd0);
        int n, n2, mipMapCount;
        if (!a1)
            return;
        int n3 = 0;
        if (!memcmp(a1, 0x298ef0 /* "IM2" */, 3))
            n3 = 1;
        int i = a1 + 16;
        int n4;
        for (int i2 = 0; turn(uint32_t(i2) < *Pointer<uint32_t>(a1 + 4)); i2++)
        {
            Pointer<Tim2Header> tim2Header(a1 + *Pointer<uint32_t>(i + 32));
            int imageWidth = tim2Header->imageWidth;
            int imageHeight = tim2Header->imageHeight;
            int imageType = tim2Header->imageType;
            if (imageType != 5)
            {
                n4 = 4;
                if (imageType != 4)
                {
                    if (imageType != 3)
                    {
                        n4 = 2;
                        if (imageType != 2)
                        {
                            if (imageType != 1)
                            {
                                i += 48;
                                goto L1;
                            }
                        }
                        else
                            n4 = 3;
                    }
                }
                else
                    n4 = 0;
            }
            else
                n4 = 1;
            n = 0;
            n2 = tim2Header.address + 16 + tim2Header->headerSize;
            if (n4 < 2)
                n = n2 + tim2Header->imageSize;
            copyBytes(values, 0x250b70, 16);
            mipMapCount = tim2Header->mipMapCount;
            if (mipMapCount >= 2)
            {
                int i3 = n2 + *Pointer<uint32_t>(tim2Header.address + 80);
                for (int i4 = 1; turn(i4 < mipMapCount); i4++)
                {
                    stackArgs.as<EnterIMGFileFrame>()->mipImages[i4] = i3;
                    i3 += int(*Pointer<uint32_t>(i4 * 4 + (tim2Header.address + 16) + 64));
                }
            }
            if (!a4)
            {
                if (a2 >= 0)
                {
                    stackArgs->arg9 = uint64_t(tim2Header->clutColors);
                    stackArgs->arg10 = uint64_t(a3);
                    stackArgs->arg11 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[1]);
                    stackArgs->arg12 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[2]);
                    stackArgs->arg13 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[3]);
                    stackArgs->arg14 = *Pointer<uint64_t>(tim2Header.address + 48);
                    stackArgs->arg15 = uint64_t(n3);
                    CTextureManager_EnterTexture(self, a2, i, n2, imageWidth, imageHeight, n4, n, stackArgs->arg9, stackArgs->arg10, int(stackArgs->arg11), int(stackArgs->arg12), int(stackArgs->arg13), stackArgs->arg14, stackArgs->arg15);
                }
                else
                {
                    stackArgs->arg9 = uint64_t(a3);
                    stackArgs->arg10 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[1]);
                    stackArgs->arg11 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[2]);
                    stackArgs->arg12 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[3]);
                    stackArgs->arg13 = *Pointer<uint64_t>(tim2Header.address + 48);
                    stackArgs->arg14 = uint64_t(n3);
                    CTextureManager_EnterFixTexture(self, i, n2, imageWidth, imageHeight, n4, n, tim2Header->clutColors, stackArgs->arg9, int(stackArgs->arg10), int(stackArgs->arg11), int(stackArgs->arg12), stackArgs->arg13, stackArgs->arg14);
                }
            }
            else if (a2 >= 0)
            {
                stackArgs->arg9 = uint64_t(tim2Header->clutColors);
                stackArgs->arg10 = uint64_t(a3);
                stackArgs->arg11 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[1]);
                stackArgs->arg12 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[2]);
                stackArgs->arg13 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[3]);
                stackArgs->arg14 = *Pointer<uint64_t>(tim2Header.address + 48);
                stackArgs->arg15 = uint64_t(n3);
                CTextureManager_EnterTextureEX(self, a2, i, n2, imageWidth, imageHeight, n4, n, stackArgs->arg9, stackArgs->arg10, int(stackArgs->arg11), int(stackArgs->arg12), int(stackArgs->arg13), stackArgs->arg14, stackArgs->arg15);
            }
            i += 48;
        L1:
            ;
        }
    }

    // void CTextureManager::BeginEnterTextureBlock(int): a block's textures begin (the record count kept).
    DC_FUNCTION(0x133580, "BeginEnterTextureBlock__15CTextureManagerFi", void, CTextureManager_BeginEnterTextureBlock, (Pointer<CTextureBlock> self, int a1))
    {
        if (a1 < 0)
            return;
        if (a1 >= 72)
            return;
        if (!Member(CTextureBlock, vramStart, a1 * 60 + self.address + 56))
            Member(CTextureBlock, vramStart, a1 * 60 + self.address + 56) = 6720;
        if (!Member(CTextureBlock, vramEnd, a1 * 60 + self.address + 60))
            Member(CTextureBlock, vramEnd, a1 * 60 + self.address + 60) = 6720;
        Member(CTextureBlock, pixelStart, a1 * 60 + self.address + 76) = Pointer<CTextureManager>(self.address)->bufBase + (Pointer<CTextureManager>(self.address)->bufUsed << 4);
        Member(CTextureBlock, pixelEnd, a1 * 60 + self.address + 80) = Pointer<CTextureManager>(self.address)->bufBase + (Pointer<CTextureManager>(self.address)->bufUsed << 4);
        Member(CTextureBlock, loaded, a1 * 60 + self.address + 64) = 0;
    }

    // void CTextureManager::EndEnterTextureBlock(int): a block's textures end (its count and size).
    DC_FUNCTION(0x133620, "EndEnterTextureBlock__15CTextureManagerFi", void, CTextureManager_EndEnterTextureBlock, (Pointer<CTextureBlock> self, int a1))
    {
        if (a1 < 0)
            return;
        if (a1 >= 72)
            return;
        Member(CTextureBlock, pixelEnd, a1 * 60 + self.address + 80) = Pointer<CTextureManager>(self.address)->bufBase + (Pointer<CTextureManager>(self.address)->bufUsed << 4);
        if (Member(CTextureBlock, pixelEnd, a1 * 60 + self.address + 80) == Member(CTextureBlock, pixelStart, a1 * 60 + self.address + 76))
        {
            Member(CTextureBlock, pixelStart, a1 * 60 + self.address + 76) = 0;
            Member(CTextureBlock, pixelEnd, a1 * 60 + self.address + 80) = 0;
        }
        int bufUsed = Pointer<CTextureManager>(self.address)->bufUsed;
        if (Pointer<CTextureManager>(self.address)->bufSize < bufUsed)
        {
            printf(0x298eb0 /* "texture buffer over!!\n" */, bufUsed, a1 * 60 + self.address + 76, a1 * 60, a1 * 60 + self.address + 80);
            do
            {
            } while (turn(true));
        }
        int fixVramTop = Pointer<CTextureManager>(self.address)->fixVramTop;
        if (fixVramTop >= Member(CTextureBlock, vramEnd, a1 * 60 + self.address + 60))
            return;
        printf(0x298f00 /* "fix texture over!!\n" */, fixVramTop, a1 * 60 + self.address + 76, a1 * 60, a1 * 60 + self.address + 80);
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
        for (int i = 0; turn(i < 196); i++)
        {
            if (n < 0 || Pointer<CTexture>(i * 80 + self + 4344)->group == n)
                CTexture_Initialize(self + i * 80 + 4344);
        }
        return 1;
    }

    // void CTextureManager::CleanUpBuffer(): the buffer packed, the blocks after a deleted one moved down.
    DC_FUNCTION(0x1337f0, "CleanUpBuffer__15CTextureManagerFv", int, CTextureManager_CleanUpBuffer, (Pointer<CTextureManager> self))
    {
        Frame<0x240> frame;
        Pointer<CleanUpBufferFrame> cleanUpBufferFrame(frame + 0x0);
        for (int i = 0; turn(i < 72); i++)
        {
            cleanUpBufferFrame->starts[i] = self->blocks[i].pixelStart;
            cleanUpBufferFrame->blocks[i] = i;
        }
        for (int i = 0; turn(i < 71); i++)
        {
            for (int i2 = i + 1; turn(i2 < 72); i2++)
            {
                int starts = cleanUpBufferFrame->starts[i];
                int starts2 = cleanUpBufferFrame->starts[i2];
                if (uint32_t(starts2) < uint32_t(starts))
                {
                    int blocks = cleanUpBufferFrame->blocks[i];
                    cleanUpBufferFrame->starts[i] = starts2;
                    cleanUpBufferFrame->blocks[i] = cleanUpBufferFrame->blocks[i2];
                    cleanUpBufferFrame->starts[i2] = starts;
                    cleanUpBufferFrame->blocks[i2] = blocks;
                }
            }
        }
        self->bufUsed = 0;
        for (int i = 0; turn(i < 72); i++)
        {
            int blocks = cleanUpBufferFrame->blocks[i];
            if (blocks > 0)
            {
                int starts = cleanUpBufferFrame->starts[i];
                if (starts)
                {
                    int n = int(self->blocks[blocks].pixelEnd - self->blocks[blocks].pixelStart) >> 4;
                    int i2 = self->bufBase + (self->bufUsed << 4);
                    int n2 = ((starts - i2) >> 4) << 4;
                    self->blocks[blocks].pixelStart = i2;
                    self->blocks[blocks].pixelEnd = i2 + (n << 4);
                    for (int i3 = 0; turn(i3 < n); i3++)
                    {
                        *Pointer<Quad>(i2) = *Pointer<Quad>(starts);
                        starts += 16;
                        i2 += 16;
                    }
                    for (int i3 = 0; turn(i3 < 196 && n2); i3++)
                    {
                        if (self->textures[i3].group == blocks)
                        {
                            for (int i4 = 0; turn(i4 < 4); i4++)
                            {
                                if (*Pointer<uint32_t>(i4 * 4 + (self.address + i3 * 80 + 4344) + 56))
                                    *Pointer<uint32_t>(i4 * 4 + (self.address + i3 * 80 + 4344) + 56) -= n2;
                            }
                            int palette = self->textures[i3].palette;
                            if (palette)
                                self->textures[i3].palette = palette - n2;
                        }
                    }
                    self->bufUsed += n;
                    int i3 = n & 7;
                    if (n < 0 && i3)
                        i3 -= 8;
                    if (i3)
                        self->bufUsed += 8 - i3;
                }
            }
        }
        return 1;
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
        Pointer<LoadTextureBlockEXFrame> loadTextureBlockEXFrame(frame + 0x0);
        Pointer<char> text(frame + 0xb0);
        for (int i = 0; turn(i < 72); i++)
        {
            if (a1 < 0 || a1 == i)
            {
                Pointer<TextureFileEntry> textureFileEntry(a2);
                int n = 0;
                do
                {
                    int name2 = textureFileEntry->name;
                    if (!name2 || !*Pointer<uint8_t>(name2))
                        break;
                    if (textureFileEntry->slot == i)
                    {
                        if (!n)
                            CTextureManager_BeginEnterTextureBlock(self, i);
                        n = 1;
                        loadTextureBlockEXFrame->dummyWidth = 32;
                        loadTextureBlockEXFrame->dummyHeight = 32;
                        loadTextureBlockEXFrame->dummyKind = 4;
                        if (GetDummyInfo(textureFileEntry->name, text, AddressOf(loadTextureBlockEXFrame, dummyWidth), AddressOf(loadTextureBlockEXFrame, dummyHeight), AddressOf(loadTextureBlockEXFrame, dummyKind)))
                            CTextureManager_EnterTextureEX(TexManager, textureFileEntry->slot, text, 0, loadTextureBlockEXFrame->dummyWidth, loadTextureBlockEXFrame->dummyHeight, loadTextureBlockEXFrame->dummyKind, 0, 0, 0, 0, 0, 0, 0, 0);
                        else
                            CTextureManager_EnterIMGFile(self, textureFileEntry->name, textureFileEntry->slot, textureFileEntry->value, 1);
                    }
                    textureFileEntry = Pointer<TextureFileEntry>(textureFileEntry.address + 12);
                } while (turn(true));
                if (n)
                    CTextureManager_EndEnterTextureBlock(self, i);
            }
        }
        return 0;
    }

    // int CTextureManager::LoadTextureBlock(int, LOADTEXTURE_INFO *, unsigned int *): a block loaded from a list of
    // files.
    DC_FUNCTION(0x133d60, "LoadTextureBlock__15CTextureManagerFiP16LOADTEXTURE_INFOPUi", void, CTextureManager_LoadTextureBlock3, (int self, int a1, int a2, int a3))
    {
        Frame<0xf0> frame;
        Pointer<LoadTextureBlockFrame> loadTextureBlockFrame(frame + 0x0);
        Pointer<char> text(frame + 0xc0);
        for (int i = 0; turn(i < 72); i++)
        {
            if (a1 < 0 || a1 == i)
            {
                Pointer<TextureFileEntry> textureFileEntry(a2);
                int n = 0;
                do
                {
                    int name2 = textureFileEntry->name;
                    if (!name2 || !*Pointer<uint8_t>(name2))
                        break;
                    if (textureFileEntry->slot == i)
                    {
                        if (!n)
                            CTextureManager_BeginEnterTextureBlock(self, i);
                        n = 1;
                        loadTextureBlockFrame->dummyWidth = 32;
                        loadTextureBlockFrame->dummyHeight = 32;
                        loadTextureBlockFrame->dummyKind = 4;
                        if (GetDummyInfo(textureFileEntry->name, text, AddressOf(loadTextureBlockFrame, dummyWidth), AddressOf(loadTextureBlockFrame, dummyHeight), AddressOf(loadTextureBlockFrame, dummyKind)))
                            CTextureManager_EnterTexture(TexManager, textureFileEntry->slot, text, 0, loadTextureBlockFrame->dummyWidth, loadTextureBlockFrame->dummyHeight, loadTextureBlockFrame->dummyKind, 0, 0, 0, 0, 0, 0, 0, 0);
                        else if (LoadFile2(textureFileEntry->name, a3, 0, 0))
                            CTextureManager_EnterIMGFile(self, a3, textureFileEntry->slot, textureFileEntry->value, 0);
                    }
                    textureFileEntry = Pointer<TextureFileEntry>(textureFileEntry.address + 12);
                } while (turn(true));
                if (n)
                    CTextureManager_EndEnterTextureBlock(self, i);
            }
        }
    }

    // int CTextureManager::LoadTextureBlock(int, LOADTEXTURE_INFO2 *): a block loaded from a list of files.
    DC_FUNCTION(0x133f20, "LoadTextureBlock__15CTextureManagerFiP17LOADTEXTURE_INFO2", int, CTextureManager_LoadTextureBlock2, (int self, int a1, int a2))
    {
        Frame<0xe0> frame;
        Pointer<LoadTextureBlock2Frame> loadTextureBlock2Frame(frame + 0x0);
        Pointer<char> text(frame + 0xb0);
        for (int i = 0; turn(i < 72); i++)
        {
            if (a1 < 0 || a1 == i)
            {
                Pointer<TextureFileEntry> textureFileEntry(a2);
                int n = 0;
                do
                {
                    int name2 = textureFileEntry->name;
                    if (!name2 || !*Pointer<uint8_t>(name2))
                        break;
                    if (textureFileEntry->slot == i)
                    {
                        if (!n)
                            CTextureManager_BeginEnterTextureBlock(self, i);
                        n = 1;
                        loadTextureBlock2Frame->dummyWidth = 32;
                        loadTextureBlock2Frame->dummyHeight = 32;
                        loadTextureBlock2Frame->dummyKind = 4;
                        if (GetDummyInfo(textureFileEntry->name, text, AddressOf(loadTextureBlock2Frame, dummyWidth), AddressOf(loadTextureBlock2Frame, dummyHeight), AddressOf(loadTextureBlock2Frame, dummyKind)))
                            CTextureManager_EnterTexture(TexManager, textureFileEntry->slot, text, 0, loadTextureBlock2Frame->dummyWidth, loadTextureBlock2Frame->dummyHeight, loadTextureBlock2Frame->dummyKind, 0, 0, 0, 0, 0, 0, 0, 0);
                        else
                            CTextureManager_EnterIMGFile(self, textureFileEntry->name, textureFileEntry->slot, textureFileEntry->value, 0);
                    }
                    textureFileEntry = Pointer<TextureFileEntry>(textureFileEntry.address + 12);
                } while (turn(true));
                if (n)
                    CTextureManager_EndEnterTextureBlock(self, i);
            }
        }
        return 0;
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
        self->textureId = uint16_t(a1->group);
        self->width = uint16_t(a1->width);
        self->height = uint16_t(a1->height);
        self->kind = uint16_t(a1->kind);
        self->tex0 = a1->tex0;
        self->mipTbp1 = a1->tex1;
    }

    // void CTextureManager::CleanUpTextureList(): the texture records packed (the cleared ones taken out).
    DC_FUNCTION(0x133a60, "CleanUpTextureList__15CTextureManagerFv", int, CTextureManager_CleanUpTextureList, (int self))
    {
        for (int i = 1; turn(i < 195); i++)
        {
            int i2 = self + i * 80 + 4344;
            if (!Member(CTexture, name, uint32_t(self + i * 80 + 4352)))
            {
                for (int i3 = i + 1; turn(i3 < 196); i3++)
                {
                    int n = self + i3 * 80 + 4344;
                    if (Member(CTexture, name, uint32_t(self + i3 * 80 + 4352)))
                    {
                        int i4 = 5;
                        int i5 = n;
                        do
                        {
                            uint64_t n2 = *Pointer<uint64_t>(i5);
                            uint64_t n3 = *Pointer<uint64_t>(i5 + 8);
                            i5 += 16;
                            i4--;
                            *Pointer<uint64_t>(i2) = n2;
                            *Pointer<uint64_t>(i2 + 8) = n3;
                            i2 += 16;
                        } while (turn(i4 > 0));
                        CTexture_Initialize(n);
                        break;
                    }
                }
            }
        }
        return 1;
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
        Pointer<char> text(frame + 0x90);
        Pointer<char> text2(frame + 0xb8);
        Pointer<char> text3(frame + 0xc0);
        Pointer<char> text4(frame + 0xc8);
        if (int8_t(*Pointer<uint8_t>(a0)) != 35)
            return 0;
        int n = a0 + 1;
        int atoi2 = 32;
        int atoi3 = 32;
        int atoi4 = 4;
        copyBytes(text, 0x250b80, 32);
        int str = GetStr(n, text);
        if (str < 2)
            text[0] = 0;
        int n2 = n + str;
        int str2 = GetStr(n2, text2);
        int n3 = n2 + str2;
        if (str2 >= 2)
            atoi2 = atoi(text2);
        int str3 = GetStr(n3, text3);
        int n4 = n3 + str3;
        if (str3 >= 2)
            atoi3 = atoi(text3);
        if (GetStr(n4, text4) >= 2)
            atoi4 = atoi(text4);
        strcpy(a1, text);
        *Pointer<uint32_t>(a2) = atoi2;
        *Pointer<uint32_t>(a3) = atoi3;
        *Pointer<uint32_t>(a4) = atoi4;
        return 1;
    }

    // PageConv8to32(int, int, unsigned char *, unsigned char *): it calls memset, memcpy, BlockConv8to32.
    DC_FUNCTION(0x134270, "PageConv8to32__FiiPUcPUc", void, PageConv8to32, (int a0, int a1, int a2, int a3))
    {
        Frame<0x3b0> frame;
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<uint32_t> values2(frame + 0xb0);
        Pointer<uint32_t> values3(frame + 0x130);
        Pointer<char> text(frame + 0x1b0);
        Pointer<char> text2(frame + 0x2b0);
        int i = 0;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            for (int i3 = 0; turn(i3 < 8); i3++)
            {
                int n = (block_table32[i] << 2) + values.address;
                *Pointer<uint32_t>(n + 176) = i3;
                *Pointer<uint32_t>(n + 304) = i2;
                i++;
            }
        }
        int n = a0 >> 4;
        values[40] = a1 >> 4;
        memset(text, 0, 256);
        memset(text2, 0, 256);
        for (int i2 = 0; turn(i2 < int(values[40])); i2++)
        {
            for (int i3 = 0; turn(i3 < n); i3++)
            {
                int i4 = text.address;
                int i5 = a2 + (i2 << 11) + (i3 << 4);
                int n2 = block_table8[i3 + i2 * n];
                for (int i6 = 0; turn(i6 < 16); i6++)
                {
                    memcpy(i4, i5, 16);
                    i4 += 16;
                    i5 += 128;
                }
                BlockConv8to32(text, text2);
                int i6 = text2.address;
                int i7 = a3 + (values3[n2] << 11) + (values2[n2] << 5);
                for (int i8 = 0; turn(i8 < 8); i8++)
                {
                    memcpy(i7, i6, 32);
                    i6 += 32;
                    i7 += 256;
                }
            }
        }
    }

    // BlockConv8to32(unsigned char *, unsigned char *): a leaf (no calls).
    DC_FUNCTION(0x134490, "BlockConv8to32__FPUcPUc", void, BlockConv8to32, (int a0, int a1))
    {
        int i = 0;
        for (int i2 = 0; turn(uint32_t(i2) < 4); i2++)
        {
            int i3 = (i2 & 1) << 6;
            for (int i4 = 0; turn(uint32_t(i4) < 16); i4++)
            {
                for (int i5 = 0; turn(uint32_t(i5) < 4); i5++)
                {
                    int n = (lut + i3 * 4).address;
                    i3++;
                    *Pointer<uint8_t>(a1 + i) = *Pointer<uint8_t>(a0 + *Pointer<uint32_t>(n));
                    i++;
                }
            }
            a0 += 64;
        }
    }

    // Conv8to32(int, int, unsigned char *, unsigned char *): it calls memset, memcpy, PageConv8to32.
    DC_FUNCTION(0x134530, "Conv8to32__FiiPUcPUc", int, Conv8to32, (int a0, int a1, int a2, int a3))
    {
        Frame<0x40d0> frame;
        Pointer<char> text(frame + 0xd0);
        Pointer<char> text2(frame + 0x20d0);
        int n = a0;
        int n2 = a1;
        uint32_t n3 = a2;
        uint32_t n4 = a3;
        memset(text, 0, 8192);
        memset(text2, 0, 8192);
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
        for (int i = 0; turn(i < int(n6)); i++)
        {
            for (int i2 = 0; turn(i2 < n5); i2++)
            {
                int i3 = n3 + i * (n5 * (n << 6)) + n * i2;
                int i4 = text.address;
                for (int i5 = 0; turn(i5 < n2); i5++)
                {
                    memcpy(i4, i3, n);
                    i3 += n * n5;
                    i4 += 128;
                }
                PageConv8to32(128, 64, text, text2);
                int i5 = n4 + i * (n5 * (n7 * n8)) + n7 * i2;
                int i6 = text2.address;
                for (int i7 = 0; turn(i7 < int(n8)); i7++)
                {
                    memcpy(i5, i6, n7);
                    i5 += n7 * n5;
                    i6 += 256;
                }
            }
        }
        return 0;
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
        Pointer<FVector> vector(frame + 0x60);
        if (!a0)
            return;
        if (a0->kind <= 0)
            return;
        int frame2 = a0->frame;
        if (!frame2)
            return;
        CFrame_GetWorldPosition(frame2, vector, AddressOf(a0, gap024[12]));
        Float scaleX = a0->scaleX;
        Float f2 = scaleX;
        int kind = a0->kind;
        if (kind == 4)
        {
            if (!a2)
                return;
            EffectSmoke(a2, vector, scaleX, 13);
            return;
        }
        if (kind != 3 && kind != 2 && kind != 1)
        {
            if (kind != 6)
                return;
            setbilinear(1);
            CCandleEffect_SetPosition(Candle, vector);
            CCandleEffect_SetScale(Candle, a0->scaleX, a0->scaleY);
            CCandleEffect_Draw(Candle);
            f2 *= 0.1f;
            vector->y -= 4.0f;
            if (a0->word60 > 0.0f)
                return;
        }
        Float f3 = 0.1f * vector->z;
        Float f4 = 0.1f * vector->y;
        editFire().posX = 10.0f * (0.1f * vector->x);
        editFire().posY = 10.0f * f4;
        editFire().posZ = 10.0f * f3;
        editFire().posW = 1.0f;
        vector->w = 1.0f;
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
        CFireOmni_DrawFire(Fire, 1, 1, a1, vector, f2, n, 15.0f);
    }

    // CTextureManager::SearchTextureName(char *, int): a leaf (no calls).
    DC_FUNCTION(0x131180, "SearchTextureName__15CTextureManagerFPci", int, CTextureManager_SearchTextureName, (Pointer<CTextureManager> self, int a1, int a2))
    {
        int lastRecord = self->lastRecord;
        Pointer<CTexture> texture = AddressOf(self, textures[lastRecord]);
        int n;
        while (turn(lastRecord >= 0))
        {
            if (texture->name && (a2 < 0 || a2 == texture->group))
            {
                int i = a1;
                int i2 = int(AddressOf(texture, name).address);
                for (;;)
                {
                    n = int8_t(*Pointer<uint8_t>(i));
                    if (!n)
                        break;
                    int n2 = int8_t(*Pointer<uint8_t>(i2));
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
        return -1;
    }

    // MGDrawShadowFast(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST, sceVif1PkCall,
    // MGDraw.
    DC_FUNCTION(0x1303b0, "MGDrawShadowFast__FP6CFramePfPf", void, MGDrawShadowFast, (int a0, int a1, int a2))
    {
        if (!a0)
            return;
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[0]), a1);
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[16]), a2);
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
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[0]), a1);
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[16]), a2);
        mgRenderInfo().drawMode = 1;
        MGDraw(a0);
        mgRenderInfo().drawMode = 0;
    }

    // MGDrawShadow(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST, sceVif1PkCall,
    // sceVu0CopyMatrix, MGDraw.
    DC_FUNCTION(0x1305f0, "MGDrawShadow__FP6CFramePfPf", void, MGDrawShadow, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        Pointer<FMatrix> matrix(frame + 0x30);
        Pointer<FMatrix> matrix2(frame + 0x70);
        if (!a0)
            return;
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[0]), a1);
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[16]), a2);
        mgRenderInfo().drawMode = 2;
        sceVu0CopyMatrix(matrix, AddressOf(g_mgRenderInfo, gap230[0]));
        sceVu0CopyMatrix(matrix2, AddressOf(g_mgRenderInfo, screen00));
        MGDraw(a0);
        sceVu0CopyMatrix(AddressOf(g_mgRenderInfo, gap230[0]), matrix);
        sceVu0CopyMatrix(AddressOf(g_mgRenderInfo, screen00), matrix2);
        mgRenderInfo().drawMode = 0;
    }

    // MGDrawShade(CFrame *): it calls MGSetGsZBUF, MGSetGsTEST, MGSetGsALPHA, MGDraw.
    DC_FUNCTION(0x130760, "MGDrawShade__FP6CFrame", void, MGDrawShade, (int a0))
    {
        Frame<0x40> frame;
        Pointer<GsZbufFields> gsZbufFields(frame + 0x28);
        Pointer<uint8_t> bytes(frame + 0x28);
        Pointer<GsTestFields> gsTestFields(frame + 0x30);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x38);
        if (!a0)
            return;
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(bytes);
        gsTestFields->alphaTest &= -2;
        gsTestFields->alphaFail &= -65;
        MGSetGsTEST(gsTestFields);
        gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend = (gsAlphaFields->blend & -49) | 32;
        gsAlphaFields->blend &= -193;
        MGSetGsALPHA(gsAlphaFields);
        mgRenderInfo().drawMode = 8;
        MGDraw(a0);
        mgRenderInfo().drawMode = 0;
    }

    // SetTextureInfo(CTexture *, char *, TM2_head *): it calls strcpy.
    DC_FUNCTION(0x134760, "SetTextureInfo__FP8CTexturePcP8TM2_head", void, SetTextureInfo, (Pointer<CTexture> a0, int a1, Pointer<Tim2Header> a2))
    {
        Frame<0x90> frame;
        Pointer<SetTextureInfoFrame> setTextureInfoFrame(frame + 0x0);
        int imageWidth = a2->imageWidth;
        int imageHeight = a2->imageHeight;
        int n = 0;
        int imageType = a2->imageType;
        int n2 = 0;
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
                            n = 2;
                            n2 = 2;
                        }
                    }
                    else
                    {
                        n = 1;
                        n2 = 3;
                    }
                }
                else
                    n2 = 4;
            }
            else
            {
                n = 20;
                n2 = 0;
            }
        }
        else
        {
            n = 19;
            n2 = 1;
        }
        int n3 = 0;
        int n4 = a2.address + 16 + a2->headerSize;
        if (n2 < 2)
            n3 = n4 + a2->imageSize;
        copyBytes(AddressOf(setTextureInfoFrame, mipPixels[0]), 0x250ea0, 16);
        int mipMapCount = a2->mipMapCount;
        if (mipMapCount >= 2)
        {
            int i = n4 + *Pointer<uint32_t>(a2.address + 80);
            for (int i2 = 1; turn(i2 < mipMapCount); i2++)
            {
                setTextureInfoFrame->mipPixels[i2] = i;
                i += int(*Pointer<uint32_t>(i2 * 4 + (a2.address + 16) + 64));
            }
        }
        strcpy(AddressOf(a0, name), a1);
        a0->width = imageWidth;
        a0->height = imageHeight;
        a0->kind = n2;
        a0->pixels = n4;
        for (int i = 1; turn(i < 4); i++)
            *Pointer<uint32_t>(i * 4 + a0.address + 56) = setTextureInfoFrame->mipPixels[i];
        a0->palette = n3;
        int i = 0;
        int i2 = 0;
        int n5 = imageWidth;
        while (turn(n5 >= 2))
        {
            n5 = n5 >> 1;
            i++;
        }
        int n6 = 1;
        for (int i3 = 0; turn(i3 < i); i3++)
            n6 = n6 << 1;
        if (imageWidth != n6)
            i++;
        int n7 = imageHeight;
        while (turn(n7 >= 2))
        {
            n7 = n7 >> 1;
            i2++;
        }
        int n8 = 1;
        for (int i3 = 0; turn(i3 < i2); i3++)
            n8 = n8 << 1;
        if (imageHeight != n8)
            i2++;
        int n9 = imageWidth >> 6;
        if (n9 <= 0)
            n9 = 1;
        if (a0->kind >= 2)
        {
            a0->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n9) << 14) | (uint64_t(n) << 20))) | 0x400000000;
            return;
        }
        a0->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n9) << 14) | (uint64_t(n) << 20))) | 0x2000000400000000;
    }

    // MGMoveFrameBuffImage(sceGsTex0 *, int, int, int): it calls MGGetFBuffTex, MGGetFBuffBackTex, MGMoveImage.
    DC_FUNCTION(0x12f970, "MGMoveFrameBuffImage__FP9sceGsTex0iii", void, MGMoveFrameBuffImage, (int a0, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x40);
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x48);
        Pointer<IntRect> intRect(frame + 0x50);
        MGGetFBuffTex(gsTex0Reg);
        MGGetFBuffBackTex(gsTex0Reg2);
        for (int i = 0; turn(i < 224); i++)
        {
            *intRect = {0, i, 640, 1};
            int n = i << 1;
            MGMoveImage((!*VSyncField << 3) + bytes.address + 64, intRect, a0, 0, n, 0);
            MGMoveImage((*VSyncField << 3) + bytes.address + 64, Rect(0, i, 640, 1), a0, 0, n + 1, 0);
        }
    }
    DC_REPLACED(0x12f970);

    // MGFillBox(const CRect<i> &, unsigned char, unsigned char, unsigned char, unsigned char): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12fa70, "MGFillBox__FRC8CRect<i>UcUcUcUc", int, MGFillBox, (Pointer<IntRect> a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x80> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x68);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x70);
        Pointer<uint64_t> values(frame + 0x70);
        Pointer<Float> value(frame + 0x7c);
        *value = 1.0f;
        sceVif1PkCnt(*g_Vif1Packet, 0);
        sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
        sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(*g_Vif1Packet, 20, 1);
        sceVif1PkAddGsAD(*g_Vif1Packet, 0, 326);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -2) | 1;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, values[0]);
        sceVif1PkAddGsAD(*g_Vif1Packet, 1, (uint64_t(value->bits) << 32) | ((uint64_t(a4 & 255) << 24) | ((uint64_t(a3 & 255) << 16) | (uint64_t(a1 & 255) | (uint64_t(a2 & 255) << 8)))));
        sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(a0->x + 27648) | (uint64_t(a0->y + 30976) << 16));
        sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(a0->x + 27648 + a0->w) | (uint64_t(a0->y + 30976 + a0->h) << 16));
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(*g_Vif1Packet);
        return sceVif1PkCloseDirectCode(*g_Vif1Packet);
    }
    DC_REPLACED(0x12fa70);

    // MGClearZBuffer(int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12fd30, "MGClearZBuffer__Fi", void, MGClearZBuffer, (int a0))
    {
        Frame<0x40> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x28);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x30);
        Pointer<uint64_t> values(frame + 0x30);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x38);
        sceVif1PkCnt(*g_Vif1Packet, 0);
        sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
        sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(*g_Vif1Packet, 20, 1);
        sceVif1PkAddGsAD(*g_Vif1Packet, 0, 324);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        gsTestFields->alphaFail &= -65;
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask &= -2;
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, values[0]);
        copyBytes(gsAlphaFields, mgAlpha, 8);
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend = (gsAlphaFields->blend & -49) | 32;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        sceVif1PkAddGsAD(*g_Vif1Packet, 66, *gsAlphaFields.as<uint64_t>());
        sceVif1PkAddGsAD(*g_Vif1Packet, 1, 0x80808080);
        uint64_t n = uint64_t(a0) << 32;
        sceVif1PkAddGsAD(*g_Vif1Packet, 4, n | 0x79006c00);
        sceVif1PkAddGsAD(*g_Vif1Packet, 4, n | 0x79009400);
        sceVif1PkAddGsAD(*g_Vif1Packet, 4, n | 0x87006c00);
        sceVif1PkAddGsAD(*g_Vif1Packet, 4, n | 0x87009400);
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, *mgZBuffer);
        sceVif1PkAddGsAD(*g_Vif1Packet, 66, *mgAlpha);
        sceVif1PkCloseGifTag(*g_Vif1Packet);
        sceVif1PkCloseDirectCode(*g_Vif1Packet);
    }
    DC_REPLACED(0x12fd30);

    // MGClearScreen(unsigned char, unsigned char, unsigned char, unsigned char): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x130000, "MGClearScreen__FUcUcUcUc", int, MGClearScreen, (int a0, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        Pointer<GsTestFields> gsTestFields(frame + 0x58);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x60);
        Pointer<uint64_t> values(frame + 0x60);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x68);
        sceVif1PkCnt(*g_Vif1Packet, 0);
        sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
        sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkCloseGifTag(*g_Vif1Packet);
        sceVif1PkCloseDirectCode(*g_Vif1Packet);
        sceVif1PkCnt(*g_Vif1Packet, 0);
        sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
        sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        gsTestFields->alphaFail &= -65;
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *gsTestFields.as<uint64_t>());
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask &= -2;
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, values[0]);
        copyBytes(gsAlphaFields, mgAlpha, 8);
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend = (gsAlphaFields->blend & -49) | 32;
        gsAlphaFields->blend &= -193;
        sceVif1PkAddGsAD(*g_Vif1Packet, 66, *gsAlphaFields.as<uint64_t>());
        sceVif1PkAddGsAD(*g_Vif1Packet, 20, 1);
        sceVif1PkAddGsAD(*g_Vif1Packet, 0, 326);
        sceVif1PkAddGsAD(*g_Vif1Packet, 1, (uint64_t(a3 & 255) << 24) | ((uint64_t(a2 & 255) << 16) | (uint64_t(a0 & 255) | (uint64_t(a1 & 255) << 8))));
        for (int i = 0; turn(i < 10240); i += 256)
        {
            sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t((i + 27648) | 0x79000000));
            sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(i + 27904) | 0x87000000);
        }
        sceVif1PkAddGsAD(*g_Vif1Packet, 63, 0);
        sceVif1PkCloseGifTag(*g_Vif1Packet);
        sceVif1PkCloseDirectCode(*g_Vif1Packet);
        sceVif1PkCnt(*g_Vif1Packet, 0);
        sceVif1PkOpenDirectCode(*g_Vif1Packet, 0);
        sceVif1PkOpenGifTag(*g_Vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, *mgZBuffer);
        sceVif1PkAddGsAD(*g_Vif1Packet, 66, *mgAlpha);
        sceVif1PkCloseGifTag(*g_Vif1Packet);
        return sceVif1PkCloseDirectCode(*g_Vif1Packet);
    }
    DC_REPLACED(0x130000);

    // MGBeginDrawShadow(sceGsTex0): it calls GetVif1Packet, MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x1308a0, "MGBeginDrawShadow__F9sceGsTex0", void, MGBeginDrawShadow, (int a0))
    {
        Frame<0x50> frame;
        Pointer<uint16_t> values(frame + 0x38);
        Pointer<GsTestFields> gsTestFields(frame + 0x40);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x48);
        Pointer<uint64_t> values2(frame + 0x48);
        *Pointer<uint64_t>(values.address) = uint64_t(a0);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -2) | 1;
        *gsTestFields.as<uint16_t>() &= -4081;
        gsTestFields->alphaTest = (gsTestFields->alphaTest & -15) | 2;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        copyBytes(values2, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        values[1] = (values[1] & -1009) | 16;
        int vif1Packet = GetVif1Packet();
        MGGetFBuffTex(Shadow_SaveFrameBuff);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(values[1]) << 54) >> 58) << 24) | (uint64_t((values[0] & 16383) >> 5) | (((*Pointer<uint64_t>(values.address) << 44) >> 58) << 16)));
        sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkAddGsAD(*g_Vif1Packet, 71, *gsTestFields.as<uint64_t>());
        sceVif1PkAddGsAD(*g_Vif1Packet, 78, values2[0]);
        sceVif1PkAddGsAD(*g_Vif1Packet, 20, 1);
        sceVif1PkAddGsAD(*g_Vif1Packet, 0, 326);
        sceVif1PkAddGsAD(*g_Vif1Packet, 1, 0x80000000);
        sceVif1PkAddGsAD(vif1Packet, 4, 0x79006c00);
        sceVif1PkAddGsAD(vif1Packet, 4, 0x86ff93ff);
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
        *Shadow_WorkTex = *Pointer<uint64_t>(values.address);
    }
    DC_REPLACED(0x1308a0);

    // MGEndDrawShadow(unsigned char): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x130b30, "MGEndDrawShadow__FUc", void, MGEndDrawShadow, (int a0))
    {
        Frame<0x60> frame;
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x38);
        Pointer<GsTestFields> gsTestFields(frame + 0x40);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x48);
        Pointer<uint64_t> values(frame + 0x48);
        Pointer<uint8_t> bytes(frame + 0x50);
        int vif1Packet = GetVif1Packet();
        copyBytes(gsAlphaFields, mgAlpha, 8);
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 4;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        gsAlphaFields->fix = 64;
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        gsTestFields->alphaFail &= -65;
        gsTestFields->alphaFail = (gsTestFields->alphaFail & -129) | 128;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        copyBytes(values, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        copyBytes(bytes, mgTexa, 8);
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(*Pointer<uint16_t>(0x2a2462)) << 54) >> 58) << 24) | (uint64_t((*Shadow_SaveFrameBuff.as<uint16_t>() & 16383) >> 5) | (((*Shadow_SaveFrameBuff << 44) >> 58) << 16)));
        bytes[1] = (bytes[1] & -129) | 128;
        bytes[0] = a0;
        *Pointer<uint32_t>(frame + 0x5c) = 0x3f800000;
        sceVif1PkAddGsAD(vif1Packet, 59, *Pointer<uint64_t>(bytes.address));
        sceVif1PkAddGsAD(vif1Packet, 66, *gsAlphaFields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 78, values[0]);
        sceVif1PkAddGsAD(vif1Packet, 20, 1);
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(*Pointer<uint32_t>(frame + 0x5c)) << 32) | 0x80808080);
        sceVif1PkAddGsAD(vif1Packet, 6, *Shadow_WorkTex);
        sceVif1PkAddGsAD(vif1Packet, 3, 0);
        sceVif1PkAddGsAD(vif1Packet, 4, 0x79006c00);
        sceVif1PkAddGsAD(vif1Packet, 3, 0xe002800);
        sceVif1PkAddGsAD(vif1Packet, 4, 0x86ff93ff);
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x130b30);

    // CTextureManager::EnterFixTexture(char *, unsigned char *, int, int, int, unsigned char *, int, int, unsigned char
    // *, unsigned char *, unsigned char *, unsigned long, int): it calls CTextureManager::SearchTexture, sceGifPkInit,
    // sceDmaGetChan, sceGifPkReset, sceGifPkRefLoadImage, sceGifPkCnt, sceGifPkOpenGifTag, sceGifPkAddGsAD and others.
    DC_FUNCTION(0x1320e0, "EnterFixTexture__15CTextureManagerFPcPUciiiPUciiPUcPUcPUcUli", void, CTextureManager_EnterFixTexture, (Pointer<CTextureManager> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, uint64_t a12, int a13))
    {
        Frame<0x190> frame;
        Pointer<EnterFixTextureFrame> enterFixTextureFrame(frame + 0x0);
        uint32_t n = a1;
        uint32_t n2 = a2;
        uint32_t n3 = a3;
        uint32_t n4 = a4;
        uint32_t n5 = a6;
        if (!*Pointer<uint8_t>(a1))
            return;
        Pointer<CTexture> texture(CTextureManager_SearchTexture(self, a1));
        if (!n2 || !a9)
            a8 = 0;
        int n6;
        if (a5 != 4)
        {
            if (a5 != 3)
            {
                if (a5 != 1)
                    return;
                n6 = 19;
            }
            else
                n6 = 1;
        }
        else
            n6 = 0;
        int i = 0;
        int i2 = 0;
        int n7 = n3;
        while (turn(n7 >= 2))
        {
            n7 = n7 >> 1;
            i++;
        }
        int n8 = 1;
        for (int i3 = 0; turn(i3 < i); i3++)
            n8 = n8 << 1;
        if (n3 != n8)
            i++;
        int n9 = n4;
        while (turn(n9 >= 2))
        {
            n9 = n9 >> 1;
            i2++;
        }
        int n10 = 1;
        for (int i3 = 0; turn(i3 < i2); i3++)
            n10 = n10 << 1;
        if (n4 != n10)
            i2++;
        uint32_t n11 = int(n3) >> 1;
        uint32_t n12 = int(n4) >> 1;
        uint32_t n13 = int(n11) >> 1;
        uint32_t n14 = int(n12) >> 1;
        int n15 = int(n3) >> 6;
        if (n15 <= 0)
            n15 = 1;
        uint32_t n16 = n15 >> 1;
        int n17 = n16;
        uint32_t n18 = n17;
        if (n17 <= 0)
            n18 = 1;
        uint32_t n19 = int(n18) >> 1;
        if (int(n19) <= 0)
            n19 = 1;
        uint32_t n20 = 0;
        uint32_t fixVramTop = 0;
        uint32_t n21 = a5 * (n3 * n4);
        int i3 = int(n21) >> 8;
        if (a8)
        {
            int n22 = i3 >> 2;
            i3 = (n22 >> 2) + (i3 + n22);
        }
        int i4 = i3 & 31;
        if (i3 < 0 && i4)
            i4 -= 32;
        if (i4)
            i3 += 32 - i4;
        self->fixVramTop -= i3;
        int fixVramTop2 = self->fixVramTop;
        sceGifPkInit(frame + 0x180, texData.address);
        uint32_t sceDmaGetChan2 = sceDmaGetChan(2);
        sceGifPkReset(frame + 0x180);
        if (n6 == 19 || !n6 || n6 == 1)
        {
            n20 = fixVramTop2;
            if (!n2)
            {
                if (n6)
                {
                    fixVramTop = self->fixVramTop;
                    self->fixVramTop = fixVramTop - 32;
                }
                else
                    fixVramTop = 0;
            }
            else
            {
                if (n6 == 19 && a13)
                    sceGifPkRefLoadImage(frame + 0x180, fixVramTop2 & 65535, 0, uint16_t(n16), n2, int(n21) >> 4, 0, 0, n11, n12);
                else
                    sceGifPkRefLoadImage(frame + 0x180, fixVramTop2 & 65535, n6 & 255, n15 & 65535, n2, int(n21) >> 4, 0, 0, n3, n4);
                int n22 = fixVramTop2 + i3;
                if (a8)
                {
                    if (a9)
                        sceGifPkRefLoadImage(frame + 0x180, n22 & 65535, n6 & 255, uint16_t(n18), a9, (int(a5 * (n11 * n12))) >> 4, 0, 0, n11, n12);
                    int n23 = n22 + (i3 >> 2);
                    if (a10)
                        sceGifPkRefLoadImage(frame + 0x180, n23 & 65535, n6 & 255, uint16_t(n19), a10, (int(a5 * (n13 * n14))) >> 4, 0, 0, n13, n14);
                }
                if (n6 == 19)
                {
                    self->fixVramTop -= 32;
                    fixVramTop = self->fixVramTop;
                    sceGifPkRefLoadImage(frame + 0x180, uint16_t(fixVramTop), 0, 1, n5, 64, 0, 0, 16, 16);
                    texture->tex0 = (uint64_t(int(fixVramTop)) << 37) | ((uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n6) << 20) | (uint64_t(int(n20)) | (uint64_t(n15) << 14)))) | 0x400000000) | 0x2000000000000000;
                }
                else
                {
                    texture->palette = 0;
                    texture->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n6) << 20) | (uint64_t(int(n20)) | (uint64_t(n15) << 14)))) | 0x400000000;
                }
            }
        }
        if (!n2)
        {
            if (n6 != 19)
                texture->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n6) << 20) | (uint64_t(int(n20)) | (uint64_t(n15) << 14)))) | 0x400000000;
            else
                texture->tex0 = (uint64_t(int(fixVramTop)) << 37) | ((uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n6) << 20) | (uint64_t(int(n20)) | (uint64_t(n15) << 14)))) | 0x400000000) | 0x2000000000000000;
        }
        sceGifPkCnt(frame + 0x180, 0, 0, 0);
        sceGifPkOpenGifTag(frame + 0x180, *g_GiftagAD.as<Quad>());
        sceGifPkAddGsAD(frame + 0x180, 63, 0);
        sceGifPkCloseGifTag(frame + 0x180);
        sceGifPkEnd(frame + 0x180, 0, 0, 0);
        sceGifPkTerminate(frame + 0x180);
        FlushCache();
        if (n2)
            sceDmaSend(sceDmaGetChan2, enterFixTextureFrame->packet.base);
        sceGsSyncPath(0);
        strcpy(AddressOf(texture, name), n);
        texture->width = n3;
        texture->height = n4;
        texture->kind = a5;
        texture->group = -1;
        if (a5 > 0 && a8)
        {
            texture->tex1 = 0xffffff8800000368ull;
            if (a12)
                texture->tex1 = (((uint64_t(int(a12 >> 16) & 255) << 59) >> 62) << 19) | 872 | (uint64_t(int(a12 >> 32) & 65535 & 4095) << 32);
        }
        self->lastRecord = 195;
    }
    DC_REPLACED(0x1320e0);

    // CTextureManager::EnterFixTextureZ(unsigned char *): it calls CTextureManager::SearchTexture, strcpy,
    // sceGifPkInit, sceDmaGetChan, sceGifPkReset, sceGifPkRefLoadImage, sceGifPkCnt, sceGifPkOpenGifTag and others.
    DC_FUNCTION(0x132930, "EnterFixTextureZ__15CTextureManagerFPUc", void, CTextureManager_EnterFixTextureZ, (int self, int a1))
    {
        Frame<0xa0> frame;
        Pointer<uint32_t> values(frame + 0x90);
        int n = a1 + 16;
        int n2 = a1 + *Pointer<uint32_t>(a1 + 48);
        int n3 = *Pointer<uint16_t>(n2 + 36);
        int n4 = *Pointer<uint16_t>(n2 + 38);
        if (n3 != 640)
            return;
        if (n4 != 224)
            return;
        if (*Pointer<uint8_t>(n2 + 35) != 5)
            return;
        int n5 = n2 + 16 + *Pointer<uint16_t>(n2 + 28);
        int n6 = n5 + *Pointer<uint32_t>(n2 + 24);
        Pointer<CTexture> texture(CTextureManager_SearchTexture(self, n));
        strcpy(AddressOf(texture, name), n);
        texture->width = n3;
        texture->height = n4;
        texture->kind = 1;
        texture->group = 73;
        texture->tex0 = 0x2007fc0629b29180;
        sceGifPkInit(values.address, texData.address);
        int sceDmaGetChan2 = sceDmaGetChan(2);
        sceGifPkReset(values.address);
        sceGifPkRefLoadImage(values.address, 4480, 27, 10, n5, (n3 * n4) >> 4, 0, 0, n3, n4);
        sceGifPkRefLoadImage(values.address, 16352, 0, 1, n6, 64, 0, 0, 16, 16);
        sceGifPkCnt(values.address, 0, 0, 0);
        sceGifPkOpenGifTag(values.address, *g_GiftagAD.as<Quad>());
        sceGifPkAddGsAD(values.address, 63, 0);
        sceGifPkCloseGifTag(values.address);
        sceGifPkEnd(values.address, 0, 0, 0);
        sceGifPkTerminate(values.address);
        FlushCache();
        if (n5)
            sceDmaSend(sceDmaGetChan2, values[1]);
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
        while (turn(a5 > 0))
        {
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
        return (i - a0) >> 2;
    }

    // CTextureManager::ReloadTexture(sceVif1Packet *, int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, sceVif1PkTerminate,
    // LoadImage and others.
    DC_FUNCTION(0x133070, "ReloadTexture__15CTextureManagerFP13sceVif1Packeti", void, CTextureManager_ReloadTexture, (Pointer<CTextureBlock> self, Pointer<Vif1Packet> a1, int a2))
    {
        Frame<0x110> frame;
        Pointer<ReloadTextureFrame> reloadTextureFrame(frame + 0x0);
        if (a2 < 0 || a2 >= 72)
        {
            Pointer<CTextureManager>(self.address)->reloadedBlock = -1;
            return;
        }
        if (Pointer<CTextureManager>(self.address)->reloadedBlock == a2 && Member(CTextureBlock, loaded, a2 * 60 + self.address + 64))
            return;
        sceVif1PkCnt(a1.address, 0);
        sceVif1PkOpenDirectCode(a1.address, 0);
        sceVif1PkOpenGifTag(a1.address, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(a1.address, 63, 0);
        sceVif1PkCloseGifTag(a1.address);
        sceVif1PkCloseDirectCode(a1.address);
        sceVif1PkTerminate(a1.address);
        int current = a1->current;
        uint32_t n = current;
        Pointer<CTextureManager>(self.address)->reloadedBlock = a2;
        for (int i = 0; turn(i < 72); i++)
        {
            if (i != a2)
            {
                int vramEnd = Member(CTextureBlock, vramEnd, a2 * 60 + self.address + 60);
                if (Member(CTextureBlock, overwrittenTo, i * 60 + self.address + 72) < vramEnd)
                    Member(CTextureBlock, overwrittenTo, i * 60 + self.address + 72) = vramEnd;
            }
        }
        int overwrittenTo = Member(CTextureBlock, overwrittenTo, a2 * 60 + self.address + 72);
        int vramEnd = Member(CTextureBlock, vramEnd, a2 * 60 + self.address + 60);
        if (vramEnd >= overwrittenTo && overwrittenTo > 0)
        {
            if (Member(CTextureBlock, vramStart, a2 * 60 + self.address + 56) >= overwrittenTo)
                overwrittenTo = vramEnd;
        }
        else
            overwrittenTo = vramEnd;
        Member(CTextureBlock, overwrittenTo, a2 * 60 + self.address + 72) = 0;
        Pointer<CTexture> texture(self.address + 4424);
        int i = 1;
        while (turn(i < Pointer<CTextureManager>(self.address)->lastRecord))
        {
            if (texture->group == a2)
            {
                reloadTextureFrame->tex0 = texture->tex0;
                if (overwrittenTo >= (uint16_t(reloadTextureFrame->tex0) & 16383) || !Pointer<CTextureManager>(self.address)->blocks[a2].loaded)
                {
                    int width = texture->width;
                    int height = texture->height;
                    uint32_t kind = texture->kind;
                    if (kind == 1)
                    {
                        if (texture->preSwizzled)
                        {
                            width = width >> 1;
                            height = height >> 1;
                            kind = 4;
                            *Pointer<uint16_t>(frame + 0x10a) &= -1009;
                            uint64_t tex0 = reloadTextureFrame->tex0;
                            reloadTextureFrame->tex0 = (tex0 & 0xfffffffffff03fffull) | (uint64_t(int((tex0 << 44) >> 58 >> 1) & 63) << 14);
                        }
                        int palette = texture->palette;
                        if (palette)
                            current += LoadImage(current, (reloadTextureFrame->tex0 << 13) >> 50, (uint64_t(*Pointer<uint8_t>(frame + 0x10e)) << 57) >> 60, 1, palette, 64, 0, 0, 16, 16) << 2;
                    }
                    for (uint32_t n2 = 0; turn(int(n2) < 4); n2++)
                    {
                        if (!*Pointer<uint32_t>(n2 * 4 + texture.address + 56))
                            break;
                        uint64_t tex0 = reloadTextureFrame->tex0;
                        if (!((tex0 << 44) >> 58))
                            reloadTextureFrame->tex0 = (tex0 & 0xfffffffffff03fffull) | 16384;
                        uint32_t n3 = width * height;
                        current += LoadImage(current, uint16_t(reloadTextureFrame->tex0) & 16383, (uint64_t(*Pointer<uint16_t>(frame + 0x10a)) << 54) >> 58, (reloadTextureFrame->tex0 << 44) >> 58, *Pointer<uint32_t>(n2 * 4 + texture.address + 56), int(kind * n3) >> 4, 0, 0, width, height) << 2;
                        int tex02 = uint16_t(reloadTextureFrame->tex0);
                        *Pointer<uint16_t>(frame + 0x108) = (tex02 & -16384) | ((tex02 & 16383) + ((int(n3) >> 6) & 65535) & 16383);
                        uint64_t tex03 = reloadTextureFrame->tex0;
                        reloadTextureFrame->tex0 = (tex03 & 0xfffffffffff03fffull) | (uint64_t(int((tex03 << 44) >> 58 >> 1) & 63) << 14);
                        width = width >> 1;
                        height = height >> 1;
                    }
                }
            }
            i++;
            texture = Pointer<CTexture>(texture.address + 80);
        }
        sceVif1PkReserve(a1.address, (int(current - n)) >> 2);
        Pointer<CTextureManager>(self.address)->blocks[a2].loaded = 1;
        sceVif1PkCnt(a1.address, 0);
        sceVif1PkOpenDirectCode(a1.address, 0);
        sceVif1PkOpenGifTag(a1.address, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(a1.address, 63, 0);
        sceVif1PkCloseGifTag(a1.address);
        sceVif1PkCloseDirectCode(a1.address);
    }
    DC_REPLACED(0x133070);
}
