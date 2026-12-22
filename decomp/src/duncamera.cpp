// The dungeon's automatic camera (autoCamTrial): its statics and the blocked distance left guest RAM for the
// native world (world.h: camTrial...).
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

    // void autoCamTrial(): the dungeon's automatic camera: the follow camera (dunCamera) turned and pulled toward
    // where the party faces (CameraAutoMove, sin and cos of its angle) when the way ahead is open: the camera's
    // distance (CCameraFollow::GetDistance), the party's distance to what blocks it (DistVector: camTrialDistance,
    // 80 when nothing) against the limit (gp - 0x74F8), its height and angle set; every 60 frames
    // (camTrialFrames, a function static) the test runs again. Its statics (one only cleared) and the distance
    // left guest RAM for the native world (world.h: camTrial...).
    DC_OVERLAY_FUNCTION(dun, 0x1dbe970, "autoCamTrial__Fv", void, autoCamTrial, ())
    {
        Frame<0x480> frame;
        Pointer<StackArgs> stackArgs(frame + 0x0);
        Pointer<FVector> pos(frame + 0xb0);
        Pointer<FVector> ref(frame + 0xc0);
        Pointer<FVector> direction(frame + 0xd0);
        Pointer<BoxCorners> boxCorners(frame + 0xe0);
        Pointer<FVector> pos2(frame + 0x100);
        Pointer<FVector> out(frame + 0x110);
        Pointer<FVector> ref2(frame + 0x120);
        Pointer<FVector> delta(frame + 0x130);
        Pointer<FVector> delta2(frame + 0x140);
        Pointer<FVector> delta3(frame + 0x150);
        Pointer<int> values(frame + 0x160);
        Pointer<uint32_t> values2(frame + 0x164);
        Pointer<FMatrix> matrix(frame + 0x1e0);
        Pointer<FVector> vector(frame + 0x3e0);
        Pointer<FVector> vector2(frame + 0x3f0);
        Pointer<FVector> pos3(frame + 0x400);
        Pointer<FVector> vector3(frame + 0x410);
        Pointer<FVector> vector4(frame + 0x420);
        Pointer<FVector> out2(frame + 0x430);
        Pointer<FMatrix> lWMatrix(frame + 0x440);
        World &w = world();
        if (!w.camTrialUnusedSet)
        {
            w.camTrialUnused = 0;
            w.camTrialUnusedSet = 1;
        }
        if (w.debugStatus.setting14)
        {
            CCamera_GetPos(w.dunCamera, pos);
            CCamera_GetRef(w.dunCamera, ref);
            *direction = {ref->x - pos->x, ref->y - pos->y, ref->z - pos->z, 1.0f};
            sceVu0Normalize(direction, direction);
            direction->x *= 30.0f;
            direction->y *= 30.0f;
            direction->z *= 30.0f;
            w.workBuffer->used = 0;
            int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 640);
            int pickUpCameraPoly = 0;
            Float x = ref->x;
            Float x2 = pos->x;
            Float maxX;
            if (x <= x2)
                maxX = x2;
            else
                maxX = x;
            boxCorners->maxX = maxX;
            Float y = ref->y;
            Float y2 = pos->y;
            Float maxY;
            if (y <= y2)
                maxY = y2;
            else
                maxY = y;
            boxCorners->maxY = maxY;
            Float z = ref->z;
            Float z2 = pos->z;
            Float maxZ;
            if (z <= z2)
                maxZ = z2;
            else
                maxZ = z;
            boxCorners->maxZ = maxZ;
            if (x >= x2)
                x = x2;
            boxCorners->minX = x;
            if (y >= y2)
                y = y2;
            boxCorners->minY = y;
            if (z >= z2)
                z = z2;
            boxCorners->minZ = z;
            if (w.nowDngMap->mapNumber != 1)
            {
                int part = 0;
                int half008;
                for (;;)
                {
                    Pointer<DngMap> nowDngMap = w.nowDngMap;
                    if (!nowDngMap->parts[part].subFrames[0])
                        break;
                    loopTurned();
                    if (part != -1)
                    {
                        Pointer<CFrame> extraFrame = nowDngMap->parts[part].extraFrame;
                        if (extraFrame)
                        {
                            sceVu0CopyVector(pos, AddressOf(nowDngMap, parts[part].subOffsets[0]));
                            Pointer<DngMap> nowDngMap2 = w.nowDngMap;
                            int subTurns = fptosi(nowDngMap2->parts[part].subTurns[0]);
                            if (part == -1)
                                half008 = 0;
                            else
                                half008 = nowDngMap2->parts[part].half008;
                            int i = subTurns + half008;
                            if (i >= 4)
                                i -= 3;
                            if (i == 3)
                                i = -1;
                            CFrame_SetRotation(extraFrame, 0.0f, 3.1415927f * (-90.0f * Float(i)) / 180.0f, 0.0f);
                            CFrame_SetPosition(extraFrame, pos);
                            pickUpCameraPoly += CFrame_PickUpNearPoly(extraFrame, n1_Alloc + pickUpCameraPoly * 80, boxCorners);
                        }
                    }
                    part++;
                }
            }
            else
            {
                Pointer<CFrame> extraFrame;
                int half008;
                for (int i = 0; turn(i < 20); i++)
                {
                    for (int i2 = 0; turn(i2 < 20); i2++)
                    {
                        Pointer<DngMap> nowDngMap = w.nowDngMap;
                        int part = nowDngMap->cells[i2 + i * 20].part;
                        if (part == -1)
                            extraFrame = nullptr;
                        else
                            extraFrame = nowDngMap->parts[part].extraFrame;
                        if (extraFrame && nowDngMap->cells[i2 + i * 20].word08 <= 240.0f)
                        {
                            int word04 = nowDngMap->cells[i2 + i * 20].word04;
                            if (part == -1)
                                half008 = 0;
                            else
                                half008 = nowDngMap->parts[part].half008;
                            int i3 = word04 + half008;
                            if (i3 >= 4)
                                i3 -= 3;
                            if (i3 == 3)
                                i3 = -1;
                            CFrame_SetRotation(extraFrame, 0.0f, 3.1415927f * (-90.0f * Float(i3)) / 180.0f, 0.0f);
                            CFrame_SetPosition2(extraFrame, 160.0f * Float(i2), 0.0f, 160.0f * Float(i));
                            pickUpCameraPoly += CFrame_PickUpNearPoly(extraFrame, n1_Alloc + pickUpCameraPoly * 80, boxCorners);
                        }
                    }
                }
            }
            if (!w.camTrialFramesSet)
            {
                w.camTrialFrames = 0;
                w.camTrialFramesSet = 1;
            }
            w.camTrialFrames++;
            if (w.camTrialFrames >= 61)
                w.camTrialFrames = 0;
            CCamera_GetPos(w.dunCamera, pos2);
            CCamera_GetRef(w.dunCamera, ref2);
            sceVu0SubVector(delta2, ref2, pos2);
            sceVu0SubVector(delta, pos2, delta2);
            sceVu0SubVector(delta, pos2, ref2);
            sceVu0Normalize(delta, delta);
            sceVu0ScaleVectorXYZ(delta, delta, 80.0f);
            delta->x += ref2->x;
            delta->y += ref2->y;
            delta->z += ref2->z;
            stackArgs->arg9 = 0;
            int hits = CheckHits(n1_Alloc, pickUpCameraPoly, ref2, delta, 32, values, matrix, 1, stackArgs->arg9);
            w.camTrialDistance = 80.0f;
            if (hits > 0)
                w.camTrialDistance = DistVector2(ref2, matrix);
            if (hits > 0)
            {
                int n = values[0];
                sceVu0InnerProduct(delta2, n1_Alloc + n * 80 + 48);
                int n2 = -1;
                for (int i = 0; turn(i < hits); i++)
                {
                    sceVu0SubVector(delta3, (i << 4) + stackArgs.address + 480, pos2);
                    if (sceVu0InnerProduct(delta2, delta3) < 0.0f)
                        break;
                    n2 = i;
                }
                if (n2 >= 0)
                {
                    int n3 = values[n2];
                    sceVu0CopyVector(vector, n1_Alloc + n3 * 80 + 48);
                    if (sceVu0InnerProduct(delta2, vector) > 0.0f)
                    {
                        int n4 = n2 + 1;
                        if (n4 < hits)
                        {
                            int n5 = (n4 << 4) + stackArgs.address + 480;
                            Float distVector = DistVector2(pos2, n5);
                            int n6 = (n2 << 4) + stackArgs.address + 480;
                            if (distVector - DistVector2(pos2, n6) < 0.0f)
                            {
                                Float f = Float(1000000);
                                int n7 = values2[n2];
                                CameraAutoMove_dun(w.dunCamera, n1_Alloc + n7 * 80, n5, f, f);
                            }
                            else
                            {
                                Float f = Float(1000000);
                                int n7 = values[n2];
                                CameraAutoMove_dun(w.dunCamera, n1_Alloc + n7 * 80, n6, f, f);
                            }
                        }
                        else
                        {
                            Float camTrialDistance = w.camTrialDistance;
                            if (camTrialDistance >= asFloat(*camera_near_dist_2) && camTrialDistance < asFloat(*camera_far_dist_2))
                                CCamera_SetPos(w.dunCamera, matrix);
                            else
                            {
                                Float f = Float(1000000);
                                int n5 = values[n2];
                                CameraAutoMove_dun(w.dunCamera, n1_Alloc + n5 * 80, (n2 << 4) + stackArgs.address + 480, f, f);
                            }
                        }
                    }
                }
                else
                {
                    int n3 = values[0];
                    sceVu0CopyVector(vector2, n1_Alloc + n3 * 80 + 48);
                    if (sceVu0InnerProduct(delta2, vector2) < 0.0f)
                    {
                        Float f = Float(1000000);
                        int n4 = values[0];
                        CameraAutoMove_dun(w.dunCamera, n1_Alloc + n4 * 80, matrix, f, f);
                    }
                }
            }
            sceVu0CopyVector(delta, pos2);
            delta->y += 20.0f;
            if (CheckHitVertical(n1_Alloc, pickUpCameraPoly, delta, -100.0f, out, 0) >= 0)
            {
                Float y3 = out->y;
                if (pos2->y - y3 < 25.0f)
                {
                    Float y4 = 25.0f + y3;
                    pos2->y = y4;
                    CCameraFollow_SetHeight(w.dunCamera, y4 - ref2->y - 0.01f);
                }
            }
            sceVu0CopyVector(vector3, AddressOf(CharaMain, posX));
            CCamera_GetPos(w.dunCamera, pos3);
            Float distVector = DistVector2(vector3, pos3);
            Float camTrialDistance;
            if (distVector < asFloat(*camera_up_near_dist))
            {
                CCameraFollow_AddHeight(w.dunCamera, 0.5f);
                Float height = CCameraFollow_GetHeight(w.dunCamera);
                camTrialDistance = 1.6f;
                if (height <= camTrialDistance)
                    CCameraFollow_SetHeight(w.dunCamera, camTrialDistance);
            }
            else
            {
                Float height = CCameraFollow_GetHeight(w.dunCamera);
                camTrialDistance = 1.6f;
                if (height <= camTrialDistance)
                    CCameraFollow_SetHeight(w.dunCamera, camTrialDistance);
                if (CCameraFollow_GetHeight(w.dunCamera) > 5.0f)
                {
                    Float f = (CCameraFollow_GetHeight(w.dunCamera) - 5.0f) * 0.05f;
                    if (f < 0.15f)
                        f = 0.15f;
                    if (f > 0.5f)
                        f = 0.5f;
                    camTrialDistance = -f;
                    CCameraFollow_AddHeight(w.dunCamera, camTrialDistance);
                }
            }
            Float distance = CCameraFollow_GetDistance(w.dunCamera);
            if (distance > asFloat(*camera_far_dist_2))
            {
                Float distance2 = CCameraFollow_GetDistance(w.dunCamera);
                camTrialDistance = -(distance2 - asFloat(*camera_far_dist_2)) / 10.0f;
                CCameraFollow_AddDistance(w.dunCamera, camTrialDistance);
            }
            Float distance2 = CCameraFollow_GetDistance(w.dunCamera);
            if (distance2 < asFloat(*camera_near_dist_2))
            {
                Float distance3 = CCameraFollow_GetDistance(w.dunCamera);
                camTrialDistance = -(distance3 - asFloat(*camera_near_dist_2)) / 10.0f;
                CCameraFollow_AddDistance(w.dunCamera, camTrialDistance);
            }
            Float distance3 = CCameraFollow_GetDistance(w.dunCamera);
            if (distance3 < w.camTrialDistance)
            {
                Float distance4 = CCameraFollow_GetDistance(w.dunCamera);
                camTrialDistance = -(distance4 - w.camTrialDistance) / 10.0f;
                CCameraFollow_AddDistance(w.dunCamera, camTrialDistance);
            }
            if (!btActStatus().pushed)
            {
                Float distance4 = CCameraFollow_GetDistance(w.dunCamera);
                if (distance4 < asFloat(*camera_far_dist_2))
                {
                    Float dunCamAngle = w.dunCamAngle;
                    Float distVector2 = DistVector(ref_off);
                    Float dunCamAngle2 = w.dunCamAngle * (distVector2 / 1.3f / 2.0f);
                    w.dunCamAngle = dunCamAngle2;
                    if (dunCamAngle2 > 0.1f)
                    {
                        if (dunCamAngle < 0.4f)
                            dunCamAngle = 0.4f;
                        if (dunCamAngle > 1.0f)
                            dunCamAngle = 1.0f;
                        camTrialDistance = 2.5f * (-0.017453292f * dunCamAngle);
                        CCameraFollow_AddAngle(w.dunCamera, camTrialDistance);
                    }
                    if (w.dunCamAngle < -0.1f)
                    {
                        if (dunCamAngle > -0.4f)
                            dunCamAngle = -0.4f;
                        if (dunCamAngle < -1.0f)
                            dunCamAngle = -1.0f;
                        camTrialDistance = 2.5f * (-0.017453292f * dunCamAngle);
                        CCameraFollow_AddAngle(w.dunCamera, camTrialDistance);
                    }
                }
            }
            if (w.dunTarget)
            {
                sceVu0CopyVector(vector4, AddressOf(CharaMain, posX));
                Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                int dunLockOnIndex = w.dunLockOnIndex;
                nowMonstorUnit->units[dunLockOnIndex].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[dunLockOnIndex]), out2);
                Float distVector2 = DistVector2(vector4, out2);
                if (distVector2 > 30.0f)
                {
                    CFrame_GetLWMatrix(charaMain().rootFrame, lWMatrix);
                    uint64_t fptodp2 = fptodp(atan2f(lWMatrix->m20, lWMatrix->m22));
                    Float dptofp2 = dptofp(dpsub(fptodp2, 0x400921fb54442d18));
                    if (dptofp2 > 3.141592f)
                        dptofp2 -= 6.283184f;
                    if (dptofp2 < -3.141592f)
                        dptofp2 += 6.283184f;
                    Float angle2 = CCameraFollow_GetAngle(w.dunCamera);
                    Float f = 70.0f * ((60.0f - distVector2) / 30.0f) + 20.0f;
                    if (f >= 90.0f)
                        f = 90.0f;
                    if (f < 0.0f)
                        f = 0.0f;
                    if (distVector2 > 80.0f)
                        f = 10.0f;
                    if (AngleCmp(dptofp2, angle2, 0.017453289f * f))
                    {
                        Float angleInterpolate = AngleInterpolate(angle2, dptofp2, 0.392699f, 0);
                        CCameraFollow_SetAngle(w.dunCamera, angleInterpolate);
                        if (AngleCmp(dptofp2, angleInterpolate, 1.570796f))
                            CCamera_SetSpeed(w.dunCamera, 8.0f);
                    }
                }
            }
        }
    }

    // void InitEyeCamera(): the eye camera's turn from the main character's rotation, its tilt 0, its place copied.
    DC_OVERLAY_FUNCTION(dun, 0x1dc1790, "InitEyeCamera__Fv", void, InitEyeCamera_dun, ())
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        World &w = world();
        Pointer<FVector> rotation = CObject_GetRotation(CharaMain);
        w.dunEyeYaw = rotation->y;
        w.dunEyePitch = 0.0f;
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
    }

    // void EyeCamera(): the eye (first person) camera turned and tilted by the right stick, placed at the eyes.
    DC_OVERLAY_FUNCTION(dun, 0x1dc17e0, "EyeCamera__Fv", void, EyeCamera_dun, ())
    {
        Frame<0x100> frame;
        Pointer<EyeCameraFrame> eyeCameraFrame(frame + 0x0);
        Pointer<FVector> pos(frame + 0x40);
        Pointer<FVector> ref(frame + 0x50);
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FMatrix> matrix2(frame + 0xa0);
        World &w = world();
        Float lXf = CGamePad_GetLXf(GamePad);
        Float lYf = -CGamePad_GetLYf(GamePad);
        if (lXf > 0.0f)
        {
            Float dunEyeYaw = w.dunEyeYaw - lXf * 0.02f;
            w.dunEyeYaw = dunEyeYaw;
            if (dunEyeYaw < -3.1415927f)
                w.dunEyeYaw += 6.2831855f;
        }
        if (lXf < -0.0f)
        {
            Float dunEyeYaw = w.dunEyeYaw - lXf * 0.02f;
            w.dunEyeYaw = dunEyeYaw;
            if (dunEyeYaw > 3.1415927f)
                w.dunEyeYaw -= 6.2831855f;
        }
        if (lYf > 0.0f)
        {
            Float dunEyePitch = w.dunEyePitch;
            if (dunEyePitch < 0.65f)
                w.dunEyePitch = dunEyePitch + lYf * 0.02f;
        }
        if (lYf < -0.0f)
        {
            Float dunEyePitch = w.dunEyePitch;
            if (dunEyePitch > -1.0f)
                w.dunEyePitch = dunEyePitch + lYf * 0.02f;
        }
        *ref = {0.0f, 0.0f, 10.0f, 0.0f};
        sceVu0UnitMatrix(matrix2);
        sceVu0RotMatrixX(matrix, matrix2, w.dunEyePitch);
        sceVu0RotMatrixY(matrix, matrix, w.dunEyeYaw);
        sceVu0ApplyMatrix(ref, matrix, ref);
        sceVu0CopyVector(pos, AddressOf(CharaMain, posX));
        uint64_t heights45 = dunCharaHitHeights().heights45;
        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x1dc1b40);
        *AddressOf(eyeCameraFrame, heights[4]).as<uint64_t>() = heights45;
        pos->y += eyeCameraFrame->heights[w.dunStatus->chara] - 1.5f;
        ref->x += pos->x;
        ref->y += pos->y;
        ref->z += pos->z;
        CCamera_SetPos(w.dunCamera, pos);
        CCamera_SetRef(w.dunCamera, ref);
    }

    // void CameraAutoMove(CCameraFollow *, CCPoly *, float *, float, float, float): the follow camera moved toward its
    // place.
    DC_OVERLAY_FUNCTION(dun, 0x1dbe760, "CameraAutoMove__FP13CCameraFollowP6CCPolyPfff", void, CameraAutoMove_dun, (Pointer<CCameraFollow> cameraFollow, int a1, Pointer<Float> a2, Float a3, Float a4))
    {
        Frame<0x60> frame;
        Pointer<CameraAutoMoveFrame> cameraAutoMoveFrame(frame + 0x0);
        Pointer<FVector> ref(frame + 0x40);
        Pointer<FVector> vector(frame + 0x50);
        World &w = world();
        CCamera_GetRef(cameraFollow, ref);
        cameraAutoMoveFrame->toPoint.x = *a2 - ref->x;
        cameraAutoMoveFrame->toPoint.z = a2[2] - ref->z;
        cameraAutoMoveFrame->toPoint.y = 0.0f;
        CCameraFollow_SetDistance(cameraFollow, 0.1f + DistVector(vector));
        Float f = 0.0f;
        Float distance = CCameraFollow_GetDistance(cameraFollow);
        Float f2 = distance - asFloat(*camera_near_dist_2);
        if (f2 < 0.0f)
            f = -f2 / 20.0f;
        if (f2 > 0.0f)
            f = f2 / 30.0f;
        if (f > 2.0f)
            f = 2.0f;
        if (f < 0.05f)
            f = 0.05f;
        if (f2 < 0.0f)
            f *= 2.0f;
        Float atan2f2 = atan2f(cameraAutoMoveFrame->toPoint.x, vector->z);
        CCameraFollow_SetAngle(w.dunCamera, atan2f2);
        if (a3 < a4)
            CCameraFollow_AddAngle(w.dunCamera, 0.2f * -f);
        else
            CCameraFollow_AddAngle(w.dunCamera, 0.2f * f);
        Float distance2 = CCameraFollow_GetDistance(cameraFollow);
        if (distance2 < 0.8f * asFloat(*camera_near_dist_2))
            CCameraFollow_AddHeight(cameraFollow, 1.0f);
    }
}
