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
    DC_ROUTINE(0x1312d0, "GetTexture__15CTextureManagerFPci", calls, v0)
    {
        switch (call.from)
        {
        case 0x1312e8: goto found;
        case 0x13130c: goto done;
        default: break;
        }
        call.open(0x20, {{31, 0x10}, {16, 0}});
        call.leaveCopy(16, 4); // this, kept across the call
        if (call.callSite(8, 0x131250, 0x1312e8))
            return;
        handle(call, 0);
        if (call.left())
            return;
    found:
        if (static_cast<int64_t>(call.ctx->r[2].ud[0]) < 0)
            call.ctx->r[2] = {};
        else
        {
            call.leaveCopy(4, 16), call.leaveCopy(5, 2); // GetTexture(this, handle)
            if (call.callSite(8, 0x131290, 0x13130c))
                return;
            call.ret(texture(call, call.ctx->r[16].uw[0], static_cast<int32_t>(call.ctx->r[5].uw[0])));
        }
    done:
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x1312d0, 0x1312e8, 0x13130c);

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
    DC_ROUTINE(0x1313b0, "EnterTexture__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli", calls, none)
    {
        auto &r = call.ctx->r;
        World &wd = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
            {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto sp = [&] { return call.sp(); };
        const auto arg = [&](uint32_t off) { return sx(word(call, sp() + off)); };
        switch (call.from)
        {
        case 0x131414: goto found;
        case 0x1314a4: goto wideHalve;
        case 0x1314c8: goto wideDouble;
        case 0x1314f4: goto highHalve;
        case 0x131518: goto highDouble;
        case 0x131680:
        case 0x13169c: goto imageCopied;
        case 0x131700:
        case 0x131720: goto mip1Copied;
        case 0x131784:
        case 0x1317a4: goto mip2Copied;
        case 0x1317fc: goto clutCopied;
        case 0x131a40: goto fullHalt;
        case 0x131a70: goto oversizeSaid;
        case 0x131a8c: goto oversizeHalt;
        case 0x131aa4: goto named;
        default: break;
        }
        call.open(0x150, saves);
        r[16] = r[4];
        word(call, sp() + 0x14c) = r[5].uw[0];
        word(call, sp() + 0x148) = r[6].uw[0];
        word(call, sp() + 0x144) = r[7].uw[0];
        r[23] = r[8];
        r[30] = r[9];
        word(call, sp() + 0x140) = r[10].uw[0];
        word(call, sp() + 0x13c) = r[11].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[6].uw[0]}));
        if (r[3].ud[0] == 0)
            goto done;
        r[5].ud[0] = arg(0x148);
        if (call.callGuest(8, kSearch, 0x131414))
            return;
    found:
        r[17] = r[2];
        r[3].ud[0] = arg(0x144);
        if (r[3].ud[0] == 0 || (r[3].ud[0] = arg(0x160)) == 0)
            word(call, sp() + 0x158) = 0; // no image or no first mip: no mips
        r[4].ud[0] = 4;
        r[3].ud[0] = arg(0x140);
        if (r[3].ud[0] == r[4].ud[0])
            r[18] = r[0]; // PSMCT32
        else if (r[4].ud[0] = 3, r[3].ud[0] == r[4].ud[0])
            r[18].ud[0] = 1; // PSMCT24
        else if (r[4].ud[0] = 1, r[3].ud[0] == r[4].ud[0])
            r[18].ud[0] = 0x13; // PSMT8
        else
            goto done;
        // log2 of w (rounded up) in s3, of h in s4.
        r[19] = r[0];
        r[20] = r[0];
        r[3] = r[23];
        goto wideTest;
        for (;;)
        {
        wideHalve:
            r[3].ud[0] = sx(asr(r[3].uw[0], 1));
            r[19].ud[0] = sx(r[19].uw[0] + 1);
        wideTest:
            r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x1314a4))
                return;
        }
        r[3].ud[0] = 1;
        r[4] = r[0];
        goto wideCount;
        for (;;)
        {
        wideDouble:
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        wideCount:
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1314c8))
                return;
        }
        if (r[23].ud[0] != r[3].ud[0])
            r[19].ud[0] = sx(r[19].uw[0] + 1);
        r[3] = r[30];
        goto highTest;
        for (;;)
        {
        highHalve:
            r[3].ud[0] = sx(asr(r[3].uw[0], 1));
            r[20].ud[0] = sx(r[20].uw[0] + 1);
        highTest:
            r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x1314f4))
                return;
        }
        r[3].ud[0] = 1;
        r[4] = r[0];
        goto highCount;
        for (;;)
        {
        highDouble:
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        highCount:
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x131518))
                return;
        }
        if (r[30].ud[0] != r[3].ud[0])
            r[20].ud[0] = sx(r[20].uw[0] + 1);

        // The mips' sizes, the buffer width, the image's size in bytes (sp + 0xF0) and quadwords (sp + 0xC0).
        r[2].ud[0] = sx(asr(r[23].uw[0], 1));
        word(call, sp() + 0xd0) = r[2].uw[0];
        r[2].ud[0] = sx(asr(r[30].uw[0], 1));
        word(call, sp() + 0xe0) = r[2].uw[0];
        r[2].ud[0] = sx(asr(r[23].uw[0], 6));
        word(call, sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = arg(0xa0);
        if (sd(r[2].ud[0]) <= 0)
        {
            r[2].ud[0] = 1;
            word(call, sp() + 0xa0) = 1;
        }
        word(call, sp() + 0xb8) = 0;
        word(call, sp() + 0xbc) = 0;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(wd.textureEnterStarted)));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x3e80;
            wd.textureEnterBase = 0x3e80;
            r[2].ud[0] = 1;
            wd.textureEnterStarted = 1;
        }
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[23].uw[0], r[30].uw[0]);
        r[2].ud[0] = arg(0x140);
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        word(call, sp() + 0xf0) = r[2].uw[0];
        r[2].ud[0] = arg(0xf0);
        r[2].ud[0] = sx(asr(r[2].uw[0], 8));
        word(call, sp() + 0xc0) = r[2].uw[0];
        next(call, 7);
        // The id's slot in the manager's tables: its first block (s5, at sp+0x110) and its end (s6, at sp+0x120).
        r[2].ud[0] = arg(0x14c);
        r[3].ud[0] = sx((((r[2].uw[0] << 4) - r[2].uw[0]) << 2) + r[16].uw[0]);
        word(call, sp() + 0x110) = r[3].uw[0] + 0x38;
        r[21].ud[0] = sx(DC_MEMBER(CTextureBlock, vramStart, call.ram, r[3].uw[0] + 0x38));
        word(call, sp() + 0x120) = r[3].uw[0] + 0x3c;
        r[22].ud[0] = sx(DC_MEMBER(CTextureBlock, vramEnd, call.ram, r[3].uw[0] + 0x3c));
        r[2].ud[0] = 0x13;
        if (!(r[18].ud[0] != r[2].ud[0] && r[18].ud[0] != 0 && (r[2].ud[0] = 1, r[18].ud[0] != r[2].ud[0])))
        {
            word(call, sp() + 0xb8) = r[22].uw[0];
            r[2].ud[0] = arg(0x144);
            if (r[2].ud[0] == 0)
            {
                // No image: only the blocks reserved (and the CLUT's after them for PSMT8).
                r[2].ud[0] = arg(0xc0);
                r[21].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                r[22] = r[21];
                r[2].ud[0] = 0x13;
                if (r[18].ud[0] != r[2].ud[0])
                    word(call, sp() + 0xbc) = 0;
                else
                {
                    word(call, sp() + 0xbc) = r[21].uw[0];
                    r[21].ud[0] = sx(r[21].uw[0] + 4);
                    r[22] = r[21];
                }
                goto registers;
            }
            word(call, r[17].uw[0] + 0x38) = r[7].uw[0];
            r[2].ud[0] = 0x13;
            if (r[18].ud[0] == r[2].ud[0] && (r[2].ud[0] = arg(0x180)) == 0)
            {
                r[4] = r[23];
                r[5] = r[30];
                r[6].ud[0] = arg(0x144);
                if (call.callGuest(8, kConv8to32, 0x131680))
                    return;
            }
            else
            {
                r[4] = r[7];
                r[5].ud[0] = arg(0x144);
                r[6].ud[0] = arg(0xf0);
                if (call.callGuest(8, kMemcpy, 0x13169c))
                    return;
            }
        imageCopied:
            r[2].ud[0] = arg(0xc0);
            r[22].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            use(call);
            r[2].ud[0] = arg(0x158);
            if (r[2].ud[0] != 0)
            {
                next(call, 7);
                word(call, r[17].uw[0] + 0x3c) = r[7].uw[0];
                r[2].ud[0] = 0x13;
                if (r[18].ud[0] == r[2].ud[0] && (r[2].ud[0] = arg(0x180)) == 0)
                {
                    r[4].ud[0] = arg(0xd0);
                    r[5].ud[0] = arg(0xe0);
                    r[6].ud[0] = arg(0x160);
                    if (call.callGuest(8, kConv8to32, 0x131700))
                        return;
                }
                else
                {
                    r[2].ud[0] = arg(0xf0);
                    r[6].ud[0] = sx(asr(r[2].uw[0], 2));
                    r[4] = r[7];
                    r[5].ud[0] = arg(0x160);
                    if (call.callGuest(8, kMemcpy, 0x131720))
                        return;
                }
            mip1Copied:
                r[2].ud[0] = arg(0xc0);
                r[2].ud[0] = sx(asr(r[2].uw[0], 2));
                word(call, sp() + 0x100) = r[2].uw[0];
                r[2].ud[0] = arg(0x100);
                r[22].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                use(call);
                next(call, 7);
                word(call, r[17].uw[0] + 0x40) = r[7].uw[0];
                r[2].ud[0] = 0x13;
                if (r[18].ud[0] == r[2].ud[0] && (r[2].ud[0] = arg(0x180)) == 0)
                {
                    r[4].ud[0] = sx(asr(r[23].uw[0], 2));
                    r[5].ud[0] = sx(asr(r[30].uw[0], 2));
                    r[6].ud[0] = arg(0x168);
                    if (call.callGuest(8, kConv8to32, 0x131784))
                        return;
                }
                else
                {
                    r[2].ud[0] = arg(0xf0);
                    r[6].ud[0] = sx(asr(r[2].uw[0], 4));
                    r[4] = r[7];
                    r[5].ud[0] = arg(0x168);
                    if (call.callGuest(8, kMemcpy, 0x1317a4))
                        return;
                }
            mip2Copied:
                r[2].ud[0] = arg(0x100);
                r[2].ud[0] = sx(asr(r[2].uw[0], 2));
                r[22].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                use(call);
            }
            r[2].ud[0] = 0x13;
            if (r[18].ud[0] != r[2].ud[0])
            {
                word(call, r[17].uw[0] + 0x48) = 0;
                tex0(call, false);
                goto registers;
            }
            r[2].ud[0] = 1;
            word(call, r[17].uw[0] + 0x4c) = 1;
            word(call, sp() + 0xbc) = r[22].uw[0];
            next(call, 4);
            word(call, r[17].uw[0] + 0x48) = r[4].uw[0];
            r[5].ud[0] = arg(0x13c);
            r[6].ud[0] = 0x400;
            if (call.callGuest(8, kMemcpy, 0x1317fc))
                return;
        clutCopied:
            r[22].ud[0] = sx(r[22].uw[0] + 4);
            r[2].ud[0] = sx(DC_FIELD(CTextureManager, bufUsed, call.ram, r[16].uw[0]) + 0x40);
            DC_FIELD(CTextureManager, bufUsed, call.ram, r[16].uw[0]) = r[2].uw[0];
            tex0(call, true);
        }
    registers:
        r[2].ud[0] = arg(0x144);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x13;
            tex0(call, r[18].ud[0] == r[2].ud[0]);
        }
        // The blocks' end rounded up to a page (32 blocks), the slot's first and end blocks stored.
        r[3].ud[0] = r[22].ud[0] & 0x1f;
        if (sd(r[22].ud[0]) < 0 && r[3].ud[0] != 0)
            r[3].ud[0] = sx(r[3].uw[0] - 32);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(0x20u - r[3].uw[0]);
            r[22].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            use(call);
        }
        r[2].ud[0] = arg(0x110);
        word(call, r[2].uw[0]) = r[21].uw[0];
        r[2].ud[0] = arg(0x120);
        word(call, r[2].uw[0]) = r[22].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CTextureManager, bufUsed, call.ram, r[16].uw[0]));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_FIELD(CTextureManager, bufSize, call.ram, r[16].uw[0]))) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x298eb0); // the buffer's full
            if (call.callGuest(8, kPrintf, 0x131a40))
                return;
        fullHalt:
            if (call.checkpoint(32, 0x131a40))
                return;
            goto fullHalt;
        }
        r[2].ud[0] = arg(0x120);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(CTextureManager, vramLimit, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x298ed0); // past VRAM's end
            if (call.callGuest(8, kPrintf, 0x131a70))
                return;
        oversizeSaid:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x298ee8);
            r[5].ud[0] = arg(0x148);
            r[2].ud[0] = arg(0x120);
            r[6].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, kPrintf, 0x131a8c))
                return;
        oversizeHalt:
            if (call.checkpoint(32, 0x131a8c))
                return;
            goto oversizeHalt;
        }
        r[4].ud[0] = sx(r[17].uw[0] + 8);
        r[5].ud[0] = arg(0x148);
        if (call.callGuest(8, kStrcpy, 0x131aa4))
            return;
    named:
        *Ptr<uint16_t>{call.ram, r[17].uw[0] + 2} = static_cast<uint16_t>(r[23].uw[0]);
        *Ptr<uint16_t>{call.ram, r[17].uw[0] + 4} = static_cast<uint16_t>(r[30].uw[0]);
        r[3].ud[0] = arg(0x140);
        *Ptr<uint16_t>{call.ram, r[17].uw[0] + 6} = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = arg(0x14c);
        *Ptr<uint16_t>{call.ram, r[17].uw[0]} = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = arg(0x140);
        if (sd(r[3].ud[0]) > 0 && (r[3].ud[0] = arg(0x158)) != 0)
        {
            // MIPTBP1 at +0x30: the mips' blocks, or the caller's when it gives them (its bits 3-4 and 32-43).
            r[4].ud[0] = sx(0xffffff88u) << 32;
            r[3].ud[0] = 0x368;
            r[3].ud[0] |= r[4].ud[0];
            *Ptr<uint64_t>{call.ram, r[17].uw[0] + 0x30} = r[3].ud[0];
            r[3].ud[0] = *Ptr<uint64_t>{call.ram, sp() + 0x178};
            if (r[3].ud[0] != 0)
            {
                r[5].ud[0] = sx(sp() + 0x178);
                r[3].ud[0] = *Ptr<uint8_t>{call.ram, r[5].uw[0] + 2};
                r[3].ud[0] = (r[3].ud[0] << 59) >> 62;
                r[3].ud[0] <<= 19;
                r[4].ud[0] = r[3].ud[0] | 0x368;
                r[3].ud[0] = *Ptr<uint16_t>{call.ram, r[5].uw[0] + 4};
                r[3].ud[0] &= 0xfff;
                r[3].ud[0] <<= 32;
                r[3].ud[0] = r[4].ud[0] | r[3].ud[0];
                *Ptr<uint64_t>{call.ram, r[17].uw[0] + 0x30} = r[3].ud[0];
            }
        }
        r[3].ud[0] = 0xc3;
        DC_FIELD(CTextureManager, lastRecord, call.ram, r[16].uw[0]) = 0xc3;
    done:
        call.close(0x150, saves);
    }
    DC_RESUMES(0x1313b0, 0x131414, 0x1314a4, 0x1314c8, 0x1314f4, 0x131518, 0x131680, 0x13169c, 0x131700, 0x131720,
        0x131784, 0x1317a4, 0x1317fc, 0x131a40, 0x131a70, 0x131a8c, 0x131aa4);
}
