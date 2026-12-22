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
    DC_FUNCTION(0x14a680, "MoveCheck__FPfPfPfP13MoveCheckInfoP6CCPolyii", void, MoveCheck, (Pointer<FVector> a0, Pointer<FVector> a1, Pointer<FVector> a2, Pointer<MoveCheckInfo> a3, int a4, int a5, int a6))
    {
        Frame<0x180> frame;
        uint32_t n, n2, n7;
        int n3, n4, n5, n6, hit, n8, i, n9, i2, i3;
        int i4, i5, i6, i7, n10;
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
        if (!(hit < 0 ^ 1))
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
            n7 = a4 + hit * 80;
            n8 = n7 + 48;
            sceVu0Normalize(n8, n8);
            y = asFloat(Pointer<CollisionPoly>(n7)->normal.y);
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
        n9 = frame + 0x140;
        sceVu0Normalize(n9, n9);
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
        n10 = frame + 0x170;
        *Pointer<Quad>(n10) = *Pointer<Quad>(a2.address);
        Member(MoveCheckFrame, widthPos.y, frame + 0x174) = (asFloat(Member(MoveCheckFrame, widthPos.y, frame + 0x174)) + 4.0f).bits;
        if (!CheckWidth(a4, n, n10, 5.0f, frame + 0x100, n2))
            return;
        a2->x = Pointer<FVector>(frame + 0x100)->x;
        a2->z = Member(FVector, z, uint32_t(n6));
    }

    // CheckHit(CCPoly *, int, float *, float *, float *, int, int): it calls VectorMaxMin, sceVu0SubVector,
    // sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector.
    DC_FUNCTION(0x149d50, "CheckHit__FP6CCPolyiPfPfPfii", int, CheckHit, (int a0, int a1, Pointer<FVector> a2, int a3, int a4, int a5, int a6))
    {
        Frame<0x130> frame;
        R5900Context *ctx = g_machine.ctx;
        int i, n2, n3, i2;
        uint32_t n;
        Float sceVu0InnerProduct2, sceVu0InnerProduct3, x, y, z, f, f2 = 0;
        i = a0;
        n = a6;
        n2 = -1;
        n3 = 0;
        VectorMaxMin(frame + 0x100, frame + 0x110, a2, a3);
        loadVector(ctx->vu0_vf[10], frame + 0x100);
        loadVector(ctx->vu0_vf[11], frame + 0x110);
        i2 = 0;
        for (;;)
        {
            if (i2 >= a1)
                goto L1;
            loopTurned();
            if (!(int16_t(*Pointer<uint16_t>(i + 70)) & n))
            {
                VectorMaxMin2(frame + 0xf0, frame + 0xe0, i, i + 16, i + 32);
                if (asFloat(Member(CheckHitFrame, segmentMax.x, frame + 0x100)) >= asFloat(Member(CheckHitFrame, polyMin.x, frame + 0xe0)) && asFloat(Member(CheckHitFrame, segmentMax.y, frame + 0x104)) >= asFloat(Member(CheckHitFrame, polyMin.y, frame + 0xe4)) && asFloat(Member(CheckHitFrame, segmentMax.z, frame + 0x108)) >= asFloat(Member(CheckHitFrame, polyMin.z, frame + 0xe8)) && asFloat(Member(CheckHitFrame, segmentMin.x, frame + 0x110)) <= asFloat(Member(CheckHitFrame, polyMax.x, frame + 0xf0)) && asFloat(Member(CheckHitFrame, segmentMin.y, frame + 0x114)) <= asFloat(Member(CheckHitFrame, polyMax.y, frame + 0xf4)) && asFloat(Member(CheckHitFrame, segmentMin.z, frame + 0x118)) <= asFloat(Member(CheckHitFrame, polyMax.z, frame + 0xf8)))
                {
                    sceVu0SubVector(frame + 0x120, a2.address, i);
                    sceVu0InnerProduct2 = sceVu0InnerProduct(i + 48, frame + 0x120);
                    sceVu0SubVector(frame + 0x120, a3, i);
                    sceVu0InnerProduct3 = sceVu0InnerProduct(i + 48, frame + 0x120);
                    if ((sceVu0InnerProduct2 <= 0.0f || sceVu0InnerProduct3 <= 0.0f) && (sceVu0InnerProduct2 >= 0.0f || sceVu0InnerProduct3 >= 0.0f) && IntersectionPoint_line_poly3(a2, a3, i, i + 16, i + 32, i + 48, frame + 0xc0))
                    {
                        if (!a5)
                            break;
                        Member(CheckHitFrame, toHit.x, frame + 0xd0) = (asFloat(a2->x) - asFloat(Pointer<FVector>(frame + 0xc0)->x)).bits;
                        Member(CheckHitFrame, toHit.y, frame + 0xd4) = (asFloat(a2->y) - asFloat(Member(FVector, y, frame + 0xc4))).bits;
                        Member(CheckHitFrame, toHit.z, frame + 0xd8) = (asFloat(a2->z) - asFloat(Member(FVector, z, frame + 0xc8))).bits;
                        x = asFloat(Member(CheckHitFrame, toHit.x, frame + 0xd0));
                        y = asFloat(Member(CheckHitFrame, toHit.y, frame + 0xd4));
                        z = asFloat(Member(CheckHitFrame, toHit.z, frame + 0xd8));
                        f = x * x + y * y + z * z;
                        if (!n3)
                        {
                            n2 = i2;
                            f2 = f;
                            sceVu0CopyVector(a4, frame + 0xc0);
                        }
                        else if (f2 > f)
                        {
                            n2 = i2;
                            f2 = f;
                            sceVu0CopyVector(a4, frame + 0xc0);
                        }
                        n3 = 1;
                    }
                }
            }
            i2++;
            i += 80;
        }
        n2 = i2;
        sceVu0CopyVector(a4, frame + 0xc0);
    L1:
        return n2;
    }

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
    DC_FUNCTION(0x14a230, "CheckHits__FP6CCPolyiPfPfiPiPA4_fii", int, CheckHits, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8))
    {
        Frame<0x130> frame;
        R5900Context *ctx = g_machine.ctx;
        int i = a0;
        uint32_t n = a4;
        int i2 = 0;
        VectorMaxMin(frame + 0xf0, frame + 0x100, a2, a3);
        loadVector(ctx->vu0_vf[10], frame + 0xf0);
        loadVector(ctx->vu0_vf[11], frame + 0x100);
        int i3 = 0;
        while (turn(i3 < a1))
        {
            if (!(int16_t(*Pointer<uint16_t>(i + 70)) & a8))
            {
                VectorMaxMin2(frame + 0xe0, frame + 0xd0, i, i + 16, i + 32);
                if (asFloat(Member(CheckHitsFrame, lineMax.x, frame + 0xf0)) >= asFloat(Member(CheckHitsFrame, polyMin.x, frame + 0xd0)) && asFloat(Member(CheckHitsFrame, lineMax.y, frame + 0xf4)) >= asFloat(Member(CheckHitsFrame, polyMin.y, frame + 0xd4)) && asFloat(Member(CheckHitsFrame, lineMax.z, frame + 0xf8)) >= asFloat(Member(CheckHitsFrame, polyMin.z, frame + 0xd8)) && asFloat(Member(CheckHitsFrame, lineMin.x, frame + 0x100)) <= asFloat(Member(CheckHitsFrame, polyMax.x, frame + 0xe0)) && asFloat(Member(CheckHitsFrame, lineMin.y, frame + 0x104)) <= asFloat(Member(CheckHitsFrame, polyMax.y, frame + 0xe4)) && asFloat(Member(CheckHitsFrame, lineMin.z, frame + 0x108)) <= asFloat(Member(CheckHitsFrame, polyMax.z, frame + 0xe8)))
                {
                    sceVu0SubVector(frame + 0x110, a2, i);
                    Float sceVu0InnerProduct2 = sceVu0InnerProduct(i + 48, frame + 0x110);
                    sceVu0SubVector(frame + 0x110, a3, i);
                    Float sceVu0InnerProduct3 = sceVu0InnerProduct(i + 48, frame + 0x110);
                    if ((sceVu0InnerProduct2 <= 0.0f || sceVu0InnerProduct3 <= 0.0f) && (sceVu0InnerProduct2 >= 0.0f || sceVu0InnerProduct3 >= 0.0f) && IntersectionPoint_line_poly3(a2, a3, i, i + 16, i + 32, i + 48, frame + 0xc0))
                    {
                        if (i2 >= int(n))
                            break;
                        *Pointer<uint32_t>(a5 + (i2 << 2)) = i3;
                        sceVu0CopyVector(a6 + (i2 << 4), frame + 0xc0);
                        *Pointer<uint32_t>((i2 << 4) + a6 + 12) = DistVector2(a2, frame + 0xc0).bits;
                        i2++;
                    }
                }
            }
            i3++;
            i += 80;
        }
        if (!a7)
            return i2;
        if (a7 > 0)
        {
            int n2;
            int n3;
            int n4;
            int n5;
            for (int i4 = 0; turn(i4 < i2 - 1); i4++)
            {
                for (int i5 = i4 + 1; turn(i5 < i2); i5++)
                {
                    n2 = (i4 << 4) + a6;
                    if (asFloat(*Pointer<uint32_t>(n2 + 12)) > asFloat(*Pointer<uint32_t>((i5 << 4) + a6 + 12)))
                    {
                        n3 = a5 + (i4 << 2);
                        n4 = *Pointer<uint32_t>(n3);
                        n5 = a5 + (i5 << 2);
                        *Pointer<uint32_t>(n3) = *Pointer<uint32_t>(n5);
                        *Pointer<uint32_t>(n5) = n4;
                        sceVu0CopyVector(frame + 0x120, n2);
                        sceVu0CopyVector(a6 + (i4 << 4), a6 + (i5 << 4));
                        sceVu0CopyVector(a6 + (i5 << 4), frame + 0x120);
                    }
                }
            }
        }
        if (a7 < 0)
        {
            int n6;
            int n7;
            int n8;
            int n9;
            for (int i6 = 0; turn(i6 < i2 - 1); i6++)
            {
                for (int i7 = i6 + 1; turn(i7 < i2); i7++)
                {
                    n6 = (i6 << 4) + a6;
                    if (asFloat(*Pointer<uint32_t>(n6 + 12)) > asFloat(*Pointer<uint32_t>((i7 << 4) + a6 + 12)))
                    {
                        n7 = a5 + (i6 << 2);
                        n8 = *Pointer<uint32_t>(n7);
                        n9 = a5 + (i7 << 2);
                        *Pointer<uint32_t>(n7) = *Pointer<uint32_t>(n9);
                        *Pointer<uint32_t>(n9) = n8;
                        sceVu0CopyVector(frame + 0x120, n6);
                        sceVu0CopyVector(a6 + (i6 << 4), a6 + (i7 << 4));
                        sceVu0CopyVector(a6 + (i7 << 4), frame + 0x120);
                    }
                }
            }
        }
        return i2;
    }

    // GetFootPoly(float *, float, CCPoly *, float *, CCPoly *, int, int): it calls sceVu0CopyVector, CheckHits.
    DC_FUNCTION(0x14abb0, "GetFootPoly__FPffP6CCPolyPfP6CCPolyii", int, GetFootPoly, (int a0, Float a1, Pointer<CollisionPoly> a2, int a3, int a4, int a5, int a6))
    {
        Frame<0x550> frame;
        sceVu0CopyVector(frame + 0x110, a0);
        sceVu0CopyVector(frame + 0x120, a0);
        Member(FVector, y, frame + 0x124) = (asFloat(Member(FVector, y, frame + 0x124)) - a1).bits;
        Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(a6);
        int hits = CheckHits(a4, a5, frame + 0x110, frame + 0x120, 32, frame + 0x90, frame + 0x130, 1, *Pointer<uint64_t>(frame + 0));
        Member(GetFootPolyFrame, attrs[0], frame + 0x530) = 0;
        int n = frame + 0x532;
        Member(GetFootPolyFrame, attrs[1], uint32_t(n)) = 0;
        int n2 = frame + 0x534;
        Member(GetFootPolyFrame, attrs[2], uint32_t(n2)) = 0;
        *Pointer<Quad>(frame + 0x540) = *Pointer<Quad>(frame + 0x530);
        if (hits > 0)
        {
            int hitPolys = Member(GetFootPolyFrame, hitPolys[0], frame + 0x90);
            int i = a4 + hitPolys * 80;
            int i2 = 5;
            int i3 = a2.address;
            do
            {
                Quad quad = *Pointer<Quad>(i);
                i += 16;
                i2--;
                *Pointer<Quad>(i3) = quad;
                i3 += 16;
            } while (turn(i2 > 0));
            sceVu0CopyVector(a3, frame + 0x130);
        }
        for (int i4 = 0; turn(i4 < hits); i4++)
        {
            int hitPolys2 = Pointer<GetFootPolyFrame>(frame + 0)->hitPolys[i4];
            int n3 = a4 + hitPolys2 * 80 + 64;
            if (!Member(GetFootPolyFrame, attrs[0], frame + 0x530))
                Member(GetFootPolyFrame, attrs[0], frame + 0x530) = Member(CollisionPoly, attr40, uint32_t(n3));
            if (!Member(GetFootPolyFrame, attrs[1], uint32_t(n)))
                Member(GetFootPolyFrame, attrs[1], uint32_t(n)) = *Pointer<uint16_t>(n3 + 2);
            if (!Member(GetFootPolyFrame, attrs[2], uint32_t(n2)))
                Member(GetFootPolyFrame, attrs[2], uint32_t(n2)) = Member(CollisionPoly, attr44, uint32_t(n3 + 4));
        }
        int n4 = frame + 0x530;
        Float f = asFloat(*Pointer<uint32_t>(n4 + 4));
        Float f2 = asFloat(*Pointer<uint32_t>(n4 + 8));
        Float f3 = asFloat(*Pointer<uint32_t>(n4 + 12));
        a2->attr40 = *Pointer<uint32_t>(n4);
        a2->attr44 = f.bits;
        a2->word48 = f2.bits;
        a2->word4C = f3.bits;
        return hits > 0;
    }

    // GetEventPoly(float *, float *, CCPoly *, int *, float *, CCPoly *, int, int): it calls sceVu0CopyVector,
    // sceVu0AddVector, CheckHits.
    DC_FUNCTION(0x14ad90, "GetEventPoly__FPfPfP6CCPolyPiPfP6CCPolyii", int, GetEventPoly, (int a0, int a1, Pointer<CollisionPoly> a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x350> frame;
        sceVu0CopyVector(frame + 0x120, a0);
        sceVu0AddVector(frame + 0x130, a0, a1);
        Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(a7);
        int hits = CheckHits(a5, a6, frame + 0x120, frame + 0x130, 32, frame + 0xa0, frame + 0x140, 1, *Pointer<uint64_t>(frame + 0));
        Member(GetEventPolyFrame, attrs[0], frame + 0x340) = 0;
        int n = frame + 0x342;
        Member(GetEventPolyFrame, attrs[1], uint32_t(n)) = 0;
        int n2 = frame + 0x344;
        Member(GetEventPolyFrame, attrs[2], uint32_t(n2)) = 0;
        *Pointer<uint32_t>(a3) = -1;
        if (hits > 0)
        {
            int hitPolys = Member(GetEventPolyFrame, hitPolys[0], frame + 0xa0);
            int i = a5 + hitPolys * 80;
            int i2 = 5;
            int i3 = a2.address;
            do
            {
                Quad quad = *Pointer<Quad>(i);
                i += 16;
                i2--;
                *Pointer<Quad>(i3) = quad;
                i3 += 16;
            } while (turn(i2 > 0));
            *Pointer<uint32_t>(a3) = Member(GetEventPolyFrame, hitPolys[0], frame + 0xa0);
            sceVu0CopyVector(a4, frame + 0x140);
        }
        for (int i4 = 0; turn(i4 < hits); i4++)
        {
            int hitPolys2 = Pointer<GetEventPolyFrame>(frame + 0)->hitPolys[i4];
            int n3 = a5 + hitPolys2 * 80 + 64;
            if (!Member(GetEventPolyFrame, attrs[0], frame + 0x340))
                Member(GetEventPolyFrame, attrs[0], frame + 0x340) = Member(CollisionPoly, attr40, uint32_t(n3));
            if (!Member(GetEventPolyFrame, attrs[1], uint32_t(n)))
                Member(GetEventPolyFrame, attrs[1], uint32_t(n)) = *Pointer<uint16_t>(n3 + 2);
            if (!Member(GetEventPolyFrame, attrs[2], uint32_t(n2)))
                Member(GetEventPolyFrame, attrs[2], uint32_t(n2)) = Member(CollisionPoly, attr44, uint32_t(n3 + 4));
        }
        int n4 = frame + 0x340;
        Float f = asFloat(*Pointer<uint32_t>(n4 + 4));
        Float f2 = asFloat(*Pointer<uint32_t>(n4 + 8));
        Float f3 = asFloat(*Pointer<uint32_t>(n4 + 12));
        a2->attr40 = *Pointer<uint32_t>(n4);
        a2->attr44 = f.bits;
        a2->word48 = f2.bits;
        a2->word4C = f3.bits;
        return int16_t(Member(GetEventPolyFrame, attrs[0], frame + 0x340));
    }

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
            sceVu0Normalize(frame + 0xf0, a0 + hit * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit2 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit3 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit4 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit5 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit6 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit7 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit8 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit2 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit3 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit4 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit5 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit6 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit7 * 80 + 48);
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
            sceVu0Normalize(frame + 0xf0, a0 + hit8 * 80 + 48);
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
