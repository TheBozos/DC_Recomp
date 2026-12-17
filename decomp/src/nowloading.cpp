// The "now loading" screen's start: init_now_loading reads its pictures (by the scene: the dungeon's, the town's or the
// 801st, the opening's) and starts the loading animation (VSyncCallBack_Load, which the port hooks); now_loading_off
// skips the next one. The skip and a word it clears left guest RAM for the native world (world.h: nowLoading...); the
// animation's own words stay in guest RAM (VSyncCallBack_Load reads them).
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kSprintf = 0x105058, kLoadFile2 = 0x13f3d0, kPictures = 0x1cfb390;
        constexpr uint32_t kFrame = 0xfac0, kDir = 0xfa40, kPath = 0xfa80; // the dir and path at sp + these
    }

    // void now_loading_off(): the next init_now_loading skipped.
    DC_ROUTINE(0x153fb0, "now_loading_off__Fv", leaf, none)
    {
        call.ctx->r[3].ud[0] = 1;
        world().nowLoadingOff = 1;
    }

    // void init_now_loading(int scene): gp - 0x7920 set; a skip (now_loading_off) spent instead. Else the word at
    // gp - 0x7238 cleared; the directory (0x254030's 64 bytes, at sp + 0xFA40) and, with a language (gp - 0x7968
    // above 0), "<0x299BA8 with it>"; the path (0x254070's 64 bytes, at sp + 0xFA80): below 5 "<0x299BB0 dir,
    // scene + 1>", below 100 "<0x299BC0 dir, scene>", else "<0x299BC0 dir, scene - 99>". Scene 801 reads
    // "<0x299BD0 dir>" into the buffer (sp + 0x40, aligned to 64) and loads its two textures (0x299BE0 at 0x1CFB390,
    // 0x299BE8 at 0x1CFB3E0); others, when the path is set, read it there and load its TM2 at 0x1CFB390. A missing
    // file ends it. Then the scene and 20 frames (gp - 0x7220, gp - 0x7234), the two sprites' colours (0x1CFB240,
    // 0x1CFB330: black, alpha 128), the animation's words (gp - 0x7230..-0x7218) reset and VSyncCallBack_Load
    // (0x154320) set as the vblank callback. A VIF1 packet's start (0x120C08, which the port retires: reaching it
    // throws) after the colours is never run (its jump skips it), kept only for the resumes.
    DC_ROUTINE(0x153fc0, "init_now_loading__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        // Which of the two 64-byte copies (a1 to a0, v1 blocks) runs: its back-edge.
        uint32_t copyLoop = 0;
        switch (call.from)
        {
        case 0x154040: copyLoop = 0x154040; goto copy;
        case 0x154080: goto language;
        case 0x154094: copyLoop = 0x154094; goto copy;
        case 0x1540e0: case 0x154118: case 0x154144: goto pathed;
        case 0x154170: goto opening;
        case 0x15418c: goto openingRead;
        case 0x1541b8: goto firstTexture;
        case 0x1541dc: goto loaded;
        case 0x154214: goto sceneRead;
        case 0x154238: goto loaded;
        case 0x1542c8: goto colours;
        case 0x1542f8: goto out;
        default: break;
        }
        call.open(kFrame, saves);
        r[17] = r[4];
        r[3].ud[0] = 1;
        gpWord(call, -0x7920) = 1;
        r[3].ud[0] = sx(w.nowLoadingOff);
        if (r[3].ud[0] != 0)
        {
            w.nowLoadingOff = 0;
            goto out;
        }
        r[16].ud[0] = sx(call.sp() + 0x40);
        r[3].ud[0] = r[16].ud[0] & 0x3f;
        if (static_cast<int64_t>(r[16].ud[0]) < 0 && r[3].ud[0] != 0)
            r[3].ud[0] = sx(r[3].uw[0] - 0x40);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(0x40 - r[3].uw[0]);
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        }
        w.nowLoadingWord = 0;
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(0x254030);
        r[4].ud[0] = sx(call.sp() + kDir);
        r[3].ud[0] = 4;
        copyLoop = 0x154040;
    copy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (static_cast<int64_t>(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, copyLoop))
                return;
            goto copy;
        }
        if (copyLoop == 0x154094)
            goto pathCopied;
        r[6].ud[0] = sx(gpWord(call, -0x7968));
        if (static_cast<int64_t>(r[6].ud[0]) > 0)
        {
            r[4].ud[0] = sx(call.sp() + kDir);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x299ba8);
            if (call.callGuest(8, kSprintf, 0x154080))
                return;
        }
    language:
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(0x254070);
        r[4].ud[0] = sx(call.sp() + kPath);
        r[3].ud[0] = 4;
        copyLoop = 0x154094;
        goto copy;
    pathCopied:
        r[1].ud[0] = static_cast<int64_t>(r[17].ud[0]) < 5 ? 1 : 0;
        r[4].ud[0] = sx(call.sp() + kPath);
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(call.sp() + kDir);
        if (r[1].ud[0] != 0)
        {
            r[7].ud[0] = sx(r[17].uw[0] + 1);
            r[5].ud[0] = sx(0x299bb0);
            if (call.callGuest(8, kSprintf, 0x1540e0))
                return;
            goto pathed;
        }
        r[1].ud[0] = static_cast<int64_t>(r[17].ud[0]) < 100 ? 1 : 0;
        r[5].ud[0] = sx(0x299bc0);
        if (r[1].ud[0] != 0)
        {
            r[7] = r[17];
            if (call.callGuest(8, kSprintf, 0x154118))
                return;
            goto pathed;
        }
        r[7].ud[0] = sx(r[17].uw[0] - 99);
        if (call.callGuest(8, kSprintf, 0x154144))
            return;
    pathed:
        r[3].ud[0] = 0x321;
        if (r[17].ud[0] != r[3].ud[0])
            goto scene;
        r[4].ud[0] = sx(call.sp() + kPath);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x299bd0);
        r[6].ud[0] = sx(call.sp() + kDir);
        if (call.callGuest(8, kSprintf, 0x154170))
            return;
    opening:
        r[4].ud[0] = sx(call.sp() + kPath);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x3c);
        r[7] = {};
        if (call.callGuest(8, kLoadFile2, 0x15418c))
            return;
    openingRead:
        if (r[2].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x299be0);
        r[5] = r[16];
        r[2].ud[0] = 0x1d00000;
        r[6].ud[0] = sx(kPictures);
        r[7].ud[0] = 0x1a40;
        r[8].ud[0] = 0x2710;
        if (call.callGuest(8, 0x154770, 0x1541b8)) // the texture's load (the port's hook)
            return;
    firstTexture:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x299be8);
        r[5] = r[16];
        r[2].ud[0] = 0x1d00000;
        r[6].ud[0] = sx(0x1cfb3e0);
        r[7].ud[0] = 0x1f40;
        r[8].ud[0] = 0x2774;
        if (call.callGuest(8, 0x154770, 0x1541dc))
            return;
        goto loaded;
    scene:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(call.sp() + 0x10000);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, call.sp() + kPath}));
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(call.sp() + kPath);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x3c);
        r[7] = {};
        if (call.callGuest(8, kLoadFile2, 0x154214))
            return;
    sceneRead:
        if (r[2].ud[0] == 0)
            goto out;
        r[4] = r[16];
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = sx(kPictures);
        r[6].ud[0] = 0x1a40;
        r[7].ud[0] = 0x1f40;
        if (call.callGuest(8, 0x154950, 0x154238)) // the TM2's load (the port's hook)
            return;
    loaded:
        gpWord(call, -0x7220) = r[17].uw[0];
        r[2].ud[0] = 0x14;
        gpWord(call, -0x7234) = 0x14;
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = sx(0x1cfb140);
        r[5] = {};
        r[6].ud[0] = 0x280;
        r[7].ud[0] = 0xe0;
        r[8].ud[0] = 2;
        r[9].ud[0] = 0x31;
        r[10].ud[0] = 1;
        r[1].ud[0] = 0x1d00000;
        for (const uint32_t at : {0x1cfb240u, 0x1cfb330u})
        {
            *Ptr<uint8_t>{call.ram, at} = 0;
            *Ptr<uint8_t>{call.ram, at + 1} = 0;
            *Ptr<uint8_t>{call.ram, at + 2} = 0;
            *Ptr<uint8_t>{call.ram, at + 3} = 0x80;
        }
        r[2].ud[0] = 0x80;
        goto colours;
        // Never run (the jump above skips it): a VIF1 packet's start (0x120C08, which the port retires: reaching it
        // throws), kept only for the resumes.
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = sx(0x1cf9200);
        if (call.callGuest(8, 0x120c08, 0x1542c8))
            return;
    colours:
        gpWord(call, -0x7230) = 0;
        r[2].ud[0] = 0x3f800000;
        gpWord(call, -0x722c) = 0x3f800000; // 1.0
        gpWord(call, -0x7224) = 0;
        gpWord(call, -0x7228) = 0;
        gpWord(call, -0x7920) = 0;
        r[2].ud[0] = 1;
        gpWord(call, -0x7218) = 1;
        r[2].ud[0] = 0x150000;
        r[4].ud[0] = sx(0x154320);
        if (call.callGuest(8, 0x12c700, 0x1542f8)) // MGInitVSyncCallBack(VSyncCallBack_Load)
            return;
    out:
        call.close(kFrame, saves);
    }
    DC_RESUMES(0x153fc0, 0x154040, 0x154080, 0x154094, 0x1540e0, 0x154118, 0x154144, 0x154170, 0x15418c, 0x1541b8,
               0x1541dc, 0x154214, 0x154238, 0x1542c8, 0x1542f8);
}
