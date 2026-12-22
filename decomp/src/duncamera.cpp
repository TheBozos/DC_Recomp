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
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        Pointer<BoxCorners> boxCorners(frame + 0xe0);
        Pointer<FVector> vector4(frame + 0x100);
        Pointer<FVector> vector5(frame + 0x110);
        Pointer<FVector> vector6(frame + 0x120);
        Pointer<FVector> vector7(frame + 0x130);
        Pointer<FVector> vector8(frame + 0x140);
        Pointer<FVector> vector9(frame + 0x150);
        Pointer<int> values(frame + 0x160);
        Pointer<uint32_t> values2(frame + 0x164);
        Pointer<FMatrix> matrix(frame + 0x1e0);
        Pointer<FVector> vector10(frame + 0x3e0);
        Pointer<FVector> vector11(frame + 0x3f0);
        Pointer<FVector> vector12(frame + 0x400);
        Pointer<FVector> vector13(frame + 0x410);
        Pointer<FVector> vector14(frame + 0x420);
        Pointer<FVector> vector15(frame + 0x430);
        Pointer<FMatrix> matrix2(frame + 0x440);
        World &w = world();
        if (!w.camTrialUnusedSet)
        {
            w.camTrialUnused = 0;
            w.camTrialUnusedSet = 1;
        }
        if (w.debugStatus.setting14)
        {
            CCamera_GetPos(w.dunCamera, vector);
            CCamera_GetRef(w.dunCamera, vector2);
            *vector3 = {vector2->x - vector->x, vector2->y - vector->y, vector2->z - vector->z, 1.0f};
            sceVu0Normalize(vector3, vector3);
            vector3->x *= 30.0f;
            vector3->y *= 30.0f;
            vector3->z *= 30.0f;
            w.workBuffer->used = 0;
            int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 640);
            int i = 0;
            Float x4 = vector2->x;
            Float x5 = vector->x;
            Float f2;
            if (x4 <= x5)
                f2 = x5;
            else
                f2 = x4;
            boxCorners->maxX = f2;
            Float y4 = vector2->y;
            Float y5 = vector->y;
            Float f3;
            if (y4 <= y5)
                f3 = y5;
            else
                f3 = y4;
            boxCorners->maxY = f3;
            Float z = vector2->z;
            Float z2 = vector->z;
            Float f4;
            if (z <= z2)
                f4 = z2;
            else
                f4 = z;
            boxCorners->maxZ = f4;
            if (x4 >= x5)
                x4 = x5;
            boxCorners->minX = x4;
            if (y4 >= y5)
                y4 = y5;
            boxCorners->minY = y4;
            if (z >= z2)
                z = z2;
            boxCorners->minZ = z;
            if (w.nowDngMap->mapNumber != 1)
            {
                int i2 = 0;
                int extraFrame;
                int half008;
                for (;;)
                {
                    Pointer<CDungeonParts> nowDngMap = w.nowDngMap.as<CDungeonParts>();
                    if (!nowDngMap->subFrames[i2 * 116 + 292])
                        break;
                    loopTurned();
                    if (i2 == -1)
                        extraFrame = 0;
                    else
                        extraFrame = Member(CDungeonParts, extraFrame, i2 * 464 + nowDngMap.address + 1172).address;
                    if (extraFrame)
                    {
                        sceVu0CopyVector(vector, nowDngMap.address + i2 * 464 + 1440);
                        Pointer<CDungeonParts> nowDngMap2 = w.nowDngMap.as<CDungeonParts>();
                        int fptosi2 = fptosi(nowDngMap2->subTurns[i2 * 116 + 292]);
                        if (i2 == -1)
                            half008 = 0;
                        else
                            half008 = Member(CDungeonParts, half008, i2 * 464 + nowDngMap2.address + 1176);
                        int i3 = fptosi2 + half008;
                        if (i3 >= 4)
                            i3 -= 3;
                        if (i3 == 3)
                            i3 = -1;
                        CFrame_SetRotation(extraFrame, 0.0f, 3.1415927f * (-90.0f * Float(i3)) / 180.0f, 0.0f);
                        CFrame_SetPosition(extraFrame, vector);
                        i += CFrame_PickUpNearPoly(extraFrame, n1_Alloc + i * 80, boxCorners);
                    }
                    i2++;
                }
            }
            else
            {
                int extraFrame;
                int half008;
                for (int i2 = 0; turn(i2 < 20); i2++)
                {
                    for (int i3 = 0; turn(i3 < 20); i3++)
                    {
                        int nowDngMap = w.nowDngMap.address;
                        int part = Pointer<DngCell>(((i3 + i2 * 20) << 4) + nowDngMap + 40016)->part;
                        if (part == -1)
                            extraFrame = 0;
                        else
                            extraFrame = Member(CDungeonParts, extraFrame, uint32_t(part * 464 + nowDngMap + 1172)).address;
                        if (extraFrame && Member(DngCell, word08, uint32_t(nowDngMap + ((i3 + i2 * 20) << 4) + 40024)) <= 240.0f)
                        {
                            int word04 = Member(DngCell, word04, uint32_t(nowDngMap + ((i3 + i2 * 20) << 4) + 40020));
                            if (part == -1)
                                half008 = 0;
                            else
                                half008 = Member(CDungeonParts, half008, uint32_t(part * 464 + nowDngMap + 1176));
                            int i4 = word04 + half008;
                            if (i4 >= 4)
                                i4 -= 3;
                            if (i4 == 3)
                                i4 = -1;
                            CFrame_SetRotation(extraFrame, 0.0f, 3.1415927f * (-90.0f * Float(i4)) / 180.0f, 0.0f);
                            CFrame_SetPosition2(extraFrame, 160.0f * Float(i3), 0.0f, 160.0f * Float(i2));
                            i += CFrame_PickUpNearPoly(extraFrame, n1_Alloc + i * 80, boxCorners);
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
            CCamera_GetPos(w.dunCamera, vector4);
            CCamera_GetRef(w.dunCamera, vector6);
            sceVu0SubVector(vector8, vector6, vector4);
            sceVu0SubVector(vector7, vector4, vector8);
            sceVu0SubVector(vector7, vector4, vector6);
            sceVu0Normalize(vector7, vector7);
            sceVu0ScaleVectorXYZ(vector7, vector7, 80.0f);
            vector7->x += vector6->x;
            vector7->y += vector6->y;
            vector7->z += vector6->z;
            stackArgs->arg9 = 0;
            int hits = CheckHits(n1_Alloc, i, vector6, vector7, 32, values, matrix, 1, stackArgs->arg9);
            w.camTrialDistance = 80.0f;
            if (hits > 0)
                w.camTrialDistance = DistVector2(vector6, matrix);
            if (hits > 0)
            {
                int n = values[0];
                sceVu0InnerProduct(vector8, n1_Alloc + n * 80 + 48);
                int n2 = -1;
                for (int i2 = 0; turn(i2 < hits); i2++)
                {
                    sceVu0SubVector(vector9, (i2 << 4) + stackArgs.address + 480, vector4);
                    if (sceVu0InnerProduct(vector8, vector9) < 0.0f)
                        break;
                    n2 = i2;
                }
                if (n2 >= 0)
                {
                    int n3 = values[n2];
                    sceVu0CopyVector(vector10, n1_Alloc + n3 * 80 + 48);
                    if (sceVu0InnerProduct(vector8, vector10) > 0.0f)
                    {
                        int n4 = n2 + 1;
                        if (n4 < hits)
                        {
                            int n5 = (n4 << 4) + stackArgs.address + 480;
                            Float distVector2 = DistVector2(vector4, n5);
                            int n6 = (n2 << 4) + stackArgs.address + 480;
                            if (distVector2 - DistVector2(vector4, n6) < 0.0f)
                            {
                                Float f5 = Float(1000000);
                                int n7 = values2[n2];
                                CameraAutoMove_dun(w.dunCamera, n1_Alloc + n7 * 80, n5, f5, f5);
                            }
                            else
                            {
                                Float f5 = Float(1000000);
                                int n7 = values[n2];
                                CameraAutoMove_dun(w.dunCamera, n1_Alloc + n7 * 80, n6, f5, f5);
                            }
                        }
                        else
                        {
                            Float camTrialDistance = w.camTrialDistance;
                            if (camTrialDistance >= asFloat(*camera_near_dist_2) && camTrialDistance < asFloat(*camera_far_dist_2))
                                CCamera_SetPos(w.dunCamera, matrix);
                            else
                            {
                                Float f5 = Float(1000000);
                                int n5 = values[n2];
                                CameraAutoMove_dun(w.dunCamera, n1_Alloc + n5 * 80, (n2 << 4) + stackArgs.address + 480, f5, f5);
                            }
                        }
                    }
                }
                else
                {
                    int n3 = values[0];
                    sceVu0CopyVector(vector11, n1_Alloc + n3 * 80 + 48);
                    if (sceVu0InnerProduct(vector8, vector11) < 0.0f)
                    {
                        Float f5 = Float(1000000);
                        int n4 = values[0];
                        CameraAutoMove_dun(w.dunCamera, n1_Alloc + n4 * 80, matrix, f5, f5);
                    }
                }
            }
            sceVu0CopyVector(vector7, vector4);
            vector7->y += 20.0f;
            if (CheckHitVertical(n1_Alloc, i, vector7, -100.0f, vector5, 0) >= 0)
            {
                Float y6 = vector5->y;
                if (vector4->y - y6 < 25.0f)
                {
                    Float f5 = 25.0f + y6;
                    vector4->y = f5;
                    CCameraFollow_SetHeight(w.dunCamera, f5 - vector6->y - 0.01f);
                }
            }
            sceVu0CopyVector(vector13, AddressOf(CharaMain, posX));
            CCamera_GetPos(w.dunCamera, vector12);
            Float distVector2 = DistVector2(vector13, vector12);
            Float f5;
            if (distVector2 < asFloat(*camera_up_near_dist))
            {
                CCameraFollow_AddHeight(w.dunCamera, 0.5f);
                Float height = CCameraFollow_GetHeight(w.dunCamera);
                f5 = 1.6f;
                if (height <= f5)
                    CCameraFollow_SetHeight(w.dunCamera, f5);
            }
            else
            {
                Float height = CCameraFollow_GetHeight(w.dunCamera);
                f5 = 1.6f;
                if (height <= f5)
                    CCameraFollow_SetHeight(w.dunCamera, f5);
                if (CCameraFollow_GetHeight(w.dunCamera) > 5.0f)
                {
                    Float f6 = (CCameraFollow_GetHeight(w.dunCamera) - 5.0f) * 0.05f;
                    if (f6 < 0.15f)
                        f6 = 0.15f;
                    if (f6 > 0.5f)
                        f6 = 0.5f;
                    f5 = -f6;
                    CCameraFollow_AddHeight(w.dunCamera, f5);
                }
            }
            Float distance = CCameraFollow_GetDistance(w.dunCamera);
            if (distance > asFloat(*camera_far_dist_2))
            {
                Float distance2 = CCameraFollow_GetDistance(w.dunCamera);
                f5 = -(distance2 - asFloat(*camera_far_dist_2)) / 10.0f;
                CCameraFollow_AddDistance(w.dunCamera, f5);
            }
            Float distance2 = CCameraFollow_GetDistance(w.dunCamera);
            if (distance2 < asFloat(*camera_near_dist_2))
            {
                Float distance3 = CCameraFollow_GetDistance(w.dunCamera);
                f5 = -(distance3 - asFloat(*camera_near_dist_2)) / 10.0f;
                CCameraFollow_AddDistance(w.dunCamera, f5);
            }
            Float distance3 = CCameraFollow_GetDistance(w.dunCamera);
            if (distance3 < w.camTrialDistance)
            {
                Float distance4 = CCameraFollow_GetDistance(w.dunCamera);
                f5 = -(distance4 - w.camTrialDistance) / 10.0f;
                CCameraFollow_AddDistance(w.dunCamera, f5);
            }
            if (!btActStatus().pushed)
            {
                Float distance4 = CCameraFollow_GetDistance(w.dunCamera);
                if (distance4 < asFloat(*camera_far_dist_2))
                {
                    Float dunCamAngle = w.dunCamAngle;
                    Float distVector = DistVector(ref_off);
                    Float f6 = w.dunCamAngle * (distVector / 1.3f / 2.0f);
                    w.dunCamAngle = f6;
                    if (f6 > 0.1f)
                    {
                        if (dunCamAngle < 0.4f)
                            dunCamAngle = 0.4f;
                        if (dunCamAngle > 1.0f)
                            dunCamAngle = 1.0f;
                        f5 = 2.5f * (-0.017453292f * dunCamAngle);
                        CCameraFollow_AddAngle(w.dunCamera, f5);
                    }
                    if (w.dunCamAngle < -0.1f)
                    {
                        if (dunCamAngle > -0.4f)
                            dunCamAngle = -0.4f;
                        if (dunCamAngle < -1.0f)
                            dunCamAngle = -1.0f;
                        f5 = 2.5f * (-0.017453292f * dunCamAngle);
                        CCameraFollow_AddAngle(w.dunCamera, f5);
                    }
                }
            }
            if (w.dunTarget)
            {
                sceVu0CopyVector(vector14, AddressOf(CharaMain, posX));
                Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[w.dunLockOnIndex]);
                callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector15, Float(f5));
                Float distVector22 = DistVector2(vector14, vector15);
                if (distVector22 > 30.0f)
                {
                    CFrame_GetLWMatrix(charaMain().rootFrame, matrix2);
                    uint64_t fptodp2 = fptodp(atan2f(matrix2->m20, matrix2->m22));
                    Float dptofp2 = dptofp(dpsub(fptodp2, 0x400921fb54442d18));
                    if (dptofp2 > 3.141592f)
                        dptofp2 -= 6.283184f;
                    if (dptofp2 < -3.141592f)
                        dptofp2 += 6.283184f;
                    Float angle2 = CCameraFollow_GetAngle(w.dunCamera);
                    Float f6 = 70.0f * ((60.0f - distVector22) / 30.0f) + 20.0f;
                    if (f6 >= 90.0f)
                        f6 = 90.0f;
                    if (f6 < 0.0f)
                        f6 = 0.0f;
                    if (distVector22 > 80.0f)
                        f6 = 10.0f;
                    if (AngleCmp(dptofp2, angle2, 0.017453289f * f6))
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
        Pointer<FVector> rotation(CObject_GetRotation(CharaMain));
        w.dunEyeYaw = rotation->y;
        w.dunEyePitch = 0.0f;
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
    }

    // void EyeCamera(): the eye (first person) camera turned and tilted by the right stick, placed at the eyes.
    DC_OVERLAY_FUNCTION(dun, 0x1dc17e0, "EyeCamera__Fv", void, EyeCamera_dun, ())
    {
        Frame<0x100> frame;
        Pointer<EyeCameraFrame> eyeCameraFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FMatrix> matrix2(frame + 0xa0);
        World &w = world();
        Float lXf = CGamePad_GetLXf(GamePad);
        Float f2 = -CGamePad_GetLYf(GamePad);
        if (lXf > 0.0f)
        {
            Float f3 = w.dunEyeYaw - lXf * 0.02f;
            w.dunEyeYaw = f3;
            if (f3 < -3.1415927f)
                w.dunEyeYaw += 6.2831855f;
        }
        if (lXf < -0.0f)
        {
            Float f3 = w.dunEyeYaw - lXf * 0.02f;
            w.dunEyeYaw = f3;
            if (f3 > 3.1415927f)
                w.dunEyeYaw -= 6.2831855f;
        }
        if (f2 > 0.0f)
        {
            Float dunEyePitch = w.dunEyePitch;
            if (dunEyePitch < 0.65f)
                w.dunEyePitch = dunEyePitch + f2 * 0.02f;
        }
        if (f2 < -0.0f)
        {
            Float dunEyePitch = w.dunEyePitch;
            if (dunEyePitch > -1.0f)
                w.dunEyePitch = dunEyePitch + f2 * 0.02f;
        }
        *vector2 = {0.0f, 0.0f, 10.0f, 0.0f};
        sceVu0UnitMatrix(matrix2);
        sceVu0RotMatrixX(matrix, matrix2, w.dunEyePitch);
        sceVu0RotMatrixY(matrix, matrix, w.dunEyeYaw);
        sceVu0ApplyMatrix(vector2, matrix, vector2);
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        uint64_t heights45 = dunCharaHitHeights().heights45;
        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x1dc1b40);
        *Pointer<uint64_t>(int(AddressOf(eyeCameraFrame, heights[4]).address)) = heights45;
        vector->y += eyeCameraFrame->heights[w.dunStatus->chara] - 1.5f;
        vector2->x += vector->x;
        vector2->y += vector->y;
        vector2->z += vector->z;
        CCamera_SetPos(w.dunCamera, vector);
        CCamera_SetRef(w.dunCamera, vector2);
    }

    // void CameraAutoMove(CCameraFollow *, CCPoly *, float *, float, float, float): the follow camera moved toward its
    // place.
    DC_OVERLAY_FUNCTION(dun, 0x1dbe760, "CameraAutoMove__FP13CCameraFollowP6CCPolyPfff", void, CameraAutoMove_dun, (int a0, int a1, int a2, Float a3, Float a4))
    {
        Frame<0x60> frame;
        Pointer<CameraAutoMoveFrame> cameraAutoMoveFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        World &w = world();
        CCamera_GetRef(a0, vector);
        cameraAutoMoveFrame->toPoint.x = asFloat(*Pointer<uint32_t>(a2)) - vector->x;
        cameraAutoMoveFrame->toPoint.z = asFloat(*Pointer<uint32_t>(a2 + 8)) - vector->z;
        cameraAutoMoveFrame->toPoint.y = 0.0f;
        CCameraFollow_SetDistance(a0, 0.1f + DistVector(vector2));
        Float f2 = 0.0f;
        Float distance = CCameraFollow_GetDistance(a0);
        Float f3 = distance - asFloat(*camera_near_dist_2);
        if (f3 < 0.0f)
            f2 = -f3 / 20.0f;
        if (f3 > 0.0f)
            f2 = f3 / 30.0f;
        if (f2 > 2.0f)
            f2 = 2.0f;
        if (f2 < 0.05f)
            f2 = 0.05f;
        if (f3 < 0.0f)
            f2 *= 2.0f;
        Float atan2f2 = atan2f(cameraAutoMoveFrame->toPoint.x, vector2->z);
        CCameraFollow_SetAngle(w.dunCamera, atan2f2);
        if (a3 < a4)
            CCameraFollow_AddAngle(w.dunCamera, 0.2f * -f2);
        else
            CCameraFollow_AddAngle(w.dunCamera, 0.2f * f2);
        Float distance2 = CCameraFollow_GetDistance(a0);
        if (distance2 < 0.8f * asFloat(*camera_near_dist_2))
            CCameraFollow_AddHeight(a0, 1.0f);
    }
}
