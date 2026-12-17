// A model's texture-animation script (CTextureAnime::LoadCFGFile): its tags (TEX_ANIME, TEX_ANIME_DATA,
// TEX_ANIME_DATA2, TEX_SCROLL_DATA, TEX_ANIME_END; 0x266970, handlers at 0x266B70) run through a CScriptInterpreter
// and enter each animation in the anime. The anime being loaded and the group its tags fill left guest RAM for the
// native world (world.h: texAnime...), so the loader and every handler that reads them are here, written register by
// register and resumable at each of their calls. The anime (CTextureAnime) and the textures stay the original's.
#include "dc/decomp/routine.h"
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
                r[2].ud[0] = sx(word(call, args + arg));
                r[2].ud[0] = sh(half(call, r[2].uw[0]));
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
            r[2].ud[0] = sx(0x266b70 + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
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
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        w.texAnimeGroup = as(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 4));
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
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
        r[2].ud[0] = sx(word(call, args + 0x20));
        r[2].ud[0] = sh(half(call, r[2].uw[0]));
        r[3].ud[0] = sx(data + 4);
        half(call, data + 4) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, args + 0x24));
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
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
        r[2].ud[0] = sx(word(call, args + 0x20));
        r[2].ud[0] = sh(half(call, r[2].uw[0]));
        r[4].ud[0] = sx(data + 4);
        half(call, data + 4) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, args + 0x24));
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(word(call, args + 0x28));
        r[2].ud[0] = sh(half(call, r[2].uw[0]));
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
        r[2].ud[0] = sx(word(call, args + 0x28));
        r[2].ud[0] = sh(half(call, r[2].uw[0]));
        r[3].ud[0] = sx(data + 4);
        half(call, data + 4) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(word(call, args + 0x2c));
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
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
        half(call, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        half(call, r[4].uw[0] + 0x2) = static_cast<uint16_t>(0);
        half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(0);
        r[4].ud[0] = sx(r[16].uw[0] + 0x8);
        r[5] = {};
        r[6].ud[0] = 0x18;
        if (call.callGuest(8, 0x103568, 0x167104)) // memset
            return;
    L167104:
        r[2].ud[0] = sx(0xffffffff);
        half(call, r[16].uw[0] + 0x8) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = sx(r[16].uw[0] + 0x20);
        r[5] = {};
        r[6].ud[0] = 0x18;
        if (call.callGuest(8, 0x103568, 0x167120)) // memset
            return;
    L167120:
        r[3].ud[0] = sx(0xffffffff);
        half(call, r[16].uw[0] + 0x20) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[16].uw[0] + 0x3e) = static_cast<uint16_t>(0);
        half(call, r[16].uw[0] + 0x3c) = static_cast<uint16_t>(0);
        half(call, r[16].uw[0] + 0x3a) = static_cast<uint16_t>(0);
        half(call, r[16].uw[0] + 0x38) = static_cast<uint16_t>(0);
        half(call, r[16].uw[0] + 0x42) = static_cast<uint16_t>(0);
        half(call, r[16].uw[0] + 0x40) = static_cast<uint16_t>(0);
        word(call, r[16].uw[0] + 0x50) = 0;
        word(call, r[16].uw[0] + 0x4c) = 0;
        word(call, r[16].uw[0] + 0x48) = 0;
        word(call, r[16].uw[0] + 0x44) = 0;
        word(call, r[16].uw[0] + 0x54) = 0;
        half(call, r[16].uw[0] + 0x6) = static_cast<uint16_t>(r[3].uw[0]);
        goto out;
    out:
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
        word(call, r[4].uw[0] + 0x1e0) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x1e4) = r[6].uw[0];
        r[5] = {};
        goto L167854;
    L167834:
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0x60) = 0;
        word(call, r[3].uw[0] + 0x120) = 0;
        word(call, r[3].uw[0] + 0xc0) = 0;
        word(call, r[3].uw[0] + 0x180) = 0;
        word(call, r[3].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L167854:
        r[3].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x167834))
                return;
            goto L167834;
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
        if (r[3].ud[0] != 0)
            goto L167b5c;
    L167b54:
        goto L167b6c;
    L167b5c:
        r[6].ud[0] = 1;
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0]) = r[6].uw[0];
    L167b6c:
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
        if (r[3].ud[0] != 0)
            goto L167b9c;
    L167b94:
        goto L167bb4;
    L167b9c:
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        word(call, r[4].uw[0]) = 0;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x60));
        word(call, r[4].uw[0] + 0x120) = r[3].uw[0];
        word(call, r[4].uw[0] + 0x180) = 0;
    L167bb4:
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
    L167b00:
        r[4] = r[17];
        r[5] = r[16];
        if (call.callGuest(8, 0x167b80, 0x167b10)) // CTextureAnime::Disable
            return;
    L167b10:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L167b14:
        r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x167b00))
                return;
            goto L167b00;
        }
        goto out;
    out:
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
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x1e0));
        if (r[2].ud[0] != 0)
            goto L1678b8;
        r[2] = {};
        goto L1678f8;
    L1678b8:
        r[6] = {};
        goto L1678e4;
    L1678c4:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
            goto L1678dc;
        goto L1678f8;
    L1678dc:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] + 0x58);
    L1678e4:
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1e4));
        r[3].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1678c4))
                return;
            goto L1678c4;
        }
        r[2] = {};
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
        if (sd(r[18].ud[0]) < 0)
            goto L167930;
        r[2].ud[0] = sd(r[18].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L16793c;
    L167930:
        r[2] = {};
        goto L1679c0;
    L16793c:
        if (call.callGuest(8, 0x1678a0, 0x167944)) // CTextureAnime::NewTexAnimeData
            return;
    L167944:
        r[17] = r[2];
        if (r[17].ud[0] != 0)
            goto L16795c;
        r[2] = {};
        goto L1679c0;
    L16795c:
        r[4] = r[17];
        if (call.callGuest(8, 0x1670d0, 0x167968)) // CTexAnimeData::Initialize
            return;
    L167968:
        r[4].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0xc0);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc0));
        if (r[2].ud[0] == 0)
            goto L167984;
        word(call, r[2].uw[0] + 0x54) = r[17].uw[0];
    L167984:
        word(call, r[3].uw[0]) = r[17].uw[0];
        word(call, r[17].uw[0] + 0x54) = 0;
        r[2].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x120);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x120));
        if (r[2].ud[0] != 0)
            goto L1679a4;
        word(call, r[3].uw[0]) = r[17].uw[0];
    L1679a4:
        r[2].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x60);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
        if (r[2].ud[0] != 0)
            goto L1679bc;
        word(call, r[3].uw[0]) = r[17].uw[0];
    L1679bc:
        r[2] = r[17];
    L1679c0:
        goto out;
    out:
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
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x2)));
        if (call.callGuest(8, 0x167900, 0x1679fc)) // CTextureAnime::NewTexAnimeGroupData
            return;
    L1679fc:
        if (r[2].ud[0] != 0)
            goto L167a10;
        r[2] = {};
        goto L167ac4;
    L167a10:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
        half(call, r[2].uw[0] + 0x2) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x4)));
        half(call, r[2].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x6)));
        half(call, r[2].uw[0] + 0x6) = static_cast<uint16_t>(r[3].uw[0]);
        r[5].ud[0] = dword(call, r[16].uw[0] + 0x8);
        r[4].ud[0] = dword(call, r[16].uw[0] + 0x10);
        r[3].ud[0] = dword(call, r[16].uw[0] + 0x18);
        dword(call, r[2].uw[0] + 0x8) = r[5].ud[0];
        dword(call, r[2].uw[0] + 0x10) = r[4].ud[0];
        dword(call, r[2].uw[0] + 0x18) = r[3].ud[0];
        r[5].ud[0] = dword(call, r[16].uw[0] + 0x20);
        r[4].ud[0] = dword(call, r[16].uw[0] + 0x28);
        r[3].ud[0] = dword(call, r[16].uw[0] + 0x30);
        dword(call, r[2].uw[0] + 0x20) = r[5].ud[0];
        dword(call, r[2].uw[0] + 0x28) = r[4].ud[0];
        dword(call, r[2].uw[0] + 0x30) = r[3].ud[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x38)));
        half(call, r[2].uw[0] + 0x38) = static_cast<uint16_t>(r[3].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc)));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x3a)));
        r[4].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x3e)));
        r[3].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        half(call, r[2].uw[0] + 0x3a) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x3c)));
        half(call, r[2].uw[0] + 0x3c) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x3e)));
        half(call, r[2].uw[0] + 0x3e) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x40)));
        half(call, r[2].uw[0] + 0x40) = static_cast<uint16_t>(r[3].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x24)));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x42)));
        r[4].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x3e)));
        r[3].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        half(call, r[2].uw[0] + 0x42) = static_cast<uint16_t>(r[3].uw[0]);
        f[0] = word(call, r[16].uw[0] + 0x44);
        word(call, r[2].uw[0] + 0x44) = f[0];
        f[0] = word(call, r[16].uw[0] + 0x48);
        word(call, r[2].uw[0] + 0x48) = f[0];
        r[2].ud[0] = 1;
    L167ac4:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1679e0, 0x1679fc);
}
