// The town editor's player move (EdMoveChara): its statics and its range left guest RAM for the native world
// (world.h: edMove...).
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
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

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
        World &w = world();
        edMoveCharaInfo().event = -1;
        edMoveCharaInfo().systemEvent = -1;
        Float scale = asFloat(edMoveCharaInfo().scale);
        Pointer<decomp::CCamera> camera(edMoveCharaInfo().camera);
        int viewCamera = edMoveCharaInfo().viewCamera;
        Member(EdMoveCharaFrame, eventLock, frame + 0xd0) = edMoveCharaInfo().eventLock;
        Pointer<CMainChara> chara(edMoveCharaInfo().chara);
        int inside = edMoveCharaInfo().inside;
        int ground = edMoveCharaInfo().ground;
        if (Member(EdMoveCharaFrame, eventLock, frame + 0xd0))
            w.edKeyLock |= 1;
        else
            w.edKeyLock &= -2;
        callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getPositionPtr, int(chara.address), int(frame + 0x140));
        callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getRotationPtr, int(chara.address), int(frame + 0x150));
        *Pointer<Quad>(frame + 0x160) = *Pointer<Quad>(0x266ea0);
        Float angleH = CCamera_GetAngleH(camera);
        Float lXf = GetLXf();
        Float lYf = GetLYf();
        if (Member(EdMoveCharaFrame, eventLock, frame + 0xd0) || w.edFishState >= 2)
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
        Float f = -1.0f;
        if (!w.edViewMode)
        {
            Float f2 = lXf * cosf(angleH);
            Float f3 = f2 + lYf * sinf(angleH);
            Float f4 = lYf * cosf(angleH);
            Float f5 = f4 - lXf * sinf(angleH);
            if (inside)
            {
                Pointer<FVector>(frame + 0x160)->x = f3.bits;
                Member(FVector, z, frame + 0x168) = f5.bits;
            }
            else
            {
                Float f6 = asFloat(*Pointer<uint32_t>(0x2a19ec));
                Pointer<FVector>(frame + 0x160)->x = (f6 * f3).bits;
                Member(FVector, z, frame + 0x168) = (f6 * f5).bits;
            }
            if (chara->word11D0)
            {
                sceVu0Normalize(frame + 0x180, chara.address + 4624);
                int n2 = frame + 0x184;
                Float y = asFloat(Member(FVector, y, uint32_t(n2)));
                if (y < 0.0f)
                    y = -y;
                Member(FVector, y, uint32_t(n2)) = y.bits;
                Pointer<FVector>(frame + 0x160)->x = (asFloat(Pointer<FVector>(frame + 0x160)->x) * y).bits;
                Member(FVector, z, frame + 0x168) = (asFloat(Member(FVector, z, frame + 0x168)) * y).bits;
            }
            if (0.0f == lXf && 0.0f == lYf)
                n = 0;
            else
            {
                Float sqrtf2 = sqrtf(lXf * lXf + lYf * lYf);
                if (sqrtf2 > asFloat(*Pointer<uint32_t>(0x2a1960)) && !edMoveCharaInfo().modeFlag)
                    n = 1;
                else
                {
                    n = 2;
                    f = asFloat(*Pointer<uint32_t>(0x2a19f0)) * (asFloat(*Pointer<uint32_t>(0x2a188c)) + sqrtf2);
                    Float f7 = asFloat(*Pointer<uint32_t>(0x2a1960));
                    if (f > f7)
                        f = f7;
                }
            }
            if (0.0f != f3 || 0.0f != f5)
            {
                Float atan2f2 = atan2f(f3, f5);
                Float angleInterpolate = AngleInterpolate(asFloat(Member(EdMoveCharaFrame, rotation.y, frame + 0x154)), atan2f2, asFloat(*Pointer<uint32_t>(0x2a188c)), 0);
                callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->setRotationXyz, int(chara.address), Float(0.0f), Float(angleInterpolate), Float(0.0f));
            }
        }
        else if (inside)
        {
            if (0.0f == lXf)
                lXf = GetRXf();
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getRotationPtr, int(chara.address), int(frame + 0x190));
            int n3 = frame + 0x194;
            Float f8 = asFloat(Member(EdMoveCharaFrame, eyeTurn.y, uint32_t(n3))) - asFloat(*Pointer<uint32_t>(0x2a19f4)) * lXf;
            Member(EdMoveCharaFrame, eyeTurn.y, uint32_t(n3)) = f8.bits;
            if (f8 > asFloat(*Pointer<uint32_t>(0x2a18a0)))
                Member(EdMoveCharaFrame, eyeTurn.y, uint32_t(n3)) = (asFloat(Member(EdMoveCharaFrame, eyeTurn.y, uint32_t(n3))) - asFloat(*Pointer<uint32_t>(0x2a1988))).bits;
            Float y2 = asFloat(Member(EdMoveCharaFrame, eyeTurn.y, uint32_t(n3)));
            if (y2 < asFloat(*Pointer<uint32_t>(0x2a19f8)))
                Member(EdMoveCharaFrame, eyeTurn.y, uint32_t(n3)) = (y2 + asFloat(*Pointer<uint32_t>(0x2a19fc))).bits;
            Float y3 = asFloat(Member(EdMoveCharaFrame, eyeTurn.y, uint32_t(n3)));
            w.edEyeYaw = y3.bits;
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->setRotationPtr, int(chara.address), int(frame + 0x190));
            Float f9 = lYf * sinf(y3);
            Float f10 = lYf * cosf(y3);
            Float f11 = asFloat(*Pointer<uint32_t>(0x2a1890));
            Pointer<FVector>(frame + 0x160)->x = (f11 * -f9).bits;
            int n4 = frame + 0x168;
            Member(FVector, z, uint32_t(n4)) = (f11 * -f10).bits;
            if (chara->word11D0)
            {
                sceVu0Normalize(frame + 0x1a0, chara.address + 4624);
                int n5 = frame + 0x1a4;
                Float y4 = asFloat(Member(FVector, y, uint32_t(n5)));
                if (y4 < 0.0f)
                    y4 = -y4;
                Member(FVector, y, uint32_t(n5)) = y4.bits;
                Pointer<FVector>(frame + 0x160)->x = (asFloat(Pointer<FVector>(frame + 0x160)->x) * y4).bits;
                Member(FVector, z, uint32_t(n4)) = (asFloat(Member(FVector, z, uint32_t(n4))) * y4).bits;
            }
        }
        if (!(w.edKeyLock & 6) && w.edFishState < 2)
        {
            chara->chara.motionNo = n;
            chara->chara.motionFlags = 0;
            chara->chara.motionOverride = Float(-1.0f).bits;
            chara->chara.motionOverride = f.bits;
        }
        if (PadDown(32) && w.edDebugMove && !Member(EdMoveCharaFrame, eventLock, frame + 0xd0) && w.edFishState < 2)
        {
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getVelocityVec, int(chara.address), int(frame + 0x1b0));
            Member(FVector3, y, frame + 0x1b4) = Float(2.0f).bits;
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->setVelocity, int(chara.address), int(frame + 0x1b0));
        }
        Float nowTime = CCharacter_GetNowTime(chara);
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
        int pickUpPoly2 = 0;
        if (!inside)
            pickUpPoly2 = CEditGround_PickUpPoly2(ground, n1_Alloc, asFloat(Pointer<FVector>(frame + 0x140)->x), asFloat(Member(FVector, y, frame + 0x144)), asFloat(Member(FVector, z, frame + 0x148)));
        else
        {
            Float x = asFloat(Pointer<FVector>(frame + 0x140)->x);
            Pointer<BoxCorners>(frame + 0x1d0)->maxX = (20.0f + x).bits;
            Member(BoxCorners, minX, frame + 0x1e0) = (x - 20.0f).bits;
            Float z = asFloat(Member(FVector, z, frame + 0x148));
            Member(BoxCorners, maxZ, frame + 0x1d8) = (20.0f + z).bits;
            Member(BoxCorners, minZ, frame + 0x1e8) = (z - 20.0f).bits;
            Float y5 = asFloat(Member(FVector, y, frame + 0x144));
            Member(BoxCorners, maxY, frame + 0x1d4) = (1000.0f + y5).bits;
            Member(BoxCorners, minY, frame + 0x1e4) = (y5 - 1000.0f).bits;
            for (int i = 0; turn(i < int(edMoveCharaInfo().partsNum)); i++)
            {
                int n6 = i * 7;
                int collisionFrame = CMapObject_GetCollisionFrame(edMoveCharaInfo().parts + n6 * 96);
                if (collisionFrame)
                    pickUpPoly2 += CFrame_PickUpNearPoly(collisionFrame, n1_Alloc + pickUpPoly2 * 80, frame + 0x1d0);
            }
        }
        int i2 = pickUpPoly2 + EdEventPointCpPoly(frame + 0x140, edMoveCharaInfo().eventPoints, edMoveCharaInfo().eventPointsNum, n1_Alloc + pickUpPoly2 * 80, scale);
        if (edMoveCharaInfo().modeFlag)
            i2 += FishingPickUpPoly(n1_Alloc + i2 * 80);
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n7 = 0;
            int n8 = i3 * 33;
            int n9 = n8 * 160;
            if (Member(CNPCharacter, on, uint32_t(n9 + 0x1d26ffc)) && Member(CNPCharacter, homeReady, uint32_t(n9 + 0x1d27000)))
                n7 = 1;
            if (n7 & 255)
                i2 += CNPCharacter_PickUpPoly(n9 + 0x1d25b90, frame + 0x140, n1_Alloc + i2 * 80);
        }
        if (i2 >= 201)
            printf(int(0x29a1e0), i2);
        callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getVelocityVec, int(chara.address), int(frame + 0x1f0));
        int n10 = frame + 0x1f4;
        Member(FVector, y, frame + 0x164) = Member(EdMoveCharaFrame, velocity.y, uint32_t(n10));
        MoveCheck.from(0x16a9c0)(frame + 0x140, frame + 0x160, frame + 0x1c0, chara.address + 4560, n1_Alloc, i2, 0);
        if (w.edDebugMove >= 2)
        {
            Pointer<FVector>(frame + 0x1c0)->x = (asFloat(Pointer<FVector>(frame + 0x140)->x) + asFloat(Pointer<FVector>(frame + 0x160)->x)).bits;
            Member(FVector, z, frame + 0x1c8) = (asFloat(Member(FVector, z, frame + 0x148)) + asFloat(Member(FVector, z, frame + 0x168))).bits;
        }
        Member(EdMoveCharaFrame, eventNo, frame + 0x7d0) = -1;
        sceVu0CopyVector(frame + 0x270, frame + 0x140);
        Member(FVector, y, frame + 0x274) = (asFloat(Member(FVector, y, frame + 0x274)) + 0.5f * asFloat(chara->chara.shopTalkScale)).bits;
        int n11 = frame + 0x154;
        Pointer<FVector>(frame + 0x250)->x = (7.5f * sinf(asFloat(Member(EdMoveCharaFrame, rotation.y, uint32_t(n11))))).bits;
        Member(FVector, y, frame + 0x254) = 0;
        Member(FVector, z, frame + 0x258) = (7.5f * cosf(asFloat(Member(EdMoveCharaFrame, rotation.y, uint32_t(n11))))).bits;
        Member(EdMoveCharaFrame, eventPoly, frame + 0xec) = GetEventPoly(frame + 0x270, frame + 0x250, frame + 0x200, frame + 0x7d0, frame + 0x260, n1_Alloc, i2, 0);
        int n12 = frame + 0x140;
        sceVu0SubVector(frame + 0x170, frame + 0x1c0, n12);
        int n13 = frame + 0x1c4;
        if (asFloat(Member(FVector, y, uint32_t(n13))) < -1000.0f)
            Member(FVector, y, uint32_t(n13)) = Float(1000.0f).bits;
        if (inside && asFloat(Member(FVector, y, uint32_t(n13))) < 0.0f)
        {
            Member(FVector, y, uint32_t(n13)) = 0;
            chara->word11D0 = 1;
        }
        callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->setPositionPtr, int(chara.address), int(frame + 0x1c0), n12);
        Float f12 = asFloat(Member(EdMoveCharaFrame, velocity.y, uint32_t(n10))) + asFloat(*Pointer<uint32_t>(0x2a1a10));
        Member(EdMoveCharaFrame, velocity.y, uint32_t(n10)) = f12.bits;
        if (f12 < -4.0f)
            Member(EdMoveCharaFrame, velocity.y, uint32_t(n10)) = Float(-4.0f).bits;
        callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->setVelocity, int(chara.address), int(frame + 0x1f0));
        if (w.edKeyLock & 2 && (chara->chara.motionState == 3 || w.edViewMode))
            w.edKeyLock &= -3;
        if (chara->word11D0)
        {
            if (asFloat(Member(EdMoveCharaFrame, velocity.y, uint32_t(n10))) < -1.0f)
            {
                w.edKeyLock |= 2;
                chara->chara.motionNo = 9;
                chara->chara.motionFlags = 6;
                chara->chara.motionOverride = Float(-1.0f).bits;
            }
            Pointer<FVector3>(frame + 0x7c0)->x = 0;
            Member(FVector3, y, frame + 0x7c4) = 0;
            Member(FVector3, z, frame + 0x7c8) = 0;
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->setVelocity, int(chara.address), int(frame + 0x7c0));
            w.edKeyLock &= -5;
        }
        else
        {
            w.edKeyLock |= 4;
            if (asFloat(Member(EdMoveCharaFrame, velocity.y, uint32_t(n10))) < -0.5f)
            {
                chara->chara.motionNo = 8;
                chara->chara.motionFlags = 0;
                chara->chara.motionOverride = Float(-1.0f).bits;
            }
        }
        if (!w.edViewMode && !inside)
        {
            CCameraFollow_FollowOn(camera);
            sceVu0CopyVector(frame + 0x280, frame + 0x1c0);
            Pointer<FVector>(frame + 0x280)->x = (asFloat(Pointer<FVector>(frame + 0x280)->x) + 7.0f * asFloat(Pointer<FVector>(frame + 0x170)->x)).bits;
            int n14 = frame + 0x284;
            Member(FVector, y, uint32_t(n14)) = (asFloat(Member(FVector, y, uint32_t(n14))) + (14.0f + (2.0f * asFloat(Member(FVector, y, frame + 0x174)) + asFloat(edMoveReference().y)))).bits;
            int n15 = frame + 0x288;
            Member(FVector, z, uint32_t(n15)) = (asFloat(Member(FVector, z, uint32_t(n15))) + 7.0f * asFloat(Member(FVector, z, frame + 0x178))).bits;
            CCameraFollow_SetFollow(camera, asFloat(Pointer<FVector>(frame + 0x280)->x), asFloat(Member(FVector, y, uint32_t(n14))), asFloat(Member(FVector, z, uint32_t(n15))));
        }
        else
            EyeCamera(viewCamera, chara, inside);
        if (!edMoveCharaInfo().modeFlag && PadDown(2))
        {
            int edViewMode = w.edViewMode;
            if (!edViewMode)
            {
                CCamera_GetPos(camera, frame + 0x290);
                CCamera_GetRef(camera, frame + 0x2a0);
                CCamera_SetPos(viewCamera, frame + 0x290);
                CCamera_SetRef(viewCamera, frame + 0x2a0);
                w.edViewMode = (w.edViewMode != 0 ^ 1) & 255;
                InitEyeCamera(chara);
            }
            else
                w.edViewMode = (edViewMode != 0 ^ 1) & 255;
        }
        Member(EdMoveCharaFrame, onDoor, frame + 0xf0) = 0;
        if (chara->word1230 && int16_t(chara->half1284) == 10)
            Member(EdMoveCharaFrame, onDoor, frame + 0xf0) = 1;
        Member(EdMoveCharaFrame, canMove, frame + 0x100) = 1;
        int canMove = Member(EdMoveCharaFrame, canMove, frame + 0x100);
        int n16 = canMove;
        if (!w.edViewMode && !inside && w.edDebugMove < 2)
        {
            Float distVector2 = Float(1000000);
            Float distVector22 = distVector2;
            CCamera_GetPos(camera, frame + 0x2c0);
            CCamera_GetRef(camera, frame + 0x2e0);
            sceVu0SubVector(frame + 0x300, frame + 0x2e0, frame + 0x2c0);
            sceVu0SubVector(frame + 0x2f0, frame + 0x2c0, frame + 0x300);
            sceVu0Normalize(frame + 0x370, frame + 0x300);
            Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
            int n1_Alloc2 = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
            Float distVector23 = DistVector2(frame + 0x2f0, frame + 0x2e0);
            Float x2 = asFloat(Pointer<FVector>(frame + 0x2c0)->x);
            Pointer<BoxCorners>(frame + 0x390)->maxX = (x2 + distVector23).bits;
            Member(BoxCorners, minX, frame + 0x3a0) = (x2 - distVector23).bits;
            Float z2 = asFloat(Member(FVector, z, frame + 0x2c8));
            Member(BoxCorners, maxZ, frame + 0x398) = (z2 + distVector23).bits;
            Member(BoxCorners, minZ, frame + 0x3a8) = (z2 - distVector23).bits;
            Float y6 = asFloat(Member(FVector, y, frame + 0x2c4));
            Member(BoxCorners, maxY, frame + 0x394) = (100.0f + y6).bits;
            Member(BoxCorners, minY, frame + 0x3a4) = (y6 - 100.0f).bits;
            int pickUpCameraPoly;
            if (edMoveCharaInfo().modeFlag)
                pickUpCameraPoly = CEditGround_PickUpCameraPoly(ground, n1_Alloc2, frame + 0x390, 1);
            else
                pickUpCameraPoly = CEditGround_PickUpCameraPoly(ground, n1_Alloc2, frame + 0x390, 65535);
            int n17 = pickUpCameraPoly;
            if (CheckCameraWidth(n1_Alloc2, n17, frame + 0x2c0, 10.0f, frame + 0x380, 0))
            {
                sceVu0SubVector(frame + 0x3b0, frame + 0x2e0, frame + 0x2c0);
                sceVu0SubVector(frame + 0x3c0, frame + 0x2e0, frame + 0x380);
                Member(FVector, y, frame + 0x3c4) = 0;
                Member(FVector, y, frame + 0x3b4) = 0;
                int n18 = frame + 0x3b0;
                sceVu0Normalize(n18, n18);
                int n19 = frame + 0x3c0;
                sceVu0Normalize(n19, n19);
                sceVu0OuterProduct(frame + 0x3d0, frame + 0x3b0, frame + 0x3c0);
                int n20 = frame + 0x3d4;
                CCameraFollow_AddAngle(camera, 0.5f * asFloat(Member(FVector, y, uint32_t(n20))));
                CCameraFollow_SetAngleSoon(camera, atan2f(-asFloat(Pointer<FVector>(frame + 0x3c0)->x), -asFloat(Member(FVector, z, frame + 0x3c8))));
                Float y7 = asFloat(Member(FVector, y, uint32_t(n20)));
                if (y7 > 0.0f)
                    canMove = 0;
                if (y7 < -0.0f)
                    n16 = 0;
            }
            Pointer<StackArgs>(frame + 0)->arg9 = 0;
            Member(EdMoveCharaFrame, hitCount, frame + 0x11c) = CheckHits(n1_Alloc2, n17, frame + 0x2e0, frame + 0x2f0, 32, frame + 0x3e0, frame + 0x460, 1, *Pointer<uint64_t>(frame + 0));
            sceVu0CopyVector(frame + 0x660, frame + 0x2c0);
            int n21 = frame + 0x308;
            Pointer<FVector>(frame + 0x340)->x = Member(FVector, z, uint32_t(n21));
            Member(FVector, y, frame + 0x344) = 0;
            Member(FVector, z, frame + 0x348) = Pointer<FVector>(frame + 0x300)->x ^ 0x80000000;
            int n22 = frame + 0x340;
            sceVu0Normalize(n22, n22);
            sceVu0ScaleVector(frame + 0x360, frame + 0x340, 100.0f);
            sceVu0AddVector(frame + 0x320, frame + 0x660, frame + 0x360);
            int hit = CheckHit(n1_Alloc2, n17, frame + 0x660, frame + 0x320, frame + 0x2d0, 1, 0);
            if (hit >= 0)
            {
                int n23 = n1_Alloc2 + hit * 80 + 48;
                sceVu0Normalize(n23, n23);
                Float sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x340, n23);
                if (sceVu0InnerProduct2 <= asFloat(*Pointer<uint32_t>(0x2a1894)))
                {
                    if (DistVector2(frame + 0x660, frame + 0x2d0) < 5.0f)
                        canMove = 0;
                }
                else
                    distVector2 = DistVector2(frame + 0x660, frame + 0x2d0);
            }
            Pointer<FVector>(frame + 0x350)->x = Member(FVector, z, uint32_t(n21)) ^ 0x80000000;
            Member(FVector, y, frame + 0x354) = 0;
            Member(FVector, z, frame + 0x358) = Pointer<FVector>(frame + 0x300)->x;
            int n24 = frame + 0x350;
            sceVu0Normalize(n24, n24);
            sceVu0ScaleVector(frame + 0x360, frame + 0x350, 100.0f);
            sceVu0AddVector(frame + 0x330, frame + 0x660, frame + 0x360);
            int hit2 = CheckHit(n1_Alloc2, n17, frame + 0x660, frame + 0x330, frame + 0x2d0, 1, 0);
            if (hit2 >= 0)
            {
                int n25 = n1_Alloc2 + hit2 * 80 + 48;
                sceVu0Normalize(n25, n25);
                Float sceVu0InnerProduct3 = sceVu0InnerProduct(frame + 0x350, n25);
                if (sceVu0InnerProduct3 <= asFloat(*Pointer<uint32_t>(0x2a1894)))
                {
                    if (DistVector2(frame + 0x660, frame + 0x2d0) < 5.0f)
                        n16 = 0;
                }
                else
                    distVector22 = DistVector2(frame + 0x660, frame + 0x2d0);
            }
            if (int(Member(EdMoveCharaFrame, hitCount, frame + 0x11c)) > 0)
            {
                w.edMoveRange = Float(80.0f).bits;
                int n26 = -1;
                for (int i4 = 0; turn(i4 < int(Member(EdMoveCharaFrame, hitCount, frame + 0x11c))); i4++)
                {
                    sceVu0SubVector(frame + 0x310, (i4 << 4) + (frame + 0) + 1120, frame + 0x2c0);
                    if (sceVu0InnerProduct(frame + 0x300, frame + 0x310) < 0.0f)
                        break;
                    n26 = i4;
                }
                if (n26 >= 0)
                {
                    Member(EdMoveCharaFrame, canMove, frame + 0x100) = 0;
                    Member(EdMoveCharaFrame, hitOffset, frame + 0x130) = n26 << 2;
                    int n27 = Member(EdMoveCharaFrame, hitOffset, frame + 0x130) + (frame + 0) + 992;
                    int n28 = *Pointer<uint32_t>(n27);
                    sceVu0CopyVector(frame + 0x670, n1_Alloc2 + n28 * 80 + 48);
                    if (sceVu0InnerProduct(frame + 0x370, frame + 0x670) > 0.0f)
                    {
                        int n29 = n26 + 1;
                        if (n29 < int(Member(EdMoveCharaFrame, hitCount, frame + 0x11c)))
                        {
                            Member(EdMoveCharaFrame, hitPoint, frame + 0x120) = (n29 << 4) + (frame + 0) + 1120;
                            Float distVector24 = DistVector2(frame + 0x2c0, Member(EdMoveCharaFrame, hitPoint, frame + 0x120));
                            int n30 = (n26 << 4) + (frame + 0) + 1120;
                            if (distVector24 - DistVector2(frame + 0x2c0, n30) < 0.0f)
                            {
                                int hitPolys = Pointer<EdMoveCharaFrame>(Member(EdMoveCharaFrame, hitOffset, frame + 0x130) + (frame + 0))->hitPolys[1];
                                CameraAutoMove(camera, n1_Alloc2 + hitPolys * 80, Member(EdMoveCharaFrame, hitPoint, frame + 0x120), distVector2, distVector22);
                            }
                            else
                            {
                                int n31 = *Pointer<uint32_t>(n27);
                                CameraAutoMove(camera, n1_Alloc2 + n31 * 80, n30, distVector2, distVector22);
                            }
                        }
                        else
                        {
                            int n32 = *Pointer<uint32_t>(n27);
                            int n33 = (n26 << 4) + (frame + 0) + 1120;
                            CameraAutoMove(camera, n1_Alloc2 + n32 * 80, n33, distVector2, distVector22);
                            sceVu0CopyVector(frame + 0x2b0, n33);
                        }
                    }
                }
                else
                {
                    int hitPolys2 = Member(EdMoveCharaFrame, hitPolys[0], frame + 0x3e0);
                    sceVu0CopyVector(frame + 0x680, n1_Alloc2 + hitPolys2 * 80 + 48);
                    if (sceVu0InnerProduct(frame + 0x300, frame + 0x680) < 0.0f)
                    {
                        int hitPolys3 = Member(EdMoveCharaFrame, hitPolys[0], frame + 0x3e0);
                        CameraAutoMove(camera, n1_Alloc2 + hitPolys3 * 80, frame + 0x460, distVector2, distVector22);
                        Member(EdMoveCharaFrame, canMove, frame + 0x100) = 0;
                    }
                }
            }
            sceVu0CopyVector(frame + 0x2f0, frame + 0x2c0);
            Member(FVector, y, frame + 0x2f4) = (asFloat(Member(FVector, y, frame + 0x2f4)) + 15.0f).bits;
            int hitVertical = CheckHitVertical(n1_Alloc2, n17, frame + 0x2f0, -100.0f, frame + 0x2d0, 0);
            if (hitVertical >= 0)
            {
                sceVu0Normalize(frame + 0x690, n1_Alloc2 + hitVertical * 80 + 48);
                Float y8 = asFloat(Member(EdMoveCharaFrame, hitPos.y, frame + 0x2d4));
                if (asFloat(Member(FVector, y, frame + 0x2c4)) - y8 < 18.0f)
                {
                    Float y9 = asFloat(Member(FVector, y, frame + 0x694));
                    if (y9 < 0.0f)
                        y9 = -y9;
                    if (y9 > 0.5f)
                    {
                        Float f13 = 18.0f + y8;
                        Member(FVector, y, frame + 0x2c4) = f13.bits;
                        CCameraFollow_SetHeight(camera, f13 - asFloat(Member(FVector, y, frame + 0x2e4)) - asFloat(*Pointer<uint32_t>(0x2a1a08)));
                    }
                }
            }
            Float distance = CCameraFollow_GetDistance(camera);
            if ((distance < asFloat(*Pointer<uint32_t>(0x2a1f18)) * 0.5f || CCameraFollow_GetHeight(camera) > 60.0f) && !Member(EdMoveCharaFrame, onDoor, frame + 0xf0) && int(Member(EdMoveCharaFrame, hitCount, frame + 0x11c)) > 0)
            {
                CCameraFollow_SetDistance(camera, asFloat(*Pointer<uint32_t>(0x2a1f18)));
                CCameraFollow_SetHeight(camera, 10.0f);
                CCameraFollow_SetAngleSoon(camera, CCameraFollow_GetAngle(camera));
                Float f14 = asFloat(*Pointer<uint32_t>(0x2a1a24));
                CCameraFollow_AddAngle(camera, f14);
                if (w.mapNo == 35 && asFloat(Member(FVector, z, frame + 0x2c8)) > 200.0f)
                {
                    f14 = asFloat(*Pointer<uint32_t>(0x2a1a24));
                    CCameraFollow_SetAngleSoon(camera, f14);
                }
                callAt<void>(Pointer<CCameraVtbl>(camera->vtable)->step, int(camera.address), int(-1), Float(f14));
            }
        }
        if (!w.edViewMode && !inside)
        {
            int n34 = 0;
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
                CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a19e0)) * -rXf);
            if (rXf < 0.0f && n16)
                CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a19e0)) * -rXf);
            if (0.0f == rXf)
            {
                if (canMove && PadOn(8))
                    CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a1a28)));
                else if (n16 && PadOn(4))
                    CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a1968)));
                else
                    n34 = 1;
            }
            Float distance2 = CCameraFollow_GetDistance(camera);
            if (distance2 > asFloat(w.edMoveRange))
            {
                Float distance3 = CCameraFollow_GetDistance(camera);
                CCameraFollow_AddDistance(camera, -(distance3 - asFloat(w.edMoveRange)) / 10.0f);
            }
            Float distance4 = CCameraFollow_GetDistance(camera);
            if (distance4 < asFloat(*Pointer<uint32_t>(0x2a1f18)))
            {
                Float distance5 = CCameraFollow_GetDistance(camera);
                CCameraFollow_AddDistance(camera, -(distance5 - asFloat(*Pointer<uint32_t>(0x2a1f18))) / 10.0f);
            }
            if (n34)
            {
                Float f15 = lXf;
                if (lYf > asFloat(*Pointer<uint32_t>(0x2a1a20)))
                {
                    if (lXf >= 0.0f && lXf < 0.5f)
                        lXf = 0.5f;
                    if (lXf <= 0.0f && lXf > -0.5f)
                        lXf = -0.5f;
                    if (!canMove)
                        lXf = 0.5f;
                    if (!n16)
                        lXf = -0.5f;
                }
                Float distVector = DistVector(frame + 0x170);
                Float f16 = lXf * (distVector / asFloat(*Pointer<uint32_t>(0x2a19ec)) / 2.0f);
                if (f16 > asFloat(*Pointer<uint32_t>(0x2a1870)) && canMove)
                {
                    Float f17 = asFloat(*Pointer<uint32_t>(0x2a19c4));
                    if (f15 < f17)
                        f15 = f17;
                    if (f15 > 1.0f)
                        f15 = 1.0f;
                    CCameraFollow_AddAngle(camera, 2.0f * (asFloat(*Pointer<uint32_t>(0x2a1a28)) * f15));
                }
                if (f16 < asFloat(*Pointer<uint32_t>(0x2a1a2c)) && n16)
                {
                    Float f18 = asFloat(*Pointer<uint32_t>(0x2a1a30));
                    if (f15 > f18)
                        f15 = f18;
                    if (f15 < -1.0f)
                        f15 = -1.0f;
                    CCameraFollow_AddAngle(camera, 2.0f * (asFloat(*Pointer<uint32_t>(0x2a1a28)) * f15));
                }
            }
            if (Member(EdMoveCharaFrame, canMove, frame + 0x100))
                CCameraFollow_SetDistance(camera, asFloat(*Pointer<uint32_t>(0x2a1f18)));
            if (!w.edDebugCamera)
            {
                if (CCameraFollow_GetHeight(camera) > 60.0f)
                    CCameraFollow_SetHeight(camera, 60.0f);
                Float f19 = 5.0f;
                if (Member(EdMoveCharaFrame, onDoor, frame + 0xf0))
                    f19 = 35.0f;
                if (CCameraFollow_GetHeight(camera) < f19)
                    CCameraFollow_SetHeight(camera, f19);
                if (CCameraFollow_GetHeight(camera) > 5.0f)
                {
                    Float f20 = CCameraFollow_GetHeight(camera) - f19;
                    Float f21 = f20 * asFloat(*Pointer<uint32_t>(0x2a1a34));
                    Float f22 = asFloat(*Pointer<uint32_t>(0x2a1a38));
                    if (f21 < f22)
                        f21 = f22;
                    if (f21 > 0.5f)
                        f21 = 0.5f;
                    CCameraFollow_AddHeight(camera, -f21);
                }
            }
            else
            {
                if (PadOn(4096))
                    edMoveReference().y = (asFloat(edMoveReference().y) + 2.0f).bits;
                if (PadOn(16384))
                    edMoveReference().y = (asFloat(edMoveReference().y) - 2.0f).bits;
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
                int n35 = callAt<int>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getRotation, int(chara.address));
                uint64_t fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(n35 + 4)));
                Float dptofp2 = dptofp(dpsub(fptodp2, *Pointer<uint64_t>(0x2a1808)));
                Float angle = CCameraFollow_GetAngle(camera);
                int angleCmp = AngleCmp(dptofp2, angle, asFloat(*Pointer<uint32_t>(0x2a1870)));
                if (angleCmp < 0)
                {
                    if (canMove)
                        CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a1a44)));
                    else
                        w.edMovePressWait = 0;
                }
                if (angleCmp > 0)
                {
                    if (n16)
                        CCameraFollow_AddAngle(camera, asFloat(*Pointer<uint32_t>(0x2a1870)));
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
        int edSearchNearNPC = EdSearchNearNPC(chara, 0x1d25b90, 10);
        if (edSearchNearNPC >= 0)
        {
            int n36 = edSearchNearNPC * 33;
            Member(CNPCharacter, word1468, uint32_t(n36 * 160 + 0x1d26ff8)) = 1;
        }
        if (!edMoveCharaInfo().modeFlag)
        {
            int n37 = 0;
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getPositionPtr, int(chara.address), int(frame + 0x6a0));
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getRotationPtr, int(chara.address), int(frame + 0x6b0));
            int n38 = -1;
            int n39 = -1;
            edMoveCharaInfo().eventHit = 0;
            if (EdGetEvent(edMoveCharaInfo().eventPoints, edMoveCharaInfo().eventPointsNum, 0x1d196a0, frame + 0x6a0, frame + 0x6b0, scale))
            {
                if (Pointer<EdEventParam>(0x1d196a0)->kind == 2 && PadDown(64) && (!w.edViewMode || inside))
                {
                    int side = Pointer<EdEventPoint>(Pointer<EdEventParam>(0x1d196a0)->point)->side;
                    int edCheckGetItem = EdCheckGetItem(side);
                    if (!edCheckGetItem)
                    {
                        EdSetMapFlag(Pointer<EdEventPoint>(Pointer<EdEventParam>(0x1d196a0)->point)->mapFlag, 1);
                        int n40 = -1;
                        if (GetAddAttachItem(Pointer<EdEventPoint>(Pointer<EdEventParam>(0x1d196a0)->point)->side))
                            n40 = rand() % 3 + 1;
                        EdGetItem(side, Pointer<EdEventPoint>(Pointer<EdEventParam>(0x1d196a0)->point)->value20, n40);
                        EdItemGetMes(side, Pointer<EdEventPoint>(Pointer<EdEventParam>(0x1d196a0)->point)->value20, n40, 40);
                        EdSetOpenItemBox(0x1d196b0, 0x1d196d0);
                        SndSePlay(153, -1, 0);
                    }
                    else
                    {
                        DontGetItemMes(edCheckGetItem);
                        SndSePlay(153, -1, 0);
                    }
                }
                int kind = Pointer<EdEventParam>(0x1d196a0)->kind;
                if (kind == 3)
                {
                    int side2 = Pointer<EdEventPoint>(Pointer<EdEventParam>(0x1d196a0)->point)->side;
                    if (side2 > 0)
                        n38 = side2;
                }
                if (kind == 4 || kind == 5)
                {
                    edEventInfo().exclamationMark = 1;
                    if (PadDown(64) && (inside || !w.edViewMode))
                    {
                        EdInitHashigo(0x1d3d1d0, 0x1d196a0);
                        n39 = 1;
                    }
                }
                n37 = 1;
                edMoveCharaInfo().eventHit = 1;
            }
            if (edSearchNearNPC >= 10)
                edSearchNearNPC = -1;
            if (!n37 && (!w.edViewMode || inside) && edSearchNearNPC >= 0)
            {
                int n41 = edSearchNearNPC * 144;
                int n42 = n41 + 0x1d32a30;
                if (int(*Pointer<uint32_t>(n42)) > 0 && *Pointer<uint32_t>(n41 + 0x1d32a34))
                {
                    int n43 = edSearchNearNPC * 33;
                    if (EdTalkModeInit(n43 * 160 + 0x1d25b90, -1))
                    {
                        n38 = *Pointer<uint32_t>(n42);
                        n37 = 1;
                    }
                }
            }
            if (!n37 && PadDown(64) && (!w.edViewMode || inside) && !Member(EdMoveCharaFrame, eventLock, frame + 0xd0))
            {
                if (edSearchNearNPC < 0)
                {
                    int eventPoly = Member(EdMoveCharaFrame, eventPoly, frame + 0xec);
                    if (eventPoly > 0)
                    {
                        n38 = eventPoly;
                        n37 = 1;
                    }
                }
                else
                {
                    int n44 = edSearchNearNPC * 33;
                    if (EdTalkModeInit(n44 * 160 + 0x1d25b90, -1))
                    {
                        n38 = 256;
                        n37 = 1;
                    }
                }
            }
            edMoveCharaInfo().event = n38;
            edMoveCharaInfo().systemEvent = n39;
            edMoveCharaInfo().started = n37;
        }
        Float f23 = -1.0f;
        Float f24 = -1.0f;
        int n45 = 0;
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
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getPositionPtr, int(chara.address), int(frame + 0x6c0));
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getRotationPtr, int(chara.address), int(frame + 0x6d0));
            FishLineGetUki(frame + 0x6e0);
            int fishingFishStatus = FishingFishStatus(frame + 0x7d4);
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
                        chara->chara.motionNo = 0;
                        chara->chara.motionFlags = 0;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                    }
                    if (EdPadDown(128, 65535))
                    {
                        edMoveCharaInfo().event = 134;
                        edMoveCharaInfo().systemEvent = -1;
                        edMoveCharaInfo().started = 1;
                        chara->chara.motionNo = 0;
                        chara->chara.motionFlags = 0;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                    }
                    f23 = 1.0f;
                    break;
                case 2:
                    chara->chara.motionNo = 4;
                    chara->chara.motionFlags = 6;
                    chara->chara.motionOverride = Float(-1.0f).bits;
                    w.edFishState = 3;
                    w.edMoveStateFrames = 0;
                    break;
                case 3:
                    w.edKeyLock = 1;
                    if (w.edMoveStateFrames == 90)
                        SndSePlay3(400, frame + 0x140, -1.0f, -1.0f);
                    if (chara->chara.motionState == 3)
                    {
                        chara->chara.motionNo = 5;
                        chara->chara.motionFlags = 0;
                        chara->chara.motionOverride = Float(-1.0f).bits;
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
                        chara->chara.motionNo = 5;
                        chara->chara.motionFlags = 0;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                    }
                    else if (edMoveFishFrames < 1200)
                    {
                        chara->chara.motionNo = 14;
                        chara->chara.motionFlags = 0;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                    }
                    else
                    {
                        if (edMoveFishFrames == 1200)
                        {
                            chara->chara.motionNo = 15;
                            chara->chara.motionFlags = 6;
                            chara->chara.motionOverride = Float(-1.0f).bits;
                        }
                        if (w.edMoveFishFrames >= 1251 && chara->chara.motionState == 3)
                        {
                            chara->chara.motionNo = 5;
                            chara->chara.motionFlags = 4;
                            chara->chara.motionOverride = Float(-1.0f).bits;
                            w.edMoveFishFrames = 0;
                        }
                    }
                    Float f25 = -CGamePad_GetLXf(0x1cbc540);
                    int n46 = frame + 0x6d4;
                    Float y10 = asFloat(Member(EdMoveCharaFrame, cameraTurn.y, uint32_t(n46)));
                    Float f26 = y10 + asFloat(*Pointer<uint32_t>(0x2a1870)) * f25;
                    Float f27 = asFloat(*Pointer<uint32_t>(0x2a1a50));
                    Member(EdMoveCharaFrame, cameraTurn.y, uint32_t(n46)) = AngleInterpolate(y10, f26, f27, 0).bits;
                    callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->setRotationPtr, int(chara.address), int(frame + 0x6d0), Float(y10), Float(f26), Float(f27));
                    if (0.0f != f25)
                    {
                        w.edMoveFishFrames = 0;
                        chara->chara.motionNo = 13;
                        chara->chara.motionFlags = 0;
                        chara->chara.motionOverride = Float(-1.0f).bits;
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
                        chara->chara.motionNo = 7;
                        chara->chara.motionFlags = 6;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                        w.edMoveStateFrames = 0;
                    }
                    w.edMoveFishFrames++;
                    n45 = 1;
                    break;
                }
                case 5:
                {
                    if (w.edMoveStateFrames == 40)
                    {
                        FishLineGetHook(frame + 0x6f0);
                        Float f28 = 5.0f + FishingGetWaterLevel();
                        if (asFloat(Member(EdMoveCharaFrame, hookPos.y, frame + 0x6f4)) < f28)
                            SndSePlay3(402, frame + 0x6e0, -1.0f, -1.0f);
                    }
                    if (chara->chara.motionState == 3)
                    {
                        chara->chara.motionNo = 0;
                        chara->chara.motionFlags = 0;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                        w.edFishState = 1;
                        w.edMoveFishFrames = 0;
                    }
                    int edMoveStateFrames = w.edMoveStateFrames;
                    if (edMoveStateFrames >= 31)
                        f23 = asFloat(*Pointer<uint32_t>(0x2a1a14)) * Float(edMoveStateFrames - 30);
                    if (f23 > 1.0f)
                        f23 = 1.0f;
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
                        chara->chara.motionNo = 6;
                        chara->chara.motionFlags = 6;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                        w.edMoveStateFrames = 0;
                        SndSePlay3(402, frame + 0x6e0, -1.0f, -1.0f);
                        if (rand() % 100 < 20)
                        {
                            EdFishingLostEsaMes();
                            FishingDeleteEsa();
                        }
                    }
                    int rand2 = rand();
                    Float f29 = asFloat(*Pointer<uint32_t>(0x2a1a54)) * Float(rand2) / 2.1474836e+09f;
                    if (f29 < asFloat(*Pointer<uint32_t>(0x2a1a44)))
                    {
                        FishLineGetUki(frame + 0x700);
                        Member(EdMoveCharaFrame, floatPos.y, frame + 0x704) = FishingGetWaterLevel().bits;
                        CGamePad_SetVibration(0x1cbc540, 1, 80, 2);
                        EffectHamon(0x2a2838, frame + 0x700, 10.0f);
                    }
                    FishPullHook(f29);
                    n45 = 1;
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
                            SndSePlay3(400, frame + 0x140, -1.0f, -1.0f);
                            w.edFishState = 10;
                            chara->chara.motionNo = 12;
                            chara->chara.motionFlags = 2;
                            chara->chara.motionOverride = Float(-1.0f).bits;
                            FishingBattleFish(Member(EdMoveCharaFrame, fishStatus, frame + 0x7d4));
                            int fishFileName = GetFishFileName(FishingFishKind(Member(EdMoveCharaFrame, fishStatus, frame + 0x7d4)));
                            if (fishFileName)
                            {
                                StartReadBG();
                                LoadFileBG(fishFileName, w.readBuffer, 0);
                            }
                            w.edMoveStateFrames = 0;
                        }
                        int rand3 = rand();
                        Float f30 = -(asFloat(*Pointer<uint32_t>(0x2a1870)) + asFloat(*Pointer<uint32_t>(0x2a1a5c)) * Float(rand3) / 2.1474836e+09f);
                        if (f30 < asFloat(*Pointer<uint32_t>(0x2a1a60)))
                            CGamePad_SetVibration(0x1cbc540, 1, 100, 10);
                        FishPullHook(f30);
                        n45 = 1;
                    }
                    break;
                case 8:
                    w.edFishState = 11;
                    chara->chara.motionNo = 10;
                    chara->chara.motionFlags = 6;
                    chara->chara.motionOverride = Float(-1.0f).bits;
                    w.edFishMsgCount = 0;
                    n45 = 1;
                    w.edMoveBgm = SndGetBgmVol();
                    SndBgmFadeOut(60, 0);
                    break;
                case 9:
                {
                    if (chara->chara.motionState == 3)
                    {
                        w.edFishState = 1;
                        chara->chara.motionNo = 0;
                        chara->chara.motionFlags = 0;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                        FishingAngleFish(Member(EdMoveCharaFrame, fishStatus, frame + 0x7d4));
                        FishingInitFishStatus();
                        w.edMoveFishFrames = 0;
                    }
                    int edMoveStateFrames2 = w.edMoveStateFrames;
                    if (edMoveStateFrames2 >= 41)
                        f23 = asFloat(*Pointer<uint32_t>(0x2a1a14)) * Float(edMoveStateFrames2 - 40);
                    if (f23 > 1.0f)
                        f23 = 1.0f;
                    break;
                }
                case 10:
                    FishingDeleteEsa();
                    if (w.edMoveStateFrames >= 121 && !ReadBGSync())
                    {
                        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                        int data = 0;
                        CDataAlloc2_1_construct2(frame + 0x710, -1);
                        if (readBGFile)
                        {
                            data = readBGFile->data;
                            int used = edVillagerBuffer().used;
                            Pointer<CDataAlloc2>(frame + 0x710)->base = edVillagerBuffer().base + (used << 4);
                            Member(CDataAlloc2, size, frame + 0x71c) = edVillagerBuffer().size - used;
                            Member(CDataAlloc2, used, frame + 0x718) = 0;
                        }
                        w.edFishState = 8;
                        chara->chara.motionNo = 6;
                        chara->chara.motionFlags = 6;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                        FishingBattleToAngleFish(data, frame + 0x710);
                        SndSePlay(403, -1, 0);
                    }
                    CGamePad_SetVibration(0x1cbc540, 1, rand() % 40 + 80, 10);
                    n45 = 1;
                    break;
                case 11:
                    CCameraFollow_SetAngle(camera, AngleLimit(asFloat(Member(EdMoveCharaFrame, cameraTurn.y, frame + 0x6d4))));
                    CCameraFollow_SetHeight(camera, 10.0f);
                    CCameraFollow_SetDistance(camera, 40.0f);
                    callAt<void>(Pointer<CCameraVtbl>(camera->vtable)->step, int(camera.address), int(-1), Float(40.0f));
                    if (chara->chara.motionNo == 10)
                    {
                        if (chara->chara.motionState == 3)
                        {
                            chara->chara.motionNo = 8;
                            chara->chara.motionFlags = 0;
                            chara->chara.motionOverride = Float(-1.0f).bits;
                            SndSPSePlay(47, -1);
                        }
                    }
                    else
                    {
                        int edFishMsgCount = w.edFishMsgCount;
                        if (edFishMsgCount == 2)
                        {
                            SndBgmFadeIn(60, w.edMoveBgm, 0);
                            chara->chara.motionNo = 0;
                            chara->chara.motionFlags = 0;
                            chara->chara.motionOverride = Float(-1.0f).bits;
                            w.edFishState = 12;
                            chara->chara.motionNo = 9;
                            chara->chara.motionFlags = 6;
                            chara->chara.motionOverride = Float(-1.0f).bits;
                            w.edMoveStateFrames = 0;
                        }
                        else if (edFishMsgCount != 1)
                        {
                            if (!edFishMsgCount)
                            {
                                int fishingGetAngleFishSize = FishingGetAngleFishSize(frame + 0x7d8, frame + 0x7dc);
                                if (fishingGetAngleFishSize < 0)
                                    w.edFishMsgCount = 2;
                                else
                                {
                                    if (fishingGetAngleFishSize == 5 || fishingGetAngleFishSize == 17)
                                    {
                                        int n47 = w.saveDataPtr + 0x12f94;
                                        Member(CSaveData, mardanCatches, uint32_t(n47))++;
                                        SetFishMardanGarayanNum(1);
                                    }
                                    CSaveData_AddFishingPoint(w.saveDataPtr, Member(EdMoveCharaFrame, fishFp, frame + 0x7dc));
                                    CSaveData_SetFishingRank(w.saveDataPtr, fishingGetAngleFishSize, Float(int(Member(EdMoveCharaFrame, fishSize, frame + 0x7d8))));
                                    w.edFishMsgCount++;
                                    editMes1().textVars[0] = GetFishMsgNo(fishingGetAngleFishSize);
                                    editMes1().numbers[0] = Member(EdMoveCharaFrame, fishSize, frame + 0x7d8);
                                    editMes1().numbers[1] = Member(EdMoveCharaFrame, fishFp, frame + 0x7dc);
                                    editMes1().numbers[2] = Pointer<CSaveData>(w.saveDataPtr)->fishingPoints;
                                    editMes1().tailOn = 0;
                                    editMes1().anchorMode = 1;
                                    ClsMes_MakeMesWin(0x1d1b550, 2000);
                                    editMes1().anchorMode = 1;
                                    ClsMes_AutoSet(0x1d1b550, frame + 0x720);
                                }
                            }
                        }
                        else if (EdMenuLoop(0x1d1b550))
                        {
                            editMes1().anchorMode = 1;
                            w.edFishMsgCount++;
                        }
                    }
                    f24 = 1.0f;
                    break;
                default:
                    CCameraFollow_SetAngle(camera, AngleLimit(asFloat(Member(EdMoveCharaFrame, cameraTurn.y, frame + 0x6d4))));
                    CCameraFollow_SetHeight(camera, 10.0f);
                    CCameraFollow_SetDistance(camera, 30.0f);
                    callAt<void>(Pointer<CCameraVtbl>(camera->vtable)->step, int(camera.address), int(-1), Float(30.0f));
                    if (w.edMoveStateFrames == 120)
                    {
                        FishingDeleteAngleFish();
                        SndSePlay(404, -1, 0);
                    }
                    if (chara->chara.motionState == 3)
                    {
                        chara->chara.motionNo = 0;
                        chara->chara.motionFlags = 0;
                        chara->chara.motionOverride = Float(-1.0f).bits;
                        w.edFishState = 0;
                        FishingDeleteAngleFish();
                        FishingAngleFish(-1);
                        FishingInitFishStatus();
                    }
                    f23 = 1.0f;
                    f24 = 1.0f;
                    break;
                }
            }
            if (n45)
            {
                FishLineGetUki(frame + 0x730);
                int n48 = frame + 0x730;
                sceVu0AddVector(n48, n48, frame + 0x140);
                int n49 = frame + 0x730;
                sceVu0ScaleVector(n49, n49, 0.5f);
                CCameraFollow_SetFollow(camera, asFloat(Pointer<FVector>(frame + 0x730)->x), asFloat(Member(FVector, y, frame + 0x734)), asFloat(Member(FVector, z, frame + 0x738)));
            }
            w.edMoveStateFrames++;
        }
        else
            w.edFishState = 0;
        callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->step, int(chara.address));
        if (!w.edViewMode)
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->shadowStep, int(chara.address));
        if (!w.edViewMode)
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->clothStep, int(chara.address), 0);
        if (w.edViewMode)
        {
            chara->chara.motionNo = 0;
            chara->chara.motionFlags = 0;
            chara->chara.motionOverride = Float(-1.0f).bits;
        }
        if (edMoveCharaInfo().modeFlag)
        {
            callAt<void>(Pointer<CCharacterVtbl>(chara->chara.vtable)->getPositionPtr, int(chara.address), int(frame + 0x740));
            if (chara->chara.rootFrame)
            {
                *Pointer<Quad>(frame + 0x750) = *Pointer<Quad>(0x266eb0);
                int frame2 = CFrame_SearchFrame(chara->chara.rootFrame, 0x29a1f8);
                if (frame2)
                    CFrame_GetWorldPosition(frame2, frame + 0x740, frame + 0x750);
                int frame3 = CFrame_SearchFrame(chara->chara.rootFrame, 0x29a200);
                if (frame3)
                    CFrame_GetWorldPosition(frame3, frame + 0x770, frame + 0x750);
                int frame4 = CFrame_SearchFrame(chara->chara.rootFrame, 0x29a208);
                if (frame4)
                    CFrame_GetWorldPosition(frame4, frame + 0x760, frame + 0x750);
                Pointer<CFrame> frame5(CFrame_SearchFrame(chara->chara.rootFrame, 0x29a210));
                if (frame5)
                    frame5->attr.drawFlags = 2;
                Pointer<CFrame> frame6(CFrame_SearchFrame(chara->chara.rootFrame, 0x29a220));
                if (frame6)
                    frame6->attr.drawFlags = 2;
                FishLineSetUki(frame + 0x770, f23);
                FishLineSetHook(frame + 0x760, f24);
            }
            int fishingGetBattleFish = FishingGetBattleFish();
            if (fishingGetBattleFish)
            {
                CFish_GetPosition(fishingGetBattleFish, frame + 0x780);
                FishLineSetHook(frame + 0x780, 1.0f);
            }
            FishLineGetUki(frame + 0x790);
            int n50 = frame + 0x740;
            FishLineStep(n50, n50);
            FishingStepFish();
            FishLineGetUki(frame + 0x7a0);
            Float fishingGetWaterLevel = FishingGetWaterLevel();
            int n51 = frame + 0x7a4;
            Float f31 = asFloat(*Pointer<uint32_t>(n51));
            if (f31 < fishingGetWaterLevel)
            {
                Float y11 = asFloat(Member(EdMoveCharaFrame, floatPos2.y, frame + 0x794));
                if (y11 >= fishingGetWaterLevel)
                {
                    Float f32 = f31 - y11;
                    if (f32 < 0.0f)
                        f32 = -f32;
                    if (f32 > asFloat(*Pointer<uint32_t>(0x2a19f0)))
                    {
                        SndSePlay3(401, frame + 0x7a0, -1.0f, -1.0f);
                        *Pointer<uint32_t>(n51) = FishingGetWaterLevel().bits;
                        EffectHamon(0x2a2838, frame + 0x7a0, 15.0f);
                        EffectHamon(0x2a2838, frame + 0x7a0, 20.0f);
                        EffectHamon(0x2a2838, frame + 0x7a0, 25.0f);
                        EffectHamon(0x2a2838, frame + 0x7a0, 30.0f);
                    }
                }
            }
            Float f33 = asFloat(*Pointer<uint32_t>(n51));
            if (f33 > fishingGetWaterLevel)
            {
                Float y12 = asFloat(Member(EdMoveCharaFrame, floatPos2.y, frame + 0x794));
                if (y12 <= fishingGetWaterLevel)
                {
                    Float f34 = f33 - y12;
                    if (f34 < 0.0f)
                        f34 = -f34;
                    if (f34 > asFloat(*Pointer<uint32_t>(0x2a1870)))
                    {
                        *Pointer<uint32_t>(n51) = FishingGetWaterLevel().bits;
                        EffectHamon(0x2a2838, frame + 0x7a0, 10.0f);
                        EffectHamon(0x2a2838, frame + 0x7a0, 15.0f);
                        EffectHamon(0x2a2838, frame + 0x7a0, 20.0f);
                    }
                }
            }
        }
        EdStepOpenItemBox();
        Float motionFrame = asFloat(chara->chara.motionFrame);
        CCharacter_FootSoundEnable(chara, chara->word11D0);
        CCharacter_SetFootSoundID(chara, int16_t(chara->townFootSound));
        if (w.edViewMode && inside && chara->word11D0)
        {
            if (!w.edMoveStrideSet)
            {
                w.edMoveStride = 0;
                w.edMoveStrideSet = 1;
            }
            Float edMoveStride = asFloat(w.edMoveStride);
            Member(FVector, y, frame + 0x164) = 0;
            Float distVector3 = DistVector(frame + 0x160);
            Float f35 = asFloat(w.edMoveStride) + distVector3;
            w.edMoveStride = f35.bits;
            if (f35 > 10.0f && edMoveStride <= 10.0f)
                SndPlayFootSound(int16_t(chara->townFootSound), 1, frame + 0x140);
            if (asFloat(w.edMoveStride) > 20.0f && edMoveStride <= 20.0f)
                SndPlayFootSound(int16_t(chara->townFootSound), 0, frame + 0x140);
            if (asFloat(w.edMoveStride) > 20.0f)
                w.edMoveStride = 0;
        }
        sceVu0CopyVector(chara.address + 3248, w.editMapList + 2464);
        sceVu0CopyVector(chara.address + 3264, w.editMapList + 2480);
        chara->chara.tintTarget = -1;
        chara->chara.lightDim = 0;
        *Pointer<Quad>(frame + 0x7b0) = *Pointer<Quad>(0x266ec0);
        if (chara->word1230)
        {
            int half1284 = int16_t(chara->half1284);
            if (half1284 != 4 && half1284 != 3)
            {
                if (half1284 == 2)
                    chara->chara.lightDim = 1;
            }
            else
                chara->chara.tintTarget = half1284 - 3;
        }
        edMoveCharaInfo().motionTimeA = nowTime.bits;
        edMoveCharaInfo().motionTimeB = motionFrame.bits;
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
    DC_FUNCTION(0x186ef0, "EdMoveVillager__FP13VILLAGER_INFO", void, EdMoveVillager, (int a0))
    {
        Frame<0x1d0> frame;
        World &w = world();
        int word0C, word18, i, n, n2, n3, partsNo, n4, n5, n6;
        int i2, n7, n8, n9, i3, n10, n11, n12, n13, n14;
        int n1_Alloc, pickUpEditAreaPoly, parts, collisionFrame;
        Pointer<CCharacter> chara;
        Pointer<VillagerInfo> villagerInfo;
        Pointer<EditPartRecord> partsInfo;
        Float distVector2, f, alt, x, z;
        word0C = w.edExchangeInfo.word0C;
        chara = Pointer<CCharacter>(w.edExchangeInfo.chara);
        word18 = w.edExchangeInfo.word18;
        for (i = 0; turn(i < 10); i++)
        {
            n = i * 33;
            n2 = n * 160;
            n3 = n2 + 0x1d27004;
            Member(CNPCharacter, shown, uint32_t(n3)) = 0;
            villagerInfo = Pointer<VillagerInfo>(a0 + i * 144);
            if (villagerInfo->placed)
            {
                sceVu0CopyVector(frame + 0xa0, villagerInfo.address + 112);
                sceVu0CopyVector(frame + 0xb0, villagerInfo.address + 128);
                partsNo = villagerInfo->partsNo;
                if (partsNo < 0 || Member(CNPCharacter, homeReady, uint32_t(n2 + 0x1d27000)))
                {
                    if (partsNo >= 0 && !villagerInfo->walks)
                    {
                        partsInfo = Pointer<EditPartRecord>(CEditPartsInfo_GetPartsInfo(0x1d19bf0, partsNo));
                        if (!partsInfo->inUse || !*Pointer<uint32_t>((villagerInfo->partsEntry << 5) + partsInfo.address + 44))
                            goto L1;
                        Member(CNPCharacter, shown, uint32_t(n3)) = 1;
                        sceVu0CopyVector(frame + 0xa0, villagerInfo.address + 112);
                        sceVu0CopyVector(frame + 0xb0, villagerInfo.address + 128);
                    }
                    else
                    {
                        Member(CNPCharacter, shown, uint32_t(n3)) = 1;
                        sceVu0CopyVector(frame + 0xa0, villagerInfo.address + 112);
                        sceVu0CopyVector(frame + 0xb0, villagerInfo.address + 128);
                    }
                    if (!villagerInfo->walks)
                    {
                        n4 = n2 + 0x1d25b90;
                        CCharacter_SetPosition(n4, frame + 0xa0);
                        CCharacter_SetRotation3(n4, asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, y, frame + 0xb4)), asFloat(Member(FVector, z, frame + 0xb8)));
                    }
                    else
                    {
                        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->getPositionPtr, int(chara.address), int(frame + 0xc0));
                        n5 = n2 + 0x1d25b90;
                        sceVu0CopyVector(frame + 0xd0, n5 + 16);
                        distVector2 = DistVector2(frame + 0xc0, frame + 0xd0);
                        n6 = n2 + 0x1d26d40;
                        Member(CNPCharacter, seqOn, uint32_t(n6)) = 1;
                        if (distVector2 < 20.0f)
                        {
                            Member(CNPCharacter, seqOn, uint32_t(n6)) = 0;
                            Member(CNPCharacter, motionNo, uint32_t(n2 + 0x1d267f8)) = 0;
                            Member(CNPCharacter, motionFlags, uint32_t(n2 + 0x1d267f4)) = 0;
                            Member(CNPCharacter, motionOverride, uint32_t(n2 + 0x1d267f0)) = 0xbf800000;
                        }
                        EdSetVillagerNextPos(n5, villagerInfo, word0C);
                    }
                }
            }
        L1:
            ;
        }
        GetNearVill(word18, chara, 0x1d25b90, frame + 0xe0, frame + 0x110);
        for (i2 = 0; turn(i2 < 2); i2++)
        {
            n7 = (i2 << 2) + (frame + 0);
            f = asFloat(*Pointer<uint32_t>(n7 + 272));
            if (f < 0.0f)
                break;
            if (f < 150.0f)
            {
                n8 = *Pointer<uint32_t>(n7 + 224);
                n9 = n8 * 33;
                Member(CNPCharacter, shown, uint32_t(n9 * 160 + 0x1d27004)) = 1;
            }
        }
        i3 = 0;
        for (;;)
        {
            if (i3 >= 10)
                return;
            loopTurned();
            n10 = i3 * 33;
            n11 = n10 * 160;
            n12 = n11 + 0x1d25b90;
            CNPCharacter_Step(n12);
            CNPCharacter_ShadowStep(n12);
            CCharacter_ClothStep(n12, 0);
            if (Member(CNPCharacter, talkVariants, uint32_t(n11 + 0x1d2700c)))
            {
                sceVu0CopyVector(frame + 0x140, n12 + 16);
                n13 = frame + 0x144;
                n14 = frame + 0x148;
                alt = CEditGround_GetAlt(word0C, asFloat(Pointer<FVector>(frame + 0x140)->x), asFloat(Member(FVector, y, uint32_t(n13))), asFloat(Member(FVector, z, uint32_t(n14))));
                CCharacter_SetPosition3(n12, asFloat(Pointer<FVector>(frame + 0x140)->x), alt, asFloat(Member(FVector, z, uint32_t(n14))));
                CCharacter_FootSoundEnable(n12, 0);
                if (CNPCharacter_CheckDraw(n12))
                {
                    CCharacter_FootSoundEnable(n12, 1);
                    Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
                    n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    pickUpEditAreaPoly = CEditGround_PickUpEditAreaPoly(word0C, n1_Alloc, asFloat(Pointer<FVector>(frame + 0x140)->x), asFloat(Member(FVector, y, uint32_t(n13))), asFloat(Member(FVector, z, uint32_t(n14))));
                    parts = CEditGround_GetParts(word0C, asFloat(Pointer<FVector>(frame + 0x140)->x), asFloat(Member(FVector, y, uint32_t(n13))), asFloat(Member(FVector, z, uint32_t(n14))));
                    if (parts)
                    {
                        x = asFloat(Pointer<FVector>(frame + 0x140)->x);
                        Pointer<BoxCorners>(frame + 0x160)->maxX = (20.0f + x).bits;
                        Member(BoxCorners, minX, frame + 0x170) = (x - 20.0f).bits;
                        z = asFloat(Member(FVector, z, uint32_t(n14)));
                        Member(BoxCorners, maxZ, frame + 0x168) = (20.0f + z).bits;
                        Member(BoxCorners, minZ, frame + 0x178) = (z - 20.0f).bits;
                        Member(BoxCorners, maxY, frame + 0x164) = Float(1000.0f).bits;
                        Member(BoxCorners, minY, frame + 0x174) = Float(-1000.0f).bits;
                        collisionFrame = CMapObject_GetCollisionFrame(parts);
                        if (collisionFrame)
                            pickUpEditAreaPoly += CFrame_PickUpNearPoly(collisionFrame, n1_Alloc + pickUpEditAreaPoly * 80, frame + 0x160);
                    }
                    if (pickUpEditAreaPoly > 0)
                    {
                        Member(FVector, y, uint32_t(n13)) = (asFloat(Member(FVector, y, uint32_t(n13))) + 30.0f).bits;
                        if (GetFootPoly(frame + 0x140, 1000.0f, frame + 0x180, frame + 0x150, n1_Alloc, pickUpEditAreaPoly, 0))
                        {
                            alt = asFloat(*Pointer<uint32_t>(frame + 0x154));
                            CCharacter_SetFootSoundID(n12, int16_t(*Pointer<uint16_t>(frame + 0x1c2)));
                        }
                    }
                    Member(FVector, y, uint32_t(n13)) = alt.bits;
                    CCharacter_SetPosition(n12, frame + 0x140);
                }
            }
            i3++;
        }
    }

    // void EdDrawCharacter(CCharacter *, int, int, CNPCharacter *, int *, int, ED_EVENT_POINT *, int): the town's
    // characters drawn.
    DC_FUNCTION(0x1725f0, "EdDrawCharacter__FP10CCharacteriiP12CNPCharacterPiiP13ED_EVENT_INFO", void, EdDrawCharacter, (Pointer<CCharacter> a0, int a1, int a2, int a3, int a4, int a5, Pointer<EdEventInfo> a6))
    {
        Frame<0x1d0> frame;
        int n = a1;
        int n2 = a5;
        if (*Pointer<uint32_t>(0x2a2738))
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
                    int n3 = i << 2;
                    if (!Pointer<EdEventInfo>(n3 + a6.address)->npcDrawOf[0])
                        *Pointer<uint32_t>(a4 + n3) = 0;
                    if (!Pointer<EdEventInfo>(n3 + a6.address)->npcDrawShadowOf[0])
                    {
                        int n4 = a4 + n3;
                        *Pointer<uint32_t>(n4) &= -3;
                    }
                    else
                        n2 = n2 | 1;
                }
            }
            for (int i2 = 0; turn(i2 < a2 && a4); i2++)
            {
                int n5 = i2 * 33;
                uint32_t n6 = n5 * 160;
                Pointer<CCharacter> character(a3 + n6);
                if (CNPCharacter_CheckDraw(character))
                {
                    int n7 = i2 << 2;
                    if (Pointer<EdEventInfo>(n7 + a6.address)->npcDrawBefore[0])
                    {
                        int n8 = a4 + n7;
                        if (*Pointer<uint32_t>(n8) & 1)
                        {
                            Pointer<CNPCharacter> nPCharacter(n6 + a3);
                            int n9 = nPCharacter->on != 0;
                            if (n9)
                                n9 = nPCharacter->homeReady != 0;
                            if (n9 & 255)
                            {
                                *Pointer<uint32_t>(n8) = 0;
                                Pointer<CNPCharacter> nPCharacter2(n6 + a3);
                                CTextureManager_ReloadTexture(0x1c75870, 0, nPCharacter2->textureGroup);
                                CCharacter_TextureAnime(character, nPCharacter2->textureGroup);
                                callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->draw, int(character.address));
                            }
                        }
                    }
                }
            }
        }
        if (n2)
        {
            MGGetPLight(frame + 0xd0, frame + 0x150);
            sceVu0CopyMatrix(frame + 0x110, frame + 0xd0);
            sceVu0CopyMatrix(frame + 0x190, frame + 0x150);
            EdLimitShadowLight(frame + 0x110, 3.0f);
            MGSetPLight(frame + 0x110, frame + 0x150);
            CTextureManager_ReloadTexture(0x1c75870, 0, 22);
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29a2a0, -1));
            MGBeginDrawShadow(int(texture2->tex0));
            if (n & 2)
                callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->drawShadow, int(a0.address), Float(3.0f));
            for (int i3 = 0; turn(i3 < a2 && a4); i3++)
            {
                if (*Pointer<uint32_t>(a4 + (i3 << 2)) & 2)
                {
                    int n10 = 0;
                    int n11 = i3 * 33;
                    int n12 = n11 * 160;
                    Pointer<CNPCharacter> nPCharacter3(n12 + a3);
                    if (nPCharacter3->on && nPCharacter3->homeReady)
                        n10 = 1;
                    if (n10 & 255)
                    {
                        Pointer<CNPCharacter> nPCharacter4(a3 + n12);
                        callAt<void>(Pointer<CCharacterVtbl>(nPCharacter4->vtable)->drawShadow, int(nPCharacter4.address), n12);
                    }
                }
            }
            MGEndDrawShadow(52);
            MGSetPLight(frame + 0xd0, frame + 0x150);
        }
        if (n & 1)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 8);
            CCharacter_TextureAnime(a0, 8);
            callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->draw, int(a0.address));
        }
        int i4 = 0;
        for (;;)
        {
            if (i4 >= a2)
                return;
            if (!a4)
                return;
            loopTurned();
            int n13 = i4 * 33;
            int n14 = n13 * 160;
            Pointer<CNPCharacter> nPCharacter5(a3 + n14);
            if (CNPCharacter_CheckDraw(nPCharacter5) && *Pointer<uint32_t>(a4 + (i4 << 2)) & 1)
            {
                int n15 = nPCharacter5->on != 0;
                if (n15)
                    n15 = nPCharacter5->homeReady != 0;
                if (n15 & 255)
                {
                    Pointer<CNPCharacter> nPCharacter6(n14 + a3);
                    CTextureManager_ReloadTexture(0x1c75870, 0, nPCharacter6->textureGroup);
                    CCharacter_TextureAnime(nPCharacter5, nPCharacter6->textureGroup);
                    callAt<void>(Pointer<CCharacterVtbl>(Pointer<CCharacter>(nPCharacter5.address)->vtable)->draw, int(nPCharacter5.address));
                }
            }
            i4++;
        }
    }

    // int EdSearchNearNPC(CCharacter *, CNPCharacter *, int): the villager nearest the player (to talk to).
    DC_FUNCTION(0x198cc0, "EdSearchNearNPC__FP10CCharacterP12CNPCharacteri", int, EdSearchNearNPC, (Pointer<CCharacter> a0, int a1, int a2))
    {
        Frame<0x100> frame;
        int n = -1;
        Float f = 0.0f;
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getRotationPtr, int(a0.address), int(frame + 0xc0), a2);
        int i = 0;
        for (;;)
        {
            if (i >= a2)
                return n;
            loopTurned();
            int n2 = i * 33;
            int n3 = n2 * 160;
            Pointer<CNPCharacter> nPCharacter(n3 + a1);
            int n4 = nPCharacter.address + 5188;
            if (int(nPCharacter->talkInfo) >= 0)
            {
                int n5 = nPCharacter->on != 0;
                if (n5)
                    n5 = nPCharacter->homeReady != 0;
                if (n5 & 255)
                {
                    Pointer<CNPCharacter>(n3 + a1)->word1468 = 0;
                    callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getPositionPtr, int(a0.address), int(frame + 0xe0));
                    Pointer<CNPCharacter> nPCharacter2(a1 + n3);
                    callAt<void>(Pointer<CCharacterVtbl>(nPCharacter2->vtable)->getPositionPtr, int(nPCharacter2.address), int(frame + 0xf0));
                    int n6 = frame + 0xe4;
                    int n7 = frame + 0xf4;
                    Float f2 = asFloat(*Pointer<uint32_t>(n6)) - asFloat(*Pointer<uint32_t>(n7));
                    if (f2 < 0.0f)
                        f2 = -f2;
                    if (f2 <= asFloat(a0->shopTalkScale))
                    {
                        *Pointer<uint32_t>(n7) = 0;
                        *Pointer<uint32_t>(n6) = 0;
                        Float distVector2 = DistVector2(frame + 0xe0, frame + 0xf0);
                        if (distVector2 <= 5.0f + asFloat(*Pointer<uint32_t>(0x2a1a48)) * asFloat(Pointer<CNPCharacter>(n3 + a1)->wordB0))
                        {
                            CObject_GetDir(a0, nPCharacter2, frame + 0xb0);
                            int n8 = frame + 0xb8;
                            atan2f(asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, z, uint32_t(n8))));
                            CObject_GetDir(nPCharacter2, a0, frame + 0xb0);
                            Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, z, uint32_t(n8))));
                            callAt<void>(Pointer<CCharacterVtbl>(nPCharacter2->vtable)->getRotationPtr, int(nPCharacter2.address), int(frame + 0xd0));
                            int talkInfo = Member(CNPCharacter, talkInfo, uint32_t(n4));
                            if (!AngleCmp(atan2f2, asFloat(*Pointer<uint32_t>(frame + 0xd4)), asFloat(*Pointer<uint32_t>(0x2a1a4c))) || *Pointer<uint32_t>(talkInfo * 144 + edEventInfo().villagerInfo + 108) || Pointer<CNPCharacter>(n3 + a1)->talkVariants)
                            {
                                if (n < 0)
                                {
                                    f = distVector2;
                                    n = i;
                                }
                                else if (distVector2 < f)
                                {
                                    f = distVector2;
                                    n = i;
                                }
                            }
                        }
                    }
                }
            }
            i++;
        }
    }

    // int GetNearVill(CCamera *, CCharacter *, CNPCharacter *, int *, float *): the villager nearest the camera's view.
    DC_FUNCTION(0x186cf0, "GetNearVill__FP7CCameraP10CCharacterP12CNPCharacterPiPf", void, GetNearVill, (int a0, Pointer<CCharacter> a1, int a2, int a3, int a4))
    {
        Frame<0xb0> frame;
        callAt<void>(Pointer<CCharacterVtbl>(a1->vtable)->getPositionPtr, int(a1.address), int(frame + 0x60), a2, a3, a4);
        CCamera_GetDir(a0, frame + 0x70);
        CCamera_GetPos(a0, frame + 0x90);
        for (int i = 0; turn(i < 10); i++)
        {
            int n = i << 2;
            *Pointer<uint32_t>(a3 + n) = i;
            int n2 = a4 + n;
            *Pointer<uint32_t>(n2) = 0xbf800000;
            int n3 = i * 33;
            Pointer<CNPCharacter> nPCharacter(n3 * 160 + a2);
            int n4 = nPCharacter.address + 5236;
            if (nPCharacter->shown)
            {
                Member(CNPCharacter, shown, uint32_t(n4)) = 0;
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->getPositionPtr, int(nPCharacter.address), int(frame + 0xa0));
                sceVu0SubVector(frame + 0x80, frame + 0xa0, frame + 0x90);
                if (sceVu0InnerProduct(frame + 0x80, frame + 0x70) > 0.0f)
                    *Pointer<uint32_t>(n2) = DistVector2(frame + 0x60, frame + 0xa0).bits;
            }
        }
        int i2 = 0;
        int n5;
        int n6;
        Float f;
        int n7;
        int n8;
        Float f2;
        int n9;
        int n10;
        int n11;
        Float f3;
        for (;;)
        {
            if (i2 >= 9)
                return;
            loopTurned();
            for (int i3 = i2 + 1; turn(i3 < 10); i3++)
            {
                n5 = i3 << 2;
                n6 = a4 + n5;
                f = asFloat(*Pointer<uint32_t>(n6));
                if (f >= 0.0f)
                {
                    n7 = i2 << 2;
                    n8 = a4 + n7;
                    f2 = asFloat(*Pointer<uint32_t>(n8));
                    if (f2 > f || f2 < 0.0f)
                    {
                        n9 = a3 + n7;
                        n10 = *Pointer<uint32_t>(n9);
                        n11 = a3 + n5;
                        *Pointer<uint32_t>(n9) = *Pointer<uint32_t>(n11);
                        *Pointer<uint32_t>(n11) = n10;
                        f3 = asFloat(*Pointer<uint32_t>(n8));
                        *Pointer<uint32_t>(n8) = *Pointer<uint32_t>(n6);
                        *Pointer<uint32_t>(n6) = f3.bits;
                    }
                }
            }
            i2++;
        }
    }

    // int EdEventNPCStep(): the villagers' frame during an event.
    DC_FUNCTION(0x1987d0, "EdEventNPCStep__Fv", void, EdEventNPCStep, ())
    {
        Frame<0x50> frame;
        Pointer<CCharacter> player(edEventInfo().player);
        int clothWind = player->clothWind;
        if (!edEventInfo().npcStop)
        {
            Pointer<FVector3>(frame + 0x40)->x = 0;
            Member(FVector3, y, frame + 0x44) = 0;
            Member(FVector3, z, frame + 0x48) = 0;
            callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->setVelocity, int(player.address), int(frame + 0x40));
            Pointer<CCharacter> player2(edEventInfo().player);
            callAt<void>(Pointer<CCharacterVtbl>(player2->vtable)->step, int(player2.address));
            Pointer<CCharacter> player3(edEventInfo().player);
            callAt<void>(Pointer<CCharacterVtbl>(player3->vtable)->shadowStep, int(player3.address));
        }
        for (int i = 0; turn(i < int(edEventInfo().villagerCount)); i++)
        {
            int n = i * 33;
            int n2 = n * 160;
            *Pointer<uint32_t>(n2 + edEventInfo().villagers + 3224) = clothWind;
            if (!Element(EdEventInfo, npcStopOf, uint32_t((i << 2) + 0x1d3d344)))
            {
                *Pointer<uint32_t>(edEventInfo().villagers + n2 + 4528) = 0;
                Pointer<CNPCharacter> nPCharacter(edEventInfo().villagers + n2);
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->step, int(nPCharacter.address));
                Pointer<CNPCharacter> nPCharacter2(edEventInfo().villagers + n2);
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter2->vtable)->shadowStep, int(nPCharacter2.address));
            }
        }
        if (!edEventInfo().npcStop)
        {
            Pointer<CCharacter> player4(edEventInfo().player);
            callAt<void>(Pointer<CCharacterVtbl>(player4->vtable)->clothStep, int(player4.address), 0);
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int(edEventInfo().villagerCount))
                return;
            loopTurned();
            int n3 = i2 * 33;
            int n4 = n3 * 160;
            *Pointer<uint32_t>(n4 + edEventInfo().villagers + 3224) = clothWind;
            if (!Element(EdEventInfo, npcStopOf, uint32_t((i2 << 2) + 0x1d3d344)))
            {
                Pointer<CNPCharacter> nPCharacter3(edEventInfo().villagers + n4);
                callAt<void>(Pointer<CCharacterVtbl>(nPCharacter3->vtable)->clothStep, int(nPCharacter3.address), 0);
            }
            i2++;
        }
    }

    // EdMoveVillagerSubMap(VILLAGER_INFO *): it calls CCharacter::SetPosition, CCharacter::SetRotation, GetNearVill,
    // CNPCharacter::Step, CNPCharacter::ShadowStep, CCharacter::ClothStep.
    DC_FUNCTION(0x1874b0, "EdMoveVillagerSubMap__FP13VILLAGER_INFO", void, EdMoveVillagerSubMap, (int a0))
    {
        Frame<0xf0> frame;
        World &w = world();
        int chara = w.edExchangeInfo.chara;
        int word18 = w.edExchangeInfo.word18;
        for (int i = 0; turn(i < 10); i++)
        {
            int n = i * 33;
            int n2 = n * 160;
            if (int(Member(CNPCharacter, talkInfo, uint32_t(n2 + 0x1d26fd4))) >= 0)
            {
                int n3 = n2 + 0x1d27004;
                Member(CNPCharacter, shown, uint32_t(n3)) = 0;
                int n4 = n2 + 0x1d25b90;
                int n5 = a0 + i * 144;
                CCharacter_SetPosition(n4, n5 + 112);
                CCharacter_SetRotation(n4, n5 + 128);
                if (Member(CNPCharacter, rootFrame, uint32_t(n2 + 0x1d25c4c)))
                    Member(CNPCharacter, shown, uint32_t(n3)) = 1;
            }
        }
        GetNearVill(word18, chara, 0x1d25b90, frame + 0x90, frame + 0xc0);
        for (int i2 = 0; turn(i2 < 2); i2++)
        {
            int n6 = (i2 << 2) + (frame + 0);
            Float f = asFloat(*Pointer<uint32_t>(n6 + 192));
            if (f < 0.0f)
                break;
            if (f < 150.0f)
            {
                int n7 = *Pointer<uint32_t>(n6 + 144);
                int n8 = n7 * 33;
                Member(CNPCharacter, shown, uint32_t(n8 * 160 + 0x1d27004)) = 1;
            }
        }
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 10)
                return;
            loopTurned();
            int n9 = i3 * 33;
            int n10 = n9 * 160;
            if (int(Member(CNPCharacter, talkInfo, uint32_t(n10 + 0x1d26fd4))) < 0)
                Member(CNPCharacter, shown, uint32_t(n10 + 0x1d27004)) = 1;
            int n11 = n10 + 0x1d25b90;
            CNPCharacter_Step(n11);
            CNPCharacter_ShadowStep(n11);
            CCharacter_ClothStep(n11, 0);
            i3++;
        }
    }

    // EdInitCameraParam(CCameraFollow *): it calls CCameraFollow::SetDistance, CCameraFollow::SetHeight.
    DC_FUNCTION(0x169f80, "EdInitCameraParam__FP13CCameraFollow", void, EdInitCameraParam, (int a0))
    {
        if (!a0)
            return;
        CCameraFollow_SetDistance(a0, asFloat(*Pointer<uint32_t>(0x2a1f18)));
        CCameraFollow_SetHeight(a0, 5.0f);
    }
}
