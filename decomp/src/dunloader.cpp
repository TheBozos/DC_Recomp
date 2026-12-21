// The dungeon overlay's loader menu (LoaderLoop, a debug screen): seven dungeons listed in the debug print buffer
// (0x1F068E0: its length at + 0x18, its text from + 0x1C), the chosen one marked, up and down to move, START or a
// face button to load it. The choice and its first-call byte left guest RAM for the native world (world.h:
// dunLoader...). A VIF1 packet's end (sceVif1Pk*) after it is never run (its jump skips it), kept only for the
// resumes: the port retires those builders, so reaching one throws.
#include "dc/decomp/records.h"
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
        constexpr uint32_t kPrint = 0x1f068e0, kPad = 0x1cbc540, kSprintf = 0x105058;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // bool LoaderLoop(): the title (0x1DC3530) printed, then each name (0x1DC2940's seven, copied to sp + 0x30) as
    // 0x1DC3550's line (the chosen one) or 0x1DC3560's with its number; the pad's 0x1000 up, 0x4000 down (0 to 6);
    // START (0x800) or 0x60 loads: the dungeon number (dunNumber, mainDungeon) set, 0x141D30(200 + it, -1), a
    // black fade (0x12E090(0, 0, 0, 128)), and true. Then the textures' group 12 set and the print buffer drawn
    // (0x13DF40).
    DC_OVERLAY_ROUTINE(dun, 0x1dc1510, "LoaderLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        // sprintf at the print buffer's end; its length grown by what it wrote (the first call sets it).
        const auto line = [&](uint32_t format, uint32_t site) {
            r[1].ud[0] = 0x1f00000;
            r[3].ud[0] = sx(dunLoaderFont(call.ram).textLen);
            r[2].ud[0] = 0x1f00000;
            r[2].ud[0] = sx(kPrint);
            r[4].ud[0] = sx((r[2].uw[0] + r[3].uw[0]) + 0x1c);
            r[2].ud[0] = 0x1dc0000;
            r[5].ud[0] = sx(format);
            return call.callGuest(8, kSprintf, site);
        };
        const auto grown = [&] {
            r[1].ud[0] = 0x1f00000;
            r[3].ud[0] = sx(dunLoaderFont(call.ram).textLen);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x1f00000;
            dunLoaderFont(call.ram).textLen = r[2].uw[0];
        };
        // A pad button's Down (0x12B870 on 0x1CBC540).
        const auto down = [&](uint32_t button, uint32_t site) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = button;
            return call.callGuest(8, 0x12b870, site);
        };
        switch (call.from)
        {
        case 0x1dc1564: goto titled;
        case 0x1dc1578: goto name;
        case 0x1dc1598: goto named;
        case 0x1dc15d4: case 0x1dc1620: goto printed;
        case 0x1dc1658: goto up;
        case 0x1dc1688: goto downed;
        case 0x1dc16bc: goto start;
        case 0x1dc16d8: goto face;
        case 0x1dc1700: goto loaded;
        case 0x1dc171c: goto faded;
        case 0x1dc1738: goto dead2;
        case 0x1dc1744: goto drawing;
        case 0x1dc175c: goto grouped;
        case 0x1dc176c: goto out;
        default: break;
        }
        call.open(0x90, saves);
        r[17] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.dunLoaderStarted)));
        if (r[2].ud[0] == 0)
        {
            w.dunLoaderSelect = 0;
            r[2].ud[0] = 1;
            w.dunLoaderStarted = 1;
        }
        if (line(0x1dc3530, 0x1dc1564))
            return;
    titled:
        r[1].ud[0] = 0x1f00000;
        dunLoaderFont(call.ram).textLen = r[2].uw[0];
        r[16] = {};
        goto test;
        for (;;)
        {
        name:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1dc0000;
            r[2].ud[0] = sx(0x1dc2940u + r[3].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, 0x105568, 0x1dc1598)) // strcpy
                return;
        named:
            r[2].ud[0] = sx(w.dunLoaderSelect);
            {
                const bool chosen = r[2].ud[0] == r[16].ud[0];
                r[1].ud[0] = 0x1f00000;
                r[3].ud[0] = sx(dunLoaderFont(call.ram).textLen);
                r[2].ud[0] = 0x1f00000;
                r[2].ud[0] = sx(kPrint);
                r[6].ud[0] = sx(r[16].uw[0] + 1);
                r[4].ud[0] = sx((r[2].uw[0] + r[3].uw[0]) + 0x1c);
                r[2].ud[0] = 0x1dc0000;
                r[5].ud[0] = sx(chosen ? 0x1dc3550 : 0x1dc3560);
                r[7].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, kSprintf, chosen ? 0x1dc15d4 : 0x1dc1620))
                    return;
            }
        printed:
            grown();
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        test:
            r[2].ud[0] = sd(r[16].ud[0]) < 7 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dc1578))
                return;
        }
        if (down(0x1000, 0x1dc1658))
            return;
    up:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.dunLoaderSelect);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 1);
                w.dunLoaderSelect = r[2].uw[0];
            }
        }
        if (down(0x4000, 0x1dc1688))
            return;
    downed:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(w.dunLoaderSelect);
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(r[3].uw[0] + 1);
                w.dunLoaderSelect = r[2].uw[0];
            }
        }
        if (down(0x800, 0x1dc16bc))
            return;
    start:
        if (r[2].ud[0] == 0)
        {
            if (down(0x60, 0x1dc16d8))
                return;
        face:
            if (r[2].ud[0] == 0)
                goto drawing;
        }
        r[2].ud[0] = sx(w.dunLoaderSelect);
        world().dunNumber = r[2].uw[0];
        world().mainDungeon = r[2].uw[0];
        r[2].ud[0] = sx(world().dunNumber);
        r[4].ud[0] = sx(r[2].uw[0] + 0xc8);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x141d30, 0x1dc1700))
            return;
    loaded:
        f[12] = 0;
        r[2].ud[0] = 0x43000000;
        f[15] = 0x43000000; // 128
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, 0x12e090, 0x1dc171c))
            return;
    faded:
        r[17].ud[0] = 1;
        goto drawing;
        // Never run (the jump above skips it): a VIF1 packet's end (sceVif1Pk*, which the port retires: reaching one
        // throws), kept only for the resumes.
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1dc1738))
            return;
    dead2:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x1dc1744)) // sceVif1PkTerminate
            return;
    drawing:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5] = {};
        r[6].ud[0] = 0xc;
        if (call.callGuest(8, 0x133070, 0x1dc175c))
            return;
    grouped:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = sx(kPrint);
        if (call.callGuest(8, 0x13df40, 0x1dc176c))
            return;
    out:
        r[2] = r[17];
        call.close(0x90, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc1510, 0x1dc1564, 0x1dc1578, 0x1dc1598, 0x1dc15d4, 0x1dc1620, 0x1dc1658, 0x1dc1688,
                       0x1dc16bc, 0x1dc16d8, 0x1dc1700, 0x1dc171c, 0x1dc1738, 0x1dc1744, 0x1dc175c, 0x1dc176c);
}
