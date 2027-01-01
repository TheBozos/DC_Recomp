// The dungeon's play (MoveChara): the pad, the main character's move, the camera, the traps, the deaths, the map
// jumps, the floor's script. Its words left guest RAM for the native world (world.h).
#include "dc/decomp/actions.h"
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
        Pointer<FVector> dataSlotPos(frame + 0xb0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> rotation(frame + 0xd0);
        Pointer<FVector> transformed(frame + 0xe0);
        Pointer<FMatrix> matrix(frame + 0xf0);
        Pointer<FVector> vector2(frame + 0x130);
        Pointer<FMatrix> lWMatrix(frame + 0x140);
        Pointer<FVector> position(frame + 0x180);
        Pointer<FVector> pos(frame + 0x190);
        Pointer<FVector> rot(frame + 0x1a0);
        Pointer<FVector> vector3(frame + 0x1b0);
        Pointer<FVector> rot2(frame + 0x1c0);
        Pointer<FVector> vector4(frame + 0x1d0);
        Pointer<FVector> vector5(frame + 0x1e0);
        Pointer<FVector> vector6(frame + 0x1f0);
        Pointer<FVector> vector7(frame + 0x200);
        Pointer<FVector> vector8(frame + 0x210);
        Pointer<MoveCheckInfo> moveCheckInfo(frame + 0x220);
        Pointer<FVector> position2(frame + 0x2f0);
        Pointer<BoxCorners> boxCorners(frame + 0x300);
        Pointer<uint8_t> bytes(frame + 0x320);
        Pointer<FVector> vector9(frame + 0x370);
        Pointer<MoveCheckInfo> moveCheckInfo2(frame + 0x380);
        Pointer<BoxCorners> boxCorners2(frame + 0x450);
        Pointer<uint8_t> bytes2(frame + 0x470);
        Pointer<FVector> vector10(frame + 0x4c0);
        Pointer<FVector> vector11(frame + 0x4d0);
        Pointer<FMatrix> lWMatrix2(frame + 0x4e0);
        Pointer<FVector> vector12(frame + 0x520);
        Pointer<FVector> direction(frame + 0x530);
        Pointer<FVector> out(frame + 0x540);
        Pointer<FVector> vector13(frame + 0x550);
        Pointer<MoveCheckInfo> moveCheckInfo3(frame + 0x560);
        Pointer<FVector> position3(frame + 0x630);
        Pointer<BoxCorners> boxCorners3(frame + 0x640);
        Pointer<uint8_t> bytes3(frame + 0x660);
        Pointer<FVector> vector14(frame + 0x6b0);
        Pointer<FVector> vector15(frame + 0x6c0);
        Pointer<FVector> rotation2(frame + 0x6d0);
        Pointer<Float> params(frame + 0x6e0);
        Pointer<FVector> rotation3(frame + 0x700);
        World &w = world();
        if (w.dunEventMode)
        {
            if (edEventInfo().projection > 0.0f)
                MGSetRenderInfo(edEventInfo().projection, 1.0f, Float(65535));
            else
                MGSetRenderInfo(800.0f, 1.0f, Float(65535));
        }
        else
            MGSetRenderInfo(800.0f, 1.0f, Float(65535));
        sceVu0CopyVector(dataSlotPos, w.dunMainChara + 544);
        Float angleH = CCamera_GetAngleH(w.dunCamera);
        w.dunCameraKeep2 = w.dunCamera.address;
        w.dunCameraKeep = w.dunMainChara;
        Float lXf = CGamePad_GetLXf(GamePad);
        Float stick = lXf;
        w.dunCamAngle = lXf;
        Float lYf = CGamePad_GetLYf(GamePad);
        Float rXf = CGamePad_GetRXf(GamePad);
        Float rYf = CGamePad_GetRYf(GamePad);
        *vector = FVector{0.0f, 0.0f, 1.0f, 1.0f};
        CFrame_GetRotation(charaMain().rootFrame, rotation);
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix, matrix, moveCharaFrame->rotation.y);
        sceVu0ApplyMatrix(transformed, matrix, vector);
        sceVu0Normalize(AddressOf(g_BtActStatus, dirX), transformed);
        Double dirX = stick * cos(angleH);
        btActStatus().dirX = Float(dirX + lYf * sinf(angleH));
        Double dirZ = lYf * cos(angleH);
        btActStatus().dirZ = Float(dirZ - stick * sinf(angleH));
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
        switch (w.dunMode)
        {
        case 0:
            if (CheckTrialEnd())
                w.dunExitDungeon = 1;
            else if (CGamePad_Down(GamePad, 2048))
            {
                printf("pause!!\n", 2048);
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
                Double moveX = stick * cos(angleH);
                Float stepX = Float(moveX + lYf * sinf(angleH));
                Float velX = stepX;
                btActStatus().moveX = stepX;
                Double moveZ = lYf * cos(angleH);
                Float stepZ = Float(moveZ - stick * sinf(angleH));
                Float velZ = stepZ;
                btActStatus().moveZ = stepZ;
                if (StatusErrCheck(64))
                {
                    velX /= 2.0f;
                    velZ /= 2.0f;
                }
                btActStatus().frozen = 0;
                if (StatusErrCheck(4))
                {
                    stick = 0.0f;
                    velX = 0.0f;
                    lYf = 0.0f;
                    velZ = 0.0f;
                    btActStatus().frozen = 1;
                }
                velo().velX = velX;
                velo().velZ = velZ;
                Double turnX = rXf * cos(angleH);
                velo2().x = Float(turnX + rYf * sinf(angleH));
                Double turnZ = rYf * cos(angleH);
                velo2().z = Float(turnZ - rXf * sinf(angleH));
                Float distance = DistVector(g_velo_2);
                w.dunMoveDist = distance;
                btActStatus().moveDist = distance;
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
                    w.dunStatus->standing = 1;
                else
                    w.dunStatus->standing = 0;
                if (w.dunStatus->stockFull)
                {
                    w.dunStatus->stockFull = 0;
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
                    if (CGamePad_Down(GamePad, actionButtons(actions::Menu)))
                    {
                        int flag = 0;
                        if (0.0f == velX && 0.0f == velZ && !btActStatus().attackRunning)
                            flag = 1;
                        Pointer<CDngStatusData> dunStatus = w.dunStatus;
                        if (dunStatus->hp[dunStatus->chara] <= 0)
                            flag = 0;
                        if (btActStatus().frozen || flag)
                        {
                            dunStatus->stockFull = 0;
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
                        Float angle = atan2f(velX, velZ);
                        Float facing = unitRotation(w.dunMainChara, angle);
                        CFrame_SetRotation(w.dunMainChara, 0.0f, facing, 0.0f);
                    }
                    charaMain().motion.motionInfo[0].step = 0.05f;
                    btActStatus().motion = keyCtrl(stick, lYf, charaMain().motion.motionInfo);
                    Pointer<CDngStatusData> dunStatus = w.dunStatus;
                    if (dunStatus->hp[dunStatus->chara] <= 0)
                        btActStatus().motion = 23;
                    if (btActStatus().hitRecover)
                    {
                        if (w.dunMoveDist >= 0.8f && !dunStatus->chara)
                            btActStatus().motion = 29;
                        btActStatus().hitRecover--;
                    }
                    int attackGuard = btActStatus().attackGuard;
                    if (attackGuard > 0)
                        btActStatus().attackGuard = attackGuard - 1;
                    if (CGamePad_Down(GamePad, actionButtons(actions::ChangeCharacter)) && w.dunStatus->partySize >= 2 && !btActStatus().attackRunning)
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
                        sceVu0CopyVector(vector2, w.dunMainChara + 544);
                        if (w.dunMoveStatic[0] >= 5)
                        {
                            CDungeonMap_checkMask.from(0x1db159c)(w.nowDngMap, vector2->x, vector2->z);
                            w.dunMoveStatic[0] = 0;
                        }
                        w.dunMoveStatic[0]++;
                        if (!btActStatus().attackRunning)
                        {
                            if (CGamePad_Down(GamePad, 32768))
                            {
                                SndSePlay(0, -1, 0);
                                if (w.dunItemSlot < 2)
                                    w.dunItemSlot = 3;
                                else
                                    w.dunItemSlot--;
                                activeItem().selectedSlot = w.dunItemSlot;
                            }
                            if (CGamePad_Down(GamePad, 8192))
                            {
                                SndSePlay(0, -1, 0);
                                if (w.dunItemSlot >= 3)
                                    w.dunItemSlot = 1;
                                else
                                    w.dunItemSlot++;
                                activeItem().selectedSlot = w.dunItemSlot;
                            }
                        }
                        if (CGamePad_Down(GamePad, actionButtons(actions::LockOn)))
                        {
                            if (w.dunLockOnIndex == -1)
                            {
                                CFrame_GetLWMatrix(w.dunMainChara, lWMatrix);
                                Float facing = Float(Double(atan2f(lWMatrix->m20, lWMatrix->m22)) - 3.141592653589793);
                                CCameraFollow_SetAngle(w.dunCamera, facing);
                            }
                            else if (!w.dunTarget)
                            {
                                if (w.dunLockOnIndex != -1)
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
                        if (CGamePad_Down(GamePad, actionButtons(actions::NextTarget)) && !btActStatus().frozen && w.dunTarget)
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
                            nowMonstorUnit->units[dunLockOnIndex].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[dunLockOnIndex]), position);
                            atan2f(dataSlotPos->x - position->x, dataSlotPos->z - position->z);
                            Float angle = atan2f(position->x - dataSlotPos->x, position->z - dataSlotPos->z);
                            if (btActStatus().moveDist <= 0.0f)
                            {
                                Float facing = unitRotation(w.dunMainChara, angle);
                                CFrame_SetRotation(w.dunMainChara, 0.0f, facing, 0.0f);
                            }
                            else
                                CFrame_SetRotation(w.dunMainChara, 0.0f, angle, 0.0f);
                            if (!btActStatus().attackRunning)
                            {
                                btActStatus().motion = 18;
                                charaMain().motion.motionInfo[18].step = 0.2f;
                                angle = angle - atan2f(velX, velZ);
                                if (angle < -3.141592f)
                                    angle += 6.283184f;
                                if (angle > 3.141592f)
                                    angle -= 6.283184f;
                                int motion = 18;
                                if (angle > -1.2f && angle < 1.2f)
                                    motion = 21;
                                if (angle < -2.6f || angle > 2.6f)
                                    motion = 22;
                                if (angle > 1.2f && angle < 2.6f)
                                    motion = 19;
                                if (angle < -1.2f && angle > -2.6f)
                                    motion = 20;
                                if (btActStatus().moveDist > 0.0f)
                                {
                                    btActStatus().motion = motion;
                                    Float step = 0.2f + btActStatus().moveDist;
                                    if (step >= 1.0f)
                                        step = 1.0f;
                                    charaMain().motion.motionInfo[motion].step = step;
                                }
                            }
                        }
                        if (w.dunStatus->chara == 1 && btActStatus().attackKind == 12 && (0.0f != velX || 0.0f != velZ))
                        {
                            Float angle = atan2f(velX, velZ);
                            Float facing = unitRotation(w.dunMainChara, angle);
                            CFrame_SetRotation(w.dunMainChara, 0.0f, facing, 0.0f);
                        }
                        if (CGamePad_On(GamePad, actionButtons(actions::Block)) && w.dunTarget && !btActStatus().frozen && !btActStatus().inHealZone && !btActStatus().attackRunning)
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
                                stick = Float(charaMain().motion.motionInfo[8].endFrame);
                                Float motionFrame = charaMain().motion.state.time;
                                if (motionFrame >= stick - 1.0f && motionFrame < stick)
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
                                if (!CGamePad_On(GamePad, actionButtons(actions::Block)))
                                {
                                    btActStatus().attackKind = 10;
                                    btActStatus().motion = 10;
                                    w.dunBattleTold = 1;
                                }
                            }
                            if (btActStatus().attackKind == 10)
                            {
                                btActStatus().motion = 10;
                                stick = Float(charaMain().motion.motionInfo[10].endFrame);
                                Float motionFrame = charaMain().motion.state.time;
                                if (motionFrame >= stick - 1.5f && motionFrame < stick)
                                    btActStatus().attackRunning = 0;
                            }
                        }
                        if (w.nowMonstorUnit->pendingEvent != -1)
                        {
                            btEventInfo().nextEvent = w.nowMonstorUnit->pendingEvent;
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
                                if (btEventInfo().clearEvent != -1)
                                {
                                    btEventInfo().nextEvent = btEventInfo().clearEvent;
                                    btEventInfo().scriptReload = btEventInfo().clearReload;
                                    btEventInfo().clearEvent = -1;
                                    btEventInfo().clearReload = 0;
                                    printf("dead script !!\n");
                                    w.dunMode = 400;
                                    break;
                                }
                            }
                            Pointer<DngTrapCircle> trapCircle = CDungeonMap_DistTrapCircle(w.nowDngMap);
                            if (trapCircle)
                            {
                                SetSystemMes(Run_TrapCircle(trapCircle) + 300, 150, 8, 0, 0, 0);
                                dngMessMan().holdFrames = 150;
                            }
                            if (CUserStatus_CheckLife(w.dunStatus))
                            {
                                int error = CRandomItem_checkErr(w.dunRandomItem);
                                if (error)
                                {
                                    ClearSystemMes();
                                    if (error == 1)
                                        SetSystemMes(72, 120, 8, 0, 0, 0);
                                    if (error == 2)
                                        SetSystemMes(81, 120, 8, 0, 0, 0);
                                    dngMessMan().holdFrames = 120;
                                    break;
                                }
                                int pending = CRandomItem_checkEvent(w.dunRandomItem);
                                if (pending != -1)
                                {
                                    int attachKind = pending - 195;
                                    if (uint32_t(attachKind) < 12)
                                    {
                                        jumpTable();
                                        switch (attachKind)
                                        {
                                        case 2:
                                        case 4:
                                        case 5:
                                            break;
                                        default:
                                            CDngStatusData_GetItem(w.dunStatus, pending, 0);
                                            BtGetGateKey_Init(pending);
                                            w.dunMode = 510;
                                            goto L1;
                                        }
                                    }
                                    BtGetAttach_Init(w.dunNumber, pending);
                                    dngMessMan().holdFrames = 120;
                                    SndSePlay(223, -1, 0);
                                    autoCamTrial();
                                }
                            }
                        L1:
                            if (CUserStatus_CheckLife(w.dunStatus))
                            {
                                int pending = CStealItem_checkEvent(StealItem);
                                if (pending != -1)
                                {
                                    BtGetAttach_Init(w.dunNumber, pending);
                                    dngMessMan().holdFrames = 120;
                                    SndSePlay(223, -1, 0);
                                    autoCamTrial();
                                }
                            }
                            if (btActStatus().padOn && !btActStatus().frozen)
                            {
                                Pointer<CDungeonEventData> dataSlotPos2 = CDungeonEventMan_SearchDataSlotPos2(w.dunEventMan, dataSlotPos);
                                if (dataSlotPos2 && dataSlotPos2->event->hitKind != -1 && dataSlotPos2->triggeredBy == w.dunStatus->chara)
                                    dataSlotPos2 = nullptr;
                                btEventInfo().nextEvent = -1;
                                if (dataSlotPos2)
                                {
                                    if (dataSlotPos2->event->nextEvent != -1)
                                    {
                                        btEventInfo().nextEvent = dataSlotPos2->event->nextEvent;
                                        btEventInfo().scriptReload = dataSlotPos2->event->scriptReload;
                                        btEventInfo().eventStarted = 1;
                                        btEventInfo().actionMode = 0;
                                        sceVu0CopyVector(pos, AddressOf(dataSlotPos2, pos));
                                        sceVu0CopyVector(rot, AddressOf(dataSlotPos2, rot));
                                        sceVu0CopyVector(g_BtEventInfo, pos);
                                        sceVu0CopyVector(AddressOf(g_BtEventInfo, rotX), rot);
                                    }
                                }
                                if (btEventInfo().nextEvent != -1)
                                {
                                    if (dataSlotPos2->event->hitKind != -1 && CGamePad_Down(GamePad, actionButtons(actions::Interact)))
                                    {
                                        int chara = w.dunStatus->chara;
                                        if (chara == dataSlotPos2->event->hitKind)
                                            dataSlotPos2->triggeredBy = chara;
                                        w.dunMode = 400;
                                        btEventInfo().actionMode = 0;
                                        btEventInfo().charaHelp = 1;
                                    }
                                    if (dataSlotPos2->event->leavesDungeon)
                                    {
                                        EdFadeInit();
                                        EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                                        btEventInfo().eventStarted = 0;
                                        w.dunMode = 500;
                                        break;
                                    }
                                    if (dataSlotPos2->word30 && CGamePad_Down(GamePad, actionButtons(actions::UseItem)))
                                    {
                                        w.dunMode = 400;
                                        btEventInfo().actionMode = 2;
                                        break;
                                    }
                                    if (CGamePad_Down(GamePad, actionButtons(actions::Interact)))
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
                            if (CGamePad_Down(GamePad, actionButtons(actions::Attack) | actionButtons(actions::Interact) | actionButtons(actions::UseItem)) && !btActStatus().frozen && btActStatus().inHealZone)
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
                            else if (CGamePad_Down(GamePad, actionButtons(actions::Attack) | actionButtons(actions::Interact)) && btActStatus().floorAttrA == 10 && !btActStatus().frozen && w.dunStatus->chara == 5)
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
                                if (CGamePad_Down(GamePad, actionButtons(actions::Attack) | actionButtons(actions::Interact)) && !btActStatus().frozen && !btActStatus().bombWait)
                                {
                                    int btBoxIndex = w.btBoxIndex;
                                    if (btBoxIndex != -1 && !btActStatus().hitRecover && CGamePad_Down(GamePad, actionButtons(actions::Interact)))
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
                                                if (nowDngMap->treasureBoxes[index].itemTrap)
                                                {
                                                    if (nowDngMap->treasureBoxes[index].itemTrap != 5)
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
                                                        *rot2 = FVector{0.0f, 0.0f, 0.0f, 1.0f};
                                                        sceVu0CopyVector(vector3, AddressOf(nowDngMap, events[btBoxIndex].posX));
                                                        sceVu0CopyVector(g_BtEventInfo, vector3);
                                                        sceVu0CopyVector(AddressOf(g_BtEventInfo, rotX), rot2);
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
                                                if (!w.dunStatus->chara)
                                                {
                                                    w.dunMode = 140;
                                                    flag = 1;
                                                    SndSePlay(1, -1, 0);
                                                }
                                                else
                                                {
                                                    NotGetAtraMes(int8_t(w.dunStatus->chara), 90);
                                                    dngMessMan().holdFrames = 90;
                                                }
                                            }
                                            break;
                                        case 8:
                                        {
                                            int index = nowDngMap->events[btBoxIndex].index;
                                            if (nowDngMap->treasureBoxes[index].unit >= 0 && nowDngMap->treasureBoxes[index].unit < 17)
                                                w.nowMonstorUnit->slots[nowDngMap->treasureBoxes[index].unit].mimicState = 1;
                                            w.nowDngMap->treasureBoxes[index].used = 0;
                                            w.nowDngMap->events[w.btBoxIndex].kind = -1;
                                            flag = 1;
                                            break;
                                        }
                                        }
                                        if (flag)
                                            break;
                                    }
                                    else if (CGamePad_Down(GamePad, actionButtons(actions::Attack)))
                                    {
                                        int chara = w.dunStatus->chara;
                                        if (uint32_t(chara) < 6)
                                        {
                                            jumpTable();
                                            switch (chara)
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
                                    int chara = w.dunStatus->chara;
                                    if (uint32_t(chara) < 6)
                                    {
                                        jumpTable();
                                        switch (chara)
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
                                if (CGamePad_On(GamePad, actionButtons(actions::UseItem)) && !btActStatus().frozen && !w.dunTarget)
                                {
                                    if (!w.debugStatus.collision)
                                        w.dunPulseOn = 1;
                                    if (!btActStatus().attackRunning && w.dunMode != 240 && btActStatus().padOn)
                                    {
                                        int dunStatus2 = AddressOf(w.dunStatus, packSize).address;
                                        if (CActiveItemPack_CheckStatusType(g_activeItem) == 3)
                                        {
                                            if (Element(CDngStatusData, slotCounts, uint32_t(w.dunItemSlot * 2 + dunStatus2 + 6)) > 0)
                                            {
                                                w.dunPulseOn = 1;
                                                int activeItemUses = w.dunStatus->activeItemUses[w.dunItemSlot - 1] - 1;
                                                w.dunStatus->activeItemUses[w.dunItemSlot - 1] = activeItemUses;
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
                                if (CGamePad_Down(GamePad, actionButtons(actions::UseItem)) && !btActStatus().frozen && !btActStatus().attackRunning && w.dunMode != 240 && btActStatus().padOn)
                                {
                                    dunStatus = w.dunStatus;
                                    int itemUsed = checkItemUsed(w.dunItemSlot - 1);
                                    if (CActiveItemPack_CheckStatusType(g_activeItem) == 2 && itemUsed && dunStatus->slotCounts[w.dunItemSlot - 1] > 0)
                                    {
                                        w.dunHudFlag3 = 1;
                                        w.dunHudFlag4 = 1;
                                        btActStatus().attackRunning = 3;
                                        btActStatus().padOn = 0;
                                        btActStatus().attackProtect = 1;
                                        if (activeItem().modelHandle == -1)
                                            activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)]);
                                    }
                                    if (CActiveItemPack_CheckStatusType(g_activeItem) == 4 && itemUsed && dunStatus->slotCounts[w.dunItemSlot - 1] > 0)
                                    {
                                        setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
                                        SndSePlay(19, -1, 0);
                                        usedActiveItem(w.dunStatus, g_activeItem->itemIds[int(activeItem().selectedSlot)]);
                                        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                                        if (dunStatus2->slotCounts[w.dunItemSlot - 1] != 1)
                                            dunStatus2->slotCounts[w.dunItemSlot - 1]--;
                                        else
                                        {
                                            dunStatus2->slotItems[w.dunItemSlot - 1] = -1;
                                            dunStatus2->slotCounts[w.dunItemSlot - 1] = 0;
                                            int dunItemSlot = w.dunItemSlot;
                                            if (g_activeItem->slotModels[dunItemSlot] != -1)
                                            {
                                                CMainItemModel_DeleteModel(activeItem().modelMan, g_activeItem->slotModels[dunItemSlot]);
                                                g_activeItem->slotModels[dunItemSlot] = -1;
                                            }
                                        }
                                        SndSePlay(440, -1, 0);
                                    }
                                    if (CActiveItemPack_CheckStatusType(g_activeItem) == 1 && btActStatus().padOn && itemUsed && btActStatus().attackRunning != 2 && dunStatus->slotCounts[w.dunItemSlot - 1] > 0)
                                    {
                                        printf("throw !!\n");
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
                                            sceVu0CopyVector(vector4, AddressOf(CharaMain, position));
                                            getCharacterVector(g_BombInfo, 0.0f);
                                            bombInfo().targetX = bombInfo().targetX + (vector4->x + 30.0f * bombInfo().targetX);
                                            bombInfo().targetY = vector4->y;
                                            bombInfo().targetZ = bombInfo().targetZ + (vector4->z + 30.0f * bombInfo().targetZ);
                                            btActStatus().motion = 26;
                                            btActStatus().padOn = 0;
                                            btActStatus().attackProtect = 1;
                                            if (activeItem().modelHandle == -1)
                                                activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)]);
                                        }
                                    }
                                }
                                Pointer<CDungeonEventData> dataSlotPos2 = CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, dataSlotPos);
                                if (dataSlotPos2 && btActStatus().padOn && dataSlotPos2->event->hitKind != -1)
                                {
                                    btEventInfo().nextEvent = -1;
                                    int nextEvent = dataSlotPos2->event->nextEvent;
                                    if (nextEvent != -1)
                                    {
                                        btEventInfo().nextEvent = nextEvent;
                                        btEventInfo().scriptReload = dataSlotPos2->event->scriptReload;
                                        btEventInfo().actionMode = 0;
                                        sceVu0CopyVector(vector5, AddressOf(dataSlotPos2, pos));
                                        sceVu0CopyVector(vector6, AddressOf(dataSlotPos2, rot));
                                        sceVu0CopyVector(g_BtEventInfo, vector5);
                                        sceVu0CopyVector(AddressOf(g_BtEventInfo, rotX), vector6);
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
                                            charaMain().motion.motionInfo[30].step = 0.2f + dunMoveDist / 2.0f;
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
                                        charaMain().motion.motionInfo[33].step = 0.2f + dunMoveDist / 2.0f;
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
                                    stick = Float(charaMain().motion.motionInfo[4].endFrame);
                                    Float motionFrame = charaMain().motion.state.time;
                                    if (motionFrame >= stick - 2.0f && motionFrame <= stick)
                                        btActStatus().attackRunning = 0;
                                    else
                                        btActStatus().motion = 4;
                                }
                                if (btActStatus().attackRunning == 5)
                                {
                                    stick = Float(charaMain().motion.motionInfo[6].endFrame);
                                    Float motionFrame = charaMain().motion.state.time;
                                    if (motionFrame >= stick - 2.0f && motionFrame <= stick)
                                        btActStatus().attackRunning = 0;
                                    else
                                        btActStatus().motion = 6;
                                }
                                if (CUserStatus_CheckLife(w.dunStatus) <= 0 && !btActStatus().attackGuard && btActStatus().attackRunning != 5)
                                {
                                    dunStatus = w.dunStatus;
                                    dunStatus->hp[dunStatus->chara] = 0;
                                    w.dunTimer = 360;
                                    w.dunTimer2 = 60;
                                    btActStatus().frozen = 0;
                                    dunStatus = w.dunStatus;
                                    dunStatus->statusErrors[dunStatus->chara] = 0;
                                    dunStatus = w.dunStatus;
                                    dunStatus->statusTimers[dunStatus->chara] = 0;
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
                                            Float x = AddressOf(g_blowVelo, x)[i];
                                            if (x < 0.0f)
                                            {
                                                Float x2 = x + 0.018f;
                                                AddressOf(g_blowVelo, x)[i] = x2;
                                                if (x2 >= -0.01f)
                                                    AddressOf(g_blowVelo, x)[i] = 0.0f;
                                            }
                                            else
                                            {
                                                x -= 0.018f;
                                                AddressOf(g_blowVelo, x)[i] = x;
                                                if (x <= 0.01f)
                                                    AddressOf(g_blowVelo, x)[i] = 0.0f;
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
                                        sceVu0ScaleVectorXYZ(vector7, AddressOf(g_BtActStatus, lungeX), lungeSpeed);
                                        velo().velX += vector7->x;
                                        velo().velZ += vector7->z;
                                        lungeSpeed = btActStatus().lungeSpeed - btActStatus().lungeDecay;
                                        btActStatus().lungeSpeed = lungeSpeed;
                                        if (lungeSpeed <= 0.0f)
                                            btActStatus().lungeSpeed = 0.0f;
                                    }
                                    btActStatus().floorAttrA = 0;
                                    if (!w.debugStatus.collision)
                                    {
                                        dataSlotPos->x += velo().velX;
                                        dataSlotPos->y += velo().velY;
                                        dataSlotPos->z += velo().velZ;
                                    }
                                    else if (w.nowDngMap->mapNumber != 1)
                                    {
                                        w.workBuffer->used = 0;
                                        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                                        Float x = dataSlotPos->x;
                                        boxCorners->maxX = 20.0f + x;
                                        Float y = dataSlotPos->y;
                                        boxCorners->maxY = 20.0f + y;
                                        Float z = dataSlotPos->z;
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
                                                    sceVu0CopyVector(position2, AddressOf(nowDngMap, parts[part].subOffsets[0]));
                                                    nowDngMap = w.nowDngMap;
                                                    int subTurns = fptosi(nowDngMap->parts[part].subTurns[0]);
                                                    int i = subTurns + nowDngMap->parts[part].mainTurns;
                                                    if (i >= 4)
                                                        i -= 3;
                                                    if (i == 3)
                                                        i = -1;
                                                    CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i)) / 180.0f, 0.0f);
                                                    CFrame_SetPosition(mainFrame, position2);
                                                    int dunMoveCount = w.dunMoveCount;
                                                    int polyCount = CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners);
                                                    w.dunMoveCount += polyCount;
                                                }
                                            }
                                            part++;
                                        }
                                        for (int chest = 0; turn(chest < 24); chest++)
                                        {
                                            Pointer<DngMap> nowDngMap = w.nowDngMap;
                                            if (nowDngMap->treasureBoxes[chest].used)
                                            {
                                                Pointer<CFrame> treasureBoxCollision = nowDngMap->treasureBoxCollision;
                                                CFrame_SetPosition(treasureBoxCollision, AddressOf(nowDngMap, treasureBoxes[chest].posX));
                                                int dunMoveCount = w.dunMoveCount;
                                                int polyCount = CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc + dunMoveCount * 80, boxCorners);
                                                w.dunMoveCount += polyCount;
                                            }
                                        }
                                        w.dunMoveCount = CDungeonMap_CreateCollision(w.nowDngMap, n1_Alloc, boxCorners, w.dunMoveCount);
                                        w.dunMoveCount = CDranMapField_AddCollision(w.nowDranMapField, n1_Alloc, w.dunMoveCount, boxCorners);
                                        CMonstorUnit_MoveCheck(w.nowMonstorUnit, dataSlotPos, g_velo_2, w.dunTarget);
                                        int skipAttr = 1;
                                        if (w.dunStatus->chara == 5)
                                            skipAttr = 8;
                                        MoveCheck.from(0x1db39f4)(dataSlotPos, g_velo_2, vector8, moveCheckInfo, n1_Alloc, w.dunMoveCount, skipAttr);
                                        int dunMoveCount = w.dunMoveCount;
                                        if (dunMoveCount >= 400)
                                            printf("er -> %d\n", dunMoveCount);
                                        sceVu0SubVector(ref_off, vector8, dataSlotPos);
                                        Float velY = velo().velY;
                                        veloOld().y = velY;
                                        velY -= 0.1f;
                                        velo().velY = velY;
                                        if (velY < -10.0f)
                                            velo().velY = -10.0f;
                                        sceVu0CopyVector(dataSlotPos, vector8);
                                        if (moveCheckInfo->onFloor)
                                        {
                                            velo().velY = 0.0f;
                                            copyBlock(bytes, AddressOf(moveCheckInfo, poly2), 80, 16);
                                            btActStatus().floorAttrB = uint16_t(moveCharaFrame->floorAttrs1[1]);
                                            btActStatus().floorAttrA = uint16_t(moveCharaFrame->floorAttrs1[0]);
                                        }
                                        if (moveCheckInfo->polyFound)
                                            btActStatus().groundGap = dataSlotPos->y - moveCharaFrame->check1.foot.y;
                                    }
                                    else
                                    {
                                        w.workBuffer->used = 0;
                                        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                                        Float x = dataSlotPos->x;
                                        boxCorners2->maxX = 20.0f + x;
                                        Float y = dataSlotPos->y;
                                        boxCorners2->maxY = 20.0f + y;
                                        Float z = dataSlotPos->z;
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
                                                    nowDngMap = w.nowDngMap;
                                                    int nextEvent = nowDngMap->cells[i2 + i * 20].turn;
                                                    if (part == -1)
                                                        mainTurns = 0;
                                                    else
                                                        mainTurns = nowDngMap->parts[part].mainTurns;
                                                    int i3 = nextEvent + mainTurns;
                                                    if (i3 >= 4)
                                                        i3 -= 3;
                                                    if (i3 == 3)
                                                        i3 = -1;
                                                    CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i3)) / 180.0f, 0.0f);
                                                    CFrame_SetPosition2(mainFrame, 160.0f * Float(i2), 0.0f, 160.0f * Float(i));
                                                    int dunMoveCount = w.dunMoveCount;
                                                    int polyCount = CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners2);
                                                    w.dunMoveCount += polyCount;
                                                }
                                            }
                                        }
                                        for (int chest = 0; turn(chest < 24); chest++)
                                        {
                                            Pointer<DngMap> nowDngMap = w.nowDngMap;
                                            if (nowDngMap->treasureBoxes[chest].used)
                                            {
                                                Pointer<CFrame> treasureBoxCollision = nowDngMap->treasureBoxCollision;
                                                CFrame_SetPosition(treasureBoxCollision, AddressOf(nowDngMap, treasureBoxes[chest].posX));
                                                int dunMoveCount = w.dunMoveCount;
                                                int polyCount = CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc + dunMoveCount * 80, boxCorners2);
                                                w.dunMoveCount += polyCount;
                                            }
                                        }
                                        w.dunMoveCount = CDungeonMap_CreateCollision(w.nowDngMap, n1_Alloc, boxCorners2, w.dunMoveCount);
                                        CMonstorUnit_MoveCheck(w.nowMonstorUnit, dataSlotPos, g_velo_2, w.dunTarget);
                                        int skipAttr = 1;
                                        if (w.dunStatus->chara == 5)
                                            skipAttr = 8;
                                        MoveCheck.from(0x1db3ea0)(dataSlotPos, g_velo_2, vector9, moveCheckInfo2, n1_Alloc, w.dunMoveCount, skipAttr);
                                        int dunMoveCount = w.dunMoveCount;
                                        if (dunMoveCount >= 400)
                                            printf("er -> %d\n", dunMoveCount);
                                        sceVu0SubVector(ref_off, vector9, dataSlotPos);
                                        Float velY = velo().velY;
                                        veloOld().y = velY;
                                        velY -= 0.1f;
                                        velo().velY = velY;
                                        if (velY < -10.0f)
                                            velo().velY = -10.0f;
                                        sceVu0CopyVector(dataSlotPos, vector9);
                                        if (moveCheckInfo2->onFloor)
                                        {
                                            velo().velY = 0.0f;
                                            copyBlock(bytes2, AddressOf(moveCheckInfo2, poly2), 80, 16);
                                            btActStatus().floorAttrB = uint16_t(moveCharaFrame->floorAttrs2[1]);
                                            btActStatus().floorAttrA = uint16_t(moveCharaFrame->floorAttrs2[0]);
                                        }
                                        if (moveCheckInfo2->polyFound)
                                            btActStatus().groundGap = dataSlotPos->y - moveCharaFrame->check2.foot.y;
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
                                    if (dataSlotPos->y <= -30.0f && !w.dunNumber)
                                    {
                                        dunStatus = w.dunStatus;
                                        CUserStatus_AddNowLife(dunStatus, dunStatus->chara, -40, 10.0f);
                                        setUnitAmbientAnime(120.0f, 1.0f, 255.0f, 0.0f, 0.0f);
                                        ResetStatusInfo();
                                        btEventInfo().nextEvent = 5;
                                        btEventInfo().scriptReload = 0;
                                        EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                                        w.dunMode = 500;
                                    }
                                    else
                                    {
                                        Float motionFrame = charaMain().motion.state.time;
                                        if (motionFrame >= Float(303) && motionFrame <= 318.0f)
                                        {
                                            sceVu0CopyVector(vector10, w.dunMainChara + 544);
                                            CRunEffect_Set(CRunFx_2, vector10);
                                        }
                                        if (!btActStatus().frozen)
                                        {
                                            flag = 0;
                                            motionFrame = charaMain().motion.state.time;
                                            if (motionFrame >= 75.0f && motionFrame <= 76.0f)
                                                flag = 1;
                                            if (motionFrame >= 77.0f && motionFrame <= 78.0f)
                                                flag = 1;
                                            if (motionFrame >= 85.0f && motionFrame <= 86.0f)
                                                flag = 1;
                                            if (motionFrame >= 87.0f && motionFrame <= 88.0f)
                                                flag = 1;
                                            if (charaMain().motionNo == 2)
                                            {
                                                if (DistVector(g_velo_2) < 0.4f)
                                                    flag = 0;
                                                else
                                                {
                                                    if (motionFrame >= 38.0f && motionFrame <= 39.0f)
                                                        flag = 1;
                                                    if (motionFrame >= 45.0f && motionFrame <= 46.0f)
                                                        flag = 1;
                                                }
                                            }
                                            if (flag)
                                            {
                                                sceVu0CopyVector(vector11, w.dunMainChara + 544);
                                                if (w.dunStatus->chara != 5)
                                                    CRunEffect_Set(CRunFx_2, vector11);
                                            }
                                        }
                                        HealingWater();
                                        rXf = CGamePad_GetRXf(GamePad);
                                        Float camTrialDistance = -CGamePad_GetRYf(GamePad);
                                        CCameraFollow_AddHeight(w.dunCamera, camTrialDistance);
                                        if (CCameraFollow_GetHeight(w.dunCamera) >= 30.0f)
                                            CCameraFollow_SetHeight(w.dunCamera, 30.0f);
                                        CCameraFollow_AddAngle(w.dunCamera, 0.04f * -rXf);
                                        if (!w.dunTarget)
                                        {
                                            if (CGamePad_On(GamePad, actionButtons(actions::CameraRight)))
                                                CCameraFollow_AddAngle(w.dunCamera, -0.034906585f);
                                            if (CGamePad_On(GamePad, actionButtons(actions::CameraLeft)))
                                                CCameraFollow_AddAngle(w.dunCamera, 0.034906585f);
                                        }
                                        if (CGamePad_On(GamePad, actionButtons(actions::CameraBehind)))
                                        {
                                            CFrame_GetLWMatrix(w.dunMainChara, lWMatrix2);
                                            Float facing = Float(Double(atan2f(lWMatrix2->m20, lWMatrix2->m22)) - 3.141592653589793);
                                            CCameraFollow_SetAngle(w.dunCamera, facing);
                                        }
                                        if (CGamePad_Down(GamePad, actionButtons(actions::FirstPerson)) && !btActStatus().hitRecover && !btActStatus().attackProtect)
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
                                            Float y = dataSlotPos->y;
                                            if (y < -100.0f)
                                                dataSlotPos->y = y + 200.0f;
                                            CFrame_SetPosition2(w.dunMainChara, dataSlotPos->x, dataSlotPos->y, dataSlotPos->z);
                                            sceVu0CopyVector(vector12, dataSlotPos);
                                            vector12->x += 7.0f * refOff().x;
                                            vector12->y += btActStatus().shakeOffset + (6.0f + (2.0f * refOff().y + moveCharaReference().y));
                                            vector12->z += 7.0f * refOff().z;
                                            CCameraFollow_SetFollow(w.dunCamera, vector12->x, vector12->y, vector12->z);
                                            if (w.dunTarget)
                                            {
                                                Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                                                int dunLockOnIndex = w.dunLockOnIndex;
                                                nowMonstorUnit->units[dunLockOnIndex].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[dunLockOnIndex]), out);
                                                distance = DistVector2(out, dataSlotPos);
                                                *direction = {out->x - dataSlotPos->x, out->y - dataSlotPos->y, out->z - dataSlotPos->z, 1.0f};
                                                if (distance >= 20.0f)
                                                    distance = 20.0f;
                                                sceVu0Normalize(direction, direction);
                                                sceVu0ScaleVectorXYZ(direction, direction, distance);
                                                direction->y = 0.0f;
                                                CCameraFollow_SetFollow(w.dunCamera, dataSlotPos->x + direction->x, btActStatus().shakeOffset + (direction->y + (6.0f + dataSlotPos->y + moveCharaReference().y)), dataSlotPos->z + direction->z);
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
                w.dunStatus->standing = 1;
                int dunMode = 0;
                int flag2 = 0;
                if (w.nowDngMap->mapNumber != 1 && !w.dunNumber)
                {
                    sceVu0CopyVector(dataSlotPos, AddressOf(CharaMain, position));
                    velo().velZ = 0.0f;
                    velo().velX = 0.0f;
                    w.workBuffer->used = 0;
                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    Float x = dataSlotPos->x;
                    boxCorners3->maxX = 20.0f + x;
                    Float y = dataSlotPos->y;
                    boxCorners3->maxY = 20.0f + y;
                    Float z = dataSlotPos->z;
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
                                sceVu0CopyVector(position3, AddressOf(nowDngMap, parts[part].subOffsets[0]));
                                nowDngMap = w.nowDngMap;
                                int subTurns = fptosi(nowDngMap->parts[part].subTurns[0]);
                                int i = subTurns + nowDngMap->parts[part].mainTurns;
                                if (i >= 4)
                                    i -= 3;
                                if (i == 3)
                                    i = -1;
                                CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i)) / 180.0f, 0.0f);
                                CFrame_SetPosition(mainFrame, position3);
                                int dunMoveCount = w.dunMoveCount;
                                int polyCount = CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners3);
                                w.dunMoveCount += polyCount;
                            }
                        }
                        part++;
                    }
                    w.dunMoveCount = CDranMapField_AddCollision(w.nowDranMapField, n1_Alloc, w.dunMoveCount, boxCorners3);
                    int skipAttr = 1;
                    if (w.dunStatus->chara == 5)
                        skipAttr = 8;
                    MoveCheck.from(0x1db5c10)(dataSlotPos, g_velo_2, vector13, moveCheckInfo3, n1_Alloc, w.dunMoveCount, skipAttr);
                    int dunMoveCount = w.dunMoveCount;
                    if (dunMoveCount >= 400)
                        printf("er -> %d\n", dunMoveCount);
                    sceVu0SubVector(ref_off, vector13, dataSlotPos);
                    Float velY = velo().velY;
                    veloOld().y = velY;
                    velY -= 0.1f;
                    velo().velY = velY;
                    if (velY < -10.0f)
                        velo().velY = -10.0f;
                    sceVu0CopyVector(dataSlotPos, vector13);
                    if (moveCheckInfo3->onFloor)
                    {
                        velo().velY = 0.0f;
                        copyBlock(bytes3, AddressOf(moveCheckInfo3, poly2), 80, 16);
                        btActStatus().floorAttrB = uint16_t(moveCharaFrame->floorAttrs3[1]);
                        btActStatus().floorAttrA = uint16_t(moveCharaFrame->floorAttrs3[0]);
                    }
                    if (moveCheckInfo3->polyFound)
                        btActStatus().groundGap = dataSlotPos->y - moveCharaFrame->check3.foot.y;
                    CCharacter_SetPosition(CharaMain, dataSlotPos);
                    if (dataSlotPos->y <= -30.0f)
                        flag2 = 1;
                }
                if (CGamePad_Down(GamePad, actionButtons(actions::Attack)) && !btActStatus().frozen && btActStatus().inHealZone)
                {
                    SetSystemMes(71, 90, 8, 0, 0, 0);
                    dngMessMan().holdFrames = 90;
                    flag = 0;
                }
                if (CGamePad_Down(GamePad, actionButtons(actions::Attack)) && btActStatus().floorAttrA == 10 && !btActStatus().frozen && w.dunStatus->chara == 5)
                {
                    SetSystemMes(80, 90, 8, 0, 0, 0);
                    dngMessMan().holdFrames = 90;
                    flag = 0;
                }
                int chara = w.dunStatus->chara;
                if ((chara == 1 || int8_t(chara) == 3 || int8_t(chara) == 5) && flag && !btActStatus().frozen)
                {
                    CCharacter_SetRotation3(CharaHand, w.dunEyePitch, w.dunEyeYaw, 0.0f);
                    w.dunWeaponFlag = 1;
                    chara = w.dunStatus->chara;
                    if (chara != 5)
                    {
                        if (chara != 3)
                        {
                            if (chara == 1 && CGamePad_Down(GamePad, actionButtons(actions::Attack)))
                                BattleActionOn_Jinn();
                        }
                        else if (CGamePad_Down(GamePad, actionButtons(actions::Attack)))
                            BattleActionOn_Ruby();
                    }
                    else if (CGamePad_Down(GamePad, actionButtons(actions::Attack)))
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
                if (CGamePad_Down(GamePad, actionButtons(actions::Menu)))
                {
                    flag = 1;
                    if (btActStatus().attackRunning)
                        flag = 0;
                    if (btActStatus().frozen)
                        flag = 1;
                    Pointer<CDngStatusData> dunStatus = w.dunStatus;
                    if (dunStatus->hp[dunStatus->chara] > 0 && flag)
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
                Pointer<CDungeonEventData> dataSlotPos2 = CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, dataSlotPos);
                if (dataSlotPos2 && dataSlotPos2->event->hitKind != -1)
                {
                    btEventInfo().nextEvent = -1;
                    int nextEvent = dataSlotPos2->event->nextEvent;
                    if (nextEvent != -1)
                    {
                        btEventInfo().nextEvent = nextEvent;
                        btEventInfo().scriptReload = dataSlotPos2->event->scriptReload;
                        btEventInfo().eventStarted = 1;
                        btEventInfo().actionMode = 0;
                        sceVu0CopyVector(vector14, AddressOf(dataSlotPos2, pos));
                        sceVu0CopyVector(vector15, AddressOf(dataSlotPos2, rot));
                        sceVu0CopyVector(g_BtEventInfo, vector14);
                        sceVu0CopyVector(AddressOf(g_BtEventInfo, rotX), vector15);
                    }
                    if (btEventInfo().nextEvent != -1)
                    {
                        flag2 = 1;
                        btEventInfo().actionMode = 1;
                        btEventInfo().charaHelp = 0;
                        dunMode = 400;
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
                    dunMode = 550;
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
                        dunMode = 400;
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
                        printf("dead script !!\n");
                        dunMode = 400;
                        flag2 = 1;
                    }
                }
                if (CUserStatus_CheckLife(w.dunStatus))
                {
                    int pending = CStealItem_checkEvent(StealItem);
                    if (pending != -1)
                    {
                        BtGetAttach_Init(w.dunNumber, pending);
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
                    dunMode = 200;
                    flag2 = 1;
                }
                int btCheckDamageProc = BtCheckDamageProc();
                if (btCheckDamageProc)
                    flag2 = 1;
                if (CGamePad_Down(GamePad, actionButtons(actions::FirstPerson)) || CGamePad_Down(GamePad, actionButtons(actions::NextTarget)) || CGamePad_Down(GamePad, actionButtons(actions::LockOn)) || flag2)
                {
                    w.dunWeaponFlag = 0;
                    CCameraFollow_FollowOn(w.dunCamera);
                    CCameraFollow_SetHeight(w.dunCamera, w.dunCamDistance);
                    CCamera_SetSpeed(w.dunCamera, 1.0f);
                    Pointer<CCamera> dunCamera = w.dunCamera;
                    dunCamera->vtable->step(dunCamera, 1);
                    CCamera_SetSpeed(w.dunCamera, 8.0f);
                    CObject_GetRotation2(CharaMain, rotation2);
                    moveCharaFrame->objectTurn.y = w.dunEyeYaw;
                    CCharacter_SetRotation(CharaMain, rotation2);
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
                    w.dunMode = dunMode;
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
                w.dunMode += 2;
            }
            break;
        }
        case 32:
            w.dunMode++;
            break;
        case 33:
        {
            w.dunMenuOpen = 0;
            Float menuTexBlock = asFloat(dunBattleMenuParams().menuTexBlock);
            copyBytes(params, 0x1dc2790 /* 23, 24, 25, 40 */, 16);
            params[4] = menuTexBlock;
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
                        CObject_GetRotation2(CharaMain, rotation3);
                        moveCharaFrame->objectTurn2.y = w.dunEyeYaw;
                        CCharacter_SetRotation(CharaMain, rotation3);
                        btActStatus().charaOn = 1;
                        w.dunEyeCameraOn = 0;
                        w.dunFloorKeep = *cameraAutoOld;
                        if (w.dunStatus->chara == 1)
                            EquipReAttach(w.dunPlayerChara, 0);
                    }
                }
                else
                {
                    CWeaponEffect_InitSet(g_CWeaponFx, w.dunPlayerChara->rootFrame, "dcol0", "dcol1");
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
                btUraDungeon = w.btUraDungeon;
                nowMonstorUnit = w.nowMonstorUnit;
                nowMonstorUnit->baseModelCount = 0;
                nowMonstorUnit->currentUnit = 0;
                for (int alloc = 0; turn(alloc < 16); alloc++)
                    nowMonstorUnit->allocs[alloc] = MonstorScriptBuffer + alloc;
                nowMonstorUnit->pendingEvent = -1;
                CMonstorUnit_CleanViewMonstor(nowMonstorUnit, btUraDungeon);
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
                btUraDungeon = w.btUraDungeon;
                mainMonstorUnit().baseModelCount = 0;
                mainMonstorUnit().currentUnit = 0;
                for (int alloc = 0; turn(alloc < 16); alloc++)
                    MainMonstorUnit->allocs[alloc] = MonstorScriptBuffer + alloc;
                mainMonstorUnit().pendingEvent = -1;
                CMonstorUnit_CleanViewMonstor(MainMonstorUnit, btUraDungeon);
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
            btActStatus().cameraHeld = 1;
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
                int chara = dunStatus->chara;
                dunStatus->hp[chara] = dunStatus->hpMax[chara] >> 1;
                dunStatus = w.dunStatus;
                dunStatus->statusErrors[dunStatus->chara] = 0;
                dunStatus = w.dunStatus;
                dunStatus->statusTimers[dunStatus->chara] = 0;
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
                btActStatus().cameraHeld = 0;
                dngMessMan().pending = 0;
                w.dunHudFlag3 = 1;
                w.dunHudFlag4 = 1;
                printf("itemno = %d\n", actItemSlot);
                w.dunMode = 530;
                DelActiveItem(actItemSlot + 1);
                autoCamTrial();
            }
            else
            {
                btActStatus().motion = 23;
                Pointer<MotionInfo> keyData = charaMain().motion.motionInfo;
                Float startFrame = Float(keyData[23].startFrame);
                Float endFrame = Float(keyData[23].endFrame);
                Float motionFrame = charaMain().motion.state.time;
                if (motionFrame >= 2.0f + startFrame && motionFrame < 2.3f + startFrame)
                    SndSePlay(433, -1, 0);
                motionFrame = charaMain().motion.state.time;
                if (motionFrame >= endFrame - 2.0f && motionFrame <= endFrame)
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
            int dunTimer = w.dunTimer2;
            if (dunTimer > 0)
            {
                w.dunTimer2 = dunTimer - 1;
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
                btActStatus().cameraHeld = 0;
                w.dunMode = 175;
                CDngStatusData_SetDead(w.dunStatus);
            }
            autoCamTrial();
            break;
        }
        case 202:
        {
            btActStatus().motion = 23;
            int dunTimer = w.dunTimer2;
            if (dunTimer > 0)
            {
                w.dunTimer2 = dunTimer - 1;
                if (!w.dunTimer2)
                    DeadMes(w.dunStatus->chara, 360);
            }
            if (CGamePad_Down(GamePad, 96) || w.dunTimer <= 0)
            {
                ClearSystemMes();
                BtMiniChrSelect_Init(1);
                w.dunStatus->pickUpShown = 0;
                w.dunShownChara = w.dunStatus->chara;
                btActStatus().cameraHeld = 0;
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
                w.dunMapCalc = w.debugStatus.lightMode;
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
                int setting = w.debugStatus.setStatus;
                if (uint32_t(setting) < 6)
                {
                    jumpTable();
                    switch (setting)
                    {
                    case 0:
                    {
                        Pointer<CDngStatusData> dunStatus = w.dunStatus;
                        dunStatus->statusErrors[dunStatus->chara] = 0;
                        dunStatus = w.dunStatus;
                        dunStatus->statusTimers[dunStatus->chara] = 0;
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
            btEventInfo().nextEvent = w.debugStatus.eventTest;
            btEventInfo().scriptReload = w.debugStatus.eventReload;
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
            CMonstorUnit_ArrangementPos(w.nowMonstorUnit, w.nowDngMap, w.debugStatus.enemyNum, -1, 0);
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
            CMonstorUnit_ArrangementPos(w.nowMonstorUnit, w.nowDngMap, w.debugStatus.reloadEnemyNum, w.debugStatus.reloadEnemyId, 0);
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
            newChangeFx().motion.state.time = 1.0f;
            w.dunSeStopped = 1;
            SndSeSeqAllStop();
            printf("se stop !!\n");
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
                printf("********** system mem !!!\n");
                btCashBuffer().base = btScriptWorkBuffer().base;
                btCashBuffer().size = 100000;
                btCashBuffer().used = 0;
            }
            if (btEventInfo().scriptReload)
            {
                printf("********** ext mem !!!\n");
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
                printf("exit script\n");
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
                    printf("go dungeon\n");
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
            int chara = dunStatus->chara;
            if (dunStatus->hp[chara] >= dunStatus->hpMax[chara] >> 1)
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
