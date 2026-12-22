// The move check: a move from one point to another against the map's collision polygons (MoveCheck, the player's and
// the characters' in town and in the dungeon; the cheats' no-clip hook wraps it).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x14a680, "MoveCheck__FPfPfPfP13MoveCheckInfoP6CCPolyii", int, MoveCheck, (Pointer<FVector> a0, Pointer<FVector> a1, Pointer<FVector> a2, Pointer<MoveCheckInfo> a3, int a4, int a5, int a6))
    {
        Frame<0x180> frame;
        uint32_t n, n2, n7, n8;
        int n3, n4, n5, n6, hit, n9, i, n10, i2, i3;
        int i4, i5, i6, i7, n11;
        Float y, f;
        Quad quad, quad2;
        n = a5;
        n2 = a6;
        a2->x = a0->x;
        a2->y = a0->y;
        a2->z = a0->z;
        Pointer<FVector>(frame + 0xf0)->x = (asFloat(a0->x) + asFloat(a1->x)).bits;
        n3 = frame + 0xf4;
        Member(FVector, y, uint32_t(n3)) = (17.0f + asFloat(a0->y)).bits;
        n4 = frame + 0xf8;
        Member(FVector, z, uint32_t(n4)) = (asFloat(a0->z) + asFloat(a1->x)).bits;
        Pointer<FVector>(frame + 0x100)->x = Pointer<FVector>(frame + 0xf0)->x;
        n5 = frame + 0x104;
        Member(FVector, y, uint32_t(n5)) = (4.0f + asFloat(a0->y) + asFloat(a1->y)).bits;
        n6 = frame + 0x108;
        Member(FVector, z, uint32_t(n6)) = Member(FVector, z, uint32_t(n4));
        if (CheckHit(a4, n, frame + 0xf0, frame + 0x100, frame + 0xe0, 0, a6) >= 0)
        {
            a1->z = 0;
            a1->x = 0;
        }
        Pointer<FVector>(frame + 0xf0)->x = *Pointer<uint32_t>(a0.address);
        Member(FVector, y, uint32_t(n3)) = (4.0f + asFloat(*Pointer<uint32_t>(a0.address + 4))).bits;
        Member(FVector, z, uint32_t(n4)) = *Pointer<uint32_t>(a0.address + 8);
        Pointer<FVector>(frame + 0x100)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) + asFloat(a1->x)).bits;
        Member(FVector, y, uint32_t(n5)) = (asFloat(Member(FVector, y, uint32_t(n3))) + asFloat(a1->y)).bits;
        Member(FVector, z, uint32_t(n6)) = (asFloat(Member(FVector, z, uint32_t(n4))) + asFloat(a1->z)).bits;
        hit = CheckHit(a4, n, frame + 0xf0, frame + 0x100, frame + 0xe0, 0, n2);
        n7 = hit < 0 ^ 1;
        if (!n7)
        {
            Pointer<FVector>(frame + 0xf0)->x = Pointer<FVector>(frame + 0x100)->x;
            Member(FVector, y, uint32_t(n3)) = Member(FVector, y, uint32_t(n5));
            Member(FVector, z, uint32_t(n4)) = Member(FVector, z, uint32_t(n6));
            Pointer<FVector>(frame + 0x100)->x = Pointer<FVector>(frame + 0xf0)->x;
            Member(FVector, y, uint32_t(n5)) = (asFloat(Member(FVector, y, uint32_t(n3))) - 4.0f).bits;
            Member(FVector, z, uint32_t(n6)) = Member(FVector, z, uint32_t(n4));
        }
        else
        {
            n8 = a4 + (((hit << 2) + hit) << 4);
            n9 = n8 + 48;
            sceVu0Normalize(n9, n9);
            y = asFloat(Pointer<CollisionPoly>(n8)->normal.y);
            if (y < 0.5f && y > -0.5f)
            {
                Pointer<FVector>(frame + 0x100)->x = *Pointer<uint32_t>(a0.address);
                Member(FVector, y, uint32_t(n5)) = *Pointer<uint32_t>(a0.address + 4);
                Member(FVector, z, uint32_t(n6)) = *Pointer<uint32_t>(a0.address + 8);
            }
            else
            {
                Pointer<FVector>(frame + 0xf0)->x = Pointer<FVector>(frame + 0xe0)->x;
                Member(FVector, y, uint32_t(n3)) = (4.0f + asFloat(Member(FVector, y, frame + 0xe4))).bits;
                Member(FVector, z, uint32_t(n4)) = Member(FVector, z, frame + 0xe8);
                Pointer<FVector>(frame + 0x100)->x = Pointer<FVector>(frame + 0xf0)->x;
                Member(FVector, y, uint32_t(n5)) = (asFloat(Member(FVector, y, uint32_t(n3))) - 4.0f).bits;
                Member(FVector, z, uint32_t(n6)) = Member(FVector, z, uint32_t(n4));
            }
        }
        a3->polyFound = 0;
        a3->onFloor = 0;
        f = 2.0f;
        if (asFloat(a1->y) > asFloat(*Pointer<uint32_t>(0x2a1870)))
            f = 0.0f;
        sceVu0CopyVector(frame + 0x160, frame + 0xf0);
        i = 0;
        for (;;)
        {
            if (i >= 2)
                goto L1;
            loopTurned();
            if (GetFootPoly(frame + 0x160, 15.0f, frame + 0x110, frame + 0xe0, a4, n, n2))
                break;
            Pointer<FVector>(frame + 0x160)->x = (asFloat(Pointer<FVector>(frame + 0x160)->x) + asFloat(*Pointer<uint32_t>(0x2a1a08))).bits;
            Member(FVector, z, frame + 0x168) = (asFloat(Member(FVector, z, frame + 0x168)) + asFloat(*Pointer<uint32_t>(0x2a1894))).bits;
            i++;
        }
        n10 = frame + 0x140;
        sceVu0Normalize(n10, n10);
        i2 = frame + 0x110;
        i3 = a3.address + 16;
        i4 = 5;
        do
        {
            quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        i5 = frame + 0x110;
        i6 = a3.address + 112;
        i7 = 5;
        do
        {
            quad2 = *Pointer<Quad>(i5);
            i5 += 16;
            i7--;
            *Pointer<Quad>(i6) = quad2;
            i6 += 16;
        } while (turn(i7 > 0));
        a3->polyFound = 1;
        *Pointer<Quad>(a3.address + 192) = *Pointer<Quad>(frame + 0xe0);
        if (asFloat(Member(FVector, y, frame + 0xe4)) <= asFloat(Member(FVector, y, uint32_t(n3))) + asFloat(a1->y) - 4.0f - f)
            a3->onFloor = 0;
        else
            a3->onFloor = 1;
    L1:
        if (a3->onFloor)
        {
            a2->x = Pointer<FVector>(frame + 0xe0)->x;
            a2->y = Member(FVector, y, frame + 0xe4);
            a2->z = Member(FVector, z, frame + 0xe8);
        }
        else
        {
            a2->x = Pointer<FVector>(frame + 0x100)->x;
            a2->y = Member(FVector, y, uint32_t(n5));
            a2->z = Member(FVector, z, uint32_t(n6));
        }
        n11 = frame + 0x170;
        *Pointer<Quad>(n11) = *Pointer<Quad>(a2.address);
        Member(MoveCheckFrame, widthPos.y, frame + 0x174) = (asFloat(Member(MoveCheckFrame, widthPos.y, frame + 0x174)) + 4.0f).bits;
        if (!CheckWidth(a4, n, n11, 5.0f, frame + 0x100, n2))
            return n7;
        a2->x = Pointer<FVector>(frame + 0x100)->x;
        a2->z = Member(FVector, z, uint32_t(n6));
        return n7;
    }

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
    DC_FUNCTION(0x14a080, "CheckHitVertical__FP6CCPolyiPffPfi", int, CheckHitVertical, (int a0, int a1, Pointer<FVector> a2, Float a3, int a4, int a5))
    {
        Frame<0xa0> frame;
        int i = a0;
        int n = -1;
        Pointer<FVector>(frame + 0x90)->x = a2->x;
        Member(FVector, y, frame + 0x94) = (asFloat(a2->y) + a3).bits;
        Member(FVector, z, frame + 0x98) = a2->z;
        int i2 = 0;
        Float f2 = 0;
        while (turn(i2 < a1))
        {
            if (!(int16_t(*Pointer<uint16_t>(i + 70)) & a5) && IntersectionPoint_line_poly3(a2, frame + 0x90, i, i + 16, i + 32, i + 48, a4))
            {
                if (a3 <= 0.0f)
                {
                    Float f = asFloat(*Pointer<uint32_t>(a4 + 4));
                    if (asFloat(a2->y) > f && (n < 0 || (n >= 0 && f2 <= f)))
                    {
                        f2 = f;
                        n = i2;
                    }
                }
                else
                {
                    Float f3 = asFloat(*Pointer<uint32_t>(a4 + 4));
                    if (asFloat(a2->y) < f3 && (n < 0 || (n >= 0 && f2 >= f3)))
                    {
                        f2 = f3;
                        n = i2;
                    }
                }
            }
            i2++;
            i += 80;
        }
        if (n >= 0)
            *Pointer<uint32_t>(a4 + 4) = f2.bits;
        return n;
    }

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
    DC_FUNCTION(0x14af70, "CheckWidth__FP6CCPolyiPffPfi", int, CheckWidth, (int a0, int a1, int a2, Float a3, Pointer<FVector> a4, int a5))
    {
        Frame<0x100> frame;
        int n = 0;
        Float f = a3 / asFloat(*Pointer<uint32_t>(0x2a1a0c));
        sceVu0CopyVector(frame + 0xe0, a2);
        sceVu0CopyVector(a4.address, a2);
        int n2 = 0;
        int n3 = 0;
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) + f).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        int n4 = frame + 0xe8;
        int n5 = frame + 0xb8;
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) + f).bits;
        int hit = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xc0, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit << 2) + hit) << 4) + 48);
            Float y = asFloat(Member(FVector, y, frame + 0xf4));
            if (y < 0.5f && y > -0.5f)
            {
                n3 = 1;
                n = 1;
            }
        }
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) - f).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) - f).bits;
        int hit2 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xd0, 0, a5);
        if (hit2 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit2 << 2) + hit2) << 4) + 48);
            Float y2 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y2 < 0.5f && y2 > -0.5f)
            {
                n = 1;
                n2 = 1;
            }
        }
        if (n3 && n2)
        {
            a4->x = (0.5f * (asFloat(Pointer<FVector>(frame + 0xc0)->x) + asFloat(Pointer<FVector>(frame + 0xd0)->x))).bits;
            a4->z = (0.5f * (asFloat(Member(FVector, z, frame + 0xc8)) + asFloat(Member(FVector, z, frame + 0xd8)))).bits;
        }
        else
        {
            if (n3)
            {
                a4->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - f).bits;
                a4->z = (asFloat(Member(FVector, z, frame + 0xc8)) - f).bits;
            }
            if (n2)
            {
                a4->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + f).bits;
                a4->z = (asFloat(Member(FVector, z, frame + 0xd8)) + f).bits;
            }
        }
        sceVu0CopyVector(frame + 0xe0, a4.address);
        int n6 = 0;
        int n7 = 0;
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) + f).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) - f).bits;
        int hit3 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xc0, 0, a5);
        if (hit3 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit3 << 2) + hit3) << 4) + 48);
            Float y3 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y3 < 0.5f && y3 > -0.5f)
            {
                n7 = 1;
                n = 1;
            }
        }
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) - f).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) + f).bits;
        int hit4 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xd0, 0, a5);
        if (hit4 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit4 << 2) + hit4) << 4) + 48);
            Float y4 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y4 < 0.5f && y4 > -0.5f)
            {
                n = 1;
                n6 = 1;
            }
        }
        if (n7 && n6)
        {
            a4->x = (0.5f * (asFloat(Pointer<FVector>(frame + 0xc0)->x) + asFloat(Pointer<FVector>(frame + 0xd0)->x))).bits;
            a4->z = (0.5f * (asFloat(Member(FVector, z, frame + 0xc8)) + asFloat(Member(FVector, z, frame + 0xd8)))).bits;
        }
        else
        {
            if (n7)
            {
                a4->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - f).bits;
                a4->z = (asFloat(Member(FVector, z, frame + 0xc8)) + f).bits;
            }
            if (n6)
            {
                a4->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + f).bits;
                a4->z = (asFloat(Member(FVector, z, frame + 0xd8)) - f).bits;
            }
        }
        sceVu0CopyVector(frame + 0xe0, a4.address);
        int n8 = 0;
        int n9 = 0;
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) + a3).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = Member(FVector, z, uint32_t(n4));
        int hit5 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xc0, 0, a5);
        if (hit5 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit5 << 2) + hit5) << 4) + 48);
            Float y5 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y5 < 0.5f && y5 > -0.5f)
            {
                n9 = 1;
                n = 1;
            }
        }
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) - a3).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = Member(FVector, z, uint32_t(n4));
        int hit6 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xd0, 0, a5);
        if (hit6 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit6 << 2) + hit6) << 4) + 48);
            Float y6 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y6 < 0.5f && y6 > -0.5f)
            {
                n = 1;
                n8 = 1;
            }
        }
        if (n9 && n8)
            a4->x = (0.5f * (asFloat(Pointer<FVector>(frame + 0xc0)->x) + asFloat(Pointer<FVector>(frame + 0xd0)->x))).bits;
        else
        {
            if (n9)
                a4->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - a3).bits;
            if (n8)
                a4->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + a3).bits;
        }
        sceVu0CopyVector(frame + 0xe0, a4.address);
        int n10 = 0;
        int n11 = 0;
        Pointer<FVector>(frame + 0xb0)->x = Pointer<FVector>(frame + 0xe0)->x;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) + a3).bits;
        int hit7 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xc0, 0, a5);
        if (hit7 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit7 << 2) + hit7) << 4) + 48);
            Float y7 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y7 < 0.5f && y7 > -0.5f)
            {
                n = 1;
                n11 = 1;
            }
        }
        Pointer<FVector>(frame + 0xb0)->x = Pointer<FVector>(frame + 0xe0)->x;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) - a3).bits;
        int hit8 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xd0, 0, a5);
        if (hit8 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit8 << 2) + hit8) << 4) + 48);
            Float y8 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y8 < 0.5f && y8 > -0.5f)
            {
                n = 1;
                n10 = 1;
            }
        }
        if (n11 && n10)
            a4->z = (0.5f * (asFloat(Member(FVector, z, frame + 0xc8)) + asFloat(Member(FVector, z, frame + 0xd8)))).bits;
        else
        {
            if (n11)
                a4->z = (asFloat(Member(FVector, z, frame + 0xc8)) - a3).bits;
            if (n10)
                a4->z = (asFloat(Member(FVector, z, frame + 0xd8)) + a3).bits;
        }
        return n;
    }

    // CheckCameraWidth(CCPoly *, int, float *, float, float *, int): it calls sceVu0CopyVector, CheckHit,
    // sceVu0Normalize.
    DC_FUNCTION(0x14b830, "CheckCameraWidth__FP6CCPolyiPffPfi", int, CheckCameraWidth, (int a0, int a1, int a2, Float a3, Pointer<FVector> a4, int a5))
    {
        Frame<0x100> frame;
        int n = 0;
        Float f = a3 / asFloat(*Pointer<uint32_t>(0x2a1a0c));
        sceVu0CopyVector(frame + 0xe0, a2);
        sceVu0CopyVector(a4.address, a2);
        int n2 = 0;
        int n3 = 0;
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) + f).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        int n4 = frame + 0xe8;
        int n5 = frame + 0xb8;
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) + f).bits;
        int hit = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xc0, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit << 2) + hit) << 4) + 48);
            Float y = asFloat(Member(FVector, y, frame + 0xf4));
            if (y < 0.5f && y > -0.5f && asFloat(Pointer<FVector>(frame + 0xf0)->x) * f + asFloat(Member(FVector, z, frame + 0xf8)) * f < 0.0f)
            {
                n3 = 1;
                n = 1;
            }
        }
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) - f).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) - f).bits;
        int hit2 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xd0, 0, a5);
        if (hit2 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit2 << 2) + hit2) << 4) + 48);
            Float y2 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y2 < 0.5f && y2 > -0.5f)
            {
                Float f2 = -f;
                if (asFloat(Pointer<FVector>(frame + 0xf0)->x) * f2 + asFloat(Member(FVector, z, frame + 0xf8)) * f2 < 0.0f)
                {
                    n = 1;
                    n2 = 1;
                }
            }
        }
        if (n3 && n2)
        {
            a4->x = (0.5f * (asFloat(Pointer<FVector>(frame + 0xc0)->x) + asFloat(Pointer<FVector>(frame + 0xd0)->x))).bits;
            a4->z = (0.5f * (asFloat(Member(FVector, z, frame + 0xc8)) + asFloat(Member(FVector, z, frame + 0xd8)))).bits;
        }
        else
        {
            if (n3)
            {
                a4->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - f).bits;
                a4->z = (asFloat(Member(FVector, z, frame + 0xc8)) - f).bits;
            }
            if (n2)
            {
                a4->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + f).bits;
                a4->z = (asFloat(Member(FVector, z, frame + 0xd8)) + f).bits;
            }
        }
        sceVu0CopyVector(frame + 0xe0, a4.address);
        int n6 = 0;
        int n7 = 0;
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) + f).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) - f).bits;
        int hit3 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xc0, 0, a5);
        if (hit3 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit3 << 2) + hit3) << 4) + 48);
            Float y3 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y3 < 0.5f && y3 > -0.5f && asFloat(Pointer<FVector>(frame + 0xf0)->x) * f + asFloat(Member(FVector, z, frame + 0xf8)) * -f < 0.0f)
            {
                n7 = 1;
                n = 1;
            }
        }
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) - f).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) + f).bits;
        int hit4 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xd0, 0, a5);
        if (hit4 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit4 << 2) + hit4) << 4) + 48);
            Float y4 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y4 < 0.5f && y4 > -0.5f && asFloat(Pointer<FVector>(frame + 0xf0)->x) * -f + asFloat(Member(FVector, z, frame + 0xf8)) * f < 0.0f)
            {
                n = 1;
                n6 = 1;
            }
        }
        if (n7 && n6)
        {
            a4->x = (0.5f * (asFloat(Pointer<FVector>(frame + 0xc0)->x) + asFloat(Pointer<FVector>(frame + 0xd0)->x))).bits;
            a4->z = (0.5f * (asFloat(Member(FVector, z, frame + 0xc8)) + asFloat(Member(FVector, z, frame + 0xd8)))).bits;
        }
        else
        {
            if (n7)
            {
                a4->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - f).bits;
                a4->z = (asFloat(Member(FVector, z, frame + 0xc8)) + f).bits;
            }
            if (n6)
            {
                a4->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + f).bits;
                a4->z = (asFloat(Member(FVector, z, frame + 0xd8)) - f).bits;
            }
        }
        sceVu0CopyVector(frame + 0xe0, a4.address);
        int n8 = 0;
        int n9 = 0;
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) + a3).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = Member(FVector, z, uint32_t(n4));
        int hit5 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xc0, 0, a5);
        if (hit5 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit5 << 2) + hit5) << 4) + 48);
            Float y5 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y5 < 0.5f && y5 > -0.5f && asFloat(Pointer<FVector>(frame + 0xf0)->x) * a3 < 0.0f)
            {
                n9 = 1;
                n = 1;
            }
        }
        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xe0)->x) - a3).bits;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = Member(FVector, z, uint32_t(n4));
        int hit6 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xd0, 0, a5);
        if (hit6 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit6 << 2) + hit6) << 4) + 48);
            Float y6 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y6 < 0.5f && y6 > -0.5f && asFloat(Pointer<FVector>(frame + 0xf0)->x) * -a3 < 0.0f)
            {
                n = 1;
                n8 = 1;
            }
        }
        if (n9 && n8)
            a4->x = (0.5f * (asFloat(Pointer<FVector>(frame + 0xc0)->x) + asFloat(Pointer<FVector>(frame + 0xd0)->x))).bits;
        else
        {
            if (n9)
                a4->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - a3).bits;
            if (n8)
                a4->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + a3).bits;
        }
        sceVu0CopyVector(frame + 0xe0, a4.address);
        int n10 = 0;
        int n11 = 0;
        Pointer<FVector>(frame + 0xb0)->x = Pointer<FVector>(frame + 0xe0)->x;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) + a3).bits;
        int hit7 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xc0, 0, a5);
        if (hit7 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit7 << 2) + hit7) << 4) + 48);
            Float y7 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y7 < 0.5f && y7 > -0.5f && asFloat(Member(FVector, z, frame + 0xf8)) * a3 < 0.0f)
            {
                n = 1;
                n11 = 1;
            }
        }
        Pointer<FVector>(frame + 0xb0)->x = Pointer<FVector>(frame + 0xe0)->x;
        Member(FVector, y, frame + 0xb4) = Member(FVector, y, frame + 0xe4);
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n4))) - a3).bits;
        int hit8 = CheckHit(a0, a1, frame + 0xe0, frame + 0xb0, frame + 0xd0, 0, a5);
        if (hit8 != -1)
        {
            sceVu0Normalize(frame + 0xf0, a0 + (((hit8 << 2) + hit8) << 4) + 48);
            Float y8 = asFloat(Member(FVector, y, frame + 0xf4));
            if (y8 < 0.5f && y8 > -0.5f && asFloat(Member(FVector, z, frame + 0xf8)) * -a3 < 0.0f)
            {
                n = 1;
                n10 = 1;
            }
        }
        if (n11 && n10)
            a4->z = (0.5f * (asFloat(Member(FVector, z, frame + 0xc8)) + asFloat(Member(FVector, z, frame + 0xd8)))).bits;
        else
        {
            if (n11)
                a4->z = (asFloat(Member(FVector, z, frame + 0xc8)) - a3).bits;
            if (n10)
                a4->z = (asFloat(Member(FVector, z, frame + 0xd8)) + a3).bits;
        }
        return n;
    }
}
