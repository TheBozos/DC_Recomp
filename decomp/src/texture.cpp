// CTextureManager: the loaded textures by name or index (methods at 0x131180.. in SCUS_971.11).
#include "dc/decomp/functions.h"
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
        constexpr uint32_t kTextureSize = 0x50;
        constexpr uint32_t kFindHandle = 0x131180; // int CTextureManager::(name lookup)(char *, int): not decompiled

        // CTexture *CTextureManager::GetTexture(int i): texture i, or the first when i is out of range.
        uint32_t texture(const Call &call, uint32_t self, int32_t i)
        {
            const int32_t count = static_cast<int32_t>(*Ptr<uint32_t>{call.ram, self});
            if (i < 0 || i >= count)
                return self + kTextures;
            return self + kTextures + static_cast<uint32_t>(i) * kTextureSize;
        }

        // int CTextureManager::GetTextureHandle(char *name, int): the lookup's index (guest code), -1 when not found.
        void handle(const Call &call, uint32_t from)
        {
            if (from != 0x131260)
            {
                call.open(0x10, {{31, 0}});
                if (call.callGuest(8, kFindHandle, 0x131260))
                    return;
            }
            if (static_cast<int64_t>(call.ctx->r[2].ud[0]) < 0)
                call.leave(2, 0xffffffffu);
            call.close(0x10, {{31, 0}});
        }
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
    DC_FUNCTION(0x1312d0, "GetTexture__15CTextureManagerFPci", int, CTextureManager_GetTexture2, (int self, int name, int a2))
    {
        int textureHandle = CTextureManager_GetTextureHandle(self, name, a2);
        if (textureHandle < 0)
            return 0;
        return CTextureManager_GetTexture(self, textureHandle);
    }

    namespace
    {
        constexpr uint32_t kSearch = 0x131320, kConv8to32 = 0x134530, kMemcpy = 0x1033b0, kPrintf = 0x104698,
                           kStrcpy = 0x105568;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t asr(uint32_t v, int n) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> n); }

        // The texture's TEX0 (at entry + 0x28): TBP0 sp+0xB8, TBW sp+0xA0, PSM s2, TW s3, TH s4, TCC; with the CLUT,
        // CBP sp+0xBC and CLD 1. Register for register as the original computes it.
        void tex0(const Call &call, bool clut)
        {
            auto &r = call.ctx->r;
            const uint32_t sp = call.sp();
            r[2].ud[0] = sx(word(call, sp + 0xb8));
            r[3] = r[2];
            r[2].ud[0] = sx(word(call, sp + 0xa0));
            r[2].ud[0] <<= 14;
            r[3].ud[0] |= r[2].ud[0];
            r[3].ud[0] |= sx(r[18].uw[0]) << 20;
            r[3].ud[0] |= sx(r[19].uw[0]) << 26;
            r[3].ud[0] |= sx(r[20].uw[0]) << 30;
            r[2].ud[0] = 4ull << 32;
            if (clut)
            {
                r[3].ud[0] |= r[2].ud[0];
                r[2].ud[0] = sx(word(call, sp + 0xbc));
                r[2].ud[0] <<= 37;
                r[3].ud[0] |= r[2].ud[0];
                r[2].ud[0] = 0x20000000ull << 32;
            }
            r[2].ud[0] |= r[3].ud[0];
            *Ptr<uint64_t>{call.ram, r[17].uw[0] + 0x28} = r[2].ud[0];
        }

        // The buffer's next free place (this + 0x4E38 + this->used * 16, used counted in quadwords) in register reg.
        void next(const Call &call, int reg)
        {
            auto &r = call.ctx->r;
            const uint32_t self = r[16].uw[0];
            r[3].ud[0] = sx(word(call, self + 0x4e3c) << 4);
            r[2].ud[0] = sx(word(call, self + 0x4e38));
            r[reg].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }

        // this->used += n (n in r2), r3 = n * 16.
        void use(const Call &call)
        {
            auto &r = call.ctx->r;
            const uint32_t self = r[16].uw[0];
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(word(call, self + 0x4e3c) + r[3].uw[0]);
            word(call, self + 0x4e3c) = r[2].uw[0];
        }
    }

    // void CTextureManager::EnterTexture(int id, char *name, u_char *image, int w, int h, int kind, u_char *clut,
    // int, int, u_char *mip1, u_char *mip2, u_char *, u_long, int raw): a texture by name (SearchTexture's entry, a
    // new one or the one already there): its log2 sizes, its image copied (or 8-bit expanded to 32: kind 0x13 and
    // not raw) into the manager's GS-image buffer with the two mips when asked, its CLUT, its TEX0 and the place of
    // its blocks in the manager's tables (this + 0x38 + id * 0x34), the name and sizes, the mip registers. Kinds: 4
    // PSMCT32, 3 PSMCT24, 1 PSMT8 (0x13); any other: nothing. A buffer overflow prints and stops for good, as the
    // original does. The word set once at the first call (0x3E80) and its flag left guest RAM for the native world.
    DC_FUNCTION(0x1313b0, "EnterTexture__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli", void, CTextureManager_EnterTexture, (Pointer<CTextureManager> self, int id, int name, int image, int w, int h, int kind, int clut, int a8, int a9, int mip1, int mip2, int a12, uint64_t a13, int raw))
    {
        uint32_t n = id;
        uint32_t n2 = name;
        uint32_t n3 = image;
        uint32_t n4 = kind;
        uint32_t n5 = clut;
        if (!*Pointer<int8_t>(name))
            return;
        int texture = CTextureManager_SearchTexture(self, n2);
        if (!n3 || !mip1)
            a9 = 0;
        int n6 = n4;
        int n7;
        if (n6 == 4)
            n7 = 0;
        else if (n6 == 3)
            n7 = 1;
        else
        {
            if (n6 != 1)
                return;
            n7 = 19;
        }
        int i = 0;
        int i2 = 0;
        int n8 = w;
        while (turn(n8 >= 2))
        {
            n8 = n8 >> 1;
            i++;
        }
        int n9 = 1;
        for (int i3 = 0; turn(i3 < i); i3++)
            n9 = n9 << 1;
        if (w != n9)
            i++;
        int n10 = h;
        while (turn(n10 >= 2))
        {
            n10 = n10 >> 1;
            i2++;
        }
        int n11 = 1;
        for (int i4 = 0; turn(i4 < i2); i4++)
            n11 = n11 << 1;
        if (h != n11)
            i2++;
        uint32_t n12 = w >> 1;
        uint32_t n13 = h >> 1;
        uint32_t n14 = w >> 6;
        if (int(n14) <= 0)
            n14 = 1;
        uint32_t n15 = 0;
        uint32_t n16 = 0;
        if (!world().textureEnterStarted)
        {
            world().textureEnterBase = 16000;
            world().textureEnterStarted = 1;
        }
        uint32_t n17 = n4 * (w * h);
        uint32_t n18 = int(n17) >> 8;
        uint32_t n19 = self.address;
        int n20 = *Pointer<uint32_t>(n19 + 20024) + (*Pointer<uint32_t>(n19 + 20028) << 4);
        int n21 = n;
        int n22 = n21 * 60 + self.address;
        uint32_t n23 = n22 + 56;
        int vramStart = Member(CTextureBlock, vramStart, uint32_t(n22 + 56));
        uint32_t n24 = n22 + 60;
        int vramEnd = Member(CTextureBlock, vramEnd, uint32_t(n22 + 60));
        if (n7 == 19 || !n7 || n7 == 1)
        {
            n15 = vramEnd;
            if (!n3)
            {
                vramStart += int(n18);
                vramEnd = vramStart;
                if (n7 != 19)
                    n16 = 0;
                else
                {
                    n16 = vramStart;
                    vramStart += 4;
                    vramEnd = vramStart;
                }
            }
            else
            {
                *Pointer<uint32_t>(texture + 56) = n20;
                if (n7 == 19 && !raw)
                    Conv8to32(w, h, n3, n20);
                else
                    memcpy(n20, n3, n17);
                int n25 = n18;
                vramEnd += n25;
                uint32_t n26 = self.address;
                *Pointer<uint32_t>(n26 + 20028) += n25 << 4;
                if (a9)
                {
                    uint32_t n27 = self.address;
                    int n28 = *Pointer<uint32_t>(n27 + 20024) + (*Pointer<uint32_t>(n27 + 20028) << 4);
                    *Pointer<uint32_t>(texture + 60) = n28;
                    if (n7 == 19 && !raw)
                        Conv8to32(n12, n13, mip1, n28);
                    else
                        memcpy(n28, mip1, int(n17) >> 2);
                    uint32_t n29 = int(n18) >> 2;
                    int n30 = n29;
                    int n31 = vramEnd + n30;
                    uint32_t n32 = self.address;
                    *Pointer<uint32_t>(n32 + 20028) += n30 << 4;
                    uint32_t n33 = self.address;
                    int n34 = *Pointer<uint32_t>(n33 + 20024) + (*Pointer<uint32_t>(n33 + 20028) << 4);
                    *Pointer<uint32_t>(texture + 64) = n34;
                    if (n7 == 19 && !raw)
                        Conv8to32(w >> 2, h >> 2, mip2, n34);
                    else
                        memcpy(n34, mip2, int(n17) >> 4);
                    int n35 = int(n29) >> 2;
                    vramEnd = n31 + n35;
                    uint32_t n36 = self.address;
                    *Pointer<uint32_t>(n36 + 20028) += n35 << 4;
                }
                if (n7 != 19)
                {
                    *Pointer<uint32_t>(texture + 72) = 0;
                    *Pointer<uint64_t>(texture + 40) = 0x400000000 | (uint64_t(int(n15)) | (uint64_t(int(n14)) << 14) | (uint64_t(n7) << 20) | (uint64_t(i) << 26) | (uint64_t(i2) << 30));
                }
                else
                {
                    *Pointer<uint32_t>(texture + 76) = 1;
                    n16 = vramEnd;
                    uint32_t n37 = self.address;
                    int n38 = *Pointer<uint32_t>(n37 + 20024) + (*Pointer<uint32_t>(n37 + 20028) << 4);
                    *Pointer<uint32_t>(texture + 72) = n38;
                    memcpy(n38, n5, 1024);
                    vramEnd += 4;
                    self->bufUsed += 64;
                    *Pointer<uint64_t>(texture + 40) = 0x2000000000000000 | (uint64_t(int(n15)) | (uint64_t(int(n14)) << 14) | (uint64_t(n7) << 20) | (uint64_t(i) << 26) | (uint64_t(i2) << 30) | 0x400000000 | (uint64_t(int(n16)) << 37));
                }
            }
        }
        if (!n3)
        {
            uint64_t n39 = uint64_t(int(n15)) | (uint64_t(int(n14)) << 14) | (uint64_t(n7) << 20) | (uint64_t(i) << 26) | (uint64_t(i2) << 30);
            uint64_t n40 = 0x400000000;
            if (n7 == 19)
            {
                n39 = n39 | 0x400000000 | (uint64_t(int(n16)) << 37);
                n40 = 0x2000000000000000;
            }
            *Pointer<uint64_t>(texture + 40) = n40 | n39;
        }
        // The blocks' end rounded up to a page (32 blocks), the slot's first and end blocks stored.
        int i5 = vramEnd & 31;
        if (vramEnd < 0 && i5)
            i5 -= 32;
        if (i5)
        {
            int n41 = 32 - i5;
            vramEnd += n41;
            uint32_t n42 = self.address;
            *Pointer<uint32_t>(n42 + 20028) += n41 << 4;
        }
        *Pointer<uint32_t>(n23) = vramStart;
        *Pointer<uint32_t>(n24) = vramEnd;
        if (int(self->bufUsed) >= int(self->bufSize))
        {
            printf(int(0x298eb0));
            do
            {
            } while (turn(true));
        }
        if (int(self->vramLimit) < int(*Pointer<uint32_t>(n24)))
        {
            printf(int(0x298ed0));
            printf(int(0x298ee8), n2, int(*Pointer<uint32_t>(n24)));
            do
            {
            } while (turn(true));
        }
        strcpy(texture + 8, n2);
        *Pointer<uint16_t>(texture + 2) = w;
        *Pointer<uint16_t>(texture + 4) = h;
        *Pointer<uint16_t>(texture + 6) = n4;
        *Pointer<uint16_t>(texture) = n;
        if (int(n4) > 0 && a9)
        {
            // MIPTBP1 at +0x30: the mips' blocks, or the caller's when it gives them (its bits 3-4 and 32-43).
            *Pointer<uint64_t>(texture + 48) = 0xffffff8800000368ull;
            if (a13)
                *Pointer<uint64_t>(texture + 48) = (((uint64_t(int(a13 >> 16) & 255) << 59) >> 62) << 19) | 872 | (uint64_t(int(a13 >> 32) & 65535 & 4095) << 32);
        }
        self->lastRecord = 195;
    }
}
