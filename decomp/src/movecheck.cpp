// The move check: a move from one point to another against the map's collision polygons (MoveCheck, the player's and
// the characters' in town and in the dungeon; the cheats' no-clip hook wraps it).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // int MoveCheck(float *, float *, float *, MoveCheckInfo *, CCPoly *, int, int): a move checked against the
    // collision polygons: where it stops, the wall hit.
    DC_FUNCTION(0x14a680, "MoveCheck__FPfPfPfP13MoveCheckInfoP6CCPolyii", void, MoveCheck, (Pointer<FVector> a0, Pointer<FVector> a1, Pointer<FVector> a2, Pointer<MoveCheckInfo> a3, Pointer<CollisionPoly> a4, int a5, int a6))
    {
        Frame<0x180> frame;
        Pointer<MoveCheckFrame> moveCheckFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0xf0);
        Pointer<FVector> vector3(frame + 0x100);
        Pointer<FVector> vector4(frame + 0x160);
        int i, i2, i3, i4, i5, i6;
        uint32_t n = a5;
        uint32_t n2 = a6;
        a2->x = a0->x;
        a2->y = a0->y;
        a2->z = a0->z;
        vector2->x = a0->x + a1->x;
        vector2->y = 17.0f + a0->y;
        vector2->z = a0->z + a1->x;
        vector3->x = vector2->x;
        vector3->y = 4.0f + a0->y + a1->y;
        vector3->z = vector2->z;
        if (CheckHit(a4, n, vector2, vector3, vector, 0, a6) >= 0)
        {
            a1->z = 0.0f;
            a1->x = 0.0f;
        }
        vector2->x = a0->x;
        vector2->y = 4.0f + a0->y;
        vector2->z = a0->z;
        vector3->x = vector2->x + a1->x;
        vector3->y = vector2->y + a1->y;
        vector3->z = vector2->z + a1->z;
        int hit = CheckHit(a4, n, vector2, vector3, vector, 0, n2);
        if (!(hit < 0 ^ 1))
        {
            vector2->x = vector3->x;
            vector2->y = vector3->y;
            vector2->z = vector3->z;
            vector3->x = vector2->x;
            vector3->y = vector2->y - 4.0f;
            vector3->z = vector2->z;
        }
        else
        {
            int n3 = a4.address + hit * 80 + 48;
            sceVu0Normalize(n3, n3);
            Float y4 = a4[hit].normal.y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                vector3->x = a0->x;
                vector3->y = a0->y;
                vector3->z = a0->z;
            }
            else
            {
                vector2->x = vector->x;
                vector2->y = 4.0f + vector->y;
                vector2->z = vector->z;
                vector3->x = vector2->x;
                vector3->y = vector2->y - 4.0f;
                vector3->z = vector2->z;
            }
        }
        a3->polyFound = 0;
        a3->onFloor = 0;
        Float f2 = 2.0f;
        if (a1->y > 0.1f)
            f2 = 0.0f;
        sceVu0CopyVector(vector4.address, vector2.address);
        int i7 = 0;
        for (;;)
        {
            if (i7 >= 2)
                goto L1;
            loopTurned();
            if (GetFootPoly(vector4, 15.0f, frame + 0x110, vector, a4, n, n2))
                break;
            vector4->x += 0.01f;
            vector4->z += 0.001f;
            i7++;
        }
        sceVu0Normalize(frame + 0x140, frame + 0x140);
        i = frame + 0x110;
        i2 = int(AddressOf(a3, poly).address);
        i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        i4 = frame + 0x110;
        i5 = int(AddressOf(a3, poly2).address);
        i6 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        a3->polyFound = 1;
        *Pointer<Quad>(int(AddressOf(a3, foot).address)) = *Pointer<Quad>(vector.address);
        if (vector->y <= vector2->y + a1->y - 4.0f - f2)
            a3->onFloor = 0;
        else
            a3->onFloor = 1;
    L1:
        if (a3->onFloor)
        {
            a2->x = vector->x;
            a2->y = vector->y;
            a2->z = vector->z;
        }
        else
        {
            a2->x = vector3->x;
            a2->y = vector3->y;
            a2->z = vector3->z;
        }
        *Pointer<Quad>(frame + 0x170) = *Pointer<Quad>(a2.address);
        moveCheckFrame->widthPos.y += 4.0f;
        if (!CheckWidth(a4, n, frame + 0x170, 5.0f, vector3, n2))
            return;
        a2->x = vector3->x;
        a2->z = vector3->z;
    }

    // CheckHit(CCPoly *, int, float *, float *, float *, int, int): it calls VectorMaxMin, sceVu0SubVector,
    // sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector.
    DC_FUNCTION(0x149d50, "CheckHit__FP6CCPolyiPfPfPfii", int, CheckHit, (int a0, int a1, Pointer<FVector> a2, int a3, int a4, int a5, int a6))
    {
        Frame<0x130> frame;
        Pointer<CheckHitFrame> checkHitFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xc0);
        R5900Context *ctx = g_machine.ctx;
        int i = a0;
        uint32_t n = a6;
        int n2 = -1;
        int n3 = 0;
        VectorMaxMin(frame + 0x100, frame + 0x110, a2, a3);
        loadVector(ctx->vu0_vf[10], frame + 0x100);
        loadVector(ctx->vu0_vf[11], frame + 0x110);
        int i2 = 0;
        Float f2 = 0;
        for (;;)
        {
            if (i2 >= a1)
                return n2;
            loopTurned();
            if (!(int16_t(*Pointer<uint16_t>(i + 70)) & n))
            {
                VectorMaxMin2(frame + 0xf0, frame + 0xe0, i, i + 16, i + 32);
                if (checkHitFrame->segmentMax.x >= checkHitFrame->polyMin.x && checkHitFrame->segmentMax.y >= checkHitFrame->polyMin.y && checkHitFrame->segmentMax.z >= checkHitFrame->polyMin.z && checkHitFrame->segmentMin.x <= checkHitFrame->polyMax.x && checkHitFrame->segmentMin.y <= checkHitFrame->polyMax.y && checkHitFrame->segmentMin.z <= checkHitFrame->polyMax.z)
                {
                    sceVu0SubVector(frame + 0x120, a2.address, i);
                    Float sceVu0InnerProduct2 = sceVu0InnerProduct(i + 48, frame + 0x120);
                    sceVu0SubVector(frame + 0x120, a3, i);
                    Float sceVu0InnerProduct3 = sceVu0InnerProduct(i + 48, frame + 0x120);
                    if ((sceVu0InnerProduct2 <= 0.0f || sceVu0InnerProduct3 <= 0.0f) && (sceVu0InnerProduct2 >= 0.0f || sceVu0InnerProduct3 >= 0.0f) && IntersectionPoint_line_poly3(a2, a3, i, i + 16, i + 32, i + 48, vector))
                    {
                        if (!a5)
                            break;
                        checkHitFrame->toHit.x = a2->x - vector->x;
                        checkHitFrame->toHit.y = a2->y - vector->y;
                        checkHitFrame->toHit.z = a2->z - vector->z;
                        Float x4 = checkHitFrame->toHit.x;
                        Float y4 = checkHitFrame->toHit.y;
                        Float z = checkHitFrame->toHit.z;
                        Float f3 = x4 * x4 + y4 * y4 + z * z;
                        if (!n3)
                        {
                            n2 = i2;
                            f2 = f3;
                            sceVu0CopyVector(a4, vector.address);
                        }
                        else if (f2 > f3)
                        {
                            n2 = i2;
                            f2 = f3;
                            sceVu0CopyVector(a4, vector.address);
                        }
                        n3 = 1;
                    }
                }
            }
            i2++;
            i += 80;
        }
        n2 = i2;
        sceVu0CopyVector(a4, vector.address);
        return n2;
    }

    // CheckHitVertical(CCPoly *, int, float *, float, float *, int): it calls IntersectionPoint_line_poly3.
    DC_FUNCTION(0x14a080, "CheckHitVertical__FP6CCPolyiPffPfi", int, CheckHitVertical, (int a0, int a1, Pointer<FVector> a2, Float a3, int a4, int a5))
    {
        Frame<0xa0> frame;
        Pointer<FVector> vector(frame + 0x90);
        int i = a0;
        int n = -1;
        vector->x = a2->x;
        vector->y = a2->y + a3;
        vector->z = a2->z;
        int i2 = 0;
        Float f2 = 0;
        while (turn(i2 < a1))
        {
            if (!(int16_t(*Pointer<uint16_t>(i + 70)) & a5) && IntersectionPoint_line_poly3(a2, vector, i, i + 16, i + 32, i + 48, a4))
            {
                if (a3 <= 0.0f)
                {
                    Float f3 = asFloat(*Pointer<uint32_t>(a4 + 4));
                    if (a2->y > f3 && (n < 0 || (n >= 0 && f2 <= f3)))
                    {
                        f2 = f3;
                        n = i2;
                    }
                }
                else
                {
                    Float f3 = asFloat(*Pointer<uint32_t>(a4 + 4));
                    if (a2->y < f3 && (n < 0 || (n >= 0 && f2 >= f3)))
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
        Pointer<CheckHitsFrame> checkHitsFrame(frame + 0x0);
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
                if (checkHitsFrame->lineMax.x >= checkHitsFrame->polyMin.x && checkHitsFrame->lineMax.y >= checkHitsFrame->polyMin.y && checkHitsFrame->lineMax.z >= checkHitsFrame->polyMin.z && checkHitsFrame->lineMin.x <= checkHitsFrame->polyMax.x && checkHitsFrame->lineMin.y <= checkHitsFrame->polyMax.y && checkHitsFrame->lineMin.z <= checkHitsFrame->polyMax.z)
                {
                    sceVu0SubVector(frame + 0x110, a2, i);
                    Float sceVu0InnerProduct2 = sceVu0InnerProduct(i + 48, frame + 0x110);
                    sceVu0SubVector(frame + 0x110, a3, i);
                    Float sceVu0InnerProduct3 = sceVu0InnerProduct(i + 48, frame + 0x110);
                    if ((sceVu0InnerProduct2 <= 0.0f || sceVu0InnerProduct3 <= 0.0f) && (sceVu0InnerProduct2 >= 0.0f || sceVu0InnerProduct3 >= 0.0f) && IntersectionPoint_line_poly3(a2, a3, i, i + 16, i + 32, i + 48, frame + 0xc0))
                    {
                        if (i2 >= int(n))
                            break;
                        *Pointer<uint32_t>(a5 + i2 * 4) = i3;
                        sceVu0CopyVector(a6 + (i2 << 4), frame + 0xc0);
                        *Pointer<uint32_t>(i2 * 16 + a6 + 12) = DistVector2(a2, frame + 0xc0).bits;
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
            for (int i4 = 0; turn(i4 < i2 - 1); i4++)
            {
                for (int i5 = i4 + 1; turn(i5 < i2); i5++)
                {
                    if (asFloat(*Pointer<uint32_t>(i4 * 16 + a6 + 12)) > asFloat(*Pointer<uint32_t>(i5 * 16 + a6 + 12)))
                    {
                        int n2 = *Pointer<uint32_t>(a5 + i4 * 4);
                        *Pointer<uint32_t>(a5 + i4 * 4) = *Pointer<uint32_t>(a5 + i5 * 4);
                        *Pointer<uint32_t>(a5 + i5 * 4) = n2;
                        sceVu0CopyVector(frame + 0x120, i4 * 16 + a6);
                        sceVu0CopyVector(a6 + (i4 << 4), a6 + (i5 << 4));
                        sceVu0CopyVector(a6 + (i5 << 4), frame + 0x120);
                    }
                }
            }
        }
        if (a7 < 0)
        {
            for (int i4 = 0; turn(i4 < i2 - 1); i4++)
            {
                for (int i5 = i4 + 1; turn(i5 < i2); i5++)
                {
                    if (asFloat(*Pointer<uint32_t>(i4 * 16 + a6 + 12)) > asFloat(*Pointer<uint32_t>(i5 * 16 + a6 + 12)))
                    {
                        int n2 = *Pointer<uint32_t>(a5 + i4 * 4);
                        *Pointer<uint32_t>(a5 + i4 * 4) = *Pointer<uint32_t>(a5 + i5 * 4);
                        *Pointer<uint32_t>(a5 + i5 * 4) = n2;
                        sceVu0CopyVector(frame + 0x120, i4 * 16 + a6);
                        sceVu0CopyVector(a6 + (i4 << 4), a6 + (i5 << 4));
                        sceVu0CopyVector(a6 + (i5 << 4), frame + 0x120);
                    }
                }
            }
        }
        return i2;
    }

    // GetFootPoly(float *, float, CCPoly *, float *, CCPoly *, int, int): it calls sceVu0CopyVector, CheckHits.
    DC_FUNCTION(0x14abb0, "GetFootPoly__FPffP6CCPolyPfP6CCPolyii", int, GetFootPoly, (int a0, Float a1, Pointer<CollisionPoly> a2, int a3, Pointer<CollisionPoly> a4, int a5, int a6))
    {
        Frame<0x550> frame;
        Pointer<GetFootPolyFrame> getFootPolyFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x120);
        sceVu0CopyVector(frame + 0x110, a0);
        sceVu0CopyVector(vector.address, a0);
        vector->y -= a1;
        Pointer<StackArgs>(getFootPolyFrame.address)->arg9 = uint64_t(a6);
        int hits = CheckHits(a4, a5, frame + 0x110, vector, 32, frame + 0x90, frame + 0x130, 1, *Pointer<uint64_t>(getFootPolyFrame.address));
        getFootPolyFrame->attrs[0] = 0;
        getFootPolyFrame->attrs[1] = 0;
        getFootPolyFrame->attrs[2] = 0;
        *Pointer<Quad>(frame + 0x540) = *Pointer<Quad>(frame + 0x530);
        if (hits > 0)
        {
            int hitPolys = getFootPolyFrame->hitPolys[0];
            int i = int(AddressOf(a4, vertices[hitPolys * 5]).address);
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
        for (int i = 0; turn(i < hits); i++)
        {
            int hitPolys = getFootPolyFrame->hitPolys[i];
            if (!getFootPolyFrame->attrs[0])
                getFootPolyFrame->attrs[0] = a4[hitPolys].attr40;
            if (!getFootPolyFrame->attrs[1])
                getFootPolyFrame->attrs[1] = *Pointer<uint16_t>(a4.address + hitPolys * 80 + 66);
            if (!getFootPolyFrame->attrs[2])
                getFootPolyFrame->attrs[2] = a4[hitPolys].attr44;
        }
        Float f2 = asFloat(*Pointer<uint32_t>(frame + 0x530 + 4));
        Float f3 = asFloat(*Pointer<uint32_t>(frame + 0x530 + 8));
        Float f4 = asFloat(*Pointer<uint32_t>(frame + 0x530 + 12));
        a2->attr40 = *Pointer<uint32_t>(frame + 0x530);
        a2->attr44 = f2.bits;
        a2->word48 = f3.bits;
        a2->word4C = f4.bits;
        return hits > 0;
    }

    // GetEventPoly(float *, float *, CCPoly *, int *, float *, CCPoly *, int, int): it calls sceVu0CopyVector,
    // sceVu0AddVector, CheckHits.
    DC_FUNCTION(0x14ad90, "GetEventPoly__FPfPfP6CCPolyPiPfP6CCPolyii", int, GetEventPoly, (int a0, int a1, Pointer<CollisionPoly> a2, int a3, int a4, Pointer<CollisionPoly> a5, int a6, int a7))
    {
        Frame<0x350> frame;
        Pointer<GetEventPolyFrame> getEventPolyFrame(frame + 0x0);
        sceVu0CopyVector(frame + 0x120, a0);
        sceVu0AddVector(frame + 0x130, a0, a1);
        Pointer<StackArgs>(getEventPolyFrame.address)->arg9 = uint64_t(a7);
        int hits = CheckHits(a5, a6, frame + 0x120, frame + 0x130, 32, frame + 0xa0, frame + 0x140, 1, *Pointer<uint64_t>(getEventPolyFrame.address));
        getEventPolyFrame->attrs[0] = 0;
        getEventPolyFrame->attrs[1] = 0;
        getEventPolyFrame->attrs[2] = 0;
        *Pointer<uint32_t>(a3) = -1;
        if (hits > 0)
        {
            int hitPolys = getEventPolyFrame->hitPolys[0];
            int i = int(AddressOf(a5, vertices[hitPolys * 5]).address);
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
            *Pointer<uint32_t>(a3) = getEventPolyFrame->hitPolys[0];
            sceVu0CopyVector(a4, frame + 0x140);
        }
        for (int i = 0; turn(i < hits); i++)
        {
            int hitPolys = getEventPolyFrame->hitPolys[i];
            if (!getEventPolyFrame->attrs[0])
                getEventPolyFrame->attrs[0] = a5[hitPolys].attr40;
            if (!getEventPolyFrame->attrs[1])
                getEventPolyFrame->attrs[1] = *Pointer<uint16_t>(a5.address + hitPolys * 80 + 66);
            if (!getEventPolyFrame->attrs[2])
                getEventPolyFrame->attrs[2] = a5[hitPolys].attr44;
        }
        Float f2 = asFloat(*Pointer<uint32_t>(frame + 0x340 + 4));
        Float f3 = asFloat(*Pointer<uint32_t>(frame + 0x340 + 8));
        Float f4 = asFloat(*Pointer<uint32_t>(frame + 0x340 + 12));
        a2->attr40 = *Pointer<uint32_t>(frame + 0x340);
        a2->attr44 = f2.bits;
        a2->word48 = f3.bits;
        a2->word4C = f4.bits;
        return getEventPolyFrame->attrs[0];
    }

    // CheckWidth(CCPoly *, int, float *, float, float *, int): it calls sceVu0CopyVector, CheckHit, sceVu0Normalize.
    DC_FUNCTION(0x14af70, "CheckWidth__FP6CCPolyiPffPfi", int, CheckWidth, (int a0, int a1, int a2, Float a3, Pointer<FVector> a4, int a5))
    {
        Frame<0x100> frame;
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        Pointer<FVector> vector4(frame + 0xe0);
        Pointer<FVector> vector5(frame + 0xf0);
        int n = 0;
        Float f2 = a3 / 1.4142135f;
        sceVu0CopyVector(vector4.address, a2);
        sceVu0CopyVector(a4.address, a2);
        int n2 = 0;
        int n3 = 0;
        vector->x = vector4->x + f2;
        vector->y = vector4->y;
        vector->z = vector4->z + f2;
        int hit = CheckHit(a0, a1, vector4, vector, vector2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                n3 = 1;
                n = 1;
            }
        }
        vector->x = vector4->x - f2;
        vector->y = vector4->y;
        vector->z = vector4->z - f2;
        int hit2 = CheckHit(a0, a1, vector4, vector, vector3, 0, a5);
        if (hit2 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit2 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                n = 1;
                n2 = 1;
            }
        }
        if (n3 && n2)
        {
            a4->x = 0.5f * (vector2->x + vector3->x);
            a4->z = 0.5f * (vector2->z + vector3->z);
        }
        else
        {
            if (n3)
            {
                a4->x = vector2->x - f2;
                a4->z = vector2->z - f2;
            }
            if (n2)
            {
                a4->x = vector3->x + f2;
                a4->z = vector3->z + f2;
            }
        }
        sceVu0CopyVector(vector4.address, a4.address);
        int n4 = 0;
        int n5 = 0;
        vector->x = vector4->x + f2;
        vector->y = vector4->y;
        vector->z = vector4->z - f2;
        int hit3 = CheckHit(a0, a1, vector4, vector, vector2, 0, a5);
        if (hit3 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit3 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                n5 = 1;
                n = 1;
            }
        }
        vector->x = vector4->x - f2;
        vector->y = vector4->y;
        vector->z = vector4->z + f2;
        int hit4 = CheckHit(a0, a1, vector4, vector, vector3, 0, a5);
        if (hit4 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit4 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                n = 1;
                n4 = 1;
            }
        }
        if (n5 && n4)
        {
            a4->x = 0.5f * (vector2->x + vector3->x);
            a4->z = 0.5f * (vector2->z + vector3->z);
        }
        else
        {
            if (n5)
            {
                a4->x = vector2->x - f2;
                a4->z = vector2->z + f2;
            }
            if (n4)
            {
                a4->x = vector3->x + f2;
                a4->z = vector3->z - f2;
            }
        }
        sceVu0CopyVector(vector4.address, a4.address);
        int n6 = 0;
        int n7 = 0;
        vector->x = vector4->x + a3;
        vector->y = vector4->y;
        vector->z = vector4->z;
        int hit5 = CheckHit(a0, a1, vector4, vector, vector2, 0, a5);
        if (hit5 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit5 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                n7 = 1;
                n = 1;
            }
        }
        vector->x = vector4->x - a3;
        vector->y = vector4->y;
        vector->z = vector4->z;
        int hit6 = CheckHit(a0, a1, vector4, vector, vector3, 0, a5);
        if (hit6 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit6 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                n = 1;
                n6 = 1;
            }
        }
        if (n7 && n6)
            a4->x = 0.5f * (vector2->x + vector3->x);
        else
        {
            if (n7)
                a4->x = vector2->x - a3;
            if (n6)
                a4->x = vector3->x + a3;
        }
        sceVu0CopyVector(vector4.address, a4.address);
        int n8 = 0;
        int n9 = 0;
        vector->x = vector4->x;
        vector->y = vector4->y;
        vector->z = vector4->z + a3;
        int hit7 = CheckHit(a0, a1, vector4, vector, vector2, 0, a5);
        if (hit7 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit7 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                n = 1;
                n9 = 1;
            }
        }
        vector->x = vector4->x;
        vector->y = vector4->y;
        vector->z = vector4->z - a3;
        int hit8 = CheckHit(a0, a1, vector4, vector, vector3, 0, a5);
        if (hit8 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit8 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                n = 1;
                n8 = 1;
            }
        }
        if (n9 && n8)
            a4->z = 0.5f * (vector2->z + vector3->z);
        else
        {
            if (n9)
                a4->z = vector2->z - a3;
            if (n8)
                a4->z = vector3->z + a3;
        }
        return n;
    }

    // CheckCameraWidth(CCPoly *, int, float *, float, float *, int): it calls sceVu0CopyVector, CheckHit,
    // sceVu0Normalize.
    DC_FUNCTION(0x14b830, "CheckCameraWidth__FP6CCPolyiPffPfi", int, CheckCameraWidth, (int a0, int a1, int a2, Float a3, Pointer<FVector> a4, int a5))
    {
        Frame<0x100> frame;
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        Pointer<FVector> vector4(frame + 0xe0);
        Pointer<FVector> vector5(frame + 0xf0);
        int n = 0;
        Float f2 = a3 / 1.4142135f;
        sceVu0CopyVector(vector4.address, a2);
        sceVu0CopyVector(a4.address, a2);
        int n2 = 0;
        int n3 = 0;
        vector->x = vector4->x + f2;
        vector->y = vector4->y;
        vector->z = vector4->z + f2;
        int hit = CheckHit(a0, a1, vector4, vector, vector2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f && vector5->x * f2 + vector5->z * f2 < 0.0f)
            {
                n3 = 1;
                n = 1;
            }
        }
        vector->x = vector4->x - f2;
        vector->y = vector4->y;
        vector->z = vector4->z - f2;
        int hit2 = CheckHit(a0, a1, vector4, vector, vector3, 0, a5);
        if (hit2 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit2 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f)
            {
                Float f3 = -f2;
                if (vector5->x * f3 + vector5->z * f3 < 0.0f)
                {
                    n = 1;
                    n2 = 1;
                }
            }
        }
        if (n3 && n2)
        {
            a4->x = 0.5f * (vector2->x + vector3->x);
            a4->z = 0.5f * (vector2->z + vector3->z);
        }
        else
        {
            if (n3)
            {
                a4->x = vector2->x - f2;
                a4->z = vector2->z - f2;
            }
            if (n2)
            {
                a4->x = vector3->x + f2;
                a4->z = vector3->z + f2;
            }
        }
        sceVu0CopyVector(vector4.address, a4.address);
        int n4 = 0;
        int n5 = 0;
        vector->x = vector4->x + f2;
        vector->y = vector4->y;
        vector->z = vector4->z - f2;
        int hit3 = CheckHit(a0, a1, vector4, vector, vector2, 0, a5);
        if (hit3 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit3 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f && vector5->x * f2 + vector5->z * -f2 < 0.0f)
            {
                n5 = 1;
                n = 1;
            }
        }
        vector->x = vector4->x - f2;
        vector->y = vector4->y;
        vector->z = vector4->z + f2;
        int hit4 = CheckHit(a0, a1, vector4, vector, vector3, 0, a5);
        if (hit4 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit4 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f && vector5->x * -f2 + vector5->z * f2 < 0.0f)
            {
                n = 1;
                n4 = 1;
            }
        }
        if (n5 && n4)
        {
            a4->x = 0.5f * (vector2->x + vector3->x);
            a4->z = 0.5f * (vector2->z + vector3->z);
        }
        else
        {
            if (n5)
            {
                a4->x = vector2->x - f2;
                a4->z = vector2->z + f2;
            }
            if (n4)
            {
                a4->x = vector3->x + f2;
                a4->z = vector3->z - f2;
            }
        }
        sceVu0CopyVector(vector4.address, a4.address);
        int n6 = 0;
        int n7 = 0;
        vector->x = vector4->x + a3;
        vector->y = vector4->y;
        vector->z = vector4->z;
        int hit5 = CheckHit(a0, a1, vector4, vector, vector2, 0, a5);
        if (hit5 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit5 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f && vector5->x * a3 < 0.0f)
            {
                n7 = 1;
                n = 1;
            }
        }
        vector->x = vector4->x - a3;
        vector->y = vector4->y;
        vector->z = vector4->z;
        int hit6 = CheckHit(a0, a1, vector4, vector, vector3, 0, a5);
        if (hit6 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit6 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f && vector5->x * -a3 < 0.0f)
            {
                n = 1;
                n6 = 1;
            }
        }
        if (n7 && n6)
            a4->x = 0.5f * (vector2->x + vector3->x);
        else
        {
            if (n7)
                a4->x = vector2->x - a3;
            if (n6)
                a4->x = vector3->x + a3;
        }
        sceVu0CopyVector(vector4.address, a4.address);
        int n8 = 0;
        int n9 = 0;
        vector->x = vector4->x;
        vector->y = vector4->y;
        vector->z = vector4->z + a3;
        int hit7 = CheckHit(a0, a1, vector4, vector, vector2, 0, a5);
        if (hit7 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit7 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f && vector5->z * a3 < 0.0f)
            {
                n = 1;
                n9 = 1;
            }
        }
        vector->x = vector4->x;
        vector->y = vector4->y;
        vector->z = vector4->z - a3;
        int hit8 = CheckHit(a0, a1, vector4, vector, vector3, 0, a5);
        if (hit8 != -1)
        {
            sceVu0Normalize(vector5.address, a0 + hit8 * 80 + 48);
            Float y4 = vector5->y;
            if (y4 < 0.5f && y4 > -0.5f && vector5->z * -a3 < 0.0f)
            {
                n = 1;
                n8 = 1;
            }
        }
        if (n9 && n8)
            a4->z = 0.5f * (vector2->z + vector3->z);
        else
        {
            if (n9)
                a4->z = vector2->z - a3;
            if (n8)
                a4->z = vector3->z + a3;
        }
        return n;
    }
}
