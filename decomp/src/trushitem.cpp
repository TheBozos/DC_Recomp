// The menu's item-throwing window (DrawTrushItem): the items a throw would lose, as icons down a column beside a
// pulsing frame, under the "throw it away?" message. Its 60-frame pulse and first-call byte left guest RAM for the
// native world (world.h: trush...).
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t sh(uint32_t a, const Call &call)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, a}));
        }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kMenuTextureReload = 0x22d0e0, kMes = 0x1da52d0;
    }

    // void DrawTrushItem(): CheckItemThrow fills 7 items and their counts (sp + 0x60, sp + 0x80); with none, and no
    // throw asked (0x1D9EBFC, a half), nothing. Else the throw's kind (0x1D9EC14) picks its first item from
    // {0, 3, 4} (0x293480; 0x293470's {3, 1, 3} copied too, unused); the menu texture (gp - 0x6B14) reloaded; the
    // pulse, 112 + 48 sin((frame - 60) pi / 60), as the frame's colour. For each of the three kinds (0x1D9EBFA's bit
    // kind + 1 set) that is the throw's, its 0x1D9EBFE[kind] items drawn 46 apart from y 126: the 42 x 42 frame from
    // (194, 214) of gp - 0x6AE4's texture at (312, y), and the item's icon (DrawIconParts) at (316, y + 6). The pulse
    // steps on (back to 0 at 60), the texture at 0x1DA6A1C reloaded, the message window made (187, unless it is
    // already), shown at alpha 128 and drawn at (52, 338).
    DC_ROUTINE(0x202120, "DrawTrushItem__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x202148: goto clear;
        case 0x202178: goto checked;
        case 0x2021ec: goto reloaded;
        case 0x202238: goto sine;
        case 0x202260: goto pulse;
        case 0x202270: goto kind;
        case 0x2022a4: goto item;
        case 0x2022fc: goto framed;
        case 0x202328: goto drawn;
        case 0x20239c: goto reloaded2;
        case 0x2023c0: goto made;
        case 0x2023f0: goto out;
        default: break;
        }
        call.open(0xe0, saves);
        r[3] = {};
        goto clearTest;
    clear:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x60) = 0;
        word(call, r[2].uw[0] + 0x80) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 1);
    clearTest:
        r[2].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 7 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x202148))
                return;
            goto clear;
        }
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x20f4d0, 0x202178)) // CheckItemThrow
            return;
    checked:
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sh(0x1d9ebfc, call);
            if (r[3].ud[0] == 0)
                goto out;
        }
        r[1].ud[0] = 0x1da0000;
        r[16].ud[0] = sx(word(call, 0x1d9ec14));
        for (const auto [from, to] : {std::pair{0x293470u, 0xc0u}, {0x293480u, 0xd0u}})
        {
            r[4].ud[0] = sx(from);
            r[3].ud[0] = sx(call.sp() + to);
            r[2].ud[0] = *Ptr<uint64_t>{call.ram, from};
            f[0] = word(call, from + 8);
            *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
            word(call, r[3].uw[0] + 8) = f[0];
        }
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[17].ud[0] = sx(word(call, r[2].uw[0] + 0xd0));
        r[18].ud[0] = 0x7e;
        r[4].ud[0] = sx(gpWord(call, -0x6b14));
        if (call.callGuest(8, kMenuTextureReload, 0x2021ec))
            return;
    reloaded:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.trushStarted)));
        if (r[2].ud[0] == 0)
        {
            w.trushFrame = 0;
            r[2].ud[0] = 1;
            w.trushStarted = 1;
        }
        r[2].ud[0] = sx(w.trushFrame);
        r[2].ud[0] = sx(r[2].uw[0] - 60);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7f50); // pi
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x42700000;
        f[0] = 0x42700000; // 60
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x11d8a0, 0x202238)) // sinf
            return;
    sine:
        r[2].ud[0] = 0x42400000;
        f[1] = 0x42400000; // 48
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x42e00000;
        f[0] = 0x42e00000; // 112
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x202260)) // fptosi
            return;
    pulse:
        r[19] = r[2];
        r[20] = {};
        goto kindTest;
    kind:
        r[3].ud[0] = sx(r[20].uw[0] + 1);
        r[2].ud[0] = 1;
        r[3].ud[0] = sx(1u << (r[3].uw[0] & 31));
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sh(0x1d9ebfa, call);
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] == 0 || r[16].ud[0] != r[20].ud[0])
            goto nextKind;
        r[16] = {};
        goto itemTest;
    item:
        r[2].ud[0] = 0xc2;
        word(call, call.sp() + 0xb0) = 0xc2;
        r[2].ud[0] = 0xd6;
        word(call, call.sp() + 0xb4) = 0xd6;
        r[3].ud[0] = 0x2a;
        word(call, call.sp() + 0xb8) = 0x2a;
        word(call, call.sp() + 0xbc) = 0x2a;
        r[2].ud[0] = 0x138;
        word(call, call.sp() + 0xa0) = 0x138;
        word(call, call.sp() + 0xa4) = r[18].uw[0];
        word(call, call.sp() + 0xa8) = 0x2a;
        r[2].ud[0] = 0x29;
        word(call, call.sp() + 0xac) = 0x29;
        r[7].ud[0] = r[19].ud[0] & 0xff;
        r[8] = r[7];
        r[9] = r[7];
        r[4].ud[0] = sx(gpWord(call, -0x6ae4));
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[10].ud[0] = 0x80;
        if (call.callGuest(8, 0x22cf90, 0x2022fc)) // DrawMenu2DSprite
            return;
    framed:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[6].ud[0] = sx(r[18].uw[0] + 6);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
        r[5].ud[0] = 0x13c;
        r[7] = {};
        r[8].ud[0] = 0x280;
        r[9].ud[0] = 0x80;
        r[10].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
        if (call.callGuest(8, 0x22d5a0, 0x202328)) // DrawIconParts
            return;
    drawn:
        r[18].ud[0] = sx(r[18].uw[0] + 0x2e);
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    itemTest:
        r[3].ud[0] = sx(r[20].uw[0] << 1);
        r[2].ud[0] = sx(0x1d9ebfe + r[3].uw[0]);
        r[2].ud[0] = sh(r[2].uw[0], call);
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < static_cast<int64_t>(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2022a4))
                return;
            goto item;
        }
        goto stepped;
    nextKind:
        r[20].ud[0] = sx(r[20].uw[0] + 1);
    kindTest:
        r[2].ud[0] = static_cast<int64_t>(r[20].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x202270))
                return;
            goto kind;
        }
    stepped:
        r[2].ud[0] = sx(w.trushFrame + 1);
        w.trushFrame = r[2].uw[0];
        r[2].ud[0] = sx(w.trushFrame);
        r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 60 ? 1 : 0;
        if (r[1].ud[0] == 0)
            w.trushFrame = 0;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1da6a1c));
        if (call.callGuest(8, kMenuTextureReload, 0x20239c))
            return;
    reloaded2:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1da698c));
        r[5].ud[0] = 0xbb;
        if (r[2].ud[0] != r[5].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(kMes);
            if (call.callGuest(8, 0x150550, 0x2023c0)) // ClsMes::MakeMesWin
                return;
        }
    made:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da5368) = 1;
        r[2].ud[0] = 0x80;
        word(call, 0x1da69a4) = 0x80;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kMes);
        r[5].ud[0] = 0x34;
        r[6].ud[0] = 0x152;
        if (call.callGuest(8, 0x22cea0, 0x2023f0)) // DrawMenuClsMes
            return;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x202120, 0x202148, 0x202178, 0x2021ec, 0x202238, 0x202260, 0x202270, 0x2022a4, 0x2022fc, 0x202328,
               0x20239c, 0x2023c0, 0x2023f0);
}
