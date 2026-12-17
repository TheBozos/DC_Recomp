// The town editor's thunder (rain and storm weathers): now and then a flash, the point light's colour pushed to
// white and faded back, and a thunderclap. Its counters left guest RAM for the native world (world.h: thunder...);
// these two routines are their only readers and writers. The light itself stays in guest RAM (0x1D19980: the
// colour before the first flash, 0x1D199C0: the colour now).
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
        constexpr uint32_t kRand = 0x1046f8, kSePlay = 0x15a6b0, kGetPLight = 0x12dcb0, kSetPLight = 0x12dc20;
        constexpr uint32_t kBefore = 0x1d19980, kLight = 0x1d199c0; // two rows of three colour words each

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
    }

    // void EdInitThunderEffect(): no flash, none yet, the first in 60 frames.
    DC_ROUTINE(0x172350, "EdInitThunderEffect__Fv", leaf, none)
    {
        World &w = world();
        w.thunderFlash = 0;
        call.ctx->r[3].ud[0] = 0x3c;
        w.thunderWait = 0x3c;
        w.thunderSeen = 0;
    }

    // void EdThunderEffect(int weather, CEditGround *ground): for weathers 24, 40 and 50, with the ground's sky frame
    // ("0x29A298"): the light read (and kept the first time), then either a flash going on (the sky's state 1), or
    // when the wait is over a new one (the light made white, a clap of SE 67..72, SE 74 the first time, the next in
    // 10..209 frames; state 2). The counters run down and the light fades back by 6 a frame, to no less than it was.
    DC_ROUTINE(0x172370, "EdThunderEffect__FiP11CEditGround", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1723c8: goto searched;
        case 0x1723f8: goto kept;
        case 0x172408: goto read;
        case 0x172448: goto whiteRow;
        case 0x172454: goto white;
        case 0x17249c: goto clap;
        case 0x1724c4: goto clapped;
        case 0x1724e4: goto first;
        case 0x1724f4: goto waited;
        case 0x17253c: goto fadeRow;
        case 0x172548: goto fade;
        case 0x1725d0: goto done;
        default: break;
        }
        call.open(0xa0, saves);
        r[3].ud[0] = 0x28;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0x32;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x18;
                if (r[4].ud[0] != r[3].ud[0])
                    goto done;
            }
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        r[16].ud[0] = sx(word(call, r[1].uw[0] + 0x6290)); // the ground's frame
        if (r[16].ud[0] != 0)
        {
            r[4] = r[16];
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29a298);
            if (call.callGuest(8, 0x128700, 0x1723c8)) // CFrame::SearchFrame
                return;
        searched:
            r[16] = r[2];
        }
        if (r[16].ud[0] == 0)
            goto done;
        r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderSeen));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = sx(kBefore);
            r[2].ud[0] = 0x1d20000;
            r[5].ud[0] = sx(kLight);
            if (call.callGuest(8, kGetPLight, 0x1723f8))
                return;
        }
    kept:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, kGetPLight, 0x172408))
            return;
    read:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderFlash));
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = 1;
            *Ptr<uint16_t>{call.ram, r[16].uw[0] + 0xb0} = 1;
            goto count;
        }
        w.thunderFlash = 0;
        r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderWait));
        if (r[2].ud[0] != 0)
            goto flashing;
        r[2].ud[0] = 4;
        w.thunderFlash = 4;
        r[5] = r[0];
        // The light made white: 255 in each of its two rows' three words.
        goto whiteRows;
    white:
        r[4].ud[0] = 0x437f0000;
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[2].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(kLight);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 1);
    whiteCells:
        r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x172454))
                return;
            goto white;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    whiteRows:
        r[2].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x172448))
                return;
        whiteRow:
            r[6] = r[0];
            goto whiteCells;
        }
        if (call.callGuest(8, kRand, 0x17249c))
            return;
    clap:
        r[3].ud[0] = 6;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        r[4].ud[0] = sx(r[2].uw[0] + 0x43);
        r[5].ud[0] = sx(0xffffffffu);
        r[6] = r[0];
        if (call.callGuest(8, kSePlay, 0x1724c4))
            return;
    clapped:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderSeen));
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = 0x4a;
            r[5].ud[0] = sx(0xffffffffu);
            r[6] = r[0];
            if (call.callGuest(8, kSePlay, 0x1724e4))
                return;
        first:
            r[2].ud[0] = 1;
            w.thunderSeen = 1;
        }
        if (call.callGuest(8, kRand, 0x1724f4))
            return;
    waited:
        r[3].ud[0] = 0xc8;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[2].uw[0] + 0xa);
        w.thunderWait = static_cast<int32_t>(r[2].uw[0]);
    flashing:
        r[2].ud[0] = 2;
        *Ptr<uint16_t>{call.ram, r[16].uw[0] + 0xb0} = 2;
    count:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderFlash) - 1);
        w.thunderFlash = static_cast<int32_t>(r[2].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(w.thunderWait) - 1);
        w.thunderWait = static_cast<int32_t>(r[2].uw[0]);
        r[3] = r[0];
        // The fade: each colour word down by 6, but not below the light read this frame (sp + 0x20).
        goto fadeRows;
    fade:
        r[6].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(kLight);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[7].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        fu[1] = word(call, r[7].uw[0]);
        r[2].ud[0] = 0x40c00000;
        fu[0] = 0x40c00000;
        fu[0] = bozo::fsub(call.ctx, fu[1], fu[0]);
        word(call, r[7].uw[0]) = fu[0];
        r[2].ud[0] = sx(r[6].uw[0] + call.sp());
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        fu[1] = word(call, r[2].uw[0] + 0x20);
        fu[0] = word(call, r[7].uw[0]);
        bozo::fcompare(call.ctx, bozo::ps2f::lt(fu[0], fu[1]));
        if (bozo::fcond(call.ctx))
            word(call, r[7].uw[0]) = fu[1];
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    fadeCells:
        r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x172548))
                return;
            goto fade;
        }
        r[3].ud[0] = sx(r[3].uw[0] + 1);
    fadeRows:
        r[2].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17253c))
                return;
        fadeRow:
            r[4] = r[0];
            goto fadeCells;
        }
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = sx(kLight);
        if (call.callGuest(8, kSetPLight, 0x1725d0))
            return;
    done:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x172370, 0x1723c8, 0x1723f8, 0x172408, 0x172448, 0x172454, 0x17249c, 0x1724c4, 0x1724e4, 0x1724f4,
               0x17253c, 0x172548, 0x1725d0);
}
