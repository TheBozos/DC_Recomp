// The move check: a move from one point to another against the map's collision polygons (MoveCheck, the player's and
// the characters' in town and in the dungeon; the cheats' no-clip hook wraps it).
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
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
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[23] = r[8];
        DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xdc) = r[9].uw[0];
        DC_MEMBER(ArgSpills, r10, call.ram, call.sp() + 0xd8) = r[10].uw[0];
        DC_FIELD(FVector, x, call.ram, r[6].uw[0]) = DC_FIELD(FVector, x, call.ram, r[4].uw[0]);
        DC_FIELD(FVector, y, call.ram, r[6].uw[0]) = DC_FIELD(FVector, y, call.ram, r[4].uw[0]);
        DC_FIELD(FVector, z, call.ram, r[6].uw[0]) = DC_FIELD(FVector, z, call.ram, r[4].uw[0]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = bozo::fadd(call.ctx, DC_FIELD(FVector, x, call.ram, r[4].uw[0]), DC_FIELD(FVector, x, call.ram, r[5].uw[0]));
        r[16].ud[0] = sx(call.sp() + 0xf4);
        DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = bozo::fadd(call.ctx, 0x41880000u, DC_FIELD(FVector, y, call.ram, r[4].uw[0]));
        r[22].ud[0] = sx(call.sp() + 0xf8);
        DC_MEMBER(FVector, z, call.ram, r[22].uw[0]) = bozo::fadd(call.ctx, DC_FIELD(FVector, z, call.ram, r[4].uw[0]), DC_FIELD(FVector, x, call.ram, r[5].uw[0]));
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
        r[2].ud[0] = 0x40800000;
        f[1] = bozo::fadd(call.ctx, r[2].uw[0], DC_FIELD(FVector, y, call.ram, r[4].uw[0]));
        r[30].ud[0] = sx(call.sp() + 0x104);
        DC_MEMBER(FVector, y, call.ram, r[30].uw[0]) = bozo::fadd(call.ctx, f[1], DC_FIELD(FVector, y, call.ram, r[5].uw[0]));
        f[0] = DC_MEMBER(FVector, z, call.ram, r[22].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0x108);
        DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) = f[0];
        r[4] = r[23];
        r[5].ud[0] = sx(DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xdc));
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7].ud[0] = sx(call.sp() + 0x100);
        r[8].ud[0] = sx(call.sp() + 0xe0);
        r[9] = {};
        if (call.callGuest(8, 0x149d50, 0x14a77c)) // CheckHit
            return;
    L14a77c:
        if (sd(r[2].ud[0]) >= 0)
        {
            DC_FIELD(FVector, z, call.ram, r[20].uw[0]) = 0;
            DC_FIELD(FVector, x, call.ram, r[20].uw[0]) = 0;
        }
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = word(call, r[21].uw[0]);
        r[2].ud[0] = 0x40800000;
        DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = bozo::fadd(call.ctx, r[2].uw[0], word(call, r[21].uw[0] + 0x4));
        DC_MEMBER(FVector, z, call.ram, r[22].uw[0]) = word(call, r[21].uw[0] + 0x8);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0), DC_FIELD(FVector, x, call.ram, r[20].uw[0]));
        DC_MEMBER(FVector, y, call.ram, r[30].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[16].uw[0]), DC_FIELD(FVector, y, call.ram, r[20].uw[0]));
        f[1] = DC_MEMBER(FVector, z, call.ram, r[22].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], DC_FIELD(FVector, z, call.ram, r[20].uw[0]));
        DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) = f[0];
        r[4] = r[23];
        r[5].ud[0] = sx(DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xdc));
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7].ud[0] = sx(call.sp() + 0x100);
        r[8].ud[0] = sx(call.sp() + 0xe0);
        r[9] = {};
        r[10].ud[0] = sx(DC_MEMBER(ArgSpills, r10, call.ram, call.sp() + 0xd8));
        if (call.callGuest(8, 0x149d50, 0x14a808)) // CheckHit
            return;
    L14a808:
        r[3].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        r[3].ud[0] = r[3].ud[0] ^ 0x1;
        DC_MEMBER(MoveCheckFrame, free, call.ram, call.sp() + 0xb0) = r[3].uw[0];
        r[3].ud[0] = sx(DC_MEMBER(MoveCheckFrame, free, call.ram, call.sp() + 0xb0));
        if (r[3].ud[0] == 0)
        {
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100);
            DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = DC_MEMBER(FVector, y, call.ram, r[30].uw[0]);
            DC_MEMBER(FVector, z, call.ram, r[22].uw[0]) = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
            f[1] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
            r[2].ud[0] = 0x40800000;
            DC_MEMBER(FVector, y, call.ram, r[30].uw[0]) = bozo::fsub(call.ctx, f[1], r[2].uw[0]);
            f[0] = DC_MEMBER(FVector, z, call.ram, r[22].uw[0]);
            DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            DC_MEMBER(MoveCheckFrame, wall, call.ram, call.sp() + 0xc0) = r[23].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4);
            r[2].ud[0] = sx(DC_MEMBER(MoveCheckFrame, wall, call.ram, call.sp() + 0xc0));
            r[4].ud[0] = sx(r[2].uw[0] + 0x30);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x14a890)) // sceVu0Normalize
                return;
        L14a890:
            f[1] = DC_FIELD(CollisionPoly, normal.y, call.ram, DC_MEMBER(MoveCheckFrame, wall, call.ram, call.sp() + 0xc0));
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
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100) = word(call, r[21].uw[0]);
            DC_MEMBER(FVector, y, call.ram, r[30].uw[0]) = word(call, r[21].uw[0] + 0x4);
            f[0] = word(call, r[21].uw[0] + 0x8);
            DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) = f[0];
            goto L14a930;
        L14a8f0:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0);
            r[2].ud[0] = 0x40800000;
            f[1] = r[2].uw[0];
            DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4));
            DC_MEMBER(FVector, z, call.ram, r[22].uw[0]) = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xe8);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
            DC_MEMBER(FVector, y, call.ram, r[30].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, r[16].uw[0]), f[1]);
            f[0] = DC_MEMBER(FVector, z, call.ram, r[22].uw[0]);
            DC_MEMBER(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
    L14a930:
        DC_FIELD(MoveCheckInfo, polyFound, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(MoveCheckInfo, onFloor, call.ram, r[18].uw[0]) = 0;
        r[2].ud[0] = 0x40000000;
        f[20] = r[2].uw[0];
        f[1] = DC_FIELD(FVector, y, call.ram, r[20].uw[0]);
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
        r[8].ud[0] = sx(DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xdc));
        r[9].ud[0] = sx(DC_MEMBER(ArgSpills, r10, call.ram, call.sp() + 0xd8));
        if (call.callGuest(8, 0x14abb0, 0x14a9a0)) // GetFootPoly
            return;
    L14a9a0:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x140);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x14a9b8)) // sceVu0Normalize
                return;
        L14a9b8:
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[4].ud[0] = sx(r[18].uw[0] + 0x10);
            r[3].ud[0] = 5;
            for (;;)
            {
            L14a9c4:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x14a9c4))
                    return;
            }
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[4].ud[0] = sx(r[18].uw[0] + 0x70);
            r[3].ud[0] = 5;
            for (;;)
            {
            L14a9ec:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x14a9ec))
                    return;
            }
            r[3].ud[0] = 1;
            DC_FIELD(MoveCheckInfo, polyFound, call.ram, r[18].uw[0]) = r[3].uw[0];
            r[2].ud[0] = sx(call.sp() + 0xe0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, (r[18].uw[0] + 0xc0), &r[2]);
            r[2].ud[0] = 0x40800000;
            f[0] = bozo::fsub(call.ctx, bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[16].uw[0]), DC_FIELD(FVector, y, call.ram, r[20].uw[0])), r[2].uw[0]);
            f[1] = bozo::fsub(call.ctx, f[0], f[20]);
            f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L14aa98;
            }
            DC_FIELD(MoveCheckInfo, onFloor, call.ram, r[18].uw[0]) = r[3].uw[0];
            f[1] = DC_MEMBER(MoveCheckFrame, footPoly.normal.y, call.ram, call.sp() + 0x144);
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
            DC_FIELD(MoveCheckInfo, onFloor, call.ram, r[18].uw[0]) = 0;
        }
        else
        {
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160), gpWord(call, -0x7de8));
            f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168);
            f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7f5c));
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168) = f[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L14aac8:
            r[2].ud[0] = sd(r[21].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14a978))
                    return;
                goto L14a978;
            }
        }
    L14aad4:
        r[2].ud[0] = sx(DC_FIELD(MoveCheckInfo, onFloor, call.ram, r[18].uw[0]));
        if (r[2].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[19].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0);
            DC_FIELD(FVector, y, call.ram, r[19].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xe8);
            DC_FIELD(FVector, z, call.ram, r[19].uw[0]) = f[0];
        }
        else
        {
            DC_FIELD(FVector, x, call.ram, r[19].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100);
            DC_FIELD(FVector, y, call.ram, r[19].uw[0]) = DC_MEMBER(FVector, y, call.ram, r[30].uw[0]);
            f[0] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
            DC_FIELD(FVector, z, call.ram, r[19].uw[0]) = f[0];
        }
        lq(call.ram, r[19].uw[0], &r[2]);
        r[6].ud[0] = sx(call.sp() + 0x170);
        sq(call.ram, r[6].uw[0], &r[2]);
        f[1] = DC_MEMBER(MoveCheckFrame, widthPos.y, call.ram, call.sp() + 0x174);
        f[0] = bozo::fadd(call.ctx, f[1], 0x40800000u);
        DC_MEMBER(MoveCheckFrame, widthPos.y, call.ram, call.sp() + 0x174) = f[0];
        r[2].ud[0] = 0x40a00000;
        f[12] = r[2].uw[0];
        r[4] = r[23];
        r[5].ud[0] = sx(DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xdc));
        r[7].ud[0] = sx(call.sp() + 0x100);
        r[8].ud[0] = sx(DC_MEMBER(ArgSpills, r10, call.ram, call.sp() + 0xd8));
        if (call.callGuest(8, 0x14af70, 0x14ab5c)) // CheckWidth
            return;
    L14ab5c:
        if (r[2].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[19].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100);
            f[0] = DC_MEMBER(FVector, z, call.ram, r[17].uw[0]);
            DC_FIELD(FVector, z, call.ram, r[19].uw[0]) = f[0];
        }
        r[2].ud[0] = sx(DC_MEMBER(MoveCheckFrame, free, call.ram, call.sp() + 0xb0));
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x180, saves);
    }
    DC_RESUMES(0x14a680, 0x14a77c, 0x14a808, 0x14a890, 0x14a96c, 0x14a9a0, 0x14a9b8, 0x14a9c4, 0x14a9ec, 0x14a978,
               0x14ab5c);

    // CheckHit(CCPoly *, int, float *, float *, float *, int, int): it calls VectorMaxMin, sceVu0SubVector,
    // sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector.
    DC_ROUTINE(0x149d50, "CheckHit__FP6CCPolyiPfPfPfii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x149db8: goto L149db8;
        case 0x149e04: goto L149e04;
        case 0x149ea8: goto L149ea8;
        case 0x149eb8: goto L149eb8;
        case 0x149ed0: goto L149ed0;
        case 0x149ee0: goto L149ee0;
        case 0x149f54: goto L149f54;
        case 0x149f78: goto L149f78;
        case 0x149fec: goto L149fec;
        case 0x14a01c: goto L14a01c;
        case 0x149dd4: goto L149dd4;
        default: break;
        }
        call.open(0x130, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[23] = r[5];
        r[21] = r[6];
        r[20] = r[7];
        r[19] = r[8];
        r[30] = r[9];
        DC_MEMBER(ArgSpills, r10, call.ram, call.sp() + 0xbc) = r[10].uw[0];
        r[17].ud[0] = sx(0xffffffff);
        r[18] = {};
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x123070, 0x149db8)) // VectorMaxMin
            return;
    L149db8:
        r[3].ud[0] = sx(call.sp() + 0x100);
        r[2].ud[0] = sx(call.sp() + 0x110);
        lq(call.ram, r[3].uw[0], &call.ctx->vu0_vf[10]);
        lq(call.ram, r[2].uw[0], &call.ctx->vu0_vf[11]);
        r[16] = {};
        goto L14a028;
        for (;;)
        {
        L149dd4:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[22].uw[0] + 0x46)));
            r[2].ud[0] = r[3].ud[0] & sx(DC_MEMBER(ArgSpills, r10, call.ram, call.sp() + 0xbc));
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xf0);
                r[5].ud[0] = sx(call.sp() + 0xe0);
                r[6] = r[22];
                r[7].ud[0] = sx(r[22].uw[0] + 0x10);
                r[8].ud[0] = sx(r[22].uw[0] + 0x20);
                if (call.callGuest(8, 0x123090, 0x149e04)) // VectorMaxMin
                    return;
            L149e04:
                f[1] = DC_MEMBER(CheckHitFrame, segmentMax.x, call.ram, call.sp() + 0x100);
                f[0] = DC_MEMBER(CheckHitFrame, polyMin.x, call.ram, call.sp() + 0xe0);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14a020;
                }
                f[1] = DC_MEMBER(CheckHitFrame, segmentMax.y, call.ram, call.sp() + 0x104);
                f[0] = DC_MEMBER(CheckHitFrame, polyMin.y, call.ram, call.sp() + 0xe4);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14a020;
                }
                f[1] = DC_MEMBER(CheckHitFrame, segmentMax.z, call.ram, call.sp() + 0x108);
                f[0] = DC_MEMBER(CheckHitFrame, polyMin.z, call.ram, call.sp() + 0xe8);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14a020;
                }
                f[1] = DC_MEMBER(CheckHitFrame, segmentMin.x, call.ram, call.sp() + 0x110);
                f[0] = DC_MEMBER(CheckHitFrame, polyMax.x, call.ram, call.sp() + 0xf0);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14a020;
                }
                f[1] = DC_MEMBER(CheckHitFrame, segmentMin.y, call.ram, call.sp() + 0x114);
                f[0] = DC_MEMBER(CheckHitFrame, polyMax.y, call.ram, call.sp() + 0xf4);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14a020;
                }
                f[1] = DC_MEMBER(CheckHitFrame, segmentMin.z, call.ram, call.sp() + 0x118);
                f[0] = DC_MEMBER(CheckHitFrame, polyMax.z, call.ram, call.sp() + 0xf8);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14a020;
                }
                r[4].ud[0] = sx(call.sp() + 0x120);
                r[5] = r[21];
                r[6] = r[22];
                if (call.callGuest(8, 0x1217b8, 0x149ea8)) // sceVu0SubVector
                    return;
            L149ea8:
                r[4].ud[0] = sx(r[22].uw[0] + 0x30);
                r[5].ud[0] = sx(call.sp() + 0x120);
                if (call.callGuest(8, 0x121620, 0x149eb8)) // sceVu0InnerProduct
                    return;
            L149eb8:
                f[21] = f[0];
                r[4].ud[0] = sx(call.sp() + 0x120);
                r[5] = r[20];
                r[6] = r[22];
                if (call.callGuest(8, 0x1217b8, 0x149ed0)) // sceVu0SubVector
                    return;
            L149ed0:
                r[4].ud[0] = sx(r[22].uw[0] + 0x30);
                r[5].ud[0] = sx(call.sp() + 0x120);
                if (call.callGuest(8, 0x121620, 0x149ee0)) // sceVu0InnerProduct
                    return;
            L149ee0:
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::le(f[21], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L149f08;
                }
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14a020;
                }
            L149f08:
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[21], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L149f30;
                }
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14a020;
                }
            L149f30:
                r[4] = r[21];
                r[5] = r[20];
                r[6] = r[22];
                r[7].ud[0] = sx(r[22].uw[0] + 0x10);
                r[8].ud[0] = sx(r[22].uw[0] + 0x20);
                r[9].ud[0] = sx(r[22].uw[0] + 0x30);
                r[10].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x123230, 0x149f54)) // IntersectionPoint_line_poly3
                    return;
            L149f54:
                if (r[2].ud[0] != 0)
                {
                    if (r[30].ud[0] == 0)
                    {
                        r[17] = r[16];
                        r[4] = r[19];
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        if (call.callGuest(8, 0x121830, 0x149f78)) // sceVu0CopyVector
                            return;
                    L149f78:
                        goto L14a034;
                    }
                    DC_MEMBER(CheckHitFrame, toHit.x, call.ram, call.sp() + 0xd0) = bozo::fsub(call.ctx, DC_FIELD(FVector, x, call.ram, r[21].uw[0]), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0));
                    DC_MEMBER(CheckHitFrame, toHit.y, call.ram, call.sp() + 0xd4) = bozo::fsub(call.ctx, DC_FIELD(FVector, y, call.ram, r[21].uw[0]), DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4));
                    DC_MEMBER(CheckHitFrame, toHit.z, call.ram, call.sp() + 0xd8) = bozo::fsub(call.ctx, DC_FIELD(FVector, z, call.ram, r[21].uw[0]), DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8));
                    f[0] = DC_MEMBER(CheckHitFrame, toHit.x, call.ram, call.sp() + 0xd0);
                    f[1] = bozo::fmul(call.ctx, f[0], f[0]);
                    f[0] = DC_MEMBER(CheckHitFrame, toHit.y, call.ram, call.sp() + 0xd4);
                    f[0] = bozo::fmul(call.ctx, f[0], f[0]);
                    call.ctx->facc = bozo::fadd(call.ctx, f[1], f[0]);
                    f[0] = DC_MEMBER(CheckHitFrame, toHit.z, call.ram, call.sp() + 0xd8);
                    f[0] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
                    if (r[18].ud[0] == 0)
                    {
                        r[17] = r[16];
                        f[20] = f[0];
                        r[4] = r[19];
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        if (call.callGuest(8, 0x121830, 0x149fec)) // sceVu0CopyVector
                            return;
                    L149fec:
                    }
                    else
                    {
                        {
                            const bool c = bozo::ps2f::le(f[20], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L14a01c;
                        }
                        r[17] = r[16];
                        f[20] = f[0];
                        r[4] = r[19];
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        if (call.callGuest(8, 0x121830, 0x14a01c)) // sceVu0CopyVector
                            return;
                    }
                L14a01c:
                    r[18].ud[0] = 1;
                }
            }
        L14a020:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[22].ud[0] = sx(r[22].uw[0] + 0x50);
        L14a028:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x149dd4))
                return;
        }
    L14a034:
        r[2] = r[17];
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x130, saves);
    }
    DC_RESUMES(0x149d50, 0x149db8, 0x149e04, 0x149ea8, 0x149eb8, 0x149ed0, 0x149ee0, 0x149f54, 0x149f78, 0x149fec,
               0x14a01c, 0x149dd4);

    // CheckHitVertical(CCPoly *, int, float *, float, float *, int): it calls IntersectionPoint_line_poly3.
    DC_ROUTINE(0x14a080, "CheckHitVertical__FP6CCPolyiPffPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x14a124: goto L14a124;
        case 0x14a0f0: goto L14a0f0;
        default: break;
        }
        call.open(0xa0, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        f[21] = f[12];
        r[19] = r[7];
        r[18] = r[8];
        r[17].ud[0] = sx(0xffffffff);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = DC_FIELD(FVector, x, call.ram, r[6].uw[0]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94) = bozo::fadd(call.ctx, DC_FIELD(FVector, y, call.ram, r[6].uw[0]), f[12]);
        f[0] = DC_FIELD(FVector, z, call.ram, r[6].uw[0]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98) = f[0];
        r[16] = {};
        goto L14a1d4;
        for (;;)
        {
        L14a0f0:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[22].uw[0] + 0x46))) & r[18].ud[0];
            if (r[2].ud[0] == 0)
            {
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6] = r[22];
                r[7].ud[0] = sx(r[22].uw[0] + 0x10);
                r[8].ud[0] = sx(r[22].uw[0] + 0x20);
                r[9].ud[0] = sx(r[22].uw[0] + 0x30);
                r[10] = r[19];
                if (call.callGuest(8, 0x123230, 0x14a124)) // IntersectionPoint_line_poly3
                    return;
            L14a124:
                if (r[2].ud[0] != 0)
                {
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[21], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L14a18c;
                    }
                    f[0] = DC_FIELD(FVector, y, call.ram, r[20].uw[0]);
                    f[1] = word(call, r[19].uw[0] + 0x4);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L14a1cc;
                    }
                    if (sd(r[17].ud[0]) >= 0)
                    {
                        if (sd(r[17].ud[0]) < 0)
                            goto L14a1cc;
                        {
                            const bool c = bozo::ps2f::le(f[20], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L14a1cc;
                        }
                    }
                    f[20] = f[1];
                    r[17] = r[16];
                    goto L14a1cc;
                L14a18c:
                    f[0] = DC_FIELD(FVector, y, call.ram, r[20].uw[0]);
                    f[1] = word(call, r[19].uw[0] + 0x4);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L14a1cc;
                    }
                    if (sd(r[17].ud[0]) >= 0)
                    {
                        if (sd(r[17].ud[0]) < 0)
                            goto L14a1cc;
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L14a1cc;
                        }
                    }
                    f[20] = f[1];
                    r[17] = r[16];
                }
            }
        L14a1cc:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[22].ud[0] = sx(r[22].uw[0] + 0x50);
        L14a1d4:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x14a0f0))
                return;
        }
        if (sd(r[17].ud[0]) >= 0)
        {
            word(call, r[19].uw[0] + 0x4) = f[20];
        }
        r[2] = r[17];
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x14a080, 0x14a124, 0x14a0f0);

    // CheckHits(CCPoly *, int, float *, float *, int, int *, float (*)[4], int, int): it calls VectorMaxMin,
    // sceVu0SubVector, sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector, DistVector.
    DC_ROUTINE(0x14a230, "CheckHits__FP6CCPolyiPfPfiPiPA4_fii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x14a294: goto L14a294;
        case 0x14a2e0: goto L14a2e0;
        case 0x14a384: goto L14a384;
        case 0x14a394: goto L14a394;
        case 0x14a3ac: goto L14a3ac;
        case 0x14a3bc: goto L14a3bc;
        case 0x14a430: goto L14a430;
        case 0x14a468: goto L14a468;
        case 0x14a478: goto L14a478;
        case 0x14a2b0: goto L14a2b0;
        case 0x14a524: goto L14a524;
        case 0x14a53c: goto L14a53c;
        case 0x14a550: goto L14a550;
        case 0x14a4d0: goto L14a4d0;
        case 0x14a4c4: goto L14a4c4;
        case 0x14a5e8: goto L14a5e8;
        case 0x14a600: goto L14a600;
        case 0x14a614: goto L14a614;
        case 0x14a594: goto L14a594;
        case 0x14a588: goto L14a588;
        default: break;
        }
        call.open(0x130, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[30] = r[5];
        r[21] = r[6];
        r[23] = r[7];
        DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xbc) = r[8].uw[0];
        r[20] = r[9];
        r[19] = r[10];
        r[18] = r[11];
        r[17] = {};
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x123070, 0x14a294)) // VectorMaxMin
            return;
    L14a294:
        r[3].ud[0] = sx(call.sp() + 0xf0);
        r[2].ud[0] = sx(call.sp() + 0x100);
        lq(call.ram, r[3].uw[0], &call.ctx->vu0_vf[10]);
        lq(call.ram, r[2].uw[0], &call.ctx->vu0_vf[11]);
        r[16] = {};
        goto L14a490;
        for (;;)
        {
        L14a2b0:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[22].uw[0] + 0x46)));
            r[2].ud[0] = r[3].ud[0] & sx(DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0x130));
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[5].ud[0] = sx(call.sp() + 0xd0);
                r[6] = r[22];
                r[7].ud[0] = sx(r[22].uw[0] + 0x10);
                r[8].ud[0] = sx(r[22].uw[0] + 0x20);
                if (call.callGuest(8, 0x123090, 0x14a2e0)) // VectorMaxMin
                    return;
            L14a2e0:
                f[1] = DC_MEMBER(CheckHitsFrame, lineMax.x, call.ram, call.sp() + 0xf0);
                f[0] = DC_MEMBER(CheckHitsFrame, polyMin.x, call.ram, call.sp() + 0xd0);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14a488;
                }
                f[1] = DC_MEMBER(CheckHitsFrame, lineMax.y, call.ram, call.sp() + 0xf4);
                f[0] = DC_MEMBER(CheckHitsFrame, polyMin.y, call.ram, call.sp() + 0xd4);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14a488;
                }
                f[1] = DC_MEMBER(CheckHitsFrame, lineMax.z, call.ram, call.sp() + 0xf8);
                f[0] = DC_MEMBER(CheckHitsFrame, polyMin.z, call.ram, call.sp() + 0xd8);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14a488;
                }
                f[1] = DC_MEMBER(CheckHitsFrame, lineMin.x, call.ram, call.sp() + 0x100);
                f[0] = DC_MEMBER(CheckHitsFrame, polyMax.x, call.ram, call.sp() + 0xe0);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14a488;
                }
                f[1] = DC_MEMBER(CheckHitsFrame, lineMin.y, call.ram, call.sp() + 0x104);
                f[0] = DC_MEMBER(CheckHitsFrame, polyMax.y, call.ram, call.sp() + 0xe4);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14a488;
                }
                f[1] = DC_MEMBER(CheckHitsFrame, lineMin.z, call.ram, call.sp() + 0x108);
                f[0] = DC_MEMBER(CheckHitsFrame, polyMax.z, call.ram, call.sp() + 0xe8);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14a488;
                }
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[5] = r[21];
                r[6] = r[22];
                if (call.callGuest(8, 0x1217b8, 0x14a384)) // sceVu0SubVector
                    return;
            L14a384:
                r[4].ud[0] = sx(r[22].uw[0] + 0x30);
                r[5].ud[0] = sx(call.sp() + 0x110);
                if (call.callGuest(8, 0x121620, 0x14a394)) // sceVu0InnerProduct
                    return;
            L14a394:
                f[20] = f[0];
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[5] = r[23];
                r[6] = r[22];
                if (call.callGuest(8, 0x1217b8, 0x14a3ac)) // sceVu0SubVector
                    return;
            L14a3ac:
                r[4].ud[0] = sx(r[22].uw[0] + 0x30);
                r[5].ud[0] = sx(call.sp() + 0x110);
                if (call.callGuest(8, 0x121620, 0x14a3bc)) // sceVu0InnerProduct
                    return;
            L14a3bc:
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::le(f[20], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14a3e4;
                }
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14a488;
                }
            L14a3e4:
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[20], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L14a40c;
                }
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L14a488;
                }
            L14a40c:
                r[4] = r[21];
                r[5] = r[23];
                r[6] = r[22];
                r[7].ud[0] = sx(r[22].uw[0] + 0x10);
                r[8].ud[0] = sx(r[22].uw[0] + 0x20);
                r[9].ud[0] = sx(r[22].uw[0] + 0x30);
                r[10].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x123230, 0x14a430)) // IntersectionPoint_line_poly3
                    return;
            L14a430:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xbc));
                    r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L14a49c;
                    word(call, r[20].uw[0] + (r[17].uw[0] << 2)) = r[16].uw[0];
                    r[2].ud[0] = sx(r[17].uw[0] << 4);
                    r[4].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    if (call.callGuest(8, 0x121830, 0x14a468)) // sceVu0CopyVector
                        return;
                L14a468:
                    r[4] = r[21];
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    if (call.callGuest(8, 0x123590, 0x14a478)) // DistVector
                        return;
                L14a478:
                    r[2].ud[0] = sx((r[17].uw[0] << 4) + r[19].uw[0]);
                    word(call, r[2].uw[0] + 0xc) = f[0];
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                }
            }
        L14a488:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[22].ud[0] = sx(r[22].uw[0] + 0x50);
        L14a490:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x14a2b0))
                return;
        }
    L14a49c:
        if (r[18].ud[0] == 0)
        {
            r[2] = r[17];
        }
        else
        {
            if (sd(r[18].ud[0]) > 0)
            {
                r[16] = {};
                goto L14a564;
                for (;;)
                {
                L14a4c4:
                    r[21].ud[0] = sx(r[16].uw[0] + 0x1);
                    goto L14a554;
                    for (;;)
                    {
                    L14a4d0:
                        r[5].ud[0] = sx((r[16].uw[0] << 4) + r[19].uw[0]);
                        f[1] = word(call, r[5].uw[0] + 0xc);
                        r[2].ud[0] = sx((r[21].uw[0] << 4) + r[19].uw[0]);
                        f[0] = word(call, r[2].uw[0] + 0xc);
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L14a550;
                        }
                        r[4].ud[0] = sx(r[20].uw[0] + (r[16].uw[0] << 2));
                        r[6].ud[0] = sx(word(call, r[4].uw[0]));
                        r[3].ud[0] = sx(r[20].uw[0] + (r[21].uw[0] << 2));
                        r[2].ud[0] = sx(word(call, r[3].uw[0]));
                        word(call, r[4].uw[0]) = r[2].uw[0];
                        word(call, r[3].uw[0]) = r[6].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0x120);
                        if (call.callGuest(8, 0x121830, 0x14a524)) // sceVu0CopyVector
                            return;
                    L14a524:
                        r[4].ud[0] = sx(r[19].uw[0] + (r[16].uw[0] << 4));
                        r[2].ud[0] = sx(r[21].uw[0] << 4);
                        r[5].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                        if (call.callGuest(8, 0x121830, 0x14a53c)) // sceVu0CopyVector
                            return;
                    L14a53c:
                        r[2].ud[0] = sx(r[21].uw[0] << 4);
                        r[4].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x120);
                        if (call.callGuest(8, 0x121830, 0x14a550)) // sceVu0CopyVector
                            return;
                    L14a550:
                        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
                    L14a554:
                        r[2].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x14a4d0))
                            return;
                    }
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L14a564:
                    r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(r[17].uw[0] - 0x1)) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x14a4c4))
                        return;
                }
            }
            if (sd(r[18].ud[0]) < 0)
            {
                r[16] = {};
                goto L14a628;
                for (;;)
                {
                L14a588:
                    r[21].ud[0] = sx(r[16].uw[0] + 0x1);
                    goto L14a618;
                    for (;;)
                    {
                    L14a594:
                        r[5].ud[0] = sx((r[16].uw[0] << 4) + r[19].uw[0]);
                        f[1] = word(call, r[5].uw[0] + 0xc);
                        r[2].ud[0] = sx((r[21].uw[0] << 4) + r[19].uw[0]);
                        f[0] = word(call, r[2].uw[0] + 0xc);
                        {
                            const bool c = bozo::ps2f::le(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L14a614;
                        }
                        r[4].ud[0] = sx(r[20].uw[0] + (r[16].uw[0] << 2));
                        r[6].ud[0] = sx(word(call, r[4].uw[0]));
                        r[3].ud[0] = sx(r[20].uw[0] + (r[21].uw[0] << 2));
                        r[2].ud[0] = sx(word(call, r[3].uw[0]));
                        word(call, r[4].uw[0]) = r[2].uw[0];
                        word(call, r[3].uw[0]) = r[6].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0x120);
                        if (call.callGuest(8, 0x121830, 0x14a5e8)) // sceVu0CopyVector
                            return;
                    L14a5e8:
                        r[4].ud[0] = sx(r[19].uw[0] + (r[16].uw[0] << 4));
                        r[2].ud[0] = sx(r[21].uw[0] << 4);
                        r[5].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                        if (call.callGuest(8, 0x121830, 0x14a600)) // sceVu0CopyVector
                            return;
                    L14a600:
                        r[2].ud[0] = sx(r[21].uw[0] << 4);
                        r[4].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0x120);
                        if (call.callGuest(8, 0x121830, 0x14a614)) // sceVu0CopyVector
                            return;
                    L14a614:
                        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
                    L14a618:
                        r[2].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x14a594))
                            return;
                    }
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L14a628:
                    r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(r[17].uw[0] - 0x1)) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x14a588))
                        return;
                }
            }
            r[2] = r[17];
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x130, saves);
    }
    DC_RESUMES(0x14a230, 0x14a294, 0x14a2e0, 0x14a384, 0x14a394, 0x14a3ac, 0x14a3bc, 0x14a430, 0x14a468, 0x14a478,
               0x14a2b0, 0x14a524, 0x14a53c, 0x14a550, 0x14a4d0, 0x14a4c4, 0x14a5e8, 0x14a600, 0x14a614, 0x14a594,
               0x14a588);

    // GetFootPoly(float *, float, CCPoly *, float *, CCPoly *, int, int): it calls sceVu0CopyVector, CheckHits.
    DC_ROUTINE(0x14abb0, "GetFootPoly__FPffP6CCPolyPfP6CCPolyii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {21, 0x70}, {20, 0x60}, {19, 0x50},
                                                                    {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x14ac00: goto L14ac00;
        case 0x14ac10: goto L14ac10;
        case 0x14ac48: goto L14ac48;
        case 0x14ac94: goto L14ac94;
        case 0x14acc0: goto L14acc0;
        case 0x14accc: goto L14accc;
        default: break;
        }
        call.open(0x550, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10) = f[20];
        r[18] = r[4];
        f[20] = f[12];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x14ac00)) // sceVu0CopyVector
            return;
    L14ac00:
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x14ac10)) // sceVu0CopyVector
            return;
    L14ac10:
        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x124), f[20]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x124) = f[0];
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[16].ud[0];
        r[4] = r[19];
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = sx(call.sp() + 0x120);
        r[8].ud[0] = 0x20;
        r[9].ud[0] = sx(call.sp() + 0x90);
        r[10].ud[0] = sx(call.sp() + 0x130);
        r[11].ud[0] = 1;
        if (call.callGuest(8, 0x14a230, 0x14ac48)) // CheckHits
            return;
    L14ac48:
        r[16] = r[2];
        DC_MEMBER(GetFootPolyFrame, attrs[0], call.ram, call.sp() + 0x530) = static_cast<uint16_t>(0);
        r[17].ud[0] = sx(call.sp() + 0x532);
        DC_MEMBER(GetFootPolyFrame, attrs[1], call.ram, r[17].uw[0]) = static_cast<uint16_t>(0);
        r[18].ud[0] = sx(call.sp() + 0x534);
        DC_MEMBER(GetFootPolyFrame, attrs[2], call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
        r[2].ud[0] = sx(call.sp() + 0x530);
        r[3].ud[0] = sx(call.sp() + 0x540);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        if (sd(r[16].ud[0]) > 0)
        {
            r[3].ud[0] = sx(DC_MEMBER(GetFootPolyFrame, hitPolys[0], call.ram, call.sp() + 0x90));
            r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 4);
            r[5].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[3].ud[0] = 5;
            r[4] = r[21];
            for (;;)
            {
            L14ac94:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x14ac94))
                    return;
            }
            r[4] = r[20];
            r[5].ud[0] = sx(call.sp() + 0x130);
            if (call.callGuest(8, 0x121830, 0x14acc0)) // sceVu0CopyVector
                return;
        }
    L14acc0:
        r[4] = {};
        goto L14ad2c;
        for (;;)
        {
        L14accc:
            r[3].ud[0] = sx(DC_ELEMENT(GetFootPolyFrame, hitPolys, call.ram, ((r[4].uw[0] << 2) + call.sp()) + 0x90));
            r[3].ud[0] = sx((r[19].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 4)) + 0x40);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(GetFootPolyFrame, attrs[0], call.ram, call.sp() + 0x530)));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(CollisionPoly, attr40, call.ram, r[3].uw[0]))));
                DC_MEMBER(GetFootPolyFrame, attrs[0], call.ram, call.sp() + 0x530) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(GetFootPolyFrame, attrs[1], call.ram, r[17].uw[0])));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x2)));
                DC_MEMBER(GetFootPolyFrame, attrs[1], call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(GetFootPolyFrame, attrs[2], call.ram, r[18].uw[0])));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(CollisionPoly, attr44, call.ram, r[3].uw[0] + 0x4))));
                DC_MEMBER(GetFootPolyFrame, attrs[2], call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L14ad2c:
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x14accc))
                return;
        }
        r[2].ud[0] = sx(call.sp() + 0x530);
        f[3] = word(call, r[2].uw[0]);
        f[2] = word(call, r[2].uw[0] + 0x4);
        f[1] = word(call, r[2].uw[0] + 0x8);
        f[0] = word(call, r[2].uw[0] + 0xc);
        DC_FIELD(CollisionPoly, attr40, call.ram, r[21].uw[0]) = f[3];
        DC_FIELD(CollisionPoly, attr44, call.ram, r[21].uw[0]) = f[2];
        DC_FIELD(CollisionPoly, word48, call.ram, r[21].uw[0]) = f[1];
        DC_FIELD(CollisionPoly, word4C, call.ram, r[21].uw[0]) = f[0];
        r[2].ud[0] = sd(r[0].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10);
        call.close(0x550, saves);
    }
    DC_RESUMES(0x14abb0, 0x14ac00, 0x14ac10, 0x14ac48, 0x14ac94, 0x14acc0, 0x14accc);

    // GetEventPoly(float *, float *, CCPoly *, int *, float *, CCPoly *, int, int): it calls sceVu0CopyVector,
    // sceVu0AddVector, CheckHits.
    DC_ROUTINE(0x14ad90, "GetEventPoly__FPfPfP6CCPolyPiPfP6CCPolyii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x14ade8: goto L14ade8;
        case 0x14adfc: goto L14adfc;
        case 0x14ae28: goto L14ae28;
        case 0x14ae6c: goto L14ae6c;
        case 0x14aea0: goto L14aea0;
        case 0x14aeac: goto L14aeac;
        default: break;
        }
        call.open(0x350, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[23] = r[11];
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5] = r[22];
        if (call.callGuest(8, 0x121830, 0x14ade8)) // sceVu0CopyVector
            return;
    L14ade8:
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5] = r[22];
        r[6] = r[21];
        if (call.callGuest(8, 0x1217a0, 0x14adfc)) // sceVu0AddVector
            return;
    L14adfc:
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[23].ud[0];
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = sx(call.sp() + 0x130);
        r[8].ud[0] = 0x20;
        r[9].ud[0] = sx(call.sp() + 0xa0);
        r[10].ud[0] = sx(call.sp() + 0x140);
        r[11].ud[0] = 1;
        if (call.callGuest(8, 0x14a230, 0x14ae28)) // CheckHits
            return;
    L14ae28:
        r[16] = r[2];
        DC_MEMBER(GetEventPolyFrame, attrs[0], call.ram, call.sp() + 0x340) = static_cast<uint16_t>(0);
        r[21].ud[0] = sx(call.sp() + 0x342);
        DC_MEMBER(GetEventPolyFrame, attrs[1], call.ram, r[21].uw[0]) = static_cast<uint16_t>(0);
        r[22].ud[0] = sx(call.sp() + 0x344);
        DC_MEMBER(GetEventPolyFrame, attrs[2], call.ram, r[22].uw[0]) = static_cast<uint16_t>(0);
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[19].uw[0]) = r[2].uw[0];
        if (sd(r[16].ud[0]) > 0)
        {
            r[3].ud[0] = sx(DC_MEMBER(GetEventPolyFrame, hitPolys[0], call.ram, call.sp() + 0xa0));
            r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 4);
            r[5].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[3].ud[0] = 5;
            r[4] = r[20];
            for (;;)
            {
            L14ae6c:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x14ae6c))
                    return;
            }
            r[2].ud[0] = sx(DC_MEMBER(GetEventPolyFrame, hitPolys[0], call.ram, call.sp() + 0xa0));
            word(call, r[19].uw[0]) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x140);
            if (call.callGuest(8, 0x121830, 0x14aea0)) // sceVu0CopyVector
                return;
        }
    L14aea0:
        r[4] = {};
        goto L14af0c;
        for (;;)
        {
        L14aeac:
            r[3].ud[0] = sx(DC_ELEMENT(GetEventPolyFrame, hitPolys, call.ram, ((r[4].uw[0] << 2) + call.sp()) + 0xa0));
            r[3].ud[0] = sx((r[17].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 4)) + 0x40);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(GetEventPolyFrame, attrs[0], call.ram, call.sp() + 0x340)));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(CollisionPoly, attr40, call.ram, r[3].uw[0]))));
                DC_MEMBER(GetEventPolyFrame, attrs[0], call.ram, call.sp() + 0x340) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(GetEventPolyFrame, attrs[1], call.ram, r[21].uw[0])));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x2)));
                DC_MEMBER(GetEventPolyFrame, attrs[1], call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(GetEventPolyFrame, attrs[2], call.ram, r[22].uw[0])));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(CollisionPoly, attr44, call.ram, r[3].uw[0] + 0x4))));
                DC_MEMBER(GetEventPolyFrame, attrs[2], call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L14af0c:
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x14aeac))
                return;
        }
        r[2].ud[0] = sx(call.sp() + 0x340);
        f[3] = word(call, r[2].uw[0]);
        f[2] = word(call, r[2].uw[0] + 0x4);
        f[1] = word(call, r[2].uw[0] + 0x8);
        f[0] = word(call, r[2].uw[0] + 0xc);
        DC_FIELD(CollisionPoly, attr40, call.ram, r[20].uw[0]) = f[3];
        DC_FIELD(CollisionPoly, attr44, call.ram, r[20].uw[0]) = f[2];
        DC_FIELD(CollisionPoly, word48, call.ram, r[20].uw[0]) = f[1];
        DC_FIELD(CollisionPoly, word4C, call.ram, r[20].uw[0]) = f[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(GetEventPolyFrame, attrs[0], call.ram, call.sp() + 0x340)));
        call.close(0x350, saves);
    }
    DC_RESUMES(0x14ad90, 0x14ade8, 0x14adfc, 0x14ae28, 0x14ae6c, 0x14aea0, 0x14aeac);

    // CheckWidth(CCPoly *, int, float *, float, float *, int): it calls sceVu0CopyVector, CheckHit, sceVu0Normalize.
    DC_ROUTINE(0x14af70, "CheckWidth__FP6CCPolyiPffPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x14afd8: goto L14afd8;
        case 0x14afe8: goto L14afe8;
        case 0x14b044: goto L14b044;
        case 0x14b070: goto L14b070;
        case 0x14b100: goto L14b100;
        case 0x14b12c: goto L14b12c;
        case 0x14b20c: goto L14b20c;
        case 0x14b260: goto L14b260;
        case 0x14b28c: goto L14b28c;
        case 0x14b31c: goto L14b31c;
        case 0x14b348: goto L14b348;
        case 0x14b428: goto L14b428;
        case 0x14b478: goto L14b478;
        case 0x14b4a4: goto L14b4a4;
        case 0x14b530: goto L14b530;
        case 0x14b55c: goto L14b55c;
        case 0x14b610: goto L14b610;
        case 0x14b660: goto L14b660;
        case 0x14b68c: goto L14b68c;
        case 0x14b718: goto L14b718;
        case 0x14b744: goto L14b744;
        default: break;
        }
        call.open(0x100, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[21] = r[6];
        f[21] = f[12];
        r[17] = r[7];
        r[16] = r[8];
        r[20] = {};
        f[0] = gpWord(call, -0x7de4);
        f[20] = bozo::fdiv(call.ctx, f[21], f[0]);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[21];
        if (call.callGuest(8, 0x121830, 0x14afd8)) // sceVu0CopyVector
            return;
    L14afd8:
        r[4] = r[17];
        r[5] = r[21];
        if (call.callGuest(8, 0x121830, 0x14afe8)) // sceVu0CopyVector
            return;
    L14afe8:
        r[22] = {};
        r[21] = {};
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[20]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        r[30].ud[0] = sx(call.sp() + 0xe8);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[20]);
        r[23].ud[0] = sx(call.sp() + 0xb8);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xc0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b044)) // CheckHit
            return;
    L14b044:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14b070)) // sceVu0Normalize
                return;
        L14b070:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b0b4;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14b0b4;
            }
            r[21].ud[0] = 1;
            r[20] = r[21];
        }
    L14b0b4:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[20]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[20]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xd0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b100)) // CheckHit
            return;
    L14b100:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14b12c)) // sceVu0Normalize
                return;
        L14b12c:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b170;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14b170;
            }
            r[20].ud[0] = 1;
            r[22] = r[20];
        }
    L14b170:
        if (r[21].ud[0] != 0)
        {
            if (r[22].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f000000;
                f[2] = r[2].uw[0];
                f[0] = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0)));
                DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
                f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
                f[0] = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8)));
                DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
                goto L14b1fc;
            }
        }
        if (r[21].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[20]);
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8), f[20]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
        if (r[22].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0), f[20]);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8), f[20]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
    L14b1fc:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x14b20c)) // sceVu0CopyVector
            return;
    L14b20c:
        r[22] = {};
        r[21] = {};
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[20]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[20]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xc0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b260)) // CheckHit
            return;
    L14b260:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14b28c)) // sceVu0Normalize
                return;
        L14b28c:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b2d0;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14b2d0;
            }
            r[21].ud[0] = 1;
            r[20] = r[21];
        }
    L14b2d0:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[20]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[20]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xd0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b31c)) // CheckHit
            return;
    L14b31c:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14b348)) // sceVu0Normalize
                return;
        L14b348:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b38c;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14b38c;
            }
            r[20].ud[0] = 1;
            r[22] = r[20];
        }
    L14b38c:
        if (r[21].ud[0] != 0)
        {
            if (r[22].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f000000;
                f[2] = r[2].uw[0];
                f[0] = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0)));
                DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
                f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
                f[0] = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8)));
                DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
                goto L14b418;
            }
        }
        if (r[21].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[20]);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8), f[20]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
        if (r[22].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0), f[20]);
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8), f[20]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
    L14b418:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x14b428)) // sceVu0CopyVector
            return;
    L14b428:
        r[22] = {};
        r[21] = {};
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[21]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[30].uw[0]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xc0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b478)) // CheckHit
            return;
    L14b478:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14b4a4)) // sceVu0Normalize
                return;
        L14b4a4:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b4e8;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14b4e8;
            }
            r[21].ud[0] = 1;
            r[20] = r[21];
        }
    L14b4e8:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[21]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[30].uw[0]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xd0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b530)) // CheckHit
            return;
    L14b530:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14b55c)) // sceVu0Normalize
                return;
        L14b55c:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b5a0;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14b5a0;
            }
            r[20].ud[0] = 1;
            r[22] = r[20];
        }
    L14b5a0:
        if (r[21].ud[0] != 0)
        {
            if (r[22].ud[0] != 0)
            {
                f[1] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0));
                r[2].ud[0] = 0x3f000000;
                f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[1]);
                DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
                goto L14b600;
            }
        }
        if (r[21].ud[0] != 0)
        {
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[21]);
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
        }
        if (r[22].ud[0] != 0)
        {
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0), f[21]);
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
        }
    L14b600:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x14b610)) // sceVu0CopyVector
            return;
    L14b610:
        r[22] = {};
        r[21] = {};
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[21]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xc0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b660)) // CheckHit
            return;
    L14b660:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14b68c)) // sceVu0Normalize
                return;
        L14b68c:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b6d0;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14b6d0;
            }
            r[20].ud[0] = 1;
            r[21] = r[20];
        }
    L14b6d0:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[21]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xd0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b718)) // CheckHit
            return;
    L14b718:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14b744)) // sceVu0Normalize
                return;
        L14b744:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b788;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14b788;
            }
            r[20].ud[0] = 1;
            r[22] = r[20];
        }
    L14b788:
        if (r[21].ud[0] != 0)
        {
            if (r[22].ud[0] != 0)
            {
                f[1] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8), DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8));
                r[2].ud[0] = 0x3f000000;
                f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[1]);
                DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
                goto L14b7e8;
            }
        }
        if (r[21].ud[0] != 0)
        {
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8), f[21]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
        if (r[22].ud[0] != 0)
        {
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8), f[21]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
    L14b7e8:
        r[2] = r[20];
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x100, saves);
    }
    DC_RESUMES(0x14af70, 0x14afd8, 0x14afe8, 0x14b044, 0x14b070, 0x14b100, 0x14b12c, 0x14b20c, 0x14b260, 0x14b28c,
               0x14b31c, 0x14b348, 0x14b428, 0x14b478, 0x14b4a4, 0x14b530, 0x14b55c, 0x14b610, 0x14b660, 0x14b68c,
               0x14b718, 0x14b744);

    // CheckCameraWidth(CCPoly *, int, float *, float, float *, int): it calls sceVu0CopyVector, CheckHit,
    // sceVu0Normalize.
    DC_ROUTINE(0x14b830, "CheckCameraWidth__FP6CCPolyiPffPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x14b898: goto L14b898;
        case 0x14b8a8: goto L14b8a8;
        case 0x14b904: goto L14b904;
        case 0x14b930: goto L14b930;
        case 0x14b9e8: goto L14b9e8;
        case 0x14ba14: goto L14ba14;
        case 0x14bb20: goto L14bb20;
        case 0x14bb74: goto L14bb74;
        case 0x14bba0: goto L14bba0;
        case 0x14bc5c: goto L14bc5c;
        case 0x14bc88: goto L14bc88;
        case 0x14bd94: goto L14bd94;
        case 0x14bde4: goto L14bde4;
        case 0x14be10: goto L14be10;
        case 0x14bebc: goto L14bebc;
        case 0x14bee8: goto L14bee8;
        case 0x14bfc0: goto L14bfc0;
        case 0x14c010: goto L14c010;
        case 0x14c03c: goto L14c03c;
        case 0x14c0e8: goto L14c0e8;
        case 0x14c114: goto L14c114;
        default: break;
        }
        call.open(0x100, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[21] = r[6];
        f[21] = f[12];
        r[17] = r[7];
        r[16] = r[8];
        r[20] = {};
        f[0] = gpWord(call, -0x7de4);
        f[20] = bozo::fdiv(call.ctx, f[21], f[0]);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[21];
        if (call.callGuest(8, 0x121830, 0x14b898)) // sceVu0CopyVector
            return;
    L14b898:
        r[4] = r[17];
        r[5] = r[21];
        if (call.callGuest(8, 0x121830, 0x14b8a8)) // sceVu0CopyVector
            return;
    L14b8a8:
        r[22] = {};
        r[21] = {};
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[20]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        r[30].ud[0] = sx(call.sp() + 0xe8);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[20]);
        r[23].ud[0] = sx(call.sp() + 0xb8);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xc0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b904)) // CheckHit
            return;
    L14b904:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14b930)) // sceVu0Normalize
                return;
        L14b930:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b99c;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14b99c;
            }
            f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
            call.ctx->facc = bozo::fmul(call.ctx, f[0], f[20]);
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
            f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[20]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14b99c;
            }
            r[21].ud[0] = 1;
            r[20] = r[21];
        }
    L14b99c:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[20]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[20]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xd0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14b9e8)) // CheckHit
            return;
    L14b9e8:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14ba14)) // sceVu0Normalize
                return;
        L14ba14:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14ba84;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14ba84;
            }
            f[1] = f[20] ^ 0x80000000;
            f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
            call.ctx->facc = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
            f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[1]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14ba84;
            }
            r[20].ud[0] = 1;
            r[22] = r[20];
        }
    L14ba84:
        if (r[21].ud[0] != 0)
        {
            if (r[22].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f000000;
                f[2] = r[2].uw[0];
                f[0] = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0)));
                DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
                f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
                f[0] = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8)));
                DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
                goto L14bb10;
            }
        }
        if (r[21].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[20]);
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8), f[20]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
        if (r[22].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0), f[20]);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8), f[20]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
    L14bb10:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x14bb20)) // sceVu0CopyVector
            return;
    L14bb20:
        r[22] = {};
        r[21] = {};
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[20]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[20]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xc0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14bb74)) // CheckHit
            return;
    L14bb74:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14bba0)) // sceVu0Normalize
                return;
        L14bba0:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14bc10;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14bc10;
            }
            f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
            call.ctx->facc = bozo::fmul(call.ctx, f[0], f[20]);
            f[1] = f[20] ^ 0x80000000;
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
            f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[1]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14bc10;
            }
            r[21].ud[0] = 1;
            r[20] = r[21];
        }
    L14bc10:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[20]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[20]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xd0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14bc5c)) // CheckHit
            return;
    L14bc5c:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14bc88)) // sceVu0Normalize
                return;
        L14bc88:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14bcf8;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14bcf8;
            }
            f[1] = f[20] ^ 0x80000000;
            f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
            call.ctx->facc = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
            f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[20]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14bcf8;
            }
            r[20].ud[0] = 1;
            r[22] = r[20];
        }
    L14bcf8:
        if (r[21].ud[0] != 0)
        {
            if (r[22].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f000000;
                f[2] = r[2].uw[0];
                f[0] = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0)));
                DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
                f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8);
                f[0] = bozo::fmul(call.ctx, f[2], bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8)));
                DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
                goto L14bd84;
            }
        }
        if (r[21].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[20]);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8), f[20]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
        if (r[22].ud[0] != 0)
        {
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0), f[20]);
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8), f[20]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
    L14bd84:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x14bd94)) // sceVu0CopyVector
            return;
    L14bd94:
        r[22] = {};
        r[21] = {};
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[21]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[30].uw[0]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xc0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14bde4)) // CheckHit
            return;
    L14bde4:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14be10)) // sceVu0Normalize
                return;
        L14be10:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14be74;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14be74;
            }
            f[1] = bozo::fmul(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0), f[21]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14be74;
            }
            r[21].ud[0] = 1;
            r[20] = r[21];
        }
    L14be74:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0), f[21]);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[30].uw[0]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xd0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14bebc)) // CheckHit
            return;
    L14bebc:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14bee8)) // sceVu0Normalize
                return;
        L14bee8:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14bf50;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14bf50;
            }
            f[1] = bozo::fmul(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0), f[21] ^ 0x80000000);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14bf50;
            }
            r[20].ud[0] = 1;
            r[22] = r[20];
        }
    L14bf50:
        if (r[21].ud[0] != 0)
        {
            if (r[22].ud[0] != 0)
            {
                f[1] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0));
                r[2].ud[0] = 0x3f000000;
                f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[1]);
                DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
                goto L14bfb0;
            }
        }
        if (r[21].ud[0] != 0)
        {
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0), f[21]);
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
        }
        if (r[22].ud[0] != 0)
        {
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0), f[21]);
            DC_FIELD(FVector, x, call.ram, r[17].uw[0]) = f[0];
        }
    L14bfb0:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x14bfc0)) // sceVu0CopyVector
            return;
    L14bfc0:
        r[22] = {};
        r[21] = {};
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[21]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xc0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14c010)) // CheckHit
            return;
    L14c010:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14c03c)) // sceVu0Normalize
                return;
        L14c03c:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14c0a0;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14c0a0;
            }
            f[1] = bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8), f[21]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14c0a0;
            }
            r[20].ud[0] = 1;
            r[21] = r[20];
        }
    L14c0a0:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0);
        r[2].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4);
        f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, r[30].uw[0]), f[21]);
        DC_MEMBER(FVector, z, call.ram, r[23].uw[0]) = f[0];
        r[4] = r[19];
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        r[8].ud[0] = sx(call.sp() + 0xd0);
        r[9] = {};
        r[10] = r[16];
        if (call.callGuest(8, 0x149d50, 0x14c0e8)) // CheckHit
            return;
    L14c0e8:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x30);
            if (call.callGuest(8, 0x121648, 0x14c114)) // sceVu0Normalize
                return;
        L14c114:
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14c17c;
            }
            r[2].ud[0] = 0xffffffffbf000000ull;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14c17c;
            }
            f[1] = bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8), f[21] ^ 0x80000000);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L14c17c;
            }
            r[20].ud[0] = 1;
            r[22] = r[20];
        }
    L14c17c:
        if (r[21].ud[0] != 0)
        {
            if (r[22].ud[0] != 0)
            {
                f[1] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8), DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8));
                r[2].ud[0] = 0x3f000000;
                f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[1]);
                DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
                goto L14c1dc;
            }
        }
        if (r[21].ud[0] != 0)
        {
            f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8), f[21]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
        if (r[22].ud[0] != 0)
        {
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8), f[21]);
            DC_FIELD(FVector, z, call.ram, r[17].uw[0]) = f[0];
        }
    L14c1dc:
        r[2] = r[20];
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x100, saves);
    }
    DC_RESUMES(0x14b830, 0x14b898, 0x14b8a8, 0x14b904, 0x14b930, 0x14b9e8, 0x14ba14, 0x14bb20, 0x14bb74, 0x14bba0,
               0x14bc5c, 0x14bc88, 0x14bd94, 0x14bde4, 0x14be10, 0x14bebc, 0x14bee8, 0x14bfc0, 0x14c010, 0x14c03c,
               0x14c0e8, 0x14c114);
}
