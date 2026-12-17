// The move check: a move from one point to another against the map's collision polygons (MoveCheck, the player's and
// the characters' in town and in the dungeon; the cheats' no-clip hook wraps it).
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

    // int MoveCheck(float *, float *, float *, MoveCheckInfo *, CCPoly *, int, int): a move checked against the
    // collision polygons: where it stops, the wall hit.
    DC_ROUTINE(0x14a680, "MoveCheck__FPfPfPfP13MoveCheckInfoP6CCPolyii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x14a77c: goto L14a77c;
        case 0x14a808: goto L14a808;
        case 0x14a890: goto L14a890;
        case 0x14a96c: goto L14a96c;
        case 0x14a9a0: goto L14a9a0;
        case 0x14a9b8: goto L14a9b8;
        case 0x14a9c4: goto L14a9c4;
        case 0x14a9ec: goto L14a9ec;
        case 0x14a978: goto L14a978;
        case 0x14ab5c: goto L14ab5c;
        default: break;
        }
        call.open(0x180, saves);
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[23] = r[8];
        word(call, call.sp() + 0xdc) = r[9].uw[0];
        word(call, call.sp() + 0xd8) = r[10].uw[0];
        f[0] = word(call, r[4].uw[0]);
        word(call, r[6].uw[0]) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x4);
        word(call, r[6].uw[0] + 0x4) = f[0];
        f[0] = word(call, r[4].uw[0] + 0x8);
        word(call, r[6].uw[0] + 0x8) = f[0];
        f[1] = word(call, r[4].uw[0]);
        f[0] = word(call, r[5].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xf0) = f[0];
        f[1] = word(call, r[4].uw[0] + 0x4);
        r[2].ud[0] = 0x41880000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[16].ud[0] = sx(call.sp() + 0xf4);
        word(call, r[16].uw[0]) = f[0];
        f[1] = word(call, r[4].uw[0] + 0x8);
        f[0] = word(call, r[5].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[22].ud[0] = sx(call.sp() + 0xf8);
        word(call, r[22].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0xf0);
        word(call, call.sp() + 0x100) = f[0];
        f[1] = word(call, r[4].uw[0] + 0x4);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        f[0] = word(call, r[5].uw[0] + 0x4);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[30].ud[0] = sx(call.sp() + 0x104);
        word(call, r[30].uw[0]) = f[0];
        f[0] = word(call, r[22].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0x108);
        word(call, r[17].uw[0]) = f[0];
        r[4] = r[23];
        r[5].ud[0] = sx(word(call, call.sp() + 0xdc));
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7].ud[0] = sx(call.sp() + 0x100);
        r[8].ud[0] = sx(call.sp() + 0xe0);
        r[9] = {};
        if (call.callGuest(8, 0x149d50, 0x14a77c)) // CheckHit
            return;
    L14a77c:
        if (sd(r[2].ud[0]) < 0)
            goto L14a78c;
        word(call, r[20].uw[0] + 0x8) = 0;
        word(call, r[20].uw[0]) = 0;
    L14a78c:
        f[0] = word(call, r[21].uw[0]);
        word(call, call.sp() + 0xf0) = f[0];
        f[1] = word(call, r[21].uw[0] + 0x4);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0]) = f[0];
        f[0] = word(call, r[21].uw[0] + 0x8);
        word(call, r[22].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0xf0);
        f[0] = word(call, r[20].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x100) = f[0];
        f[1] = word(call, r[16].uw[0]);
        f[0] = word(call, r[20].uw[0] + 0x4);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[30].uw[0]) = f[0];
        f[1] = word(call, r[22].uw[0]);
        f[0] = word(call, r[20].uw[0] + 0x8);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0]) = f[0];
        r[4] = r[23];
        r[5].ud[0] = sx(word(call, call.sp() + 0xdc));
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7].ud[0] = sx(call.sp() + 0x100);
        r[8].ud[0] = sx(call.sp() + 0xe0);
        r[9] = {};
        r[10].ud[0] = sx(word(call, call.sp() + 0xd8));
        if (call.callGuest(8, 0x149d50, 0x14a808)) // CheckHit
            return;
    L14a808:
        r[3].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        r[3].ud[0] = r[3].ud[0] ^ 0x1;
        word(call, call.sp() + 0xb0) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, call.sp() + 0xb0));
        if (r[3].ud[0] != 0)
            goto L14a868;
        f[0] = word(call, call.sp() + 0x100);
        word(call, call.sp() + 0xf0) = f[0];
        f[0] = word(call, r[30].uw[0]);
        word(call, r[16].uw[0]) = f[0];
        f[0] = word(call, r[17].uw[0]);
        word(call, r[22].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0xf0);
        word(call, call.sp() + 0x100) = f[0];
        f[1] = word(call, r[16].uw[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[30].uw[0]) = f[0];
        f[0] = word(call, r[22].uw[0]);
        word(call, r[17].uw[0]) = f[0];
        goto L14a930;
    L14a868:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        r[4].ud[0] = sx(r[2].uw[0] + 0x30);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x14a890)) // sceVu0Normalize
            return;
    L14a890:
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        f[1] = word(call, r[2].uw[0] + 0x34);
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L14a8f0;
        }
        r[2].ud[0] = 0xffffffffbf000000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L14a8f0;
        }
        f[0] = word(call, r[21].uw[0]);
        word(call, call.sp() + 0x100) = f[0];
        f[0] = word(call, r[21].uw[0] + 0x4);
        word(call, r[30].uw[0]) = f[0];
        f[0] = word(call, r[21].uw[0] + 0x8);
        word(call, r[17].uw[0]) = f[0];
        goto L14a930;
    L14a8f0:
        f[0] = word(call, call.sp() + 0xe0);
        word(call, call.sp() + 0xf0) = f[0];
        r[2].ud[0] = 0x40800000;
        f[1] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0xe4);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0xe8);
        word(call, r[22].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0xf0);
        word(call, call.sp() + 0x100) = f[0];
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[30].uw[0]) = f[0];
        f[0] = word(call, r[22].uw[0]);
        word(call, r[17].uw[0]) = f[0];
    L14a930:
        word(call, r[18].uw[0] + 0x60) = 0;
        word(call, r[18].uw[0]) = 0;
        r[2].ud[0] = 0x40000000;
        f[20] = r[2].uw[0];
        f[1] = word(call, r[20].uw[0] + 0x4);
        f[0] = gpWord(call, -0x7f80);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L14a95c;
        }
        f[20] = 0;
    L14a95c:
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x121830, 0x14a96c)) // sceVu0CopyVector
            return;
    L14a96c:
        r[21] = {};
        goto L14aac8;
    L14a978:
        r[2].ud[0] = 0x41700000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7] = r[23];
        r[8].ud[0] = sx(word(call, call.sp() + 0xdc));
        r[9].ud[0] = sx(word(call, call.sp() + 0xd8));
        if (call.callGuest(8, 0x14abb0, 0x14a9a0)) // GetFootPoly
            return;
    L14a9a0:
        if (r[2].ud[0] == 0)
            goto L14aaa4;
        r[4].ud[0] = sx(call.sp() + 0x140);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x14a9b8)) // sceVu0Normalize
            return;
    L14a9b8:
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[4].ud[0] = sx(r[18].uw[0] + 0x10);
        r[3].ud[0] = 5;
    L14a9c4:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x14a9c4))
                return;
            goto L14a9c4;
        }
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[4].ud[0] = sx(r[18].uw[0] + 0x70);
        r[3].ud[0] = 5;
    L14a9ec:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x14a9ec))
                return;
            goto L14a9ec;
        }
        r[3].ud[0] = 1;
        word(call, r[18].uw[0] + 0x60) = r[3].uw[0];
        r[2].ud[0] = sx(call.sp() + 0xe0);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, (r[18].uw[0] + 0xc0), &r[2]);
        f[1] = word(call, r[16].uw[0]);
        f[0] = word(call, r[20].uw[0] + 0x4);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        f[1] = bozo::fsub(call.ctx, f[0], f[20]);
        f[0] = word(call, call.sp() + 0xe4);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L14aa98;
        }
        word(call, r[18].uw[0]) = r[3].uw[0];
        f[1] = word(call, call.sp() + 0x144);
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L14aad4;
        }
        r[2].ud[0] = 0xffffffffbf000000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L14aad4;
        }
        goto L14aad4;
    L14aa98:
        word(call, r[18].uw[0]) = 0;
        goto L14aad4;
    L14aaa4:
        f[1] = word(call, call.sp() + 0x160);
        f[0] = gpWord(call, -0x7de8);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x160) = f[0];
        f[1] = word(call, call.sp() + 0x168);
        f[0] = gpWord(call, -0x7f5c);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x168) = f[0];
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
    L14aac8:
        r[2].ud[0] = sd(r[21].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14a978))
                return;
            goto L14a978;
        }
    L14aad4:
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        if (r[2].ud[0] == 0)
            goto L14ab00;
        f[0] = word(call, call.sp() + 0xe0);
        word(call, r[19].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0xe4);
        word(call, r[19].uw[0] + 0x4) = f[0];
        f[0] = word(call, call.sp() + 0xe8);
        word(call, r[19].uw[0] + 0x8) = f[0];
        goto L14ab18;
    L14ab00:
        f[0] = word(call, call.sp() + 0x100);
        word(call, r[19].uw[0]) = f[0];
        f[0] = word(call, r[30].uw[0]);
        word(call, r[19].uw[0] + 0x4) = f[0];
        f[0] = word(call, r[17].uw[0]);
        word(call, r[19].uw[0] + 0x8) = f[0];
    L14ab18:
        bozo::load128(call.ram, call.ctx, call.rt, r[19].uw[0], &r[2]);
        r[6].ud[0] = sx(call.sp() + 0x170);
        bozo::store128(call.ram, call.ctx, call.rt, r[6].uw[0], &r[2]);
        f[1] = word(call, call.sp() + 0x174);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x174) = f[0];
        r[2].ud[0] = 0x40a00000;
        f[12] = r[2].uw[0];
        r[4] = r[23];
        r[5].ud[0] = sx(word(call, call.sp() + 0xdc));
        r[7].ud[0] = sx(call.sp() + 0x100);
        r[8].ud[0] = sx(word(call, call.sp() + 0xd8));
        if (call.callGuest(8, 0x14af70, 0x14ab5c)) // CheckWidth
            return;
    L14ab5c:
        if (r[2].ud[0] == 0)
            goto L14ab74;
        f[0] = word(call, call.sp() + 0x100);
        word(call, r[19].uw[0]) = f[0];
        f[0] = word(call, r[17].uw[0]);
        word(call, r[19].uw[0] + 0x8) = f[0];
    L14ab74:
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x180, saves);
    }
    DC_RESUMES(0x14a680, 0x14a77c, 0x14a808, 0x14a890, 0x14a96c, 0x14a9a0, 0x14a9b8, 0x14a9c4, 0x14a9ec, 0x14a978,
               0x14ab5c);
}
