// The dungeon's automatic camera (autoCamTrial): its statics and the blocked distance left guest RAM for the
// native world (world.h: camTrial...).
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
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void autoCamTrial(): the dungeon's automatic camera: the follow camera (dunCamera) turned and pulled toward
    // where the party faces (CameraAutoMove, sin and cos of its angle) when the way ahead is open: the camera's
    // distance (CCameraFollow::GetDistance), the party's distance to what blocks it (DistVector: camTrialDistance,
    // 80 when nothing) against the limit (gp - 0x74F8), its height and angle set; every 60 frames
    // (camTrialFrames, a function static) the test runs again. Its statics (one only cleared) and the distance
    // left guest RAM for the native world (world.h: camTrial...).
    DC_OVERLAY_FUNCTION(dun, 0x1dbe970, "autoCamTrial__Fv", void, autoCamTrial, ())
    {
        Frame<0x480> frame;
        World &w = world();
        if (!w.camTrialUnusedSet)
        {
            w.camTrialUnused = 0;
            w.camTrialUnusedSet = 1;
        }
        if (w.debugStatus.setting14)
        {
            CCamera_GetPos(w.dunCamera, frame + 0xb0);
            CCamera_GetRef(w.dunCamera, frame + 0xc0);
            Pointer<FVector>(frame + 0xd0)->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - asFloat(Pointer<FVector>(frame + 0xb0)->x)).bits;
            int n = frame + 0xc4;
            int n2 = frame + 0xb4;
            int n3 = frame + 0xd4;
            Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n))) - asFloat(Member(FVector, y, uint32_t(n2)))).bits;
            int n4 = frame + 0xc8;
            int n5 = frame + 0xb8;
            int n6 = frame + 0xd8;
            Member(FVector, z, uint32_t(n6)) = (asFloat(Member(FVector, z, uint32_t(n4))) - asFloat(Member(FVector, z, uint32_t(n5)))).bits;
            Member(FVector, w, frame + 0xdc) = Float(1.0f).bits;
            int n7 = frame + 0xd0;
            sceVu0Normalize(n7, n7);
            Pointer<FVector>(frame + 0xd0)->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) * 30.0f).bits;
            Member(FVector, y, uint32_t(n3)) = (asFloat(Member(FVector, y, uint32_t(n3))) * 30.0f).bits;
            Member(FVector, z, uint32_t(n6)) = (asFloat(Member(FVector, z, uint32_t(n6))) * 30.0f).bits;
            Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
            int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 640);
            int i = 0;
            Float x = asFloat(Pointer<FVector>(frame + 0xc0)->x);
            Float x2 = asFloat(Pointer<FVector>(frame + 0xb0)->x);
            Float f;
            if (x <= x2)
                f = x2;
            else
                f = x;
            Pointer<BoxCorners>(frame + 0xe0)->maxX = f.bits;
            Float y = asFloat(Member(FVector, y, uint32_t(n)));
            Float y2 = asFloat(Member(FVector, y, uint32_t(n2)));
            Float f2;
            if (y <= y2)
                f2 = y2;
            else
                f2 = y;
            Member(BoxCorners, maxY, frame + 0xe4) = f2.bits;
            Float z = asFloat(Member(FVector, z, uint32_t(n4)));
            Float z2 = asFloat(Member(FVector, z, uint32_t(n5)));
            Float f3;
            if (z <= z2)
                f3 = z2;
            else
                f3 = z;
            Member(BoxCorners, maxZ, frame + 0xe8) = f3.bits;
            if (x >= x2)
                x = x2;
            Member(BoxCorners, minX, frame + 0xf0) = x.bits;
            if (y >= y2)
                y = y2;
            Member(BoxCorners, minY, frame + 0xf4) = y.bits;
            if (z >= z2)
                z = z2;
            Member(BoxCorners, minZ, frame + 0xf8) = z.bits;
            if (Pointer<DngMap>(w.nowDngMap)->mapNumber != 1)
            {
                int i2 = 0;
                int extraFrame;
                int half008;
                for (;;)
                {
                    int nowDngMap = w.nowDngMap;
                    int n8 = i2 * 464;
                    if (!Pointer<CDungeonParts>(n8 + nowDngMap)->subFrames[292])
                        break;
                    loopTurned();
                    if (i2 == -1)
                        extraFrame = 0;
                    else
                        extraFrame = Member(CDungeonParts, extraFrame, uint32_t(n8 + nowDngMap + 1172));
                    if (extraFrame)
                    {
                        sceVu0CopyVector(frame + 0xb0, nowDngMap + n8 + 1440);
                        int nowDngMap2 = w.nowDngMap;
                        int fptosi2 = fptosi(asFloat(Pointer<CDungeonParts>(nowDngMap2 + n8)->subTurns[292]));
                        if (i2 == -1)
                            half008 = 0;
                        else
                            half008 = int16_t(Member(CDungeonParts, half008, uint32_t(n8 + nowDngMap2 + 1176)));
                        int i3 = fptosi2 + half008;
                        if (i3 >= 4)
                            i3 -= 3;
                        if (i3 == 3)
                            i3 = -1;
                        CFrame_SetRotation(extraFrame, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * Float(i3)) / 180.0f, 0.0f);
                        CFrame_SetPosition(extraFrame, frame + 0xb0);
                        i += CFrame_PickUpNearPoly(extraFrame, n1_Alloc + i * 80, frame + 0xe0);
                    }
                    i2++;
                }
            }
            else
            {
                int nowDngMap3;
                int n9;
                int part;
                int extraFrame2;
                int n10;
                int word04;
                int half0082;
                int i6;
                for (int i4 = 0; turn(i4 < 20); i4++)
                {
                    for (int i5 = 0; turn(i5 < 20); i5++)
                    {
                        nowDngMap3 = w.nowDngMap;
                        n9 = (i5 + i4 * 20) << 4;
                        part = Pointer<DngCell>(n9 + nowDngMap3 + 40016)->part;
                        if (part == -1)
                            extraFrame2 = 0;
                        else
                            extraFrame2 = Member(CDungeonParts, extraFrame, uint32_t(part * 464 + nowDngMap3 + 1172));
                        n10 = nowDngMap3 + n9;
                        if (extraFrame2 && asFloat(Member(DngCell, word08, uint32_t(n10 + 40024))) <= 240.0f)
                        {
                            word04 = Member(DngCell, word04, uint32_t(n10 + 40020));
                            if (part == -1)
                                half0082 = 0;
                            else
                                half0082 = int16_t(Member(CDungeonParts, half008, uint32_t(part * 464 + nowDngMap3 + 1176)));
                            i6 = word04 + half0082;
                            if (i6 >= 4)
                                i6 -= 3;
                            if (i6 == 3)
                                i6 = -1;
                            CFrame_SetRotation(extraFrame2, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * Float(i6)) / 180.0f, 0.0f);
                            CFrame_SetPosition2(extraFrame2, 160.0f * Float(i5), 0.0f, 160.0f * Float(i4));
                            i += CFrame_PickUpNearPoly(extraFrame2, n1_Alloc + i * 80, frame + 0xe0);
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
            CCamera_GetPos(w.dunCamera, frame + 0x100);
            CCamera_GetRef(w.dunCamera, frame + 0x120);
            sceVu0SubVector(frame + 0x140, frame + 0x120, frame + 0x100);
            sceVu0SubVector(frame + 0x130, frame + 0x100, frame + 0x140);
            sceVu0SubVector(frame + 0x130, frame + 0x100, frame + 0x120);
            int n11 = frame + 0x130;
            sceVu0Normalize(n11, n11);
            int n12 = frame + 0x130;
            sceVu0ScaleVectorXYZ(n12, n12, 80.0f);
            Pointer<FVector>(frame + 0x130)->x = (asFloat(Pointer<FVector>(frame + 0x130)->x) + asFloat(Pointer<FVector>(frame + 0x120)->x)).bits;
            int n13 = frame + 0x134;
            int n14 = frame + 0x124;
            Member(FVector, y, uint32_t(n13)) = (asFloat(Member(FVector, y, uint32_t(n13))) + asFloat(Member(FVector, y, uint32_t(n14)))).bits;
            Member(FVector, z, frame + 0x138) = (asFloat(Member(FVector, z, frame + 0x138)) + asFloat(Member(FVector, z, frame + 0x128))).bits;
            Pointer<StackArgs>(frame + 0)->arg9 = 0;
            int hits = CheckHits(n1_Alloc, i, frame + 0x120, frame + 0x130, 32, frame + 0x160, frame + 0x1e0, 1, *Pointer<uint32_t>(frame + 0));
            w.camTrialDistance = Float(80.0f).bits;
            if (hits > 0)
                w.camTrialDistance = DistVector2(frame + 0x120, frame + 0x1e0).bits;
            if (hits > 0)
            {
                int n15 = *Pointer<uint32_t>(frame + 0x160);
                sceVu0InnerProduct(frame + 0x140, n1_Alloc + n15 * 80 + 48);
                int n16 = -1;
                for (int i7 = 0; turn(i7 < hits); i7++)
                {
                    sceVu0SubVector(frame + 0x150, (i7 << 4) + (frame + 0) + 480, frame + 0x100);
                    if (sceVu0InnerProduct(frame + 0x140, frame + 0x150) < 0.0f)
                        break;
                    n16 = i7;
                }
                if (n16 >= 0)
                {
                    int n17 = n16 << 2;
                    int n18 = n17 + (frame + 0) + 352;
                    int n19 = *Pointer<uint32_t>(n18);
                    sceVu0CopyVector(frame + 0x3e0, n1_Alloc + n19 * 80 + 48);
                    if (sceVu0InnerProduct(frame + 0x140, frame + 0x3e0) > 0.0f)
                    {
                        int n20 = n16 + 1;
                        if (n20 < hits)
                        {
                            int n21 = (n20 << 4) + (frame + 0) + 480;
                            Float distVector2 = DistVector2(frame + 0x100, n21);
                            int n22 = (n16 << 4) + (frame + 0) + 480;
                            if (distVector2 - DistVector2(frame + 0x100, n22) < 0.0f)
                            {
                                Float f4 = Float(1000000);
                                int n23 = *Pointer<uint32_t>(n17 + (frame + 0) + 356);
                                CameraAutoMove_dun(w.dunCamera, n1_Alloc + n23 * 80, n21, f4, f4);
                            }
                            else
                            {
                                Float f5 = Float(1000000);
                                int n24 = *Pointer<uint32_t>(n18);
                                CameraAutoMove_dun(w.dunCamera, n1_Alloc + n24 * 80, n22, f5, f5);
                            }
                        }
                        else
                        {
                            Float camTrialDistance = asFloat(w.camTrialDistance);
                            if (camTrialDistance >= asFloat(*Pointer<uint32_t>(0x2a22f8)) && camTrialDistance < asFloat(*Pointer<uint32_t>(0x2a22fc)))
                                CCamera_SetPos(w.dunCamera, frame + 0x1e0);
                            else
                            {
                                Float f6 = Float(1000000);
                                int n25 = *Pointer<uint32_t>(n18);
                                CameraAutoMove_dun(w.dunCamera, n1_Alloc + n25 * 80, (n16 << 4) + (frame + 0) + 480, f6, f6);
                            }
                        }
                    }
                }
                else
                {
                    int n26 = *Pointer<uint32_t>(frame + 0x160);
                    sceVu0CopyVector(frame + 0x3f0, n1_Alloc + n26 * 80 + 48);
                    if (sceVu0InnerProduct(frame + 0x140, frame + 0x3f0) < 0.0f)
                    {
                        Float f7 = Float(1000000);
                        int n27 = *Pointer<uint32_t>(frame + 0x160);
                        CameraAutoMove_dun(w.dunCamera, n1_Alloc + n27 * 80, frame + 0x1e0, f7, f7);
                    }
                }
            }
            sceVu0CopyVector(frame + 0x130, frame + 0x100);
            Member(FVector, y, uint32_t(n13)) = (asFloat(Member(FVector, y, uint32_t(n13))) + 20.0f).bits;
            if (CheckHitVertical(n1_Alloc, i, frame + 0x130, -100.0f, frame + 0x110, 0) >= 0)
            {
                int n28 = frame + 0x104;
                Float f8 = asFloat(*Pointer<uint32_t>(frame + 0x114));
                if (asFloat(Member(FVector, y, uint32_t(n28))) - f8 < 25.0f)
                {
                    Float f9 = 25.0f + f8;
                    Member(FVector, y, uint32_t(n28)) = f9.bits;
                    CCameraFollow_SetHeight(w.dunCamera, f9 - asFloat(Member(FVector, y, uint32_t(n14))) - asFloat(*Pointer<uint32_t>(0x2a1c04)));
                }
            }
            sceVu0CopyVector(frame + 0x410, 0x1ea1d30);
            CCamera_GetPos(w.dunCamera, frame + 0x400);
            Float distVector22 = DistVector2(frame + 0x410, frame + 0x400);
            Float f10;
            if (distVector22 < asFloat(*Pointer<uint32_t>(0x2a22f4)))
            {
                CCameraFollow_AddHeight(w.dunCamera, 0.5f);
                Float height = CCameraFollow_GetHeight(w.dunCamera);
                f10 = asFloat(*Pointer<uint32_t>(0x2a1c24));
                if (height <= f10)
                    CCameraFollow_SetHeight(w.dunCamera, f10);
            }
            else
            {
                Float height2 = CCameraFollow_GetHeight(w.dunCamera);
                f10 = asFloat(*Pointer<uint32_t>(0x2a1c24));
                if (height2 <= f10)
                    CCameraFollow_SetHeight(w.dunCamera, f10);
                if (CCameraFollow_GetHeight(w.dunCamera) > 5.0f)
                {
                    Float f11 = CCameraFollow_GetHeight(w.dunCamera) - 5.0f;
                    Float f12 = f11 * asFloat(*Pointer<uint32_t>(0x2a1bd0));
                    Float f13 = asFloat(*Pointer<uint32_t>(0x2a1a38));
                    if (f12 < f13)
                        f12 = f13;
                    if (f12 > 0.5f)
                        f12 = 0.5f;
                    f10 = -f12;
                    CCameraFollow_AddHeight(w.dunCamera, f10);
                }
            }
            Float distance = CCameraFollow_GetDistance(w.dunCamera);
            if (distance > asFloat(*Pointer<uint32_t>(0x2a22fc)))
            {
                Float distance2 = CCameraFollow_GetDistance(w.dunCamera);
                f10 = -(distance2 - asFloat(*Pointer<uint32_t>(0x2a22fc))) / 10.0f;
                CCameraFollow_AddDistance(w.dunCamera, f10);
            }
            Float distance3 = CCameraFollow_GetDistance(w.dunCamera);
            if (distance3 < asFloat(*Pointer<uint32_t>(0x2a22f8)))
            {
                Float distance4 = CCameraFollow_GetDistance(w.dunCamera);
                f10 = -(distance4 - asFloat(*Pointer<uint32_t>(0x2a22f8))) / 10.0f;
                CCameraFollow_AddDistance(w.dunCamera, f10);
            }
            Float distance5 = CCameraFollow_GetDistance(w.dunCamera);
            if (distance5 < asFloat(w.camTrialDistance))
            {
                Float distance6 = CCameraFollow_GetDistance(w.dunCamera);
                f10 = -(distance6 - asFloat(w.camTrialDistance)) / 10.0f;
                CCameraFollow_AddDistance(w.dunCamera, f10);
            }
            if (!btActStatus().pushed)
            {
                Float distance7 = CCameraFollow_GetDistance(w.dunCamera);
                if (distance7 < asFloat(*Pointer<uint32_t>(0x2a22fc)))
                {
                    Float dunCamAngle = asFloat(w.dunCamAngle);
                    Float distVector = DistVector(0x1f068a0);
                    Float f14 = asFloat(w.dunCamAngle) * (distVector / asFloat(*Pointer<uint32_t>(0x2a19c0)) / 2.0f);
                    w.dunCamAngle = f14.bits;
                    if (f14 > asFloat(*Pointer<uint32_t>(0x2a1870)))
                    {
                        Float f15 = asFloat(*Pointer<uint32_t>(0x2a1b5c));
                        if (dunCamAngle < f15)
                            dunCamAngle = f15;
                        if (dunCamAngle > 1.0f)
                            dunCamAngle = 1.0f;
                        f10 = 2.5f * (asFloat(*Pointer<uint32_t>(0x2a1c28)) * dunCamAngle);
                        CCameraFollow_AddAngle(w.dunCamera, f10);
                    }
                    if (asFloat(w.dunCamAngle) < asFloat(*Pointer<uint32_t>(0x2a1c2c)))
                    {
                        Float f16 = asFloat(*Pointer<uint32_t>(0x2a1c30));
                        if (dunCamAngle > f16)
                            dunCamAngle = f16;
                        if (dunCamAngle < -1.0f)
                            dunCamAngle = -1.0f;
                        f10 = 2.5f * (asFloat(*Pointer<uint32_t>(0x2a1c28)) * dunCamAngle);
                        CCameraFollow_AddAngle(w.dunCamera, f10);
                    }
                }
            }
            if (w.dunTarget)
            {
                sceVu0CopyVector(frame + 0x420, 0x1ea1d30);
                Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + w.dunLockOnIndex * 13584 + 0x1fcd0);
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x430), Float(f10));
                Float distVector23 = DistVector2(frame + 0x420, frame + 0x430);
                if (distVector23 > 30.0f)
                {
                    CFrame_GetLWMatrix(charaMain().rootFrame, frame + 0x440);
                    uint64_t fptodp2 = fptodp(atan2f(asFloat(Member(FMatrix, m20, frame + 0x460)), asFloat(Member(FMatrix, m22, frame + 0x468))));
                    Float dptofp2 = dptofp(dpsub(fptodp2, *Pointer<uint64_t>(0x2a1808)));
                    if (dptofp2 > asFloat(*Pointer<uint32_t>(0x2a1c34)))
                        dptofp2 -= asFloat(*Pointer<uint32_t>(0x2a1c38));
                    if (dptofp2 < asFloat(*Pointer<uint32_t>(0x2a1c3c)))
                        dptofp2 += asFloat(*Pointer<uint32_t>(0x2a1c40));
                    Float angle = CCameraFollow_GetAngle(w.dunCamera);
                    Float f17 = 70.0f * ((60.0f - distVector23) / 30.0f) + 20.0f;
                    if (f17 >= 90.0f)
                        f17 = 90.0f;
                    if (f17 < 0.0f)
                        f17 = 0.0f;
                    if (distVector23 > 80.0f)
                        f17 = 10.0f;
                    if (AngleCmp(dptofp2, angle, asFloat(*Pointer<uint32_t>(0x2a1990)) * f17))
                    {
                        Float angleInterpolate = AngleInterpolate(angle, dptofp2, asFloat(*Pointer<uint32_t>(0x2a1c44)), 0);
                        CCameraFollow_SetAngle(w.dunCamera, angleInterpolate);
                        if (AngleCmp(dptofp2, angleInterpolate, asFloat(*Pointer<uint32_t>(0x2a1c48))))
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
        World &w = world();
        Pointer<FVector> rotation(CObject_GetRotation(0x1ea1d20));
        w.dunEyeYaw = rotation->y;
        w.dunEyePitch = 0;
        sceVu0CopyVector(frame + 0x10, 0x1ea1d30);
    }

    // void EyeCamera(): the eye (first person) camera turned and tilted by the right stick, placed at the eyes.
    DC_OVERLAY_FUNCTION(dun, 0x1dc17e0, "EyeCamera__Fv", void, EyeCamera_dun, ())
    {
        Frame<0x100> frame;
        World &w = world();
        Float lXf = CGamePad_GetLXf(0x1cbc540);
        Float f = -CGamePad_GetLYf(0x1cbc540);
        if (lXf > 0.0f)
        {
            Float f2 = asFloat(w.dunEyeYaw) - lXf * asFloat(*Pointer<uint32_t>(0x2a1d3c));
            w.dunEyeYaw = f2.bits;
            if (f2 < asFloat(*Pointer<uint32_t>(2760000)))
                w.dunEyeYaw = (asFloat(w.dunEyeYaw) + asFloat(*Pointer<uint32_t>(0x2a1d44))).bits;
        }
        if (lXf < -0.0f)
        {
            Float f3 = asFloat(w.dunEyeYaw) - lXf * asFloat(*Pointer<uint32_t>(0x2a1d3c));
            w.dunEyeYaw = f3.bits;
            if (f3 > asFloat(*Pointer<uint32_t>(0x2a18a0)))
                w.dunEyeYaw = (asFloat(w.dunEyeYaw) - asFloat(*Pointer<uint32_t>(0x2a1d44))).bits;
        }
        if (f > 0.0f)
        {
            Float dunEyePitch = asFloat(w.dunEyePitch);
            if (dunEyePitch < asFloat(*Pointer<uint32_t>(0x2a1d48)))
                w.dunEyePitch = (dunEyePitch + f * asFloat(*Pointer<uint32_t>(0x2a1d3c))).bits;
        }
        if (f < -0.0f)
        {
            Float dunEyePitch2 = asFloat(w.dunEyePitch);
            if (dunEyePitch2 > -1.0f)
                w.dunEyePitch = (dunEyePitch2 + f * asFloat(*Pointer<uint32_t>(0x2a1d3c))).bits;
        }
        Pointer<FVector>(frame + 0x50)->x = 0;
        int n = frame + 0x54;
        Member(FVector, y, uint32_t(n)) = 0;
        int n2 = frame + 0x58;
        Member(FVector, z, uint32_t(n2)) = Float(10.0f).bits;
        Member(FVector, w, frame + 0x5c) = 0;
        sceVu0UnitMatrix(frame + 0xa0);
        sceVu0RotMatrixX(frame + 0x60, frame + 0xa0, asFloat(w.dunEyePitch));
        int n3 = frame + 0x60;
        sceVu0RotMatrixY(n3, n3, asFloat(w.dunEyeYaw));
        int n4 = frame + 0x50;
        sceVu0ApplyMatrix(n4, frame + 0x60, n4);
        sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
        int n5 = frame + 0xe0;
        uint64_t heights45 = dunCharaHitHeights().heights45;
        *Pointer<Quad>(n5) = *Pointer<Quad>(0x1dc1b40);
        *Pointer<uint64_t>(n5 + 16) = heights45;
        int n6 = frame + 0x44;
        Member(FVector, y, uint32_t(n6)) = (asFloat(Member(FVector, y, uint32_t(n6))) + (asFloat(Pointer<EyeCameraFrame>(frame + 0)->heights[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]) - 1.5f)).bits;
        Pointer<FVector>(frame + 0x50)->x = (asFloat(Pointer<FVector>(frame + 0x50)->x) + asFloat(Pointer<FVector>(frame + 0x40)->x)).bits;
        Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) + asFloat(Member(FVector, y, uint32_t(n6)))).bits;
        Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) + asFloat(Member(FVector, z, frame + 0x48))).bits;
        CCamera_SetPos(w.dunCamera, frame + 0x40);
        CCamera_SetRef(w.dunCamera, frame + 0x50);
    }

    // void CameraAutoMove(CCameraFollow *, CCPoly *, float *, float, float, float): the follow camera moved toward its
    // place.
    DC_OVERLAY_FUNCTION(dun, 0x1dbe760, "CameraAutoMove__FP13CCameraFollowP6CCPolyPfff", void, CameraAutoMove_dun, (int a0, int a1, int a2, Float a3, Float a4))
    {
        Frame<0x60> frame;
        World &w = world();
        CCamera_GetRef(a0, frame + 0x40);
        Member(CameraAutoMoveFrame, toPoint.x, frame + 0x50) = (asFloat(*Pointer<uint32_t>(a2)) - asFloat(Pointer<FVector>(frame + 0x40)->x)).bits;
        int n = frame + 0x58;
        Member(CameraAutoMoveFrame, toPoint.z, uint32_t(n)) = (asFloat(*Pointer<uint32_t>(a2 + 8)) - asFloat(Member(FVector, z, frame + 0x48))).bits;
        Member(CameraAutoMoveFrame, toPoint.y, frame + 0x54) = 0;
        Float distVector = DistVector(frame + 0x50);
        CCameraFollow_SetDistance(a0, asFloat(*Pointer<uint32_t>(0x2a1870)) + distVector);
        Float f = 0.0f;
        Float distance = CCameraFollow_GetDistance(a0);
        Float f2 = distance - asFloat(*Pointer<uint32_t>(0x2a22f8));
        if (f2 < 0.0f)
            f = -f2 / 20.0f;
        if (f2 > 0.0f)
            f = f2 / 30.0f;
        if (f > 2.0f)
            f = 2.0f;
        Float f3 = asFloat(*Pointer<uint32_t>(0x2a1bd0));
        if (f < f3)
            f = f3;
        if (f2 < 0.0f)
            f *= 2.0f;
        Float atan2f2 = atan2f(asFloat(Member(CameraAutoMoveFrame, toPoint.x, frame + 0x50)), asFloat(*Pointer<uint32_t>(n)));
        CCameraFollow_SetAngle(w.dunCamera, atan2f2);
        if (a3 < a4)
            CCameraFollow_AddAngle(w.dunCamera, asFloat(*Pointer<uint32_t>(0x2a1a8c)) * -f);
        else
            CCameraFollow_AddAngle(w.dunCamera, asFloat(*Pointer<uint32_t>(0x2a1a8c)) * f);
        Float distance2 = CCameraFollow_GetDistance(a0);
        if (distance2 < asFloat(*Pointer<uint32_t>(0x2a1bcc)) * asFloat(*Pointer<uint32_t>(0x2a22f8)))
            CCameraFollow_AddHeight(a0, 1.0f);
    }
}
