// A model's texture-animation script (CTextureAnime::LoadCFGFile): its tags (TEX_ANIME, TEX_ANIME_DATA,
// TEX_ANIME_DATA2, TEX_SCROLL_DATA, TEX_ANIME_END; 0x266970, handlers at 0x266B70) run through a CScriptInterpreter
// and enter each animation in the anime. The anime being loaded and the group its tags fill left guest RAM for the
// native world (world.h: texAnime...), so the loader and every handler that reads them are here, written register by
// register and resumable at each of their calls. The anime (CTextureAnime) and the textures stay the original's.
#include "dc/decomp/ps2float.h"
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
        constexpr uint32_t kTexAnimeData = 0x1670a0, kGetTexture = 0x1312d0, kCopy = 0x167060, kEnter = 0x1679e0;
        constexpr uint32_t kTextures = 0x1c75870; // the CTextureManager

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sh(uint16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        int32_t as(uint32_t v) { return static_cast<int32_t>(v); }

        // The data's head as each handler fills it from args (s1): its group (+ 2, the group's low half), the first
        // texture's name (a1), the keys' four halves (+ 0x38..), the second's name (s0), two more halves (+ 0x40..).
        void head(const Call &call, uint32_t data)
        {
            auto &r = call.ctx->r;
            const uint32_t args = r[17].uw[0];
            auto take = [&](uint32_t arg, uint32_t to) {
                r[2].ud[0] = sh(half(call, word(call, args + arg)));
                half(call, to) = static_cast<uint16_t>(r[2].uw[0]);
            };
            r[2].ud[0] = sh(static_cast<uint16_t>(world().texAnimeGroup));
            half(call, data + 2) = static_cast<uint16_t>(r[2].uw[0]);
            r[5].ud[0] = sx(word(call, args));
            take(4, data + 0x38), take(8, data + 0x3a), take(0xc, data + 0x3c), take(0x10, data + 0x3e);
            r[16].ud[0] = sx(word(call, args + 0x14));
            take(0x18, data + 0x40), take(0x1c, data + 0x42);
        }
    }

    // void CTextureAnime::LoadCFGFile(char *text, int size): every slot disabled (DisableAll), then the text's tags
    // run one by one (GetNextTAG) through their handlers (given the interpreter's arguments at sp + 0x454), the
    // anime and group 0 noted for them. The interpreter at sp + 0x30. s1 text, s0 size.
    DC_ROUTINE(0x167bc0, "LoadCFGFile__13CTextureAnimeFPci", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x167be8: goto disabled;
        case 0x167bf4: goto made;
        case 0x167c08: goto set;
        case 0x167c20: goto tag;
        case 0x167c2c: goto next;
        case 0x167c54: goto handled;
        default: break;
        }
        call.open(0x8c0, saves);
        r[17] = r[5], r[16] = r[6];
        world().texAnime = as(r[4].uw[0]);
        world().texAnimeGroup = 0;
        if (call.callGuest(8, 0x167ae0, 0x167be8)) // DisableAll
            return;
    disabled:
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x15f2b0, 0x167bf4)) // CScriptInterpreter::CScriptInterpreter
            return;
    made:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[17], r[6] = r[16];
        if (call.callGuest(8, 0x15f270, 0x167c08)) // SetScript
            return;
    set:
        r[2].ud[0] = 0x260000;
        r[5].ud[0] = sx(0x266970);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = 5;
        if (call.callGuest(8, 0x15f250, 0x167c20)) // SetTAG
            return;
        for (;;)
        {
        tag:
            r[4].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x15f100, 0x167c2c)) // GetNextTAG
                return;
        next:
            if (static_cast<int64_t>(r[2].ud[0]) < 0)
                break;
            r[4].ud[0] = sx(call.sp() + 0x454);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(word(call, 0x266b70 + r[3].uw[0]));
            if (call.callGuest(8, r[2].uw[0], 0x167c54)) // the tag's handler
                return;
        handled:
            if (call.checkpoint(32, 0x167c20))
                return;
        }
        call.close(0x8c0, saves);
    }
    DC_RESUMES(0x167bc0, 0x167be8, 0x167bf4, 0x167c08, 0x167c20, 0x167c2c, 0x167c54);

    // TEX_ANIME group on: the group the next data fill; the group's slot enabled or disabled.
    DC_ROUTINE(0x167c80, "CommandTEX_ANIME__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from)
            goto done;
        call.open(0x10, saves);
        w.texAnimeGroup = as(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0])));
        r[2].ud[0] = sx(word(call, word(call, r[4].uw[0] + 4)));
        {
            const bool on = r[2].ud[0] != 0;
            r[4].ud[0] = get(w.texAnime);
            r[5].ud[0] = get(w.texAnimeGroup);
            if (on ? call.callGuest(8, 0x167b40, 0x167cb4)  // Enable
                   : call.callGuest(8, 0x167b80, 0x167ccc)) // Disable
                return;
        }
    done:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x167c80, 0x167cb4, 0x167ccc);

    // TEX_ANIME_DATA from to k0 k1 k2 k3 ... loop: a texture copied over another (CTexAnimeData at sp + 0x50, kind 0):
    // both textures found (GetTexture(name, -1)), copies of them made at sp + 0x58 and + 0x70 (each cleared, its
    // first half -1), and the data entered in the anime; + 4 is -1 for a looping one. s3/s2 the copies, s1 args then
    // the first texture, s0 the second's name then the texture.
    DC_ROUTINE(0x167ce0, "CommandTEX_ANIME_DATA__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x167d08: goto made;
        case 0x167da0: goto first;
        case 0x167dbc: goto second;
        case 0x167dd8: goto cleared;
        case 0x167df8: goto cleared2;
        case 0x167e20: goto copied;
        case 0x167e30: goto copied2;
        case 0x167e40: goto done;
        default: break;
        }
        call.open(0xb0, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kTexAnimeData, 0x167d08)) // CTexAnimeData::CTexAnimeData
            return;
    made:
    {
        const uint32_t data = call.sp() + 0x50, args = r[17].uw[0];
        half(call, data) = 0;
        head(call, data);
        r[2].ud[0] = sh(half(call, word(call, args + 0x20)));
        r[3].ud[0] = sx(data + 4);
        half(call, data + 4) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, word(call, args + 0x24)));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffffu);
            half(call, data + 4) = 0xffff;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[6].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, kGetTexture, 0x167da0)) // CTextureManager::GetTexture(from, -1)
            return;
    }
    first:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5] = r[16];
        r[6].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, kGetTexture, 0x167dbc)) // CTextureManager::GetTexture(to, -1)
            return;
    second:
        r[16] = r[2];
        r[18].ud[0] = sx(call.sp() + 0x58);
        r[4] = r[18], r[5] = r[0], r[6].ud[0] = 0x18;
        if (call.callGuest(8, 0x103568, 0x167dd8)) // memset
            return;
    cleared:
        r[2].ud[0] = sx(0xffffffffu);
        half(call, r[18].uw[0]) = 0xffff;
        r[19].ud[0] = sx(call.sp() + 0x70);
        r[4] = r[19], r[5] = r[0], r[6].ud[0] = 0x18;
        if (call.callGuest(8, 0x103568, 0x167df8)) // memset
            return;
    cleared2:
        r[3].ud[0] = sx(0xffffffffu);
        half(call, r[19].uw[0]) = 0xffff;
        if (r[17].ud[0] == 0 || r[16].ud[0] == 0)
            goto done;
        r[4] = r[18], r[5] = r[17];
        if (call.callGuest(8, kCopy, 0x167e20)) // CTextureTexAnime::Copy
            return;
    copied:
        r[4] = r[19], r[5] = r[16];
        if (call.callGuest(8, kCopy, 0x167e30))
            return;
    copied2:
        r[4].ud[0] = get(world().texAnime);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kEnter, 0x167e40)) // EnterTexAnime
            return;
    done:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x167ce0, 0x167d08, 0x167da0, 0x167dbc, 0x167dd8, 0x167df8, 0x167e20, 0x167e30, 0x167e40);

    namespace
    {
        // TEX_ANIME_DATA2's and TEX_SCROLL_DATA's end: both textures found, copied into the data (+ 8, + 0x20; the
        // CTexAnimeData at sp + 0x30) and the data entered. site: the five calls' return addresses.
        bool textures(const Call &call, const uint32_t (&site)[5])
        {
            auto &r = call.ctx->r;
            if (call.from == site[0])
                goto first;
            if (call.from == site[1])
                goto second;
            if (call.from == site[2])
                goto copied;
            if (call.from == site[3])
                goto copied2;
            if (call.from == site[4])
                return false;
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[6].ud[0] = sx(0xffffffffu);
            if (call.callGuest(8, kGetTexture, site[0]))
                return true;
        first:
            r[17] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5] = r[16];
            r[6].ud[0] = sx(0xffffffffu);
            if (call.callGuest(8, kGetTexture, site[1]))
                return true;
        second:
            r[16] = r[2];
            if (r[17].ud[0] == 0 || r[16].ud[0] == 0)
                return false;
            r[4].ud[0] = sx(call.sp() + 0x38);
            r[5] = r[17];
            if (call.callGuest(8, kCopy, site[2]))
                return true;
        copied:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[16];
            if (call.callGuest(8, kCopy, site[3]))
                return true;
        copied2:
            r[4].ud[0] = get(world().texAnime);
            r[5].ud[0] = sx(call.sp() + 0x30);
            return call.callGuest(8, kEnter, site[4]);
        }
        constexpr std::initializer_list<Call::Save> kSaves = {{31, 0x20}, {17, 0x10}, {16, 0}};
    }

    // TEX_ANIME_DATA2 from to k0 k1 k2 k3 ... loop wait: as TEX_ANIME_DATA (kind 0) with a wait (+ 6), the copies in
    // the data itself.
    DC_ROUTINE(0x167e60, "CommandTEX_ANIME_DATA2__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr uint32_t kSite[5] = {0x167f24, 0x167f40, 0x167f64, 0x167f74, 0x167f84};
        if (call.from == 0x167e80)
            goto made;
        if (call.from)
            goto end;
        call.open(0x90, kSaves);
        r[17] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kTexAnimeData, 0x167e80)) // CTexAnimeData::CTexAnimeData
            return;
    made:
    {
        const uint32_t data = call.sp() + 0x30, args = r[17].uw[0];
        half(call, data) = 0;
        head(call, data);
        r[2].ud[0] = sh(half(call, word(call, args + 0x20)));
        r[4].ud[0] = sx(data + 4);
        half(call, data + 4) = static_cast<uint16_t>(r[2].uw[0]);
        r[3].ud[0] = sx(word(call, word(call, args + 0x24)));
        r[2].ud[0] = sh(half(call, word(call, args + 0x28)));
        half(call, data + 6) = static_cast<uint16_t>(r[2].uw[0]);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffffu);
            half(call, data + 4) = 0xffff;
        }
    }
    end:
        if (textures(call, kSite))
            return;
        call.close(0x90, kSaves);
    }
    DC_RESUMES(0x167e60, 0x167e80, 0x167f24, 0x167f40, 0x167f64, 0x167f74, 0x167f84);

    // TEX_SCROLL_DATA from to k0 k1 k2 k3 ... u v wait loop: a scroll (kind 1) by (u, v) a frame (+ 0x44, + 0x48).
    DC_ROUTINE(0x167fa0, "CommandTEX_SCROLL_DATA__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr uint32_t kSite[5] = {0x168074, 0x168090, 0x1680b4, 0x1680c4, 0x1680d4};
        if (call.from == 0x167fc0)
            goto made;
        if (call.from)
            goto end;
        call.open(0x90, kSaves);
        r[17] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kTexAnimeData, 0x167fc0)) // CTexAnimeData::CTexAnimeData
            return;
    made:
    {
        const uint32_t data = call.sp() + 0x30, args = r[17].uw[0];
        r[2].ud[0] = sh(static_cast<uint16_t>(world().texAnimeGroup));
        half(call, data + 2) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        half(call, data) = 1;
        head(call, data);
        r[2].ud[0] = sx(word(call, args + 0x20));
        call.ctx->fu[0] = word(call, r[2].uw[0]);
        word(call, data + 0x44) = call.ctx->fu[0];
        r[2].ud[0] = sx(word(call, args + 0x24));
        call.ctx->fu[0] = word(call, r[2].uw[0]);
        word(call, data + 0x48) = call.ctx->fu[0];
        r[2].ud[0] = sh(half(call, word(call, args + 0x28)));
        r[3].ud[0] = sx(data + 4);
        half(call, data + 4) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, word(call, args + 0x2c)));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffffu);
            half(call, data + 4) = 0xffff;
        }
    }
    end:
        if (textures(call, kSite))
            return;
        call.close(0x90, kSaves);
    }
    DC_RESUMES(0x167fa0, 0x167fc0, 0x168074, 0x168090, 0x1680b4, 0x1680c4, 0x1680d4);

    // void CTexAnimeData::Initialize(): a texture animation's data reset.
    DC_ROUTINE(0x1670d0, "Initialize__13CTexAnimeDataFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x167104: goto L167104;
        case 0x167120: goto L167120;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CTexAnimeData, kind, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        DC_FIELD(CTexAnimeData, group, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CTexAnimeData, duration, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        r[4].ud[0] = sx(r[16].uw[0] + 0x8);
        r[5] = {};
        r[6].ud[0] = 0x18;
        if (call.callGuest(8, 0x103568, 0x167104)) // memset
            return;
    L167104:
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CTexAnimeData, srcGroup, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = sx(r[16].uw[0] + 0x20);
        r[5] = {};
        r[6].ud[0] = 0x18;
        if (call.callGuest(8, 0x103568, 0x167120)) // memset
            return;
    L167120:
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CTexAnimeData, dstGroup, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CTexAnimeData, srcH, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CTexAnimeData, srcW, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CTexAnimeData, srcY, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CTexAnimeData, srcX, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CTexAnimeData, dstY, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CTexAnimeData, dstX, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CTexAnimeData, scrollOffV, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CTexAnimeData, scrollOffU, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CTexAnimeData, scrollV, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CTexAnimeData, scrollU, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CTexAnimeData, next, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CTexAnimeData, enableSlot, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1670d0, 0x167104, 0x167120);

    // void CTextureAnime::Initialize(CTexAnimeData *, int): a texture animation bound to its data.
    DC_ROUTINE(0x167820, "Initialize__13CTextureAnimeFP13CTexAnimeDatai", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x167834: goto L167834;
        default: break;
        }
        DC_FIELD(CTextureAnime, animeData, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CTextureAnime, animeDataCount, call.ram, r[4].uw[0]) = r[6].uw[0];
        r[5] = {};
        goto L167854;
        for (;;)
        {
        L167834:
            r[3].ud[0] = sx((r[5].uw[0] << 2) + r[4].uw[0]);
            DC_ELEMENT(CTextureAnime, first, call.ram, r[3].uw[0] + 0x60) = 0;
            DC_ELEMENT(CTextureAnime, current, call.ram, r[3].uw[0] + 0x120) = 0;
            DC_ELEMENT(CTextureAnime, last, call.ram, r[3].uw[0] + 0xc0) = 0;
            DC_ELEMENT(CTextureAnime, frames, call.ram, r[3].uw[0] + 0x180) = 0;
            DC_ELEMENT(CTextureAnime, enabled, call.ram, r[3].uw[0]) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L167854:
            r[3].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x167834))
                return;
        }
        return;
    }
    DC_RESUMES(0x167820, 0x167834);

    // void CTextureAnime::Enable(int): a slot (0..23) on (its flag at + slot x 4). (The port's probe hook
    // (DC_PROBE_COPIES) wraps it and runs it as its original.)
    DC_ROUTINE(0x167b40, "Enable__13CTextureAnimeFi", leaf, none)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L167b54;
        r[3].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L167b54:
        }
        else
        {
            r[6].ud[0] = 1;
            r[3].ud[0] = sx(r[4].uw[0] + (r[5].uw[0] << 2));
            DC_ELEMENT(CTextureAnime, enabled, call.ram, r[3].uw[0]) = r[6].uw[0];
        }
        return;
    }

    // void CTextureAnime::Disable(int): a slot (0..23) off: its flag cleared, its current key back to its first (+
    // 0x120 from + 0x60), its frame count (+ 0x180) cleared. (The port's probe hook (DC_PROBE_COPIES) wraps it and runs
    // it as its original.)
    DC_ROUTINE(0x167b80, "Disable__13CTextureAnimeFi", leaf, none)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
            goto L167b94;
        r[3].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L167b94:
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + (r[5].uw[0] << 2));
            DC_ELEMENT(CTextureAnime, enabled, call.ram, r[4].uw[0]) = 0;
            r[3].ud[0] = sx(DC_ELEMENT(CTextureAnime, first, call.ram, r[4].uw[0] + 0x60));
            DC_ELEMENT(CTextureAnime, current, call.ram, r[4].uw[0] + 0x120) = r[3].uw[0];
            DC_ELEMENT(CTextureAnime, frames, call.ram, r[4].uw[0] + 0x180) = 0;
        }
        return;
    }

    // void CTextureAnime::DisableAll(): every slot stopped. (The port's probe hook (DC_PROBE_COPIES) wraps it and runs
    // it as its original.)
    DC_ROUTINE(0x167ae0, "DisableAll__13CTextureAnimeFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x167b10: goto L167b10;
        case 0x167b00: goto L167b00;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L167b14;
        for (;;)
        {
        L167b00:
            r[4] = r[17];
            r[5] = r[16];
            if (call.callGuest(8, 0x167b80, 0x167b10)) // CTextureAnime::Disable
                return;
        L167b10:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L167b14:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x167b00))
                return;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x167ae0, 0x167b10, 0x167b00);

    // CTexAnimeData *CTextureAnime::NewTexAnimeData(): a free texture animation data entry, taken.
    DC_ROUTINE(0x1678a0, "NewTexAnimeData__13CTextureAnimeFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1678c4: goto L1678c4;
        default: break;
        }
        r[2].ud[0] = sx(DC_FIELD(CTextureAnime, animeData, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[6] = {};
            goto L1678e4;
            for (;;)
            {
            L1678c4:
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                r[3].ud[0] = sx(0xffffffff);
                if (r[5].ud[0] == r[3].ud[0])
                {
                    goto L1678f8;
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] + 0x58);
            L1678e4:
                r[3].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CTextureAnime, animeDataCount, call.ram, r[4].uw[0]))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1678c4))
                    return;
            }
            r[2] = {};
        }
    L1678f8:
        return;
    }
    DC_RESUMES(0x1678a0, 0x1678c4);

    // int CTextureAnime::NewTexAnimeGroupData(int): a group's data, taken.
    DC_ROUTINE(0x167900, "NewTexAnimeGroupData__13CTextureAnimeFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x167944: goto L167944;
        case 0x167968: goto L167968;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        r[18] = r[5];
        if (sd(r[18].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[18].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L16793c;
        }
        r[2] = {};
        goto L1679c0;
    L16793c:
        if (call.callGuest(8, 0x1678a0, 0x167944)) // CTextureAnime::NewTexAnimeData
            return;
    L167944:
        r[17] = r[2];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x1670d0, 0x167968)) // CTexAnimeData::Initialize
                return;
        L167968:
            r[4].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + 0xc0);
            r[2].ud[0] = sx(DC_ELEMENT(CTextureAnime, last, call.ram, r[2].uw[0] + 0xc0));
            if (r[2].ud[0] != 0)
            {
                DC_FIELD(CTexAnimeData, next, call.ram, r[2].uw[0]) = r[17].uw[0];
            }
            DC_ELEMENT(CTextureAnime, last, call.ram, r[3].uw[0]) = r[17].uw[0];
            word(call, r[17].uw[0] + 0x54) = 0;
            r[2].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + 0x120);
            r[2].ud[0] = sx(DC_ELEMENT(CTextureAnime, current, call.ram, r[2].uw[0] + 0x120));
            if (r[2].ud[0] == 0)
            {
                DC_ELEMENT(CTextureAnime, current, call.ram, r[3].uw[0]) = r[17].uw[0];
            }
            r[2].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + 0x60);
            r[2].ud[0] = sx(DC_ELEMENT(CTextureAnime, first, call.ram, r[2].uw[0] + 0x60));
            if (r[2].ud[0] == 0)
            {
                DC_ELEMENT(CTextureAnime, first, call.ram, r[3].uw[0]) = r[17].uw[0];
            }
            r[2] = r[17];
        }
    L1679c0:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x167900, 0x167944, 0x167968);

    // int CTextureAnime::EnterTexAnime(CTexAnimeData *): an animation entered in its group and slot.
    DC_ROUTINE(0x1679e0, "EnterTexAnime__13CTextureAnimeFP13CTexAnimeData", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1679fc: goto L1679fc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, group, call.ram, r[5].uw[0])));
        if (call.callGuest(8, 0x167900, 0x1679fc)) // CTextureAnime::NewTexAnimeGroupData
            return;
    L1679fc:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, kind, call.ram, r[16].uw[0])));
            DC_FIELD(CTexAnimeData, kind, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, group, call.ram, r[16].uw[0])));
            DC_FIELD(CTexAnimeData, group, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, duration, call.ram, r[16].uw[0])));
            DC_FIELD(CTexAnimeData, duration, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, enableSlot, call.ram, r[16].uw[0])));
            DC_FIELD(CTexAnimeData, enableSlot, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[4].ud[0] = DC_FIELD(CTexAnimeData, srcTex0, call.ram, r[16].uw[0]);
            r[3].ud[0] = DC_FIELD(CTexAnimeData, srcMipTbp1, call.ram, r[16].uw[0]);
            dword(call, r[2].uw[0] + 0x8) = dword(call, r[16].uw[0] + 0x8);
            DC_FIELD(CTexAnimeData, srcTex0, call.ram, r[2].uw[0]) = r[4].ud[0];
            DC_FIELD(CTexAnimeData, srcMipTbp1, call.ram, r[2].uw[0]) = r[3].ud[0];
            r[5].ud[0] = dword(call, r[16].uw[0] + 0x20);
            r[4].ud[0] = DC_FIELD(CTexAnimeData, dstTex0, call.ram, r[16].uw[0]);
            r[3].ud[0] = DC_FIELD(CTexAnimeData, dstMipTbp1, call.ram, r[16].uw[0]);
            dword(call, r[2].uw[0] + 0x20) = r[5].ud[0];
            DC_FIELD(CTexAnimeData, dstTex0, call.ram, r[2].uw[0]) = r[4].ud[0];
            DC_FIELD(CTexAnimeData, dstMipTbp1, call.ram, r[2].uw[0]) = r[3].ud[0];
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcX, call.ram, r[16].uw[0])));
            DC_FIELD(CTexAnimeData, srcX, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcHeight, call.ram, r[2].uw[0])));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcY, call.ram, r[16].uw[0])));
            r[4].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[16].uw[0])));
            DC_FIELD(CTexAnimeData, srcY, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0] - r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcW, call.ram, r[16].uw[0])));
            DC_FIELD(CTexAnimeData, srcW, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[16].uw[0])));
            DC_FIELD(CTexAnimeData, srcH, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstX, call.ram, r[16].uw[0])));
            DC_FIELD(CTexAnimeData, dstX, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstHeight, call.ram, r[2].uw[0])));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstY, call.ram, r[16].uw[0])));
            r[4].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[16].uw[0])));
            r[3].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
            DC_FIELD(CTexAnimeData, dstY, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            DC_FIELD(CTexAnimeData, scrollU, call.ram, r[2].uw[0]) = DC_FIELD(CTexAnimeData, scrollU, call.ram, r[16].uw[0]);
            f[0] = DC_FIELD(CTexAnimeData, scrollV, call.ram, r[16].uw[0]);
            DC_FIELD(CTexAnimeData, scrollV, call.ram, r[2].uw[0]) = f[0];
            r[2].ud[0] = 1;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1679e0, 0x1679fc);

    // void CTextureAnime::TexAnime(int): the texture animations stepped: each slot's frame moved into its texture's
    // place in GS memory (MGMoveImage; the port moves it natively) and its packet built (sceVif1Pk*: the VIF/GS packet
    // the original writes in RAM).
    DC_ROUTINE(0x167170, "TexAnime__13CTextureAnimeFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1671b0: goto L1671b0;
        case 0x1671c0: goto L1671c0;
        case 0x1671d8: goto L1671d8;
        case 0x1671ec: goto L1671ec;
        case 0x1671f8: goto L1671f8;
        case 0x167204: goto L167204;
        case 0x16724c: goto L16724c;
        case 0x167210: goto L167210;
        case 0x1672f0: goto L1672f0;
        case 0x167414: goto L167414;
        case 0x167430: goto L167430;
        case 0x167440: goto L167440;
        case 0x1674a4: goto L1674a4;
        case 0x167504: goto L167504;
        case 0x167564: goto L167564;
        case 0x1675c0: goto L1675c0;
        case 0x1672a4: goto L1672a4;
        case 0x167268: goto L167268;
        case 0x16779c: goto L16779c;
        case 0x1677ac: goto L1677ac;
        case 0x1677c4: goto L1677c4;
        case 0x1677d8: goto L1677d8;
        case 0x1677e4: goto L1677e4;
        case 0x1677f0: goto L1677f0;
        default: break;
        }
        call.open(0x100, saves);
        r[21] = r[4];
        r[23] = r[5];
        r[5] = {};
        goto L167204;
        if (call.callGuest(8, 0x120c80, 0x1671b0)) // sceVif1PkCnt
            return;
    L1671b0:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1671c0)) // sceVif1PkOpenDirectCode
            return;
    L1671c0:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1671d8)) // sceVif1PkOpenGifTag
            return;
    L1671d8:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1671ec)) // sceVif1PkAddGsAD
            return;
    L1671ec:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x1671f8)) // sceVif1PkCloseGifTag
            return;
    L1671f8:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x167204)) // sceVif1PkCloseDirectCode
            return;
    L167204:
        r[16] = {};
        goto L167250;
        for (;;)
        {
        L167210:
            r[3].ud[0] = sx(r[21].uw[0] + (r[16].uw[0] << 2));
            r[2].ud[0] = sx(DC_ELEMENT(CTextureAnime, enabled, call.ram, r[3].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_ELEMENT(CTextureAnime, current, call.ram, r[3].uw[0] + 0x120));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, enableSlot, call.ram, r[2].uw[0])));
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[4] = r[21];
                        r[5] = r[2];
                        if (call.callGuest(8, 0x167b40, 0x16724c)) // CTextureAnime::Enable
                            return;
                    }
                }
            }
        L16724c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L167250:
            r[2].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x167210))
                return;
        }
        r[22] = {};
        goto L167780;
        for (;;)
        {
        L167268:
            r[18].ud[0] = sx(r[22].uw[0] << 2);
            r[3].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
            r[2].ud[0] = sx(DC_ELEMENT(CTextureAnime, enabled, call.ram, r[3].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[20].ud[0] = sx(r[3].uw[0] + 0x120);
                r[19].ud[0] = sx(DC_ELEMENT(CTextureAnime, current, call.ram, r[3].uw[0] + 0x120));
                if (r[19].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcGroup, call.ram, r[19].uw[0])));
                    if (r[2].ud[0] == r[23].ud[0])
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstGroup, call.ram, r[19].uw[0])));
                        if (r[2].ud[0] == r[23].ud[0])
                        {
                        L1672a4:
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, kind, call.ram, r[19].uw[0])));
                            if (r[2].ud[0] == 0)
                            {
                                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[19].uw[0])));
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcW, call.ram, r[19].uw[0])));
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcY, call.ram, r[19].uw[0])));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcX, call.ram, r[19].uw[0])));
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[2].uw[0];
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[3].uw[0];
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[4].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[5].uw[0];
                                r[4].ud[0] = sx(r[19].uw[0] + 0x10);
                                r[6].ud[0] = sx(r[19].uw[0] + 0x28);
                                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstX, call.ram, r[19].uw[0])));
                                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstY, call.ram, r[19].uw[0])));
                                r[5].ud[0] = sx(call.sp() + 0x90);
                                r[9] = {};
                                if (call.callGuest(8, 0x12f210, 0x1672f0)) // MGMoveImage
                                    return;
                            L1672f0:
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcW, call.ram, r[19].uw[0])));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcWidth, call.ram, r[19].uw[0])));
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[19].uw[0])));
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcHeight, call.ram, r[19].uw[0])));
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcKind, call.ram, r[19].uw[0])));
                                        r[2].ud[0] = 1;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            r[2].ud[0] = half(call, call.sp() + 0xf0);
                                            r[5].ud[0] = sx(0xffffc000);
                                            r[2].ud[0] = (r[2].ud[0] & r[5].ud[0]) | (((DC_FIELD(CTexAnimeData, srcTex0, call.ram, r[19].uw[0]) << 13) >> 50) & 0x3fff);
                                            half(call, call.sp() + 0xf0) = static_cast<uint16_t>(r[2].uw[0]);
                                            r[2].ud[0] = 0 + 0x1;
                                            r[4].ud[0] = r[2].ud[0] << 14;
                                            r[2].ud[0] = 0xfffffffffff00000ull;
                                            r[3].ud[0] = r[2].ud[0] | 0x3fff;
                                            dword(call, call.sp() + 0xf0) = (dword(call, call.sp() + 0xf0) & r[3].ud[0]) | r[4].ud[0];
                                            r[2].ud[0] = byte(call, r[19].uw[0] + 0x16);
                                            r[6].ud[0] = half(call, call.sp() + 0xf2);
                                            r[2].ud[0] = ((r[2].ud[0] << 57) >> 60) & 0x3f;
                                            r[7].ud[0] = sx(r[2].uw[0] << 4);
                                            r[2].ud[0] = sx(0xfffffc0f);
                                            r[6].ud[0] = (r[6].ud[0] & r[2].ud[0]) | r[7].ud[0];
                                            half(call, call.sp() + 0xf2) = static_cast<uint16_t>(r[6].uw[0]);
                                            r[7].ud[0] = half(call, call.sp() + 0xf8);
                                            r[5].ud[0] = (r[7].ud[0] & r[5].ud[0]) | (((DC_FIELD(CTexAnimeData, dstTex0, call.ram, r[19].uw[0]) << 13) >> 50) & 0x3fff);
                                            half(call, call.sp() + 0xf8) = static_cast<uint16_t>(r[5].uw[0]);
                                            dword(call, call.sp() + 0xf8) = (dword(call, call.sp() + 0xf8) & r[3].ud[0]) | r[4].ud[0];
                                            r[3].ud[0] = byte(call, r[19].uw[0] + 0x2e);
                                            r[4].ud[0] = half(call, call.sp() + 0xfa);
                                            r[3].ud[0] = ((r[3].ud[0] << 57) >> 60) & 0x3f;
                                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                                            r[2].ud[0] = (r[4].ud[0] & r[2].ud[0]) | r[3].ud[0];
                                            half(call, call.sp() + 0xfa) = static_cast<uint16_t>(r[2].uw[0]);
                                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0;
                                            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0;
                                            r[2].ud[0] = 0x10;
                                            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
                                            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
                                            r[4].ud[0] = sx(call.sp() + 0xf0);
                                            r[5].ud[0] = sx(call.sp() + 0xa0);
                                            r[6].ud[0] = sx(call.sp() + 0xf8);
                                            r[7] = {};
                                            r[8] = {};
                                            r[9] = {};
                                            if (call.callGuest(8, 0x12f210, 0x167414)) // MGMoveImage
                                                return;
                                        }
                                    }
                                }
                            }
                        L167414:
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, kind, call.ram, r[19].uw[0])));
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                f[12] = DC_FIELD(CTexAnimeData, scrollOffU, call.ram, r[19].uw[0]);
                                if (call.callGuest(8, 0x1110b0, 0x167430)) // fptosi
                                    return;
                            L167430:
                                r[16] = r[2];
                                f[12] = DC_FIELD(CTexAnimeData, scrollOffV, call.ram, r[19].uw[0]);
                                if (call.callGuest(8, 0x1110b0, 0x167440)) // fptosi
                                    return;
                            L167440:
                                r[17] = r[2];
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcX, call.ram, r[19].uw[0])));
                                r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcY, call.ram, r[19].uw[0])));
                                r[11].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcW, call.ram, r[19].uw[0])));
                                r[10].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[19].uw[0])));
                                r[9].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstX, call.ram, r[19].uw[0])));
                                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstY, call.ram, r[19].uw[0])));
                                if (sd(r[10].ud[0]) > 0)
                                {
                                    if (sd(r[9].ud[0]) > 0)
                                    {
                                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[3].uw[0];
                                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[11].uw[0];
                                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[10].uw[0];
                                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[9].uw[0];
                                        r[4].ud[0] = sx(r[19].uw[0] + 0x10);
                                        r[6].ud[0] = sx(r[19].uw[0] + 0x28);
                                        r[5].ud[0] = sx(call.sp() + 0xb0);
                                        r[9] = {};
                                        if (call.callGuest(8, 0x12f210, 0x1674a4)) // MGMoveImage
                                            return;
                                    }
                                }
                            L1674a4:
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcX, call.ram, r[19].uw[0])));
                                r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                                r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcY, call.ram, r[19].uw[0])));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcW, call.ram, r[19].uw[0])));
                                r[10].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
                                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstX, call.ram, r[19].uw[0])));
                                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstY, call.ram, r[19].uw[0])));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[19].uw[0])));
                                r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                                r[8].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                                if (sd(r[10].ud[0]) > 0)
                                {
                                    if (sd(r[17].ud[0]) > 0)
                                    {
                                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[3].uw[0];
                                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[9].uw[0];
                                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[10].uw[0];
                                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[17].uw[0];
                                        r[4].ud[0] = sx(r[19].uw[0] + 0x10);
                                        r[6].ud[0] = sx(r[19].uw[0] + 0x28);
                                        r[5].ud[0] = sx(call.sp() + 0xc0);
                                        r[9] = {};
                                        if (call.callGuest(8, 0x12f210, 0x167504)) // MGMoveImage
                                            return;
                                    }
                                }
                            L167504:
                                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcX, call.ram, r[19].uw[0])));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcY, call.ram, r[19].uw[0])));
                                r[11].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[19].uw[0])));
                                r[9].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstX, call.ram, r[19].uw[0])));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcW, call.ram, r[19].uw[0])));
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[7].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
                                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstY, call.ram, r[19].uw[0])));
                                if (sd(r[16].ud[0]) > 0)
                                {
                                    if (sd(r[9].ud[0]) > 0)
                                    {
                                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[6].uw[0];
                                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[11].uw[0];
                                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[16].uw[0];
                                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[9].uw[0];
                                        r[4].ud[0] = sx(r[19].uw[0] + 0x10);
                                        r[6].ud[0] = sx(r[19].uw[0] + 0x28);
                                        r[5].ud[0] = sx(call.sp() + 0xd0);
                                        r[9] = {};
                                        if (call.callGuest(8, 0x12f210, 0x167564)) // MGMoveImage
                                            return;
                                    }
                                }
                            L167564:
                                r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcX, call.ram, r[19].uw[0])));
                                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcY, call.ram, r[19].uw[0])));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcW, call.ram, r[19].uw[0])));
                                r[7].ud[0] = sx((r[9].uw[0] + r[2].uw[0]) - r[16].uw[0]);
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, dstY, call.ram, r[19].uw[0])));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[19].uw[0])));
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[8].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                                if (sd(r[16].ud[0]) > 0)
                                {
                                    if (sd(r[17].ud[0]) > 0)
                                    {
                                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[9].uw[0];
                                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[6].uw[0];
                                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[16].uw[0];
                                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[17].uw[0];
                                        r[4].ud[0] = sx(r[19].uw[0] + 0x10);
                                        r[6].ud[0] = sx(r[19].uw[0] + 0x28);
                                        r[5].ud[0] = sx(call.sp() + 0xe0);
                                        r[9] = {};
                                        if (call.callGuest(8, 0x12f210, 0x1675c0)) // MGMoveImage
                                            return;
                                    }
                                }
                            }
                        L1675c0:
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, kind, call.ram, r[19].uw[0])));
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = sx(world().texAnimeStopped);
                                if (r[2].ud[0] == 0)
                                {
                                    f[1] = DC_FIELD(CTexAnimeData, scrollU, call.ram, r[19].uw[0]);
                                    f[0] = 0;
                                    {
                                        const bool c = bozo::ps2f::eq(f[0], f[1]);
                                        call.leaveCondition(c);
                                        if (c)
                                            goto L167660;
                                    }
                                    f[1] = bozo::fadd(call.ctx, DC_FIELD(CTexAnimeData, scrollOffU, call.ram, r[19].uw[0]), f[1]);
                                    DC_FIELD(CTexAnimeData, scrollOffU, call.ram, r[19].uw[0]) = f[1];
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcW, call.ram, r[19].uw[0])));
                                    f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                                    {
                                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                                        call.leaveCondition(c);
                                        if (c)
                                            goto L16762c;
                                    }
                                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                                    DC_FIELD(CTexAnimeData, scrollOffU, call.ram, r[19].uw[0]) = f[0];
                                L16762c:
                                    f[1] = DC_FIELD(CTexAnimeData, scrollOffU, call.ram, r[19].uw[0]);
                                    f[0] = 0;
                                    {
                                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                                        call.leaveCondition(c);
                                        if (!c)
                                            goto L167660;
                                    }
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcW, call.ram, r[19].uw[0])));
                                    f[0] = bozo::fadd(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), f[1]);
                                    DC_FIELD(CTexAnimeData, scrollOffU, call.ram, r[19].uw[0]) = f[0];
                                L167660:
                                    f[1] = DC_FIELD(CTexAnimeData, scrollV, call.ram, r[19].uw[0]);
                                    f[0] = 0;
                                    {
                                        const bool c = bozo::ps2f::eq(f[0], f[1]);
                                        call.leaveCondition(c);
                                        if (c)
                                            goto L1676e4;
                                    }
                                    f[1] = bozo::fadd(call.ctx, DC_FIELD(CTexAnimeData, scrollOffV, call.ram, r[19].uw[0]), f[1]);
                                    DC_FIELD(CTexAnimeData, scrollOffV, call.ram, r[19].uw[0]) = f[1];
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[19].uw[0])));
                                    f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                                    {
                                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                                        call.leaveCondition(c);
                                        if (c)
                                            goto L1676b0;
                                    }
                                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                                    DC_FIELD(CTexAnimeData, scrollOffV, call.ram, r[19].uw[0]) = f[0];
                                L1676b0:
                                    f[1] = DC_FIELD(CTexAnimeData, scrollOffV, call.ram, r[19].uw[0]);
                                    f[0] = 0;
                                    {
                                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                                        call.leaveCondition(c);
                                        if (!c)
                                            goto L1676e4;
                                    }
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, srcH, call.ram, r[19].uw[0])));
                                    f[0] = bozo::fadd(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), f[1]);
                                    DC_FIELD(CTexAnimeData, scrollOffV, call.ram, r[19].uw[0]) = f[0];
                                }
                            }
                        L1676e4:
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, duration, call.ram, r[19].uw[0])));
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(DC_FIELD(CTexAnimeData, next, call.ram, r[19].uw[0]));
                                if (r[2].ud[0] != 0)
                                {
                                    r[19] = r[2];
                                    if (call.checkpoint(32, 0x1672a4))
                                        return;
                                    goto L1672a4;
                                }
                            }
                            r[2].ud[0] = sx(world().texAnimeStopped);
                            if (r[2].ud[0] == 0)
                            {
                                r[3].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                                r[2].ud[0] = sx(DC_ELEMENT(CTextureAnime, frames, call.ram, r[3].uw[0] + 0x180) + 0x1);
                                DC_ELEMENT(CTextureAnime, frames, call.ram, r[3].uw[0] + 0x180) = r[2].uw[0];
                            }
                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexAnimeData, duration, call.ram, r[19].uw[0])));
                            if (sd(r[6].ud[0]) < 0)
                            {
                                r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                                DC_ELEMENT(CTextureAnime, frames, call.ram, r[2].uw[0] + 0x180) = 0;
                                goto L16777c;
                            }
                            r[3].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                            r[7].ud[0] = sx(r[3].uw[0] + 0x180);
                            r[2].ud[0] = sx(DC_ELEMENT(CTextureAnime, frames, call.ram, r[3].uw[0] + 0x180));
                            r[1].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                word(call, r[7].uw[0]) = 0;
                                word(call, r[20].uw[0]) = word(call, word(call, r[20].uw[0]) + 0x54);
                                r[2].ud[0] = sx(word(call, r[20].uw[0]));
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x60));
                                    word(call, r[20].uw[0]) = r[2].uw[0];
                                }
                            }
                        }
                    }
                }
            }
        L16777c:
            r[22].ud[0] = sx(r[22].uw[0] + 0x1);
        L167780:
            r[2].ud[0] = sd(r[22].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x167268))
                return;
        }
        r[5] = {};
        goto L1677f0;
        if (call.callGuest(8, 0x120c80, 0x16779c)) // sceVif1PkCnt
            return;
    L16779c:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1677ac)) // sceVif1PkOpenDirectCode
            return;
    L1677ac:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1677c4)) // sceVif1PkOpenGifTag
            return;
    L1677c4:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1677d8)) // sceVif1PkAddGsAD
            return;
    L1677d8:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x1677e4)) // sceVif1PkCloseGifTag
            return;
    L1677e4:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x1677f0)) // sceVif1PkCloseDirectCode
            return;
    L1677f0:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x167170, 0x1671b0, 0x1671c0, 0x1671d8, 0x1671ec, 0x1671f8, 0x167204, 0x16724c, 0x167210, 0x1672f0,
               0x167414, 0x167430, 0x167440, 0x1674a4, 0x167504, 0x167564, 0x1675c0, 0x1672a4, 0x167268, 0x16779c,
               0x1677ac, 0x1677c4, 0x1677d8, 0x1677e4, 0x1677f0);

    // CTexAnimeData::CTexAnimeData(): it calls CTexAnimeData::Initialize.
    DC_ROUTINE(0x1670a0, "__ct__13CTexAnimeDataFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1670b8: goto L1670b8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1670d0, 0x1670b8)) // CTexAnimeData::Initialize
            return;
    L1670b8:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1670a0, 0x1670b8);

    // CTextureAnime::CTextureAnime(CTexAnimeData *, int): it calls CTextureAnime::Initialize.
    DC_ROUTINE(0x167870, "__ct__13CTextureAnimeFP13CTexAnimeDatai", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x167888: goto L167888;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x167820, 0x167888)) // CTextureAnime::Initialize
            return;
    L167888:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x167870, 0x167888);
}
