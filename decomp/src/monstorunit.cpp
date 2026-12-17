// The monsters' units (CMonstorUnit): the lock-on cursor drawn over the monster locked on (world.h: dunLockOnFrame).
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
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CMonstorUnit::DrawMonstorCursor(): the lock-on cursor over this monster when it is the one locked.
    DC_ROUTINE(0x1d9210, "DrawMonstorCursor__12CMonstorUnitFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d928c: goto L1d928c;
        case 0x1d92b8: goto L1d92b8;
        case 0x1d92c4: goto L1d92c4;
        case 0x1d9234: goto L1d9234;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1d92c8;
    L1d9234:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1b48));
        if (r[3].ud[0] == 0)
            goto L1d92c4;
        r[2].ud[0] = 0x3510;
        r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1d928c))
            return;
    L1d928c:
        r[2].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x27c);
        f[0] = word(call, call.sp() + 0x44);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x44) = f[0];
        r[4].ud[0] = sx(w.dunLockOnFrame);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x127ee0, 0x1d92b8)) // CFrame::SetPosition
            return;
    L1d92b8:
        r[4].ud[0] = sx(w.dunLockOnFrame);
        if (call.callGuest(8, 0x12ed80, 0x1d92c4)) // MGDraw
            return;
    L1d92c4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d92c8:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d9234))
                return;
            goto L1d9234;
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1d9210, 0x1d928c, 0x1d92b8, 0x1d92c4, 0x1d9234);
}
