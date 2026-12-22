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
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0x130);
        Pointer<FMatrix> matrix(frame + 0x140);
        Pointer<FVector> vector3(frame + 0x180);
        Pointer<FVector> vector4(frame + 0x1d0);
        Pointer<FVector> vector5(frame + 0x200);
        Pointer<MoveCheckInfo> moveCheckInfo(frame + 0x220);
        Pointer<BoxCorners> boxCorners(frame + 0x300);
        Pointer<MoveCheckInfo> moveCheckInfo2(frame + 0x380);
        Pointer<BoxCorners> boxCorners2(frame + 0x450);
        Pointer<FMatrix> matrix2(frame + 0x4e0);
        Pointer<FVector> vector6(frame + 0x520);
        Pointer<FVector> vector7(frame + 0x530);
        Pointer<FVector> vector8(frame + 0x540);
        Pointer<MoveCheckInfo> moveCheckInfo3(frame + 0x560);
        Pointer<BoxCorners> boxCorners3(frame + 0x640);
        World &w = world();
        if (w.dunEventMode)
        {
            Float projection = edEventInfo().projection;
            if (projection > 0.0f)
            {
                MGSetRenderInfo(projection, 1.0f, Float(65535));
                goto L1;
            }
        }
        MGSetRenderInfo(800.0f, 1.0f, Float(65535));
    L1:
        sceVu0CopyVector(vector.address, w.dunMainChara + 544);
        Float angleH = CCamera_GetAngleH(w.dunCamera);
        w.dunCameraKeep2 = w.dunCamera.address;
        w.dunCameraKeep = w.dunMainChara;
        Float lXf = CGamePad_GetLXf(GamePad);
        Float f2 = lXf;
        w.dunCamAngle = lXf;
        Float lYf = CGamePad_GetLYf(GamePad);
        Float rXf = CGamePad_GetRXf(GamePad);
        Float rYf = CGamePad_GetRYf(GamePad);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x1dc2770);
        CFrame_GetRotation(charaMain().rootFrame, frame + 0xd0);
        sceVu0UnitMatrix(frame + 0xf0);
        sceVu0RotMatrixY(frame + 0xf0, frame + 0xf0, moveCharaFrame->rotation.y);
        sceVu0ApplyMatrix(frame + 0xe0, frame + 0xf0, frame + 0xc0);
        sceVu0Normalize(0x1dc4540, frame + 0xe0);
        uint64_t cos2 = cos(fptodp(angleH));
        uint64_t dpmul2 = dpmul(fptodp(f2), cos2);
        btActStatus().dirX = dptofp(dpadd(dpmul2, fptodp(lYf * sinf(angleH))));
        uint64_t cos3 = cos(fptodp(angleH));
        uint64_t dpmul3 = dpmul(fptodp(lYf), cos3);
        btActStatus().dirZ = dptofp(dpsub(dpmul3, fptodp(f2 * sinf(angleH))));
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
        if (dunMode == 531)
        {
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
        }
        else if (dunMode == 530)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            Pointer<CDngStatusData> dngStatusData((dunStatus->chara << 1) + dunStatus.address);
            if (dngStatusData->hp[0] >= dngStatusData->hpMax[0] >> 1)
            {
                dunStatus->pickUpShown = 1;
                w.dunMode++;
            }
            autoCamTrial();
        }
        else if (dunMode == 202)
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
        }
        else if (dunMode == 201)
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
        }
        else if (dunMode == 200)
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
                Pointer<CDngStatusData> dngStatusData((dunStatus->chara << 1) + dunStatus.address);
                dngStatusData->hp[0] = dngStatusData->hpMax[0] >> 1;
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
                printf(int(0x1dc2fb8 /* "itemno = %d\n" */), actItemSlot);
                w.dunMode = 530;
                DelActiveItem(actItemSlot + 1);
                autoCamTrial();
            }
            else
            {
                btActStatus().motion = 23;
                int keyData = charaMain().keyData.address;
                Float f3 = Float(Pointer<MotionInfo>(keyData + 368)->startFrame);
                Float f4 = Float(Member(MotionInfo, endFrame, uint32_t(keyData + 372)));
                Float motionFrame = charaMain().motionFrame;
                if (motionFrame >= 2.0f + f3 && motionFrame < 2.3f + f3)
                    SndSePlay(433, -1, 0);
                Float motionFrame2 = charaMain().motionFrame;
                if (motionFrame2 >= f4 - 2.0f && motionFrame2 <= f4)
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
        }
        else if (dunMode == 143)
        {
            if (CGamePad_Down(GamePad, w.dunActionButton | w.dunMenuButton))
            {
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                w.dunStatus->pickUpShown = 0;
                dngMessMan().pending = 1;
                ClearSystemMes();
                w.dunMode = 0;
            }
        }
        else if (dunMode == 142)
        {
            w.dunHudFlag3 = 1;
            w.dunHudFlag4 = 1;
            w.dunStatus->pickUpShown = 1;
            dngMessMan().pending = 0;
            NotGetAtraMes(w.dunStatus->chara, -1);
            w.dunMode++;
        }
        else if (dunMode == 141)
        {
            if (BtAtraGetShort_Loop(w.dunNumber, w.dunStatus->floor) == 1)
                w.dunMode = 0;
        }
        else if (dunMode == 140)
        {
            BtAtraGetShort_Init();
            w.dunLockOn2 = 0;
            w.dunMode++;
        }
        else if (dunMode == 131)
        {
            if (BtGetTreasureboxSmall_Loop())
                w.dunMode = 0;
        }
        else if (dunMode == 130)
        {
            BtGetTreasureboxSmall_Init(w.dunNumber);
            w.dunMode++;
        }
        else if (dunMode == 121)
        {
            if (BtGetTreasureboxBig_Loop())
                w.dunMode = 0;
        }
        else if (dunMode == 120)
        {
            BtGetTreasureboxBig_Init();
            w.dunMode++;
        }
        else if (dunMode == 295)
        {
            if (BtMiniChrSelect_Loop())
            {
                if (w.dunCharaChanged == 2)
                {
                    ClearSystemMes();
                    w.dunPaused = 1;
                    w.dunMode = 175;
                    CDngStatusData_SetDead(w.dunStatus);
                    goto L2;
                }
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
            }
            autoCamTrial();
        }
        else if (dunMode != 291)
        {
            if (dunMode == 290)
            {
                btActStatus().attackRunning = 0;
                btActStatus().motion = 0;
                w.dunMode = 0;
                newChangeFx().motionNo = 0;
                newChangeFx().motionFlags = 6;
                newChangeFx().motionOverride = -1.0f;
                newChangeFx().motionFrame = 1.0f;
                w.dunSeStopped = 1;
                SndSeSeqAllStop();
                printf(int(0x1dc2fa8 /* "se stop !!\n" */));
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
            }
            else if (dunMode == 34)
            {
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
                            Pointer<decomp::CCamera> dunCamera = w.dunCamera;
                            callAt<void>(dunCamera->vtable->step, int(dunCamera.address), 1, Float(1.0f));
                            CCamera_SetSpeed(w.dunCamera, 8.0f);
                            CObject_GetRotation2(CharaMain, frame + 0x700);
                            moveCharaFrame->objectTurn2.y = w.dunEyeYaw;
                            CCharacter_SetRotation(CharaMain, frame + 0x700);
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
            }
            else if (dunMode == 33)
            {
                w.dunMenuOpen = 0;
                Float menuTexBlock = asFloat(dunBattleMenuParams().menuTexBlock);
                *Pointer<Quad>(frame + 0x6e0) = *Pointer<Quad>(0x1dc2790);
                *Pointer<uint32_t>(frame + 0x6e0 + 16) = menuTexBlock.bits;
                BattleMenuInit(frame + 0x6e0, 0);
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
            }
            else if (dunMode == 32)
                w.dunMode = dunMode + 1;
            else if (dunMode == 31)
            {
                int dunMoveFlag = w.dunMoveFlag;
                if (dunMoveFlag < 3)
                    w.dunMoveFlag = dunMoveFlag + 1;
                else
                {
                    w.dunMenuOpen = 1;
                    w.dunMode = dunMode + 2;
                }
            }
            else if (dunMode == 30)
            {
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
            }
            else if (dunMode == 10)
            {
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
                    int n = 1;
                    w.dunStatus->word8B08 = 1;
                    int n2 = 0;
                    int n3 = 0;
                    if (w.nowDngMap->mapNumber != 1 && !w.dunNumber)
                    {
                        sceVu0CopyVector(vector.address, 0x1ea1d30);
                        velo().velZ = 0.0f;
                        velo().velX = 0.0f;
                        w.workBuffer->used = 0;
                        int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                        Float x4 = vector->x;
                        boxCorners3->maxX = 20.0f + x4;
                        Float y4 = vector->y;
                        boxCorners3->maxY = 20.0f + y4;
                        Float z = vector->z;
                        boxCorners3->maxZ = 20.0f + z;
                        boxCorners3->minX = x4 - 20.0f;
                        boxCorners3->minY = y4 - 40.0f;
                        boxCorners3->minZ = z - 20.0f;
                        int i = 0;
                        w.dunMoveCount = 0;
                        int mainFrame;
                        for (;;)
                        {
                            Pointer<CDungeonParts> nowDngMap = w.nowDngMap.as<CDungeonParts>();
                            if (!nowDngMap->subFrames[i * 116 + 292])
                                break;
                            loopTurned();
                            if (i == -1)
                                mainFrame = 0;
                            else
                                mainFrame = Pointer<DngMap>(nowDngMap.address)->parts[i].mainFrame.address;
                            if (mainFrame)
                            {
                                sceVu0CopyVector(frame + 0x630, nowDngMap.address + i * 464 + 1440);
                                Pointer<DngMap> dngMap(w.nowDngMap.address + i * 464);
                                int fptosi2 = fptosi(dngMap->parts[0].subTurns[0]);
                                int i2 = fptosi2 + dngMap->parts[0].mainTurns;
                                if (i2 >= 4)
                                    i2 -= 3;
                                if (i2 == 3)
                                    i2 = -1;
                                CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i2)) / 180.0f, 0.0f);
                                CFrame_SetPosition(mainFrame, frame + 0x630);
                                int dunMoveCount = w.dunMoveCount;
                                int pickUpNearPoly = CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners3);
                                w.dunMoveCount += pickUpNearPoly;
                            }
                            i++;
                        }
                        w.dunMoveCount = CDranMapField_AddCollision(w.nowDranMapField, n1_Alloc, w.dunMoveCount, boxCorners3);
                        int n4 = 1;
                        if (w.dunStatus->chara == 5)
                            n4 = 8;
                        MoveCheck.from(0x1db5c10)(vector, g_velo_2, frame + 0x550, moveCheckInfo3, n1_Alloc, w.dunMoveCount, n4);
                        int dunMoveCount = w.dunMoveCount;
                        if (dunMoveCount >= 400)
                            printf(int(0x1dc2f30 /* "er -> %d\n" */), dunMoveCount);
                        sceVu0SubVector(ref_off.address, frame + 0x550, vector.address);
                        Float velY = velo().velY;
                        veloOld().y = velY;
                        Float f3 = velY - 0.1f;
                        velo().velY = f3;
                        if (f3 < -10.0f)
                            velo().velY = -10.0f;
                        sceVu0CopyVector(vector.address, frame + 0x550);
                        if (moveCheckInfo3->onFloor)
                        {
                            velo().velY = 0.0f;
                            int i2 = frame + 0x5d0;
                            int i3 = frame + 0x660;
                            int i4 = 5;
                            do
                            {
                                Quad quad = *Pointer<Quad>(i2);
                                i2 += 16;
                                i4--;
                                *Pointer<Quad>(i3) = quad;
                                i3 += 16;
                            } while (turn(i4 > 0));
                            btActStatus().floorAttrB = uint16_t(moveCharaFrame->floorAttrs3[1]);
                            btActStatus().floorAttrA = uint16_t(moveCharaFrame->floorAttrs3[0]);
                        }
                        if (moveCheckInfo3->polyFound)
                            btActStatus().groundGap = vector->y - moveCharaFrame->check3.foot.y;
                        CCharacter_SetPosition(CharaMain, vector);
                        if (vector->y <= -30.0f)
                            n3 = 1;
                    }
                    if (CGamePad_Down(GamePad, w.dunActionButton) && !btActStatus().frozen && btActStatus().inHealZone)
                    {
                        SetSystemMes(71, 90, 8, 0, 0, 0);
                        dngMessMan().holdFrames = 90;
                        n = 0;
                    }
                    if (CGamePad_Down(GamePad, w.dunActionButton) && btActStatus().floorAttrA == 10 && !btActStatus().frozen && w.dunStatus->chara == 5)
                    {
                        SetSystemMes(80, 90, 8, 0, 0, 0);
                        dngMessMan().holdFrames = 90;
                        n = 0;
                    }
                    int chara2 = w.dunStatus->chara;
                    if (chara2 != 1)
                    {
                        int n4 = int8_t(chara2);
                        if (n4 != 3 && n4 != 5)
                            goto L3;
                    }
                    if (n && !btActStatus().frozen)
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
                            int chara4 = w.dunStatus->chara;
                            if (chara4 != 5)
                            {
                                if (chara4 != 3)
                                {
                                    if (chara4 == 1)
                                        BattleActionPlay_Jinn(CharaHand, 1);
                                }
                                else
                                    BattleActionPlay_Ruby(CharaHand, 1);
                            }
                            else
                            {
                                if (!btActStatus().weaponEffectKind)
                                    BattleActionPlay_Ozumond(1);
                                if (btActStatus().weaponEffectKind == 1)
                                    BattleActionPlay_Ozumond_H(1);
                                if (btActStatus().weaponEffectKind == 2)
                                    BattleActionPlay_Ozumond_F(1);
                            }
                        }
                    }
                L3:
                    SetBattleStyle(w.dunNumber, 0);
                    if (CGamePad_Down(GamePad, 16))
                    {
                        int n4 = 1;
                        if (btActStatus().attackRunning)
                            n4 = 0;
                        if (btActStatus().frozen)
                            n4 = 1;
                        Pointer<CDngStatusData> dunStatus = w.dunStatus;
                        if (dunStatus->hp[dunStatus->chara] <= 0)
                            n4 = 0;
                        if (n4)
                        {
                            w.dunMode = 30;
                            w.dunPaused = 1;
                            SetMIniMapStatus(0);
                            w.dunLockOn = -1;
                            w.dunFloorTitle = 0;
                            SndSePlay(1, -1, 0);
                            goto L2;
                        }
                    }
                    Pointer<CDungeonEventData> dataSlotPos(CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, vector));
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
                            sceVu0CopyVector(frame + 0x6b0, int(AddressOf(dataSlotPos, pos).address));
                            sceVu0CopyVector(frame + 0x6c0, int(AddressOf(dataSlotPos, rot).address));
                            sceVu0CopyVector(g_BtEventInfo.address, frame + 0x6b0);
                            sceVu0CopyVector(0x1d56750, frame + 0x6c0);
                        }
                        if (btEventInfo().nextEvent != -1)
                        {
                            n3 = 1;
                            btEventInfo().actionMode = 1;
                            btEventInfo().charaHelp = 0;
                            n2 = 400;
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
                        n2 = 550;
                        n3 = 1;
                    }
                    if (CUserStatus_CheckLife(w.dunStatus))
                    {
                        int eventFlag2 = CMonstorUnit_CheckEventFlag2(w.nowMonstorUnit);
                        if (eventFlag2 != -1)
                        {
                            btEventInfo().nextEvent = eventFlag2;
                            btEventInfo().scriptReload = 0;
                            btActStatus().attackProtect = 0;
                            n2 = 400;
                            n3 = 1;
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
                            printf(int(0x1dc2f10 /* "dead script !!\n" */));
                            n2 = 400;
                            n3 = 1;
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
                        n2 = 200;
                        n3 = 1;
                    }
                    int btCheckDamageProc = BtCheckDamageProc();
                    if (btCheckDamageProc)
                        n3 = 1;
                    if (CGamePad_Down(GamePad, 2) || CGamePad_Down(GamePad, 4) || CGamePad_Down(GamePad, w.dunMenuButton) || n3)
                    {
                        w.dunWeaponFlag = 0;
                        CCameraFollow_FollowOn(w.dunCamera);
                        CCameraFollow_SetHeight(w.dunCamera, w.dunCamDistance);
                        CCamera_SetSpeed(w.dunCamera, 1.0f);
                        Pointer<decomp::CCamera> dunCamera = w.dunCamera;
                        callAt<void>(dunCamera->vtable->step, int(dunCamera.address), 1, Float(1.0f));
                        CCamera_SetSpeed(w.dunCamera, 8.0f);
                        CObject_GetRotation2(CharaMain, frame + 0x6d0);
                        moveCharaFrame->objectTurn.y = w.dunEyeYaw;
                        CCharacter_SetRotation(CharaMain, frame + 0x6d0);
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
                        w.dunMode = n2;
                    }
                }
            }
            else if (dunMode == 520)
            {
                if (BtGetAttach_Loop())
                    w.dunMode = 0;
            }
            else if (dunMode == 510)
            {
                if (BtGetGateKey_Loop())
                    w.dunMode = 0;
                autoCamTrial();
            }
            else if (dunMode == 540)
            {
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
            }
            else if (dunMode == 176)
            {
                autoCamTrial();
                if (CDispCtrl_GetRate(DispFade) >= 128.0f)
                {
                    int dunNumber = w.dunNumber;
                    int n = 0;
                    if (uint32_t(dunNumber) < 7)
                    {
                        jumpTable();
                        switch (dunNumber)
                        {
                        case 0:
                            n = 0;
                            break;
                        case 1:
                            n = 1;
                            break;
                        case 2:
                            n = 19;
                            break;
                        case 3:
                            n = 42;
                            break;
                        case 4:
                            n = 23;
                            break;
                        case 5:
                            n = 38;
                            break;
                        default:
                            n = 60;
                            break;
                        }
                    }
                    MapJump(n, -1);
                    w.dunExitFloor = 2;
                }
            }
            else if (dunMode == 175)
            {
                CDispCtrl_FadeInit(DispFade, 0.0f);
                CDispCtrl_FadeOutStart(DispFade, 8.0f);
                autoCamTrial();
                w.dunMode++;
            }
            else if (dunMode == 171)
            {
                if (BtEscape_Loop())
                {
                    CDispCtrl_FadeInit(DispFade, 128.0f);
                    w.dunMode = 176;
                }
            }
            else if (dunMode == 170)
            {
                BtEscape_Init();
                w.dunMode++;
            }
            else if (dunMode == 152)
            {
                autoCamTrial();
                if (CDispCtrl_GetRate(DispFade) >= 128.0f)
                {
                    MapJump(800, -1);
                    w.dunExitFloor = 1;
                }
            }
            else if (dunMode == 151)
            {
                CDispCtrl_FadeInit(DispFade, 0.0f);
                CDispCtrl_FadeOutStart(DispFade, 8.0f);
                autoCamTrial();
                w.dunMode++;
            }
            else if (dunMode == 155)
            {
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
            }
            else if (dunMode == 228)
            {
                int btUraDungeon = w.btUraDungeon;
                Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                nowMonstorUnit->baseModelCount = 0;
                nowMonstorUnit->currentUnit = 0;
                for (int i = 0; turn(i < 16); i++)
                    nowMonstorUnit->allocs[i] = MonstorScriptBuffer + i;
                nowMonstorUnit->pendingEvent = -1;
                CMonstorUnit_CleanViewMonstor(nowMonstorUnit, btUraDungeon);
                BtSetEventExtendTable();
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
                CMonstorUnit_ArrangementPos(w.nowMonstorUnit, w.nowDngMap, w.debugStatus.setting3C, w.debugStatus.setting38, 0);
                w.dunMode = 0;
            }
            else if (dunMode == 227)
            {
                int btUraDungeon = w.btUraDungeon;
                Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                nowMonstorUnit->baseModelCount = 0;
                nowMonstorUnit->currentUnit = 0;
                for (int i = 0; turn(i < 16); i++)
                    nowMonstorUnit->allocs[i] = MonstorScriptBuffer + i;
                nowMonstorUnit->pendingEvent = -1;
                CMonstorUnit_CleanViewMonstor(nowMonstorUnit, btUraDungeon);
                BtSetEventExtendTable();
                BtLoadMonstor(0);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
                CMonstorUnit_ArrangementPos(w.nowMonstorUnit, w.nowDngMap, w.debugStatus.setting34, -1, 0);
                w.dunMode = 0;
            }
            else if (dunMode == 222)
            {
                btEventInfo().nextEvent = w.debugStatus.setting2C;
                btEventInfo().scriptReload = w.debugStatus.setting30;
                btEventInfo().actionMode = 0;
                BtSystemScriptLoad(w.dunNumber);
                w.dunMode = 400;
            }
            else if (dunMode == 221)
            {
                int debugInfomationIF = DebugInfomationIF();
                if (debugInfomationIF != 120)
                {
                    if (debugInfomationIF != 90)
                    {
                        if (debugInfomationIF != 80)
                        {
                            if (debugInfomationIF != 1)
                            {
                                if (debugInfomationIF != 140)
                                {
                                    if (debugInfomationIF != 100)
                                    {
                                        if (debugInfomationIF != 60)
                                        {
                                            if (debugInfomationIF == 40)
                                            {
                                                CGamePad_AutoRepeatOff(GamePad);
                                                w.dunPaused = 0;
                                                w.dunHudFlag3 = 0;
                                                w.dunHudFlag4 = 0;
                                                w.dunMode++;
                                            }
                                        }
                                        else
                                        {
                                            CGamePad_AutoRepeatOff(GamePad);
                                            w.dunPaused = 0;
                                            w.dunHudFlag3 = 0;
                                            w.dunHudFlag4 = 0;
                                            w.dunMode = 227;
                                        }
                                    }
                                    else
                                    {
                                        CGamePad_AutoRepeatOff(GamePad);
                                        w.dunPaused = 0;
                                        w.dunHudFlag3 = 0;
                                        w.dunHudFlag4 = 0;
                                        w.dunMode = 228;
                                    }
                                }
                                else
                                {
                                    CGamePad_AutoRepeatOff(GamePad);
                                    w.dunPaused = 0;
                                    w.dunHudFlag3 = 0;
                                    w.dunHudFlag4 = 0;
                                    w.dunMode = 0;
                                }
                            }
                            else
                            {
                                CGamePad_AutoRepeatOff(GamePad);
                                w.dunPaused = 0;
                                w.dunHudFlag3 = 0;
                                w.dunHudFlag4 = 0;
                                w.dunMapCalc = w.debugStatus.setting40;
                                w.dunMode = 0;
                            }
                        }
                        else
                        {
                            CGamePad_AutoRepeatOff(GamePad);
                            for (int i = 0; turn(i < 8); i++)
                            {
                                int atlaNo = w.nowDngMap->atlaBalls[i].atlaNo;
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
                        }
                    }
                    else
                    {
                        CGamePad_AutoRepeatOff(GamePad);
                        w.dunPaused = 0;
                        w.dunHudFlag3 = 0;
                        w.dunHudFlag4 = 0;
                        w.dunMode++;
                    }
                }
                else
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
                }
            }
            else if (dunMode == 220)
            {
                w.dunPaused = 1;
                w.dunHudFlag3 = 1;
                w.dunHudFlag4 = 1;
                w.debugStatus.page = 1;
                CGamePad_SetAutoRepeat(GamePad, 61455, 20, 3);
                w.dunMode++;
            }
            else if (dunMode == 160)
            {
                int btUraDungeon = w.btUraDungeon;
                Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                nowMonstorUnit->baseModelCount = 0;
                nowMonstorUnit->currentUnit = 0;
                for (int i = 0; turn(i < 16); i++)
                    nowMonstorUnit->allocs[i] = MonstorScriptBuffer + i;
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
                    for (int i = 0; turn(i < 16); i++)
                        nowMonstorUnit2->allocs[i] = MonstorScriptBuffer + i;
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
                    for (int i = 0; turn(i < 16); i++)
                        MainMonstorUnit->allocs[i] = MonstorScriptBuffer + i;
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
            }
            else if (dunMode == 410)
            {
                if (BtMiniItemSelect_Loop())
                {
                    w.dunMode = 401;
                    dngMes1().mesId = -1;
                    dngMes2().mesId = -1;
                    dngMesStb().mesId = -1;
                }
            }
            else if (dunMode == 401)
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
                    printf(int(0x1dc2f78 /* "exit script\n" */));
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
                        printf(int(0x1dc2f88 /* "go dungeon\n" */));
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
            }
            else if (dunMode == 400)
            {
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
                    printf(int(0x1dc2f40 /* "********** system mem !!!\n" */));
                    btCashBuffer().base = btScriptWorkBuffer().base;
                    btCashBuffer().size = 100000;
                    btCashBuffer().used = 0;
                }
                if (btEventInfo().scriptReload)
                {
                    printf(int(0x1dc2f60 /* "********** ext mem !!!\n" */));
                    CTextureManager_DeleteTextureBlock(TexManager, 42);
                    CTextureManager_DeleteTextureBlock(TexManager, 38);
                    CTextureManager_CleanUpBuffer(TexManager);
                    CTextureManager_CleanUpTextureList(TexManager);
                    int dunMonsterData = w.dunMonsterData.address;
                    for (int i = 0; turn(i < 5); i++)
                        CSHOT_EFFECT_Initialize(dunMonsterData + i * 41312);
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
            }
            else if (dunMode != 550)
            {
                if (dunMode != 500)
                {
                    if (!dunMode)
                    {
                        if (CheckTrialEnd())
                            w.dunExitDungeon = 1;
                        else if (CGamePad_Down(GamePad, 2048))
                        {
                            printf(int(0x1dc2ef8 /* "pause!!\n" */), 2048);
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
                            uint64_t dpmul4 = dpmul(fptodp(f2), cos4);
                            Float dptofp2 = dptofp(dpadd(dpmul4, fptodp(lYf * sinf(angleH))));
                            Float f3 = dptofp2;
                            btActStatus().moveX = dptofp2;
                            uint64_t cos5 = cos(fptodp(angleH));
                            uint64_t dpmul5 = dpmul(fptodp(lYf), cos5);
                            Float dptofp3 = dptofp(dpsub(dpmul5, fptodp(f2 * sinf(angleH))));
                            Float f4 = dptofp3;
                            btActStatus().moveZ = dptofp3;
                            if (StatusErrCheck(64))
                            {
                                f3 /= 2.0f;
                                f4 /= 2.0f;
                            }
                            btActStatus().frozen = 0;
                            if (StatusErrCheck(4))
                            {
                                f2 = 0.0f;
                                f3 = 0.0f;
                                lYf = 0.0f;
                                f4 = 0.0f;
                                btActStatus().frozen = 1;
                            }
                            velo().velX = f3;
                            velo().velZ = f4;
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
                                velo().velX = f3;
                                velo().velZ = f4;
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
                                velo().velX = f3 * dunMoveScale;
                                velo().velZ = f4 * dunMoveScale;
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
                                    int n = 0;
                                    if (0.0f == f3 && 0.0f == f4 && !btActStatus().attackRunning)
                                        n = 1;
                                    Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                                    if (dunStatus2->hp[dunStatus2->chara] <= 0)
                                        n = 0;
                                    if (btActStatus().frozen)
                                        n = 1;
                                    if (n)
                                    {
                                        dunStatus2->stockFull = 0;
                                        w.dunMode = 30;
                                        enemyLifeGage().barEnabled = 0;
                                        w.dunPaused = 1;
                                        SetMIniMapStatus(0);
                                        w.dunLockOn = -1;
                                        w.dunFloorTitle = 0;
                                        SndSePlay(1, -1, 0);
                                        goto L2;
                                    }
                                }
                                if ((0.0f != f3 || 0.0f != f4) && (!btActStatus().attackRunning || w.dunStatus->chara == 5))
                                {
                                    Float atan2f2 = atan2f(f3, f4);
                                    Float unitRotation2 = unitRotation(w.dunMainChara, atan2f2);
                                    CFrame_SetRotation(w.dunMainChara, 0.0f, unitRotation2, 0.0f);
                                }
                                charaMain().keyData->motions[0].step = 0.05f;
                                btActStatus().motion = keyCtrl(f2, lYf, charaMain().keyData);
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
                                    sceVu0CopyVector(vector2.address, w.dunMainChara + 544);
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
                                            CFrame_GetLWMatrix(w.dunMainChara, matrix);
                                            uint64_t fptodp2 = fptodp(atan2f(matrix->m20, matrix->m22));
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
                                    if (SetBattleStyle(w.dunNumber, 0) <= 60.0f && 0.0f == f3 && 0.0f == f4)
                                        btActStatus().motion = 18;
                                    if (w.dunTarget)
                                    {
                                        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[w.dunLockOnIndex]);
                                        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(vector3.address));
                                        atan2f(vector->x - vector3->x, vector->z - vector3->z);
                                        Float atan2f2 = atan2f(vector3->x - vector->x, vector3->z - vector->z);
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
                                            Float f5 = atan2f2 - atan2f(f3, f4);
                                            if (f5 < -3.141592f)
                                                f5 += 6.283184f;
                                            if (f5 > 3.141592f)
                                                f5 -= 6.283184f;
                                            int n = 18;
                                            if (f5 > -1.2f && f5 < 1.2f)
                                                n = 21;
                                            if (f5 < -2.6f || f5 > 2.6f)
                                                n = 22;
                                            if (f5 > 1.2f && f5 < 2.6f)
                                                n = 19;
                                            if (f5 < -1.2f && f5 > -2.6f)
                                                n = 20;
                                            if (btActStatus().moveDist > 0.0f)
                                            {
                                                btActStatus().motion = n;
                                                Float f6 = 0.2f + btActStatus().moveDist;
                                                if (f6 >= 1.0f)
                                                    f6 = 1.0f;
                                                charaMain().keyData->motions[n].step = f6;
                                            }
                                        }
                                    }
                                    if (w.dunStatus->chara == 1 && btActStatus().attackKind == 12 && (0.0f != f3 || 0.0f != f4))
                                    {
                                        Float atan2f2 = atan2f(f3, f4);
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
                                            Float f5 = Float(charaMain().keyData->motions[8].endFrame);
                                            Float motionFrame = charaMain().motionFrame;
                                            if (motionFrame >= f5 - 1.0f && motionFrame < f5)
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
                                            Float f5 = Float(charaMain().keyData->motions[10].endFrame);
                                            Float motionFrame = charaMain().motionFrame;
                                            if (motionFrame >= f5 - 1.5f && motionFrame < f5)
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
                                            int eventFlag2 = CMonstorUnit_CheckEventFlag2(w.nowMonstorUnit);
                                            if (eventFlag2 != -1)
                                            {
                                                btEventInfo().nextEvent = eventFlag2;
                                                btEventInfo().scriptReload = 0;
                                                w.dunMode = 400;
                                                goto L2;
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
                                                printf(int(0x1dc2f10 /* "dead script !!\n" */));
                                                w.dunMode = 400;
                                                goto L2;
                                            }
                                        }
                                        int distTrapCircle = CDungeonMap_DistTrapCircle(w.nowDngMap);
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
                                                goto L2;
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
                                                        goto L4;
                                                    }
                                                }
                                                BtGetAttach_Init(w.dunNumber, checkEvent);
                                                dngMessMan().holdFrames = 120;
                                                SndSePlay(223, -1, 0);
                                                autoCamTrial();
                                            }
                                        }
                                    L4:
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
                                            Pointer<CDungeonEventData> dataSlotPos2(CDungeonEventMan_SearchDataSlotPos2(w.dunEventMan, vector));
                                            if (dataSlotPos2 && dataSlotPos2->event->hitKind != -1 && dataSlotPos2->word3C == w.dunStatus->chara)
                                                dataSlotPos2 = nullptr;
                                            btEventInfo().nextEvent = -1;
                                            if (dataSlotPos2)
                                            {
                                                int word20 = dataSlotPos2->event->word20;
                                                if (word20 != -1)
                                                {
                                                    btEventInfo().nextEvent = word20;
                                                    btEventInfo().scriptReload = dataSlotPos2->event->word38;
                                                    btEventInfo().eventStarted = 1;
                                                    btEventInfo().actionMode = 0;
                                                    sceVu0CopyVector(frame + 0x190, int(AddressOf(dataSlotPos2, pos).address));
                                                    sceVu0CopyVector(frame + 0x1a0, int(AddressOf(dataSlotPos2, rot).address));
                                                    sceVu0CopyVector(g_BtEventInfo.address, frame + 0x190);
                                                    sceVu0CopyVector(0x1d56750, frame + 0x1a0);
                                                }
                                            }
                                            if (btEventInfo().nextEvent != -1)
                                            {
                                                if (dataSlotPos2->event->hitKind != -1 && CGamePad_Down(GamePad, w.dunActionButton))
                                                {
                                                    int chara2 = w.dunStatus->chara;
                                                    if (chara2 == dataSlotPos2->event->hitKind)
                                                        dataSlotPos2->word3C = chara2;
                                                    w.dunMode = 400;
                                                    btEventInfo().actionMode = 0;
                                                    btEventInfo().charaHelp = 1;
                                                }
                                                if (dataSlotPos2->event->word24)
                                                {
                                                    EdFadeInit();
                                                    EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                                                    btEventInfo().eventStarted = 0;
                                                    w.dunMode = 500;
                                                    goto L2;
                                                }
                                                if (dataSlotPos2->word30 && CGamePad_Down(GamePad, 128))
                                                {
                                                    w.dunMode = 400;
                                                    btEventInfo().actionMode = 2;
                                                    goto L2;
                                                }
                                                if (CGamePad_Down(GamePad, w.dunActionButton))
                                                {
                                                    w.dunMode = 400;
                                                    btEventInfo().actionMode = 1;
                                                    goto L2;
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
                                                    int n = 0;
                                                    int nowDngMap = w.nowDngMap.address;
                                                    int kind = Member(DngEvent, kind, uint32_t(btBoxIndex * 80 + nowDngMap + 36184));
                                                    if (kind == 8)
                                                    {
                                                        int n2 = Member(DngEvent, index, uint32_t(btBoxIndex * 80 + nowDngMap + 36216)) << 6;
                                                        int unit = Member(DngTreasureBox, unit, uint32_t(n2 + nowDngMap + 46720));
                                                        int nowMonstorUnit = w.nowMonstorUnit.address;
                                                        if (unit >= 0 && unit < 17)
                                                            Member(MonsterSlot, mimicState, uint32_t(unit * 400 + nowMonstorUnit + 0x1e4a4)) = 1;
                                                        Pointer<DngTreasureBox>(n2 + w.nowDngMap.address + 46688)->used = 0;
                                                        w.nowDngMap->events[w.btBoxIndex].kind = -1;
                                                        n = 1;
                                                    }
                                                    else if (kind != 3)
                                                    {
                                                        if (kind == 2)
                                                        {
                                                            btActStatus().motion = 0;
                                                            int index = Member(DngEvent, index, uint32_t(btBoxIndex * 80 + nowDngMap + 36216));
                                                            if (!Member(DngTreasureBox, type, uint32_t(index * 64 + nowDngMap + 46728)))
                                                            {
                                                                int itemTrap = Member(DngTreasureBox, itemTrap, uint32_t(index * 64 + nowDngMap + 46736));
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
                                                                        n = 1;
                                                                        goto L5;
                                                                    }
                                                                    *Pointer<Quad>(frame + 0x1c0) = *Pointer<Quad>(0x1dc2780);
                                                                    sceVu0CopyVector(frame + 0x1b0, btBoxIndex * 80 + nowDngMap + 36192);
                                                                    sceVu0CopyVector(g_BtEventInfo.address, frame + 0x1b0);
                                                                    sceVu0CopyVector(0x1d56750, frame + 0x1c0);
                                                                    w.nowDngMap->events[w.btBoxIndex].kind = -1;
                                                                    btEventInfo().nextEvent = 16;
                                                                    btEventInfo().scriptReload = 0;
                                                                    btEventInfo().itemTrapBox = index;
                                                                    btEventInfo().actionMode = 1;
                                                                    w.dunMode = 400;
                                                                    ResetMovePower();
                                                                    n = 1;
                                                                    goto L5;
                                                                }
                                                                w.dunMode = 120;
                                                                n = 1;
                                                            }
                                                            else
                                                            {
                                                                n = 1;
                                                                w.dunMode = 130;
                                                            }
                                                            SndSePlay(1, -1, 0);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        btActStatus().motion = 0;
                                                        if (Member(DngAtlaBall, active, (Member(DngEvent, index, uint32_t(btBoxIndex * 80 + nowDngMap + 36216)) << 5) + nowDngMap + 48276))
                                                        {
                                                            int chara2 = w.dunStatus->chara;
                                                            if (!chara2)
                                                            {
                                                                w.dunMode = 140;
                                                                n = 1;
                                                                SndSePlay(1, -1, 0);
                                                            }
                                                            else
                                                            {
                                                                NotGetAtraMes(int8_t(chara2), 90);
                                                                dngMessMan().holdFrames = 90;
                                                            }
                                                        }
                                                    }
                                                L5:
                                                    if (n)
                                                        goto L2;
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
                                                    int n = AddressOf(w.dunStatus, packSize).address;
                                                    if (CActiveItemPack_CheckStatusType(g_activeItem) == 3)
                                                    {
                                                        int dunItemSlot = w.dunItemSlot;
                                                        if (Element(CDngStatusData, slotCounts, uint32_t(dunItemSlot * 2 + n + 6)) > 0)
                                                        {
                                                            w.dunPulseOn = 1;
                                                            int n2 = int(AddressOf(w.dunStatus, activeItemUses[dunItemSlot - 1]).address);
                                                            int n3 = Element(CDngStatusData, activeItemUses, uint32_t(n2)) - 1;
                                                            Element(CDngStatusData, activeItemUses, uint32_t(n2)) = n3;
                                                            if (n3 <= 0)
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
                                                int n = AddressOf(w.dunStatus, packSize).address;
                                                int checkItemUsed2 = checkItemUsed(w.dunItemSlot - 1);
                                                if (CActiveItemPack_CheckStatusType(g_activeItem) == 2 && checkItemUsed2 && Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n + 6)) > 0)
                                                {
                                                    w.dunHudFlag3 = 1;
                                                    w.dunHudFlag4 = 1;
                                                    btActStatus().attackRunning = 3;
                                                    btActStatus().padOn = 0;
                                                    btActStatus().attackProtect = 1;
                                                    if (activeItem().modelHandle == -1)
                                                        activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)]);
                                                }
                                                if (CActiveItemPack_CheckStatusType(g_activeItem) == 4 && checkItemUsed2 && Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n + 6)) > 0)
                                                {
                                                    setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
                                                    SndSePlay(19, -1, 0);
                                                    usedActiveItem(w.dunStatus, g_activeItem->itemIds[int(activeItem().selectedSlot)]);
                                                    int n2 = AddressOf(w.dunStatus, packSize).address;
                                                    int n3 = (w.dunItemSlot << 1) + n2;
                                                    if (Element(CDngStatusData, slotCounts, uint32_t(n3 + 6)) != 1)
                                                        Element(CDngStatusData, slotCounts, uint32_t(n3 + 6))--;
                                                    else
                                                    {
                                                        Element(CDngStatusData, slotItems, uint32_t(n3)) = -1;
                                                        Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n2 + 6)) = 0;
                                                        int n4 = w.dunItemSlot << 2;
                                                        if (Element(ActiveItem, slotModels, uint32_t(n4 + 0x1ec7884)) != -1)
                                                        {
                                                            CMainItemModel_DeleteModel(activeItem().modelMan, Element(ActiveItem, slotModels, uint32_t(n4 + 0x1ec7884)));
                                                            Element(ActiveItem, slotModels, uint32_t(n4 + 0x1ec7884)) = -1;
                                                        }
                                                    }
                                                    SndSePlay(440, -1, 0);
                                                }
                                                if (CActiveItemPack_CheckStatusType(g_activeItem) == 1 && btActStatus().padOn && checkItemUsed2 && btActStatus().attackRunning != 2 && Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n + 6)) > 0)
                                                {
                                                    printf(int(0x1dc2f20 /* "throw !!\n" */));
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
                                                        sceVu0CopyVector(vector4.address, 0x1ea1d30);
                                                        getCharacterVector(g_BombInfo, 0.0f);
                                                        Float targetX = bombInfo().targetX;
                                                        bombInfo().targetX = targetX + (vector4->x + 30.0f * targetX);
                                                        bombInfo().targetY = vector4->y;
                                                        Float targetZ = bombInfo().targetZ;
                                                        bombInfo().targetZ = targetZ + (vector4->z + 30.0f * targetZ);
                                                        btActStatus().motion = 26;
                                                        btActStatus().padOn = 0;
                                                        btActStatus().attackProtect = 1;
                                                        if (activeItem().modelHandle == -1)
                                                            activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)]);
                                                    }
                                                }
                                            }
                                            Pointer<CDungeonEventData> dataSlotPos(CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, vector));
                                            if (dataSlotPos && btActStatus().padOn && dataSlotPos->event->hitKind != -1)
                                            {
                                                btEventInfo().nextEvent = -1;
                                                int word20 = dataSlotPos->event->word20;
                                                if (word20 != -1)
                                                {
                                                    btEventInfo().nextEvent = word20;
                                                    btEventInfo().scriptReload = dataSlotPos->event->word38;
                                                    btEventInfo().actionMode = 0;
                                                    sceVu0CopyVector(frame + 0x1e0, int(AddressOf(dataSlotPos, pos).address));
                                                    sceVu0CopyVector(frame + 0x1f0, int(AddressOf(dataSlotPos, rot).address));
                                                    sceVu0CopyVector(g_BtEventInfo.address, frame + 0x1e0);
                                                    sceVu0CopyVector(0x1d56750, frame + 0x1f0);
                                                }
                                                if (btEventInfo().nextEvent != -1)
                                                {
                                                    w.dunMode = 400;
                                                    btEventInfo().actionMode = 1;
                                                    btEventInfo().charaHelp = 0;
                                                    goto L2;
                                                }
                                            }
                                            BattleActionThlow();
                                            BattleActionDrink();
                                            int n = 1;
                                            if (btActStatus().attackRunning)
                                                n = 0;
                                            btActStatus().pushed = 0;
                                            if (btActStatus().attackRunning == 1)
                                            {
                                                int n2 = 0;
                                                int attackKind = btActStatus().attackKind;
                                                if (attackKind == 14 && !w.dunStatus->chara)
                                                    n2 = 1;
                                                if (attackKind == 13 && w.dunStatus->chara == 2)
                                                    n2 = 1;
                                                if (n2)
                                                {
                                                    Float dunMoveDist = w.dunMoveDist;
                                                    if (dunMoveDist >= 0.1f)
                                                    {
                                                        velo().velX *= 0.4f;
                                                        velo().velZ *= 0.4f;
                                                        btActStatus().motion = 30;
                                                        charaMain().keyData->motions[30].step = 0.2f + dunMoveDist / 2.0f;
                                                    }
                                                    n = 1;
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
                                                n = 1;
                                                btActStatus().pushed = 1;
                                            }
                                            if (w.dunStatus->chara == 5)
                                                n = 1;
                                            if (!n || !btActStatus().padOn)
                                            {
                                                velo().velZ = 0.0f;
                                                velo().velY = 0.0f;
                                                velo().velX = 0.0f;
                                            }
                                            BtCheckDamageProc();
                                            if (btActStatus().attackRunning == 4)
                                            {
                                                Float f5 = Float(charaMain().keyData->motions[4].endFrame);
                                                Float motionFrame = charaMain().motionFrame;
                                                if (motionFrame >= f5 - 2.0f && motionFrame <= f5)
                                                    btActStatus().attackRunning = 0;
                                                else
                                                    btActStatus().motion = 4;
                                            }
                                            if (btActStatus().attackRunning == 5)
                                            {
                                                Float f5 = Float(charaMain().keyData->motions[6].endFrame);
                                                Float motionFrame = charaMain().motionFrame;
                                                if (motionFrame >= f5 - 2.0f && motionFrame <= f5)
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
                                                        Float x4 = Pointer<FVector>(i * 4 + g_blowVelo.address)->x;
                                                        if (x4 < 0.0f)
                                                        {
                                                            Float f5 = x4 + 0.018f;
                                                            Pointer<FVector>(i * 4 + g_blowVelo.address)->x = f5;
                                                            if (f5 >= -0.01f)
                                                                Pointer<FVector>(i * 4 + g_blowVelo.address)->x = 0.0f;
                                                        }
                                                        else
                                                        {
                                                            Float f5 = x4 - 0.018f;
                                                            Pointer<FVector>(i * 4 + g_blowVelo.address)->x = f5;
                                                            if (f5 <= 0.01f)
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
                                                    sceVu0ScaleVectorXYZ(vector5.address, 0x1dc4580, lungeSpeed);
                                                    velo().velX += vector5->x;
                                                    velo().velZ += vector5->z;
                                                    Float f5 = btActStatus().lungeSpeed - btActStatus().lungeDecay;
                                                    btActStatus().lungeSpeed = f5;
                                                    if (f5 <= 0.0f)
                                                        btActStatus().lungeSpeed = 0.0f;
                                                }
                                                btActStatus().floorAttrA = 0;
                                                if (!w.debugStatus.setting14)
                                                {
                                                    vector->x += velo().velX;
                                                    vector->y += velo().velY;
                                                    vector->z += velo().velZ;
                                                }
                                                else if (w.nowDngMap->mapNumber != 1)
                                                {
                                                    w.workBuffer->used = 0;
                                                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                                                    Float x4 = vector->x;
                                                    boxCorners->maxX = 20.0f + x4;
                                                    Float y4 = vector->y;
                                                    boxCorners->maxY = 20.0f + y4;
                                                    Float z = vector->z;
                                                    boxCorners->maxZ = 20.0f + z;
                                                    boxCorners->minX = x4 - 20.0f;
                                                    boxCorners->minY = y4 - 40.0f;
                                                    boxCorners->minZ = z - 20.0f;
                                                    int i = 0;
                                                    w.dunMoveCount = 0;
                                                    int mainFrame;
                                                    for (;;)
                                                    {
                                                        Pointer<CDungeonParts> nowDngMap = w.nowDngMap.as<CDungeonParts>();
                                                        if (!nowDngMap->subFrames[i * 116 + 292])
                                                            break;
                                                        loopTurned();
                                                        if (i == -1)
                                                            mainFrame = 0;
                                                        else
                                                            mainFrame = Pointer<DngMap>(nowDngMap.address)->parts[i].mainFrame.address;
                                                        if (mainFrame)
                                                        {
                                                            sceVu0CopyVector(frame + 0x2f0, nowDngMap.address + i * 464 + 1440);
                                                            Pointer<DngMap> dngMap(w.nowDngMap.address + i * 464);
                                                            int fptosi2 = fptosi(dngMap->parts[0].subTurns[0]);
                                                            int i2 = fptosi2 + dngMap->parts[0].mainTurns;
                                                            if (i2 >= 4)
                                                                i2 -= 3;
                                                            if (i2 == 3)
                                                                i2 = -1;
                                                            CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i2)) / 180.0f, 0.0f);
                                                            CFrame_SetPosition(mainFrame, frame + 0x2f0);
                                                            int dunMoveCount = w.dunMoveCount;
                                                            int pickUpNearPoly = CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners);
                                                            w.dunMoveCount += pickUpNearPoly;
                                                        }
                                                        i++;
                                                    }
                                                    for (int i2 = 0; turn(i2 < 24); i2++)
                                                    {
                                                        Pointer<DngMap> nowDngMap = w.nowDngMap;
                                                        if (nowDngMap->treasureBoxes[i2].used)
                                                        {
                                                            int treasureBoxCollision = nowDngMap->treasureBoxCollision;
                                                            CFrame_SetPosition(treasureBoxCollision, AddressOf(nowDngMap, treasureBoxes[i2].posX));
                                                            int dunMoveCount = w.dunMoveCount;
                                                            int pickUpNearPoly = CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc + dunMoveCount * 80, boxCorners);
                                                            w.dunMoveCount += pickUpNearPoly;
                                                        }
                                                    }
                                                    w.dunMoveCount = CDungeonMap_CreateCollision(w.nowDngMap, n1_Alloc, boxCorners, w.dunMoveCount);
                                                    w.dunMoveCount = CDranMapField_AddCollision(w.nowDranMapField, n1_Alloc, w.dunMoveCount, boxCorners);
                                                    CMonstorUnit_MoveCheck(w.nowMonstorUnit, vector, g_velo_2, w.dunTarget);
                                                    int n2 = 1;
                                                    if (w.dunStatus->chara == 5)
                                                        n2 = 8;
                                                    MoveCheck.from(0x1db39f4)(vector, g_velo_2, frame + 0x210, moveCheckInfo, n1_Alloc, w.dunMoveCount, n2);
                                                    int dunMoveCount = w.dunMoveCount;
                                                    if (dunMoveCount >= 400)
                                                        printf(int(0x1dc2f30 /* "er -> %d\n" */), dunMoveCount);
                                                    sceVu0SubVector(ref_off.address, frame + 0x210, vector.address);
                                                    Float velY = velo().velY;
                                                    veloOld().y = velY;
                                                    Float f5 = velY - 0.1f;
                                                    velo().velY = f5;
                                                    if (f5 < -10.0f)
                                                        velo().velY = -10.0f;
                                                    sceVu0CopyVector(vector.address, frame + 0x210);
                                                    if (moveCheckInfo->onFloor)
                                                    {
                                                        velo().velY = 0.0f;
                                                        int i2 = frame + 0x290;
                                                        int i3 = frame + 0x320;
                                                        int i4 = 5;
                                                        do
                                                        {
                                                            Quad quad = *Pointer<Quad>(i2);
                                                            i2 += 16;
                                                            i4--;
                                                            *Pointer<Quad>(i3) = quad;
                                                            i3 += 16;
                                                        } while (turn(i4 > 0));
                                                        btActStatus().floorAttrB = uint16_t(moveCharaFrame->floorAttrs1[1]);
                                                        btActStatus().floorAttrA = uint16_t(moveCharaFrame->floorAttrs1[0]);
                                                    }
                                                    if (moveCheckInfo->polyFound)
                                                        btActStatus().groundGap = vector->y - moveCharaFrame->check1.foot.y;
                                                }
                                                else
                                                {
                                                    w.workBuffer->used = 0;
                                                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                                                    Float x4 = vector->x;
                                                    boxCorners2->maxX = 20.0f + x4;
                                                    Float y4 = vector->y;
                                                    boxCorners2->maxY = 20.0f + y4;
                                                    Float z = vector->z;
                                                    boxCorners2->maxZ = 20.0f + z;
                                                    boxCorners2->minX = x4 - 20.0f;
                                                    boxCorners2->minY = y4 - 40.0f;
                                                    boxCorners2->minZ = z - 20.0f;
                                                    w.dunMoveCount = 0;
                                                    int mainFrame;
                                                    int mainTurns;
                                                    for (int i = 0; turn(i < 20); i++)
                                                    {
                                                        for (int i2 = 0; turn(i2 < 20); i2++)
                                                        {
                                                            int nowDngMap = w.nowDngMap.address;
                                                            int part = Pointer<DngCell>(((i2 + i * 20) << 4) + nowDngMap + 40016)->part;
                                                            if (part == -1)
                                                                mainFrame = 0;
                                                            else
                                                                mainFrame = Member(CDungeonParts, mainFrame, uint32_t(part * 464 + nowDngMap + 1180)).address;
                                                            if (w.dunNumber == 5 && part >= 40 && part < 44)
                                                                Member(DngCell, word08, uint32_t(nowDngMap + ((i2 + i * 20) << 4) + 40024)) -= 160.0f;
                                                            if (mainFrame && Member(DngCell, word08, uint32_t(nowDngMap + ((i2 + i * 20) << 4) + 40024)) <= 240.0f)
                                                            {
                                                                int nowDngMap2 = w.nowDngMap.address;
                                                                int word04 = Member(DngCell, word04, uint32_t(((i2 + i * 20) << 4) + nowDngMap2 + 40020));
                                                                if (part == -1)
                                                                    mainTurns = 0;
                                                                else
                                                                    mainTurns = Member(CDungeonParts, mainTurns, uint32_t(part * 464 + nowDngMap2 + 1184));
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
                                                    for (int i = 0; turn(i < 24); i++)
                                                    {
                                                        Pointer<DngMap> nowDngMap = w.nowDngMap;
                                                        if (nowDngMap->treasureBoxes[i].used)
                                                        {
                                                            int treasureBoxCollision = nowDngMap->treasureBoxCollision;
                                                            CFrame_SetPosition(treasureBoxCollision, AddressOf(nowDngMap, treasureBoxes[i].posX));
                                                            int dunMoveCount = w.dunMoveCount;
                                                            int pickUpNearPoly = CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc + dunMoveCount * 80, boxCorners2);
                                                            w.dunMoveCount += pickUpNearPoly;
                                                        }
                                                    }
                                                    w.dunMoveCount = CDungeonMap_CreateCollision(w.nowDngMap, n1_Alloc, boxCorners2, w.dunMoveCount);
                                                    CMonstorUnit_MoveCheck(w.nowMonstorUnit, vector, g_velo_2, w.dunTarget);
                                                    int n2 = 1;
                                                    if (w.dunStatus->chara == 5)
                                                        n2 = 8;
                                                    MoveCheck.from(0x1db3ea0)(vector, g_velo_2, frame + 0x370, moveCheckInfo2, n1_Alloc, w.dunMoveCount, n2);
                                                    int dunMoveCount = w.dunMoveCount;
                                                    if (dunMoveCount >= 400)
                                                        printf(int(0x1dc2f30 /* "er -> %d\n" */), dunMoveCount);
                                                    sceVu0SubVector(ref_off.address, frame + 0x370, vector.address);
                                                    Float velY = velo().velY;
                                                    veloOld().y = velY;
                                                    Float f5 = velY - 0.1f;
                                                    velo().velY = f5;
                                                    if (f5 < -10.0f)
                                                        velo().velY = -10.0f;
                                                    sceVu0CopyVector(vector.address, frame + 0x370);
                                                    if (moveCheckInfo2->onFloor)
                                                    {
                                                        velo().velY = 0.0f;
                                                        int i = frame + 0x3f0;
                                                        int i2 = frame + 0x470;
                                                        int i3 = 5;
                                                        do
                                                        {
                                                            Quad quad = *Pointer<Quad>(i);
                                                            i += 16;
                                                            i3--;
                                                            *Pointer<Quad>(i2) = quad;
                                                            i2 += 16;
                                                        } while (turn(i3 > 0));
                                                        btActStatus().floorAttrB = uint16_t(moveCharaFrame->floorAttrs2[1]);
                                                        btActStatus().floorAttrA = uint16_t(moveCharaFrame->floorAttrs2[0]);
                                                    }
                                                    if (moveCheckInfo2->polyFound)
                                                        btActStatus().groundGap = vector->y - moveCharaFrame->check2.foot.y;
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
                                                if (vector->y <= -30.0f && !w.dunNumber)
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
                                                        sceVu0CopyVector(frame + 0x4c0, w.dunMainChara + 544);
                                                        CRunEffect_Set(CRunFx_2, frame + 0x4c0);
                                                    }
                                                    if (!btActStatus().frozen)
                                                    {
                                                        int n2 = 0;
                                                        Float motionFrame2 = charaMain().motionFrame;
                                                        if (motionFrame2 >= 75.0f && motionFrame2 <= 76.0f)
                                                            n2 = 1;
                                                        if (motionFrame2 >= 77.0f && motionFrame2 <= 78.0f)
                                                            n2 = 1;
                                                        if (motionFrame2 >= 85.0f && motionFrame2 <= 86.0f)
                                                            n2 = 1;
                                                        if (motionFrame2 >= 87.0f && motionFrame2 <= 88.0f)
                                                            n2 = 1;
                                                        if (charaMain().motionNo == 2)
                                                        {
                                                            if (DistVector(g_velo_2) < 0.4f)
                                                                n2 = 0;
                                                            else
                                                            {
                                                                if (motionFrame2 >= 38.0f && motionFrame2 <= 39.0f)
                                                                    n2 = 1;
                                                                if (motionFrame2 >= 45.0f && motionFrame2 <= 46.0f)
                                                                    n2 = 1;
                                                            }
                                                        }
                                                        if (n2)
                                                        {
                                                            sceVu0CopyVector(frame + 0x4d0, w.dunMainChara + 544);
                                                            if (w.dunStatus->chara != 5)
                                                                CRunEffect_Set(CRunFx_2, frame + 0x4d0);
                                                        }
                                                    }
                                                    HealingWater();
                                                    Float rXf2 = CGamePad_GetRXf(GamePad);
                                                    Float f5 = -CGamePad_GetRYf(GamePad);
                                                    CCameraFollow_AddHeight(w.dunCamera, f5);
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
                                                        CFrame_GetLWMatrix(w.dunMainChara, matrix2);
                                                        uint64_t fptodp2 = fptodp(atan2f(matrix2->m20, matrix2->m22));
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
                                                        Float y4 = vector->y;
                                                        if (y4 < -100.0f)
                                                            vector->y = y4 + 200.0f;
                                                        CFrame_SetPosition2(w.dunMainChara, vector->x, vector->y, vector->z);
                                                        sceVu0CopyVector(vector6.address, vector.address);
                                                        vector6->x += 7.0f * refOff().x;
                                                        vector6->y += btActStatus().shakeOffset + (6.0f + (2.0f * refOff().y + moveCharaReference().y));
                                                        vector6->z += 7.0f * refOff().z;
                                                        Float x4 = vector6->x;
                                                        Float y5 = vector6->y;
                                                        Float z = vector6->z;
                                                        CCameraFollow_SetFollow(w.dunCamera, x4, y5, z);
                                                        if (w.dunTarget)
                                                        {
                                                            Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[w.dunLockOnIndex]);
                                                            callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(vector8.address), Float(x4), Float(y5), Float(z));
                                                            Float distVector2 = DistVector2(vector8, vector);
                                                            vector7->x = vector8->x - vector->x;
                                                            vector7->y = vector8->y - vector->y;
                                                            vector7->z = vector8->z - vector->z;
                                                            vector7->w = 1.0f;
                                                            if (distVector2 >= 20.0f)
                                                                distVector2 = 20.0f;
                                                            sceVu0Normalize(vector7.address, vector7.address);
                                                            sceVu0ScaleVectorXYZ(vector7.address, vector7.address, distVector2);
                                                            vector7->y = 0.0f;
                                                            CCameraFollow_SetFollow(w.dunCamera, vector->x + vector7->x, btActStatus().shakeOffset + (vector7->y + (6.0f + vector->y + moveCharaReference().y)), vector->z + vector7->z);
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
                    }
                }
                else
                    w.dunMode = 400;
            }
            else if (EdFadeOutCheck())
            {
                int dunMonsterData = w.dunMonsterData.address;
                for (int i = 0; turn(i < 5); i++)
                    CSHOT_EFFECT_Initialize(dunMonsterData + i * 41312);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
                w.nowMonstorUnit->pendingEvent = -1;
                w.dunPaused = 0;
                w.dunMode = 400;
            }
        }
    L2:
        if (w.dunFloorTitle)
        {
            int dunFloorTitleFrame = w.dunFloorTitleFrame;
            if (dunFloorTitleFrame != -1)
            {
                if (dunFloorTitleFrame == 3)
                {
                    w.dunFloorTitle = 0;
                    w.dunFloorTitleFrame = -1;
                }
                else if (dunFloorTitleFrame == 2)
                {
                    int alpha = rogoAlphaA().alpha;
                    if (alpha > 0)
                        rogoAlphaA().alpha = alpha - 4;
                    else if (w.dunFloorTitleStep >= 32)
                        w.dunFloorTitleFrame = dunFloorTitleFrame + 1;
                    int dunFloorTitleStep = w.dunFloorTitleStep;
                    if (dunFloorTitleStep < 32)
                        w.dunFloorTitleStep = dunFloorTitleStep + 2;
                }
                else if (dunFloorTitleFrame != 1)
                {
                    if (!dunFloorTitleFrame)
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
                    }
                }
                else
                {
                    int wait2 = rogoAlphaW().wait;
                    if (wait2 > 0)
                        rogoAlphaW().wait = wait2 - 1;
                    else
                        w.dunFloorTitleFrame = dunFloorTitleFrame + 1;
                    int dunFloorTitleStep = w.dunFloorTitleStep;
                    if (dunFloorTitleStep < 32)
                        w.dunFloorTitleStep = dunFloorTitleStep + 2;
                }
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
