// The items' bombs: SetBombEffect sets one of the three bomb effects off, its blast's collision and, for a big one,
// its light. The effects' and the light's pointers (set by the dungeon's GameInit) left guest RAM for the native
// world (world.h: dunBombEffects, dunBombLight).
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

    // int SetBombEffect(float *pos, int a, int b, float scale): the first of the three bomb effects free
    // (dunBombEffects, 0xC0 bytes each: CItemBombEffect::CheckBomb) set off at pos (SetBomb with the scale), sound
    // 0x6C, the blast's collision set in the floor's collision data (gp - 0x6210: CCollisionData::Set(pos, b, 45 *
    // scale, a, 3), radius 20 * scale; its entry's + 0x70 and + 0x74 10); above scale 1 the light (dunBombLight) at
    // pos, its + 0xC 1.0, range 30 * scale twice, 15 * scale, on. The collision's index, -1 with none free or none set.
    DC_ROUTINE(0x1d5940, "SetBombEffect__FPfiif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d59a0: goto L1d59a0;
        case 0x1d59c0: goto L1d59c0;
        case 0x1d59d4: goto L1d59d4;
        case 0x1d59ec: goto L1d59ec;
        case 0x1d5a28: goto L1d5a28;
        case 0x1d5aa0: goto L1d5aa0;
        case 0x1d5984: goto L1d5984;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        f[20] = f[12];
        r[16].ud[0] = sx(0xffffffff);
        r[17] = {};
        goto L1d5af4;
    L1d5984:
        r[2].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(w.dunBombEffects);
        r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        if (call.callGuest(8, 0x1d6160, 0x1d59a0)) // CItemBombEffect::CheckBomb
            return;
    L1d59a0:
        if (r[2].ud[0] != 0)
            goto L1d5af0;
        r[2].ud[0] = sx(w.dunBombEffects);
        r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[5] = r[21];
        f[12] = f[20];
        if (call.callGuest(8, 0x1d60a0, 0x1d59c0)) // CItemBombEffect::SetBomb
            return;
    L1d59c0:
        r[4].ud[0] = 0x6c;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1d59d4)) // SndSePlay
            return;
    L1d59d4:
        r[2].ud[0] = 0x42340000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1d59ec)) // fptosi
            return;
    L1d59ec:
        f[13] = 0;
        r[3].ud[0] = 0x41a00000;
        f[0] = r[3].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5] = r[21];
        r[6] = r[19];
        r[7] = r[2];
        r[8] = r[20];
        r[9].ud[0] = 3;
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x1d5a28)) // CCollisionData::Set
            return;
    L1d5a28:
        r[16] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] == r[2].ud[0])
            goto L1d5a70;
        r[5].ud[0] = sx(gpWord(call, -0x6210));
        r[4].ud[0] = 0xa;
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x3d80));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x70) = r[4].uw[0];
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x3d80));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x74) = r[4].uw[0];
    L1d5a70:
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1d5b00;
        }
        r[4].ud[0] = sx(w.dunBombLight);
        r[17] = r[4];
        r[5] = r[21];
        if (call.callGuest(8, 0x121830, 0x1d5aa0)) // sceVu0CopyVector
            return;
    L1d5aa0:
        r[2].ud[0] = 0x3f800000;
        word(call, r[17].uw[0] + 0xc) = r[2].uw[0];
        r[2].ud[0] = 0x41f00000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
        word(call, r[17].uw[0] + 0x10) = f[0];
        word(call, r[17].uw[0] + 0x14) = f[0];
        word(call, r[17].uw[0] + 0x18) = 0;
        r[2].ud[0] = 0x41700000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
        word(call, r[17].uw[0] + 0x1c) = f[0];
        word(call, r[17].uw[0] + 0x20) = 0;
        word(call, r[17].uw[0] + 0x24) = 0;
        r[2].ud[0] = 1;
        word(call, r[17].uw[0] + 0x28) = r[2].uw[0];
        goto L1d5b00;
    L1d5af0:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1d5af4:
        r[2].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d5984))
                return;
            goto L1d5984;
        }
    L1d5b00:
        r[2] = r[16];
        f[20] = word(call, call.sp());
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1d5940, 0x1d59a0, 0x1d59c0, 0x1d59d4, 0x1d59ec, 0x1d5a28, 0x1d5aa0, 0x1d5984);
}
