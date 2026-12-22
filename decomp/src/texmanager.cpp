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
    DC_FUNCTION(0x130ef0, "__ct__8CTextureFv", Pointer<CTexture>, CTexture_construct, (Pointer<CTexture> self))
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
        self->pixels2 = nullptr;
        self->pixels1 = nullptr;
        self->pixels = nullptr;
        self->palette = 0;
        self->tex1 = 0;
        self->tex0 = 0;
        self->kind = 0;
        self->height = 0;
        self->width = 0;
        self->preSwizzled = 0;
    }

    // CTextureBlock::CTextureBlock(): a texture block set up.
    DC_FUNCTION(0x130f60, "__ct__13CTextureBlockFv", Pointer<CTextureBlock>, CTextureBlock_construct, (Pointer<CTextureBlock> self))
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
    DC_FUNCTION(0x130fc0, "Initialize__15CTextureManagerFi", int, CTextureManager_Initialize, (Pointer<CTextureManager> self, int fixVramTop))
    {
        textureData().used = 0;
        CTextureManager_SetBuffer(self, textureData().base + (textureData().used << 4), textureData().size);
        for (int i = 0; turn(i < 72); i++)
            CTextureBlock_Initialize(AddressOf(self, blocks[i]));
        for (int i = 0; turn(i < 196); i++)
            CTexture_Initialize(AddressOf(self, textures[i]));
        self->lastRecord = 1;
        self->word04 = 8960;
        for (int block = 0; turn(block < 72); block++)
        {
            self->blocks[block].vramStart = 6720;
            self->blocks[block].vramEnd = 6720;
        }
        self->vramTop = fixVramTop;
        self->vramLimit = self->vramTop;
        self->fixVramTop = fixVramTop;
        int strcpy2 = strcpy(AddressOf(self, textures[0].name), 0x298e98 /* "work" */);
        self->textures[0].tex0 = 0x628029a40;
        self->textures[0].group = -1;
        self->reloadedBlock = -1;
        return strcpy2;
    }

    // void CTextureManager::SetBuffer(unsigned char *, int): the buffer the pixels are kept in.
    DC_FUNCTION(0x131130, "SetBuffer__15CTextureManagerFP1i", void, CTextureManager_SetBuffer, (Pointer<CTextureManager> self, int bufBase, int bufSize))
    {
        self->bufBase = bufBase;
        self->bufSize = bufSize;
        int bufBase2 = self->bufBase;
        int n = bufBase2 & 127;
        if (n)
        {
            int n2 = (128 - n) >> 4;
            self->bufBase = bufBase2 + (n2 << 4);
            self->bufSize -= n2;
        }
        self->bufUsed = 0;
    }

    // CTexture *CTextureManager::SearchTexture(char *): a texture by name (SearchTextureName, then GetTexture).
    DC_FUNCTION(0x131320, "SearchTexture__15CTextureManagerFPc", Pointer<CTexture>, CTextureManager_SearchTexture, (Pointer<CTextureManager> self, Pointer<char> name))
    {
        Pointer<CTexture> texture = AddressOf(self, textures[1]);
        int i = 1;
        while (turn(i < 196))
        {
            if (i == 196)
            {
                printf(0x298ea0 /* "Texture Over!!\n" */, name);
                do
                {
                } while (turn(true));
            }
            if (!texture->name)
                break;
            i++;
            texture++;
        }
        CTextureManager_SearchTextureName(self, name, -1);
        return texture;
    }

    // int CTextureManager::EnterTextureEX(int, char *, unsigned char *, ...): a texture entered at a given record: its
    // name, size, kind, pixels and palette, and its GS place.
    DC_FUNCTION(0x131b60, "EnterTextureEX__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli", void, CTextureManager_EnterTextureEX, (Pointer<CTextureManager> self, int block, Pointer<char> name, Pointer<char> pixels, int width, int height, int kind, Pointer<char> clut, int a8, int a9, Pointer<char> pixels1, Pointer<char> pixels2, Pointer<char> a12, uint64_t a13, int preSwizzled))
    {
        uint32_t palette = clut.address;
        if (!*name)
            return;
        Pointer<CTexture> texture = CTextureManager_SearchTexture(self, name);
        if (!pixels || !pixels1)
            a9 = 0;
        int n;
        switch (kind)
        {
        case 1:
            n = 19;
            break;
        case 3:
            n = 1;
            break;
        case 4:
            n = 0;
            break;
        default:
            return;
        }
        int i = 0;
        int i2 = 0;
        int n2 = width;
        while (turn(n2 >= 2))
        {
            n2 = n2 >> 1;
            i++;
        }
        int n3 = 1;
        for (int i3 = 0; turn(i3 < i); i3++)
            n3 = n3 << 1;
        if (width != n3)
            i++;
        int n4 = height;
        while (turn(n4 >= 2))
        {
            n4 = n4 >> 1;
            i2++;
        }
        int n5 = 1;
        for (int i3 = 0; turn(i3 < i2); i3++)
            n5 = n5 << 1;
        if (height != n5)
            i2++;
        uint64_t n6 = uint64_t(width >> 6);
        if (int64_t(n6) <= 0)
            n6 = 1;
        int n7 = 0;
        int n8 = 0;
        uint64_t tex0 = uint64_t((kind * (width * height)) >> 8);
        int vramStart = self->blocks[block].vramStart;
        int vramEnd = self->blocks[block].vramEnd;
        self->blocks[block].exEntered = 1;
        if (n == 19 || !n || n == 1)
        {
            n7 = vramEnd;
            if (!pixels)
            {
                vramStart += int(uint32_t(tex0));
                vramEnd = vramStart;
                if (n == 19)
                {
                    n8 = vramStart;
                    vramStart += 4;
                    vramEnd = vramStart;
                }
                else
                    n8 = 0;
            }
            else
            {
                texture->pixels = pixels;
                vramEnd += int(uint32_t(tex0));
                if (a9)
                {
                    texture->pixels1 = pixels1;
                    int n9 = int(uint32_t(tex0)) >> 2;
                    texture->pixels2 = pixels2;
                    vramEnd = vramEnd + n9 + (n9 >> 2);
                }
                if (n == 19)
                {
                    n8 = vramEnd;
                    texture->palette = palette;
                    vramEnd += 4;
                    tex0 = (uint64_t(n8) << 37) | ((uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n) << 20) | (uint64_t(n7) | (uint64_t(int(n6)) << 14)))) | 0x400000000) | 0x2000000000000000;
                    texture->tex0 = tex0;
                }
                else
                {
                    texture->palette = 0;
                    tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n) << 20) | (uint64_t(n7) | (uint64_t(int(n6)) << 14)))) | 0x400000000;
                    texture->tex0 = tex0;
                }
            }
        }
        if (!pixels)
        {
            tex0 = 19;
            if (n != 19)
            {
                n7 = n7;
                n6 = (uint64_t(n) << 20) | (uint64_t(n7) | (uint64_t(int(n6)) << 14));
                texture->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | n6) | 0x400000000;
            }
            else
            {
                n7 = n7;
                n6 = (uint64_t(n) << 20) | (uint64_t(n7) | (uint64_t(int(n6)) << 14));
                texture->tex0 = (uint64_t(n8) << 37) | ((uint64_t(i2) << 30) | ((uint64_t(i) << 26) | n6) | 0x400000000) | 0x2000000000000000;
            }
        }
        int i3 = vramEnd & 31;
        if (vramEnd < 0 && i3)
            i3 -= 32;
        if (i3)
            vramEnd += 32 - i3;
        self->blocks[block].vramStart = vramStart;
        self->blocks[block].vramEnd = vramEnd;
        if (self->vramLimit < self->blocks[block].vramEnd)
        {
            printf(0x298ed0 /* "VRAM is not enough\n" */, n6, n7, n8, tex0, vramStart, vramEnd, AddressOf(self, blocks[block].vramStart));
            printf(0x298ee8 /* "%s %d\n" */, name, self->blocks[block].vramEnd);
            do
            {
            } while (turn(true));
        }
        strcpy(AddressOf(texture, name), name);
        texture->width = width;
        texture->height = height;
        texture->kind = kind;
        texture->group = block;
        texture->preSwizzled = preSwizzled;
        if (kind > 0 && a9)
        {
            texture->tex1 = 0xffffff8800000368ull;
            if (a13)
                texture->tex1 = (((uint64_t(int(a13 >> 16) & 255) << 59) >> 62) << 19) | 872 | (uint64_t(int(a13 >> 32) & 65535 & 4095) << 32);
        }
        self->lastRecord = 195;
    }

    // int CTextureManager::EnterIMGFile(unsigned char *, int, int, int): the textures of a picture file (IMG) entered,
    // each by its header.
    DC_FUNCTION(0x132ba0, "EnterIMGFile__15CTextureManagerFPUciii", void, CTextureManager_EnterIMGFile, (Pointer<CTextureManager> self, Pointer<int> name, int block, int arg10, int a4))
    {
        Frame<0xe0> frame;
        Pointer<StackArgs> stackArgs(frame + 0x0);
        Pointer<uint32_t> values(frame + 0xd0);
        int clut, image, n;
        if (!name)
            return;
        int arg15 = 0;
        if (!memcmp(name, 0x298ef0 /* "IM2" */, 3))
            arg15 = 1;
        Pointer<int> name2 = name + 4;
        int kind;
        for (int i = 0; turn(uint32_t(i) < uint32_t(name[1])); i++)
        {
            int n2 = name2[8];
            int imageWidth = Pointer<Tim2Header>(name.address + n2)->imageWidth;
            int imageHeight = Pointer<Tim2Header>(name.address + n2)->imageHeight;
            int imageType = Pointer<Tim2Header>(name.address + n2)->imageType;
            if (imageType != 5)
            {
                kind = 4;
                if (imageType != 4)
                {
                    if (imageType != 3)
                    {
                        kind = 2;
                        if (imageType != 2)
                        {
                            if (imageType != 1)
                            {
                                name2 += 12;
                                goto L1;
                            }
                        }
                        else
                            kind = 3;
                    }
                }
                else
                    kind = 0;
            }
            else
                kind = 1;
            clut = 0;
            image = name.address + n2 + 16 + *Pointer<uint16_t>(name.address + n2 + 28);
            if (kind < 2)
                clut = image + *Pointer<uint32_t>(name.address + n2 + 24);
            copyBytes(values, 0x250b70, 16);
            n = *Pointer<uint8_t>(name.address + n2 + 33);
            if (n >= 2)
            {
                int mipImages = image + *Pointer<uint32_t>(name.address + n2 + 80);
                for (int mipImage = 1; turn(mipImage < n); mipImage++)
                {
                    stackArgs.as<EnterIMGFileFrame>()->mipImages[mipImage] = mipImages;
                    mipImages += int(*Pointer<uint32_t>(mipImage * 4 + (name.address + n2 + 16) + 64));
                }
            }
            if (!a4)
            {
                if (block >= 0)
                {
                    stackArgs->arg9 = uint64_t(*Pointer<uint16_t>(name.address + n2 + 30));
                    stackArgs->arg10 = uint64_t(arg10);
                    stackArgs->arg11 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[1]);
                    stackArgs->arg12 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[2]);
                    stackArgs->arg13 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[3]);
                    stackArgs->arg14 = *Pointer<uint64_t>(name.address + n2 + 48);
                    stackArgs->arg15 = uint64_t(arg15);
                    CTextureManager_EnterTexture(self, block, name2, image, imageWidth, imageHeight, kind, clut, stackArgs->arg9, stackArgs->arg10, int(stackArgs->arg11), int(stackArgs->arg12), int(stackArgs->arg13), stackArgs->arg14, stackArgs->arg15);
                }
                else
                {
                    stackArgs->arg9 = uint64_t(arg10);
                    stackArgs->arg10 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[1]);
                    stackArgs->arg11 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[2]);
                    stackArgs->arg12 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[3]);
                    stackArgs->arg13 = *Pointer<uint64_t>(name.address + n2 + 48);
                    stackArgs->arg14 = uint64_t(arg15);
                    CTextureManager_EnterFixTexture(self, name2, image, imageWidth, imageHeight, kind, clut, *Pointer<uint16_t>(name.address + n2 + 30), stackArgs->arg9, int(stackArgs->arg10), int(stackArgs->arg11), int(stackArgs->arg12), stackArgs->arg13, stackArgs->arg14);
                }
            }
            else if (block >= 0)
            {
                stackArgs->arg9 = uint64_t(*Pointer<uint16_t>(name.address + n2 + 30));
                stackArgs->arg10 = uint64_t(arg10);
                stackArgs->arg11 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[1]);
                stackArgs->arg12 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[2]);
                stackArgs->arg13 = uint64_t(stackArgs.as<EnterIMGFileFrame>()->mipImages[3]);
                stackArgs->arg14 = *Pointer<uint64_t>(name.address + n2 + 48);
                stackArgs->arg15 = uint64_t(arg15);
                CTextureManager_EnterTextureEX(self, block, name2, image, imageWidth, imageHeight, kind, clut, stackArgs->arg9, stackArgs->arg10, int(stackArgs->arg11), int(stackArgs->arg12), int(stackArgs->arg13), stackArgs->arg14, stackArgs->arg15);
            }
            name2 += 12;
        L1:
            ;
        }
    }

    // void CTextureManager::BeginEnterTextureBlock(int): a block's textures begin (the record count kept).
    DC_FUNCTION(0x133580, "BeginEnterTextureBlock__15CTextureManagerFi", void, CTextureManager_BeginEnterTextureBlock, (Pointer<CTextureManager> self, int block))
    {
        if (block < 0)
            return;
        if (block >= 72)
            return;
        if (!self->blocks[block].vramStart)
            self->blocks[block].vramStart = 6720;
        if (!self->blocks[block].vramEnd)
            self->blocks[block].vramEnd = 6720;
        self->blocks[block].pixelStart = self->bufBase + (self->bufUsed << 4);
        self->blocks[block].pixelEnd = self->bufBase + (self->bufUsed << 4);
        self->blocks[block].loaded = 0;
    }

    // void CTextureManager::EndEnterTextureBlock(int): a block's textures end (its count and size).
    DC_FUNCTION(0x133620, "EndEnterTextureBlock__15CTextureManagerFi", void, CTextureManager_EndEnterTextureBlock, (Pointer<CTextureManager> self, int block))
    {
        if (block < 0)
            return;
        if (block >= 72)
            return;
        self->blocks[block].pixelEnd = self->bufBase + (self->bufUsed << 4);
        if (self->blocks[block].pixelEnd == self->blocks[block].pixelStart)
        {
            self->blocks[block].pixelStart = 0;
            self->blocks[block].pixelEnd = 0;
        }
        int bufUsed = self->bufUsed;
        if (self->bufSize < bufUsed)
        {
            printf(0x298eb0 /* "texture buffer over!!\n" */, bufUsed, AddressOf(self, blocks[block].pixelStart), block * 60, AddressOf(self, blocks[block].pixelEnd));
            do
            {
            } while (turn(true));
        }
        int fixVramTop = self->fixVramTop;
        if (fixVramTop >= self->blocks[block].vramEnd)
            return;
        printf(0x298f00 /* "fix texture over!!\n" */, fixVramTop, AddressOf(self, blocks[block].pixelStart), block * 60, AddressOf(self, blocks[block].pixelEnd));
        do
        {
        } while (turn(true));
    }

    // void CTextureManager::DeleteTextureBlock(int): a block's textures cleared.
    DC_FUNCTION(0x133700, "DeleteTextureBlock__15CTextureManagerFi", int, CTextureManager_DeleteTextureBlock, (Pointer<CTextureManager> self, int a1))
    {
        int group = a1;
        if (group >= 72)
            return 0;
        if (group >= 0 && group < 72)
            CTextureBlock_Initialize(AddressOf(self, blocks[group]));
        if (group < 0)
            group = -1;
        for (int texture = 0; turn(texture < 196); texture++)
        {
            if (group < 0 || self->textures[texture].group == group)
                CTexture_Initialize(AddressOf(self, textures[texture]));
        }
        return 1;
    }

    // void CTextureManager::CleanUpBuffer(): the buffer packed, the blocks after a deleted one moved down.
    DC_FUNCTION(0x1337f0, "CleanUpBuffer__15CTextureManagerFv", int, CTextureManager_CleanUpBuffer, (Pointer<CTextureManager> self))
    {
        Frame<0x240> frame;
        Pointer<CleanUpBufferFrame> cleanUpBufferFrame(frame + 0x0);
        for (int blocks = 0; turn(blocks < 72); blocks++)
        {
            cleanUpBufferFrame->starts[blocks] = self->blocks[blocks].pixelStart;
            cleanUpBufferFrame->blocks[blocks] = blocks;
        }
        for (int block = 0; turn(block < 71); block++)
        {
            for (int block2 = block + 1; turn(block2 < 72); block2++)
            {
                int starts = cleanUpBufferFrame->starts[block];
                int starts2 = cleanUpBufferFrame->starts[block2];
                if (uint32_t(starts2) < uint32_t(starts))
                {
                    int blocks = cleanUpBufferFrame->blocks[block];
                    cleanUpBufferFrame->starts[block] = starts2;
                    cleanUpBufferFrame->blocks[block] = cleanUpBufferFrame->blocks[block2];
                    cleanUpBufferFrame->starts[block2] = starts;
                    cleanUpBufferFrame->blocks[block2] = blocks;
                }
            }
        }
        self->bufUsed = 0;
        for (int block = 0; turn(block < 72); block++)
        {
            int blocks = cleanUpBufferFrame->blocks[block];
            if (blocks > 0)
            {
                int starts = cleanUpBufferFrame->starts[block];
                if (starts)
                {
                    int n = int(self->blocks[blocks].pixelEnd - self->blocks[blocks].pixelStart) >> 4;
                    int pixelStart = self->bufBase + (self->bufUsed << 4);
                    int n2 = ((starts - pixelStart) >> 4) << 4;
                    self->blocks[blocks].pixelStart = pixelStart;
                    self->blocks[blocks].pixelEnd = pixelStart + (n << 4);
                    for (int i = 0; turn(i < n); i++)
                    {
                        *Pointer<Quad>(pixelStart) = *Pointer<Quad>(starts);
                        starts += 16;
                        pixelStart += 16;
                    }
                    for (int texture = 0; turn(texture < 196 && n2); texture++)
                    {
                        if (self->textures[texture].group == blocks)
                        {
                            for (int i = 0; turn(i < 4); i++)
                            {
                                if (*Pointer<uint32_t>(i * 4 + (self.address + texture * 80 + 4344) + 56))
                                    *Pointer<uint32_t>(i * 4 + (self.address + texture * 80 + 4344) + 56) -= n2;
                            }
                            int palette = self->textures[texture].palette;
                            if (palette)
                                self->textures[texture].palette = palette - n2;
                        }
                    }
                    self->bufUsed += n;
                    int i = n & 7;
                    if (n < 0 && i)
                        i -= 8;
                    if (i)
                        self->bufUsed += 8 - i;
                }
            }
        }
        return 1;
    }

    // int CTextureManager::EnterTextureFile(LOADTEXTURE_INFO *): a texture file's textures entered.
    DC_FUNCTION(0x134260, "EnterTextureFile__15CTextureManagerFP16LOADTEXTURE_INFO", void, CTextureManager_EnterTextureFile, (Pointer<CTextureManager> self, int defaultLoadList))
    {
        self->defaultLoadList = defaultLoadList;
    }

    // int CTextureManager::LoadTextureBlockEX(int, LOADTEXTURE_INFO2 *): a block loaded from a list of files.
    DC_FUNCTION(0x1340c0, "LoadTextureBlockEX__15CTextureManagerFiP17LOADTEXTURE_INFO2", int, CTextureManager_LoadTextureBlockEX, (Pointer<CTextureManager> self, int slot, int a2))
    {
        Frame<0xe0> frame;
        Pointer<LoadTextureBlockEXFrame> loadTextureBlockEXFrame(frame + 0x0);
        Pointer<char> name2(frame + 0xb0);
        for (int slot2 = 0; turn(slot2 < 72); slot2++)
        {
            if (slot < 0 || slot == slot2)
            {
                Pointer<TextureFileEntry> textureFileEntry(a2);
                int flag = 0;
                do
                {
                    Pointer<uint8_t> name(textureFileEntry->name);
                    if (!name || !*name)
                        break;
                    if (textureFileEntry->slot == slot2)
                    {
                        if (!flag)
                            CTextureManager_BeginEnterTextureBlock(self, slot2);
                        flag = 1;
                        loadTextureBlockEXFrame->dummyWidth = 32;
                        loadTextureBlockEXFrame->dummyHeight = 32;
                        loadTextureBlockEXFrame->dummyKind = 4;
                        if (GetDummyInfo(textureFileEntry->name, name2, AddressOf(loadTextureBlockEXFrame, dummyWidth), AddressOf(loadTextureBlockEXFrame, dummyHeight), AddressOf(loadTextureBlockEXFrame, dummyKind)))
                            CTextureManager_EnterTextureEX(TexManager, textureFileEntry->slot, name2, 0, loadTextureBlockEXFrame->dummyWidth, loadTextureBlockEXFrame->dummyHeight, loadTextureBlockEXFrame->dummyKind, 0, 0, 0, 0, 0, 0, 0, 0);
                        else
                            CTextureManager_EnterIMGFile(self, textureFileEntry->name, textureFileEntry->slot, textureFileEntry->value, 1);
                    }
                    textureFileEntry++;
                } while (turn(true));
                if (flag)
                    CTextureManager_EndEnterTextureBlock(self, slot2);
            }
        }
        return 0;
    }

    // int CTextureManager::LoadTextureBlock(int, LOADTEXTURE_INFO *, unsigned int *): a block loaded from a list of
    // files.
    DC_FUNCTION(0x133d60, "LoadTextureBlock__15CTextureManagerFiP16LOADTEXTURE_INFOPUi", void, CTextureManager_LoadTextureBlock3, (Pointer<CTextureManager> self, int a1, int defaultLoadList, Pointer<int> readBuffer))
    {
        Frame<0xf0> frame;
        Pointer<LoadTextureBlockFrame> loadTextureBlockFrame(frame + 0x0);
        Pointer<char> name2(frame + 0xc0);
        for (int slot = 0; turn(slot < 72); slot++)
        {
            if (a1 < 0 || a1 == slot)
            {
                Pointer<TextureFileEntry> textureFileEntry(defaultLoadList);
                int flag = 0;
                do
                {
                    Pointer<uint8_t> name(textureFileEntry->name);
                    if (!name || !*name)
                        break;
                    if (textureFileEntry->slot == slot)
                    {
                        if (!flag)
                            CTextureManager_BeginEnterTextureBlock(self, slot);
                        flag = 1;
                        loadTextureBlockFrame->dummyWidth = 32;
                        loadTextureBlockFrame->dummyHeight = 32;
                        loadTextureBlockFrame->dummyKind = 4;
                        if (GetDummyInfo(textureFileEntry->name, name2, AddressOf(loadTextureBlockFrame, dummyWidth), AddressOf(loadTextureBlockFrame, dummyHeight), AddressOf(loadTextureBlockFrame, dummyKind)))
                            CTextureManager_EnterTexture(TexManager, textureFileEntry->slot, name2, 0, loadTextureBlockFrame->dummyWidth, loadTextureBlockFrame->dummyHeight, loadTextureBlockFrame->dummyKind, 0, 0, 0, 0, 0, 0, 0, 0);
                        else if (LoadFile2(textureFileEntry->name, readBuffer, 0, 0))
                            CTextureManager_EnterIMGFile(self, readBuffer, textureFileEntry->slot, textureFileEntry->value, 0);
                    }
                    textureFileEntry++;
                } while (turn(true));
                if (flag)
                    CTextureManager_EndEnterTextureBlock(self, slot);
            }
        }
    }

    // int CTextureManager::LoadTextureBlock(int, LOADTEXTURE_INFO2 *): a block loaded from a list of files.
    DC_FUNCTION(0x133f20, "LoadTextureBlock__15CTextureManagerFiP17LOADTEXTURE_INFO2", int, CTextureManager_LoadTextureBlock2, (Pointer<CTextureManager> self, int a1, int a2))
    {
        Frame<0xe0> frame;
        Pointer<LoadTextureBlock2Frame> loadTextureBlock2Frame(frame + 0x0);
        Pointer<char> name2(frame + 0xb0);
        for (int slot = 0; turn(slot < 72); slot++)
        {
            if (a1 < 0 || a1 == slot)
            {
                Pointer<TextureFileEntry> textureFileEntry(a2);
                int flag = 0;
                do
                {
                    Pointer<uint8_t> name(textureFileEntry->name);
                    if (!name || !*name)
                        break;
                    if (textureFileEntry->slot == slot)
                    {
                        if (!flag)
                            CTextureManager_BeginEnterTextureBlock(self, slot);
                        flag = 1;
                        loadTextureBlock2Frame->dummyWidth = 32;
                        loadTextureBlock2Frame->dummyHeight = 32;
                        loadTextureBlock2Frame->dummyKind = 4;
                        if (GetDummyInfo(textureFileEntry->name, name2, AddressOf(loadTextureBlock2Frame, dummyWidth), AddressOf(loadTextureBlock2Frame, dummyHeight), AddressOf(loadTextureBlock2Frame, dummyKind)))
                            CTextureManager_EnterTexture(TexManager, textureFileEntry->slot, name2, 0, loadTextureBlock2Frame->dummyWidth, loadTextureBlock2Frame->dummyHeight, loadTextureBlock2Frame->dummyKind, 0, 0, 0, 0, 0, 0, 0, 0);
                        else
                            CTextureManager_EnterIMGFile(self, textureFileEntry->name, textureFileEntry->slot, textureFileEntry->value, 0);
                    }
                    textureFileEntry++;
                } while (turn(true));
                if (flag)
                    CTextureManager_EndEnterTextureBlock(self, slot);
            }
        }
        return 0;
    }

    // int CTextureManager::LoadTextureBlock(int, unsigned int *): a block loaded (the default list).
    DC_FUNCTION(0x133d30, "LoadTextureBlock__15CTextureManagerFiPUi", void, CTextureManager_LoadTextureBlock, (Pointer<CTextureManager> self, int a1, Pointer<int> readBuffer))
    {
        CTextureManager_LoadTextureBlock3(self, a1, self->defaultLoadList, readBuffer);
    }

    // void CTextureTexAnime::Copy(CTexture *): an animated texture's record copied from a texture.
    DC_FUNCTION(0x167060, "Copy__16CTextureTexAnimeFP8CTexture", void, CTextureTexAnime_Copy, (Pointer<CTextureTexAnime> self, Pointer<CTexture> texture))
    {
        if (!texture)
            return;
        self->textureId = uint16_t(texture->group);
        self->width = uint16_t(texture->width);
        self->height = uint16_t(texture->height);
        self->kind = uint16_t(texture->kind);
        self->tex0 = texture->tex0;
        self->mipTbp1 = texture->tex1;
    }

    // void CTextureManager::CleanUpTextureList(): the texture records packed (the cleared ones taken out).
    DC_FUNCTION(0x133a60, "CleanUpTextureList__15CTextureManagerFv", int, CTextureManager_CleanUpTextureList, (Pointer<CTextureManager> self))
    {
        for (int texture = 1; turn(texture < 195); texture++)
        {
            Pointer<CTexture> texture2 = AddressOf(self, textures[texture]);
            if (!self->textures[texture].name)
            {
                for (int texture3 = texture + 1; turn(texture3 < 196); texture3++)
                {
                    Pointer<CTexture> texture4 = AddressOf(self, textures[texture3]);
                    if (self->textures[texture3].name)
                    {
                        int i = 5;
                        Pointer<uint64_t> words = texture4.as<uint64_t>();
                        do
                        {
                            uint64_t n = *words;
                            uint64_t n2 = words[1];
                            words += 2;
                            i--;
                            *texture2.as<uint64_t>() = n;
                            *AddressOf(texture2, name).as<uint64_t>() = n2;
                            texture2 = AddressOf(texture2, gap009[7]).as<CTexture>();
                        } while (turn(i > 0));
                        CTexture_Initialize(texture4);
                        break;
                    }
                }
            }
        }
        return 1;
    }

    // GetStr(char *, char *): a leaf (no calls).
    DC_FUNCTION(0x133b50, "GetStr__FPcPc", int, GetStr, (Pointer<char> a0, Pointer<char> out))
    {
        int i = 0;
        if (!*a0)
            return 0;
        for (;;)
        {
            int n = *a0;
            if (n == 35)
                break;
            loopTurned();
            out[i] = n;
            i++;
            if (!*a0)
                break;
            a0++;
        }
        out[i] = 0;
        return i + 1;
    }

    // GetDummyInfo(char *, char *, int *, int *, int *): it calls GetStr, atoi, strcpy.
    DC_FUNCTION(0x133bb0, "GetDummyInfo__FPcPcPiPiPi", int, GetDummyInfo, (Pointer<char> name, Pointer<char> a1, Pointer<int> out, Pointer<int> out2, Pointer<int> out3))
    {
        Frame<0xd0> frame;
        Pointer<char> out4(frame + 0x90);
        Pointer<char> out5(frame + 0xb8);
        Pointer<char> out6(frame + 0xc0);
        Pointer<char> out7(frame + 0xc8);
        if (*name != 35)
            return 0;
        int n = int((name + 1).address);
        int n2 = 32;
        int n3 = 32;
        int n4 = 4;
        copyBytes(out4, 0x250b80, 32);
        int str = GetStr(n, out4);
        if (str < 2)
            out4[0] = 0;
        int n5 = n + str;
        int str2 = GetStr(n5, out5);
        int n6 = n5 + str2;
        if (str2 >= 2)
            n2 = atoi(out5);
        int str3 = GetStr(n6, out6);
        int n7 = n6 + str3;
        if (str3 >= 2)
            n3 = atoi(out6);
        if (GetStr(n7, out7) >= 2)
            n4 = atoi(out7);
        strcpy(a1, out4);
        *out = n2;
        *out2 = n3;
        *out3 = n4;
        return 1;
    }

    // PageConv8to32(int, int, unsigned char *, unsigned char *): it calls memset, memcpy, BlockConv8to32.
    DC_FUNCTION(0x134270, "PageConv8to32__FiiPUcPUc", void, PageConv8to32, (int a0, int a1, Pointer<char> a2, Pointer<char> a3))
    {
        Frame<0x3b0> frame;
        Pointer<uint32_t> value(frame + 0xa0);
        Pointer<uint32_t> values(frame + 0xb0);
        Pointer<uint32_t> values2(frame + 0x130);
        Pointer<char> text(frame + 0x1b0);
        Pointer<char> out(frame + 0x2b0);
        int i = 0;
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            for (int i3 = 0; turn(i3 < 8); i3++)
            {
                int n = block_table32[i];
                values[n] = i3;
                values2[n] = i2;
                i++;
            }
        }
        int n = a0 >> 4;
        *value = a1 >> 4;
        memset(text, 0, 256);
        memset(out, 0, 256);
        for (int i2 = 0; turn(i2 < int(*value)); i2++)
        {
            for (int i3 = 0; turn(i3 < n); i3++)
            {
                int i4 = text.address;
                int i5 = int((a2 + (i2 * 2048 + i3 * 16)).address);
                int n2 = block_table8[i3 + i2 * n];
                for (int i6 = 0; turn(i6 < 16); i6++)
                {
                    memcpy(i4, i5, 16);
                    i4 += 16;
                    i5 += 128;
                }
                BlockConv8to32(text, out);
                int i6 = out.address;
                int i7 = int((a3 + (values2[n2] * 2048 + values[n2] * 32)).address);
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
    DC_FUNCTION(0x134490, "BlockConv8to32__FPUcPUc", void, BlockConv8to32, (Pointer<char> a0, Pointer<char> out))
    {
        int i = 0;
        for (int i2 = 0; turn(uint32_t(i2) < 4); i2++)
        {
            int i3 = (i2 & 1) << 6;
            for (int i4 = 0; turn(uint32_t(i4) < 16); i4++)
            {
                for (int i5 = 0; turn(uint32_t(i5) < 4); i5++)
                {
                    Pointer<int> words = (lut + i3 * 4).as<int>();
                    i3++;
                    out[i] = uint8_t(a0[*words]);
                    i++;
                }
            }
            a0 += 64;
        }
    }

    // Conv8to32(int, int, unsigned char *, unsigned char *): it calls memset, memcpy, PageConv8to32.
    DC_FUNCTION(0x134530, "Conv8to32__FiiPUcPUc", int, Conv8to32, (int w, int h, Pointer<char> mip, Pointer<char> pixels))
    {
        Frame<0x40d0> frame;
        Pointer<char> text(frame + 0xd0);
        Pointer<char> text2(frame + 0x20d0);
        int n = w;
        int n2 = h;
        uint32_t n3 = mip.address;
        uint32_t n4 = pixels.address;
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
    DC_FUNCTION(0x134750, "print_buff_info__15CTextureManagerFv", void, CTextureManager_print_buff_info, (Pointer<CTextureManager> self))
    {
    }

    // DrawEditEffect(EDIT_EFFECT_INFO *, CCamera *, CEffectGroup *): it calls CFrame::GetWorldPosition, setbilinear,
    // CCandleEffect::SetPosition, CCandleEffect::SetScale, CCandleEffect::Draw, CFireOmni::DrawFire, EffectSmoke.
    DC_FUNCTION(0x166e10, "DrawEditEffect__FP16EDIT_EFFECT_INFOP7CCameraP12CEffectGroup", void, DrawEditEffect, (Pointer<EditEffectInfo> editEffectInfo, Pointer<CCamera> camera2, Pointer<CEffectGroup> group))
    {
        Frame<0x70> frame;
        Pointer<FVector> out(frame + 0x60);
        if (!editEffectInfo)
            return;
        if (editEffectInfo->kind <= 0)
            return;
        Pointer<CFrame> frame2 = editEffectInfo->frame;
        if (!frame2)
            return;
        CFrame_GetWorldPosition(frame2, out, AddressOf(editEffectInfo, gap024[12]));
        Float scaleX = editEffectInfo->scaleX;
        Float f = scaleX;
        int kind = editEffectInfo->kind;
        if (kind == 4)
        {
            if (!group)
                return;
            EffectSmoke(group, out, scaleX, 13);
            return;
        }
        switch (kind)
        {
        case 6:
            setbilinear(1);
            CCandleEffect_SetPosition(Candle, out);
            CCandleEffect_SetScale(Candle, editEffectInfo->scaleX, editEffectInfo->scaleY);
            CCandleEffect_Draw(Candle);
            f *= 0.1f;
            out->y -= 4.0f;
            if (editEffectInfo->word60 > 0.0f)
                return;
            [[fallthrough]];
        case 3:
        case 2:
        case 1:
        {
            Float z = 0.1f * out->z;
            Float y = 0.1f * out->y;
            editFire().posX = 10.0f * (0.1f * out->x);
            editFire().posY = 10.0f * y;
            editFire().posZ = 10.0f * z;
            editFire().posW = 1.0f;
            out->w = 1.0f;
            int kind2 = editEffectInfo->kind;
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
            CFireOmni_DrawFire(Fire, 1, 1, camera2, out, f, n, 15.0f);
            return;
        }
        default:
            return;
        }
    }

    // CTextureManager::SearchTextureName(char *, int): a leaf (no calls).
    DC_FUNCTION(0x131180, "SearchTextureName__15CTextureManagerFPci", int, CTextureManager_SearchTextureName, (Pointer<CTextureManager> self, Pointer<char> name, int group))
    {
        int lastRecord = self->lastRecord;
        Pointer<CTexture> texture = AddressOf(self, textures[lastRecord]);
        int n;
        while (turn(lastRecord >= 0))
        {
            if (texture->name && (group < 0 || group == texture->group))
            {
                Pointer<char> text = name;
                Pointer<uint8_t> bytes = AddressOf(texture, name).as<uint8_t>();
                for (;;)
                {
                    n = *text;
                    if (!n)
                        break;
                    int n2 = int8_t(*bytes);
                    if (!n2)
                        break;
                    loopTurned();
                    if (int8_t(n) != int8_t(n2))
                        break;
                    text++;
                    bytes++;
                }
                if (!int8_t(n) && !*bytes)
                    return lastRecord;
            }
            lastRecord--;
            texture--;
        }
        return -1;
    }

    // MGDrawShadowFast(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST, sceVif1PkCall,
    // MGDraw.
    DC_FUNCTION(0x1303b0, "MGDrawShadowFast__FP6CFramePfPf", void, MGDrawShadowFast, (Pointer<CFrame> frame2, Pointer<Float> a1, Pointer<Float> a2))
    {
        if (!frame2)
            return;
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[0]), a1);
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[16]), a2);
        mgRenderInfo().drawMode = 1;
        MGDraw(frame2);
        mgRenderInfo().drawMode = 0;
    }

    // MGDrawShadowFast2(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST,
    // sceVif1PkCall, MGDraw.
    DC_FUNCTION(0x1304d0, "MGDrawShadowFast2__FP6CFramePfPf", void, MGDrawShadowFast2, (Pointer<CFrame> frame2, Pointer<Float> a1, Pointer<Float> a2))
    {
        if (!frame2)
            return;
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[0]), a1);
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[16]), a2);
        mgRenderInfo().drawMode = 1;
        MGDraw(frame2);
        mgRenderInfo().drawMode = 0;
    }

    // MGDrawShadow(CFrame *, float *, float *): it calls sceVu0CopyVector, MGSetGsZBUF, MGSetGsTEST, sceVif1PkCall,
    // sceVu0CopyMatrix, MGDraw.
    DC_FUNCTION(0x1305f0, "MGDrawShadow__FP6CFramePfPf", void, MGDrawShadow, (Pointer<CFrame> frame2, Pointer<Float> a1, Pointer<Float> a2))
    {
        Frame<0xc0> frame;
        Pointer<FMatrix> matrix(frame + 0x30);
        Pointer<FMatrix> matrix2(frame + 0x70);
        if (!frame2)
            return;
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[0]), a1);
        sceVu0CopyVector(AddressOf(g_mgRenderInfo, gap2B0[16]), a2);
        mgRenderInfo().drawMode = 2;
        sceVu0CopyMatrix(matrix, AddressOf(g_mgRenderInfo, gap230[0]));
        sceVu0CopyMatrix(matrix2, AddressOf(g_mgRenderInfo, screen00));
        MGDraw(frame2);
        sceVu0CopyMatrix(AddressOf(g_mgRenderInfo, gap230[0]), matrix);
        sceVu0CopyMatrix(AddressOf(g_mgRenderInfo, screen00), matrix2);
        mgRenderInfo().drawMode = 0;
    }

    // MGDrawShade(CFrame *): it calls MGSetGsZBUF, MGSetGsTEST, MGSetGsALPHA, MGDraw.
    DC_FUNCTION(0x130760, "MGDrawShade__FP6CFrame", void, MGDrawShade, (Pointer<CFrame> frame2))
    {
        Frame<0x40> frame;
        Pointer<GsZbufFields> gsZbufFields(frame + 0x28);
        Pointer<uint8_t> gsZbufReg(frame + 0x28);
        Pointer<GsTestFields> gsTestFields(frame + 0x30);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x38);
        if (!frame2)
            return;
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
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
        MGDraw(frame2);
        mgRenderInfo().drawMode = 0;
    }

    // SetTextureInfo(CTexture *, char *, TM2_head *): it calls strcpy.
    DC_FUNCTION(0x134760, "SetTextureInfo__FP8CTexturePcP8TM2_head", void, SetTextureInfo, (Pointer<CTexture> texture, Pointer<char> a1, Pointer<Tim2Header> tim2Header))
    {
        Frame<0x90> frame;
        Pointer<SetTextureInfoFrame> setTextureInfoFrame(frame + 0x0);
        int imageWidth = tim2Header->imageWidth;
        int imageHeight = tim2Header->imageHeight;
        int n = 0;
        int kind = 0;
        switch (tim2Header->imageType)
        {
        case 1:
            n = 2;
            kind = 2;
            break;
        case 2:
            n = 1;
            kind = 3;
            break;
        case 3:
            kind = 4;
            break;
        case 4:
            n = 20;
            kind = 0;
            break;
        case 5:
            n = 19;
            kind = 1;
            break;
        }
        int palette = 0;
        int pixels = tim2Header.address + 16 + tim2Header->headerSize;
        if (kind < 2)
            palette = pixels + tim2Header->imageSize;
        copyBytes(AddressOf(setTextureInfoFrame, mipPixels[0]), 0x250ea0, 16);
        int mipMapCount = tim2Header->mipMapCount;
        if (mipMapCount >= 2)
        {
            int mipPixels = pixels + *(tim2Header + 2).as<uint32_t>();
            for (int mipPixel = 1; turn(mipPixel < mipMapCount); mipPixel++)
            {
                setTextureInfoFrame->mipPixels[mipPixel] = mipPixels;
                mipPixels += int(*Pointer<uint32_t>(mipPixel * 4 + (tim2Header.address + 16) + 64));
            }
        }
        strcpy(AddressOf(texture, name), a1);
        texture->width = imageWidth;
        texture->height = imageHeight;
        texture->kind = kind;
        texture->pixels = Pointer<char>(pixels);
        for (int mipPixel = 1; turn(mipPixel < 4); mipPixel++)
            *Pointer<uint32_t>(mipPixel * 4 + texture.address + 56) = setTextureInfoFrame->mipPixels[mipPixel];
        texture->palette = palette;
        int i = 0;
        int i2 = 0;
        int n2 = imageWidth;
        while (turn(n2 >= 2))
        {
            n2 = n2 >> 1;
            i++;
        }
        int n3 = 1;
        for (int i3 = 0; turn(i3 < i); i3++)
            n3 = n3 << 1;
        if (imageWidth != n3)
            i++;
        int n4 = imageHeight;
        while (turn(n4 >= 2))
        {
            n4 = n4 >> 1;
            i2++;
        }
        int n5 = 1;
        for (int i3 = 0; turn(i3 < i2); i3++)
            n5 = n5 << 1;
        if (imageHeight != n5)
            i2++;
        int n6 = imageWidth >> 6;
        if (n6 <= 0)
            n6 = 1;
        if (texture->kind >= 2)
        {
            texture->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n6) << 14) | (uint64_t(n) << 20))) | 0x400000000;
            return;
        }
        texture->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n6) << 14) | (uint64_t(n) << 20))) | 0x2000000400000000;
    }

    // MGMoveFrameBuffImage(sceGsTex0 *, int, int, int): it calls MGGetFBuffTex, MGGetFBuffBackTex, MGMoveImage.
    DC_FUNCTION(0x12f970, "MGMoveFrameBuffImage__FP9sceGsTex0iii", void, MGMoveFrameBuffImage, (Pointer<GsTex0Reg> gsTex0Reg, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        Pointer<GsTex0Reg> gsTex0Reg2(frame + 0x40);
        Pointer<GsTex0Reg> gsTex0Reg3(frame + 0x48);
        Pointer<IntRect> intRect(frame + 0x50);
        MGGetFBuffTex(gsTex0Reg2);
        MGGetFBuffBackTex(gsTex0Reg3);
        for (int y = 0; turn(y < 224); y++)
        {
            *intRect = {0, y, 640, 1};
            int dstY = y << 1;
            MGMoveImage(gsTex0Reg2 + !*VSyncField, intRect, gsTex0Reg, 0, dstY, 0);
            MGMoveImage(gsTex0Reg2 + int(*VSyncField), Rect(0, y, 640, 1), gsTex0Reg, 0, dstY + 1, 0);
        }
    }
    DC_REPLACED(0x12f970);

    // MGFillBox(const CRect<i> &, unsigned char, unsigned char, unsigned char, unsigned char): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12fa70, "MGFillBox__FRC8CRect<i>UcUcUcUc", int, MGFillBox, (Pointer<IntRect> intRect, int x, int y, int z, int a4))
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
        sceVif1PkAddGsAD(*g_Vif1Packet, 1, (uint64_t(value->bits) << 32) | ((uint64_t(a4 & 255) << 24) | ((uint64_t(z & 255) << 16) | (uint64_t(x & 255) | (uint64_t(y & 255) << 8)))));
        sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(intRect->x + 27648) | (uint64_t(intRect->y + 30976) << 16));
        sceVif1PkAddGsAD(*g_Vif1Packet, 4, uint64_t(intRect->x + 27648 + intRect->w) | (uint64_t(intRect->y + 30976 + intRect->h) << 16));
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
    DC_FUNCTION(0x130000, "MGClearScreen__FUcUcUcUc", int, MGClearScreen, (int clearR0, int clearG0, int clearB0, int clearA0))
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
        sceVif1PkAddGsAD(*g_Vif1Packet, 1, (uint64_t(clearA0 & 255) << 24) | ((uint64_t(clearB0 & 255) << 16) | (uint64_t(clearR0 & 255) | (uint64_t(clearG0 & 255) << 8))));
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
    DC_FUNCTION(0x1308a0, "MGBeginDrawShadow__F9sceGsTex0", void, MGBeginDrawShadow, (Pointer<GsTex0Reg> gsTex0Reg))
    {
        Frame<0x50> frame;
        Pointer<uint16_t> values(frame + 0x38);
        Pointer<GsTestFields> gsTestFields(frame + 0x40);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x48);
        Pointer<uint64_t> values2(frame + 0x48);
        *values.as<uint64_t>() = uint64_t(int(gsTex0Reg.address));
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
        sceVif1PkAddGsAD(vif1Packet, 76, (((uint64_t(values[1]) << 54) >> 58) << 24) | (uint64_t((values[0] & 16383) >> 5) | (((*values.as<uint64_t>() << 44) >> 58) << 16)));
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
        *Shadow_WorkTex = *values.as<uint64_t>();
    }
    DC_REPLACED(0x1308a0);

    // MGEndDrawShadow(unsigned char): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x130b30, "MGEndDrawShadow__FUc", void, MGEndDrawShadow, (int shadowAlphaFar))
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
        bytes[0] = shadowAlphaFar;
        *Pointer<uint32_t>(frame + 0x5c) = 0x3f800000;
        sceVif1PkAddGsAD(vif1Packet, 59, *bytes.as<uint64_t>());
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
    DC_FUNCTION(0x1320e0, "EnterFixTexture__15CTextureManagerFPcPUciiiPUciiPUcPUcPUcUli", void, CTextureManager_EnterFixTexture, (Pointer<CTextureManager> self, Pointer<char> name, Pointer<char> image, int imageWidth, int imageHeight, int kind, Pointer<char> clut, int a7, int a8, Pointer<char> a9, Pointer<char> a10, Pointer<char> a11, uint64_t a12, int a13))
    {
        Frame<0x190> frame;
        Pointer<EnterFixTextureFrame> enterFixTextureFrame(frame + 0x0);
        uint32_t n = name.address;
        uint32_t n2 = image.address;
        uint32_t width = imageWidth;
        uint32_t height = imageHeight;
        uint32_t n3 = clut.address;
        if (!*name)
            return;
        Pointer<CTexture> texture = CTextureManager_SearchTexture(self, name);
        if (!n2 || !a9)
            a8 = 0;
        int n4;
        switch (kind)
        {
        case 1:
            n4 = 19;
            break;
        case 3:
            n4 = 1;
            break;
        case 4:
            n4 = 0;
            break;
        default:
            return;
        }
        int i = 0;
        int i2 = 0;
        int n5 = width;
        while (turn(n5 >= 2))
        {
            n5 = n5 >> 1;
            i++;
        }
        int n6 = 1;
        for (int i3 = 0; turn(i3 < i); i3++)
            n6 = n6 << 1;
        if (width != n6)
            i++;
        int n7 = height;
        while (turn(n7 >= 2))
        {
            n7 = n7 >> 1;
            i2++;
        }
        int n8 = 1;
        for (int i3 = 0; turn(i3 < i2); i3++)
            n8 = n8 << 1;
        if (height != n8)
            i2++;
        uint32_t width2 = int(width) >> 1;
        uint32_t height2 = int(height) >> 1;
        uint32_t width3 = int(width2) >> 1;
        uint32_t height3 = int(height2) >> 1;
        int n9 = int(width) >> 6;
        if (n9 <= 0)
            n9 = 1;
        uint32_t n10 = n9 >> 1;
        int n11 = n10;
        uint32_t n12 = n11;
        if (n11 <= 0)
            n12 = 1;
        uint32_t n13 = int(n12) >> 1;
        if (int(n13) <= 0)
            n13 = 1;
        uint32_t n14 = 0;
        uint32_t fixVramTop = 0;
        uint32_t n15 = kind * (width * height);
        int i3 = int(n15) >> 8;
        if (a8)
        {
            int n16 = i3 >> 2;
            i3 = (n16 >> 2) + (i3 + n16);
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
        if (n4 == 19 || !n4 || n4 == 1)
        {
            n14 = fixVramTop2;
            if (!n2)
            {
                if (n4)
                {
                    fixVramTop = self->fixVramTop;
                    self->fixVramTop = fixVramTop - 32;
                }
                else
                    fixVramTop = 0;
            }
            else
            {
                if (n4 == 19 && a13)
                    sceGifPkRefLoadImage(frame + 0x180, fixVramTop2 & 65535, 0, uint16_t(n10), n2, int(n15) >> 4, 0, 0, width2, height2);
                else
                    sceGifPkRefLoadImage(frame + 0x180, fixVramTop2 & 65535, n4 & 255, n9 & 65535, n2, int(n15) >> 4, 0, 0, width, height);
                int n16 = fixVramTop2 + i3;
                if (a8)
                {
                    if (a9)
                        sceGifPkRefLoadImage(frame + 0x180, n16 & 65535, n4 & 255, uint16_t(n12), a9.address, (int(kind * (width2 * height2))) >> 4, 0, 0, width2, height2);
                    int n17 = n16 + (i3 >> 2);
                    if (a10)
                        sceGifPkRefLoadImage(frame + 0x180, n17 & 65535, n4 & 255, uint16_t(n13), a10.address, (int(kind * (width3 * height3))) >> 4, 0, 0, width3, height3);
                }
                if (n4 == 19)
                {
                    self->fixVramTop -= 32;
                    fixVramTop = self->fixVramTop;
                    sceGifPkRefLoadImage(frame + 0x180, uint16_t(fixVramTop), 0, 1, n3, 64, 0, 0, 16, 16);
                    texture->tex0 = (uint64_t(int(fixVramTop)) << 37) | ((uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n4) << 20) | (uint64_t(int(n14)) | (uint64_t(n9) << 14)))) | 0x400000000) | 0x2000000000000000;
                }
                else
                {
                    texture->palette = 0;
                    texture->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n4) << 20) | (uint64_t(int(n14)) | (uint64_t(n9) << 14)))) | 0x400000000;
                }
            }
        }
        if (!n2)
        {
            if (n4 != 19)
                texture->tex0 = (uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n4) << 20) | (uint64_t(int(n14)) | (uint64_t(n9) << 14)))) | 0x400000000;
            else
                texture->tex0 = (uint64_t(int(fixVramTop)) << 37) | ((uint64_t(i2) << 30) | ((uint64_t(i) << 26) | ((uint64_t(n4) << 20) | (uint64_t(int(n14)) | (uint64_t(n9) << 14)))) | 0x400000000) | 0x2000000000000000;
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
        texture->width = width;
        texture->height = height;
        texture->kind = kind;
        texture->group = -1;
        if (kind > 0 && a8)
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
    DC_FUNCTION(0x132930, "EnterFixTextureZ__15CTextureManagerFPUc", void, CTextureManager_EnterFixTextureZ, (Pointer<CTextureManager> self, Pointer<int> readBuffer))
    {
        Frame<0xa0> frame;
        Pointer<uint32_t> out(frame + 0x90);
        int n = int((readBuffer + 4).address);
        int n2 = readBuffer[12];
        int width = *Pointer<uint16_t>(readBuffer.address + n2 + 36);
        int height = *Pointer<uint16_t>(readBuffer.address + n2 + 38);
        if (width != 640)
            return;
        if (height != 224)
            return;
        if (*Pointer<uint8_t>(readBuffer.address + n2 + 35) != 5)
            return;
        int n3 = readBuffer.address + n2 + 16 + *Pointer<uint16_t>(readBuffer.address + n2 + 28);
        int n4 = n3 + *Pointer<uint32_t>(readBuffer.address + n2 + 24);
        Pointer<CTexture> texture = CTextureManager_SearchTexture(self, n);
        strcpy(AddressOf(texture, name), n);
        texture->width = width;
        texture->height = height;
        texture->kind = 1;
        texture->group = 73;
        texture->tex0 = 0x2007fc0629b29180;
        sceGifPkInit(out.address, texData.address);
        int sceDmaGetChan2 = sceDmaGetChan(2);
        sceGifPkReset(out.address);
        sceGifPkRefLoadImage(out.address, 4480, 27, 10, n3, (width * height) >> 4, 0, 0, width, height);
        sceGifPkRefLoadImage(out.address, 16352, 0, 1, n4, 64, 0, 0, 16, 16);
        sceGifPkCnt(out.address, 0, 0, 0);
        sceGifPkOpenGifTag(out.address, *g_GiftagAD.as<Quad>());
        sceGifPkAddGsAD(out.address, 63, 0);
        sceGifPkCloseGifTag(out.address);
        sceGifPkEnd(out.address, 0, 0, 0);
        sceGifPkTerminate(out.address);
        FlushCache();
        if (n3)
            sceDmaSend(sceDmaGetChan2, out[1]);
        sceGsSyncPath(0);
    }
    DC_REPLACED(0x132930);

    // LoadImage(unsigned int *, int, int, int, i *, int, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x132e90, "LoadImage__FPUiiiiP1iiiii", int, LoadImage, (Pointer<int> out, int a1, int a2, int a3, int palette, int a5, int a6, int a7, int width, int height))
    {
        *out = 0x10000005;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0x50000005;
        out[4] = 4;
        out[5] = 0x10000000;
        out[6] = 14;
        out[7] = 0;
        uint64_t n = (uint64_t(a2) << 56) | ((uint64_t(a1) << 32) | (uint64_t(a3) << 48));
        out[8] = n;
        out[9] = int(n >> 32) & -1;
        out[10] = 80;
        out[11] = 0;
        uint64_t n2 = (uint64_t(a6) << 32) | (uint64_t(a7) << 48);
        out[12] = n2;
        out[13] = int(n2 >> 32) & -1;
        out[14] = 81;
        out[15] = 0;
        uint64_t n3 = uint64_t(width) | (uint64_t(height) << 32);
        out[16] = n3;
        out[17] = int(n3 >> 32) & -1;
        out[18] = 82;
        out[19] = 0;
        out[20] = 0;
        out[21] = 0;
        out[22] = 83;
        out[23] = 0;
        Pointer<int> words = out + 24;
        while (turn(a5 > 0))
        {
            int n4 = 16384;
            if (a5 < 16384)
                n4 = a5;
            *words = 0x10000001;
            words[1] = 0;
            words[2] = 0;
            words[3] = 0x50000001;
            words[4] = n4 | 32768;
            words[5] = 0x8000000;
            words[6] = 0;
            words[7] = 0;
            words[8] = n4 | 0x30000000;
            words[9] = palette;
            words[10] = 0;
            words[11] = n4 | 0x50000000;
            words += 12;
            palette += n4 << 4;
            a5 -= 16384;
        }
        return (int(words.address - out.address)) >> 2;
    }

    // CTextureManager::ReloadTexture(sceVif1Packet *, int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, sceVif1PkTerminate,
    // LoadImage and others.
    DC_FUNCTION(0x133070, "ReloadTexture__15CTextureManagerFP13sceVif1Packeti", void, CTextureManager_ReloadTexture, (Pointer<CTextureManager> self, Pointer<Vif1Packet> vif1Packet, int block))
    {
        Frame<0x110> frame;
        Pointer<ReloadTextureFrame> reloadTextureFrame(frame + 0x0);
        if (block < 0 || block >= 72)
        {
            self->reloadedBlock = -1;
            return;
        }
        if (self->reloadedBlock == block && self->blocks[block].loaded)
            return;
        sceVif1PkCnt(vif1Packet.address, 0);
        sceVif1PkOpenDirectCode(vif1Packet.address, 0);
        sceVif1PkOpenGifTag(vif1Packet.address, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet.address, 63, 0);
        sceVif1PkCloseGifTag(vif1Packet.address);
        sceVif1PkCloseDirectCode(vif1Packet.address);
        sceVif1PkTerminate(vif1Packet.address);
        int current = vif1Packet->current;
        uint32_t n = current;
        self->reloadedBlock = block;
        for (int block2 = 0; turn(block2 < 72); block2++)
        {
            if (block2 != block)
            {
                int vramEnd = self->blocks[block].vramEnd;
                if (self->blocks[block2].overwrittenTo < vramEnd)
                    self->blocks[block2].overwrittenTo = vramEnd;
            }
        }
        int overwrittenTo = self->blocks[block].overwrittenTo;
        int vramEnd = self->blocks[block].vramEnd;
        if (vramEnd >= overwrittenTo && overwrittenTo > 0)
        {
            if (self->blocks[block].vramStart >= overwrittenTo)
                overwrittenTo = vramEnd;
        }
        else
            overwrittenTo = vramEnd;
        self->blocks[block].overwrittenTo = 0;
        Pointer<CTexture> texture = AddressOf(self, textures[1]);
        int lastRecord = 1;
        while (turn(lastRecord < self->lastRecord))
        {
            if (texture->group == block)
            {
                reloadTextureFrame->tex0 = texture->tex0;
                if (overwrittenTo >= (uint16_t(reloadTextureFrame->tex0) & 16383) || !self->blocks[block].loaded)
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
            lastRecord++;
            texture++;
        }
        sceVif1PkReserve(vif1Packet.address, (int(current - n)) >> 2);
        self->blocks[block].loaded = 1;
        sceVif1PkCnt(vif1Packet.address, 0);
        sceVif1PkOpenDirectCode(vif1Packet.address, 0);
        sceVif1PkOpenGifTag(vif1Packet.address, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet.address, 63, 0);
        sceVif1PkCloseGifTag(vif1Packet.address);
        sceVif1PkCloseDirectCode(vif1Packet.address);
    }
    DC_REPLACED(0x133070);
}
