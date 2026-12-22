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
        uint32_t n = self.address;
        if (textureHandle >= 0 && textureHandle < int(*Pointer<uint32_t>(n)))
            return Pointer<CTexture>(n + kTextures + textureHandle * kTextureSize);
        return Pointer<CTexture>(n + kTextures);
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
    DC_FUNCTION(0x1313b0, "EnterTexture__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli", void, CTextureManager_EnterTexture, (Pointer<CTextureManager> self, int id, Pointer<char> name, Pointer<char> image, int w, int h, int kind, Pointer<char> clut, int a8, int a9, Pointer<char> mip1, Pointer<char> mip2, Pointer<char> a12, uint64_t a13, int raw))
    {
        uint32_t n = name.address;
        uint32_t mip = image.address;
        uint32_t kind2 = kind;
        uint32_t n2 = clut.address;
        if (!*name)
            return;
        Pointer<CTexture> texture = CTextureManager_SearchTexture(self, n);
        if (!mip || !mip1)
            a9 = 0;
        int n3;
        switch (int(kind2))
        {
        case 1:
            n3 = 19;
            break;
        case 3:
            n3 = 1;
            break;
        case 4:
            n3 = 0;
            break;
        default:
            return;
        }
        int i = 0;
        int i2 = 0;
        int n4 = w;
        while (turn(n4 >= 2))
        {
            n4 = n4 >> 1;
            i++;
        }
        int n5 = 1;
        for (int i3 = 0; turn(i3 < i); i3++)
            n5 = n5 << 1;
        if (w != n5)
            i++;
        int n6 = h;
        while (turn(n6 >= 2))
        {
            n6 = n6 >> 1;
            i2++;
        }
        int n7 = 1;
        for (int i3 = 0; turn(i3 < i2); i3++)
            n7 = n7 << 1;
        if (h != n7)
            i2++;
        uint32_t w2 = w >> 1;
        uint32_t h2 = h >> 1;
        uint32_t n8 = w >> 6;
        if (int(n8) <= 0)
            n8 = 1;
        uint32_t n9 = 0;
        uint32_t n10 = 0;
        if (!world().textureEnterStarted)
        {
            world().textureEnterBase = 16000;
            world().textureEnterStarted = 1;
        }
        uint32_t n11 = kind2 * (w * h);
        uint32_t n12 = int(n11) >> 8;
        int pixels = self->bufBase + (self->bufUsed << 4);
        int vramStart = self->blocks[id].vramStart;
        int vramEnd = self->blocks[id].vramEnd;
        if (n3 == 19 || !n3 || n3 == 1)
        {
            n9 = vramEnd;
            if (!mip)
            {
                vramStart += int(n12);
                vramEnd = vramStart;
                if (n3 != 19)
                    n10 = 0;
                else
                {
                    n10 = vramStart;
                    vramStart += 4;
                    vramEnd = vramStart;
                }
            }
            else
            {
                texture->pixels = Pointer<char>(pixels);
                if (n3 == 19 && !raw)
                    Conv8to32(w, h, mip, pixels);
                else
                    memcpy(pixels, mip, n11);
                int n13 = n12;
                vramEnd += n13;
                self->bufUsed += n13 << 4;
                if (a9)
                {
                    int pixels1 = self->bufBase + (self->bufUsed << 4);
                    texture->pixels1 = Pointer<char>(pixels1);
                    if (n3 == 19 && !raw)
                        Conv8to32(w2, h2, mip1, pixels1);
                    else
                        memcpy(pixels1, mip1, int(n11) >> 2);
                    uint32_t n14 = int(n12) >> 2;
                    int n15 = n14;
                    int n16 = vramEnd + n15;
                    self->bufUsed += n15 << 4;
                    int pixels2 = self->bufBase + (self->bufUsed << 4);
                    texture->pixels2 = Pointer<char>(pixels2);
                    if (n3 == 19 && !raw)
                        Conv8to32(w >> 2, h >> 2, mip2, pixels2);
                    else
                        memcpy(pixels2, mip2, int(n11) >> 4);
                    int n17 = int(n14) >> 2;
                    vramEnd = n16 + n17;
                    self->bufUsed += n17 << 4;
                }
                if (n3 != 19)
                {
                    texture->palette = 0;
                    texture->tex0 = 0x400000000 | (uint64_t(int(n9)) | (uint64_t(int(n8)) << 14) | (uint64_t(n3) << 20) | (uint64_t(i) << 26) | (uint64_t(i2) << 30));
                }
                else
                {
                    texture->preSwizzled = 1;
                    n10 = vramEnd;
                    int palette = self->bufBase + (self->bufUsed << 4);
                    texture->palette = palette;
                    memcpy(palette, n2, 1024);
                    vramEnd += 4;
                    self->bufUsed += 64;
                    texture->tex0 = 0x2000000000000000 | (uint64_t(int(n9)) | (uint64_t(int(n8)) << 14) | (uint64_t(n3) << 20) | (uint64_t(i) << 26) | (uint64_t(i2) << 30) | 0x400000000 | (uint64_t(int(n10)) << 37));
                }
            }
        }
        if (!mip)
        {
            uint64_t n13 = uint64_t(int(n9)) | (uint64_t(int(n8)) << 14) | (uint64_t(n3) << 20) | (uint64_t(i) << 26) | (uint64_t(i2) << 30);
            uint64_t n14 = 0x400000000;
            if (n3 == 19)
            {
                n13 = n13 | 0x400000000 | (uint64_t(int(n10)) << 37);
                n14 = 0x2000000000000000;
            }
            texture->tex0 = n14 | n13;
        }
        // The blocks' end rounded up to a page (32 blocks), the slot's first and end blocks stored.
        int i3 = vramEnd & 31;
        if (vramEnd < 0 && i3)
            i3 -= 32;
        if (i3)
        {
            int n13 = 32 - i3;
            vramEnd += n13;
            self->bufUsed += n13 << 4;
        }
        self->blocks[id].vramStart = vramStart;
        self->blocks[id].vramEnd = vramEnd;
        if (int(self->bufUsed) >= self->bufSize)
        {
            printf(0x298eb0 /* "texture buffer over!!\n" */);
            do
            {
            } while (turn(true));
        }
        if (self->vramLimit < self->blocks[id].vramEnd)
        {
            printf(0x298ed0 /* "VRAM is not enough\n" */);
            printf(0x298ee8 /* "%s %d\n" */, n, self->blocks[id].vramEnd);
            do
            {
            } while (turn(true));
        }
        strcpy(AddressOf(texture, name), n);
        texture->width = w;
        texture->height = h;
        texture->kind = kind2;
        texture->group = id;
        if (int(kind2) > 0 && a9)
        {
            // MIPTBP1 at +0x30: the mips' blocks, or the caller's when it gives them (its bits 3-4 and 32-43).
            texture->tex1 = 0xffffff8800000368ull;
            if (a13)
                texture->tex1 = (((uint64_t(int(a13 >> 16) & 255) << 59) >> 62) << 19) | 872 | (uint64_t(int(a13 >> 32) & 65535 & 4095) << 32);
        }
        self->lastRecord = 195;
    }
}
