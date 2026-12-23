// The town editor's player move (EdMoveChara): its statics and its range left guest RAM for the native world
// (world.h: edMove...).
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

    // void EdMoveChara(): one frame of the player in the town editor: the pad's sticks and buttons move and turn
    // the player (AngleInterpolate, AngleLimit, CheckHit against the ground's polygons, the event polygons), the
    // camera follows (its height, distance and angle; CameraAutoMove), the near villager is found for a talk
    // (EdSearchNearNPC, EdTalkModeInit), the view mode and the map flags; the fishing: the rod's line, float and
    // hook (FishLine..., FishingGetWaterLevel, FishPullHook), the catch's file read in the background, its message
    // and the pad's vibration; the footsteps' sounds by the stride. Its function statics, each with its guard byte,
    // and the range left guest RAM for the native world (world.h: edMove...).
    DC_FUNCTION(0x16a160, "EdMoveChara__Fv", void, EdMoveChara, ())
    {
        Frame<0x7e0> frame;
        Pointer<EdMoveCharaFrame> edMoveCharaFrame(frame + 0x0);
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<FVector> soundPos(frame + 0x140);
        Pointer<FVector> xyz(frame + 0x150);
        Pointer<FVector> vector(frame + 0x160);
        Pointer<FVector> delta(frame + 0x170);
        Pointer<FVector> direction(frame + 0x180);
        Pointer<FVector> xyz2(frame + 0x190);
        Pointer<FVector> direction2(frame + 0x1a0);
        Pointer<FVector3> velocity(frame + 0x1b0);
        Pointer<FVector> position(frame + 0x1c0);
        Pointer<BoxCorners> boxCorners(frame + 0x1d0);
        Pointer<uint8_t> collisionPoly(frame + 0x200);
        Pointer<FVector> vector2(frame + 0x250);
        Pointer<FVector> vector3(frame + 0x260);
        Pointer<FVector> vector4(frame + 0x270);
        Pointer<FVector> vector5(frame + 0x280);
        Pointer<FVector> pos(frame + 0x290);
        Pointer<FVector> ref(frame + 0x2a0);
        Pointer<FVector> vector6(frame + 0x2b0);
        Pointer<FVector> pos2(frame + 0x2c0);
        Pointer<FVector> hitPoint(frame + 0x2d0);
        Pointer<FVector> ref2(frame + 0x2e0);
        Pointer<FVector> q(frame + 0x2f0);
        Pointer<FVector> delta2(frame + 0x300);
        Pointer<FVector> delta3(frame + 0x310);
        Pointer<FVector> q2(frame + 0x320);
        Pointer<FVector> q3(frame + 0x330);
        Pointer<FVector> direction3(frame + 0x340);
        Pointer<FVector> direction4(frame + 0x350);
        Pointer<FVector> scaled(frame + 0x360);
        Pointer<FVector> direction5(frame + 0x370);
        Pointer<FVector> vector7(frame + 0x380);
        Pointer<BoxCorners> boxCorners2(frame + 0x390);
        Pointer<FVector> delta4(frame + 0x3b0);
        Pointer<FVector> delta5(frame + 0x3c0);
        Pointer<FVector> normal(frame + 0x3d0);
        Pointer<FMatrix> hitPoint2(frame + 0x460);
        Pointer<FVector> vector8(frame + 0x660);
        Pointer<FVector> vector9(frame + 0x670);
        Pointer<FVector> vector10(frame + 0x680);
        Pointer<FVector> direction6(frame + 0x690);
        Pointer<FVector> position2(frame + 0x6a0);
        Pointer<FVector> xyz3(frame + 0x6b0);
        Pointer<FVector> position3(frame + 0x6c0);
        Pointer<FVector> xyz4(frame + 0x6d0);
        Pointer<FVector> soundPos2(frame + 0x6e0);
        Pointer<FVector> vector11(frame + 0x6f0);
        Pointer<FVector> pos3(frame + 0x700);
        Pointer<CDataAlloc2> dataAlloc(frame + 0x710);
        Pointer<int> point2(frame + 0x720);
        Pointer<FVector> vector12(frame + 0x730);
        Pointer<FVector> out(frame + 0x740);
        Pointer<FVector> local(frame + 0x750);
        Pointer<FVector> worldPos(frame + 0x760);
        Pointer<FVector> worldPos2(frame + 0x770);
        Pointer<FVector> fishPos(frame + 0x780);
        Pointer<FVector> vector13(frame + 0x790);
        Pointer<FVector> pos4(frame + 0x7a0);
        Pointer<uint32_t> values(frame + 0x7b0);
        Pointer<FVector3> velocity2(frame + 0x7c0);
        World &w = world();
        edMoveCharaInfo().event = -1;
        edMoveCharaInfo().systemEvent = -1;
        Float scale = edMoveCharaInfo().scale;
        Pointer<CCamera> camera = edMoveCharaInfo().camera;
        Pointer<CCamera> viewCamera = edMoveCharaInfo().viewCamera;
        edMoveCharaFrame->eventLock = edMoveCharaInfo().eventLock;
        Pointer<CMainChara> chara = edMoveCharaInfo().chara;
        int inside = edMoveCharaInfo().inside;
        Pointer<CEditGround> ground = edMoveCharaInfo().ground;
        if (edMoveCharaFrame->eventLock)
            w.edKeyLock |= 1;
        else
            w.edKeyLock &= -2;
        chara->vtable->getPositionPtr(chara, soundPos);
        chara->vtable->getRotationPtr(chara, xyz);
        *vector = {0.0f, 0.0f, 0.0f, 0.0f};
        Float angleH = CCamera_GetAngleH(camera);
        Float lXf = GetLXf();
        Float lYf = GetLYf();
        if (edMoveCharaFrame->eventLock || w.edFishState >= 2)
        {
            lYf = 0.0f;
            lXf = 0.0f;
        }
        if (PadOn(128))
        {
            if (w.edDebugMove > 0)
            {
                if (w.edDebugMove > 0)
                {
                    lXf *= 2.0f;
                    lYf *= 2.0f;
                }
                else
                {
                    lXf *= 1.5f;
                    lYf *= 1.5f;
                }
            }
        }
        int motionNo = 0;
        Float motionOverride = -1.0f;
        if (!w.edViewMode)
        {
            Float cosf2 = lXf * cosf(angleH);
            Float x = cosf2 + lYf * sinf(angleH);
            Float cosf3 = lYf * cosf(angleH);
            Float z = cosf3 - lXf * sinf(angleH);
            if (inside)
            {
                vector->x = x;
                vector->z = z;
            }
            else
            {
                vector->x = 1.6f * x;
                vector->z = 1.6f * z;
            }
            if (chara->startEvent)
            {
                sceVu0Normalize(direction, AddressOf(chara, pushDir));
                Float y = direction->y;
                if (y < 0.0f)
                    y = -y;
                direction->y = y;
                vector->x *= y;
                vector->z *= y;
            }
            if (0.0f == lXf && 0.0f == lYf)
                motionNo = 0;
            else
            {
                Float stick = sqrtf(lXf * lXf + lYf * lYf);
                if (stick > 0.85f && !edMoveCharaInfo().modeFlag)
                    motionNo = 1;
                else
                {
                    motionNo = 2;
                    motionOverride = 0.8f * (0.2f + stick);
                    if (motionOverride > 0.85f)
                        motionOverride = 0.85f;
                }
            }
            if (0.0f != x || 0.0f != z)
            {
                Float angle = atan2f(x, z);
                Float turned = AngleInterpolate(edMoveCharaFrame->rotation.y, angle, 0.2f, 0);
                chara->vtable->setRotationXyz(chara, 0.0f, turned, 0.0f);
            }
        }
        else if (inside)
        {
            if (0.0f == lXf)
                lXf = GetRXf();
            chara->vtable->getRotationPtr(chara, xyz2);
            Float y = edMoveCharaFrame->eyeTurn.y - 0.04f * lXf;
            edMoveCharaFrame->eyeTurn.y = y;
            if (y > 3.1415927f)
                edMoveCharaFrame->eyeTurn.y -= 6.2831855f;
            Float y2 = edMoveCharaFrame->eyeTurn.y;
            if (y2 < -3.1415927f)
                edMoveCharaFrame->eyeTurn.y = y2 + 6.2831855f;
            Float y3 = edMoveCharaFrame->eyeTurn.y;
            w.edEyeYaw = y3;
            chara->vtable->setRotationPtr(chara, xyz2);
            Float sinf2 = lYf * sinf(y3);
            Float cosf2 = lYf * cosf(y3);
            vector->x = 0.6f * -sinf2;
            vector->z = 0.6f * -cosf2;
            if (chara->startEvent)
            {
                sceVu0Normalize(direction2, AddressOf(chara, pushDir));
                Float y4 = direction2->y;
                if (y4 < 0.0f)
                    y4 = -y4;
                direction2->y = y4;
                vector->x *= y4;
                vector->z *= y4;
            }
        }
        if (!(w.edKeyLock & 6) && w.edFishState < 2)
        {
            chara->motionNo = motionNo;
            chara->motionFlags = 0;
            chara->motionOverride = -1.0f;
            chara->motionOverride = motionOverride;
        }
        if (PadDown(32) && w.edDebugMove && !edMoveCharaFrame->eventLock && w.edFishState < 2)
        {
            chara->vtable->getVelocityVec(chara, velocity);
            velocity->y = 2.0f;
            chara->vtable->setVelocity(chara, velocity);
        }
        Float nowTime = CCharacter_GetNowTime(chara);
        w.workBuffer->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
        int pickUpPoly = 0;
        if (!inside)
            pickUpPoly = CEditGround_PickUpPoly2(ground, n1_Alloc, soundPos->x, soundPos->y, soundPos->z);
        else
        {
            Float x = soundPos->x;
            boxCorners->maxX = 20.0f + x;
            boxCorners->minX = x - 20.0f;
            Float z = soundPos->z;
            boxCorners->maxZ = 20.0f + z;
            boxCorners->minZ = z - 20.0f;
            Float y = soundPos->y;
            boxCorners->maxY = 1000.0f + y;
            boxCorners->minY = y - 1000.0f;
            for (int partsNum = 0; turn(partsNum < edMoveCharaInfo().partsNum); partsNum++)
            {
                Pointer<CFrame> collisionFrame = CMapObject_GetCollisionFrame(edMoveCharaInfo().parts + (partsNum * 7) * 96);
                if (collisionFrame)
                    pickUpPoly += CFrame_PickUpNearPoly(collisionFrame, n1_Alloc + pickUpPoly * 80, boxCorners);
            }
        }
        int i = pickUpPoly + EdEventPointCpPoly(soundPos, edMoveCharaInfo().eventPoints, edMoveCharaInfo().eventPointsNum, n1_Alloc + pickUpPoly * 80, scale);
        if (edMoveCharaInfo().modeFlag)
            i += FishingPickUpPoly(n1_Alloc + i * 80);
        for (int i2 = 0; turn(i2 < 10); i2++)
        {
            int flag = 0;
            if (EdVillager[i2].on && EdVillager[i2].homeReady)
                flag = 1;
            if (flag & 255)
                i += CNPCharacter_PickUpPoly(EdVillager + i2, soundPos, n1_Alloc + i * 80);
        }
        if (i >= 201)
            printf("cpoly over!!!! %d\n", i);
        chara->vtable->getVelocityVec(chara, AddressOf(edMoveCharaFrame, velocity));
        vector->y = edMoveCharaFrame->velocity.y;
        MoveCheck.from(0x16a9c0)(soundPos, vector, position, AddressOf(chara, startEvent), n1_Alloc, i, 0);
        if (w.edDebugMove >= 2)
        {
            position->x = soundPos->x + vector->x;
            position->z = soundPos->z + vector->z;
        }
        edMoveCharaFrame->eventNo = -1;
        sceVu0CopyVector(vector4, soundPos);
        vector4->y += 0.5f * chara->shopTalkScale;
        vector2->x = 7.5f * sinf(edMoveCharaFrame->rotation.y);
        vector2->y = 0.0f;
        vector2->z = 7.5f * cosf(edMoveCharaFrame->rotation.y);
        edMoveCharaFrame->eventPoly = GetEventPoly(vector4, vector2, collisionPoly, AddressOf(edMoveCharaFrame, eventNo), vector3, n1_Alloc, i, 0);
        sceVu0SubVector(delta, position, soundPos);
        if (position->y < -1000.0f)
            position->y = 1000.0f;
        if (inside && position->y < 0.0f)
        {
            position->y = 0.0f;
            chara->startEvent = 1;
        }
        chara->vtable->setPositionPtr(chara, position);
        Float y = edMoveCharaFrame->velocity.y + -0.1f;
        edMoveCharaFrame->velocity.y = y;
        if (y < -4.0f)
            edMoveCharaFrame->velocity.y = -4.0f;
        chara->vtable->setVelocity(chara, AddressOf(edMoveCharaFrame, velocity));
        if (w.edKeyLock & 2 && (chara->motionState == 3 || w.edViewMode))
            w.edKeyLock &= -3;
        if (chara->startEvent)
        {
            if (edMoveCharaFrame->velocity.y < -1.0f)
            {
                w.edKeyLock |= 2;
                chara->motionNo = 9;
                chara->motionFlags = 6;
                chara->motionOverride = -1.0f;
            }
            *velocity2 = {0.0f, 0.0f, 0.0f};
            chara->vtable->setVelocity(chara, velocity2);
            w.edKeyLock &= -5;
        }
        else
        {
            w.edKeyLock |= 4;
            if (edMoveCharaFrame->velocity.y < -0.5f)
            {
                chara->motionNo = 8;
                chara->motionFlags = 0;
                chara->motionOverride = -1.0f;
            }
        }
        if (!w.edViewMode && !inside)
        {
            CCameraFollow_FollowOn(camera);
            sceVu0CopyVector(vector5, position);
            vector5->x += 7.0f * delta->x;
            vector5->y += 14.0f + (2.0f * delta->y + edMoveReference().y);
            vector5->z += 7.0f * delta->z;
            CCameraFollow_SetFollow(camera, vector5->x, vector5->y, vector5->z);
        }
        else
            EyeCamera(viewCamera, chara, inside);
        if (!edMoveCharaInfo().modeFlag && PadDown(2))
        {
            if (!w.edViewMode)
            {
                CCamera_GetPos(camera, pos);
                CCamera_GetRef(camera, ref);
                CCamera_SetPos(viewCamera, pos);
                CCamera_SetRef(viewCamera, ref);
                w.edViewMode = !w.edViewMode;
                InitEyeCamera(chara);
            }
            else
                w.edViewMode = !w.edViewMode;
        }
        edMoveCharaFrame->onDoor = 0;
        if (chara->word1230 && chara->half1284 == 10)
            edMoveCharaFrame->onDoor = 1;
        edMoveCharaFrame->canMove = 1;
        int canMove = edMoveCharaFrame->canMove;
        int mayJump = canMove;
        if (!w.edViewMode && !inside && w.edDebugMove < 2)
        {
            Float distance2 = Float(1000000);
            Float distVector = distance2;
            CCamera_GetPos(camera, pos2);
            CCamera_GetRef(camera, ref2);
            sceVu0SubVector(delta2, ref2, pos2);
            sceVu0SubVector(q, pos2, delta2);
            sceVu0Normalize(direction5, delta2);
            w.workBuffer->used = 0;
            int n1_Alloc2 = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            Float distance3 = DistVector2(q, ref2);
            Float x = pos2->x;
            boxCorners2->maxX = x + distance3;
            boxCorners2->minX = x - distance3;
            Float z = pos2->z;
            boxCorners2->maxZ = z + distance3;
            boxCorners2->minZ = z - distance3;
            Float y2 = pos2->y;
            boxCorners2->maxY = 100.0f + y2;
            boxCorners2->minY = y2 - 100.0f;
            int pickUpCameraPoly;
            if (edMoveCharaInfo().modeFlag)
                pickUpCameraPoly = CEditGround_PickUpCameraPoly(ground, n1_Alloc2, boxCorners2, 1);
            else
                pickUpCameraPoly = CEditGround_PickUpCameraPoly(ground, n1_Alloc2, boxCorners2, 65535);
            if (CheckCameraWidth(n1_Alloc2, pickUpCameraPoly, pos2, 10.0f, vector7, 0))
            {
                sceVu0SubVector(delta4, ref2, pos2);
                sceVu0SubVector(delta5, ref2, vector7);
                delta5->y = 0.0f;
                delta4->y = 0.0f;
                sceVu0Normalize(delta4, delta4);
                sceVu0Normalize(delta5, delta5);
                sceVu0OuterProduct(normal, delta4, delta5);
                CCameraFollow_AddAngle(camera, 0.5f * normal->y);
                CCameraFollow_SetAngleSoon(camera, atan2f(-delta5->x, -delta5->z));
                if (normal->y > 0.0f)
                    canMove = 0;
                if (normal->y < -0.0f)
                    mayJump = 0;
            }
            edMoveCharaFrame.as<StackArgs>()->arg9 = 0;
            edMoveCharaFrame->hitCount = CheckHits(n1_Alloc2, pickUpCameraPoly, ref2, q, 32, AddressOf(edMoveCharaFrame, hitPolys[0]), hitPoint2, 1, *value);
            sceVu0CopyVector(vector8, pos2);
            direction3->x = delta2->z;
            direction3->y = 0.0f;
            direction3->z = -delta2->x;
            sceVu0Normalize(direction3, direction3);
            sceVu0ScaleVector(scaled, direction3, 100.0f);
            sceVu0AddVector(q2, vector8, scaled);
            int hit = CheckHit(n1_Alloc2, pickUpCameraPoly, vector8, q2, hitPoint, 1, 0);
            if (hit >= 0)
            {
                int direction7 = n1_Alloc2 + hit * 80 + 48;
                sceVu0Normalize(direction7, direction7);
                if (sceVu0InnerProduct(direction3, direction7) <= 0.001f)
                {
                    if (DistVector2(vector8, hitPoint) < 5.0f)
                        canMove = 0;
                }
                else
                    distance2 = DistVector2(vector8, hitPoint);
            }
            direction4->x = -delta2->z;
            direction4->y = 0.0f;
            direction4->z = delta2->x;
            sceVu0Normalize(direction4, direction4);
            sceVu0ScaleVector(scaled, direction4, 100.0f);
            sceVu0AddVector(q3, vector8, scaled);
            int hit2 = CheckHit(n1_Alloc2, pickUpCameraPoly, vector8, q3, hitPoint, 1, 0);
            if (hit2 >= 0)
            {
                int direction7 = n1_Alloc2 + hit2 * 80 + 48;
                sceVu0Normalize(direction7, direction7);
                if (sceVu0InnerProduct(direction4, direction7) <= 0.001f)
                {
                    if (DistVector2(vector8, hitPoint) < 5.0f)
                        mayJump = 0;
                }
                else
                    distVector = DistVector2(vector8, hitPoint);
            }
            if (edMoveCharaFrame->hitCount > 0)
            {
                w.edMoveRange = 80.0f;
                int hitNo = -1;
                for (int hitCount = 0; turn(hitCount < edMoveCharaFrame->hitCount); hitCount++)
                {
                    sceVu0SubVector(delta3, AddressOf(edMoveCharaFrame, hitPoints[hitCount]), pos2);
                    if (sceVu0InnerProduct(delta2, delta3) < 0.0f)
                        break;
                    hitNo = hitCount;
                }
                if (hitNo >= 0)
                {
                    edMoveCharaFrame->canMove = 0;
                    edMoveCharaFrame->hitOffset = hitNo << 2;
                    int hitOffset = edMoveCharaFrame->hitOffset;
                    sceVu0CopyVector(vector9, n1_Alloc2 + *Pointer<uint32_t>(hitOffset + value.address + 992) * 80 + 48);
                    if (sceVu0InnerProduct(direction5, vector9) > 0.0f)
                    {
                        int hitCount = hitNo + 1;
                        if (hitCount < edMoveCharaFrame->hitCount)
                        {
                            edMoveCharaFrame->hitPoint = (hitCount << 4) + value.address + 1120;
                            Float distance = DistVector2(pos2, edMoveCharaFrame->hitPoint);
                            int hitPoint3 = (hitNo << 4) + value.address + 1120;
                            if (distance - DistVector2(pos2, hitPoint3) < 0.0f)
                            {
                                int hitPolys = Pointer<EdMoveCharaFrame>(edMoveCharaFrame->hitOffset + value.address)->hitPolys[1];
                                CameraAutoMove(camera, n1_Alloc2 + hitPolys * 80, edMoveCharaFrame->hitPoint, distance2, distVector);
                            }
                            else
                            {
                                CameraAutoMove(camera, n1_Alloc2 + *Pointer<uint32_t>(hitOffset + value.address + 992) * 80, hitPoint3, distance2, distVector);
                            }
                        }
                        else
                        {
                            int hitPoint3 = (hitNo << 4) + value.address + 1120;
                            CameraAutoMove(camera, n1_Alloc2 + *Pointer<uint32_t>(hitOffset + value.address + 992) * 80, hitPoint3, distance2, distVector);
                            sceVu0CopyVector(vector6, hitPoint3);
                        }
                    }
                }
                else
                {
                    sceVu0CopyVector(vector10, n1_Alloc2 + edMoveCharaFrame->hitPolys[0] * 80 + 48);
                    if (sceVu0InnerProduct(delta2, vector10) < 0.0f)
                    {
                        CameraAutoMove(camera, n1_Alloc2 + edMoveCharaFrame->hitPolys[0] * 80, hitPoint2, distance2, distVector);
                        edMoveCharaFrame->canMove = 0;
                    }
                }
            }
            sceVu0CopyVector(q, pos2);
            q->y += 15.0f;
            int hitVertical = CheckHitVertical(n1_Alloc2, pickUpCameraPoly, q, -100.0f, hitPoint, 0);
            if (hitVertical >= 0)
            {
                sceVu0Normalize(direction6, n1_Alloc2 + hitVertical * 80 + 48);
                Float y3 = edMoveCharaFrame->hitPos.y;
                if (pos2->y - y3 < 18.0f)
                {
                    Float y4 = direction6->y;
                    if (y4 < 0.0f)
                        y4 = -y4;
                    if (y4 > 0.5f)
                    {
                        Float y5 = 18.0f + y3;
                        pos2->y = y5;
                        CCameraFollow_SetHeight(camera, y5 - ref2->y - 0.01f);
                    }
                }
            }
            Float distance = CCameraFollow_GetDistance(camera);
            if ((distance < *camera_near_dist * 0.5f || CCameraFollow_GetHeight(camera) > 60.0f) && !edMoveCharaFrame->onDoor && edMoveCharaFrame->hitCount > 0)
            {
                CCameraFollow_SetDistance(camera, *camera_near_dist);
                CCameraFollow_SetHeight(camera, 10.0f);
                CCameraFollow_SetAngleSoon(camera, CCameraFollow_GetAngle(camera));
                CCameraFollow_AddAngle(camera, 3.14f);
                if (w.mapNo == 35 && pos2->z > 200.0f)
                    CCameraFollow_SetAngleSoon(camera, 3.14f);
                camera->vtable->step(camera, -1);
            }
        }
        if (!w.edViewMode && !inside)
        {
            int flag = 0;
            Float rXf = GetRXf();
            Float rYf = GetRYf();
            if (!w.edDebugCamera)
            {
                if (CCameraFollow_GetHeight(camera) < 30.0f)
                    CCameraFollow_AddHeight(camera, -rYf);
            }
            else
                CCameraFollow_AddHeight(camera, -rYf);
            if (rXf > 0.0f && canMove)
                CCameraFollow_AddAngle(camera, 0.03f * -rXf);
            if (rXf < 0.0f && mayJump)
                CCameraFollow_AddAngle(camera, 0.03f * -rXf);
            if (0.0f == rXf)
            {
                if (canMove && PadOn(8))
                    CCameraFollow_AddAngle(camera, -0.017453292f);
                else if (mayJump && PadOn(4))
                    CCameraFollow_AddAngle(camera, 0.017453292f);
                else
                    flag = 1;
            }
            Float distance = CCameraFollow_GetDistance(camera);
            if (distance > w.edMoveRange)
            {
                Float distance2 = CCameraFollow_GetDistance(camera);
                CCameraFollow_AddDistance(camera, -(distance2 - w.edMoveRange) / 10.0f);
            }
            Float distance2 = CCameraFollow_GetDistance(camera);
            if (distance2 < *camera_near_dist)
            {
                Float distance3 = CCameraFollow_GetDistance(camera);
                CCameraFollow_AddDistance(camera, -(distance3 - *camera_near_dist) / 10.0f);
            }
            if (flag)
            {
                Float turnRate = lXf;
                if (lYf > 0.05f)
                {
                    if (lXf >= 0.0f && lXf < 0.5f)
                        lXf = 0.5f;
                    if (lXf <= 0.0f && lXf > -0.5f)
                        lXf = -0.5f;
                    if (!canMove)
                        lXf = 0.5f;
                    if (!mayJump)
                        lXf = -0.5f;
                }
                Float distance3 = lXf * (DistVector(delta) / 1.6f / 2.0f);
                if (distance3 > 0.1f && canMove)
                {
                    if (turnRate < 0.4f)
                        turnRate = 0.4f;
                    if (turnRate > 1.0f)
                        turnRate = 1.0f;
                    CCameraFollow_AddAngle(camera, 2.0f * (-0.017453292f * turnRate));
                }
                if (distance3 < -0.1f && mayJump)
                {
                    if (turnRate > -0.4f)
                        turnRate = -0.4f;
                    if (turnRate < -1.0f)
                        turnRate = -1.0f;
                    CCameraFollow_AddAngle(camera, 2.0f * (-0.017453292f * turnRate));
                }
            }
            if (edMoveCharaFrame->canMove)
                CCameraFollow_SetDistance(camera, *camera_near_dist);
            if (!w.edDebugCamera)
            {
                if (CCameraFollow_GetHeight(camera) > 60.0f)
                    CCameraFollow_SetHeight(camera, 60.0f);
                Float height = 5.0f;
                if (edMoveCharaFrame->onDoor)
                    height = 35.0f;
                if (CCameraFollow_GetHeight(camera) < height)
                    CCameraFollow_SetHeight(camera, height);
                if (CCameraFollow_GetHeight(camera) > 5.0f)
                {
                    Float height2 = (CCameraFollow_GetHeight(camera) - height) * 0.05f;
                    if (height2 < 0.15f)
                        height2 = 0.15f;
                    if (height2 > 0.5f)
                        height2 = 0.5f;
                    CCameraFollow_AddHeight(camera, -height2);
                }
            }
            else
            {
                if (PadOn(4096))
                    edMoveReference().y += 2.0f;
                if (PadOn(16384))
                    edMoveReference().y -= 2.0f;
            }
            if (!w.edMovePressWaitSet)
            {
                w.edMovePressWait = 0;
                w.edMovePressWaitSet = 1;
            }
            if (PadOn(32) && !w.edDebugMove)
                w.edMovePressWait = 30;
            if (w.edMovePressWait > 0)
            {
                Pointer<Float> rotation(chara->vtable->getRotation(chara));
                Float facing = Float(Double(rotation[1]) - 3.141592653589793);
                int angleCmp = AngleCmp(facing, CCameraFollow_GetAngle(camera), 0.1f);
                if (angleCmp < 0)
                {
                    if (canMove)
                        CCameraFollow_AddAngle(camera, -0.1f);
                    else
                        w.edMovePressWait = 0;
                }
                if (angleCmp > 0)
                {
                    if (mayJump)
                        CCameraFollow_AddAngle(camera, 0.1f);
                    else
                        w.edMovePressWait = 0;
                }
                if (!angleCmp)
                    w.edMovePressWait = 0;
            }
            w.edMovePressWait--;
            if (w.edMovePressWait < 0)
                w.edMovePressWait = 0;
        }
        int edSearchNearNPC = EdSearchNearNPC(chara, EdVillager, 10);
        if (edSearchNearNPC >= 0)
            EdVillager[edSearchNearNPC].word1468 = 1;
        if (!edMoveCharaInfo().modeFlag)
        {
            int started = 0;
            chara->vtable->getPositionPtr(chara, position2);
            chara->vtable->getRotationPtr(chara, xyz3);
            int event = -1;
            int systemEvent = -1;
            edMoveCharaInfo().eventHit = 0;
            if (EdGetEvent(edMoveCharaInfo().eventPoints, edMoveCharaInfo().eventPointsNum, AddressOf(g_EdMoveCharaInfo, eventParam), position2, xyz3, scale))
            {
                if (g_EdMoveCharaInfo->eventParam.kind == 2 && PadDown(64) && (!w.edViewMode || inside))
                {
                    int side = g_EdMoveCharaInfo->eventParam.point->side;
                    int edCheckGetItem = EdCheckGetItem(side);
                    if (!edCheckGetItem)
                    {
                        EdSetMapFlag(g_EdMoveCharaInfo->eventParam.point->mapFlag, 1);
                        int itemCount = -1;
                        if (GetAddAttachItem(g_EdMoveCharaInfo->eventParam.point->side))
                            itemCount = rand() % 3 + 1;
                        EdGetItem(side, g_EdMoveCharaInfo->eventParam.point->param1, itemCount);
                        EdItemGetMes(side, g_EdMoveCharaInfo->eventParam.point->param1, itemCount, 40);
                        EdSetOpenItemBox(AddressOf(g_EdMoveCharaInfo, eventParam.pointPos), AddressOf(g_EdMoveCharaInfo, eventParam.turn));
                        SndSePlay(153, -1, 0);
                    }
                    else
                    {
                        DontGetItemMes(edCheckGetItem);
                        SndSePlay(153, -1, 0);
                    }
                }
                int kind = g_EdMoveCharaInfo->eventParam.kind;
                if (kind == 3)
                {
                    if (g_EdMoveCharaInfo->eventParam.point->side > 0)
                        event = g_EdMoveCharaInfo->eventParam.point->side;
                }
                if (kind == 4 || kind == 5)
                {
                    edEventInfo().exclamationMark = 1;
                    if (PadDown(64) && (inside || !w.edViewMode))
                    {
                        EdInitHashigo(g_EdEventInfo, AddressOf(g_EdMoveCharaInfo, eventParam));
                        systemEvent = 1;
                    }
                }
                started = 1;
                edMoveCharaInfo().eventHit = 1;
            }
            if (edSearchNearNPC >= 10)
                edSearchNearNPC = -1;
            if (!started && (!w.edViewMode || inside) && edSearchNearNPC >= 0 && int(*(EdVillagerInfo + (edSearchNearNPC * 144 + 96)).as<uint32_t>()) > 0 && *(EdVillagerInfo + (edSearchNearNPC * 144 + 100)).as<uint32_t>())
            {
                if (EdTalkModeInit(EdVillager + edSearchNearNPC, -1))
                {
                    event = *(EdVillagerInfo + (edSearchNearNPC * 144 + 96)).as<uint32_t>();
                    started = 1;
                }
            }
            if (!started && PadDown(64) && (!w.edViewMode || inside) && !edMoveCharaFrame->eventLock)
            {
                if (edSearchNearNPC < 0)
                {
                    int eventPoly = edMoveCharaFrame->eventPoly;
                    if (eventPoly > 0)
                    {
                        event = eventPoly;
                        started = 1;
                    }
                }
                else
                {
                    if (EdTalkModeInit(EdVillager + edSearchNearNPC, -1))
                    {
                        event = 256;
                        started = 1;
                    }
                }
            }
            edMoveCharaInfo().event = event;
            edMoveCharaInfo().systemEvent = systemEvent;
            edMoveCharaInfo().started = started;
        }
        Float pull2 = -1.0f;
        Float pull = -1.0f;
        int flag = 0;
        if (!w.edMoveBgmSet)
        {
            w.edMoveBgm = 0;
            w.edMoveBgmSet = 1;
        }
        if (!w.edMoveUnusedSet)
        {
            w.edMoveUnused = 0;
            w.edMoveUnusedSet = 1;
        }
        if (edMoveCharaInfo().modeFlag)
        {
            EdViewModeOff();
            if (!w.edDebugMove)
                CCameraFollow_SetHeight(camera, 40.0f);
            chara->vtable->getPositionPtr(chara, position3);
            chara->vtable->getRotationPtr(chara, xyz4);
            FishLineGetUki(soundPos2);
            int fishingFishStatus = FishingFishStatus(AddressOf(edMoveCharaFrame, fishStatus));
            if (!w.edMoveStateFramesSet)
            {
                w.edMoveStateFrames = 0;
                w.edMoveStateFramesSet = 1;
            }
            if (!w.edMoveFishFramesSet)
            {
                w.edMoveFishFrames = 0;
                w.edMoveFishFramesSet = 1;
            }
            int edFishState = w.edFishState;
            if (uint32_t(edFishState) < 13)
            {
                jumpTable();
                switch (edFishState)
                {
                case 0:
                    w.edFishState = 1;
                    FishingInitFishStatus();
                    FishingAngleFish(-1);
                    w.edMoveFishFrames = 0;
                    w.edMoveStateFrames = 0;
                    break;
                case 1:
                    if (w.edMoveStateFrames >= 121)
                        EdFishingWalkHelpMes(FishingGetEsaItemNo());
                    FishingAngleFish(-1);
                    if (EdPadDown(64, 65535))
                    {
                        w.edFishState = 2;
                        w.edMoveStateFrames = 0;
                    }
                    if (EdPadDown(32, 65535))
                    {
                        edMoveCharaInfo().event = 133;
                        edMoveCharaInfo().systemEvent = -1;
                        edMoveCharaInfo().started = 1;
                        chara->motionNo = 0;
                        chara->motionFlags = 0;
                        chara->motionOverride = -1.0f;
                    }
                    if (EdPadDown(128, 65535))
                    {
                        edMoveCharaInfo().event = 134;
                        edMoveCharaInfo().systemEvent = -1;
                        edMoveCharaInfo().started = 1;
                        chara->motionNo = 0;
                        chara->motionFlags = 0;
                        chara->motionOverride = -1.0f;
                    }
                    pull2 = 1.0f;
                    break;
                case 2:
                    chara->motionNo = 4;
                    chara->motionFlags = 6;
                    chara->motionOverride = -1.0f;
                    w.edFishState = 3;
                    w.edMoveStateFrames = 0;
                    break;
                case 3:
                    w.edKeyLock = 1;
                    if (w.edMoveStateFrames == 90)
                        SndSePlay3(400, soundPos, -1.0f, -1.0f);
                    if (chara->motionState == 3)
                    {
                        chara->motionNo = 5;
                        chara->motionFlags = 0;
                        chara->motionOverride = -1.0f;
                        w.edFishState = 4;
                        w.edMoveStateFrames = 0;
                        w.edMoveFishFrames = 0;
                    }
                    break;
                case 4:
                {
                    EdFishingAngleHelpMEs(FishingGetEsaItemNo());
                    w.edKeyLock = 1;
                    if (w.edMoveFishFrames < 600)
                    {
                        chara->motionNo = 5;
                        chara->motionFlags = 0;
                        chara->motionOverride = -1.0f;
                    }
                    else if (w.edMoveFishFrames < 1200)
                    {
                        chara->motionNo = 14;
                        chara->motionFlags = 0;
                        chara->motionOverride = -1.0f;
                    }
                    else
                    {
                        if (w.edMoveFishFrames == 1200)
                        {
                            chara->motionNo = 15;
                            chara->motionFlags = 6;
                            chara->motionOverride = -1.0f;
                        }
                        if (w.edMoveFishFrames >= 1251 && chara->motionState == 3)
                        {
                            chara->motionNo = 5;
                            chara->motionFlags = 4;
                            chara->motionOverride = -1.0f;
                            w.edMoveFishFrames = 0;
                        }
                    }
                    Float lXf2 = -CGamePad_GetLXf(GamePad);
                    Float y2 = edMoveCharaFrame->cameraTurn.y;
                    edMoveCharaFrame->cameraTurn.y = AngleInterpolate(y2, y2 + 0.1f * lXf2, 0.01f, 0);
                    chara->vtable->setRotationPtr(chara, xyz4);
                    if (0.0f != lXf2)
                    {
                        w.edMoveFishFrames = 0;
                        chara->motionNo = 13;
                        chara->motionFlags = 0;
                        chara->motionOverride = -1.0f;
                    }
                    if (!EdPadDown(64, 65535) && (w.edMoveStateFrames < 31 || !FishingCheckUkiHook()))
                    {
                        if (fishingFishStatus == 7)
                            w.edFishState = 6;
                        if (fishingFishStatus == 8)
                            w.edFishState = 7;
                    }
                    else
                    {
                        w.edFishState = 5;
                        chara->motionNo = 7;
                        chara->motionFlags = 6;
                        chara->motionOverride = -1.0f;
                        w.edMoveStateFrames = 0;
                    }
                    w.edMoveFishFrames++;
                    flag = 1;
                    break;
                }
                case 5:
                {
                    if (w.edMoveStateFrames == 40)
                    {
                        FishLineGetHook(vector11);
                        Float fishingGetWaterLevel = 5.0f + FishingGetWaterLevel();
                        if (edMoveCharaFrame->hookPos.y < fishingGetWaterLevel)
                            SndSePlay3(402, soundPos2, -1.0f, -1.0f);
                    }
                    if (chara->motionState == 3)
                    {
                        chara->motionNo = 0;
                        chara->motionFlags = 0;
                        chara->motionOverride = -1.0f;
                        w.edFishState = 1;
                        w.edMoveFishFrames = 0;
                    }
                    if (w.edMoveStateFrames >= 31)
                        pull2 = 0.02f * Float(w.edMoveStateFrames - 30);
                    if (pull2 > 1.0f)
                        pull2 = 1.0f;
                    break;
                }
                case 6:
                {
                    EdFishingAngleHelpMEs(FishingGetEsaItemNo());
                    if (fishingFishStatus == 8)
                        w.edFishState = 7;
                    else if (fishingFishStatus != 7)
                    {
                        w.edFishState = 4;
                        w.edMoveStateFrames = 0;
                        w.edMoveFishFrames = 0;
                    }
                    if (EdPadDown(64, 65535))
                    {
                        w.edFishState = 9;
                        chara->motionNo = 6;
                        chara->motionFlags = 6;
                        chara->motionOverride = -1.0f;
                        w.edMoveStateFrames = 0;
                        SndSePlay3(402, soundPos2, -1.0f, -1.0f);
                        if (rand() % 100 < 20)
                        {
                            EdFishingLostEsaMes();
                            FishingDeleteEsa();
                        }
                    }
                    Float fishPull = -0.15f * Float(rand()) / 2.1474836e+09f;
                    if (fishPull < -0.1f)
                    {
                        FishLineGetUki(pos3);
                        edMoveCharaFrame->floatPos.y = FishingGetWaterLevel();
                        CGamePad_SetVibration(GamePad, 1, 80, 2);
                        EffectHamon(EdEffectGroup, pos3, 10.0f);
                    }
                    FishPullHook(fishPull);
                    flag = 1;
                    break;
                }
                case 7:
                    EdFishingAngleHelpMEs(FishingGetEsaItemNo());
                    if (FishingFishStatus(0) != 8)
                    {
                        w.edFishState = 4;
                        w.edMoveFishFrames = 0;
                        if (rand() % 100 < 30)
                        {
                            EdFishingLostEsaMes();
                            FishingDeleteEsa();
                        }
                        w.edMoveStateFrames = 0;
                    }
                    else
                    {
                        if (EdPadDown(64, 65535))
                        {
                            SndSePlay3(400, soundPos, -1.0f, -1.0f);
                            w.edFishState = 10;
                            chara->motionNo = 12;
                            chara->motionFlags = 2;
                            chara->motionOverride = -1.0f;
                            FishingBattleFish(edMoveCharaFrame->fishStatus);
                            int fishFileName = GetFishFileName(FishingFishKind(edMoveCharaFrame->fishStatus));
                            if (fishFileName)
                            {
                                StartReadBG();
                                LoadFileBG(fishFileName, w.readBuffer, 0);
                            }
                            w.edMoveStateFrames = 0;
                        }
                        Float fishPull = -(0.1f + 0.05f * Float(rand()) / 2.1474836e+09f);
                        if (fishPull < -0.12f)
                            CGamePad_SetVibration(GamePad, 1, 100, 10);
                        FishPullHook(fishPull);
                        flag = 1;
                    }
                    break;
                case 8:
                    w.edFishState = 11;
                    chara->motionNo = 10;
                    chara->motionFlags = 6;
                    chara->motionOverride = -1.0f;
                    w.edFishMsgCount = 0;
                    flag = 1;
                    w.edMoveBgm = SndGetBgmVol();
                    SndBgmFadeOut(60, 0);
                    break;
                case 9:
                {
                    if (chara->motionState == 3)
                    {
                        w.edFishState = 1;
                        chara->motionNo = 0;
                        chara->motionFlags = 0;
                        chara->motionOverride = -1.0f;
                        FishingAngleFish(edMoveCharaFrame->fishStatus);
                        FishingInitFishStatus();
                        w.edMoveFishFrames = 0;
                    }
                    if (w.edMoveStateFrames >= 41)
                        pull2 = 0.02f * Float(w.edMoveStateFrames - 40);
                    if (pull2 > 1.0f)
                        pull2 = 1.0f;
                    break;
                }
                case 10:
                    FishingDeleteEsa();
                    if (w.edMoveStateFrames >= 121 && !ReadBGSync())
                    {
                        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
                        int data = 0;
                        CDataAlloc2_1_construct2(dataAlloc, -1);
                        if (readBGFile)
                        {
                            data = readBGFile->data;
                            int used = edVillagerBuffer().used;
                            dataAlloc->base = edVillagerBuffer().base + (used << 4);
                            dataAlloc->size = edVillagerBuffer().size - used;
                            dataAlloc->used = 0;
                        }
                        w.edFishState = 8;
                        chara->motionNo = 6;
                        chara->motionFlags = 6;
                        chara->motionOverride = -1.0f;
                        FishingBattleToAngleFish(data, dataAlloc);
                        SndSePlay(403, -1, 0);
                    }
                    CGamePad_SetVibration(GamePad, 1, rand() % 40 + 80, 10);
                    flag = 1;
                    break;
                case 11:
                    CCameraFollow_SetAngle(camera, AngleLimit(edMoveCharaFrame->cameraTurn.y));
                    CCameraFollow_SetHeight(camera, 10.0f);
                    CCameraFollow_SetDistance(camera, 40.0f);
                    camera->vtable->step(camera, -1);
                    if (chara->motionNo == 10)
                    {
                        if (chara->motionState == 3)
                        {
                            chara->motionNo = 8;
                            chara->motionFlags = 0;
                            chara->motionOverride = -1.0f;
                            SndSPSePlay(47, -1);
                        }
                    }
                    else
                    {
                        switch (w.edFishMsgCount)
                        {
                        case 0:
                        {
                            int fishingGetAngleFishSize = FishingGetAngleFishSize(AddressOf(edMoveCharaFrame, fishSize), AddressOf(edMoveCharaFrame, fishFp));
                            if (fishingGetAngleFishSize < 0)
                                w.edFishMsgCount = 2;
                            else
                            {
                                if (fishingGetAngleFishSize == 5 || fishingGetAngleFishSize == 17)
                                {
                                    Pointer<CSaveData> saveData = w.saveDataPtr;
                                    Field(CSaveData, mardanCatches, saveData.address)++;
                                    SetFishMardanGarayanNum(1);
                                }
                                CSaveData_AddFishingPoint(w.saveDataPtr, edMoveCharaFrame->fishFp);
                                CSaveData_SetFishingRank(w.saveDataPtr, fishingGetAngleFishSize, Float(edMoveCharaFrame->fishSize));
                                w.edFishMsgCount++;
                                editMes1().textVars[0] = GetFishMsgNo(fishingGetAngleFishSize);
                                editMes1().numbers[0] = edMoveCharaFrame->fishSize;
                                editMes1().numbers[1] = edMoveCharaFrame->fishFp;
                                editMes1().numbers[2] = w.saveDataPtr->fishingPoints;
                                editMes1().tailOn = 0;
                                editMes1().anchorMode = 1;
                                ClsMes_MakeMesWin(EditMes1, 2000);
                                editMes1().anchorMode = 1;
                                ClsMes_AutoSet(EditMes1, point2);
                            }
                            break;
                        }
                        case 1:
                            if (EdMenuLoop(EditMes1))
                            {
                                editMes1().anchorMode = 1;
                                w.edFishMsgCount++;
                            }
                            break;
                        case 2:
                            SndBgmFadeIn(60, w.edMoveBgm, 0);
                            chara->motionNo = 0;
                            chara->motionFlags = 0;
                            chara->motionOverride = -1.0f;
                            w.edFishState = 12;
                            chara->motionNo = 9;
                            chara->motionFlags = 6;
                            chara->motionOverride = -1.0f;
                            w.edMoveStateFrames = 0;
                            break;
                        }
                    }
                    pull = 1.0f;
                    break;
                default:
                    CCameraFollow_SetAngle(camera, AngleLimit(edMoveCharaFrame->cameraTurn.y));
                    CCameraFollow_SetHeight(camera, 10.0f);
                    CCameraFollow_SetDistance(camera, 30.0f);
                    camera->vtable->step(camera, -1);
                    if (w.edMoveStateFrames == 120)
                    {
                        FishingDeleteAngleFish();
                        SndSePlay(404, -1, 0);
                    }
                    if (chara->motionState == 3)
                    {
                        chara->motionNo = 0;
                        chara->motionFlags = 0;
                        chara->motionOverride = -1.0f;
                        w.edFishState = 0;
                        FishingDeleteAngleFish();
                        FishingAngleFish(-1);
                        FishingInitFishStatus();
                    }
                    pull2 = 1.0f;
                    pull = 1.0f;
                    break;
                }
            }
            if (flag)
            {
                FishLineGetUki(vector12);
                sceVu0AddVector(vector12, vector12, soundPos);
                sceVu0ScaleVector(vector12, vector12, 0.5f);
                CCameraFollow_SetFollow(camera, vector12->x, vector12->y, vector12->z);
            }
            w.edMoveStateFrames++;
        }
        else
            w.edFishState = 0;
        chara->vtable->step(chara);
        if (!w.edViewMode)
            chara->vtable->shadowStep(chara);
        if (!w.edViewMode)
            chara->vtable->clothStep(chara, 0);
        if (w.edViewMode)
        {
            chara->motionNo = 0;
            chara->motionFlags = 0;
            chara->motionOverride = -1.0f;
        }
        if (edMoveCharaInfo().modeFlag)
        {
            chara->vtable->getPositionPtr(chara, out);
            if (chara->rootFrame)
            {
                *local = {0.0f, 0.0f, 0.0f, 1.0f};
                Pointer<CFrame> frame2 = CFrame_SearchFrame(chara->rootFrame, "sao");
                if (frame2)
                    CFrame_GetWorldPosition(frame2, out, local);
                Pointer<CFrame> frame3 = CFrame_SearchFrame(chara->rootFrame, "uki");
                if (frame3)
                    CFrame_GetWorldPosition(frame3, worldPos2, local);
                Pointer<CFrame> frame4 = CFrame_SearchFrame(chara->rootFrame, "hari");
                if (frame4)
                    CFrame_GetWorldPosition(frame4, worldPos, local);
                Pointer<CFrame> frame5 = CFrame_SearchFrame(chara->rootFrame, "maru_uki");
                if (frame5)
                    frame5->attr.drawFlags = 2;
                Pointer<CFrame> frame6 = CFrame_SearchFrame(chara->rootFrame, "turibari");
                if (frame6)
                    frame6->attr.drawFlags = 2;
                FishLineSetUki(worldPos2, pull2);
                FishLineSetHook(worldPos, pull);
            }
            Pointer<CFish> fishingGetBattleFish = FishingGetBattleFish();
            if (fishingGetBattleFish)
            {
                CFish_GetPosition(fishingGetBattleFish, fishPos);
                FishLineSetHook(fishPos, 1.0f);
            }
            FishLineGetUki(vector13);
            FishLineStep(out, out);
            FishingStepFish();
            FishLineGetUki(pos4);
            Float fishingGetWaterLevel = FishingGetWaterLevel();
            Float y2 = pos4->y;
            if (y2 < fishingGetWaterLevel)
            {
                Float y3 = edMoveCharaFrame->floatPos2.y;
                if (y3 >= fishingGetWaterLevel)
                {
                    Float rise = y2 - y3;
                    if (rise < 0.0f)
                        rise = -rise;
                    if (rise > 0.8f)
                    {
                        SndSePlay3(401, pos4, -1.0f, -1.0f);
                        pos4->y = FishingGetWaterLevel();
                        EffectHamon(EdEffectGroup, pos4, 15.0f);
                        EffectHamon(EdEffectGroup, pos4, 20.0f);
                        EffectHamon(EdEffectGroup, pos4, 25.0f);
                        EffectHamon(EdEffectGroup, pos4, 30.0f);
                    }
                }
            }
            Float y3 = pos4->y;
            if (y3 > fishingGetWaterLevel)
            {
                Float y4 = edMoveCharaFrame->floatPos2.y;
                if (y4 <= fishingGetWaterLevel)
                {
                    Float rise = y3 - y4;
                    if (rise < 0.0f)
                        rise = -rise;
                    if (rise > 0.1f)
                    {
                        pos4->y = FishingGetWaterLevel();
                        EffectHamon(EdEffectGroup, pos4, 10.0f);
                        EffectHamon(EdEffectGroup, pos4, 15.0f);
                        EffectHamon(EdEffectGroup, pos4, 20.0f);
                    }
                }
            }
        }
        EdStepOpenItemBox();
        Float motionFrame = chara->motion.state.time;
        CCharacter_FootSoundEnable(chara, chara->startEvent);
        CCharacter_SetFootSoundID(chara, chara->townFootSound);
        if (w.edViewMode && inside && chara->startEvent)
        {
            if (!w.edMoveStrideSet)
            {
                w.edMoveStride = 0.0f;
                w.edMoveStrideSet = 1;
            }
            Float edMoveStride = w.edMoveStride;
            vector->y = 0.0f;
            Float distance = DistVector(vector);
            Float edMoveStride2 = w.edMoveStride + distance;
            w.edMoveStride = edMoveStride2;
            if (edMoveStride2 > 10.0f && edMoveStride <= 10.0f)
                SndPlayFootSound(chara->townFootSound, 1, soundPos);
            if (w.edMoveStride > 20.0f && edMoveStride <= 20.0f)
                SndPlayFootSound(chara->townFootSound, 0, soundPos);
            if (w.edMoveStride > 20.0f)
                w.edMoveStride = 0.0f;
        }
        sceVu0CopyVector(AddressOf(chara, tintColors[0]), AddressOf(w.editMapList, charaAmbient[0]));
        sceVu0CopyVector(AddressOf(chara, tintColors[4]), AddressOf(w.editMapList, charaAmbient[1]));
        chara->tintTarget = -1;
        chara->lightDim = 0;
        setAll(values, {0, 0, 0, 0});
        if (chara->word1230)
        {
            int surface = chara->half1284;
            if (surface != 4 && surface != 3)
            {
                if (surface == 2)
                    chara->lightDim = 1;
            }
            else
                chara->tintTarget = surface - 3;
        }
        edMoveCharaInfo().motionTimeA = nowTime;
        edMoveCharaInfo().motionTimeB = motionFrame;
    }

    // void EdMoveCharaInit(): the move's words cleared: the view mode (edViewMode), the key lock, the fishing's state
    // and its message count.
    DC_FUNCTION(0x169fd0, "EdMoveCharaInit__Fv", void, EdMoveCharaInit, ())
    {
        World &w = world();
        w.edViewMode = 0;
        w.edKeyLock = 0;
        w.edFishState = 0;
        w.edFishMsgCount = 0;
    }

    // void EdViewModeOff(): the view mode off (edViewMode).
    DC_FUNCTION(0x169d80, "EdViewModeOff__Fv", void, EdViewModeOff, ())
    {
        world().edViewMode = 0;
    }

    // int EdCheckViewMode(): the view mode (edViewMode).
    DC_FUNCTION(0x16a120, "EdCheckViewMode__Fv", int, EdCheckViewMode, ())
    {
        return world().edViewMode;
    }

    // void EdMoveVillager(VILLAGER_INFO *): the town's villagers moved (their sequences, collisions and events).
    DC_FUNCTION(0x186ef0, "EdMoveVillager__FP13VILLAGER_INFO", void, EdMoveVillager, (Pointer<VillagerInfo> villagerInfo))
    {
        Frame<0x1d0> frame;
        Pointer<FVector> position(frame + 0xa0);
        Pointer<FVector> rot(frame + 0xb0);
        Pointer<FVector> position2(frame + 0xc0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<int> values(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0x110);
        Pointer<FVector> position3(frame + 0x140);
        Pointer<FVector> vector3(frame + 0x150);
        Pointer<BoxCorners> boxCorners(frame + 0x160);
        Pointer<uint16_t> collisionPoly(frame + 0x180);
        World &w = world();
        Pointer<CEditGround> word0C = w.edExchangeInfo.ground;
        Pointer<CCharacter> chara = w.edExchangeInfo.chara;
        Pointer<CCamera> camera = w.edExchangeInfo.talkCamera;
        for (int i = 0; turn(i < 10); i++)
        {
            EdVillager[i].shown = 0;
            if (villagerInfo[i].placed)
            {
                sceVu0CopyVector(position, AddressOf(villagerInfo + i, pos));
                sceVu0CopyVector(rot, AddressOf(villagerInfo + i, rot));
                if (villagerInfo[i].partsNo < 0 || EdVillager[i].homeReady)
                {
                    if (villagerInfo[i].partsNo >= 0 && !villagerInfo[i].walks)
                    {
                        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, villagerInfo[i].partsNo));
                        if (!partsInfo->inUse || !partsInfo->pieces[villagerInfo[i].partsEntry].got)
                            continue;
                        EdVillager[i].shown = 1;
                        sceVu0CopyVector(position, AddressOf(villagerInfo + i, pos));
                        sceVu0CopyVector(rot, AddressOf(villagerInfo + i, rot));
                    }
                    else
                    {
                        EdVillager[i].shown = 1;
                        sceVu0CopyVector(position, AddressOf(villagerInfo + i, pos));
                        sceVu0CopyVector(rot, AddressOf(villagerInfo + i, rot));
                    }
                    if (!villagerInfo[i].walks)
                    {
                        CCharacter_SetPosition((EdVillager + i).as<CCharacter>(), position);
                        CCharacter_SetRotation3((EdVillager + i).as<CCharacter>(), rot->x, rot->y, rot->z);
                    }
                    else
                    {
                        chara->vtable->getPositionPtr(chara, position2);
                        Pointer<CNPCharacter> nPCharacter = EdVillager + i;
                        sceVu0CopyVector(vector, AddressOf(nPCharacter, position));
                        Float distance = DistVector2(position2, vector);
                        EdVillager[i].seqOn = 1;
                        if (distance < 20.0f)
                        {
                            EdVillager[i].seqOn = 0;
                            EdVillager[i].motionNo = 0;
                            EdVillager[i].motionFlags = 0;
                            EdVillager[i].motionOverride = -1.0f;
                        }
                        EdSetVillagerNextPos(nPCharacter, villagerInfo + i, word0C);
                    }
                }
            }
        }
        GetNearVill(camera, chara, EdVillager, values, vector2);
        for (int i = 0; turn(i < 2); i++)
        {
            Float reach = asFloat(values[i + 12]);
            if (reach < 0.0f)
                break;
            if (reach < 150.0f)
                EdVillager[values[i]].shown = 1;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            Pointer<CNPCharacter> nPCharacter = EdVillager + i;
            CNPCharacter_Step(nPCharacter);
            CNPCharacter_ShadowStep(nPCharacter);
            CCharacter_ClothStep(nPCharacter, 0);
            if (EdVillager[i].talkVariants)
            {
                sceVu0CopyVector(position3, AddressOf(nPCharacter, position));
                Float alt = CEditGround_GetAlt(word0C, position3->x, position3->y, position3->z);
                CCharacter_SetPosition3(nPCharacter, position3->x, alt, position3->z);
                CCharacter_FootSoundEnable(nPCharacter, 0);
                if (CNPCharacter_CheckDraw(nPCharacter))
                {
                    CCharacter_FootSoundEnable(nPCharacter, 1);
                    w.workBuffer->used = 0;
                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    int collision = CEditGround_PickUpEditAreaPoly(word0C, n1_Alloc, position3->x, position3->y, position3->z);
                    Pointer<CMapParts> parts = CEditGround_GetParts(word0C, position3->x, position3->y, position3->z);
                    if (parts)
                    {
                        Float x = position3->x;
                        boxCorners->maxX = 20.0f + x;
                        boxCorners->minX = x - 20.0f;
                        Float z = position3->z;
                        boxCorners->maxZ = 20.0f + z;
                        boxCorners->minZ = z - 20.0f;
                        boxCorners->maxY = 1000.0f;
                        boxCorners->minY = -1000.0f;
                        Pointer<CFrame> collisionFrame = CMapObject_GetCollisionFrame(parts);
                        if (collisionFrame)
                            collision += CFrame_PickUpNearPoly(collisionFrame, n1_Alloc + collision * 80, boxCorners);
                    }
                    if (collision > 0)
                    {
                        position3->y += 30.0f;
                        if (GetFootPoly(position3, 1000.0f, collisionPoly, vector3, n1_Alloc, collision, 0))
                        {
                            alt = vector3->y;
                            CCharacter_SetFootSoundID(nPCharacter, int16_t(collisionPoly[33]));
                        }
                    }
                    position3->y = alt;
                    CCharacter_SetPosition(nPCharacter, position3);
                }
            }
        }
    }

    // void EdDrawCharacter(CCharacter *, int, int, CNPCharacter *, int *, int, ED_EVENT_POINT *, int): the town's
    // characters drawn.
    DC_FUNCTION(0x1725f0, "EdDrawCharacter__FP10CCharacteriiP12CNPCharacterPiiP13ED_EVENT_INFO", void, EdDrawCharacter, (Pointer<CCharacter> character2, int drawFlags, int npcCount, Pointer<CNPCharacter> nPCharacter, Pointer<int> npcDrawFlags, int shadow, Pointer<EdEventInfo> edEventInfo2))
    {
        Frame<0x1d0> frame;
        Pointer<FMatrix> light(frame + 0xd0);
        Pointer<FMatrix> light2(frame + 0x110);
        Pointer<FMatrix> color(frame + 0x150);
        Pointer<FMatrix> matrix(frame + 0x190);
        int draw = drawFlags;
        int anyShadow = shadow;
        if (*EdDebugCharaDrawOff)
            draw = 0;
        if (edEventInfo2)
        {
            anyShadow = 0;
            draw = 3;
            if (!edEventInfo2->npcDraw)
                draw = 2;
            if (!edEventInfo2->npcDrawShadow)
                draw = draw & -3;
            else
                anyShadow = 1;
            if (npcDrawFlags)
            {
                for (int i = 0; turn(i < npcCount); i++)
                {
                    if (!edEventInfo2->npcDrawOf[i])
                        npcDrawFlags[i] = 0;
                    if (!edEventInfo2->npcDrawShadowOf[i])
                        npcDrawFlags[i] &= -3;
                    else
                        anyShadow |= 1;
                }
            }
            for (int i = 0; turn(i < npcCount && npcDrawFlags); i++)
            {
                if (CNPCharacter_CheckDraw(nPCharacter + i) && edEventInfo2->npcDrawBefore[i] && npcDrawFlags[i] & 1)
                {
                    if ((nPCharacter[i].on && nPCharacter[i].homeReady) & 255)
                    {
                        npcDrawFlags[i] = 0;
                        CTextureManager_ReloadTexture(TexManager, 0, nPCharacter[i].textureGroup);
                        CCharacter_TextureAnime(nPCharacter + i, nPCharacter[i].textureGroup);
                        (nPCharacter + i).as<CCharacter>()->vtable->draw(nPCharacter + i);
                    }
                }
            }
        }
        if (anyShadow)
        {
            MGGetPLight(light, color);
            sceVu0CopyMatrix(light2, light);
            sceVu0CopyMatrix(matrix, color);
            EdLimitShadowLight(light2, 3.0f);
            MGSetPLight(light2, color);
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "shadow_buff", -1);
            MGBeginDrawShadow(int(texture->tex0));
            if (draw & 2)
                character2->vtable->drawShadow(character2);
            for (int i = 0; turn(i < npcCount && npcDrawFlags); i++)
            {
                if (npcDrawFlags[i] & 2)
                {
                    int flag = 0;
                    if (nPCharacter[i].on && nPCharacter[i].homeReady)
                        flag = 1;
                    if (flag & 255)
                        nPCharacter[i].vtable->drawShadow(nPCharacter + i);
                }
            }
            MGEndDrawShadow(52);
            MGSetPLight(light, color);
        }
        if (draw & 1)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 8);
            CCharacter_TextureAnime(character2, 8);
            character2->vtable->draw(character2);
        }
        for (int i = 0; i < npcCount; i++)
        {
            if (!npcDrawFlags)
                return;
            loopTurned();
            if (CNPCharacter_CheckDraw(nPCharacter + i) && npcDrawFlags[i] & 1)
            {
                if ((nPCharacter[i].on && nPCharacter[i].homeReady) & 255)
                {
                    CTextureManager_ReloadTexture(TexManager, 0, nPCharacter[i].textureGroup);
                    CCharacter_TextureAnime(nPCharacter + i, nPCharacter[i].textureGroup);
                    (nPCharacter + i).as<CCharacter>()->vtable->draw(nPCharacter + i);
                }
            }
        }
    }

    // int EdSearchNearNPC(CCharacter *, CNPCharacter *, int): the villager nearest the player (to talk to).
    DC_FUNCTION(0x198cc0, "EdSearchNearNPC__FP10CCharacterP12CNPCharacteri", int, EdSearchNearNPC, (Pointer<CCharacter> object, Pointer<CNPCharacter> nPCharacter, int npcCount))
    {
        Frame<0x100> frame;
        Pointer<FVector> delta(frame + 0xb0);
        Pointer<FVector> xyz(frame + 0xc0);
        Pointer<FVector> xyz2(frame + 0xd0);
        Pointer<FVector> position(frame + 0xe0);
        Pointer<FVector> position2(frame + 0xf0);
        int result = -1;
        Float nearest = 0.0f;
        object->vtable->getRotationPtr(object, xyz);
        for (int i = 0; turn(i < npcCount); i++)
        {
            if (nPCharacter[i].talkInfo >= 0)
            {
                if ((nPCharacter[i].on && nPCharacter[i].homeReady) & 255)
                {
                    nPCharacter[i].word1468 = 0;
                    object->vtable->getPositionPtr(object, position);
                    nPCharacter[i].vtable->getPositionPtr(nPCharacter + i, position2);
                    Float y = position->y - position2->y;
                    if (y < 0.0f)
                        y = -y;
                    if (y <= object->shopTalkScale)
                    {
                        position2->y = 0.0f;
                        position->y = 0.0f;
                        Float distance = DistVector2(position, position2);
                        if (distance <= 5.0f + 1.2f * nPCharacter[i].bodyRadius)
                        {
                            CObject_GetDir(object, nPCharacter + i, delta);
                            atan2f(delta->x, delta->z);
                            CObject_GetDir(nPCharacter + i, object, delta);
                            Float angle = atan2f(delta->x, delta->z);
                            nPCharacter[i].vtable->getRotationPtr(nPCharacter + i, xyz2);
                            if (!AngleCmp(angle, xyz2->y, 1.570796f) || edEventInfo().villagerInfo[nPCharacter[i].talkInfo * 36 + 27] || nPCharacter[i].talkVariants)
                            {
                                if (result < 0)
                                {
                                    nearest = distance;
                                    result = i;
                                }
                                else if (distance < nearest)
                                {
                                    nearest = distance;
                                    result = i;
                                }
                            }
                        }
                    }
                }
            }
        }
        return result;
    }

    // int GetNearVill(CCamera *, CCharacter *, CNPCharacter *, int *, float *): the villager nearest the camera's view.
    DC_FUNCTION(0x186cf0, "GetNearVill__FP7CCameraP10CCharacterP12CNPCharacterPiPf", void, GetNearVill, (Pointer<CCamera> camera2, Pointer<CCharacter> character2, Pointer<CNPCharacter> nPCharacter, Pointer<int> values, Pointer<Float> distances))
    {
        Frame<0xb0> frame;
        Pointer<FVector> position(frame + 0x60);
        Pointer<FVector> dir(frame + 0x70);
        Pointer<FVector> delta(frame + 0x80);
        Pointer<FVector> pos(frame + 0x90);
        Pointer<FVector> position2(frame + 0xa0);
        character2->vtable->getPositionPtr(character2, position);
        CCamera_GetDir(camera2, dir);
        CCamera_GetPos(camera2, pos);
        for (int i = 0; turn(i < 10); i++)
        {
            values[i] = i;
            distances[i] = -1.0f;
            if (nPCharacter[i].shown)
            {
                nPCharacter[i].shown = 0;
                nPCharacter[i].vtable->getPositionPtr(nPCharacter + i, position2);
                sceVu0SubVector(delta, position2, pos);
                if (sceVu0InnerProduct(delta, dir) > 0.0f)
                    distances[i] = DistVector2(position, position2);
            }
        }
        for (int i = 0; turn(i < 9); i++)
        {
            for (int i2 = i + 1; turn(i2 < 10); i2++)
            {
                Float later = distances[i2];
                if (later >= 0.0f)
                {
                    Float earlier = distances[i];
                    if (earlier > later || earlier < 0.0f)
                    {
                        int villager = values[i];
                        values[i] = values[i2];
                        values[i2] = villager;
                        later = distances[i];
                        distances[i] = distances[i2];
                        distances[i2] = later;
                    }
                }
            }
        }
    }

    // int EdEventNPCStep(): the villagers' frame during an event.
    DC_FUNCTION(0x1987d0, "EdEventNPCStep__Fv", void, EdEventNPCStep, ())
    {
        Frame<0x50> frame;
        Pointer<FVector3> velocity(frame + 0x40);
        Pointer<CCharacter> player = edEventInfo().player;
        int clothWind = player->clothWind;
        if (!edEventInfo().npcStop)
        {
            *velocity = {0.0f, 0.0f, 0.0f};
            player->vtable->setVelocity(player, velocity);
            player = edEventInfo().player;
            player->vtable->step(player);
            player = edEventInfo().player;
            player->vtable->shadowStep(player);
        }
        for (int villagerCount = 0; turn(villagerCount < edEventInfo().villagerCount); villagerCount++)
        {
            edEventInfo().villagers[villagerCount].clothWind = clothWind;
            if (!g_EdEventInfo->npcStopOf[villagerCount])
            {
                edEventInfo().villagers[villagerCount].seqOn = 0;
                Pointer<CNPCharacter> villagers = edEventInfo().villagers;
                villagers[villagerCount].vtable->step(villagers + villagerCount);
                villagers = edEventInfo().villagers;
                villagers[villagerCount].vtable->shadowStep(villagers + villagerCount);
            }
        }
        if (!edEventInfo().npcStop)
        {
            player = edEventInfo().player;
            player->vtable->clothStep(player, 0);
        }
        for (int villagerCount = 0; turn(villagerCount < edEventInfo().villagerCount); villagerCount++)
        {
            edEventInfo().villagers[villagerCount].clothWind = clothWind;
            if (!g_EdEventInfo->npcStopOf[villagerCount])
            {
                Pointer<CNPCharacter> villagers = edEventInfo().villagers;
                villagers[villagerCount].vtable->clothStep(villagers + villagerCount, 0);
            }
        }
    }

    // EdMoveVillagerSubMap(VILLAGER_INFO *): it calls CCharacter::SetPosition, CCharacter::SetRotation, GetNearVill,
    // CNPCharacter::Step, CNPCharacter::ShadowStep, CCharacter::ClothStep.
    DC_FUNCTION(0x1874b0, "EdMoveVillagerSubMap__FP13VILLAGER_INFO", void, EdMoveVillagerSubMap, (Pointer<VillagerInfo> villagerInfo))
    {
        Frame<0xf0> frame;
        Pointer<int> values(frame + 0x90);
        Pointer<FVector> vector(frame + 0xc0);
        World &w = world();
        Pointer<CCharacter> chara = w.edExchangeInfo.chara;
        Pointer<CCamera> camera = w.edExchangeInfo.talkCamera;
        for (int i = 0; turn(i < 10); i++)
        {
            if (EdVillager[i].talkInfo >= 0)
            {
                EdVillager[i].shown = 0;
                Pointer<VillagerInfo> villagerInfo2 = villagerInfo + i;
                CCharacter_SetPosition((EdVillager + i).as<CCharacter>(), AddressOf(villagerInfo2, pos));
                CCharacter_SetRotation((EdVillager + i).as<CCharacter>(), AddressOf(villagerInfo2, rot));
                if (EdVillager[i].rootFrame)
                    EdVillager[i].shown = 1;
            }
        }
        GetNearVill(camera, chara, EdVillager, values, vector);
        for (int i = 0; turn(i < 2); i++)
        {
            Float reach = asFloat(values[i + 12]);
            if (reach < 0.0f)
                break;
            if (reach < 150.0f)
                EdVillager[values[i]].shown = 1;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            if (EdVillager[i].talkInfo < 0)
                EdVillager[i].shown = 1;
            Pointer<CNPCharacter> nPCharacter = EdVillager + i;
            CNPCharacter_Step(nPCharacter);
            CNPCharacter_ShadowStep(nPCharacter);
            CCharacter_ClothStep(nPCharacter, 0);
        }
    }

    // EdInitCameraParam(CCameraFollow *): it calls CCameraFollow::SetDistance, CCameraFollow::SetHeight.
    DC_FUNCTION(0x169f80, "EdInitCameraParam__FP13CCameraFollow", void, EdInitCameraParam, (Pointer<CCameraFollow> cameraFollow))
    {
        if (!cameraFollow)
            return;
        CCameraFollow_SetDistance(cameraFollow, *camera_near_dist);
        CCameraFollow_SetHeight(cameraFollow, 5.0f);
    }
}
