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
        Pointer<FVector> vector(frame + 0x140);
        Pointer<FVector> vector2(frame + 0x160);
        Pointer<FVector> vector3(frame + 0x170);
        Pointer<FVector> vector4(frame + 0x180);
        Pointer<FVector> vector5(frame + 0x1a0);
        Pointer<FVector3> vector32(frame + 0x1b0);
        Pointer<FVector> vector6(frame + 0x1c0);
        Pointer<BoxCorners> boxCorners(frame + 0x1d0);
        Pointer<uint8_t> bytes(frame + 0x200);
        Pointer<FVector> vector7(frame + 0x250);
        Pointer<FVector> vector8(frame + 0x260);
        Pointer<FVector> vector9(frame + 0x270);
        Pointer<FVector> vector10(frame + 0x280);
        Pointer<FVector> vector11(frame + 0x290);
        Pointer<FVector> vector12(frame + 0x2a0);
        Pointer<FVector> vector13(frame + 0x2b0);
        Pointer<FVector> vector14(frame + 0x2c0);
        Pointer<FVector> vector15(frame + 0x2d0);
        Pointer<FVector> vector16(frame + 0x2e0);
        Pointer<FVector> vector17(frame + 0x2f0);
        Pointer<FVector> vector18(frame + 0x300);
        Pointer<FVector> vector19(frame + 0x310);
        Pointer<FVector> vector20(frame + 0x320);
        Pointer<FVector> vector21(frame + 0x330);
        Pointer<FVector> vector22(frame + 0x340);
        Pointer<FVector> vector23(frame + 0x350);
        Pointer<FVector> vector24(frame + 0x360);
        Pointer<FVector> vector25(frame + 0x370);
        Pointer<FVector> vector26(frame + 0x380);
        Pointer<BoxCorners> boxCorners2(frame + 0x390);
        Pointer<FVector> vector27(frame + 0x3b0);
        Pointer<FVector> vector28(frame + 0x3c0);
        Pointer<FVector> vector29(frame + 0x3d0);
        Pointer<FMatrix> matrix(frame + 0x460);
        Pointer<FVector> vector30(frame + 0x660);
        Pointer<FVector> vector31(frame + 0x670);
        Pointer<FVector> vector33(frame + 0x680);
        Pointer<FVector> vector34(frame + 0x690);
        Pointer<FVector> vector35(frame + 0x6a0);
        Pointer<FVector> vector36(frame + 0x6b0);
        Pointer<uint8_t> bytes2(frame + 0x6c0);
        Pointer<FVector> vector37(frame + 0x6e0);
        Pointer<FVector> vector38(frame + 0x6f0);
        Pointer<FVector> vector39(frame + 0x700);
        Pointer<CDataAlloc2> dataAlloc2(frame + 0x710);
        Pointer<int> value2(frame + 0x720);
        Pointer<FVector> vector40(frame + 0x730);
        Pointer<FVector> vector41(frame + 0x740);
        Pointer<FVector> vector42(frame + 0x750);
        Pointer<FVector> vector43(frame + 0x760);
        Pointer<FVector> vector44(frame + 0x770);
        Pointer<FVector> vector45(frame + 0x780);
        Pointer<FVector> vector46(frame + 0x790);
        Pointer<FVector> vector47(frame + 0x7a0);
        Pointer<uint32_t> values(frame + 0x7b0);
        Pointer<FVector3> vector310(frame + 0x7c0);
        World &w = world();
        edMoveCharaInfo().event = -1;
        edMoveCharaInfo().systemEvent = -1;
        Float scale = edMoveCharaInfo().scale;
        Pointer<decomp::CCamera> camera2 = edMoveCharaInfo().camera;
        int viewCamera = edMoveCharaInfo().viewCamera;
        edMoveCharaFrame->eventLock = edMoveCharaInfo().eventLock;
        Pointer<CMainChara> chara2 = edMoveCharaInfo().chara;
        int inside = edMoveCharaInfo().inside;
        int ground = edMoveCharaInfo().ground;
        if (edMoveCharaFrame->eventLock)
            w.edKeyLock |= 1;
        else
            w.edKeyLock &= -2;
        callAt<void>(chara2->chara.vtable->getPositionPtr, chara2, vector);
        callAt<void>(chara2->chara.vtable->getRotationPtr, chara2, frame + 0x150);
        copyBytes(vector2, 0x266ea0, 16);
        Float angleH = CCamera_GetAngleH(camera2);
        Float lXf = GetLXf();
        Float lYf = GetLYf();
        if (edMoveCharaFrame->eventLock || w.edFishState >= 2)
        {
            lYf = 0.0f;
            lXf = 0.0f;
        }
        if (PadOn(128))
        {
            int edDebugMove = w.edDebugMove;
            if (edDebugMove > 0)
            {
                if (edDebugMove > 0)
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
        int n = 0;
        Float f2 = -1.0f;
        if (!w.edViewMode)
        {
            Float f3 = lXf * cosf(angleH);
            Float f4 = f3 + lYf * sinf(angleH);
            Float f5 = lYf * cosf(angleH);
            Float f6 = f5 - lXf * sinf(angleH);
            if (inside)
            {
                vector2->x = f4;
                vector2->z = f6;
            }
            else
            {
                vector2->x = 1.6f * f4;
                vector2->z = 1.6f * f6;
            }
            if (chara2->word11D0)
            {
                sceVu0Normalize(vector4, AddressOf(chara2, gap11D4[60]));
                Float y4 = vector4->y;
                if (y4 < 0.0f)
                    y4 = -y4;
                vector4->y = y4;
                vector2->x *= y4;
                vector2->z *= y4;
            }
            if (0.0f == lXf && 0.0f == lYf)
                n = 0;
            else
            {
                Float sqrtf2 = sqrtf(lXf * lXf + lYf * lYf);
                if (sqrtf2 > 0.85f && !edMoveCharaInfo().modeFlag)
                    n = 1;
                else
                {
                    n = 2;
                    f2 = 0.8f * (0.2f + sqrtf2);
                    if (f2 > 0.85f)
                        f2 = 0.85f;
                }
            }
            if (0.0f != f4 || 0.0f != f6)
            {
                Float atan2f2 = atan2f(f4, f6);
                Float angleInterpolate = AngleInterpolate(edMoveCharaFrame->rotation.y, atan2f2, 0.2f, 0);
                callAt<void>(chara2->chara.vtable->setRotationXyz, chara2, Float(0.0f), Float(angleInterpolate), Float(0.0f));
            }
        }
        else if (inside)
        {
            if (0.0f == lXf)
                lXf = GetRXf();
            callAt<void>(chara2->chara.vtable->getRotationPtr, chara2, frame + 0x190);
            Float f3 = edMoveCharaFrame->eyeTurn.y - 0.04f * lXf;
            edMoveCharaFrame->eyeTurn.y = f3;
            if (f3 > 3.1415927f)
                edMoveCharaFrame->eyeTurn.y -= 6.2831855f;
            Float y4 = edMoveCharaFrame->eyeTurn.y;
            if (y4 < -3.1415927f)
                edMoveCharaFrame->eyeTurn.y = y4 + 6.2831855f;
            Float y5 = edMoveCharaFrame->eyeTurn.y;
            w.edEyeYaw = y5;
            callAt<void>(chara2->chara.vtable->setRotationPtr, chara2, frame + 0x190);
            Float f4 = lYf * sinf(y5);
            Float f5 = lYf * cosf(y5);
            vector2->x = 0.6f * -f4;
            vector2->z = 0.6f * -f5;
            if (chara2->word11D0)
            {
                sceVu0Normalize(vector5, AddressOf(chara2, gap11D4[60]));
                Float y6 = vector5->y;
                if (y6 < 0.0f)
                    y6 = -y6;
                vector5->y = y6;
                vector2->x *= y6;
                vector2->z *= y6;
            }
        }
        if (!(w.edKeyLock & 6) && w.edFishState < 2)
        {
            chara2->chara.motionNo = n;
            chara2->chara.motionFlags = 0;
            chara2->chara.motionOverride = -1.0f;
            chara2->chara.motionOverride = f2;
        }
        if (PadDown(32) && w.edDebugMove && !edMoveCharaFrame->eventLock && w.edFishState < 2)
        {
            callAt<void>(chara2->chara.vtable->getVelocityVec, chara2, vector32);
            vector32->y = 2.0f;
            callAt<void>(chara2->chara.vtable->setVelocity, chara2, vector32);
        }
        Float nowTime = CCharacter_GetNowTime(chara2);
        w.workBuffer->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
        int pickUpPoly2 = 0;
        if (!inside)
            pickUpPoly2 = CEditGround_PickUpPoly2(ground, n1_Alloc, vector->x, vector->y, vector->z);
        else
        {
            Float x4 = vector->x;
            boxCorners->maxX = 20.0f + x4;
            boxCorners->minX = x4 - 20.0f;
            Float z = vector->z;
            boxCorners->maxZ = 20.0f + z;
            boxCorners->minZ = z - 20.0f;
            Float y4 = vector->y;
            boxCorners->maxY = 1000.0f + y4;
            boxCorners->minY = y4 - 1000.0f;
            for (int i = 0; turn(i < edMoveCharaInfo().partsNum); i++)
            {
                int n2 = i * 7;
                int collisionFrame = CMapObject_GetCollisionFrame(edMoveCharaInfo().parts + n2 * 96);
                if (collisionFrame)
                    pickUpPoly2 += CFrame_PickUpNearPoly(collisionFrame, n1_Alloc + pickUpPoly2 * 80, boxCorners);
            }
        }
        int i = pickUpPoly2 + EdEventPointCpPoly(vector, edMoveCharaInfo().eventPoints, edMoveCharaInfo().eventPointsNum, n1_Alloc + pickUpPoly2 * 80, scale);
        if (edMoveCharaInfo().modeFlag)
            i += FishingPickUpPoly(n1_Alloc + i * 80);
        for (int i2 = 0; turn(i2 < 10); i2++)
        {
            int n2 = 0;
            if (EdVillager[i2].on && EdVillager[i2].homeReady)
                n2 = 1;
            if (n2 & 255)
                i += CNPCharacter_PickUpPoly(EdVillager + i2, vector, n1_Alloc + i * 80);
        }
        if (i >= 201)
            printf(0x29a1e0 /* "cpoly over!!!! %d\n" */, i);
        callAt<void>(chara2->chara.vtable->getVelocityVec, chara2, frame + 0x1f0);
        vector2->y = edMoveCharaFrame->velocity.y;
        MoveCheck.from(0x16a9c0)(vector, vector2, vector6, AddressOf(chara2, word11D0), n1_Alloc, i, 0);
        if (w.edDebugMove >= 2)
        {
            vector6->x = vector->x + vector2->x;
            vector6->z = vector->z + vector2->z;
        }
        edMoveCharaFrame->eventNo = -1;
        sceVu0CopyVector(vector9, vector);
        vector9->y += 0.5f * chara2->chara.shopTalkScale;
        vector7->x = 7.5f * sinf(edMoveCharaFrame->rotation.y);
        vector7->y = 0.0f;
        vector7->z = 7.5f * cosf(edMoveCharaFrame->rotation.y);
        edMoveCharaFrame->eventPoly = GetEventPoly(vector9, vector7, bytes, AddressOf(edMoveCharaFrame, eventNo), vector8, n1_Alloc, i, 0);
        sceVu0SubVector(vector3, vector6, vector);
        if (vector6->y < -1000.0f)
            vector6->y = 1000.0f;
        if (inside && vector6->y < 0.0f)
        {
            vector6->y = 0.0f;
            chara2->word11D0 = 1;
        }
        callAt<void>(chara2->chara.vtable->setPositionPtr, chara2, vector6, vector);
        Float f3 = edMoveCharaFrame->velocity.y + -0.1f;
        edMoveCharaFrame->velocity.y = f3;
        if (f3 < -4.0f)
            edMoveCharaFrame->velocity.y = -4.0f;
        callAt<void>(chara2->chara.vtable->setVelocity, chara2, frame + 0x1f0);
        if (w.edKeyLock & 2 && (chara2->chara.motionState == 3 || w.edViewMode))
            w.edKeyLock &= -3;
        if (chara2->word11D0)
        {
            if (edMoveCharaFrame->velocity.y < -1.0f)
            {
                w.edKeyLock |= 2;
                chara2->chara.motionNo = 9;
                chara2->chara.motionFlags = 6;
                chara2->chara.motionOverride = -1.0f;
            }
            *vector310 = {0.0f, 0.0f, 0.0f};
            callAt<void>(chara2->chara.vtable->setVelocity, chara2, vector310);
            w.edKeyLock &= -5;
        }
        else
        {
            w.edKeyLock |= 4;
            if (edMoveCharaFrame->velocity.y < -0.5f)
            {
                chara2->chara.motionNo = 8;
                chara2->chara.motionFlags = 0;
                chara2->chara.motionOverride = -1.0f;
            }
        }
        if (!w.edViewMode && !inside)
        {
            CCameraFollow_FollowOn(camera2);
            sceVu0CopyVector(vector10, vector6);
            vector10->x += 7.0f * vector3->x;
            vector10->y += 14.0f + (2.0f * vector3->y + edMoveReference().y);
            vector10->z += 7.0f * vector3->z;
            CCameraFollow_SetFollow(camera2, vector10->x, vector10->y, vector10->z);
        }
        else
            EyeCamera(viewCamera, chara2, inside);
        if (!edMoveCharaInfo().modeFlag && PadDown(2))
        {
            int edViewMode = w.edViewMode;
            if (!edViewMode)
            {
                CCamera_GetPos(camera2, vector11);
                CCamera_GetRef(camera2, vector12);
                CCamera_SetPos(viewCamera, vector11);
                CCamera_SetRef(viewCamera, vector12);
                w.edViewMode = !w.edViewMode;
                InitEyeCamera(chara2);
            }
            else
                w.edViewMode = !edViewMode;
        }
        edMoveCharaFrame->onDoor = 0;
        if (chara2->word1230 && chara2->half1284 == 10)
            edMoveCharaFrame->onDoor = 1;
        edMoveCharaFrame->canMove = 1;
        int canMove = edMoveCharaFrame->canMove;
        int n2 = canMove;
        if (!w.edViewMode && !inside && w.edDebugMove < 2)
        {
            Float distVector2 = Float(1000000);
            Float distVector22 = distVector2;
            CCamera_GetPos(camera2, vector14);
            CCamera_GetRef(camera2, vector16);
            sceVu0SubVector(vector18, vector16, vector14);
            sceVu0SubVector(vector17, vector14, vector18);
            sceVu0Normalize(vector25, vector18);
            w.workBuffer->used = 0;
            int n1_Alloc2 = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            Float distVector23 = DistVector2(vector17, vector16);
            Float x4 = vector14->x;
            boxCorners2->maxX = x4 + distVector23;
            boxCorners2->minX = x4 - distVector23;
            Float z = vector14->z;
            boxCorners2->maxZ = z + distVector23;
            boxCorners2->minZ = z - distVector23;
            Float y4 = vector14->y;
            boxCorners2->maxY = 100.0f + y4;
            boxCorners2->minY = y4 - 100.0f;
            int pickUpCameraPoly;
            if (edMoveCharaInfo().modeFlag)
                pickUpCameraPoly = CEditGround_PickUpCameraPoly(ground, n1_Alloc2, boxCorners2, 1);
            else
                pickUpCameraPoly = CEditGround_PickUpCameraPoly(ground, n1_Alloc2, boxCorners2, 65535);
            int n3 = pickUpCameraPoly;
            if (CheckCameraWidth(n1_Alloc2, n3, vector14, 10.0f, vector26, 0))
            {
                sceVu0SubVector(vector27, vector16, vector14);
                sceVu0SubVector(vector28, vector16, vector26);
                vector28->y = 0.0f;
                vector27->y = 0.0f;
                sceVu0Normalize(vector27, vector27);
                sceVu0Normalize(vector28, vector28);
                sceVu0OuterProduct(vector29, vector27, vector28);
                CCameraFollow_AddAngle(camera2, 0.5f * vector29->y);
                CCameraFollow_SetAngleSoon(camera2, atan2f(-vector28->x, -vector28->z));
                Float y5 = vector29->y;
                if (y5 > 0.0f)
                    canMove = 0;
                if (y5 < -0.0f)
                    n2 = 0;
            }
            edMoveCharaFrame.as<StackArgs>()->arg9 = 0;
            edMoveCharaFrame->hitCount = CheckHits(n1_Alloc2, n3, vector16, vector17, 32, AddressOf(edMoveCharaFrame, hitPolys[0]), matrix, 1, *value);
            sceVu0CopyVector(vector30, vector14);
            vector22->x = vector18->z;
            vector22->y = 0.0f;
            vector22->z = -vector18->x;
            sceVu0Normalize(vector22, vector22);
            sceVu0ScaleVector(vector24, vector22, 100.0f);
            sceVu0AddVector(vector20, vector30, vector24);
            int hit = CheckHit(n1_Alloc2, n3, vector30, vector20, vector15, 1, 0);
            if (hit >= 0)
            {
                int n4 = n1_Alloc2 + hit * 80 + 48;
                sceVu0Normalize(n4, n4);
                if (sceVu0InnerProduct(vector22, n4) <= 0.001f)
                {
                    if (DistVector2(vector30, vector15) < 5.0f)
                        canMove = 0;
                }
                else
                    distVector2 = DistVector2(vector30, vector15);
            }
            vector23->x = -vector18->z;
            vector23->y = 0.0f;
            vector23->z = vector18->x;
            sceVu0Normalize(vector23, vector23);
            sceVu0ScaleVector(vector24, vector23, 100.0f);
            sceVu0AddVector(vector21, vector30, vector24);
            int hit2 = CheckHit(n1_Alloc2, n3, vector30, vector21, vector15, 1, 0);
            if (hit2 >= 0)
            {
                int n4 = n1_Alloc2 + hit2 * 80 + 48;
                sceVu0Normalize(n4, n4);
                if (sceVu0InnerProduct(vector23, n4) <= 0.001f)
                {
                    if (DistVector2(vector30, vector15) < 5.0f)
                        n2 = 0;
                }
                else
                    distVector22 = DistVector2(vector30, vector15);
            }
            if (edMoveCharaFrame->hitCount > 0)
            {
                w.edMoveRange = 80.0f;
                int n4 = -1;
                for (int i2 = 0; turn(i2 < edMoveCharaFrame->hitCount); i2++)
                {
                    sceVu0SubVector(vector19, (i2 << 4) + value.address + 1120, vector14);
                    if (sceVu0InnerProduct(vector18, vector19) < 0.0f)
                        break;
                    n4 = i2;
                }
                if (n4 >= 0)
                {
                    edMoveCharaFrame->canMove = 0;
                    edMoveCharaFrame->hitOffset = n4 << 2;
                    int n5 = edMoveCharaFrame->hitOffset + value.address + 992;
                    int n6 = *Pointer<uint32_t>(n5);
                    sceVu0CopyVector(vector31, n1_Alloc2 + n6 * 80 + 48);
                    if (sceVu0InnerProduct(vector25, vector31) > 0.0f)
                    {
                        int n7 = n4 + 1;
                        if (n7 < edMoveCharaFrame->hitCount)
                        {
                            edMoveCharaFrame->hitPoint = (n7 << 4) + value.address + 1120;
                            Float distVector24 = DistVector2(vector14, edMoveCharaFrame->hitPoint);
                            int n8 = (n4 << 4) + value.address + 1120;
                            if (distVector24 - DistVector2(vector14, n8) < 0.0f)
                            {
                                int hitPolys = Pointer<EdMoveCharaFrame>(edMoveCharaFrame->hitOffset + value.address)->hitPolys[1];
                                CameraAutoMove(camera2, n1_Alloc2 + hitPolys * 80, edMoveCharaFrame->hitPoint, distVector2, distVector22);
                            }
                            else
                            {
                                int n9 = *Pointer<uint32_t>(n5);
                                CameraAutoMove(camera2, n1_Alloc2 + n9 * 80, n8, distVector2, distVector22);
                            }
                        }
                        else
                        {
                            int n8 = *Pointer<uint32_t>(n5);
                            int n9 = (n4 << 4) + value.address + 1120;
                            CameraAutoMove(camera2, n1_Alloc2 + n8 * 80, n9, distVector2, distVector22);
                            sceVu0CopyVector(vector13, n9);
                        }
                    }
                }
                else
                {
                    int hitPolys = edMoveCharaFrame->hitPolys[0];
                    sceVu0CopyVector(vector33, n1_Alloc2 + hitPolys * 80 + 48);
                    if (sceVu0InnerProduct(vector18, vector33) < 0.0f)
                    {
                        int hitPolys2 = edMoveCharaFrame->hitPolys[0];
                        CameraAutoMove(camera2, n1_Alloc2 + hitPolys2 * 80, matrix, distVector2, distVector22);
                        edMoveCharaFrame->canMove = 0;
                    }
                }
            }
            sceVu0CopyVector(vector17, vector14);
            vector17->y += 15.0f;
            int hitVertical = CheckHitVertical(n1_Alloc2, n3, vector17, -100.0f, vector15, 0);
            if (hitVertical >= 0)
            {
                sceVu0Normalize(vector34, n1_Alloc2 + hitVertical * 80 + 48);
                Float y5 = edMoveCharaFrame->hitPos.y;
                if (vector14->y - y5 < 18.0f)
                {
                    Float y6 = vector34->y;
                    if (y6 < 0.0f)
                        y6 = -y6;
                    if (y6 > 0.5f)
                    {
                        Float f4 = 18.0f + y5;
                        vector14->y = f4;
                        CCameraFollow_SetHeight(camera2, f4 - vector16->y - 0.01f);
                    }
                }
            }
            Float distance = CCameraFollow_GetDistance(camera2);
            if ((distance < asFloat(*camera_near_dist) * 0.5f || CCameraFollow_GetHeight(camera2) > 60.0f) && !edMoveCharaFrame->onDoor && edMoveCharaFrame->hitCount > 0)
            {
                CCameraFollow_SetDistance(camera2, asFloat(*camera_near_dist));
                CCameraFollow_SetHeight(camera2, 10.0f);
                CCameraFollow_SetAngleSoon(camera2, CCameraFollow_GetAngle(camera2));
                CCameraFollow_AddAngle(camera2, 3.14f);
                if (w.mapNo == 35 && vector14->z > 200.0f)
                    CCameraFollow_SetAngleSoon(camera2, 3.14f);
                callAt<void>(camera2->vtable->step, camera2, -1, Float(3.14f));
            }
        }
        if (!w.edViewMode && !inside)
        {
            int n3 = 0;
            Float rXf = GetRXf();
            Float rYf = GetRYf();
            if (!w.edDebugCamera)
            {
                if (CCameraFollow_GetHeight(camera2) < 30.0f)
                    CCameraFollow_AddHeight(camera2, -rYf);
            }
            else
                CCameraFollow_AddHeight(camera2, -rYf);
            if (rXf > 0.0f && canMove)
                CCameraFollow_AddAngle(camera2, 0.03f * -rXf);
            if (rXf < 0.0f && n2)
                CCameraFollow_AddAngle(camera2, 0.03f * -rXf);
            if (0.0f == rXf)
            {
                if (canMove && PadOn(8))
                    CCameraFollow_AddAngle(camera2, -0.017453292f);
                else if (n2 && PadOn(4))
                    CCameraFollow_AddAngle(camera2, 0.017453292f);
                else
                    n3 = 1;
            }
            Float distance = CCameraFollow_GetDistance(camera2);
            if (distance > w.edMoveRange)
            {
                Float distance2 = CCameraFollow_GetDistance(camera2);
                CCameraFollow_AddDistance(camera2, -(distance2 - w.edMoveRange) / 10.0f);
            }
            Float distance2 = CCameraFollow_GetDistance(camera2);
            if (distance2 < asFloat(*camera_near_dist))
            {
                Float distance3 = CCameraFollow_GetDistance(camera2);
                CCameraFollow_AddDistance(camera2, -(distance3 - asFloat(*camera_near_dist)) / 10.0f);
            }
            if (n3)
            {
                Float f4 = lXf;
                if (lYf > 0.05f)
                {
                    if (lXf >= 0.0f && lXf < 0.5f)
                        lXf = 0.5f;
                    if (lXf <= 0.0f && lXf > -0.5f)
                        lXf = -0.5f;
                    if (!canMove)
                        lXf = 0.5f;
                    if (!n2)
                        lXf = -0.5f;
                }
                Float f5 = lXf * (DistVector(vector3) / 1.6f / 2.0f);
                if (f5 > 0.1f && canMove)
                {
                    if (f4 < 0.4f)
                        f4 = 0.4f;
                    if (f4 > 1.0f)
                        f4 = 1.0f;
                    CCameraFollow_AddAngle(camera2, 2.0f * (-0.017453292f * f4));
                }
                if (f5 < -0.1f && n2)
                {
                    if (f4 > -0.4f)
                        f4 = -0.4f;
                    if (f4 < -1.0f)
                        f4 = -1.0f;
                    CCameraFollow_AddAngle(camera2, 2.0f * (-0.017453292f * f4));
                }
            }
            if (edMoveCharaFrame->canMove)
                CCameraFollow_SetDistance(camera2, asFloat(*camera_near_dist));
            if (!w.edDebugCamera)
            {
                if (CCameraFollow_GetHeight(camera2) > 60.0f)
                    CCameraFollow_SetHeight(camera2, 60.0f);
                Float f4 = 5.0f;
                if (edMoveCharaFrame->onDoor)
                    f4 = 35.0f;
                if (CCameraFollow_GetHeight(camera2) < f4)
                    CCameraFollow_SetHeight(camera2, f4);
                if (CCameraFollow_GetHeight(camera2) > 5.0f)
                {
                    Float f5 = (CCameraFollow_GetHeight(camera2) - f4) * 0.05f;
                    if (f5 < 0.15f)
                        f5 = 0.15f;
                    if (f5 > 0.5f)
                        f5 = 0.5f;
                    CCameraFollow_AddHeight(camera2, -f5);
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
                int n4 = callAt<int>(chara2->chara.vtable->getRotation, chara2);
                uint64_t fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(n4 + 4)));
                Float dptofp2 = dptofp(dpsub(fptodp2, 0x400921fb54442d18));
                int angleCmp = AngleCmp(dptofp2, CCameraFollow_GetAngle(camera2), 0.1f);
                if (angleCmp < 0)
                {
                    if (canMove)
                        CCameraFollow_AddAngle(camera2, -0.1f);
                    else
                        w.edMovePressWait = 0;
                }
                if (angleCmp > 0)
                {
                    if (n2)
                        CCameraFollow_AddAngle(camera2, 0.1f);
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
        int edSearchNearNPC = EdSearchNearNPC(chara2, EdVillager, 10);
        if (edSearchNearNPC >= 0)
            EdVillager[edSearchNearNPC].word1468 = 1;
        if (!edMoveCharaInfo().modeFlag)
        {
            int n3 = 0;
            callAt<void>(chara2->chara.vtable->getPositionPtr, chara2, vector35);
            callAt<void>(chara2->chara.vtable->getRotationPtr, chara2, vector36);
            int n4 = -1;
            int n5 = -1;
            edMoveCharaInfo().eventHit = 0;
            if (EdGetEvent(edMoveCharaInfo().eventPoints, edMoveCharaInfo().eventPointsNum, AddressOf(g_EdMoveCharaInfo, eventParam), vector35, vector36, scale))
            {
                if (g_EdMoveCharaInfo->eventParam.kind == 2 && PadDown(64) && (!w.edViewMode || inside))
                {
                    int side = Pointer<EdEventParam>(AddressOf(g_EdMoveCharaInfo, eventParam).address)->point->side;
                    int edCheckGetItem = EdCheckGetItem(side);
                    if (!edCheckGetItem)
                    {
                        EdSetMapFlag(Pointer<EdEventParam>(AddressOf(g_EdMoveCharaInfo, eventParam).address)->point->mapFlag, 1);
                        int n6 = -1;
                        if (GetAddAttachItem(Pointer<EdEventParam>(AddressOf(g_EdMoveCharaInfo, eventParam).address)->point->side))
                            n6 = rand() % 3 + 1;
                        EdGetItem(side, Pointer<EdEventParam>(AddressOf(g_EdMoveCharaInfo, eventParam).address)->point->value20, n6);
                        EdItemGetMes(side, Pointer<EdEventParam>(AddressOf(g_EdMoveCharaInfo, eventParam).address)->point->value20, n6, 40);
                        EdSetOpenItemBox(AddressOf(g_EdMoveCharaInfo, eventParam.gap008[8]), AddressOf(g_EdMoveCharaInfo, eventParam.gap008[40]));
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
                    int side = Pointer<EdEventParam>(AddressOf(g_EdMoveCharaInfo, eventParam).address)->point->side;
                    if (side > 0)
                        n4 = side;
                }
                if (kind == 4 || kind == 5)
                {
                    edEventInfo().exclamationMark = 1;
                    if (PadDown(64) && (inside || !w.edViewMode))
                    {
                        EdInitHashigo(g_EdEventInfo, AddressOf(g_EdMoveCharaInfo, eventParam));
                        n5 = 1;
                    }
                }
                n3 = 1;
                edMoveCharaInfo().eventHit = 1;
            }
            if (edSearchNearNPC >= 10)
                edSearchNearNPC = -1;
            if (!n3 && (!w.edViewMode || inside) && edSearchNearNPC >= 0 && int(*(EdVillagerInfo + (edSearchNearNPC * 144 + 96)).as<uint32_t>()) > 0 && *(EdVillagerInfo + (edSearchNearNPC * 144 + 100)).as<uint32_t>())
            {
                int n6 = edSearchNearNPC * 33;
                if (EdTalkModeInit(n6 * 160 + EdVillager.address, -1))
                {
                    n4 = *(EdVillagerInfo + (edSearchNearNPC * 144 + 96)).as<uint32_t>();
                    n3 = 1;
                }
            }
            if (!n3 && PadDown(64) && (!w.edViewMode || inside) && !edMoveCharaFrame->eventLock)
            {
                if (edSearchNearNPC < 0)
                {
                    int eventPoly = edMoveCharaFrame->eventPoly;
                    if (eventPoly > 0)
                    {
                        n4 = eventPoly;
                        n3 = 1;
                    }
                }
                else
                {
                    int n6 = edSearchNearNPC * 33;
                    if (EdTalkModeInit(n6 * 160 + EdVillager.address, -1))
                    {
                        n4 = 256;
                        n3 = 1;
                    }
                }
            }
            edMoveCharaInfo().event = n4;
            edMoveCharaInfo().systemEvent = n5;
            edMoveCharaInfo().started = n3;
        }
        Float f4 = -1.0f;
        Float f5 = -1.0f;
        int n3 = 0;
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
                CCameraFollow_SetHeight(camera2, 40.0f);
            callAt<void>(chara2->chara.vtable->getPositionPtr, chara2, bytes2);
            callAt<void>(chara2->chara.vtable->getRotationPtr, chara2, frame + 0x6d0);
            FishLineGetUki(vector37);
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
                        chara2->chara.motionNo = 0;
                        chara2->chara.motionFlags = 0;
                        chara2->chara.motionOverride = -1.0f;
                    }
                    if (EdPadDown(128, 65535))
                    {
                        edMoveCharaInfo().event = 134;
                        edMoveCharaInfo().systemEvent = -1;
                        edMoveCharaInfo().started = 1;
                        chara2->chara.motionNo = 0;
                        chara2->chara.motionFlags = 0;
                        chara2->chara.motionOverride = -1.0f;
                    }
                    f4 = 1.0f;
                    break;
                case 2:
                    chara2->chara.motionNo = 4;
                    chara2->chara.motionFlags = 6;
                    chara2->chara.motionOverride = -1.0f;
                    w.edFishState = 3;
                    w.edMoveStateFrames = 0;
                    break;
                case 3:
                    w.edKeyLock = 1;
                    if (w.edMoveStateFrames == 90)
                        SndSePlay3(400, vector, -1.0f, -1.0f);
                    if (chara2->chara.motionState == 3)
                    {
                        chara2->chara.motionNo = 5;
                        chara2->chara.motionFlags = 0;
                        chara2->chara.motionOverride = -1.0f;
                        w.edFishState = 4;
                        w.edMoveStateFrames = 0;
                        w.edMoveFishFrames = 0;
                    }
                    break;
                case 4:
                {
                    EdFishingAngleHelpMEs(FishingGetEsaItemNo());
                    w.edKeyLock = 1;
                    int edMoveFishFrames = w.edMoveFishFrames;
                    if (edMoveFishFrames < 600)
                    {
                        chara2->chara.motionNo = 5;
                        chara2->chara.motionFlags = 0;
                        chara2->chara.motionOverride = -1.0f;
                    }
                    else if (edMoveFishFrames < 1200)
                    {
                        chara2->chara.motionNo = 14;
                        chara2->chara.motionFlags = 0;
                        chara2->chara.motionOverride = -1.0f;
                    }
                    else
                    {
                        if (edMoveFishFrames == 1200)
                        {
                            chara2->chara.motionNo = 15;
                            chara2->chara.motionFlags = 6;
                            chara2->chara.motionOverride = -1.0f;
                        }
                        if (w.edMoveFishFrames >= 1251 && chara2->chara.motionState == 3)
                        {
                            chara2->chara.motionNo = 5;
                            chara2->chara.motionFlags = 4;
                            chara2->chara.motionOverride = -1.0f;
                            w.edMoveFishFrames = 0;
                        }
                    }
                    Float f6 = -CGamePad_GetLXf(GamePad);
                    Float y4 = edMoveCharaFrame->cameraTurn.y;
                    Float f7 = y4 + 0.1f * f6;
                    edMoveCharaFrame->cameraTurn.y = AngleInterpolate(y4, f7, 0.01f, 0);
                    callAt<void>(chara2->chara.vtable->setRotationPtr, chara2, frame + 0x6d0, Float(y4), Float(f7), Float(0.01f));
                    if (0.0f != f6)
                    {
                        w.edMoveFishFrames = 0;
                        chara2->chara.motionNo = 13;
                        chara2->chara.motionFlags = 0;
                        chara2->chara.motionOverride = -1.0f;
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
                        chara2->chara.motionNo = 7;
                        chara2->chara.motionFlags = 6;
                        chara2->chara.motionOverride = -1.0f;
                        w.edMoveStateFrames = 0;
                    }
                    w.edMoveFishFrames++;
                    n3 = 1;
                    break;
                }
                case 5:
                {
                    if (w.edMoveStateFrames == 40)
                    {
                        FishLineGetHook(vector38);
                        Float f6 = 5.0f + FishingGetWaterLevel();
                        if (edMoveCharaFrame->hookPos.y < f6)
                            SndSePlay3(402, vector37, -1.0f, -1.0f);
                    }
                    if (chara2->chara.motionState == 3)
                    {
                        chara2->chara.motionNo = 0;
                        chara2->chara.motionFlags = 0;
                        chara2->chara.motionOverride = -1.0f;
                        w.edFishState = 1;
                        w.edMoveFishFrames = 0;
                    }
                    int edMoveStateFrames = w.edMoveStateFrames;
                    if (edMoveStateFrames >= 31)
                        f4 = 0.02f * Float(edMoveStateFrames - 30);
                    if (f4 > 1.0f)
                        f4 = 1.0f;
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
                        chara2->chara.motionNo = 6;
                        chara2->chara.motionFlags = 6;
                        chara2->chara.motionOverride = -1.0f;
                        w.edMoveStateFrames = 0;
                        SndSePlay3(402, vector37, -1.0f, -1.0f);
                        if (rand() % 100 < 20)
                        {
                            EdFishingLostEsaMes();
                            FishingDeleteEsa();
                        }
                    }
                    Float f6 = -0.15f * Float(rand()) / 2.1474836e+09f;
                    if (f6 < -0.1f)
                    {
                        FishLineGetUki(vector39);
                        edMoveCharaFrame->floatPos.y = FishingGetWaterLevel();
                        CGamePad_SetVibration(GamePad, 1, 80, 2);
                        EffectHamon(EdEffectGroup, vector39, 10.0f);
                    }
                    FishPullHook(f6);
                    n3 = 1;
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
                            SndSePlay3(400, vector, -1.0f, -1.0f);
                            w.edFishState = 10;
                            chara2->chara.motionNo = 12;
                            chara2->chara.motionFlags = 2;
                            chara2->chara.motionOverride = -1.0f;
                            FishingBattleFish(edMoveCharaFrame->fishStatus);
                            int fishFileName = GetFishFileName(FishingFishKind(edMoveCharaFrame->fishStatus));
                            if (fishFileName)
                            {
                                StartReadBG();
                                LoadFileBG(fishFileName, w.readBuffer, 0);
                            }
                            w.edMoveStateFrames = 0;
                        }
                        Float f6 = -(0.1f + 0.05f * Float(rand()) / 2.1474836e+09f);
                        if (f6 < -0.12f)
                            CGamePad_SetVibration(GamePad, 1, 100, 10);
                        FishPullHook(f6);
                        n3 = 1;
                    }
                    break;
                case 8:
                    w.edFishState = 11;
                    chara2->chara.motionNo = 10;
                    chara2->chara.motionFlags = 6;
                    chara2->chara.motionOverride = -1.0f;
                    w.edFishMsgCount = 0;
                    n3 = 1;
                    w.edMoveBgm = SndGetBgmVol();
                    SndBgmFadeOut(60, 0);
                    break;
                case 9:
                {
                    if (chara2->chara.motionState == 3)
                    {
                        w.edFishState = 1;
                        chara2->chara.motionNo = 0;
                        chara2->chara.motionFlags = 0;
                        chara2->chara.motionOverride = -1.0f;
                        FishingAngleFish(edMoveCharaFrame->fishStatus);
                        FishingInitFishStatus();
                        w.edMoveFishFrames = 0;
                    }
                    int edMoveStateFrames = w.edMoveStateFrames;
                    if (edMoveStateFrames >= 41)
                        f4 = 0.02f * Float(edMoveStateFrames - 40);
                    if (f4 > 1.0f)
                        f4 = 1.0f;
                    break;
                }
                case 10:
                    FishingDeleteEsa();
                    if (w.edMoveStateFrames >= 121 && !ReadBGSync())
                    {
                        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                        int data = 0;
                        CDataAlloc2_1_construct2(dataAlloc2, -1);
                        if (readBGFile)
                        {
                            data = readBGFile->data;
                            int used = edVillagerBuffer().used;
                            dataAlloc2->base = edVillagerBuffer().base + (used << 4);
                            dataAlloc2->size = edVillagerBuffer().size - used;
                            dataAlloc2->used = 0;
                        }
                        w.edFishState = 8;
                        chara2->chara.motionNo = 6;
                        chara2->chara.motionFlags = 6;
                        chara2->chara.motionOverride = -1.0f;
                        FishingBattleToAngleFish(data, dataAlloc2);
                        SndSePlay(403, -1, 0);
                    }
                    CGamePad_SetVibration(GamePad, 1, rand() % 40 + 80, 10);
                    n3 = 1;
                    break;
                case 11:
                    CCameraFollow_SetAngle(camera2, AngleLimit(edMoveCharaFrame->cameraTurn.y));
                    CCameraFollow_SetHeight(camera2, 10.0f);
                    CCameraFollow_SetDistance(camera2, 40.0f);
                    callAt<void>(camera2->vtable->step, camera2, -1, Float(40.0f));
                    if (chara2->chara.motionNo == 10)
                    {
                        if (chara2->chara.motionState == 3)
                        {
                            chara2->chara.motionNo = 8;
                            chara2->chara.motionFlags = 0;
                            chara2->chara.motionOverride = -1.0f;
                            SndSPSePlay(47, -1);
                        }
                    }
                    else
                    {
                        int edFishMsgCount = w.edFishMsgCount;
                        if (edFishMsgCount == 2)
                        {
                            SndBgmFadeIn(60, w.edMoveBgm, 0);
                            chara2->chara.motionNo = 0;
                            chara2->chara.motionFlags = 0;
                            chara2->chara.motionOverride = -1.0f;
                            w.edFishState = 12;
                            chara2->chara.motionNo = 9;
                            chara2->chara.motionFlags = 6;
                            chara2->chara.motionOverride = -1.0f;
                            w.edMoveStateFrames = 0;
                        }
                        else if (edFishMsgCount != 1)
                        {
                            if (!edFishMsgCount)
                            {
                                int fishingGetAngleFishSize = FishingGetAngleFishSize(AddressOf(edMoveCharaFrame, fishSize), AddressOf(edMoveCharaFrame, fishFp));
                                if (fishingGetAngleFishSize < 0)
                                    w.edFishMsgCount = 2;
                                else
                                {
                                    if (fishingGetAngleFishSize == 5 || fishingGetAngleFishSize == 17)
                                    {
                                        int n4 = AddressOf(w.saveDataPtr, mardanCatches).address;
                                        Member(CSaveData, mardanCatches, uint32_t(n4))++;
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
                                    ClsMes_AutoSet(EditMes1, value2);
                                }
                            }
                        }
                        else if (EdMenuLoop(EditMes1))
                        {
                            editMes1().anchorMode = 1;
                            w.edFishMsgCount++;
                        }
                    }
                    f5 = 1.0f;
                    break;
                default:
                    CCameraFollow_SetAngle(camera2, AngleLimit(edMoveCharaFrame->cameraTurn.y));
                    CCameraFollow_SetHeight(camera2, 10.0f);
                    CCameraFollow_SetDistance(camera2, 30.0f);
                    callAt<void>(camera2->vtable->step, camera2, -1, Float(30.0f));
                    if (w.edMoveStateFrames == 120)
                    {
                        FishingDeleteAngleFish();
                        SndSePlay(404, -1, 0);
                    }
                    if (chara2->chara.motionState == 3)
                    {
                        chara2->chara.motionNo = 0;
                        chara2->chara.motionFlags = 0;
                        chara2->chara.motionOverride = -1.0f;
                        w.edFishState = 0;
                        FishingDeleteAngleFish();
                        FishingAngleFish(-1);
                        FishingInitFishStatus();
                    }
                    f4 = 1.0f;
                    f5 = 1.0f;
                    break;
                }
            }
            if (n3)
            {
                FishLineGetUki(vector40);
                sceVu0AddVector(vector40, vector40, vector);
                sceVu0ScaleVector(vector40, vector40, 0.5f);
                CCameraFollow_SetFollow(camera2, vector40->x, vector40->y, vector40->z);
            }
            w.edMoveStateFrames++;
        }
        else
            w.edFishState = 0;
        callAt<void>(chara2->chara.vtable->step, chara2);
        if (!w.edViewMode)
            callAt<void>(chara2->chara.vtable->shadowStep, chara2);
        if (!w.edViewMode)
            callAt<void>(chara2->chara.vtable->clothStep, chara2, 0);
        if (w.edViewMode)
        {
            chara2->chara.motionNo = 0;
            chara2->chara.motionFlags = 0;
            chara2->chara.motionOverride = -1.0f;
        }
        if (edMoveCharaInfo().modeFlag)
        {
            callAt<void>(chara2->chara.vtable->getPositionPtr, chara2, vector41);
            if (chara2->chara.rootFrame)
            {
                copyBytes(vector42, 0x266eb0, 16);
                int frame2 = CFrame_SearchFrame(chara2->chara.rootFrame, 0x29a1f8 /* "sao" */);
                if (frame2)
                    CFrame_GetWorldPosition(frame2, vector41, vector42);
                int frame3 = CFrame_SearchFrame(chara2->chara.rootFrame, 0x29a200 /* "uki" */);
                if (frame3)
                    CFrame_GetWorldPosition(frame3, vector44, vector42);
                int frame4 = CFrame_SearchFrame(chara2->chara.rootFrame, 0x29a208 /* "hari" */);
                if (frame4)
                    CFrame_GetWorldPosition(frame4, vector43, vector42);
                Pointer<CFrame> frame5(CFrame_SearchFrame(chara2->chara.rootFrame, 0x29a210 /* "maru_uki" */));
                if (frame5)
                    frame5->attr.drawFlags = 2;
                Pointer<CFrame> frame6(CFrame_SearchFrame(chara2->chara.rootFrame, 0x29a220 /* "turibari" */));
                if (frame6)
                    frame6->attr.drawFlags = 2;
                FishLineSetUki(vector44, f4);
                FishLineSetHook(vector43, f5);
            }
            int fishingGetBattleFish = FishingGetBattleFish();
            if (fishingGetBattleFish)
            {
                CFish_GetPosition(fishingGetBattleFish, vector45);
                FishLineSetHook(vector45, 1.0f);
            }
            FishLineGetUki(vector46);
            FishLineStep(vector41, vector41);
            FishingStepFish();
            FishLineGetUki(vector47);
            Float fishingGetWaterLevel = FishingGetWaterLevel();
            Float y4 = vector47->y;
            if (y4 < fishingGetWaterLevel)
            {
                Float y5 = edMoveCharaFrame->floatPos2.y;
                if (y5 >= fishingGetWaterLevel)
                {
                    Float f6 = y4 - y5;
                    if (f6 < 0.0f)
                        f6 = -f6;
                    if (f6 > 0.8f)
                    {
                        SndSePlay3(401, vector47, -1.0f, -1.0f);
                        vector47->y = FishingGetWaterLevel();
                        EffectHamon(EdEffectGroup, vector47, 15.0f);
                        EffectHamon(EdEffectGroup, vector47, 20.0f);
                        EffectHamon(EdEffectGroup, vector47, 25.0f);
                        EffectHamon(EdEffectGroup, vector47, 30.0f);
                    }
                }
            }
            Float y5 = vector47->y;
            if (y5 > fishingGetWaterLevel)
            {
                Float y6 = edMoveCharaFrame->floatPos2.y;
                if (y6 <= fishingGetWaterLevel)
                {
                    Float f6 = y5 - y6;
                    if (f6 < 0.0f)
                        f6 = -f6;
                    if (f6 > 0.1f)
                    {
                        vector47->y = FishingGetWaterLevel();
                        EffectHamon(EdEffectGroup, vector47, 10.0f);
                        EffectHamon(EdEffectGroup, vector47, 15.0f);
                        EffectHamon(EdEffectGroup, vector47, 20.0f);
                    }
                }
            }
        }
        EdStepOpenItemBox();
        Float motionFrame = chara2->chara.motionFrame;
        CCharacter_FootSoundEnable(chara2, chara2->word11D0);
        CCharacter_SetFootSoundID(chara2, chara2->townFootSound);
        if (w.edViewMode && inside && chara2->word11D0)
        {
            if (!w.edMoveStrideSet)
            {
                w.edMoveStride = 0.0f;
                w.edMoveStrideSet = 1;
            }
            Float edMoveStride = w.edMoveStride;
            vector2->y = 0.0f;
            Float distVector = DistVector(vector2);
            Float f6 = w.edMoveStride + distVector;
            w.edMoveStride = f6;
            if (f6 > 10.0f && edMoveStride <= 10.0f)
                SndPlayFootSound(chara2->townFootSound, 1, vector);
            if (w.edMoveStride > 20.0f && edMoveStride <= 20.0f)
                SndPlayFootSound(chara2->townFootSound, 0, vector);
            if (w.edMoveStride > 20.0f)
                w.edMoveStride = 0.0f;
        }
        sceVu0CopyVector(AddressOf(chara2, chara.tintColors[0]), AddressOf(w.editMapList, charaAmbient[0]));
        sceVu0CopyVector(AddressOf(chara2, chara.tintColors[4]), AddressOf(w.editMapList, charaAmbient[1]));
        chara2->chara.tintTarget = -1;
        chara2->chara.lightDim = 0;
        copyBytes(values, 0x266ec0, 16);
        if (chara2->word1230)
        {
            int half1284 = chara2->half1284;
            if (half1284 != 4 && half1284 != 3)
            {
                if (half1284 == 2)
                    chara2->chara.lightDim = 1;
            }
            else
                chara2->chara.tintTarget = half1284 - 3;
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
    DC_FUNCTION(0x186ef0, "EdMoveVillager__FP13VILLAGER_INFO", void, EdMoveVillager, (Pointer<VillagerInfo> a0))
    {
        Frame<0x1d0> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xc0);
        Pointer<FVector> vector4(frame + 0xd0);
        Pointer<int> values(frame + 0xe0);
        Pointer<FVector> vector5(frame + 0x110);
        Pointer<FVector> vector6(frame + 0x140);
        Pointer<FVector> vector7(frame + 0x150);
        Pointer<BoxCorners> boxCorners(frame + 0x160);
        Pointer<uint16_t> values2(frame + 0x180);
        World &w = world();
        int word0C = w.edExchangeInfo.word0C;
        Pointer<CCharacter> chara2 = w.edExchangeInfo.chara;
        int word18 = w.edExchangeInfo.word18;
        for (int i = 0; turn(i < 10); i++)
        {
            EdVillager[i].shown = 0;
            if (a0[i].placed)
            {
                sceVu0CopyVector(vector, a0.address + i * 144 + 112);
                sceVu0CopyVector(vector2, a0.address + i * 144 + 128);
                int partsNo = a0[i].partsNo;
                if (partsNo < 0 || EdVillager[i].homeReady)
                {
                    if (partsNo >= 0 && !a0[i].walks)
                    {
                        Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(g_EditPartsInfo, partsNo));
                        if (!partsInfo->inUse || !partsInfo->pieces[a0[i].partsEntry].got)
                            goto L1;
                        EdVillager[i].shown = 1;
                        sceVu0CopyVector(vector, a0.address + i * 144 + 112);
                        sceVu0CopyVector(vector2, a0.address + i * 144 + 128);
                    }
                    else
                    {
                        EdVillager[i].shown = 1;
                        sceVu0CopyVector(vector, a0.address + i * 144 + 112);
                        sceVu0CopyVector(vector2, a0.address + i * 144 + 128);
                    }
                    if (!a0[i].walks)
                    {
                        int n = (EdVillager + i).address;
                        CCharacter_SetPosition(n, vector);
                        CCharacter_SetRotation3(n, vector2->x, vector2->y, vector2->z);
                    }
                    else
                    {
                        callAt<void>(chara2->vtable->getPositionPtr, chara2, vector3);
                        int n = (EdVillager + i).address;
                        sceVu0CopyVector(vector4, n + 16);
                        Float distVector2 = DistVector2(vector3, vector4);
                        EdVillager[i].seqOn = 1;
                        if (distVector2 < 20.0f)
                        {
                            EdVillager[i].seqOn = 0;
                            EdVillager[i].motionNo = 0;
                            EdVillager[i].motionFlags = 0;
                            EdVillager[i].motionOverride = -1.0f;
                        }
                        EdSetVillagerNextPos(n, a0.address + i * 144, word0C);
                    }
                }
            }
        L1:
            ;
        }
        GetNearVill(word18, chara2, EdVillager, values, vector5);
        for (int i = 0; turn(i < 2); i++)
        {
            Float f2 = asFloat(values[i + 12]);
            if (f2 < 0.0f)
                break;
            if (f2 < 150.0f)
                EdVillager[values[i]].shown = 1;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            int n = (EdVillager + i).address;
            CNPCharacter_Step(n);
            CNPCharacter_ShadowStep(n);
            CCharacter_ClothStep(n, 0);
            if (EdVillager[i].talkVariants)
            {
                sceVu0CopyVector(vector6, n + 16);
                Float alt = CEditGround_GetAlt(word0C, vector6->x, vector6->y, vector6->z);
                CCharacter_SetPosition3(n, vector6->x, alt, vector6->z);
                CCharacter_FootSoundEnable(n, 0);
                if (CNPCharacter_CheckDraw(n))
                {
                    CCharacter_FootSoundEnable(n, 1);
                    w.workBuffer->used = 0;
                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    int pickUpEditAreaPoly = CEditGround_PickUpEditAreaPoly(word0C, n1_Alloc, vector6->x, vector6->y, vector6->z);
                    int parts2 = CEditGround_GetParts(word0C, vector6->x, vector6->y, vector6->z);
                    if (parts2)
                    {
                        Float x4 = vector6->x;
                        boxCorners->maxX = 20.0f + x4;
                        boxCorners->minX = x4 - 20.0f;
                        Float z = vector6->z;
                        boxCorners->maxZ = 20.0f + z;
                        boxCorners->minZ = z - 20.0f;
                        boxCorners->maxY = 1000.0f;
                        boxCorners->minY = -1000.0f;
                        int collisionFrame = CMapObject_GetCollisionFrame(parts2);
                        if (collisionFrame)
                            pickUpEditAreaPoly += CFrame_PickUpNearPoly(collisionFrame, n1_Alloc + pickUpEditAreaPoly * 80, boxCorners);
                    }
                    if (pickUpEditAreaPoly > 0)
                    {
                        vector6->y += 30.0f;
                        if (GetFootPoly(vector6, 1000.0f, values2, vector7, n1_Alloc, pickUpEditAreaPoly, 0))
                        {
                            alt = vector7->y;
                            CCharacter_SetFootSoundID(n, int16_t(values2[33]));
                        }
                    }
                    vector6->y = alt;
                    CCharacter_SetPosition(n, vector6);
                }
            }
        }
    }

    // void EdDrawCharacter(CCharacter *, int, int, CNPCharacter *, int *, int, ED_EVENT_POINT *, int): the town's
    // characters drawn.
    DC_FUNCTION(0x1725f0, "EdDrawCharacter__FP10CCharacteriiP12CNPCharacterPiiP13ED_EVENT_INFO", void, EdDrawCharacter, (Pointer<CCharacter> a0, int a1, int a2, Pointer<CNPCharacter> a3, int a4, int a5, Pointer<EdEventInfo> a6))
    {
        Frame<0x1d0> frame;
        Pointer<FMatrix> matrix(frame + 0xd0);
        Pointer<FMatrix> matrix2(frame + 0x110);
        Pointer<FMatrix> matrix3(frame + 0x150);
        Pointer<FMatrix> matrix4(frame + 0x190);
        int n = a1;
        int n2 = a5;
        if (*EdDebugCharaDrawOff)
            n = 0;
        if (a6)
        {
            n2 = 0;
            n = 3;
            if (!a6->npcDraw)
                n = 2;
            if (!a6->npcDrawShadow)
                n = n & -3;
            else
                n2 = 1;
            if (a4)
            {
                for (int i = 0; turn(i < a2); i++)
                {
                    if (!a6->npcDrawOf[i])
                        *Pointer<uint32_t>(a4 + i * 4) = 0;
                    if (!a6->npcDrawShadowOf[i])
                        *Pointer<uint32_t>(a4 + i * 4) &= -3;
                    else
                        n2 = n2 | 1;
                }
            }
            for (int i = 0; turn(i < a2 && a4); i++)
            {
                if (CNPCharacter_CheckDraw(a3.address + i * 5280) && a6->npcDrawBefore[i] && *Pointer<uint32_t>(a4 + i * 4) & 1)
                {
                    int n3 = a3[i].on != 0;
                    if (n3)
                        n3 = a3[i].homeReady != 0;
                    if (n3 & 255)
                    {
                        *Pointer<uint32_t>(a4 + i * 4) = 0;
                        CTextureManager_ReloadTexture(TexManager, 0, a3[i].textureGroup);
                        CCharacter_TextureAnime(a3.address + i * 5280, a3[i].textureGroup);
                        callAt<void>(Pointer<CCharacter>(a3.address + i * 5280)->vtable->draw, a3.address + i * 5280);
                    }
                }
            }
        }
        if (n2)
        {
            MGGetPLight(matrix, matrix3);
            sceVu0CopyMatrix(matrix2, matrix);
            sceVu0CopyMatrix(matrix4, matrix3);
            EdLimitShadowLight(matrix2, 3.0f);
            MGSetPLight(matrix2, matrix3);
            CTextureManager_ReloadTexture(TexManager, 0, 22);
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29a2a0 /* "shadow_buff" */, -1));
            MGBeginDrawShadow(int(texture2->tex0));
            if (n & 2)
                callAt<void>(a0->vtable->drawShadow, a0, Float(3.0f));
            for (int i = 0; turn(i < a2 && a4); i++)
            {
                if (*Pointer<uint32_t>(a4 + i * 4) & 2)
                {
                    int n3 = 0;
                    if (a3[i].on && a3[i].homeReady)
                        n3 = 1;
                    if (n3 & 255)
                        callAt<void>(a3[i].vtable->drawShadow, a3.address + i * 5280, i * 5280);
                }
            }
            MGEndDrawShadow(52);
            MGSetPLight(matrix, matrix3);
        }
        if (n & 1)
        {
            CTextureManager_ReloadTexture(TexManager, 0, 8);
            CCharacter_TextureAnime(a0, 8);
            callAt<void>(a0->vtable->draw, a0);
        }
        for (int i = 0; i < a2; i++)
        {
            if (!a4)
                return;
            loopTurned();
            if (CNPCharacter_CheckDraw(a3.address + i * 5280) && *Pointer<uint32_t>(a4 + i * 4) & 1)
            {
                int n3 = a3[i].on != 0;
                if (n3)
                    n3 = a3[i].homeReady != 0;
                if (n3 & 255)
                {
                    CTextureManager_ReloadTexture(TexManager, 0, a3[i].textureGroup);
                    CCharacter_TextureAnime(a3.address + i * 5280, a3[i].textureGroup);
                    callAt<void>(Pointer<CCharacter>(a3.address + i * 5280)->vtable->draw, a3.address + i * 5280);
                }
            }
        }
    }

    // int EdSearchNearNPC(CCharacter *, CNPCharacter *, int): the villager nearest the player (to talk to).
    DC_FUNCTION(0x198cc0, "EdSearchNearNPC__FP10CCharacterP12CNPCharacteri", int, EdSearchNearNPC, (Pointer<CCharacter> a0, Pointer<CNPCharacter> a1, int a2))
    {
        Frame<0x100> frame;
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<uint8_t> bytes(frame + 0xc0);
        Pointer<uint32_t> values(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> vector3(frame + 0xf0);
        int n = -1;
        Float f2 = 0.0f;
        callAt<void>(a0->vtable->getRotationPtr, a0, bytes, a2);
        for (int i = 0; turn(i < a2); i++)
        {
            if (a1[i].talkInfo >= 0)
            {
                int n2 = a1[i].on != 0;
                if (n2)
                    n2 = a1[i].homeReady != 0;
                if (n2 & 255)
                {
                    a1[i].word1468 = 0;
                    callAt<void>(a0->vtable->getPositionPtr, a0, vector2);
                    callAt<void>(a1[i].vtable->getPositionPtr, a1.address + i * 5280, vector3);
                    Float f3 = vector2->y - vector3->y;
                    if (f3 < 0.0f)
                        f3 = -f3;
                    if (f3 <= a0->shopTalkScale)
                    {
                        vector3->y = 0.0f;
                        vector2->y = 0.0f;
                        Float distVector2 = DistVector2(vector2, vector3);
                        if (distVector2 <= 5.0f + 1.2f * a1[i].wordB0)
                        {
                            CObject_GetDir(a0, a1.address + i * 5280, vector);
                            atan2f(vector->x, vector->z);
                            CObject_GetDir(a1.address + i * 5280, a0, vector);
                            Float atan2f2 = atan2f(vector->x, vector->z);
                            callAt<void>(a1[i].vtable->getRotationPtr, a1.address + i * 5280, values);
                            if (!AngleCmp(atan2f2, asFloat(values[1]), 1.570796f) || *Pointer<uint32_t>(a1[i].talkInfo * 144 + edEventInfo().villagerInfo + 108) || a1[i].talkVariants)
                            {
                                if (n < 0)
                                {
                                    f2 = distVector2;
                                    n = i;
                                }
                                else if (distVector2 < f2)
                                {
                                    f2 = distVector2;
                                    n = i;
                                }
                            }
                        }
                    }
                }
            }
        }
        return n;
    }

    // int GetNearVill(CCamera *, CCharacter *, CNPCharacter *, int *, float *): the villager nearest the camera's view.
    DC_FUNCTION(0x186cf0, "GetNearVill__FP7CCameraP10CCharacterP12CNPCharacterPiPf", void, GetNearVill, (int a0, Pointer<CCharacter> a1, int a2, int a3, int a4))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0x90);
        Pointer<FVector> vector5(frame + 0xa0);
        callAt<void>(a1->vtable->getPositionPtr, a1, vector, a2, a3, a4);
        CCamera_GetDir(a0, vector2);
        CCamera_GetPos(a0, vector4);
        for (int i = 0; turn(i < 10); i++)
        {
            *Pointer<uint32_t>(a3 + i * 4) = i;
            *Pointer<uint32_t>(a4 + i * 4) = 0xbf800000;
            if (Pointer<CNPCharacter>(i * 5280 + a2)->shown)
            {
                Pointer<CNPCharacter>(i * 5280 + a2)->shown = 0;
                callAt<void>(Pointer<CNPCharacter>(i * 5280 + a2)->vtable->getPositionPtr, i * 5280 + a2, vector5);
                sceVu0SubVector(vector3, vector5, vector4);
                if (sceVu0InnerProduct(vector3, vector2) > 0.0f)
                    *Pointer<uint32_t>(a4 + i * 4) = DistVector2(vector, vector5).bits;
            }
        }
        for (int i = 0; turn(i < 9); i++)
        {
            for (int i2 = i + 1; turn(i2 < 10); i2++)
            {
                Float f2 = asFloat(*Pointer<uint32_t>(a4 + i2 * 4));
                if (f2 >= 0.0f)
                {
                    Float f3 = asFloat(*Pointer<uint32_t>(a4 + i * 4));
                    if (f3 > f2 || f3 < 0.0f)
                    {
                        int n = *Pointer<uint32_t>(a3 + i * 4);
                        *Pointer<uint32_t>(a3 + i * 4) = *Pointer<uint32_t>(a3 + i2 * 4);
                        *Pointer<uint32_t>(a3 + i2 * 4) = n;
                        Float f4 = asFloat(*Pointer<uint32_t>(a4 + i * 4));
                        *Pointer<uint32_t>(a4 + i * 4) = *Pointer<uint32_t>(a4 + i2 * 4);
                        *Pointer<uint32_t>(a4 + i2 * 4) = f4.bits;
                    }
                }
            }
        }
    }

    // int EdEventNPCStep(): the villagers' frame during an event.
    DC_FUNCTION(0x1987d0, "EdEventNPCStep__Fv", void, EdEventNPCStep, ())
    {
        Frame<0x50> frame;
        Pointer<FVector3> vector3(frame + 0x40);
        Pointer<CCharacter> player = edEventInfo().player;
        int clothWind = player->clothWind;
        if (!edEventInfo().npcStop)
        {
            *vector3 = {0.0f, 0.0f, 0.0f};
            callAt<void>(player->vtable->setVelocity, player, vector3);
            Pointer<CCharacter> player2 = edEventInfo().player;
            callAt<void>(player2->vtable->step, player2);
            Pointer<CCharacter> player3 = edEventInfo().player;
            callAt<void>(player3->vtable->shadowStep, player3);
        }
        for (int i = 0; turn(i < edEventInfo().villagerCount); i++)
        {
            *Pointer<uint32_t>(i * 5280 + edEventInfo().villagers + 3224) = clothWind;
            if (!g_EdEventInfo->npcStopOf[i])
            {
                *Pointer<uint32_t>(edEventInfo().villagers + i * 5280 + 4528) = 0;
                Pointer<CNPCharacter> nPCharacter(edEventInfo().villagers + i * 5280);
                callAt<void>(nPCharacter->vtable->step, nPCharacter);
                Pointer<CNPCharacter> nPCharacter2(edEventInfo().villagers + i * 5280);
                callAt<void>(nPCharacter2->vtable->shadowStep, nPCharacter2);
            }
        }
        if (!edEventInfo().npcStop)
        {
            Pointer<CCharacter> player2 = edEventInfo().player;
            callAt<void>(player2->vtable->clothStep, player2, 0);
        }
        for (int i = 0; turn(i < edEventInfo().villagerCount); i++)
        {
            *Pointer<uint32_t>(i * 5280 + edEventInfo().villagers + 3224) = clothWind;
            if (!g_EdEventInfo->npcStopOf[i])
            {
                Pointer<CNPCharacter> nPCharacter(edEventInfo().villagers + i * 5280);
                callAt<void>(nPCharacter->vtable->clothStep, nPCharacter, 0);
            }
        }
    }

    // EdMoveVillagerSubMap(VILLAGER_INFO *): it calls CCharacter::SetPosition, CCharacter::SetRotation, GetNearVill,
    // CNPCharacter::Step, CNPCharacter::ShadowStep, CCharacter::ClothStep.
    DC_FUNCTION(0x1874b0, "EdMoveVillagerSubMap__FP13VILLAGER_INFO", void, EdMoveVillagerSubMap, (int a0))
    {
        Frame<0xf0> frame;
        Pointer<int> values(frame + 0x90);
        Pointer<FVector> vector(frame + 0xc0);
        World &w = world();
        int chara2 = w.edExchangeInfo.chara.address;
        int word18 = w.edExchangeInfo.word18;
        for (int i = 0; turn(i < 10); i++)
        {
            if (EdVillager[i].talkInfo >= 0)
            {
                EdVillager[i].shown = 0;
                int n = (EdVillager + i).address;
                int n2 = a0 + i * 144;
                CCharacter_SetPosition(n, n2 + 112);
                CCharacter_SetRotation(n, n2 + 128);
                if (EdVillager[i].rootFrame)
                    EdVillager[i].shown = 1;
            }
        }
        GetNearVill(word18, chara2, EdVillager, values, vector);
        for (int i = 0; turn(i < 2); i++)
        {
            Float f2 = asFloat(values[i + 12]);
            if (f2 < 0.0f)
                break;
            if (f2 < 150.0f)
                EdVillager[values[i]].shown = 1;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            if (EdVillager[i].talkInfo < 0)
                EdVillager[i].shown = 1;
            int n = (EdVillager + i).address;
            CNPCharacter_Step(n);
            CNPCharacter_ShadowStep(n);
            CCharacter_ClothStep(n, 0);
        }
    }

    // EdInitCameraParam(CCameraFollow *): it calls CCameraFollow::SetDistance, CCameraFollow::SetHeight.
    DC_FUNCTION(0x169f80, "EdInitCameraParam__FP13CCameraFollow", void, EdInitCameraParam, (int a0))
    {
        if (!a0)
            return;
        CCameraFollow_SetDistance(a0, asFloat(*camera_near_dist));
        CCameraFollow_SetHeight(a0, 5.0f);
    }
}
