// The dungeon's play (MoveChara): the pad, the main character's move, the camera, the traps, the deaths, the map
// jumps, the floor's script. Its words left guest RAM for the native world (world.h).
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

    // void MoveChara(): one frame of the dungeon's play (its mode: dunMode): the pad (the menu, the map, the lock-on,
    // the eye camera, the character change), the main character's move by the sticks (the follow camera's angle and
    // height), its collisions (CDungeonMap, PickUpNearPoly), the traps and heal zones, the items in use, the deaths
    // (DeadMes, AllDeadMes), the map jumps (MapJump) and the floor's script (BtSystemScriptLoad, Run, After), the
    // fades, the sounds. Its words left guest RAM for the native world (world.h: dun..., btBoxIndex, mesWinRemake...).
    // It loads the floor's script, which waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_FUNCTION(dun, 0x1db08a0, "MoveChara__Fv", void, MoveChara_dun, ())
    {
        Frame<0x710> frame;
        Pointer<MoveCharaFrame> moveCharaFrame(frame + 0x0);
        Pointer<FVector> dataSlotPos2(frame + 0xb0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> out(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FMatrix> matrix(frame + 0xf0);
        Pointer<FVector> vector3(frame + 0x130);
        Pointer<FMatrix> lWMatrix(frame + 0x140);
        Pointer<FVector> out2(frame + 0x180);
        Pointer<FVector> vector4(frame + 0x190);
        Pointer<FVector> vector5(frame + 0x1a0);
        Pointer<FVector> vector6(frame + 0x1b0);
        Pointer<FVector> vector7(frame + 0x1c0);
        Pointer<FVector> vector8(frame + 0x1d0);
        Pointer<FVector> vector9(frame + 0x1e0);
        Pointer<FVector> vector10(frame + 0x1f0);
        Pointer<FVector> vector11(frame + 0x200);
        Pointer<FVector> vector12(frame + 0x210);
        Pointer<MoveCheckInfo> moveCheckInfo(frame + 0x220);
        Pointer<FVector> position(frame + 0x2f0);
        Pointer<BoxCorners> boxCorners(frame + 0x300);
        Pointer<uint8_t> bytes(frame + 0x320);
        Pointer<FVector> vector13(frame + 0x370);
        Pointer<MoveCheckInfo> moveCheckInfo2(frame + 0x380);
        Pointer<BoxCorners> boxCorners2(frame + 0x450);
        Pointer<uint8_t> bytes2(frame + 0x470);
        Pointer<FVector> vector14(frame + 0x4c0);
        Pointer<FVector> vector15(frame + 0x4d0);
        Pointer<FMatrix> lWMatrix2(frame + 0x4e0);
        Pointer<FVector> vector16(frame + 0x520);
        Pointer<FVector> direction(frame + 0x530);
        Pointer<FVector> out3(frame + 0x540);
        Pointer<FVector> vector17(frame + 0x550);
        Pointer<MoveCheckInfo> moveCheckInfo3(frame + 0x560);
        Pointer<FVector> position2(frame + 0x630);
        Pointer<BoxCorners> boxCorners3(frame + 0x640);
        Pointer<uint8_t> bytes3(frame + 0x660);
        Pointer<FVector> vector18(frame + 0x6b0);
        Pointer<FVector> vector19(frame + 0x6c0);
        Pointer<FVector> rotation(frame + 0x6d0);
        Pointer<int> params(frame + 0x6e0);
        Pointer<FVector> rotation2(frame + 0x700);
        World &w = world();
        if (w.dunEventMode)
        {
            Float projection = edEventInfo().projection;
            if (projection > 0.0f)
                MGSetRenderInfo(projection, 1.0f, Float(65535));
            else
                MGSetRenderInfo(800.0f, 1.0f, Float(65535));
        }
        else
            MGSetRenderInfo(800.0f, 1.0f, Float(65535));
        sceVu0CopyVector(dataSlotPos2, w.dunMainChara + 544);
        Float angleH = CCamera_GetAngleH(w.dunCamera);
        w.dunCameraKeep2 = w.dunCamera.address;
        w.dunCameraKeep = w.dunMainChara;
        Float lXf = CGamePad_GetLXf(GamePad);
        Float f = lXf;
        w.dunCamAngle = lXf;
        Float lYf = CGamePad_GetLYf(GamePad);
        Float rXf = CGamePad_GetRXf(GamePad);
        Float rYf = CGamePad_GetRYf(GamePad);
        *vector = *Pointer<FVector>(0x1dc2770);
        CFrame_GetRotation(charaMain().rootFrame, out);
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix, matrix, moveCharaFrame->rotation.y);
        sceVu0ApplyMatrix(vector2, matrix, vector);
        sceVu0Normalize(AddressOf(g_BtActStatus, dirX), vector2);
        uint64_t cos2 = cos(fptodp(angleH));
        uint64_t dpmul2 = dpmul(fptodp(f), cos2);
        btActStatus().dirX = dptofp(dpadd(dpmul2, fptodp(lYf * sinf(angleH))));
        uint64_t cos3 = cos(fptodp(angleH));
        uint64_t dpmul3 = dpmul(fptodp(lYf), cos3);
        btActStatus().dirZ = dptofp(dpsub(dpmul3, fptodp(f * sinf(angleH))));
        btActStatus().dirY = 0;
        btActStatus().dirW = 0x3f800000;
        if (CGamePad_Down2(GamePad, 64))
            w.dunPaused = w.dunPaused ^ 1;
        if (CGamePad_Down2(GamePad, 128))
        {
            w.btScriptActive = w.btScriptActive ^ 1;
            w.mesAbsDrawOff = w.btScriptActive;
        }
        CGamePad_Down(GamePad, 256);
        int dunMode = w.dunMode;
        switch (dunMode)
        {
        case 0:
            if (CheckTrialEnd())
                w.dunExitDungeon = 1;
            else if (CGamePad_Down(GamePad, 2048))
            {
                printf(0x1dc2ef8 /* "pause!!\n" */, 2048);
                w.dunPlayStarted = 1;
                w.dunPaused = 1;
                w.dunHudFlag3 = 1;
                w.dunHudFlag4 = 1;
                PlayTimeCountFlag(0);
                SndSePlay(1, -1, 0);
                w.dunMode = 155;
            }
            else
            {
                uint64_t cos4 = cos(fptodp(angleH));
                uint64_t dpmul4 = dpmul(fptodp(f), cos4);
                Float dptofp2 = dptofp(dpadd(dpmul4, fptodp(lYf * sinf(angleH))));
                Float velX = dptofp2;
                btActStatus().moveX = dptofp2;
                uint64_t cos5 = cos(fptodp(angleH));
                uint64_t dpmul5 = dpmul(fptodp(lYf), cos5);
                Float dptofp3 = dptofp(dpsub(dpmul5, fptodp(f * sinf(angleH))));
                Float velZ = dptofp3;
                btActStatus().moveZ = dptofp3;
                if (StatusErrCheck(64))
                {
                    velX /= 2.0f;
                    velZ /= 2.0f;
                }
                btActStatus().frozen = 0;
                if (StatusErrCheck(4))
                {
                    f = 0.0f;
                    velX = 0.0f;
                    lYf = 0.0f;
                    velZ = 0.0f;
                    btActStatus().frozen = 1;
                }
                velo().velX = velX;
                velo().velZ = velZ;
                uint64_t cos6 = cos(fptodp(angleH));
                uint64_t dpmul6 = dpmul(fptodp(rXf), cos6);
                velo2().x = dptofp(dpadd(dpmul6, fptodp(rYf * sinf(angleH))));
                uint64_t cos7 = cos(fptodp(angleH));
                uint64_t dpmul7 = dpmul(fptodp(rYf), cos7);
                velo2().z = dptofp(dpsub(dpmul7, fptodp(rXf * sinf(angleH))));
                Float distVector = DistVector(g_velo_2);
                w.dunMoveDist = distVector;
                btActStatus().moveDist = distVector;
                w.dunMoveDist2 = DistVector(g_velo_2);
                btActStatus().word60 = 0;
                if (w.dunTarget)
                {
                    velo().velX = velX;
                    velo().velZ = velZ;
                    if (btActStatus().camFastFrames > 0)
                        CCamera_SetSpeed(w.dunCamera, 32.0f);
                    else
                        CCamera_SetSpeed(w.dunCamera, 14.0f);
                }
                else
                {
                    CCamera_SetSpeed(w.dunCamera, 8.0f);
                    w.dunCamSpeedSet = 0;
                    if (w.dunPulseOn)
                        w.dunMoveScale = Float(3.0f).bits;
                    else
                        w.dunMoveScale = Float(1.45f).bits;
                    Float dunMoveScale = asFloat(w.dunMoveScale);
                    velo().velX = velX * dunMoveScale;
                    velo().velZ = velZ * dunMoveScale;
                }
                if (w.dunMoveDist <= 0.01f)
                    w.dunStatus->word8B08 = 1;
                else
                    w.dunStatus->word8B08 = 0;
                Pointer<CDngStatusData> dunStatus = w.dunStatus;
                if (dunStatus->stockFull)
                {
                    dunStatus->stockFull = 0;
                    w.dunMode = 30;
                    enemyLifeGage().barEnabled = 0;
                    w.dunPaused = 1;
                    SetMIniMapStatus(0);
                    w.dunLockOn = -1;
                    w.dunFloorTitle = 0;
                    SndSePlay(1, -1, 0);
                }
                else
                {
                    if (CGamePad_Down(GamePad, 16))
                    {
                        int flag = 0;
                        if (0.0f == velX && 0.0f == velZ && !btActStatus().attackRunning)
                            flag = 1;
                        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                        if (dunStatus2->hp[dunStatus2->chara] <= 0)
                            flag = 0;
                        if (btActStatus().frozen || flag)
                        {
                            dunStatus2->stockFull = 0;
                            w.dunMode = 30;
                            enemyLifeGage().barEnabled = 0;
                            w.dunPaused = 1;
                            SetMIniMapStatus(0);
                            w.dunLockOn = -1;
                            w.dunFloorTitle = 0;
                            SndSePlay(1, -1, 0);
                            break;
                        }
                    }
                    if ((0.0f != velX || 0.0f != velZ) && (!btActStatus().attackRunning || w.dunStatus->chara == 5))
                    {
                        Float atan2f2 = atan2f(velX, velZ);
                        Float unitRotation2 = unitRotation(w.dunMainChara, atan2f2);
                        CFrame_SetRotation(w.dunMainChara, 0.0f, unitRotation2, 0.0f);
                    }
                    charaMain().keyData->motions[0].step = 0.05f;
                    btActStatus().motion = keyCtrl(f, lYf, charaMain().keyData);
                    Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                    if (dunStatus2->hp[dunStatus2->chara] <= 0)
                        btActStatus().motion = 23;
                    if (btActStatus().hitRecover)
                    {
                        if (w.dunMoveDist >= 0.8f && !dunStatus2->chara)
                            btActStatus().motion = 29;
                        btActStatus().hitRecover--;
                    }
                    int attackGuard = btActStatus().attackGuard;
                    if (attackGuard > 0)
                        btActStatus().attackGuard = attackGuard - 1;
                    if (CGamePad_Down(GamePad, 256) && w.dunStatus->partySize >= 2 && !btActStatus().attackRunning)
                    {
                        dngMessMan().pending = 0;
                        dngMessMan().messageId = -1;
                        dngMessMan().framesLeft = 0;
                        dngMessMan().altWindow = 0;
                        dngMessMan().word20 = 0;
                        dngMessMan().holdFrames = 0;
                        w.dunMoveReset = 0;
                        enemyLifeGage().barEnabled = 0;
                        BtMiniChrSelect_Init(0);
                        w.dunShownChara = w.dunStatus->chara;
                        w.dunMode = 295;
                        autoCamTrial();
                    }
                    else
                    {
                        if (!w.dunMoveStaticSet[0])
                        {
                            w.dunMoveStatic[0] = 0;
                            w.dunMoveStaticSet[0] = 1;
                        }
                        sceVu0CopyVector(vector3, w.dunMainChara + 544);
                        if (w.dunMoveStatic[0] >= 5)
                        {
                            CDungeonMap_checkMask.from(0x1db159c)(w.nowDngMap, vector3->x, vector3->z);
                            w.dunMoveStatic[0] = 0;
                        }
                        w.dunMoveStatic[0]++;
                        if (!btActStatus().attackRunning)
                        {
                            if (CGamePad_Down(GamePad, 32768))
                            {
                                SndSePlay(0, -1, 0);
                                int dunItemSlot = w.dunItemSlot;
                                if (dunItemSlot < 2)
                                    w.dunItemSlot = 3;
                                else
                                    w.dunItemSlot = dunItemSlot - 1;
                                activeItem().selectedSlot = w.dunItemSlot;
                            }
                            if (CGamePad_Down(GamePad, 8192))
                            {
                                SndSePlay(0, -1, 0);
                                int dunItemSlot = w.dunItemSlot;
                                if (dunItemSlot >= 3)
                                    w.dunItemSlot = 1;
                                else
                                    w.dunItemSlot = dunItemSlot + 1;
                                activeItem().selectedSlot = w.dunItemSlot;
                            }
                        }
                        if (CGamePad_Down(GamePad, w.dunMenuButton))
                        {
                            int dunLockOnIndex = w.dunLockOnIndex;
                            if (dunLockOnIndex == -1)
                            {
                                CFrame_GetLWMatrix(w.dunMainChara, lWMatrix);
                                uint64_t fptodp2 = fptodp(atan2f(lWMatrix->m20, lWMatrix->m22));
                                Float dptofp4 = dptofp(dpsub(fptodp2, 0x400921fb54442d18));
                                CCameraFollow_SetAngle(w.dunCamera, dptofp4);
                            }
                            else if (!w.dunTarget)
                            {
                                if (dunLockOnIndex != -1)
                                {
                                    w.dunTarget = 1;
                                    SndSePlay(17, -1, 0);
                                }
                            }
                            else
                            {
                                w.dunTarget = 0;
                                SndSePlay(2, -1, 0);
                            }
                        }
                        if (CGamePad_Down(GamePad, 4) && !btActStatus().frozen && w.dunTarget)
                        {
                            int dunCursorTarget = w.dunCursorTarget;
                            if (dunCursorTarget >= w.dunCursorStep - 1)
                            {
                                w.dunCursorTarget = 0;
                                w.dunCursorStep = SetNearLockOnTarget(0, 0);
                                SndSePlay(17, -1, 0);
                            }
                            else
                            {
                                w.dunCursorTarget = dunCursorTarget + 1;
                                w.dunCursorStep = SetNearLockOnTarget(w.dunCursorTarget, 0);
                                SndSePlay(17, -1, 0);
                            }
                        }
                        if (SetBattleStyle(w.dunNumber, 0) <= 60.0f && 0.0f == velX && 0.0f == velZ)
                            btActStatus().motion = 18;
                        if (w.dunTarget)
                        {
                            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                            int dunLockOnIndex = w.dunLockOnIndex;
                            nowMonstorUnit->units[dunLockOnIndex].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[dunLockOnIndex]), out2);
                            atan2f(dataSlotPos2->x - out2->x, dataSlotPos2->z - out2->z);
                            Float atan2f2 = atan2f(out2->x - dataSlotPos2->x, out2->z - dataSlotPos2->z);
                            if (btActStatus().moveDist <= 0.0f)
                            {
                                Float unitRotation2 = unitRotation(w.dunMainChara, atan2f2);
                                CFrame_SetRotation(w.dunMainChara, 0.0f, unitRotation2, 0.0f);
                            }
                            else
                                CFrame_SetRotation(w.dunMainChara, 0.0f, atan2f2, 0.0f);
                            if (!btActStatus().attackRunning)
                            {
                                btActStatus().motion = 18;
                                charaMain().keyData->motions[18].step = 0.2f;
                                Float atan2f3 = atan2f2 - atan2f(velX, velZ);
                                if (atan2f3 < -3.141592f)
                                    atan2f3 += 6.283184f;
                                if (atan2f3 > 3.141592f)
                                    atan2f3 -= 6.283184f;
                                int motion2 = 18;
                                if (atan2f3 > -1.2f && atan2f3 < 1.2f)
                                    motion2 = 21;
                                if (atan2f3 < -2.6f || atan2f3 > 2.6f)
                                    motion2 = 22;
                                if (atan2f3 > 1.2f && atan2f3 < 2.6f)
                                    motion2 = 19;
                                if (atan2f3 < -1.2f && atan2f3 > -2.6f)
                                    motion2 = 20;
                                if (btActStatus().moveDist > 0.0f)
                                {
                                    btActStatus().motion = motion2;
                                    Float step = 0.2f + btActStatus().moveDist;
                                    if (step >= 1.0f)
                                        step = 1.0f;
                                    charaMain().keyData->motions[motion2].step = step;
                                }
                            }
                        }
                        if (w.dunStatus->chara == 1 && btActStatus().attackKind == 12 && (0.0f != velX || 0.0f != velZ))
                        {
                            Float atan2f2 = atan2f(velX, velZ);
                            Float unitRotation2 = unitRotation(w.dunMainChara, atan2f2);
                            CFrame_SetRotation(w.dunMainChara, 0.0f, unitRotation2, 0.0f);
                        }
                        if (CGamePad_On(GamePad, 8) && w.dunTarget && !btActStatus().frozen && !btActStatus().inHealZone && !btActStatus().attackRunning)
                        {
                            btActStatus().attackRunning = 6;
                            btActStatus().attackKind = 8;
                            w.dunBattleTold = 1;
                        }
                        if (btActStatus().attackRunning == 6)
                        {
                            if (!w.dunTarget)
                            {
                                btActStatus().attackRunning = 0;
                                btActStatus().attackKind = 18;
                            }
                            if (btActStatus().attackKind == 8)
                            {
                                btActStatus().motion = 8;
                                Float f2 = Float(charaMain().keyData->motions[8].endFrame);
                                Float motionFrame = charaMain().motionFrame;
                                if (motionFrame >= f2 - 1.0f && motionFrame < f2)
                                {
                                    btActStatus().attackKind = 9;
                                    btActStatus().motion = 9;
                                    w.dunBattleTold = 1;
                                }
                            }
                            if (btActStatus().attackKind == 9)
                            {
                                btActStatus().motion = 9;
                                btActStatus().word60 = 5;
                                if (!CGamePad_On(GamePad, 8))
                                {
                                    btActStatus().attackKind = 10;
                                    btActStatus().motion = 10;
                                    w.dunBattleTold = 1;
                                }
                            }
                            if (btActStatus().attackKind == 10)
                            {
                                btActStatus().motion = 10;
                                Float f2 = Float(charaMain().keyData->motions[10].endFrame);
                                Float motionFrame = charaMain().motionFrame;
                                if (motionFrame >= f2 - 1.5f && motionFrame < f2)
                                    btActStatus().attackRunning = 0;
                            }
                        }
                        int pendingEvent = w.nowMonstorUnit->pendingEvent;
                        if (pendingEvent != -1)
                        {
                            btEventInfo().nextEvent = pendingEvent;
                            btEventInfo().scriptReload = 1;
                            ResetStatusInfo();
                            w.dunPaused = 1;
                            EdFadeInit();
                            EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                            btEventInfo().fadeBetween = 0;
                            w.dunMode = 550;
                        }
                        else
                        {
                            if (CUserStatus_CheckLife(w.dunStatus) && !btActStatus().attackRunning)
                            {
                                int eventFlag = CMonstorUnit_CheckEventFlag2(w.nowMonstorUnit);
                                if (eventFlag != -1)
                                {
                                    btEventInfo().nextEvent = eventFlag;
                                    btEventInfo().scriptReload = 0;
                                    w.dunMode = 400;
                                    break;
                                }
                            }
                            if (CUserStatus_CheckLife(w.dunStatus) && !btActStatus().attackRunning && CMonstorUnit_GetMonstorNum(w.nowMonstorUnit) <= 0)
                            {
                                int clearEvent = btEventInfo().clearEvent;
                                if (clearEvent != -1)
                                {
                                    btEventInfo().nextEvent = clearEvent;
                                    btEventInfo().scriptReload = btEventInfo().clearReload;
                                    btEventInfo().clearEvent = -1;
                                    btEventInfo().clearReload = 0;
                                    printf(0x1dc2f10 /* "dead script !!\n" */);
                                    w.dunMode = 400;
                                    break;
                                }
                            }
                            Pointer<DngTrapCircle> distTrapCircle = CDungeonMap_DistTrapCircle(w.nowDngMap);
                            if (distTrapCircle)
                            {
                                SetSystemMes(Run_TrapCircle(distTrapCircle) + 300, 150, 8, 0, 0, 0);
                                dngMessMan().holdFrames = 150;
                            }
                            if (CUserStatus_CheckLife(w.dunStatus))
                            {
                                int checkErr = CRandomItem_checkErr(w.dunRandomItem);
                                if (checkErr)
                                {
                                    ClearSystemMes();
                                    if (checkErr == 1)
                                        SetSystemMes(72, 120, 8, 0, 0, 0);
                                    if (checkErr == 2)
                                        SetSystemMes(81, 120, 8, 0, 0, 0);
                                    dngMessMan().holdFrames = 120;
                                    break;
                                }
                                int checkEvent = CRandomItem_checkEvent(w.dunRandomItem);
                                if (checkEvent != -1)
                                {
                                    int n = checkEvent - 195;
                                    if (uint32_t(n) < 12)
                                    {
                                        jumpTable();
                                        switch (n)
                                        {
                                        case 2:
                                        case 4:
                                        case 5:
                                            break;
                                        default:
                                            CDngStatusData_GetItem(w.dunStatus, checkEvent, 0);
                                            BtGetGateKey_Init(checkEvent);
                                            w.dunMode = 510;
                                            goto L1;
                                        }
                                    }
                                    BtGetAttach_Init(w.dunNumber, checkEvent);
                                    dngMessMan().holdFrames = 120;
                                    SndSePlay(223, -1, 0);
                                    autoCamTrial();
                                }
                            }
                        L1:
                            if (CUserStatus_CheckLife(w.dunStatus))
                            {
                                int checkEvent = CStealItem_checkEvent(StealItem);
                                if (checkEvent != -1)
                                {
                                    BtGetAttach_Init(w.dunNumber, checkEvent);
                                    dngMessMan().holdFrames = 120;
                                    SndSePlay(223, -1, 0);
                                    autoCamTrial();
                                }
                            }
                            if (btActStatus().padOn && !btActStatus().frozen)
                            {
                                Pointer<CDungeonEventData> dataSlotPos = CDungeonEventMan_SearchDataSlotPos2(w.dunEventMan, dataSlotPos2);
                                if (dataSlotPos && dataSlotPos->event->hitKind != -1 && dataSlotPos->word3C == w.dunStatus->chara)
                                    dataSlotPos = nullptr;
                                btEventInfo().nextEvent = -1;
                                if (dataSlotPos)
                                {
                                    int word20 = dataSlotPos->event->word20;
                                    if (word20 != -1)
                                    {
                                        btEventInfo().nextEvent = word20;
                                        btEventInfo().scriptReload = dataSlotPos->event->word38;
                                        btEventInfo().eventStarted = 1;
                                        btEventInfo().actionMode = 0;
                                        sceVu0CopyVector(vector4, AddressOf(dataSlotPos, pos));
                                        sceVu0CopyVector(vector5, AddressOf(dataSlotPos, rot));
                                        sceVu0CopyVector(g_BtEventInfo, vector4);
                                        sceVu0CopyVector(AddressOf(g_BtEventInfo, rotX), vector5);
                                    }
                                }
                                if (btEventInfo().nextEvent != -1)
                                {
                                    if (dataSlotPos->event->hitKind != -1 && CGamePad_Down(GamePad, w.dunActionButton))
                                    {
                                        int chara2 = w.dunStatus->chara;
                                        if (chara2 == dataSlotPos->event->hitKind)
                                            dataSlotPos->word3C = chara2;
                                        w.dunMode = 400;
                                        btEventInfo().actionMode = 0;
                                        btEventInfo().charaHelp = 1;
                                    }
                                    if (dataSlotPos->event->word24)
                                    {
                                        EdFadeInit();
                                        EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                                        btEventInfo().eventStarted = 0;
                                        w.dunMode = 500;
                                        break;
                                    }
                                    if (dataSlotPos->word30 && CGamePad_Down(GamePad, 128))
                                    {
                                        w.dunMode = 400;
                                        btEventInfo().actionMode = 2;
                                        break;
                                    }
                                    if (CGamePad_Down(GamePad, w.dunActionButton))
                                    {
                                        w.dunMode = 400;
                                        btEventInfo().actionMode = 1;
                                        break;
                                    }
                                }
                            }
                            if (btActStatus().inHealZone)
                            {
                                btActStatus().attackRunning = 0;
                                btActStatus().effectState = 0;
                                btActStatus().jumping = 0;
                                btActStatus().attackProtect = 0;
                                btActStatus().padOn = 1;
                                btActStatus().attackKind = 0;
                                btActStatus().gauge = 100.0f;
                                btActStatus().ozumondPending = 0;
                                ResetMovePower();
                            }
                            if (CGamePad_Down(GamePad, w.dunActionButton | 128) && !btActStatus().frozen && btActStatus().inHealZone)
                            {
                                SetSystemMes(71, 90, 8, 0, 0, 0);
                                dngMessMan().holdFrames = 90;
                                autoCamTrial();
                                btActStatus().attackRunning = 0;
                                btActStatus().effectState = 0;
                                btActStatus().jumping = 0;
                                btActStatus().attackProtect = 0;
                                btActStatus().padOn = 1;
                                btActStatus().gauge = 100.0f;
                                btActStatus().ozumondPending = 0;
                                ResetMovePower();
                            }
                            else if (CGamePad_Down(GamePad, w.dunActionButton) && btActStatus().floorAttrA == 10 && !btActStatus().frozen && w.dunStatus->chara == 5)
                            {
                                SetSystemMes(80, 90, 8, 0, 0, 0);
                                dngMessMan().holdFrames = 90;
                                autoCamTrial();
                            }
                            else
                            {
                                w.dunTrapIndex = -1;
                                int activeIvent = CDungeonMap_GetActiveIvent(w.nowDngMap, w.dunMainChara);
                                w.btBoxIndex = activeIvent;
                                if (activeIvent != -1 && btActStatus().padOn && !btActStatus().frozen)
                                {
                                    w.dunLockOn = w.nowDngMap->events[w.btBoxIndex].kind;
                                    btEventInfo().eventStarted = 1;
                                    w.dunLockOn2 = 1;
                                }
                                else
                                {
                                    w.btBoxIndex = -1;
                                    w.dunLockOn = -1;
                                    w.dunLockOn2 = 0;
                                }
                                if (CGamePad_Down(GamePad, w.dunActionButton) && !btActStatus().frozen && !btActStatus().bombWait)
                                {
                                    int btBoxIndex = w.btBoxIndex;
                                    if (btBoxIndex != -1 && !btActStatus().hitRecover)
                                    {
                                        int flag = 0;
                                        Pointer<DngMap> nowDngMap = w.nowDngMap;
                                        switch (nowDngMap->events[btBoxIndex].kind)
                                        {
                                        case 2:
                                        {
                                            btActStatus().motion = 0;
                                            int index = nowDngMap->events[btBoxIndex].index;
                                            if (!nowDngMap->treasureBoxes[index].type)
                                            {
                                                int itemTrap = nowDngMap->treasureBoxes[index].itemTrap;
                                                if (itemTrap)
                                                {
                                                    if (itemTrap != 5)
                                                    {
                                                        btEventInfo().nextEvent = 15;
                                                        btEventInfo().scriptReload = 0;
                                                        btEventInfo().itemTrapBox = index;
                                                        btEventInfo().actionMode = 1;
                                                        w.dunMode = 400;
                                                        ResetMovePower();
                                                        flag = 1;
                                                    }
                                                    else
                                                    {
                                                        *vector7 = *Pointer<FVector>(0x1dc2780);
                                                        sceVu0CopyVector(vector6, AddressOf(nowDngMap, events[btBoxIndex].posX));
                                                        sceVu0CopyVector(g_BtEventInfo, vector6);
                                                        sceVu0CopyVector(AddressOf(g_BtEventInfo, rotX), vector7);
                                                        w.nowDngMap->events[w.btBoxIndex].kind = -1;
                                                        btEventInfo().nextEvent = 16;
                                                        btEventInfo().scriptReload = 0;
                                                        btEventInfo().itemTrapBox = index;
                                                        btEventInfo().actionMode = 1;
                                                        w.dunMode = 400;
                                                        ResetMovePower();
                                                        flag = 1;
                                                    }
                                                }
                                                else
                                                {
                                                    w.dunMode = 120;
                                                    flag = 1;
                                                    SndSePlay(1, -1, 0);
                                                }
                                            }
                                            else
                                            {
                                                flag = 1;
                                                w.dunMode = 130;
                                                SndSePlay(1, -1, 0);
                                            }
                                            break;
                                        }
                                        case 3:
                                            btActStatus().motion = 0;
                                            if (nowDngMap->atlaBalls[int(nowDngMap->events[btBoxIndex].index)].active)
                                            {
                                                int chara2 = w.dunStatus->chara;
                                                if (!chara2)
                                                {
                                                    w.dunMode = 140;
                                                    flag = 1;
                                                    SndSePlay(1, -1, 0);
                                                }
                                                else
                                                {
                                                    NotGetAtraMes(int8_t(chara2), 90);
                                                    dngMessMan().holdFrames = 90;
                                                }
                                            }
                                            break;
                                        case 8:
                                        {
                                            int index = nowDngMap->events[btBoxIndex].index;
                                            int unit = nowDngMap->treasureBoxes[index].unit;
                                            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                                            if (unit >= 0 && unit < 17)
                                                nowMonstorUnit->slots[unit].mimicState = 1;
                                            w.nowDngMap->treasureBoxes[index].used = 0;
                                            w.nowDngMap->events[w.btBoxIndex].kind = -1;
                                            flag = 1;
                                            break;
                                        }
                                        }
                                        if (flag)
                                            break;
                                    }
                                    else
                                    {
                                        int chara2 = w.dunStatus->chara;
                                        if (uint32_t(chara2) < 6)
                                        {
                                            jumpTable();
                                            switch (chara2)
                                            {
                                            case 0:
                                                ToanKey_On();
                                                break;
                                            case 1:
                                                BattleActionOn_Jinn();
                                                break;
                                            case 2:
                                                GoroKey_On();
                                                break;
                                            case 3:
                                                BattleActionOn_Ruby();
                                                break;
                                            case 4:
                                                UngagaKey_On();
                                                break;
                                            default:
                                                if (!btActStatus().weaponEffectKind)
                                                    BattleActionOn_Ozumond();
                                                if (btActStatus().weaponEffectKind == 1)
                                                    BattleActionOn_Ozumond_H();
                                                if (btActStatus().weaponEffectKind == 2)
                                                    BattleActionOn_Ozumond_F();
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (btActStatus().attackRunning == 1)
                                {
                                    int chara2 = w.dunStatus->chara;
                                    if (uint32_t(chara2) < 6)
                                    {
                                        jumpTable();
                                        switch (chara2)
                                        {
                                        case 0:
                                            ToanKey_Play();
                                            break;
                                        case 1:
                                            BattleActionPlay_Jinn(CharaMain, 0);
                                            break;
                                        case 2:
                                            GoroKey_Play();
                                            break;
                                        case 3:
                                            BattleActionPlay_Ruby(CharaMain, 0);
                                            break;
                                        case 4:
                                            UngagaKey_Play();
                                            break;
                                        default:
                                            if (!btActStatus().weaponEffectKind)
                                                BattleActionPlay_Ozumond(0);
                                            if (btActStatus().weaponEffectKind == 1)
                                                BattleActionPlay_Ozumond_H(0);
                                            if (btActStatus().weaponEffectKind == 2)
                                                BattleActionPlay_Ozumond_F(0);
                                            break;
                                        }
                                    }
                                }
                                w.dunPulseOn = 0;
                                if (CGamePad_On(GamePad, 128) && !btActStatus().frozen && !w.dunTarget)
                                {
                                    if (!w.debugStatus.setting14)
                                        w.dunPulseOn = 1;
                                    if (!btActStatus().attackRunning && w.dunMode != 240 && btActStatus().padOn)
                                    {
                                        int dunStatus3 = AddressOf(w.dunStatus, packSize).address;
                                        if (CActiveItemPack_CheckStatusType(g_activeItem) == 3)
                                        {
                                            int dunItemSlot = w.dunItemSlot;
                                            if (Element(CDngStatusData, slotCounts, uint32_t(dunItemSlot * 2 + dunStatus3 + 6)) > 0)
                                            {
                                                w.dunPulseOn = 1;
                                                Pointer<CDngStatusData> dunStatus4 = w.dunStatus;
                                                int activeItemUses = dunStatus4->activeItemUses[dunItemSlot - 1] - 1;
                                                dunStatus4->activeItemUses[dunItemSlot - 1] = activeItemUses;
                                                if (activeItemUses <= 0)
                                                {
                                                    DelActiveItem(w.dunItemSlot);
                                                    dngMessMan().messageId = 182;
                                                    dngMessMan().itemName1 = GetCommonItemDataSystemMsg(-1);
                                                    dngMessMan().framesLeft = 180;
                                                    dngMessMan().altWindow = 0;
                                                }
                                            }
                                        }
                                    }
                                }
                                if (CGamePad_Down(GamePad, 128) && !btActStatus().frozen && !btActStatus().attackRunning && w.dunMode != 240 && btActStatus().padOn)
                                {
                                    Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
                                    int checkItemUsed2 = checkItemUsed(w.dunItemSlot - 1);
                                    if (CActiveItemPack_CheckStatusType(g_activeItem) == 2 && checkItemUsed2 && dunStatus3->slotCounts[w.dunItemSlot - 1] > 0)
                                    {
                                        w.dunHudFlag3 = 1;
                                        w.dunHudFlag4 = 1;
                                        btActStatus().attackRunning = 3;
                                        btActStatus().padOn = 0;
                                        btActStatus().attackProtect = 1;
                                        if (activeItem().modelHandle == -1)
                                            activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)]);
                                    }
                                    if (CActiveItemPack_CheckStatusType(g_activeItem) == 4 && checkItemUsed2 && dunStatus3->slotCounts[w.dunItemSlot - 1] > 0)
                                    {
                                        setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
                                        SndSePlay(19, -1, 0);
                                        usedActiveItem(w.dunStatus, g_activeItem->itemIds[int(activeItem().selectedSlot)]);
                                        Pointer<CDngStatusData> dunStatus4 = w.dunStatus;
                                        int dunItemSlot = w.dunItemSlot;
                                        if (dunStatus4->slotCounts[dunItemSlot - 1] != 1)
                                            dunStatus4->slotCounts[dunItemSlot - 1]--;
                                        else
                                        {
                                            dunStatus4->slotItems[dunItemSlot - 1] = -1;
                                            dunStatus4->slotCounts[w.dunItemSlot - 1] = 0;
                                            int dunItemSlot2 = w.dunItemSlot;
                                            if (g_activeItem->slotModels[dunItemSlot2] != -1)
                                            {
                                                CMainItemModel_DeleteModel(activeItem().modelMan, g_activeItem->slotModels[dunItemSlot2]);
                                                g_activeItem->slotModels[dunItemSlot2] = -1;
                                            }
                                        }
                                        SndSePlay(440, -1, 0);
                                    }
                                    if (CActiveItemPack_CheckStatusType(g_activeItem) == 1 && btActStatus().padOn && checkItemUsed2 && btActStatus().attackRunning != 2 && dunStatus3->slotCounts[w.dunItemSlot - 1] > 0)
                                    {
                                        printf(0x1dc2f20 /* "throw !!\n" */);
                                        if (w.dunTarget)
                                        {
                                            bombInfo().throwStep = 1;
                                            btActStatus().attackRunning = 2;
                                            btActStatus().motion = 27;
                                            btActStatus().padOn = 0;
                                            btActStatus().attackProtect = 1;
                                            if (activeItem().modelHandle == -1)
                                                activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)]);
                                        }
                                        else
                                        {
                                            btActStatus().attackRunning = 2;
                                            bombInfo().aiming = 1;
                                            bombInfo().throwStep = -1;
                                            sceVu0CopyVector(vector8, AddressOf(CharaMain, posX));
                                            getCharacterVector(g_BombInfo, 0.0f);
                                            Float targetX = bombInfo().targetX;
                                            bombInfo().targetX = targetX + (vector8->x + 30.0f * targetX);
                                            bombInfo().targetY = vector8->y;
                                            Float targetZ = bombInfo().targetZ;
                                            bombInfo().targetZ = targetZ + (vector8->z + 30.0f * targetZ);
                                            btActStatus().motion = 26;
                                            btActStatus().padOn = 0;
                                            btActStatus().attackProtect = 1;
                                            if (activeItem().modelHandle == -1)
                                                activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)]);
                                        }
                                    }
                                }
                                Pointer<CDungeonEventData> dataSlotPos = CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, dataSlotPos2);
                                if (dataSlotPos && btActStatus().padOn && dataSlotPos->event->hitKind != -1)
                                {
                                    btEventInfo().nextEvent = -1;
                                    int word20 = dataSlotPos->event->word20;
                                    if (word20 != -1)
                                    {
                                        btEventInfo().nextEvent = word20;
                                        btEventInfo().scriptReload = dataSlotPos->event->word38;
                                        btEventInfo().actionMode = 0;
                                        sceVu0CopyVector(vector9, AddressOf(dataSlotPos, pos));
                                        sceVu0CopyVector(vector10, AddressOf(dataSlotPos, rot));
                                        sceVu0CopyVector(g_BtEventInfo, vector9);
                                        sceVu0CopyVector(AddressOf(g_BtEventInfo, rotX), vector10);
                                    }
                                    if (btEventInfo().nextEvent != -1)
                                    {
                                        w.dunMode = 400;
                                        btEventInfo().actionMode = 1;
                                        btEventInfo().charaHelp = 0;
                                        break;
                                    }
                                }
                                BattleActionThlow();
                                BattleActionDrink();
                                int flag = 1;
                                if (btActStatus().attackRunning)
                                    flag = 0;
                                btActStatus().pushed = 0;
                                if (btActStatus().attackRunning == 1)
                                {
                                    int flag2 = 0;
                                    int attackKind = btActStatus().attackKind;
                                    if (attackKind == 14 && !w.dunStatus->chara)
                                        flag2 = 1;
                                    if ((attackKind == 13 && w.dunStatus->chara == 2) || flag2)
                                    {
                                        Float dunMoveDist = w.dunMoveDist;
                                        if (dunMoveDist >= 0.1f)
                                        {
                                            velo().velX *= 0.4f;
                                            velo().velZ *= 0.4f;
                                            btActStatus().motion = 30;
                                            charaMain().keyData->motions[30].step = 0.2f + dunMoveDist / 2.0f;
                                        }
                                        flag = 1;
                                        btActStatus().pushed = 1;
                                    }
                                }
                                if (btActStatus().word60 == 5)
                                {
                                    Float dunMoveDist = w.dunMoveDist;
                                    if (dunMoveDist >= 0.1f)
                                    {
                                        velo().velX *= 0.4f;
                                        velo().velZ *= 0.4f;
                                        btActStatus().motion = 33;
                                        charaMain().keyData->motions[33].step = 0.2f + dunMoveDist / 2.0f;
                                    }
                                    flag = 1;
                                    btActStatus().pushed = 1;
                                }
                                if ((w.dunStatus->chara != 5 && !flag) || !btActStatus().padOn)
                                {
                                    velo().velZ = 0.0f;
                                    velo().velY = 0.0f;
                                    velo().velX = 0.0f;
                                }
                                BtCheckDamageProc();
                                if (btActStatus().attackRunning == 4)
                                {
                                    Float f2 = Float(charaMain().keyData->motions[4].endFrame);
                                    Float motionFrame = charaMain().motionFrame;
                                    if (motionFrame >= f2 - 2.0f && motionFrame <= f2)
                                        btActStatus().attackRunning = 0;
                                    else
                                        btActStatus().motion = 4;
                                }
                                if (btActStatus().attackRunning == 5)
                                {
                                    Float f2 = Float(charaMain().keyData->motions[6].endFrame);
                                    Float motionFrame = charaMain().motionFrame;
                                    if (motionFrame >= f2 - 2.0f && motionFrame <= f2)
                                        btActStatus().attackRunning = 0;
                                    else
                                        btActStatus().motion = 6;
                                }
                                if (CUserStatus_CheckLife(w.dunStatus) <= 0 && !btActStatus().attackGuard && btActStatus().attackRunning != 5)
                                {
                                    Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
                                    dunStatus3->hp[dunStatus3->chara] = 0;
                                    w.dunTimer = 360;
                                    w.dunTimer2 = 60;
                                    btActStatus().frozen = 0;
                                    Pointer<CDngStatusData> dunStatus4 = w.dunStatus;
                                    dunStatus4->statusErrors[dunStatus4->chara] = 0;
                                    Pointer<CDngStatusData> dunStatus5 = w.dunStatus;
                                    dunStatus5->statusTimers[dunStatus5->chara] = 0;
                                    LockOffTargte();
                                    w.dunMode = 200;
                                }
                                else
                                {
                                    if (btActStatus().attackRunning == 5)
                                    {
                                        velo().velX = blowVelo().x;
                                        velo().velZ = blowVelo().z;
                                        for (int i = 0; turn(i < 3); i++)
                                        {
                                            Float x = Pointer<FVector>(i * 4 + g_blowVelo.address)->x;
                                            if (x < 0.0f)
                                            {
                                                Float x2 = x + 0.018f;
                                                Pointer<FVector>(i * 4 + g_blowVelo.address)->x = x2;
                                                if (x2 >= -0.01f)
                                                    Pointer<FVector>(i * 4 + g_blowVelo.address)->x = 0.0f;
                                            }
                                            else
                                            {
                                                Float x2 = x - 0.018f;
                                                Pointer<FVector>(i * 4 + g_blowVelo.address)->x = x2;
                                                if (x2 <= 0.01f)
                                                    Pointer<FVector>(i * 4 + g_blowVelo.address)->x = 0.0f;
                                            }
                                        }
                                    }
                                    int jumping = btActStatus().jumping;
                                    if (jumping > 0 && jumping == 1)
                                    {
                                        velo().velX += btActStatus().jumpVelX;
                                        Float jumpVelY = btActStatus().jumpVelY;
                                        velo().velY += jumpVelY;
                                        velo().velZ += btActStatus().jumpVelZ;
                                        btActStatus().jumpVelY = jumpVelY - 0.1f;
                                    }
                                    Float lungeSpeed = btActStatus().lungeSpeed;
                                    if (lungeSpeed > 0.0f)
                                    {
                                        sceVu0ScaleVectorXYZ(vector11, AddressOf(g_BtActStatus, lungeX), lungeSpeed);
                                        velo().velX += vector11->x;
                                        velo().velZ += vector11->z;
                                        Float lungeSpeed2 = btActStatus().lungeSpeed - btActStatus().lungeDecay;
                                        btActStatus().lungeSpeed = lungeSpeed2;
                                        if (lungeSpeed2 <= 0.0f)
                                            btActStatus().lungeSpeed = 0.0f;
                                    }
                                    btActStatus().floorAttrA = 0;
                                    if (!w.debugStatus.setting14)
                                    {
                                        dataSlotPos2->x += velo().velX;
                                        dataSlotPos2->y += velo().velY;
                                        dataSlotPos2->z += velo().velZ;
                                    }
                                    else if (w.nowDngMap->mapNumber != 1)
                                    {
                                        w.workBuffer->used = 0;
                                        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                                        Float x = dataSlotPos2->x;
                                        boxCorners->maxX = 20.0f + x;
                                        Float y = dataSlotPos2->y;
                                        boxCorners->maxY = 20.0f + y;
                                        Float z = dataSlotPos2->z;
                                        boxCorners->maxZ = 20.0f + z;
                                        boxCorners->minX = x - 20.0f;
                                        boxCorners->minY = y - 40.0f;
                                        boxCorners->minZ = z - 20.0f;
                                        int part = 0;
                                        w.dunMoveCount = 0;
                                        for (;;)
                                        {
                                            Pointer<DngMap> nowDngMap = w.nowDngMap;
                                            if (!nowDngMap->parts[part].subFrames[0])
                                                break;
                                            loopTurned();
                                            if (part != -1)
                                            {
                                                Pointer<CFrame> mainFrame = nowDngMap->parts[part].mainFrame;
                                                if (mainFrame)
                                                {
                                                    sceVu0CopyVector(position, AddressOf(nowDngMap, parts[part].subOffsets[0]));
                                                    Pointer<DngMap> nowDngMap2 = w.nowDngMap;
                                                    int subTurns = fptosi(nowDngMap2->parts[part].subTurns[0]);
                                                    int i = subTurns + nowDngMap2->parts[part].mainTurns;
                                                    if (i >= 4)
                                                        i -= 3;
                                                    if (i == 3)
                                                        i = -1;
                                                    CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i)) / 180.0f, 0.0f);
                                                    CFrame_SetPosition(mainFrame, position);
                                                    int dunMoveCount = w.dunMoveCount;
                                                    int pickUpNearPoly = CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners);
                                                    w.dunMoveCount += pickUpNearPoly;
                                                }
                                            }
                                            part++;
                                        }
                                        for (int treasureBoxe = 0; turn(treasureBoxe < 24); treasureBoxe++)
                                        {
                                            Pointer<DngMap> nowDngMap = w.nowDngMap;
                                            if (nowDngMap->treasureBoxes[treasureBoxe].used)
                                            {
                                                Pointer<CFrame> treasureBoxCollision = nowDngMap->treasureBoxCollision;
                                                CFrame_SetPosition(treasureBoxCollision, AddressOf(nowDngMap, treasureBoxes[treasureBoxe].posX));
                                                int dunMoveCount = w.dunMoveCount;
                                                int pickUpNearPoly = CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc + dunMoveCount * 80, boxCorners);
                                                w.dunMoveCount += pickUpNearPoly;
                                            }
                                        }
                                        w.dunMoveCount = CDungeonMap_CreateCollision(w.nowDngMap, n1_Alloc, boxCorners, w.dunMoveCount);
                                        w.dunMoveCount = CDranMapField_AddCollision(w.nowDranMapField, n1_Alloc, w.dunMoveCount, boxCorners);
                                        CMonstorUnit_MoveCheck(w.nowMonstorUnit, dataSlotPos2, g_velo_2, w.dunTarget);
                                        int n = 1;
                                        if (w.dunStatus->chara == 5)
                                            n = 8;
                                        MoveCheck.from(0x1db39f4)(dataSlotPos2, g_velo_2, vector12, moveCheckInfo, n1_Alloc, w.dunMoveCount, n);
                                        int dunMoveCount = w.dunMoveCount;
                                        if (dunMoveCount >= 400)
                                            printf(0x1dc2f30 /* "er -> %d\n" */, dunMoveCount);
                                        sceVu0SubVector(ref_off, vector12, dataSlotPos2);
                                        Float velY = velo().velY;
                                        veloOld().y = velY;
                                        Float velY2 = velY - 0.1f;
                                        velo().velY = velY2;
                                        if (velY2 < -10.0f)
                                            velo().velY = -10.0f;
                                        sceVu0CopyVector(dataSlotPos2, vector12);
                                        if (moveCheckInfo->onFloor)
                                        {
                                            velo().velY = 0.0f;
                                            copyBlock(bytes, AddressOf(moveCheckInfo, poly2), 80, 16);
                                            btActStatus().floorAttrB = uint16_t(moveCharaFrame->floorAttrs1[1]);
                                            btActStatus().floorAttrA = uint16_t(moveCharaFrame->floorAttrs1[0]);
                                        }
                                        if (moveCheckInfo->polyFound)
                                            btActStatus().groundGap = dataSlotPos2->y - moveCharaFrame->check1.foot.y;
                                    }
                                    else
                                    {
                                        w.workBuffer->used = 0;
                                        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                                        Float x = dataSlotPos2->x;
                                        boxCorners2->maxX = 20.0f + x;
                                        Float y = dataSlotPos2->y;
                                        boxCorners2->maxY = 20.0f + y;
                                        Float z = dataSlotPos2->z;
                                        boxCorners2->maxZ = 20.0f + z;
                                        boxCorners2->minX = x - 20.0f;
                                        boxCorners2->minY = y - 40.0f;
                                        boxCorners2->minZ = z - 20.0f;
                                        w.dunMoveCount = 0;
                                        Pointer<CFrame> mainFrame;
                                        int mainTurns;
                                        for (int i = 0; turn(i < 20); i++)
                                        {
                                            for (int i2 = 0; turn(i2 < 20); i2++)
                                            {
                                                Pointer<DngMap> nowDngMap = w.nowDngMap;
                                                int part = nowDngMap->cells[i2 + i * 20].part;
                                                if (part == -1)
                                                    mainFrame = nullptr;
                                                else
                                                    mainFrame = nowDngMap->parts[part].mainFrame;
                                                if (w.dunNumber == 5 && part >= 40 && part < 44)
                                                    nowDngMap->cells[i2 + i * 20].word08 -= 160.0f;
                                                if (mainFrame && nowDngMap->cells[i2 + i * 20].word08 <= 240.0f)
                                                {
                                                    Pointer<DngMap> nowDngMap2 = w.nowDngMap;
                                                    int word04 = nowDngMap2->cells[i2 + i * 20].word04;
                                                    if (part == -1)
                                                        mainTurns = 0;
                                                    else
                                                        mainTurns = nowDngMap2->parts[part].mainTurns;
                                                    int i3 = word04 + mainTurns;
                                                    if (i3 >= 4)
                                                        i3 -= 3;
                                                    if (i3 == 3)
                                                        i3 = -1;
                                                    CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i3)) / 180.0f, 0.0f);
                                                    CFrame_SetPosition2(mainFrame, 160.0f * Float(i2), 0.0f, 160.0f * Float(i));
                                                    int dunMoveCount = w.dunMoveCount;
                                                    int pickUpNearPoly = CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners2);
                                                    w.dunMoveCount += pickUpNearPoly;
                                                }
                                            }
                                        }
                                        for (int treasureBoxe = 0; turn(treasureBoxe < 24); treasureBoxe++)
                                        {
                                            Pointer<DngMap> nowDngMap = w.nowDngMap;
                                            if (nowDngMap->treasureBoxes[treasureBoxe].used)
                                            {
                                                Pointer<CFrame> treasureBoxCollision = nowDngMap->treasureBoxCollision;
                                                CFrame_SetPosition(treasureBoxCollision, AddressOf(nowDngMap, treasureBoxes[treasureBoxe].posX));
                                                int dunMoveCount = w.dunMoveCount;
                                                int pickUpNearPoly = CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc + dunMoveCount * 80, boxCorners2);
                                                w.dunMoveCount += pickUpNearPoly;
                                            }
                                        }
                                        w.dunMoveCount = CDungeonMap_CreateCollision(w.nowDngMap, n1_Alloc, boxCorners2, w.dunMoveCount);
                                        CMonstorUnit_MoveCheck(w.nowMonstorUnit, dataSlotPos2, g_velo_2, w.dunTarget);
                                        int n = 1;
                                        if (w.dunStatus->chara == 5)
                                            n = 8;
                                        MoveCheck.from(0x1db3ea0)(dataSlotPos2, g_velo_2, vector13, moveCheckInfo2, n1_Alloc, w.dunMoveCount, n);
                                        int dunMoveCount = w.dunMoveCount;
                                        if (dunMoveCount >= 400)
                                            printf(0x1dc2f30 /* "er -> %d\n" */, dunMoveCount);
                                        sceVu0SubVector(ref_off, vector13, dataSlotPos2);
                                        Float velY = velo().velY;
                                        veloOld().y = velY;
                                        Float velY2 = velY - 0.1f;
                                        velo().velY = velY2;
                                        if (velY2 < -10.0f)
                                            velo().velY = -10.0f;
                                        sceVu0CopyVector(dataSlotPos2, vector13);
                                        if (moveCheckInfo2->onFloor)
                                        {
                                            velo().velY = 0.0f;
                                            copyBlock(bytes2, AddressOf(moveCheckInfo2, poly2), 80, 16);
                                            btActStatus().floorAttrB = uint16_t(moveCharaFrame->floorAttrs2[1]);
                                            btActStatus().floorAttrA = uint16_t(moveCharaFrame->floorAttrs2[0]);
                                        }
                                        if (moveCheckInfo2->polyFound)
                                            btActStatus().groundGap = dataSlotPos2->y - moveCharaFrame->check2.foot.y;
                                    }
                                    if (w.dunStatus->chara != 5)
                                    {
                                        CCharacter_FootSoundEnable(CharaMain, 1);
                                        CCharacter_EventEnable(CharaMain, 1);
                                        CCharacter_SetFootSoundID(CharaMain, btActStatus().floorAttrB);
                                    }
                                    else
                                    {
                                        if (!w.dunMoveStaticSet[1])
                                        {
                                            w.dunMoveStatic[1] = 0;
                                            w.dunMoveStaticSet[1] = 1;
                                        }
                                        if (!w.dunMoveStaticSet[2])
                                        {
                                            w.dunMoveStatic[2] = 0;
                                            w.dunMoveStaticSet[2] = 1;
                                        }
                                        w.dunMoveStatic[1]++;
                                        if (w.dunMoveStatic[1] >= 5)
                                        {
                                            SndSeSeqPlayStop(460, 5, w.dunMoveStatic[2]);
                                            w.dunMoveStatic[1] = 0;
                                            w.dunMoveStatic[2]++;
                                            if (w.dunMoveStatic[2] >= 10)
                                                w.dunMoveStatic[2] = 0;
                                        }
                                    }
                                    if (dataSlotPos2->y <= -30.0f && !w.dunNumber)
                                    {
                                        Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
                                        CUserStatus_AddNowLife(dunStatus3, dunStatus3->chara, -40, 10.0f);
                                        setUnitAmbientAnime(120.0f, 1.0f, 255.0f, 0.0f, 0.0f);
                                        ResetStatusInfo();
                                        btEventInfo().nextEvent = 5;
                                        btEventInfo().scriptReload = 0;
                                        EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                                        w.dunMode = 500;
                                    }
                                    else
                                    {
                                        Float motionFrame = charaMain().motionFrame;
                                        if (motionFrame >= Float(303) && motionFrame <= 318.0f)
                                        {
                                            sceVu0CopyVector(vector14, w.dunMainChara + 544);
                                            CRunEffect_Set(CRunFx_2, vector14);
                                        }
                                        if (!btActStatus().frozen)
                                        {
                                            int flag2 = 0;
                                            Float motionFrame2 = charaMain().motionFrame;
                                            if (motionFrame2 >= 75.0f && motionFrame2 <= 76.0f)
                                                flag2 = 1;
                                            if (motionFrame2 >= 77.0f && motionFrame2 <= 78.0f)
                                                flag2 = 1;
                                            if (motionFrame2 >= 85.0f && motionFrame2 <= 86.0f)
                                                flag2 = 1;
                                            if (motionFrame2 >= 87.0f && motionFrame2 <= 88.0f)
                                                flag2 = 1;
                                            if (charaMain().motionNo == 2)
                                            {
                                                if (DistVector(g_velo_2) < 0.4f)
                                                    flag2 = 0;
                                                else
                                                {
                                                    if (motionFrame2 >= 38.0f && motionFrame2 <= 39.0f)
                                                        flag2 = 1;
                                                    if (motionFrame2 >= 45.0f && motionFrame2 <= 46.0f)
                                                        flag2 = 1;
                                                }
                                            }
                                            if (flag2)
                                            {
                                                sceVu0CopyVector(vector15, w.dunMainChara + 544);
                                                if (w.dunStatus->chara != 5)
                                                    CRunEffect_Set(CRunFx_2, vector15);
                                            }
                                        }
                                        HealingWater();
                                        Float rXf2 = CGamePad_GetRXf(GamePad);
                                        Float camTrialDistance = -CGamePad_GetRYf(GamePad);
                                        CCameraFollow_AddHeight(w.dunCamera, camTrialDistance);
                                        if (CCameraFollow_GetHeight(w.dunCamera) >= 30.0f)
                                            CCameraFollow_SetHeight(w.dunCamera, 30.0f);
                                        CCameraFollow_AddAngle(w.dunCamera, 0.04f * -rXf2);
                                        if (!w.dunTarget)
                                        {
                                            if (CGamePad_On(GamePad, 8))
                                                CCameraFollow_AddAngle(w.dunCamera, -0.034906585f);
                                            if (CGamePad_On(GamePad, 4))
                                                CCameraFollow_AddAngle(w.dunCamera, 0.034906585f);
                                        }
                                        if (CGamePad_On(GamePad, 1))
                                        {
                                            CFrame_GetLWMatrix(w.dunMainChara, lWMatrix2);
                                            uint64_t fptodp2 = fptodp(atan2f(lWMatrix2->m20, lWMatrix2->m22));
                                            Float dptofp4 = dptofp(dpsub(fptodp2, 0x400921fb54442d18));
                                            CCameraFollow_SetAngle(w.dunCamera, dptofp4);
                                        }
                                        if (CGamePad_Down(GamePad, 2) && !btActStatus().hitRecover && !btActStatus().attackProtect)
                                        {
                                            w.dunCamHeight = CCameraFollow_GetAngle(w.dunCamera);
                                            w.dunCamDistance = CCameraFollow_GetHeight(w.dunCamera);
                                            CCameraFollow_FollowOff(w.dunCamera);
                                            btActStatus().charaOn = 0;
                                            w.dunEyeCameraOn = 1;
                                            InitEyeCamera_dun();
                                            if (w.dunStatus->chara == 1)
                                                EquipReAttach(w.dunPlayerChara, 1);
                                            btActStatus().effectState = 0;
                                            btActStatus().motion = 0;
                                            btActStatus().attackRunning = 0;
                                            btActStatus().attackKind = 0;
                                            LockOffTargte();
                                            ResetMovePower();
                                            int dunRubyShot = w.dunRubyShot;
                                            if (dunRubyShot != -1 && w.dunStatus->chara == 3)
                                            {
                                                CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                                                w.dunRubyShot = -1;
                                            }
                                            w.dunMode = 10;
                                        }
                                        else
                                        {
                                            Float y = dataSlotPos2->y;
                                            if (y < -100.0f)
                                                dataSlotPos2->y = y + 200.0f;
                                            CFrame_SetPosition2(w.dunMainChara, dataSlotPos2->x, dataSlotPos2->y, dataSlotPos2->z);
                                            sceVu0CopyVector(vector16, dataSlotPos2);
                                            vector16->x += 7.0f * refOff().x;
                                            vector16->y += btActStatus().shakeOffset + (6.0f + (2.0f * refOff().y + moveCharaReference().y));
                                            vector16->z += 7.0f * refOff().z;
                                            CCameraFollow_SetFollow(w.dunCamera, vector16->x, vector16->y, vector16->z);
                                            if (w.dunTarget)
                                            {
                                                Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                                                int dunLockOnIndex = w.dunLockOnIndex;
                                                nowMonstorUnit->units[dunLockOnIndex].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[dunLockOnIndex]), out3);
                                                Float distVector2 = DistVector2(out3, dataSlotPos2);
                                                *direction = {out3->x - dataSlotPos2->x, out3->y - dataSlotPos2->y, out3->z - dataSlotPos2->z, 1.0f};
                                                if (distVector2 >= 20.0f)
                                                    distVector2 = 20.0f;
                                                sceVu0Normalize(direction, direction);
                                                sceVu0ScaleVectorXYZ(direction, direction, distVector2);
                                                direction->y = 0.0f;
                                                CCameraFollow_SetFollow(w.dunCamera, dataSlotPos2->x + direction->x, btActStatus().shakeOffset + (direction->y + (6.0f + dataSlotPos2->y + moveCharaReference().y)), dataSlotPos2->z + direction->z);
                                            }
                                            autoCamTrial();
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 10:
            EyeCamera_dun();
            if (CGamePad_Down(GamePad, 2048))
            {
                w.dunPlayStarted = 1;
                w.dunPaused = 1;
                w.dunHudFlag3 = 1;
                w.dunHudFlag4 = 1;
                PlayTimeCountFlag(0);
                SndSePlay(1, -1, 0);
                w.dunMode = 155;
            }
            else
            {
                if (StatusErrCheck(4))
                    btActStatus().frozen = 1;
                HealingWater();
                int flag = 1;
                w.dunStatus->word8B08 = 1;
                int dunMode2 = 0;
                int flag2 = 0;
                if (w.nowDngMap->mapNumber != 1 && !w.dunNumber)
                {
                    sceVu0CopyVector(dataSlotPos2, AddressOf(CharaMain, posX));
                    velo().velZ = 0.0f;
                    velo().velX = 0.0f;
                    w.workBuffer->used = 0;
                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    Float x = dataSlotPos2->x;
                    boxCorners3->maxX = 20.0f + x;
                    Float y = dataSlotPos2->y;
                    boxCorners3->maxY = 20.0f + y;
                    Float z = dataSlotPos2->z;
                    boxCorners3->maxZ = 20.0f + z;
                    boxCorners3->minX = x - 20.0f;
                    boxCorners3->minY = y - 40.0f;
                    boxCorners3->minZ = z - 20.0f;
                    int part = 0;
                    w.dunMoveCount = 0;
                    for (;;)
                    {
                        Pointer<DngMap> nowDngMap = w.nowDngMap;
                        if (!nowDngMap->parts[part].subFrames[0])
                            break;
                        loopTurned();
                        if (part != -1)
                        {
                            Pointer<CFrame> mainFrame = nowDngMap->parts[part].mainFrame;
                            if (mainFrame)
                            {
                                sceVu0CopyVector(position2, AddressOf(nowDngMap, parts[part].subOffsets[0]));
                                Pointer<DngMap> nowDngMap2 = w.nowDngMap;
                                int subTurns = fptosi(nowDngMap2->parts[part].subTurns[0]);
                                int i = subTurns + nowDngMap2->parts[part].mainTurns;
                                if (i >= 4)
                                    i -= 3;
                                if (i == 3)
                                    i = -1;
                                CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i)) / 180.0f, 0.0f);
                                CFrame_SetPosition(mainFrame, position2);
                                int dunMoveCount = w.dunMoveCount;
                                int pickUpNearPoly = CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners3);
                                w.dunMoveCount += pickUpNearPoly;
                            }
                        }
                        part++;
                    }
                    w.dunMoveCount = CDranMapField_AddCollision(w.nowDranMapField, n1_Alloc, w.dunMoveCount, boxCorners3);
                    int n = 1;
                    if (w.dunStatus->chara == 5)
                        n = 8;
                    MoveCheck.from(0x1db5c10)(dataSlotPos2, g_velo_2, vector17, moveCheckInfo3, n1_Alloc, w.dunMoveCount, n);
                    int dunMoveCount = w.dunMoveCount;
                    if (dunMoveCount >= 400)
                        printf(0x1dc2f30 /* "er -> %d\n" */, dunMoveCount);
                    sceVu0SubVector(ref_off, vector17, dataSlotPos2);
                    Float velY = velo().velY;
                    veloOld().y = velY;
                    Float velY2 = velY - 0.1f;
                    velo().velY = velY2;
                    if (velY2 < -10.0f)
                        velo().velY = -10.0f;
                    sceVu0CopyVector(dataSlotPos2, vector17);
                    if (moveCheckInfo3->onFloor)
                    {
                        velo().velY = 0.0f;
                        copyBlock(bytes3, AddressOf(moveCheckInfo3, poly2), 80, 16);
                        btActStatus().floorAttrB = uint16_t(moveCharaFrame->floorAttrs3[1]);
                        btActStatus().floorAttrA = uint16_t(moveCharaFrame->floorAttrs3[0]);
                    }
                    if (moveCheckInfo3->polyFound)
                        btActStatus().groundGap = dataSlotPos2->y - moveCharaFrame->check3.foot.y;
                    CCharacter_SetPosition(CharaMain, dataSlotPos2);
                    if (dataSlotPos2->y <= -30.0f)
                        flag2 = 1;
                }
                if (CGamePad_Down(GamePad, w.dunActionButton) && !btActStatus().frozen && btActStatus().inHealZone)
                {
                    SetSystemMes(71, 90, 8, 0, 0, 0);
                    dngMessMan().holdFrames = 90;
                    flag = 0;
                }
                if (CGamePad_Down(GamePad, w.dunActionButton) && btActStatus().floorAttrA == 10 && !btActStatus().frozen && w.dunStatus->chara == 5)
                {
                    SetSystemMes(80, 90, 8, 0, 0, 0);
                    dngMessMan().holdFrames = 90;
                    flag = 0;
                }
                int chara2 = w.dunStatus->chara;
                if ((chara2 == 1 || int8_t(chara2) == 3 || int8_t(chara2) == 5) && flag && !btActStatus().frozen)
                {
                    CCharacter_SetRotation3(CharaHand, w.dunEyePitch, w.dunEyeYaw, 0.0f);
                    w.dunWeaponFlag = 1;
                    int chara3 = w.dunStatus->chara;
                    if (chara3 != 5)
                    {
                        if (chara3 != 3)
                        {
                            if (chara3 == 1 && CGamePad_Down(GamePad, w.dunActionButton))
                                BattleActionOn_Jinn();
                        }
                        else if (CGamePad_Down(GamePad, w.dunActionButton))
                            BattleActionOn_Ruby();
                    }
                    else if (CGamePad_Down(GamePad, w.dunActionButton))
                    {
                        if (!btActStatus().weaponEffectKind)
                            BattleActionOn_Ozumond();
                        if (btActStatus().weaponEffectKind == 1)
                            BattleActionOn_Ozumond_H();
                        if (btActStatus().weaponEffectKind == 2)
                            BattleActionOn_Ozumond_F();
                    }
                    if (btActStatus().attackRunning == 1)
                    {
                        switch (w.dunStatus->chara)
                        {
                        case 1:
                            BattleActionPlay_Jinn(CharaHand, 1);
                            break;
                        case 3:
                            BattleActionPlay_Ruby(CharaHand, 1);
                            break;
                        case 5:
                            if (!btActStatus().weaponEffectKind)
                                BattleActionPlay_Ozumond(1);
                            if (btActStatus().weaponEffectKind == 1)
                                BattleActionPlay_Ozumond_H(1);
                            if (btActStatus().weaponEffectKind == 2)
                                BattleActionPlay_Ozumond_F(1);
                            break;
                        }
                    }
                }
                SetBattleStyle(w.dunNumber, 0);
                if (CGamePad_Down(GamePad, 16))
                {
                    int flag3 = 1;
                    if (btActStatus().attackRunning)
                        flag3 = 0;
                    if (btActStatus().frozen)
                        flag3 = 1;
                    Pointer<CDngStatusData> dunStatus = w.dunStatus;
                    if (dunStatus->hp[dunStatus->chara] > 0 && flag3)
                    {
                        w.dunMode = 30;
                        w.dunPaused = 1;
                        SetMIniMapStatus(0);
                        w.dunLockOn = -1;
                        w.dunFloorTitle = 0;
                        SndSePlay(1, -1, 0);
                        break;
                    }
                }
                Pointer<CDungeonEventData> dataSlotPos = CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, dataSlotPos2);
                if (dataSlotPos && dataSlotPos->event->hitKind != -1)
                {
                    btEventInfo().nextEvent = -1;
                    int word20 = dataSlotPos->event->word20;
                    if (word20 != -1)
                    {
                        btEventInfo().nextEvent = word20;
                        btEventInfo().scriptReload = dataSlotPos->event->word38;
                        btEventInfo().eventStarted = 1;
                        btEventInfo().actionMode = 0;
                        sceVu0CopyVector(vector18, AddressOf(dataSlotPos, pos));
                        sceVu0CopyVector(vector19, AddressOf(dataSlotPos, rot));
                        sceVu0CopyVector(g_BtEventInfo, vector18);
                        sceVu0CopyVector(AddressOf(g_BtEventInfo, rotX), vector19);
                    }
                    if (btEventInfo().nextEvent != -1)
                    {
                        flag2 = 1;
                        btEventInfo().actionMode = 1;
                        btEventInfo().charaHelp = 0;
                        dunMode2 = 400;
                    }
                }
                int pendingEvent = w.nowMonstorUnit->pendingEvent;
                if (pendingEvent != -1)
                {
                    btEventInfo().nextEvent = pendingEvent;
                    btEventInfo().scriptReload = 1;
                    ResetStatusInfo();
                    w.dunPaused = 1;
                    EdFadeInit();
                    EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                    btEventInfo().fadeBetween = 0;
                    dunMode2 = 550;
                    flag2 = 1;
                }
                if (CUserStatus_CheckLife(w.dunStatus))
                {
                    int eventFlag = CMonstorUnit_CheckEventFlag2(w.nowMonstorUnit);
                    if (eventFlag != -1)
                    {
                        btEventInfo().nextEvent = eventFlag;
                        btEventInfo().scriptReload = 0;
                        btActStatus().attackProtect = 0;
                        dunMode2 = 400;
                        flag2 = 1;
                    }
                }
                if (CUserStatus_CheckLife(w.dunStatus) && CMonstorUnit_GetMonstorNum(w.nowMonstorUnit) <= 0)
                {
                    int clearEvent = btEventInfo().clearEvent;
                    if (clearEvent != -1)
                    {
                        btEventInfo().nextEvent = clearEvent;
                        btEventInfo().scriptReload = btEventInfo().clearReload;
                        btEventInfo().clearEvent = -1;
                        btEventInfo().clearReload = 0;
                        btActStatus().attackProtect = 0;
                        printf(0x1dc2f10 /* "dead script !!\n" */);
                        dunMode2 = 400;
                        flag2 = 1;
                    }
                }
                if (CUserStatus_CheckLife(w.dunStatus))
                {
                    int checkEvent = CStealItem_checkEvent(StealItem);
                    if (checkEvent != -1)
                    {
                        BtGetAttach_Init(w.dunNumber, checkEvent);
                        dngMessMan().holdFrames = 120;
                        SndSePlay(223, -1, 0);
                    }
                }
                if (CUserStatus_CheckLife(w.dunStatus) <= 0 && !btActStatus().attackGuard)
                {
                    Pointer<CDngStatusData> dunStatus = w.dunStatus;
                    dunStatus->hp[dunStatus->chara] = 0;
                    w.dunTimer = 360;
                    w.dunTimer2 = 60;
                    LockOffTargte();
                    dunMode2 = 200;
                    flag2 = 1;
                }
                int btCheckDamageProc = BtCheckDamageProc();
                if (btCheckDamageProc)
                    flag2 = 1;
                if (CGamePad_Down(GamePad, 2) || CGamePad_Down(GamePad, 4) || CGamePad_Down(GamePad, w.dunMenuButton) || flag2)
                {
                    w.dunWeaponFlag = 0;
                    CCameraFollow_FollowOn(w.dunCamera);
                    CCameraFollow_SetHeight(w.dunCamera, w.dunCamDistance);
                    CCamera_SetSpeed(w.dunCamera, 1.0f);
                    Pointer<CCamera> dunCamera = w.dunCamera;
                    dunCamera->vtable->step(dunCamera, 1);
                    CCamera_SetSpeed(w.dunCamera, 8.0f);
                    CObject_GetRotation2(CharaMain, rotation);
                    moveCharaFrame->objectTurn.y = w.dunEyeYaw;
                    CCharacter_SetRotation(CharaMain, rotation);
                    btActStatus().charaOn = 1;
                    w.dunEyeCameraOn = 0;
                    w.dunFloorKeep = *cameraAutoOld;
                    if (w.dunStatus->chara == 1)
                        EquipReAttach(w.dunPlayerChara, 0);
                    int dunRubyShot = w.dunRubyShot;
                    if (dunRubyShot != -1 && w.dunStatus->chara == 3)
                    {
                        CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                        w.dunRubyShot = -1;
                    }
                    if (!btCheckDamageProc)
                    {
                        btActStatus().effectState = 0;
                        btActStatus().motion = 0;
                        btActStatus().attackRunning = 0;
                    }
                    w.dunMode = dunMode2;
                }
            }
            break;
        case 30:
            w.dunPrevStep = w.dunFloorTitleStep;
            w.dunFloorTitleStep = -96;
            w.dunLockOn = -1;
            w.dunLockTarget2 = -1;
            w.dunLockTarget = -1;
            w.dunMoveFlag = 0;
            w.dunMoveReset = 1;
            CCamera_SetSpeed(w.dunCamera, 0.0f);
            dngMessMan().pending = 0;
            dngMessMan().messageId = -1;
            dngMessMan().framesLeft = 0;
            dngMessMan().altWindow = 0;
            dngMessMan().word20 = 0;
            dngMessMan().holdFrames = 0;
            ClearSystemMes();
            w.dunPaused = 1;
            w.dunMode++;
            break;
        case 31:
        {
            int dunMoveFlag = w.dunMoveFlag;
            if (dunMoveFlag < 3)
                w.dunMoveFlag = dunMoveFlag + 1;
            else
            {
                w.dunMenuOpen = 1;
                w.dunMode = dunMode + 2;
            }
            break;
        }
        case 32:
            w.dunMode = dunMode + 1;
            break;
        case 33:
        {
            w.dunMenuOpen = 0;
            Float menuTexBlock = asFloat(dunBattleMenuParams().menuTexBlock);
            *params.as<Quad>() = *Pointer<Quad>(0x1dc2790);
            params[4] = menuTexBlock.bits;
            BattleMenuInit(params, 0);
            w.dunMenuMode = 2;
            w.dunShownChara = w.dunSelectChara;
            CCamera_SetSpeed(w.dunCamera, 8.0f);
            w.dunPaused = 0;
            w.dunFloorTitleStep = 32;
            dngMes1().mesId = -1;
            dngMes2().mesId = -1;
            dngMesStb().mesId = -1;
            w.mesWinRemake = 1;
            w.mesWinRemake2 = 1;
            dngMessMan().pending = 1;
            dngMessMan().messageId = -1;
            dngMessMan().framesLeft = 0;
            dngMessMan().altWindow = 0;
            dngMessMan().word20 = 0;
            dngMessMan().holdFrames = 10;
            w.dunMoveReset = 0;
            enemyLifeGage().barEnabled = 1;
            autoCamTrial();
            w.dunMode++;
            break;
        }
        case 34:
            if (w.mapEscape)
            {
                w.dunMode = 170;
                autoCamTrial();
            }
            else
            {
                Pointer<CDngStatusData> dunStatus = w.dunStatus;
                if (dunStatus->minimapMode != 3)
                {
                    w.dunMiniMapStatus = 1;
                    w.dunMiniMapSaved = 1;
                }
                else
                {
                    w.dunMiniMapStatus = 0;
                    w.dunMiniMapSaved = 0;
                }
                w.dunSelectChara = dunStatus->chara;
                if (w.dunShownChara != w.dunSelectChara)
                {
                    w.dunMode = 290;
                    autoCamTrial();
                    if (w.dunEyeCameraOn)
                    {
                        w.dunWeaponFlag = 0;
                        CCameraFollow_FollowOn(w.dunCamera);
                        CCameraFollow_SetHeight(w.dunCamera, w.dunCamDistance);
                        CCamera_SetSpeed(w.dunCamera, 1.0f);
                        Pointer<CCamera> dunCamera = w.dunCamera;
                        dunCamera->vtable->step(dunCamera, 1);
                        CCamera_SetSpeed(w.dunCamera, 8.0f);
                        CObject_GetRotation2(CharaMain, rotation2);
                        moveCharaFrame->objectTurn2.y = w.dunEyeYaw;
                        CCharacter_SetRotation(CharaMain, rotation2);
                        btActStatus().charaOn = 1;
                        w.dunEyeCameraOn = 0;
                        w.dunFloorKeep = *cameraAutoOld;
                        if (w.dunStatus->chara == 1)
                            EquipReAttach(w.dunPlayerChara, 0);
                    }
                }
                else
                {
                    CWeaponEffect_InitSet(g_CWeaponFx, w.dunPlayerChara->rootFrame, 0x1dc2f98 /* "dcol0" */, 0x1dc2fa0 /* "dcol1" */);
                    SetWeaponAttachStatus(w.nowWeaponHave);
                    SetWeaponColor();
                    autoCamTrial();
                    if (w.dunEyeCameraOn)
                        w.dunMode = 10;
                    else
                        w.dunMode = 0;
                }
            }
            break;
        case 120:
            BtGetTreasureboxBig_Init();
            w.dunMode++;
            break;
        case 121:
            if (BtGetTreasureboxBig_Loop())
                w.dunMode = 0;
            break;
        case 130:
            BtGetTreasureboxSmall_Init(w.dunNumber);
            w.dunMode++;
            break;
        case 131:
            if (BtGetTreasureboxSmall_Loop())
                w.dunMode = 0;
            break;
        case 140:
            BtAtraGetShort_Init();
            w.dunLockOn2 = 0;
            w.dunMode++;
            break;
        case 141:
            if (BtAtraGetShort_Loop(w.dunNumber, w.dunStatus->floor) == 1)
                w.dunMode = 0;
            break;
        case 142:
            w.dunHudFlag3 = 1;
            w.dunHudFlag4 = 1;
            w.dunStatus->pickUpShown = 1;
            dngMessMan().pending = 0;
            NotGetAtraMes(w.dunStatus->chara, -1);
            w.dunMode++;
            break;
        case 143:
            if (CGamePad_Down(GamePad, w.dunActionButton | w.dunMenuButton))
            {
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunStatus->pickUpShown = 0;
                dngMessMan().pending = 1;
                ClearSystemMes();
                w.dunMode = 0;
            }
            break;
        case 151:
        case 175:
            CDispCtrl_FadeInit(DispFade, 0.0f);
            CDispCtrl_FadeOutStart(DispFade, 8.0f);
            autoCamTrial();
            w.dunMode++;
            break;
        case 152:
            autoCamTrial();
            if (CDispCtrl_GetRate(DispFade) >= 128.0f)
            {
                MapJump(800, -1);
                w.dunExitFloor = 1;
            }
            break;
        case 155:
            if (CGamePad_Down(GamePad, 2048))
            {
                w.dunPaused = 0;
                w.dunPlayStarted = 0;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                SndSePlay(1, -1, 0);
                PlayTimeCountFlag(1);
                if (w.dunEyeCameraOn)
                    w.dunMode = 10;
                else
                    w.dunMode = 0;
            }
            break;
        case 160:
        {
            int btUraDungeon = w.btUraDungeon;
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            nowMonstorUnit->baseModelCount = 0;
            nowMonstorUnit->currentUnit = 0;
            for (int alloc = 0; turn(alloc < 16); alloc++)
                nowMonstorUnit->allocs[alloc] = MonstorScriptBuffer + alloc;
            nowMonstorUnit->pendingEvent = -1;
            CMonstorUnit_CleanViewMonstor(nowMonstorUnit, btUraDungeon);
            BtSetEventExtendTable();
            if (!w.btUraDungeon)
            {
                w.btUraDungeon = 1;
                w.nowDngMap = UraDungeonMap;
                w.dunEventMan = UraEventMan.address;
                CDungeonMap_RsetMimicEvent(w.nowDngMap);
                w.dunRandomItem = SubRandomItem.address;
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
                int btUraDungeon2 = w.btUraDungeon;
                Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
                nowMonstorUnit2->baseModelCount = 0;
                nowMonstorUnit2->currentUnit = 0;
                for (int alloc = 0; turn(alloc < 16); alloc++)
                    nowMonstorUnit2->allocs[alloc] = MonstorScriptBuffer + alloc;
                nowMonstorUnit2->pendingEvent = -1;
                CMonstorUnit_CleanViewMonstor(nowMonstorUnit2, btUraDungeon2);
                BtSetEventExtendTable();
                BtLoadMonstor(1);
                CMonstorUnit_ArrangementPos(w.nowMonstorUnit, UraDungeonMap, 8, -1, 0);
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                CDungeonMap_DrawMapCalc(nowDngMap, nowDngMap->mapNumber);
                w.dunMapCalc = 1;
            }
            else
            {
                w.btUraDungeon = 0;
                w.nowDngMap = MainDungeonMap;
                w.dunEventMan = DngEventMan.address;
                w.nowMonstorUnit = MainMonstorUnit;
                CDungeonMap_RsetMimicEvent(w.nowDngMap);
                w.dunRandomItem = MainRandomItem.address;
                CMonstorUnit_CleanViewMonstor(MainMonstorUnit, w.btUraDungeon);
                int btUraDungeon2 = w.btUraDungeon;
                mainMonstorUnit().baseModelCount = 0;
                mainMonstorUnit().currentUnit = 0;
                for (int alloc = 0; turn(alloc < 16); alloc++)
                    MainMonstorUnit->allocs[alloc] = MonstorScriptBuffer + alloc;
                mainMonstorUnit().pendingEvent = -1;
                CMonstorUnit_CleanViewMonstor(MainMonstorUnit, btUraDungeon2);
                BtSetEventExtendTable();
                BtLoadMonstor(0);
                CMonstorUnit_ArrangementPos(MainMonstorUnit, MainDungeonMap, 15, -1, 0);
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                CDungeonMap_DrawMapCalc(nowDngMap, nowDngMap->mapNumber);
                w.dunMapCalc = 0;
            }
            w.dunMode = 401;
            break;
        }
        case 170:
            BtEscape_Init();
            w.dunMode++;
            break;
        case 171:
            if (BtEscape_Loop())
            {
                CDispCtrl_FadeInit(DispFade, 128.0f);
                w.dunMode = 176;
            }
            break;
        case 176:
            autoCamTrial();
            if (CDispCtrl_GetRate(DispFade) >= 128.0f)
            {
                int dunNumber = w.dunNumber;
                int nextMapNo = 0;
                if (uint32_t(dunNumber) < 7)
                {
                    jumpTable();
                    switch (dunNumber)
                    {
                    case 0:
                        nextMapNo = 0;
                        break;
                    case 1:
                        nextMapNo = 1;
                        break;
                    case 2:
                        nextMapNo = 19;
                        break;
                    case 3:
                        nextMapNo = 42;
                        break;
                    case 4:
                        nextMapNo = 23;
                        break;
                    case 5:
                        nextMapNo = 38;
                        break;
                    default:
                        nextMapNo = 60;
                        break;
                    }
                }
                MapJump(nextMapNo, -1);
                w.dunExitFloor = 2;
            }
            break;
        case 200:
        {
            w.dunStatus->pickUpShown = 1;
            btActStatus().word6C = 1;
            dngMessMan().pending = 0;
            int dunRubyShot = w.dunRubyShot;
            if (dunRubyShot != -1 && w.dunStatus->chara == 3)
            {
                CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                w.dunRubyShot = -1;
            }
            int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 176);
            if (actItemSlot != -1)
            {
                setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
                Pointer<CDngStatusData> dunStatus = w.dunStatus;
                int chara2 = dunStatus->chara;
                dunStatus->hp[chara2] = dunStatus->hpMax[chara2] >> 1;
                Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                dunStatus2->statusErrors[dunStatus2->chara] = 0;
                Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
                dunStatus3->statusTimers[dunStatus3->chara] = 0;
                SetSystemMes(62, -1, 8, 0, 0, 0);
                bombInfo().aiming = 0;
                bombInfo().throwStep = -1;
                btActStatus().padOn = 1;
                btActStatus().attackRunning = 0;
                btActStatus().attackProtect = 0;
                if (activeItem().modelHandle != -1)
                {
                    CMainItemModel_AllReleasItem(activeItem().modelMan);
                    activeItem().modelHandle = -1;
                }
                btActStatus().motion = 0;
                btActStatus().word6C = 0;
                dngMessMan().pending = 0;
                w.dunHudFlag3 = 1;
                w.dunHudFlag4 = 1;
                printf(0x1dc2fb8 /* "itemno = %d\n" */, actItemSlot);
                w.dunMode = 530;
                DelActiveItem(actItemSlot + 1);
                autoCamTrial();
            }
            else
            {
                btActStatus().motion = 23;
                Pointer<MotionTable> keyData = charaMain().keyData;
                Float startFrame = Float(keyData->motions[23].startFrame);
                Float endFrame = Float(keyData->motions[23].endFrame);
                Float motionFrame = charaMain().motionFrame;
                if (motionFrame >= 2.0f + startFrame && motionFrame < 2.3f + startFrame)
                    SndSePlay(433, -1, 0);
                Float motionFrame2 = charaMain().motionFrame;
                if (motionFrame2 >= endFrame - 2.0f && motionFrame2 <= endFrame)
                {
                    charaMain().motionNo = btActStatus().motion;
                    charaMain().motionFlags = 1;
                    charaMain().motionOverride = -1.0f;
                    bombInfo().aiming = 0;
                    bombInfo().throwStep = -1;
                    btActStatus().padOn = 1;
                    btActStatus().attackRunning = 0;
                    btActStatus().attackProtect = 0;
                    if (activeItem().modelHandle != -1)
                    {
                        CMainItemModel_AllReleasItem(activeItem().modelMan);
                        activeItem().modelHandle = -1;
                    }
                    if (CDngStatusData_GetLiveUnit(w.dunStatus) && w.dunStatus->partySize >= 2)
                        w.dunMode += 2;
                    else
                        w.dunMode++;
                }
                autoCamTrial();
            }
            break;
        }
        case 201:
        {
            w.dunTimer--;
            int dunTimer2 = w.dunTimer2;
            if (dunTimer2 > 0)
            {
                w.dunTimer2 = dunTimer2 - 1;
                if (!w.dunTimer2)
                {
                    Pointer<CDngStatusData> dunStatus = w.dunStatus;
                    if (dunStatus->partySize == 1)
                        DeadMes(dunStatus->chara, 360);
                    else
                        AllDeadMes(360);
                }
            }
            if (CGamePad_Down(GamePad, 96) || w.dunTimer <= 0)
            {
                ClearSystemMes();
                btActStatus().word6C = 0;
                w.dunMode = 175;
                CDngStatusData_SetDead(w.dunStatus);
            }
            autoCamTrial();
            break;
        }
        case 202:
        {
            btActStatus().motion = 23;
            int dunTimer2 = w.dunTimer2;
            if (dunTimer2 > 0)
            {
                w.dunTimer2 = dunTimer2 - 1;
                if (!w.dunTimer2)
                    DeadMes(w.dunStatus->chara, 360);
            }
            if (CGamePad_Down(GamePad, 96) || w.dunTimer <= 0)
            {
                ClearSystemMes();
                BtMiniChrSelect_Init(1);
                w.dunStatus->pickUpShown = 0;
                w.dunShownChara = w.dunStatus->chara;
                btActStatus().word6C = 0;
                btActStatus().charaChanged = 1;
                w.dunMode = 295;
            }
            autoCamTrial();
            break;
        }
        case 220:
            w.dunPaused = 1;
            w.dunHudFlag3 = 1;
            w.dunHudFlag4 = 1;
            w.debugStatus.page = 1;
            CGamePad_SetAutoRepeat(GamePad, 61455, 20, 3);
            w.dunMode++;
            break;
        case 221:
        {
            int debugInfomationIF = DebugInfomationIF();
            switch (debugInfomationIF)
            {
            case 1:
                CGamePad_AutoRepeatOff(GamePad);
                w.dunPaused = 0;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunMapCalc = w.debugStatus.setting40;
                w.dunMode = 0;
                break;
            case 40:
            case 90:
                CGamePad_AutoRepeatOff(GamePad);
                w.dunPaused = 0;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunMode++;
                break;
            case 60:
                CGamePad_AutoRepeatOff(GamePad);
                w.dunPaused = 0;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunMode = 227;
                break;
            case 80:
                CGamePad_AutoRepeatOff(GamePad);
                for (int atlaBall = 0; turn(atlaBall < 8); atlaBall++)
                {
                    int atlaNo = w.nowDngMap->atlaBalls[atlaBall].atlaNo;
                    if (atlaNo != -1)
                    {
                        Pointer<CDngStatusData> dunStatus = w.dunStatus;
                        int dunNumber = w.dunNumber;
                        getAtraToSaveData(dunStatus->atlaKinds[atlaNo + dunNumber * 100].id, atlaNo, w.saveDataPtr, dunNumber, dunStatus->floor);
                    }
                }
                w.dunPaused = 0;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunMode = 0;
                break;
            case 100:
                CGamePad_AutoRepeatOff(GamePad);
                w.dunPaused = 0;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunMode = 228;
                break;
            case 120:
            {
                CGamePad_AutoRepeatOff(GamePad);
                int setting44 = w.debugStatus.setting44;
                if (uint32_t(setting44) < 6)
                {
                    jumpTable();
                    switch (setting44)
                    {
                    case 0:
                    {
                        Pointer<CDngStatusData> dunStatus = w.dunStatus;
                        dunStatus->statusErrors[dunStatus->chara] = 0;
                        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                        dunStatus2->statusTimers[dunStatus2->chara] = 0;
                        break;
                    }
                    case 1:
                        BtSetStatusErr(4);
                        break;
                    case 2:
                        BtSetStatusErr(8);
                        break;
                    case 3:
                        BtSetStatusErr(16);
                        break;
                    case 4:
                        BtSetStatusErr(32);
                        break;
                    default:
                        BtSetStatusErr(64);
                        break;
                    }
                }
                w.dunPaused = 0;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunMode = 0;
                break;
            }
            case 140:
                CGamePad_AutoRepeatOff(GamePad);
                w.dunPaused = 0;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunMode = 0;
                break;
            }
            break;
        }
        case 222:
            btEventInfo().nextEvent = w.debugStatus.setting2C;
            btEventInfo().scriptReload = w.debugStatus.setting30;
            btEventInfo().actionMode = 0;
            BtSystemScriptLoad(w.dunNumber);
            w.dunMode = 400;
            break;
        case 227:
        {
            int btUraDungeon = w.btUraDungeon;
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            nowMonstorUnit->baseModelCount = 0;
            nowMonstorUnit->currentUnit = 0;
            for (int alloc = 0; turn(alloc < 16); alloc++)
                nowMonstorUnit->allocs[alloc] = MonstorScriptBuffer + alloc;
            nowMonstorUnit->pendingEvent = -1;
            CMonstorUnit_CleanViewMonstor(nowMonstorUnit, btUraDungeon);
            BtSetEventExtendTable();
            BtLoadMonstor(0);
            CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
            CMonstorUnit_ArrangementPos(w.nowMonstorUnit, w.nowDngMap, w.debugStatus.setting34, -1, 0);
            w.dunMode = 0;
            break;
        }
        case 228:
        {
            int btUraDungeon = w.btUraDungeon;
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            nowMonstorUnit->baseModelCount = 0;
            nowMonstorUnit->currentUnit = 0;
            for (int alloc = 0; turn(alloc < 16); alloc++)
                nowMonstorUnit->allocs[alloc] = MonstorScriptBuffer + alloc;
            nowMonstorUnit->pendingEvent = -1;
            CMonstorUnit_CleanViewMonstor(nowMonstorUnit, btUraDungeon);
            BtSetEventExtendTable();
            BtLoadMonstor(0);
            CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
            CMonstorUnit_ArrangementPos(w.nowMonstorUnit, w.nowDngMap, w.debugStatus.setting3C, w.debugStatus.setting38, 0);
            w.dunMode = 0;
            break;
        }
        case 290:
            btActStatus().attackRunning = 0;
            btActStatus().motion = 0;
            w.dunMode = 0;
            newChangeFx().motionNo = 0;
            newChangeFx().motionFlags = 6;
            newChangeFx().motionOverride = -1.0f;
            newChangeFx().motionFrame = 1.0f;
            w.dunSeStopped = 1;
            SndSeSeqAllStop();
            printf(0x1dc2fa8 /* "se stop !!\n" */);
            if (btActStatus().charaChanged)
            {
                btActStatus().attackGuard = 160;
                setUnitAmbientAnime(160.0f, 1.0f, 255.0f, 0.0f, 0.0f);
                SndSePlay(15, -1, 0);
            }
            else
            {
                setUnitAmbientAnime(90.0f, 1.0f, 250.0f, 250.0f, 250.0f);
                SndSePlay(15, -1, 0);
            }
            btActStatus().charaChanged = 0;
            autoCamTrial();
            break;
        case 295:
            if (BtMiniChrSelect_Loop())
            {
                if (w.dunCharaChanged == 2)
                {
                    ClearSystemMes();
                    w.dunPaused = 1;
                    w.dunMode = 175;
                    CDngStatusData_SetDead(w.dunStatus);
                }
                else
                {
                    if (w.dunShownChara == w.dunSelectChara)
                    {
                        dngMes1().mesId = -1;
                        dngMes2().mesId = -1;
                        dngMesStb().mesId = -1;
                        w.mesWinRemake = 1;
                        w.mesWinRemake2 = 1;
                        dngMessMan().pending = 1;
                        w.dunMoveReset = 0;
                        enemyLifeGage().barEnabled = 1;
                        w.dunMode = 0;
                    }
                    else
                    {
                        dngMes1().mesId = -1;
                        dngMes2().mesId = -1;
                        dngMesStb().mesId = -1;
                        w.mesWinRemake = 1;
                        w.mesWinRemake2 = 1;
                        dngMessMan().pending = 1;
                        w.dunMoveReset = 0;
                        enemyLifeGage().barEnabled = 1;
                        w.dunMode = 290;
                    }
                    autoCamTrial();
                }
            }
            else
                autoCamTrial();
            break;
        case 400:
            LockOffTargte();
            charaMain().motionNo = 0;
            charaMain().motionFlags = 0;
            charaMain().motionOverride = -1.0f;
            btActStatus().attackRunning = 0;
            dngMessMan().pending = 0;
            dngMessMan().messageId = -1;
            dngMessMan().framesLeft = 0;
            dngMessMan().altWindow = 0;
            dngMessMan().word20 = 0;
            dngMessMan().holdFrames = 0;
            dngMes1().mesId = -1;
            dngMes2().mesId = -1;
            dngMesStb().mesId = -1;
            btEventInfo().runEvent = btEventInfo().nextEvent;
            btEventInfo().nextEvent = -1;
            ResetMovePower();
            BtSystemScriptInit();
            if (!btEventInfo().scriptReload)
            {
                printf(0x1dc2f40 /* "********** system mem !!!\n" */);
                btCashBuffer().base = btScriptWorkBuffer().base;
                btCashBuffer().size = 100000;
                btCashBuffer().used = 0;
            }
            if (btEventInfo().scriptReload)
            {
                printf(0x1dc2f60 /* "********** ext mem !!!\n" */);
                CTextureManager_DeleteTextureBlock(TexManager, 42);
                CTextureManager_DeleteTextureBlock(TexManager, 38);
                CTextureManager_CleanUpBuffer(TexManager);
                CTextureManager_CleanUpTextureList(TexManager);
                Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                for (int i = 0; turn(i < 5); i++)
                    CSHOT_EFFECT_Initialize(AddressOf(dunMonsterData, effects[i]));
                CMonstorUnit_CleanViewMonstor(MainMonstorUnit, w.btUraDungeon);
                monstorModelBuffer().used = 0;
                btCashBuffer().base = monstorModelBuffer().base;
                btCashBuffer().size = monstorModelBuffer().size + 35000;
                btCashBuffer().used = 0;
                w.readBuffer = w.dunDataBuffer + 560000;
            }
            if (!BtSystemScriptRun(btEventInfo().runEvent, BtCashBuffer))
            {
                BtSystemScriptAfter();
                w.dunMode = 0;
            }
            else
                w.dunMode++;
            break;
        case 401:
        {
            if (EdEventMode(w.dunCamera, 0) > 0)
            {
                BtSystemScriptAfter();
                w.readBuffer = w.dunDataBuffer;
                dngMes1().mesId = -1;
                dngMes2().mesId = -1;
                dngMesStb().mesId = -1;
                w.mesWinRemake = 1;
                w.mesWinRemake2 = 1;
                dngMessMan().messageId = -1;
                dngMessMan().framesLeft = 0;
                dngMessMan().altWindow = 0;
                dngMessMan().word20 = 0;
                dngMessMan().holdFrames = 0;
                dngMessMan().pending = 1;
                w.dunMode = 0;
                printf(0x1dc2f78 /* "exit script\n" */);
                if (edEventInfo().result == 8)
                    w.dunExitFloor = 1;
            }
            SetBattleStyle(w.dunNumber, 1);
            int request = btEventInfo().request;
            if (uint32_t(request) < 7)
            {
                jumpTable();
                switch (request)
                {
                case 0:
                    break;
                case 1:
                    btEventInfo().request = 0;
                    BtMiniItemSelect();
                    w.dunMode = 410;
                    break;
                case 2:
                    btEventInfo().request = 0;
                    w.dunMode = 160;
                    break;
                case 3:
                    btEventInfo().request = 0;
                    InitDunEnterMenu.from(0x1db4ca0)(23, w.dunNumber, -1);
                    w.dunMenuMode = 4;
                    break;
                case 4:
                    btEventInfo().request = 0;
                    BtSystemScriptAfter();
                    w.readBuffer = w.dunDataBuffer;
                    ClearGateKeyStack();
                    CSaveData_AddNowTime(w.saveDataPtr, 1.0f);
                    dngMes1().mesId = -1;
                    dngMes2().mesId = -1;
                    dngMesStb().mesId = -1;
                    w.mesWinRemake = 1;
                    w.mesWinRemake2 = 1;
                    dngMessMan().messageId = -1;
                    dngMessMan().framesLeft = 0;
                    dngMessMan().altWindow = 0;
                    dngMessMan().word20 = 0;
                    dngMessMan().holdFrames = 0;
                    dngMessMan().pending = 1;
                    if (w.dunStatus->limitZone != -1)
                    {
                        CDngMessageMan_LimmitZone(g_DngMessMan);
                        SndSPSePlay(27, -1);
                    }
                    if (CUserStatus_CheckLife(w.dunStatus) <= 0)
                    {
                        Pointer<CDngStatusData> dunStatus = w.dunStatus;
                        dunStatus->hp[dunStatus->chara] = 1;
                    }
                    w.dunFloorTitle = 1;
                    w.dunMiniMapStatus = 0;
                    w.dunMiniMapSaved = 0;
                    w.dunFloorTitleStep = -96;
                    w.dunFloorTitleFrame = 0;
                    w.dunMode = 0;
                    printf(0x1dc2f88 /* "go dungeon\n" */);
                    break;
                case 5:
                    btEventInfo().request = 0;
                    BtSystemScriptAfter();
                    btEventInfo().nextEvent = btEventInfo().requestEvent;
                    w.dunMode = 400;
                    break;
                default:
                    btEventInfo().request = 0;
                    DngEscapeMsgInit(DngMes2, DngMes1, 0);
                    w.dunMenuMode = 7;
                    break;
                }
            }
            break;
        }
        case 410:
            if (BtMiniItemSelect_Loop())
            {
                w.dunMode = 401;
                dngMes1().mesId = -1;
                dngMes2().mesId = -1;
                dngMesStb().mesId = -1;
            }
            break;
        case 500:
            w.dunMode = 400;
            break;
        case 510:
            if (BtGetGateKey_Loop())
                w.dunMode = 0;
            autoCamTrial();
            break;
        case 520:
            if (BtGetAttach_Loop())
                w.dunMode = 0;
            break;
        case 530:
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            int chara2 = dunStatus->chara;
            if (dunStatus->hp[chara2] >= dunStatus->hpMax[chara2] >> 1)
            {
                dunStatus->pickUpShown = 1;
                w.dunMode++;
            }
            autoCamTrial();
            break;
        }
        case 531:
            if (CGamePad_Down(GamePad, 96))
            {
                ClearSystemMes();
                w.dunStatus->pickUpShown = 0;
                dngMessMan().pending = 1;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunMode = 0;
                btActStatus().attackGuard = 160;
                setUnitAmbientAnime(160.0f, 1.0f, 255.0f, 0.0f, 0.0f);
            }
            autoCamTrial();
            break;
        case 540:
            if (CGamePad_Down(GamePad, w.dunActionButton | w.dunMenuButton))
            {
                ClearSystemMes();
                w.dunPaused = 0;
                w.dunHudFlag3 = 0;
                w.dunHudFlag2 = 0;
                w.dunHudFlag4 = 0;
                w.dunHudFlag = 0;
                w.dunMode = 0;
            }
            autoCamTrial();
            break;
        case 550:
            if (EdFadeOutCheck())
            {
                Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                for (int i = 0; turn(i < 5); i++)
                    CSHOT_EFFECT_Initialize(AddressOf(dunMonsterData, effects[i]));
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
                w.nowMonstorUnit->pendingEvent = -1;
                w.dunPaused = 0;
                w.dunMode = 400;
            }
            break;
        }
        if (w.dunFloorTitle)
        {
            int dunFloorTitleFrame = w.dunFloorTitleFrame;
            switch (dunFloorTitleFrame)
            {
            case 0:
            {
                int alpha = rogoAlphaA().alpha;
                if (alpha < 128)
                    rogoAlphaA().alpha = alpha + 4;
                else
                {
                    rogoAlphaW().wait = 120;
                    w.dunFloorTitleFrame = dunFloorTitleFrame + 1;
                }
                int dunFloorTitleStep = w.dunFloorTitleStep;
                if (dunFloorTitleStep < 32)
                    w.dunFloorTitleStep = dunFloorTitleStep + 2;
                break;
            }
            case 1:
            {
                int wait = rogoAlphaW().wait;
                if (wait > 0)
                    rogoAlphaW().wait = wait - 1;
                else
                    w.dunFloorTitleFrame = dunFloorTitleFrame + 1;
                int dunFloorTitleStep = w.dunFloorTitleStep;
                if (dunFloorTitleStep < 32)
                    w.dunFloorTitleStep = dunFloorTitleStep + 2;
                break;
            }
            case 2:
            {
                int alpha = rogoAlphaA().alpha;
                if (alpha > 0)
                    rogoAlphaA().alpha = alpha - 4;
                else if (w.dunFloorTitleStep >= 32)
                    w.dunFloorTitleFrame = dunFloorTitleFrame + 1;
                int dunFloorTitleStep = w.dunFloorTitleStep;
                if (dunFloorTitleStep < 32)
                    w.dunFloorTitleStep = dunFloorTitleStep + 2;
                break;
            }
            case 3:
                w.dunFloorTitle = 0;
                w.dunFloorTitleFrame = -1;
                break;
            }
            if (w.dunFloorTitleStep >= 32 && w.dunStatus->minimapMode != 3)
            {
                w.dunMiniMapStatus = 1;
                w.dunMiniMapSaved = 1;
            }
        }
        motionDrive();
    }
    DC_OVERLAY_WAITS(dun, 0x1db08a0);
}
