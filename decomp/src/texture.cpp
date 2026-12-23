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
        int n;
        switch (int(kind))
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
        int count = 0;
        int count2 = 0;
        int n2 = w;
        while (turn(n2 >= 2))
        {
            n2 = n2 >> 1;
            count++;
        }
        n2 = 1;
        for (int i = 0; turn(i < count); i++)
            n2 = n2 << 1;
        if (w != n2)
            count++;
        n2 = h;
        while (turn(n2 >= 2))
        {
            n2 = n2 >> 1;
            count2++;
        }
        n2 = 1;
        for (int i = 0; turn(i < count2); i++)
            n2 = n2 << 1;
        if (h != n2)
            count2++;
        uint32_t n3 = w >> 6;
        if (int(n3) <= 0)
            n3 = 1;
        uint32_t n4 = 0;
        uint32_t n5 = 0;
        if (!world().textureEnterStarted)
        {
            world().textureEnterBase = 16000;
            world().textureEnterStarted = 1;
        }
        uint32_t n6 = kind * (w * h);
        uint32_t n7 = int(n6) >> 8;
        int pixels = self->bufBase + (self->bufUsed << 4);
        int vramStart = self->blocks[id].vramStart;
        int vramEnd = self->blocks[id].vramEnd;
        if (n == 19 || !n || n == 1)
        {
            n4 = vramEnd;
            if (!mip)
            {
                vramStart += int(n7);
                vramEnd = vramStart;
                if (n != 19)
                    n5 = 0;
                else
                {
                    n5 = vramStart;
                    vramStart += 4;
                    vramEnd = vramStart;
                }
            }
            else
            {
                texture->pixels = Pointer<char>(pixels);
                if (n == 19 && !raw)
                    Conv8to32(w, h, mip, pixels);
                else
                    memcpy(pixels, mip, n6);
                n2 = n7;
                vramEnd += n2;
                self->bufUsed += n2 << 4;
                if (mipCount)
                {
                    pixels = self->bufBase + (self->bufUsed << 4);
                    texture->pixels1 = Pointer<char>(pixels);
                    if (n == 19 && !raw)
                        Conv8to32(w >> 1, h >> 1, mip1, pixels);
                    else
                        memcpy(pixels, mip1, int(n6) >> 2);
                    n7 = int(n7) >> 2;
                    n2 = vramEnd + n7;
                    self->bufUsed += n7 << 4;
                    pixels = self->bufBase + (self->bufUsed << 4);
                    texture->pixels2 = Pointer<char>(pixels);
                    if (n == 19 && !raw)
                        Conv8to32(w >> 2, h >> 2, mip2, pixels);
                    else
                        memcpy(pixels, mip2, int(n6) >> 4);
                    int n8 = int(n7) >> 2;
                    vramEnd = n2 + n8;
                    self->bufUsed += n8 << 4;
                }
                if (n != 19)
                {
                    texture->palette = 0;
                    texture->tex0 = 0x400000000 | (uint64_t(int(n4)) | (uint64_t(int(n3)) << 14) | (uint64_t(n) << 20) | (uint64_t(count) << 26) | (uint64_t(count2) << 30));
                }
                else
                {
                    texture->preSwizzled = 1;
                    n5 = vramEnd;
                    int palette = self->bufBase + (self->bufUsed << 4);
                    texture->palette = palette;
                    memcpy(palette, clut.address, 1024);
                    vramEnd += 4;
                    self->bufUsed += 64;
                    texture->tex0 = 0x2000000000000000 | (uint64_t(int(n4)) | (uint64_t(int(n3)) << 14) | (uint64_t(n) << 20) | (uint64_t(count) << 26) | (uint64_t(count2) << 30) | 0x400000000 | (uint64_t(int(n5)) << 37));
                }
            }
        }
        if (!mip)
        {
            uint64_t n8 = uint64_t(int(n4)) | (uint64_t(int(n3)) << 14) | (uint64_t(n) << 20) | (uint64_t(count) << 26) | (uint64_t(count2) << 30);
            uint64_t n9 = 0x400000000;
            if (n == 19)
            {
                n8 = n8 | 0x400000000 | (uint64_t(int(n5)) << 37);
                n9 = 0x2000000000000000;
            }
            texture->tex0 = n9 | n8;
        }
        // The blocks' end rounded up to a page (32 blocks), the slot's first and end blocks stored.
        int i = vramEnd & 31;
        if (vramEnd < 0 && i)
            i -= 32;
        if (i)
        {
            n = 32 - i;
            vramEnd += n;
            self->bufUsed += n << 4;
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
