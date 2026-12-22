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

    DC_FUNCTION(0x131290, "GetTexture__15CTextureManagerFi", int, CTextureManager_GetTexture, (int self, int a1))
    {
        uint32_t n = self;
        if (a1 >= 0 && a1 < int(*Pointer<uint32_t>(n)))
            return n + kTextures + a1 * kTextureSize;
        return n + kTextures;
    }

    DC_FUNCTION(0x131250, "GetTextureHandle__15CTextureManagerFPci", int, CTextureManager_GetTextureHandle, (int self, int a1, int a2))
    {
        int textureName = CTextureManager_SearchTextureName(self, a1, a2);
        if (textureName < 0)
            return -1;
        return textureName;
    }

    // CTexture *CTextureManager::GetTexture(char *name, int): by name; nullptr when not found.
    DC_FUNCTION(0x1312d0, "GetTexture__15CTextureManagerFPci", int, CTextureManager_GetTexture2, (int self, int name2, int a2))
    {
        int textureHandle = CTextureManager_GetTextureHandle(self, name2, a2);
        if (textureHandle < 0)
            return 0;
        return CTextureManager_GetTexture(self, textureHandle);
    }

    // void CTextureManager::EnterTexture(int id, char *name, u_char *image, int w, int h, int kind, u_char *clut,
    // int, int, u_char *mip1, u_char *mip2, u_char *, u_long, int raw): a texture by name (SearchTexture's entry, a
    // new one or the one already there): its log2 sizes, its image copied (or 8-bit expanded to 32: kind 0x13 and
    // not raw) into the manager's GS-image buffer with the two mips when asked, its CLUT, its TEX0 and the place of
    // its blocks in the manager's tables (this + 0x38 + id * 0x34), the name and sizes, the mip registers. Kinds: 4
    // PSMCT32, 3 PSMCT24, 1 PSMT8 (0x13); any other: nothing. A buffer overflow prints and stops for good, as the
    // original does. The word set once at the first call (0x3E80) and its flag left guest RAM for the native world.
    DC_FUNCTION(0x1313b0, "EnterTexture__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli", void, CTextureManager_EnterTexture, (Pointer<CTextureManager> self, int id, int name2, int image, int w, int h, int kind, int clut, int a8, int a9, int mip1, int mip2, int a12, uint64_t a13, int raw))
    {
        uint32_t n = name2;
        uint32_t n2 = image;
        uint32_t n3 = kind;
        uint32_t n4 = clut;
        if (!*Pointer<int8_t>(name2))
            return;
        int texture = CTextureManager_SearchTexture(self, n);
        if (!n2 || !mip1)
            a9 = 0;
        int n5 = n3;
        int n6;
        if (n5 == 4)
            n6 = 0;
        else if (n5 == 3)
            n6 = 1;
        else
        {
            if (n5 != 1)
                return;
            n6 = 19;
        }
        int i = 0;
        int i2 = 0;
        int n7 = w;
        while (turn(n7 >= 2))
        {
            n7 = n7 >> 1;
            i++;
        }
        int n8 = 1;
        for (int i3 = 0; turn(i3 < i); i3++)
            n8 = n8 << 1;
        if (w != n8)
            i++;
        int n9 = h;
        while (turn(n9 >= 2))
        {
            n9 = n9 >> 1;
            i2++;
        }
        int n10 = 1;
        for (int i3 = 0; turn(i3 < i2); i3++)
            n10 = n10 << 1;
        if (h != n10)
            i2++;
        uint32_t n11 = w >> 1;
        uint32_t n12 = h >> 1;
        uint32_t n13 = w >> 6;
        if (int(n13) <= 0)
            n13 = 1;
        uint32_t n14 = 0;
        uint32_t n15 = 0;
        if (!world().textureEnterStarted)
        {
            world().textureEnterBase = 16000;
            world().textureEnterStarted = 1;
        }
        uint32_t n16 = n3 * (w * h);
        uint32_t n17 = int(n16) >> 8;
        int n18 = self->bufBase + (self->bufUsed << 4);
        int vramStart = self->blocks[id].vramStart;
        int vramEnd = self->blocks[id].vramEnd;
        if (n6 == 19 || !n6 || n6 == 1)
        {
            n14 = vramEnd;
            if (!n2)
            {
                vramStart += int(n17);
                vramEnd = vramStart;
                if (n6 != 19)
                    n15 = 0;
                else
                {
                    n15 = vramStart;
                    vramStart += 4;
                    vramEnd = vramStart;
                }
            }
            else
            {
                *Pointer<uint32_t>(texture + 56) = n18;
                if (n6 == 19 && !raw)
                    Conv8to32(w, h, n2, n18);
                else
                    memcpy(n18, n2, n16);
                int n19 = n17;
                vramEnd += n19;
                self->bufUsed += n19 << 4;
                if (a9)
                {
                    int n20 = self->bufBase + (self->bufUsed << 4);
                    *Pointer<uint32_t>(texture + 60) = n20;
                    if (n6 == 19 && !raw)
                        Conv8to32(n11, n12, mip1, n20);
                    else
                        memcpy(n20, mip1, int(n16) >> 2);
                    uint32_t n21 = int(n17) >> 2;
                    int n22 = n21;
                    int n23 = vramEnd + n22;
                    self->bufUsed += n22 << 4;
                    int n24 = self->bufBase + (self->bufUsed << 4);
                    *Pointer<uint32_t>(texture + 64) = n24;
                    if (n6 == 19 && !raw)
                        Conv8to32(w >> 2, h >> 2, mip2, n24);
                    else
                        memcpy(n24, mip2, int(n16) >> 4);
                    int n25 = int(n21) >> 2;
                    vramEnd = n23 + n25;
                    self->bufUsed += n25 << 4;
                }
                if (n6 != 19)
                {
                    *Pointer<uint32_t>(texture + 72) = 0;
                    *Pointer<uint64_t>(texture + 40) = 0x400000000 | (uint64_t(int(n14)) | (uint64_t(int(n13)) << 14) | (uint64_t(n6) << 20) | (uint64_t(i) << 26) | (uint64_t(i2) << 30));
                }
                else
                {
                    *Pointer<uint32_t>(texture + 76) = 1;
                    n15 = vramEnd;
                    int n20 = self->bufBase + (self->bufUsed << 4);
                    *Pointer<uint32_t>(texture + 72) = n20;
                    memcpy(n20, n4, 1024);
                    vramEnd += 4;
                    self->bufUsed += 64;
                    *Pointer<uint64_t>(texture + 40) = 0x2000000000000000 | (uint64_t(int(n14)) | (uint64_t(int(n13)) << 14) | (uint64_t(n6) << 20) | (uint64_t(i) << 26) | (uint64_t(i2) << 30) | 0x400000000 | (uint64_t(int(n15)) << 37));
                }
            }
        }
        if (!n2)
        {
            uint64_t n19 = uint64_t(int(n14)) | (uint64_t(int(n13)) << 14) | (uint64_t(n6) << 20) | (uint64_t(i) << 26) | (uint64_t(i2) << 30);
            uint64_t n20 = 0x400000000;
            if (n6 == 19)
            {
                n19 = n19 | 0x400000000 | (uint64_t(int(n15)) << 37);
                n20 = 0x2000000000000000;
            }
            *Pointer<uint64_t>(texture + 40) = n20 | n19;
        }
        // The blocks' end rounded up to a page (32 blocks), the slot's first and end blocks stored.
        int i3 = vramEnd & 31;
        if (vramEnd < 0 && i3)
            i3 -= 32;
        if (i3)
        {
            int n19 = 32 - i3;
            vramEnd += n19;
            self->bufUsed += n19 << 4;
        }
        self->blocks[id].vramStart = vramStart;
        self->blocks[id].vramEnd = vramEnd;
        if (int(self->bufUsed) >= self->bufSize)
        {
            printf(int(0x298eb0 /* "texture buffer over!!\n" */));
            do
            {
            } while (turn(true));
        }
        if (self->vramLimit < self->blocks[id].vramEnd)
        {
            printf(int(0x298ed0 /* "VRAM is not enough\n" */));
            printf(int(0x298ee8 /* "%s %d\n" */), n, int(self->blocks[id].vramEnd));
            do
            {
            } while (turn(true));
        }
        strcpy(texture + 8, n);
        *Pointer<uint16_t>(texture + 2) = w;
        *Pointer<uint16_t>(texture + 4) = h;
        *Pointer<uint16_t>(texture + 6) = n3;
        *Pointer<uint16_t>(texture) = id;
        if (int(n3) > 0 && a9)
        {
            // MIPTBP1 at +0x30: the mips' blocks, or the caller's when it gives them (its bits 3-4 and 32-43).
            *Pointer<uint64_t>(texture + 48) = 0xffffff8800000368ull;
            if (a13)
                *Pointer<uint64_t>(texture + 48) = (((uint64_t(int(a13 >> 16) & 255) << 59) >> 62) << 19) | 872 | (uint64_t(int(a13 >> 32) & 65535 & 4095) << 32);
        }
        self->lastRecord = 195;
    }
}
