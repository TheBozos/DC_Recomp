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
    DC_FUNCTION(0x14a680, "MoveCheck__FPfPfPfP13MoveCheckInfoP6CCPolyii", void, MoveCheck, (Pointer<FVector> vector, Pointer<FVector> vector2, Pointer<FVector> vector3, Pointer<MoveCheckInfo> moveCheckInfo, Pointer<CollisionPoly> collisionPoly, int dunMoveCount, int skipAttr))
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
        if (CheckHit(collisionPoly, collision, vector4, q, hitPoint, 0, skipAttr) >= 0)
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
        int hit = CheckHit(collisionPoly, collision, vector4, q, hitPoint, 0, skipAttr);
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
        Float footRoom = 2.0f;
        if (vector2->y > 0.1f)
            footRoom = 0.0f;
        sceVu0CopyVector(vector5, vector4);
        int i;
        for (i = 0; turn(i < 2); i++)
        {
            if (GetFootPoly(vector5, 15.0f, AddressOf(moveCheckFrame, footPoly), hitPoint, collisionPoly, collision, skipAttr))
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
            if (hitPoint->y <= vector4->y + vector2->y - 4.0f - footRoom)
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
        if (!CheckWidth(collisionPoly, collision, vector6, 5.0f, q, skipAttr))
            return;
        vector3->x = q->x;
        vector3->z = q->z;
    }

    // CheckHit(CCPoly *, int, float *, float *, float *, int, int): it calls VectorMaxMin, sceVu0SubVector,
    // sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector.
    DC_FUNCTION(0x149d50, "CheckHit__FP6CCPolyiPfPfPfii", int, CheckHit, (int polys, int pickUpCameraPoly, Pointer<FVector> vector, Pointer<Float> q, Pointer<Float> hitPoint, int nearest, int skipAttr))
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
        Pointer<uint16_t> a(polys);
        int result = -1;
        int flag = 0;
        VectorMaxMin(vector4, vector5, vector, q);
        loadVector(ctx->vu0_vf[10], vector4.address);
        loadVector(ctx->vu0_vf[11], vector5.address);
        int count = 0;
        Float nearest2 = 0;
        for (;;)
        {
            if (count >= pickUpCameraPoly)
                return result;
            loopTurned();
            if (!(int16_t(a[35]) & skipAttr))
            {
                VectorMaxMin2(vector3, vector2, a, a + 8, a + 16);
                if (checkHitFrame->segmentMax.x >= checkHitFrame->polyMin.x && checkHitFrame->segmentMax.y >= checkHitFrame->polyMin.y && checkHitFrame->segmentMax.z >= checkHitFrame->polyMin.z && checkHitFrame->segmentMin.x <= checkHitFrame->polyMax.x && checkHitFrame->segmentMin.y <= checkHitFrame->polyMax.y && checkHitFrame->segmentMin.z <= checkHitFrame->polyMax.z)
                {
                    sceVu0SubVector(delta, vector, a);
                    Float dot = sceVu0InnerProduct(a + 24, delta);
                    sceVu0SubVector(delta, q, a);
                    Float dot2 = sceVu0InnerProduct(a + 24, delta);
                    if ((dot <= 0.0f || dot2 <= 0.0f) && (dot >= 0.0f || dot2 >= 0.0f) && IntersectionPoint_line_poly3(vector, q, a, a + 8, a + 16, a + 24, out))
                    {
                        if (!nearest)
                            break;
                        checkHitFrame->toHit.x = vector->x - out->x;
                        checkHitFrame->toHit.y = vector->y - out->y;
                        checkHitFrame->toHit.z = vector->z - out->z;
                        Float z = checkHitFrame->toHit.z;
                        Float distance = checkHitFrame->toHit.x * checkHitFrame->toHit.x + checkHitFrame->toHit.y * checkHitFrame->toHit.y + z * z;
                        if (!flag)
                        {
                            result = count;
                            nearest2 = distance;
                            sceVu0CopyVector(hitPoint, out);
                        }
                        else if (nearest2 > distance)
                        {
                            result = count;
                            nearest2 = distance;
                            sceVu0CopyVector(hitPoint, out);
                        }
                        flag = 1;
                    }
                }
            }
            count++;
            a += 40;
        }
        result = count;
        sceVu0CopyVector(hitPoint, out);
        return result;
    }

    // CheckHitVertical(CCPoly *, int, float *, float, float *, int): it calls IntersectionPoint_line_poly3.
    DC_FUNCTION(0x14a080, "CheckHitVertical__FP6CCPolyiPffPfi", int, CheckHitVertical, (int n1_Alloc, int pickUpCameraPoly, Pointer<FVector> vector, Float fall, Pointer<Float> out, int skipAttr))
    {
        Frame<0xa0> frame;
        Pointer<FVector> q(frame + 0x90);
        Pointer<uint16_t> a(n1_Alloc);
        int result = -1;
        q->x = vector->x;
        q->y = vector->y + fall;
        q->z = vector->z;
        int count = 0;
        Float nearest = 0;
        for (; turn(count < pickUpCameraPoly); count++, a += 40)
        {
            if (!(int16_t(a[35]) & skipAttr) && IntersectionPoint_line_poly3(vector, q, a, a + 8, a + 16, a + 24, out))
            {
                if (fall <= 0.0f)
                {
                    Float hitY = out[1];
                    if (vector->y > hitY && (result < 0 || (result >= 0 && nearest <= hitY)))
                    {
                        nearest = hitY;
                        result = count;
                    }
                }
                else
                {
                    Float hitY = out[1];
                    if (vector->y < hitY && (result < 0 || (result >= 0 && nearest >= hitY)))
                    {
                        nearest = hitY;
                        result = count;
                    }
                }
            }
        }
        if (result >= 0)
            out[1] = nearest;
        return result;
    }

    // CheckHits(CCPoly *, int, float *, float *, int, int *, float (*)[4], int, int): it calls VectorMaxMin,
    // sceVu0SubVector, sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x14a230, "CheckHits__FP6CCPolyiPfPfiPiPA4_fii", int, CheckHits, (int n1_Alloc, int collision, Pointer<Float> ref, Pointer<Float> q, int maxHits, Pointer<int> hitPolys, Pointer<FMatrix> matrix, int side, int skipAttr))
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
        int count = 0;
        VectorMaxMin(vector3, vector4, ref, q);
        loadVector(ctx->vu0_vf[10], vector3.address);
        loadVector(ctx->vu0_vf[11], vector4.address);
        for (int i = 0; turn(i < collision); i++, a += 40)
        {
            if (!(int16_t(a[35]) & skipAttr))
            {
                VectorMaxMin2(vector2, vector, a, a + 8, a + 16);
                if (checkHitsFrame->lineMax.x >= checkHitsFrame->polyMin.x && checkHitsFrame->lineMax.y >= checkHitsFrame->polyMin.y && checkHitsFrame->lineMax.z >= checkHitsFrame->polyMin.z && checkHitsFrame->lineMin.x <= checkHitsFrame->polyMax.x && checkHitsFrame->lineMin.y <= checkHitsFrame->polyMax.y && checkHitsFrame->lineMin.z <= checkHitsFrame->polyMax.z)
                {
                    sceVu0SubVector(delta, ref, a);
                    Float dot = sceVu0InnerProduct(a + 24, delta);
                    sceVu0SubVector(delta, q, a);
                    Float dot2 = sceVu0InnerProduct(a + 24, delta);
                    if ((dot <= 0.0f || dot2 <= 0.0f) && (dot >= 0.0f || dot2 >= 0.0f) && IntersectionPoint_line_poly3(ref, q, a, a + 8, a + 16, a + 24, out))
                    {
                        if (count >= int(maxHits))
                            break;
                        hitPolys[count] = i;
                        sceVu0CopyVector(matrix.as<FVector>() + count, out);
                        *Pointer<uint32_t>(count * 16 + matrix.address + 12) = DistVector2(ref, out).bits;
                        count++;
                    }
                }
            }
        }
        if (!side)
            return count;
        if (side > 0)
        {
            for (int i = 0; turn(i < count - 1); i++)
            {
                for (int i2 = i + 1; turn(i2 < count); i2++)
                {
                    if (matrix.as<FVector>()[i].w > matrix.as<FVector>()[i2].w)
                    {
                        int earlier = hitPolys[i];
                        hitPolys[i] = hitPolys[i2];
                        hitPolys[i2] = earlier;
                        sceVu0CopyVector(vector5, matrix.as<FVector>() + i);
                        sceVu0CopyVector(matrix.as<FVector>() + i, matrix.as<FVector>() + i2);
                        sceVu0CopyVector(matrix.as<FVector>() + i2, vector5);
                    }
                }
            }
        }
        if (side < 0)
        {
            for (int i = 0; turn(i < count - 1); i++)
            {
                for (int i2 = i + 1; turn(i2 < count); i2++)
                {
                    if (matrix.as<FVector>()[i].w > matrix.as<FVector>()[i2].w)
                    {
                        int earlier = hitPolys[i];
                        hitPolys[i] = hitPolys[i2];
                        hitPolys[i2] = earlier;
                        sceVu0CopyVector(vector5, matrix.as<FVector>() + i);
                        sceVu0CopyVector(matrix.as<FVector>() + i, matrix.as<FVector>() + i2);
                        sceVu0CopyVector(matrix.as<FVector>() + i2, vector5);
                    }
                }
            }
        }
        return count;
    }

    // GetFootPoly(float *, float, CCPoly *, float *, CCPoly *, int, int): it calls sceVu0CopyVector, CheckHits.
    DC_FUNCTION(0x14abb0, "GetFootPoly__FPffP6CCPolyPfP6CCPolyii", int, GetFootPoly, (Pointer<Float> position, Float depth, Pointer<CollisionPoly> collisionPoly, Pointer<Float> footPoint, Pointer<CollisionPoly> n1_Alloc, int pickUpCameraPoly, int arg9))
    {
        Frame<0x550> frame;
        Pointer<GetFootPolyFrame> getFootPolyFrame(frame + 0x0);
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<FVector> vector(frame + 0x110);
        Pointer<FVector> q(frame + 0x120);
        Pointer<FMatrix> matrix(frame + 0x130);
        Pointer<Quad> value2(frame + 0x540);
        sceVu0CopyVector(vector, position);
        sceVu0CopyVector(q, position);
        q->y -= depth;
        getFootPolyFrame.as<StackArgs>()->arg9 = uint64_t(arg9);
        int hits = CheckHits(n1_Alloc, pickUpCameraPoly, vector, q, 32, AddressOf(getFootPolyFrame, hitPolys[0]), matrix, 1, *value);
        getFootPolyFrame->attrs[0] = 0;
        getFootPolyFrame->attrs[1] = 0;
        getFootPolyFrame->attrs[2] = 0;
        *value2 = *Pointer<Quad>(frame + 0x530);
        if (hits > 0)
        {
            copyBlock(collisionPoly, n1_Alloc + getFootPolyFrame->hitPolys[0], 80, 16);
            sceVu0CopyVector(footPoint, matrix);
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
        uint32_t attr = *AddressOf(getFootPolyFrame, attrs[2]).as<uint32_t>();
        uint32_t attrA = *AddressOf(getFootPolyFrame, attrs[4]).as<uint32_t>();
        uint32_t attrB = *AddressOf(getFootPolyFrame, attrs[6]).as<uint32_t>();
        collisionPoly->attr40 = *Pointer<uint32_t>(frame + 0x530);
        collisionPoly->attr44 = attr;
        collisionPoly->word48 = attrA;
        collisionPoly->word4C = attrB;
        return hits > 0;
    }

    // GetEventPoly(float *, float *, CCPoly *, int *, float *, CCPoly *, int, int): it calls sceVu0CopyVector,
    // sceVu0AddVector, CheckHits.
    DC_FUNCTION(0x14ad90, "GetEventPoly__FPfPfP6CCPolyPiPfP6CCPolyii", int, GetEventPoly, (Pointer<Float> pos, Pointer<Float> ray, Pointer<CollisionPoly> collisionPoly, Pointer<int> out, Pointer<Float> hitPos, Pointer<CollisionPoly> n1_Alloc, int pickUpCameraPoly, int arg9))
    {
        Frame<0x350> frame;
        Pointer<GetEventPolyFrame> getEventPolyFrame(frame + 0x0);
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<FVector> vector(frame + 0x120);
        Pointer<FVector> q(frame + 0x130);
        Pointer<FMatrix> matrix(frame + 0x140);
        sceVu0CopyVector(vector, pos);
        sceVu0AddVector(q, pos, ray);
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
            sceVu0CopyVector(hitPos, matrix);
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
        uint32_t attr = *AddressOf(getEventPolyFrame, attrs[2]).as<uint32_t>();
        uint32_t attrA = *AddressOf(getEventPolyFrame, attrs[4]).as<uint32_t>();
        uint32_t attrB = *AddressOf(getEventPolyFrame, attrs[6]).as<uint32_t>();
        collisionPoly->attr40 = *Pointer<uint32_t>(frame + 0x340);
        collisionPoly->attr44 = attr;
        collisionPoly->word48 = attrA;
        collisionPoly->word4C = attrB;
        return getEventPolyFrame->attrs[0];
    }

    // CheckWidth(CCPoly *, int, float *, float, float *, int): it calls sceVu0CopyVector, CheckHit, sceVu0Normalize.
    DC_FUNCTION(0x14af70, "CheckWidth__FP6CCPolyiPffPfi", int, CheckWidth, (int n1_Alloc, int pickUpNearPoly, Pointer<Float> pos, Float radius, Pointer<FVector> vector, int skipAttr))
    {
        Frame<0x100> frame;
        Pointer<FVector> q(frame + 0xb0);
        Pointer<FVector> hitPoint(frame + 0xc0);
        Pointer<FVector> hitPoint2(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> direction(frame + 0xf0);
        int flag = 0;
        Float diagonal = radius / 1.4142135f;
        sceVu0CopyVector(vector2, pos);
        sceVu0CopyVector(vector, pos);
        int flag2 = 0;
        int flag3 = 0;
        q->x = vector2->x + diagonal;
        q->y = vector2->y;
        q->z = vector2->z + diagonal;
        int hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - diagonal;
        q->y = vector2->y;
        q->z = vector2->z - diagonal;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint2, 0, skipAttr);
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
                vector->x = hitPoint->x - diagonal;
                vector->z = hitPoint->z - diagonal;
            }
            if (flag2)
            {
                vector->x = hitPoint2->x + diagonal;
                vector->z = hitPoint2->z + diagonal;
            }
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x + diagonal;
        q->y = vector2->y;
        q->z = vector2->z - diagonal;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - diagonal;
        q->y = vector2->y;
        q->z = vector2->z + diagonal;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint2, 0, skipAttr);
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
                vector->x = hitPoint->x - diagonal;
                vector->z = hitPoint->z + diagonal;
            }
            if (flag2)
            {
                vector->x = hitPoint2->x + diagonal;
                vector->z = hitPoint2->z - diagonal;
            }
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x + radius;
        q->y = vector2->y;
        q->z = vector2->z;
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint, 0, skipAttr);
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
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint2, 0, skipAttr);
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
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint, 0, skipAttr);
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
        hit = CheckHit(n1_Alloc, pickUpNearPoly, vector2, q, hitPoint2, 0, skipAttr);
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
    DC_FUNCTION(0x14b830, "CheckCameraWidth__FP6CCPolyiPffPfi", int, CheckCameraWidth, (int n1_Alloc, int pickUpCameraPoly, Pointer<Float> pos, Float width, Pointer<FVector> vector, int skipAttr))
    {
        Frame<0x100> frame;
        Pointer<FVector> q(frame + 0xb0);
        Pointer<FVector> hitPoint(frame + 0xc0);
        Pointer<FVector> hitPoint2(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> direction(frame + 0xf0);
        int flag = 0;
        Float diagonal = width / 1.4142135f;
        sceVu0CopyVector(vector2, pos);
        sceVu0CopyVector(vector, pos);
        int flag2 = 0;
        int flag3 = 0;
        q->x = vector2->x + diagonal;
        q->y = vector2->y;
        q->z = vector2->z + diagonal;
        int hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f && direction->x * diagonal + direction->z * diagonal < 0.0f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - diagonal;
        q->y = vector2->y;
        q->z = vector2->z - diagonal;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint2, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f && direction->x * -diagonal + direction->z * -diagonal < 0.0f)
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
                vector->x = hitPoint->x - diagonal;
                vector->z = hitPoint->z - diagonal;
            }
            if (flag2)
            {
                vector->x = hitPoint2->x + diagonal;
                vector->z = hitPoint2->z + diagonal;
            }
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x + diagonal;
        q->y = vector2->y;
        q->z = vector2->z - diagonal;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            if (direction->y < 0.5f && direction->y > -0.5f && direction->x * diagonal + direction->z * -diagonal < 0.0f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - diagonal;
        q->y = vector2->y;
        q->z = vector2->z + diagonal;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint2, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->x * -diagonal + direction->z * diagonal < 0.0f)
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
                vector->x = hitPoint->x - diagonal;
                vector->z = hitPoint->z + diagonal;
            }
            if (flag2)
            {
                vector->x = hitPoint2->x + diagonal;
                vector->z = hitPoint2->z - diagonal;
            }
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x + width;
        q->y = vector2->y;
        q->z = vector2->z;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->x * width < 0.0f)
            {
                flag3 = 1;
                flag = 1;
            }
        }
        q->x = vector2->x - width;
        q->y = vector2->y;
        q->z = vector2->z;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint2, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->x * -width < 0.0f)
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
                vector->x = hitPoint->x - width;
            if (flag2)
                vector->x = hitPoint2->x + width;
        }
        sceVu0CopyVector(vector2, vector);
        flag2 = 0;
        flag3 = 0;
        q->x = vector2->x;
        q->y = vector2->y;
        q->z = vector2->z + width;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->z * width < 0.0f)
            {
                flag = 1;
                flag3 = 1;
            }
        }
        q->x = vector2->x;
        q->y = vector2->y;
        q->z = vector2->z - width;
        hit = CheckHit(n1_Alloc, pickUpCameraPoly, vector2, q, hitPoint2, 0, skipAttr);
        if (hit != -1)
        {
            sceVu0Normalize(direction, n1_Alloc + hit * 80 + 48);
            Float y = direction->y;
            if (y < 0.5f && y > -0.5f && direction->z * -width < 0.0f)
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
                vector->z = hitPoint->z - width;
            if (flag2)
                vector->z = hitPoint2->z + width;
        }
        return flag;
    }
}
