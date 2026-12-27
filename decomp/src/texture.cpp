// CTextureManager: the loaded textures by name or index (methods at 0x131180.. in SCUS_971.11).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kTextures = 0x10f8;  // the CTexture array (0x50 bytes each); the first is the fallback
        constexpr uint32_t kTextureSize = 0x50; // int CTextureManager::(name lookup)(char *, int): not decompiled

    }

    DC_FUNCTION(0x131290, "GetTexture__15CTextureManagerFi", Pointer<CTexture>, CTextureManager_GetTexture, (Pointer<CTextureManager> self, int textureHandle))
    {
        if (textureHandle >= 0 && textureHandle < int(self->lastRecord))
            return Pointer<CTexture>(self.address + kTextures + textureHandle * kTextureSize);
        return Pointer<CTexture>(self.address + kTextures);
    }

    DC_FUNCTION(0x131250, "GetTextureHandle__15CTextureManagerFPci", int, CTextureManager_GetTextureHandle, (Pointer<CTextureManager> self, Pointer<char> name, int group))
    {
        int textureName = CTextureManager_SearchTextureName(self, name, group);
        if (textureName < 0)
            return -1;
        return textureName;
    }

    // CTexture *CTextureManager::GetTexture(char *name, int): by name; nullptr when not found.
    DC_FUNCTION(0x1312d0, "GetTexture__15CTextureManagerFPci", Pointer<CTexture>, CTextureManager_GetTexture2, (Pointer<CTextureManager> self, Pointer<char> name, int group))
    {
        int textureHandle = CTextureManager_GetTextureHandle(self, name, group);
        if (textureHandle < 0)
            return nullptr;
        return CTextureManager_GetTexture(self, textureHandle);
    }

    // void CTextureManager::EnterTexture(int id, char *name, u_char *image, int w, int h, int kind, u_char *clut,
    // int, int, u_char *mip1, u_char *mip2, u_char *, u_long, int raw): a texture by name (SearchTexture's entry, a
    // new one or the one already there): its log2 sizes, its image copied (or 8-bit expanded to 32: kind 0x13 and
    // not raw) into the manager's GS-image buffer with the two mips when asked, its CLUT, its TEX0 and the place of
    // its blocks in the manager's tables (this + 0x38 + id * 0x34), the name and sizes, the mip registers. Kinds: 4
    // PSMCT32, 3 PSMCT24, 1 PSMT8 (0x13); any other: nothing. A buffer overflow prints and stops for good, as the
    // original does. The word set once at the first call (0x3E80) and its flag left guest RAM for the native world.
    DC_FUNCTION(0x1313b0, "EnterTexture__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli", void, CTextureManager_EnterTexture, (Pointer<CTextureManager> self, int id, Pointer<char> name, Pointer<char> image, int w, int h, int kind, Pointer<char> clut, int unused, int mipCount, Pointer<char> mip1, Pointer<char> mip2, Pointer<char> unused2, uint64_t tex1Bits, int raw))
    {
        uint32_t mip = image.address;
        if (!*name)
            return;
        Pointer<CTexture> texture = CTextureManager_SearchTexture(self, name.address);
        if (!mip || !mip1)
            mipCount = 0;
        int pixelStorage;
        switch (int(kind))
        {
        case 1:
            pixelStorage = 19;
            break;
        case 3:
            pixelStorage = 1;
            break;
        case 4:
            pixelStorage = 0;
            break;
        default:
            return;
        }
        int count = 0;
        int count2 = 0;
        int mipWidth = w;
        while (turn(mipWidth >= 2))
        {
            mipWidth = mipWidth >> 1;
            count++;
        }
        mipWidth = 1;
        for (int i = 0; turn(i < count); i++)
            mipWidth = mipWidth << 1;
        if (w != mipWidth)
            count++;
        mipWidth = h;
        while (turn(mipWidth >= 2))
        {
            mipWidth = mipWidth >> 1;
            count2++;
        }
        mipWidth = 1;
        for (int i = 0; turn(i < count2); i++)
            mipWidth = mipWidth << 1;
        if (h != mipWidth)
            count2++;
        uint32_t bufferWidth = w >> 6;
        if (int(bufferWidth) <= 0)
            bufferWidth = 1;
        uint32_t imageStart = 0;
        uint32_t clutStart = 0;
        if (!world().textureEnterStarted)
        {
            world().textureEnterBase = 16000;
            world().textureEnterStarted = 1;
        }
        uint32_t imageBytes = kind * (w * h);
        uint32_t blocks = int(imageBytes) >> 8;
        int pixels = self->bufBase + (self->bufUsed << 4);
        int vramStart = self->blocks[id].vramStart;
        int vramEnd = self->blocks[id].vramEnd;
        if (pixelStorage == 19 || !pixelStorage || pixelStorage == 1)
        {
            imageStart = vramEnd;
            if (!mip)
            {
                vramStart += int(blocks);
                vramEnd = vramStart;
                if (pixelStorage != 19)
                    clutStart = 0;
                else
                {
                    clutStart = vramStart;
                    vramStart += 4;
                    vramEnd = vramStart;
                }
            }
            else
            {
                texture->pixels = Pointer<char>(pixels);
                if (pixelStorage == 19 && !raw)
                    Conv8to32(w, h, mip, pixels);
                else
                    memcpy(pixels, mip, imageBytes);
                mipWidth = blocks;
                vramEnd += mipWidth;
                self->bufUsed += mipWidth << 4;
                if (mipCount)
                {
                    pixels = self->bufBase + (self->bufUsed << 4);
                    texture->pixels1 = Pointer<char>(pixels);
                    if (pixelStorage == 19 && !raw)
                        Conv8to32(w >> 1, h >> 1, mip1, pixels);
                    else
                        memcpy(pixels, mip1, int(imageBytes) >> 2);
                    blocks = int(blocks) >> 2;
                    mipWidth = vramEnd + blocks;
                    self->bufUsed += blocks << 4;
                    pixels = self->bufBase + (self->bufUsed << 4);
                    texture->pixels2 = Pointer<char>(pixels);
                    if (pixelStorage == 19 && !raw)
                        Conv8to32(w >> 2, h >> 2, mip2, pixels);
                    else
                        memcpy(pixels, mip2, int(imageBytes) >> 4);
                    int quarterBlocks = int(blocks) >> 2;
                    vramEnd = mipWidth + quarterBlocks;
                    self->bufUsed += quarterBlocks << 4;
                }
                if (pixelStorage != 19)
                {
                    texture->palette = 0;
                    texture->tex0 = 0x400000000 | (uint64_t(int(imageStart)) | (uint64_t(int(bufferWidth)) << 14) | (uint64_t(pixelStorage) << 20) | (uint64_t(count) << 26) | (uint64_t(count2) << 30));
                }
                else
                {
                    texture->preSwizzled = 1;
                    clutStart = vramEnd;
                    int palette = self->bufBase + (self->bufUsed << 4);
                    texture->palette = palette;
                    memcpy(palette, clut.address, 1024);
                    vramEnd += 4;
                    self->bufUsed += 64;
                    texture->tex0 = 0x2000000000000000 | (uint64_t(int(imageStart)) | (uint64_t(int(bufferWidth)) << 14) | (uint64_t(pixelStorage) << 20) | (uint64_t(count) << 26) | (uint64_t(count2) << 30) | 0x400000000 | (uint64_t(int(clutStart)) << 37));
                }
            }
        }
        if (!mip)
        {
            uint64_t tex0Image = uint64_t(int(imageStart)) | (uint64_t(int(bufferWidth)) << 14) | (uint64_t(pixelStorage) << 20) | (uint64_t(count) << 26) | (uint64_t(count2) << 30);
            uint64_t tex0Clut = 0x400000000;
            if (pixelStorage == 19)
            {
                tex0Image = tex0Image | 0x400000000 | (uint64_t(int(clutStart)) << 37);
                tex0Clut = 0x2000000000000000;
            }
            texture->tex0 = tex0Clut | tex0Image;
        }
        // The blocks' end rounded up to a page (32 blocks), the slot's first and end blocks stored.
        int i = vramEnd & 31;
        if (vramEnd < 0 && i)
            i -= 32;
        if (i)
        {
            pixelStorage = 32 - i;
            vramEnd += pixelStorage;
            self->bufUsed += pixelStorage << 4;
        }
        self->blocks[id].vramStart = vramStart;
        self->blocks[id].vramEnd = vramEnd;
        if (int(self->bufUsed) >= self->bufSize)
        {
            printf("texture buffer over!!\n");
            for (;;)
                loopTurned();
        }
        if (self->vramLimit < self->blocks[id].vramEnd)
        {
            printf("VRAM is not enough\n");
            printf("%s %d\n", name.address, self->blocks[id].vramEnd);
            for (;;)
                loopTurned();
        }
        strcpy(AddressOf(texture, name), name.address);
        texture->width = w;
        texture->height = h;
        texture->kind = kind;
        texture->group = id;
        if (int(kind) > 0 && mipCount)
        {
            // MIPTBP1 at +0x30: the mips' blocks, or the caller's when it gives them (its bits 3-4 and 32-43).
            texture->tex1 = 0xffffff8800000368ull;
            if (tex1Bits)
                texture->tex1 = (((uint64_t(int(tex1Bits >> 16) & 255) << 59) >> 62) << 19) | 872 | (uint64_t(int(tex1Bits >> 32) & 65535 & 4095) << 32);
        }
        self->lastRecord = 195;
    }
}
