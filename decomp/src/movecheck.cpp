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
    DC_FUNCTION(0x14a680, "MoveCheck__FPfPfPfP13MoveCheckInfoP6CCPolyii", void, MoveCheck, (Pointer<FVector> vector, Pointer<FVector> vector2, Pointer<FVector> vector3, Pointer<MoveCheckInfo> moveCheckInfo, Pointer<CollisionPoly> collisionPoly, int dunMoveCount, int a6))
    {
        Frame<0x180> frame;
        Pointer<MoveCheckFrame> moveCheckFrame(frame + 0x0);
        Pointer<FVector> hitPoint(frame + 0xe0);
        Pointer<FVector> vector4(frame + 0xf0);
        Pointer<FVector> q(frame + 0x100);
        Pointer<FVector> direction(frame + 0x140);
        Pointer<FVector> vector5(frame + 0x160);
        Pointer<FVector> vector6(frame + 0x170);
        uint32_t collision = dunMoveCount;
        vector3->x = vector->x;
        vector3->y = vector->y;
        vector3->z = vector->z;
        vector4->x = vector->x + vector2->x;
        vector4->y = 17.0f + vector->y;
        vector4->z = vector->z + vector2->x;
        q->x = vector4->x;
        q->y = 4.0f + vector->y + vector2->y;
        q->z = vector4->z;
        if (CheckHit(collisionPoly, collision, vector4, q, hitPoint, 0, a6) >= 0)
        {
            vector2->z = 0.0f;
            vector2->x = 0.0f;
        }
        vector4->x = vector->x;
        vector4->y = 4.0f + vector->y;
        vector4->z = vector->z;
        q->x = vector4->x + vector2->x;
        q->y = vector4->y + vector2->y;
        q->z = vector4->z + vector2->z;
        int hit = CheckHit(collisionPoly, collision, vector4, q, hitPoint, 0, a6);
        if (hit < 0)
        {
            vector4->x = q->x;
            vector4->y = q->y;
            vector4->z = q->z;
            q->x = vector4->x;
            q->y = vector4->y - 4.0f;
            q->z = vector4->z;
        }
        else
        {
            int direction2 = int(AddressOf(collisionPoly + hit, normal).address);
            sceVu0Normalize(direction2, direction2);
            if (collisionPoly[hit].normal.y < 0.5f && collisionPoly[hit].normal.y > -0.5f)
            {
                q->x = vector->x;
                q->y = vector->y;
                q->z = vector->z;
            }
            else
            {
                vector4->x = hitPoint->x;
                vector4->y = 4.0f + hitPoint->y;
                vector4->z = hitPoint->z;
                q->x = vector4->x;
                q->y = vector4->y - 4.0f;
                q->z = vector4->z;
            }
        }
        moveCheckInfo->polyFound = 0;
        moveCheckInfo->onFloor = 0;
        Float f = 2.0f;
        if (vector2->y > 0.1f)
            f = 0.0f;
        sceVu0CopyVector(vector5, vector4);
        int i;
        for (i = 0; turn(i < 2); i++)
        {
            if (GetFootPoly(vector5, 15.0f, AddressOf(moveCheckFrame, footPoly), hitPoint, collisionPoly, collision, a6))
                break;
            vector5->x += 0.01f;
            vector5->z += 0.001f;
        }
        if (i < 2)
        {
            sceVu0Normalize(direction, direction);
            copyBlock(AddressOf(moveCheckInfo, poly), AddressOf(moveCheckFrame, footPoly), 80, 16);
            copyBlock(AddressOf(moveCheckInfo, poly2), AddressOf(moveCheckFrame, footPoly), 80, 16);
            moveCheckInfo->polyFound = 1;
            *AddressOf(moveCheckInfo, foot).as<Quad>() = *hitPoint.as<Quad>();
            if (hitPoint->y <= vector4->y + vector2->y - 4.0f - f)
                moveCheckInfo->onFloor = 0;
            else
                moveCheckInfo->onFloor = 1;
        }
        if (moveCheckInfo->onFloor)
        {
            vector3->x = hitPoint->x;
            vector3->y = hitPoint->y;
            vector3->z = hitPoint->z;
        }
        else
        {
            vector3->x = q->x;
            vector3->y = q->y;
            vector3->z = q->z;
        }
        *vector6 = *vector3;
        moveCheckFrame->widthPos.y += 4.0f;
        if (!CheckWidth(collisionPoly, collision, vector6, 5.0f, q, a6))
            return;
        vector3->x = q->x;
        vector3->z = q->z;
    }

    // CheckHit(CCPoly *, int, float *, float *, float *, int, int): it calls VectorMaxMin, sceVu0SubVector,
    // sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector.
    DC_FUNCTION(0x149d50, "CheckHit__FP6CCPolyiPfPfPfii", int, CheckHit, (int a0, int pickUpCameraPoly, Pointer<FVector> vector, Pointer<Float> q, Pointer<Float> a4, int a5, int a6))
    {
        Frame<0x130> frame;
        Pointer<CheckHitFrame> checkHitFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> vector3(frame + 0xf0);
        Pointer<FVector> vector4(frame + 0x100);
        Pointer<FVector> vector5(frame + 0x110);
        Pointer<FVector> delta(frame + 0x120);
        R5900Context *ctx = g_machine.ctx;
        Pointer<uint16_t> a(a0);
        int n = -1;
        int flag = 0;
        VectorMaxMin(vector4, vector5, vector, q);
        loadVector(ctx->vu0_vf[10], vector4.address);
        loadVector(ctx->vu0_vf[11], vector5.address);
        int i = 0;
        Float f = 0;
        for (;;)
        {
            if (i >= pickUpCameraPoly)
                return n;
            loopTurned();
            if (!(int16_t(a[35]) & a6))
            {
                VectorMaxMin2(vector3, vector2, a, a + 8, a + 16);
                if (checkHitFrame->segmentMax.x >= checkHitFrame->polyMin.x && checkHitFrame->segmentMax.y >= checkHitFrame->polyMin.y && checkHitFrame->segmentMax.z >= checkHitFrame->polyMin.z && checkHitFrame->segmentMin.x <= checkHitFrame->polyMax.x && checkHitFrame->segmentMin.y <= checkHitFrame->polyMax.y && checkHitFrame->segmentMin.z <= checkHitFrame->polyMax.z)
                {
                    sceVu0SubVector(delta, vector, a);
                    Float sceVu0InnerProduct2 = sceVu0InnerProduct(a + 24, delta);
                    sceVu0SubVector(delta, q, a);
                    Float sceVu0InnerProduct3 = sceVu0InnerProduct(a + 24, delta);
                    if ((sceVu0InnerProduct2 <= 0.0f || sceVu0InnerProduct3 <= 0.0f) && (sceVu0InnerProduct2 >= 0.0f || sceVu0InnerProduct3 >= 0.0f) && IntersectionPoint_line_poly3(vector, q, a, a + 8, a + 16, a + 24, out))
                    {
                        if (!a5)
                            break;
                        checkHitFrame->toHit.x = vector->x - out->x;
                        checkHitFrame->toHit.y = vector->y - out->y;
                        checkHitFrame->toHit.z = vector->z - out->z;
                        Float z = checkHitFrame->toHit.z;
                        Float f2 = checkHitFrame->toHit.x * checkHitFrame->toHit.x + checkHitFrame->toHit.y * checkHitFrame->toHit.y + z * z;
                        if (!flag)
                        {
                            n = i;
                            f = f2;
                            sceVu0CopyVector(a4, out);
                        }
                        else if (f > f2)
                        {
                            n = i;
                            f = f2;
                            sceVu0CopyVector(a4, out);
                        }
                        flag = 1;
                    }
                }
            }
            i++;
            a += 40;
        }
        n = i;
        sceVu0CopyVector(a4, out);
        return n;
    }

    // CheckHitVertical(CCPoly *, int, float *, float, float *, int): it calls IntersectionPoint_line_poly3.
    DC_FUNCTION(0x14a080, "CheckHitVertical__FP6CCPolyiPffPfi", int, CheckHitVertical, (int n1_Alloc, int pickUpCameraPoly, Pointer<FVector> vector, Float a3, Pointer<Float> out, int a5))
    {
        Frame<0xa0> frame;
        Pointer<FVector> q(frame + 0x90);
        Pointer<uint16_t> a(n1_Alloc);
        int n = -1;
        q->x = vector->x;
        q->y = vector->y + a3;
        q->z = vector->z;
        int i = 0;
        Float f = 0;
        for (; turn(i < pickUpCameraPoly); i++, a += 40)
        {
            if (!(int16_t(a[35]) & a5) && IntersectionPoint_line_poly3(vector, q, a, a + 8, a + 16, a + 24, out))
            {
                if (a3 <= 0.0f)
                {
                    Float f2 = out[1];
                    if (vector->y > f2 && (n < 0 || (n >= 0 && f <= f2)))
                    {
                        f = f2;
                        n = i;
                    }
                }
                else
                {
                    Float f2 = out[1];
                    if (vector->y < f2 && (n < 0 || (n >= 0 && f >= f2)))
                    {
                        f = f2;
                        n = i;
                    }
                }
            }
        }
        if (n >= 0)
            out[1] = f;
        return n;
    }

    // CheckHits(CCPoly *, int, float *, float *, int, int *, float (*)[4], int, int): it calls VectorMaxMin,
    // sceVu0SubVector, sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x14a230, "CheckHits__FP6CCPolyiPfPfiPiPA4_fii", int, CheckHits, (int n1_Alloc, int collision, Pointer<Float> a2, Pointer<Float> q, int a4, Pointer<int> a5, Pointer<FMatrix> matrix, int a7, int a8))
    {
        Frame<0x130> frame;
        Pointer<CheckHitsFrame> checkHitsFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0xc0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> vector3(frame + 0xf0);
        Pointer<FVector> vector4(frame + 0x100);
        Pointer<FVector> delta(frame + 0x110);
        Pointer<FVector> vector5(frame + 0x120);
        R5900Context *ctx = g_machine.ctx;
        Pointer<uint16_t> a(n1_Alloc);
        int i = 0;
        VectorMaxMin(vector3, vector4, a2, q);
        loadVector(ctx->vu0_vf[10], vector3.address);
        loadVector(ctx->vu0_vf[11], vector4.address);
        for (int i2 = 0; turn(i2 < collision); i2++, a += 40)
        {
            if (!(int16_t(a[35]) & a8))
            {
                VectorMaxMin2(vector2, vector, a, a + 8, a + 16);
                if (checkHitsFrame->lineMax.x >= checkHitsFrame->polyMin.x && checkHitsFrame->lineMax.y >= checkHitsFrame->polyMin.y && checkHitsFrame->lineMax.z >= checkHitsFrame->polyMin.z && checkHitsFrame->lineMin.x <= checkHitsFrame->polyMax.x && checkHitsFrame->lineMin.y <= checkHitsFrame->polyMax.y && checkHitsFrame->lineMin.z <= checkHitsFrame->polyMax.z)
                {
                    sceVu0SubVector(delta, a2, a);
                    Float sceVu0InnerProduct2 = sceVu0InnerProduct(a + 24, delta);
                    sceVu0SubVector(delta, q, a);
                    Float sceVu0InnerProduct3 = sceVu0InnerProduct(a + 24, delta);
                    if ((sceVu0InnerProduct2 <= 0.0f || sceVu0InnerProduct3 <= 0.0f) && (sceVu0InnerProduct2 >= 0.0f || sceVu0InnerProduct3 >= 0.0f) && IntersectionPoint_line_poly3(a2, q, a, a + 8, a + 16, a + 24, out))
                    {
                        if (i >= int(a4))
                            break;
                        a5[i] = i2;
                        sceVu0CopyVector(matrix.as<FVector>() + i, out);
                        *Pointer<uint32_t>(i * 16 + matrix.address + 12) = DistVector2(a2, out).bits;
                        i++;
                    }
                }
            }
        }
        if (!a7)
            return i;
        if (a7 > 0)
        {
            for (int i2 = 0; turn(i2 < i - 1); i2++)
            {
                for (int i3 = i2 + 1; turn(i3 < i); i3++)
                {
                    if (matrix.as<FVector>()[i2].w > matrix.as<FVector>()[i3].w)
                    {
                        int n = a5[i2];
                        a5[i2] = a5[i3];
                        a5[i3] = n;
                        sceVu0CopyVector(vector5, matrix.as<FVector>() + i2);
                        sceVu0CopyVector(matrix.as<FVector>() + i2, matrix.as<FVector>() + i3);
                        sceVu0CopyVector(matrix.as<FVector>() + i3, vector5);
                    }
                }
            }
        }
        if (a7 < 0)
        {
            for (int i2 = 0; turn(i2 < i - 1); i2++)
            {
                for (int i3 = i2 + 1; turn(i3 < i); i3++)
                {
                    if (matrix.as<FVector>()[i2].w > matrix.as<FVector>()[i3].w)
                    {
                        int n = a5[i2];
                        a5[i2] = a5[i3];
                        a5[i3] = n;
                        sceVu0CopyVector(vector5, matrix.as<FVector>() + i2);
                        sceVu0CopyVector(matrix.as<FVector>() + i2, matrix.as<FVector>() + i3);
                        sceVu0CopyVector(matrix.as<FVector>() + i3, vector5);
                    }
                }
            }
        }
        return i;
    }

    // GetFootPoly(float *, float, CCPoly *, float *, CCPoly *, int, int): it calls sceVu0CopyVector, CheckHits.
    DC_FUNCTION(0x14abb0, "GetFootPoly__FPffP6CCPolyPfP6CCPolyii", int, GetFootPoly, (Pointer<Float> a0, Float a1, Pointer<CollisionPoly> collisionPoly, Pointer<Float> a3, Pointer<CollisionPoly> n1_Alloc, int pickUpCameraPoly, int arg9))
    {
        Frame<0x550> frame;
        Pointer<GetFootPolyFrame> getFootPolyFrame(frame + 0x0);
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<FVector> vector(frame + 0x110);
        Pointer<FVector> q(frame + 0x120);
        Pointer<FMatrix> matrix(frame + 0x130);
        Pointer<Quad> value2(frame + 0x540);
        sceVu0CopyVector(vector, a0);
        sceVu0CopyVector(q, a0);
        q->y -= a1;
        getFootPolyFrame.as<StackArgs>()->arg9 = uint64_t(arg9);
        int hits = CheckHits(n1_Alloc, pickUpCameraPoly, vector, q, 32, AddressOf(getFootPolyFrame, hitPolys[0]), matrix, 1, *value);
        getFootPolyFrame->attrs[0] = 0;
        getFootPolyFrame->attrs[1] = 0;
        getFootPolyFrame->attrs[2] = 0;
        *value2 = *Pointer<Quad>(frame + 0x530);
        if (hits > 0)
        {
            copyBlock(collisionPoly, n1_Alloc + getFootPolyFrame->hitPolys[0], 80, 16);
            sceVu0CopyVector(a3, matrix);
        }
        for (int hitPoly = 0; turn(hitPoly < hits); hitPoly++)
        {
            int hitPolys = getFootPolyFrame->hitPolys[hitPoly];
            if (!getFootPolyFrame->attrs[0])
                getFootPolyFrame->attrs[0] = n1_Alloc[hitPolys].attr40;
            if (!getFootPolyFrame->attrs[1])
                getFootPolyFrame->attrs[1] = *Pointer<uint16_t>(n1_Alloc.address + hitPolys * 80 + 66);
            if (!getFootPolyFrame->attrs[2])
                getFootPolyFrame->attrs[2] = n1_Alloc[hitPolys].attr44;
        }
        Float attr = asFloat(*AddressOf(getFootPolyFrame, attrs[2]).as<uint32_t>());
        Float f = asFloat(*AddressOf(getFootPolyFrame, attrs[4]).as<uint32_t>());
        Float f2 = asFloat(*AddressOf(getFootPolyFrame, attrs[6]).as<uint32_t>());
        collisionPoly->attr40 = *Pointer<uint32_t>(frame + 0x530);
        collisionPoly->attr44 = attr.bits;
        collisionPoly->word48 = f.bits;
        collisionPoly->word4C = f2.bits;
        return hits > 0;
    }

    // GetEventPoly(float *, float *, CCPoly *, int *, float *, CCPoly *, int, int): it calls sceVu0CopyVector,
    // sceVu0AddVector, CheckHits.
    DC_FUNCTION(0x14ad90, "GetEventPoly__FPfPfP6CCPolyPiPfP6CCPolyii", int, GetEventPoly, (Pointer<Float> a0, Pointer<Float> a1, Pointer<CollisionPoly> collisionPoly, Pointer<int> out, Pointer<Float> a4, Pointer<CollisionPoly> n1_Alloc, int pickUpCameraPoly, int arg9))
    {
        Frame<0x350> frame;
        Pointer<GetEventPolyFrame> getEventPolyFrame(frame + 0x0);
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<FVector> vector(frame + 0x120);
        Pointer<FVector> q(frame + 0x130);
        Pointer<FMatrix> matrix(frame + 0x140);
        sceVu0CopyVector(vector, a0);
        sceVu0AddVector(q, a0, a1);
        getEventPolyFrame.as<StackArgs>()->arg9 = uint64_t(arg9);
        int hits = CheckHits(n1_Alloc, pickUpCameraPoly, vector, q, 32, AddressOf(getEventPolyFrame, hitPolys[0]), matrix, 1, *value);
        getEventPolyFrame->attrs[0] = 0;
        getEventPolyFrame->attrs[1] = 0;
        getEventPolyFrame->attrs[2] = 0;
        *out = -1;
        if (hits > 0)
        {
            copyBlock(collisionPoly, n1_Alloc + getEventPolyFrame->hitPolys[0], 80, 16);
            *out = getEventPolyFrame->hitPolys[0];
            sceVu0CopyVector(a4, matrix);
        }
        for (int hitPoly = 0; turn(hitPoly < hits); hitPoly++)
        {
            int hitPolys = getEventPolyFrame->hitPolys[hitPoly];
            if (!getEventPolyFrame->attrs[0])
                getEventPolyFrame->attrs[0] = n1_Alloc[hitPolys].attr40;
            if (!getEventPolyFrame->attrs[1])
                getEventPolyFrame->attrs[1] = *Pointer<uint16_t>(n1_Alloc.address + hitPolys * 80 + 66);
            if (!getEventPolyFrame->attrs[2])
                getEventPolyFrame->attrs[2] = n1_Alloc[hitPolys].attr44;
        }
        Float attr = asFloat(*AddressOf(getEventPolyFrame, attrs[2]).as<uint32_t>());
        Float f = asFloat(*AddressOf(getEventPolyFrame, attrs[4]).as<uint32_t>());
        Float f2 = asFloat(*AddressOf(getEventPolyFrame, attrs[6]).as<uint32_t>());
        collisionPoly->attr40 = *Pointer<uint32_t>(frame + 0x340);
        collisionPoly->attr44 = attr.bits;
        collisionPoly->word48 = f.bits;
        collisionPoly->word4C = f2.bits;
        return getEventPolyFrame->attrs[0];
    }

    // CheckWidth(CCPoly *, int, float *, float, float *, int): it calls sceVu0CopyVector, CheckHit, sceVu0Normalize.
    DC_FUNCTION(0x14af70, "CheckWidth__FP6CCPolyiPffPfi", int, CheckWidth, (int n1_Alloc, int pickUpNearPoly, Pointer<Float> a2, Float radius, Pointer<FVector> vector, int a5))
    {
        Frame<0x100> frame;
        Pointer<FVector> q(frame + 0xb0);
        Pointer<FVector> hitPoint(frame + 0xc0);
        Pointer<FVector> hitPoint2(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> direction(frame + 0xf0);
        int flag = 0;
        Float f = radius / 1.4142135f;
        sceVu0CopyVector(vector2, a2);
        sceVu0CopyVector(vector, a2);
        int flag2 = 0;
        int flag3 = 0;
        q->x = vector2->x + f;
        q->y = vector2->y;
        q->z = vector2->z + f;
        int hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - f;
        q->y = vector2->y;
        q->z = vector2->z - f;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag = 1;
                flag2 = 1;
            }
        }
        if (flag3 && flag2)
        {
            vector->x = 0.5f * (hitPoint->x + hitPoint2->x);
            vector->z = 0.5f * (hitPoint->z + hitPoint2->z);
        }
        else
        {
            if (flag3)
            {
                vector->x = hitPoint->x - f;
                vector->z = hitPoint->z - f;
            }
            if (flag2)
            {
                vector->x = hitPoint2->x + f;
                vector->z = hitPoint2->z + f;
            }
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x + f;
        q->y = vector2->y;
        q->z = vector2->z - f;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - f;
        q->y = vector2->y;
        q->z = vector2->z + f;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag = 1;
                flag2 = 1;
            }
        }
        if (flag3 && flag2)
        {
            vector->x = 0.5f * (hitPoint->x + hitPoint2->x);
            vector->z = 0.5f * (hitPoint->z + hitPoint2->z);
        }
        else
        {
            if (flag3)
            {
                vector->x = hitPoint->x - f;
                vector->z = hitPoint->z + f;
            }
            if (flag2)
            {
                vector->x = hitPoint2->x + f;
                vector->z = hitPoint2->z - f;
            }
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x + radius;
        q->y = vector2->y;
        q->z = vector2->z;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - radius;
        q->y = vector2->y;
        q->z = vector2->z;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag = 1;
                flag2 = 1;
            }
        }
        if (flag3 && flag2)
            vector->x = 0.5f * (hitPoint->x + hitPoint2->x);
        else
        {
            if (flag3)
                vector->x = hitPoint->x - radius;
            if (flag2)
                vector->x = hitPoint2->x + radius;
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x;
        q->y = vector2->y;
        q->z = vector2->z + radius;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag = 1;
                flag3 = 1;
            }
        }
        q->x = vector2->x;
        q->y = vector2->y;
        q->z = vector2->z - radius;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag = 1;
                flag2 = 1;
            }
        }
        if (flag3 && flag2)
            vector->z = 0.5f * (hitPoint->z + hitPoint2->z);
        else
        {
            if (flag3)
                vector->z = hitPoint->z - radius;
            if (flag2)
                vector->z = hitPoint2->z + radius;
        }
        return flag;
    }

    // CheckCameraWidth(CCPoly *, int, float *, float, float *, int): it calls sceVu0CopyVector, CheckHit,
    // sceVu0Normalize.
    DC_FUNCTION(0x14b830, "CheckCameraWidth__FP6CCPolyiPffPfi", int, CheckCameraWidth, (int n1_Alloc, int pickUpCameraPoly, Pointer<Float> a2, Float a3, Pointer<FVector> vector, int a5))
    {
        Frame<0x100> frame;
        Pointer<FVector> q(frame + 0xb0);
        Pointer<FVector> hitPoint(frame + 0xc0);
        Pointer<FVector> hitPoint2(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> direction(frame + 0xf0);
        int flag = 0;
        Float f = a3 / 1.4142135f;
        sceVu0CopyVector(vector2, a2);
        sceVu0CopyVector(vector, a2);
        int flag2 = 0;
        int flag3 = 0;
        q->x = vector2->x + f;
        q->y = vector2->y;
        q->z = vector2->z + f;
        int hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f && direction->x * f + direction->z * f < 0.0f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - f;
        q->y = vector2->y;
        q->z = vector2->z - f;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f && direction->x * -f + direction->z * -f < 0.0f)
            {
                flag = 1;
                flag2 = 1;
            }
        }
        if (flag3 && flag2)
        {
            vector->x = 0.5f * (hitPoint->x + hitPoint2->x);
            vector->z = 0.5f * (hitPoint->z + hitPoint2->z);
        }
        else
        {
            if (flag3)
            {
                vector->x = hitPoint->x - f;
                vector->z = hitPoint->z - f;
            }
            if (flag2)
            {
                vector->x = hitPoint2->x + f;
                vector->z = hitPoint2->z + f;
            }
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x + f;
        q->y = vector2->y;
        q->z = vector2->z - f;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f && direction->x * f + direction->z * -f < 0.0f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - f;
        q->y = vector2->y;
        q->z = vector2->z + f;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->x * -f + direction->z * f < 0.0f)
            {
                flag = 1;
                flag2 = 1;
            }
        }
        if (flag3 && flag2)
        {
            vector->x = 0.5f * (hitPoint->x + hitPoint2->x);
            vector->z = 0.5f * (hitPoint->z + hitPoint2->z);
        }
        else
        {
            if (flag3)
            {
                vector->x = hitPoint->x - f;
                vector->z = hitPoint->z + f;
            }
            if (flag2)
            {
                vector->x = hitPoint2->x + f;
                vector->z = hitPoint2->z - f;
            }
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x + a3;
        q->y = vector2->y;
        q->z = vector2->z;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->x * a3 < 0.0f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - a3;
        q->y = vector2->y;
        q->z = vector2->z;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->x * -a3 < 0.0f)
            {
                flag = 1;
                flag2 = 1;
            }
        }
        if (flag3 && flag2)
            vector->x = 0.5f * (hitPoint->x + hitPoint2->x);
        else
        {
            if (flag3)
                vector->x = hitPoint->x - a3;
            if (flag2)
                vector->x = hitPoint2->x + a3;
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x;
        q->y = vector2->y;
        q->z = vector2->z + a3;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->z * a3 < 0.0f)
            {
                flag = 1;
                flag3 = 1;
            }
        }
        q->x = vector2->x;
        q->y = vector2->y;
        q->z = vector2->z - a3;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint2, 0, a5);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->z * -a3 < 0.0f)
            {
                flag = 1;
                flag2 = 1;
            }
        }
        if (flag3 && flag2)
            vector->z = 0.5f * (hitPoint->z + hitPoint2->z);
        else
        {
            if (flag3)
                vector->z = hitPoint->z - a3;
            if (flag2)
                vector->z = hitPoint2->z + a3;
        }
        return flag;
    }
}
