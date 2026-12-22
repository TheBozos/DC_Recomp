// The dungeon's play (MoveChara): the pad, the main character's move, the camera, the traps, the deaths, the map
// jumps, the floor's script. Its words left guest RAM for the native world (world.h).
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

    // void MoveChara(): one frame of the dungeon's play (its mode: dunMode): the pad (the menu, the map, the lock-on,
    // the eye camera, the character change), the main character's move by the sticks (the follow camera's angle and
    // height), its collisions (CDungeonMap, PickUpNearPoly), the traps and heal zones, the items in use, the deaths
    // (DeadMes, AllDeadMes), the map jumps (MapJump) and the floor's script (BtSystemScriptLoad, Run, After), the
    // fades, the sounds. Its words left guest RAM for the native world (world.h: dun..., btBoxIndex, mesWinRemake...).
    // It loads the floor's script, which waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_FUNCTION(dun, 0x1db08a0, "MoveChara__Fv", void, MoveChara_dun, ())
    {
        Frame<0x710> frame;
        World &w = world();
        Float projection, angleH, lXf, f, lYf, rXf, rYf, f2, f3, motionFrame;
        Float motionFrame2, menuTexBlock, x, y, z, velY, f4, dptofp2, f5, dptofp3;
        Float f6, distVector, dunMoveScale, atan2f2, unitRotation2, dptofp4, atan2f3, unitRotation3, f7, f8;
        Float atan2f4, unitRotation4, f9, motionFrame3, f10, motionFrame4, targetX, targetZ, dunMoveDist, f11;
        Float dunMoveDist2, f12, f13, motionFrame5, f14, motionFrame6, x2, f15, f16, jumpVelY;
        Float lungeSpeed, f17, x3, y2, z2, velY2, f18, x4, y3, z3;
        Float velY3, f19, motionFrame7, motionFrame8, distVector2, rXf2, f20, dptofp5, y4, x5;
        Float y5, z4, distVector22;
        int n, dunMode, dunTimer2, dunTimer22, dunRubyShot, actItemSlot, keyData, n2, dunMoveFlag, n3;
        int n4, n5, n1_Alloc, n6, i, nowDngMap, n7, mainFrame, fptosi2, i2;
        int dunMoveCount, pickUpNearPoly, n8, dunMoveCount2, i3, i4, i5, chara, n9, chara2;
        int chara3, n10, word20, pendingEvent, eventFlag2, clearEvent, checkEvent, btCheckDamageProc, dunRubyShot2, dunNumber;
        int n11 = 0, btUraDungeon, i6, btUraDungeon2, i7, debugInfomationIF, i8, atlaNo, dunNumber2, n12;
        int setting44, btUraDungeon3, i9, btUraDungeon4, i10, btUraDungeon5, i11, request, dunMonsterData, i12;
        int n13, n14, n15, attackGuard, dunItemSlot, dunItemSlot2, dunLockOnIndex, dunCursorTarget, n16, n17;
        int n18, pendingEvent2, eventFlag22, clearEvent2, distTrapCircle, checkErr, checkEvent2, n19, checkEvent3, word202;
        int chara4, activeIvent, btBoxIndex, btBoxIndex2, n20, nowDngMap4, n21, kind, n22, unit;
        int nowMonstorUnit5, n23, btBoxIndex3, index, n24, itemTrap, btBoxIndex4, chara5, chara6, chara7;
        int n25, dunItemSlot3, n26, n27, n28, checkItemUsed2, n29, n30, n31, n32;
        int n33, word203, n34, n35, attackKind, i13, jumping, n1_Alloc2, n36, i14;
        int nowDngMap5, n37, mainFrame2, fptosi3, i15, dunMoveCount3, pickUpNearPoly2, i16, n38, treasureBoxCollision;
        int dunMoveCount4, pickUpNearPoly3, n39, dunMoveCount5, i17, i18, i19, n1_Alloc3, n40, i20;
        int i21, nowDngMap7, n41, part, mainFrame3, nowDngMap8, word04, mainTurns, i22, dunMoveCount6;
        int pickUpNearPoly4, i23, n42, treasureBoxCollision2, dunMoveCount7, pickUpNearPoly5, n43, dunMoveCount8, i24, i25;
        int i26, n44, n45, dunRubyShot3, n46, n47, n48, n49, n50, n51;
        int n52, dunMonsterData2, i27, dunFloorTitleFrame, alpha, dunFloorTitleStep, alpha2, dunFloorTitleStep2, wait, dunFloorTitleStep3;
        uint64_t cos2, dpmul2, cos3, dpmul3, cos4, dpmul4, cos5, dpmul5, cos6, dpmul6;
        uint64_t cos7, dpmul7, fptodp2, fptodp3;
        Pointer<CDngStatusData> dunStatus, dngStatusData, dunStatus2, dunStatus3, dngStatusData2, dunStatus4, dunStatus5, dunStatus6, dunStatus7, dunStatus8;
        Pointer<CDngStatusData> dunStatus9, dunStatus10, dunStatus11, dunStatus12, dunStatus13, dunStatus14, dunStatus15, dunStatus16, dunStatus17, dunStatus18;
        Pointer<CDngStatusData> dunStatus19;
        Pointer<decomp::CCamera> dunCamera, dunCamera2;
        Pointer<DngMap> dngMap, nowDngMap2, nowDngMap3, dngMap2, nowDngMap6, nowDngMap9;
        Quad quad, quad2, quad3;
        Pointer<CDungeonEventData> dataSlotPos, dataSlotPos2, dataSlotPos3;
        Pointer<CMonstorUnit> nowMonstorUnit, nowMonstorUnit2, nowMonstorUnit3, nowMonstorUnit4;
        Pointer<MonsterModel> monsterModel, monsterModel2;
        Pointer<FVector> fVector;
        Pointer<DngCell> dngCell;
        if (w.dunEventMode)
        {
            projection = asFloat(edEventInfo().projection);
            if (projection > 0.0f)
            {
                MGSetRenderInfo(projection, 1.0f, Float(65535));
                goto L1;
            }
        }
        MGSetRenderInfo(800.0f, 1.0f, Float(65535));
    L1:
        sceVu0CopyVector(frame + 0xb0, w.dunMainChara + 544);
        angleH = CCamera_GetAngleH(w.dunCamera);
        w.dunCameraKeep2 = w.dunCamera;
        w.dunCameraKeep = w.dunMainChara;
        lXf = CGamePad_GetLXf(0x1cbc540);
        f = lXf;
        w.dunCamAngle = lXf.bits;
        lYf = CGamePad_GetLYf(0x1cbc540);
        rXf = CGamePad_GetRXf(0x1cbc540);
        rYf = CGamePad_GetRYf(0x1cbc540);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x1dc2770);
        CFrame_GetRotation(charaMain().rootFrame, frame + 0xd0);
        sceVu0UnitMatrix(frame + 0xf0);
        n = frame + 0xf0;
        sceVu0RotMatrixY(n, n, asFloat(Member(MoveCharaFrame, rotation.y, frame + 0xd4)));
        sceVu0ApplyMatrix(frame + 0xe0, frame + 0xf0, frame + 0xc0);
        sceVu0Normalize(0x1dc4540, frame + 0xe0);
        cos2 = cos(fptodp(angleH));
        dpmul2 = dpmul(fptodp(f), cos2);
        btActStatus().dirX = dptofp(dpadd(dpmul2, fptodp(lYf * sinf(angleH)))).bits;
        cos3 = cos(fptodp(angleH));
        dpmul3 = dpmul(fptodp(lYf), cos3);
        btActStatus().dirZ = dptofp(dpsub(dpmul3, fptodp(f * sinf(angleH)))).bits;
        btActStatus().dirY = 0;
        btActStatus().dirW = 0x3f800000;
        if (CGamePad_Down2(0x1cbc540, 64))
            w.dunPaused = w.dunPaused ^ 1;
        if (CGamePad_Down2(0x1cbc540, 128))
        {
            w.btScriptActive = w.btScriptActive ^ 1;
            w.mesAbsDrawOff = w.btScriptActive;
        }
        CGamePad_Down(0x1cbc540, 256);
        dunMode = w.dunMode;
        if (dunMode == 531)
        {
            if (CGamePad_Down(0x1cbc540, 96))
            {
                ClearSystemMes();
                Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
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
            dunStatus = Pointer<CDngStatusData>(w.dunStatus);
            dngStatusData = Pointer<CDngStatusData>((int8_t(dunStatus->chara) << 1) + dunStatus.address);
            if (int16_t(dngStatusData->hp[0]) >= int16_t(dngStatusData->hpMax[0]) >> 1)
            {
                dunStatus->pickUpShown = 1;
                w.dunMode++;
            }
            autoCamTrial();
        }
        else if (dunMode == 202)
        {
            btActStatus().motion = 23;
            dunTimer2 = w.dunTimer2;
            if (dunTimer2 > 0)
            {
                w.dunTimer2 = dunTimer2 - 1;
                if (!w.dunTimer2)
                    DeadMes(int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara), 360);
            }
            if (CGamePad_Down(0x1cbc540, 96) || w.dunTimer <= 0)
            {
                ClearSystemMes();
                BtMiniChrSelect_Init(1);
                Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
                w.dunShownChara = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
                btActStatus().word6C = 0;
                btActStatus().charaChanged = 1;
                w.dunMode = 295;
            }
            autoCamTrial();
        }
        else if (dunMode == 201)
        {
            w.dunTimer--;
            dunTimer22 = w.dunTimer2;
            if (dunTimer22 > 0)
            {
                w.dunTimer2 = dunTimer22 - 1;
                if (!w.dunTimer2)
                {
                    dunStatus2 = Pointer<CDngStatusData>(w.dunStatus);
                    if (int8_t(dunStatus2->partySize) == 1)
                        DeadMes(int8_t(dunStatus2->chara), 360);
                    else
                        AllDeadMes(360);
                }
            }
            if (CGamePad_Down(0x1cbc540, 96) || w.dunTimer <= 0)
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
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 1;
            btActStatus().word6C = 1;
            dngMessMan().pending = 0;
            dunRubyShot = w.dunRubyShot;
            if (dunRubyShot != -1 && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 3)
            {
                CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                w.dunRubyShot = -1;
            }
            actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 176);
            if (actItemSlot != -1)
            {
                setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
                dunStatus3 = Pointer<CDngStatusData>(w.dunStatus);
                dngStatusData2 = Pointer<CDngStatusData>((int8_t(dunStatus3->chara) << 1) + dunStatus3.address);
                dngStatusData2->hp[0] = int16_t(dngStatusData2->hpMax[0]) >> 1;
                dunStatus4 = Pointer<CDngStatusData>(w.dunStatus);
                dunStatus4->statusErrors[int8_t(dunStatus4->chara)] = 0;
                dunStatus5 = Pointer<CDngStatusData>(w.dunStatus);
                dunStatus5->statusTimers[int8_t(dunStatus5->chara)] = 0;
                SetSystemMes(62, -1, 8, 0, 0, 0);
                bombInfo().aiming = 0;
                bombInfo().throwStep = -1;
                btActStatus().padOn = 1;
                btActStatus().attackRunning = 0;
                btActStatus().attackProtect = 0;
                if (activeItem().modelHandle != 0xffffffff)
                {
                    CMainItemModel_AllReleasItem(activeItem().modelMan);
                    activeItem().modelHandle = -1;
                }
                btActStatus().motion = 0;
                btActStatus().word6C = 0;
                dngMessMan().pending = 0;
                w.dunHudFlag3 = 1;
                w.dunHudFlag4 = 1;
                printf(int(0x1dc2fb8), actItemSlot);
                w.dunMode = 530;
                DelActiveItem(actItemSlot + 1);
                autoCamTrial();
            }
            else
            {
                btActStatus().motion = 23;
                keyData = charaMain().keyData;
                f2 = Float(int(Pointer<MotionInfo>(keyData + 368)->startFrame));
                f3 = Float(int(Member(MotionInfo, endFrame, uint32_t(keyData + 372))));
                motionFrame = asFloat(charaMain().motionFrame);
                if (motionFrame >= 2.0f + f2 && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1d64)) + f2)
                    SndSePlay(433, -1, 0);
                motionFrame2 = asFloat(charaMain().motionFrame);
                if (motionFrame2 >= f3 - 2.0f && motionFrame2 <= f3)
                {
                    charaMain().motionNo = btActStatus().motion;
                    charaMain().motionFlags = 1;
                    charaMain().motionOverride = Float(-1.0f).bits;
                    bombInfo().aiming = 0;
                    bombInfo().throwStep = -1;
                    btActStatus().padOn = 1;
                    btActStatus().attackRunning = 0;
                    btActStatus().attackProtect = 0;
                    if (activeItem().modelHandle != 0xffffffff)
                    {
                        CMainItemModel_AllReleasItem(activeItem().modelMan);
                        activeItem().modelHandle = -1;
                    }
                    if (CDngStatusData_GetLiveUnit(w.dunStatus) && int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) >= 2)
                        w.dunMode += 2;
                    else
                        w.dunMode++;
                }
                autoCamTrial();
            }
        }
        else if (dunMode == 143)
        {
            if (CGamePad_Down(0x1cbc540, w.dunActionButton | w.dunMenuButton))
            {
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
                dngMessMan().pending = 1;
                ClearSystemMes();
                w.dunMode = 0;
            }
        }
        else if (dunMode == 142)
        {
            w.dunHudFlag3 = 1;
            w.dunHudFlag4 = 1;
            Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 1;
            dngMessMan().pending = 0;
            NotGetAtraMes(int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara), -1);
            w.dunMode++;
        }
        else if (dunMode == 141)
        {
            if (BtAtraGetShort_Loop(w.dunNumber, int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor)) == 1)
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
                newChangeFx().motionOverride = Float(-1.0f).bits;
                newChangeFx().motionFrame = Float(1.0f).bits;
                w.dunSeStopped = 1;
                SndSeSeqAllStop();
                printf(int(0x1dc2fa8));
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
                    dunStatus6 = Pointer<CDngStatusData>(w.dunStatus);
                    if (dunStatus6->minimapMode != 3)
                    {
                        w.dunMiniMapStatus = 1;
                        w.dunMiniMapSaved = 1;
                    }
                    else
                    {
                        w.dunMiniMapStatus = 0;
                        w.dunMiniMapSaved = 0;
                    }
                    w.dunSelectChara = int8_t(dunStatus6->chara);
                    if (w.dunShownChara != w.dunSelectChara)
                    {
                        w.dunMode = 290;
                        autoCamTrial();
                        if (w.dunEyeCameraOn)
                        {
                            w.dunWeaponFlag = 0;
                            CCameraFollow_FollowOn(w.dunCamera);
                            CCameraFollow_SetHeight(w.dunCamera, asFloat(w.dunCamDistance));
                            CCamera_SetSpeed(w.dunCamera, 1.0f);
                            dunCamera = Pointer<decomp::CCamera>(w.dunCamera);
                            callAt<void>(Pointer<CCameraVtbl>(dunCamera->vtable)->step, int(dunCamera.address), 1, Float(1.0f));
                            CCamera_SetSpeed(w.dunCamera, 8.0f);
                            CObject_GetRotation2(0x1ea1d20, frame + 0x700);
                            Member(MoveCharaFrame, objectTurn2.y, frame + 0x704) = w.dunEyeYaw;
                            CCharacter_SetRotation(0x1ea1d20, frame + 0x700);
                            btActStatus().charaOn = 1;
                            w.dunEyeCameraOn = 0;
                            w.dunFloorKeep = *Pointer<uint32_t>(2766000);
                            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1)
                                EquipReAttach(w.dunPlayerChara, 0);
                        }
                    }
                    else
                    {
                        CWeaponEffect_InitSet(0x1e58f40, Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc2f98, 0x1dc2fa0);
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
                n2 = frame + 0x6e0;
                menuTexBlock = asFloat(dunBattleMenuParams().menuTexBlock);
                *Pointer<Quad>(n2) = *Pointer<Quad>(0x1dc2790);
                *Pointer<uint32_t>(n2 + 16) = menuTexBlock.bits;
                BattleMenuInit(n2, 0);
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
                dunMoveFlag = w.dunMoveFlag;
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
                if (CGamePad_Down(0x1cbc540, 2048))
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
                    n3 = 1;
                    Pointer<CDngStatusData>(w.dunStatus)->word8B08 = 1;
                    n4 = 0;
                    n5 = 0;
                    if (Pointer<DngMap>(w.nowDngMap)->mapNumber != 1 && !w.dunNumber)
                    {
                        sceVu0CopyVector(frame + 0xb0, 0x1ea1d30);
                        velo().velZ = 0;
                        velo().velX = 0;
                        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
                        n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                        x = asFloat(Pointer<FVector>(frame + 0xb0)->x);
                        Pointer<BoxCorners>(frame + 0x640)->maxX = (20.0f + x).bits;
                        n6 = frame + 0xb4;
                        y = asFloat(Member(FVector, y, uint32_t(n6)));
                        Member(BoxCorners, maxY, frame + 0x644) = (20.0f + y).bits;
                        z = asFloat(Member(FVector, z, frame + 0xb8));
                        Member(BoxCorners, maxZ, frame + 0x648) = (20.0f + z).bits;
                        Member(BoxCorners, minX, frame + 0x650) = (x - 20.0f).bits;
                        Member(BoxCorners, minY, frame + 0x654) = (y - 40.0f).bits;
                        Member(BoxCorners, minZ, frame + 0x658) = (z - 20.0f).bits;
                        i = 0;
                        w.dunMoveCount = 0;
                        for (;;)
                        {
                            nowDngMap = w.nowDngMap;
                            n7 = i * 464;
                            if (!Pointer<CDungeonParts>(n7 + nowDngMap)->subFrames[292])
                                break;
                            loopTurned();
                            if (i == -1)
                                mainFrame = 0;
                            else
                                mainFrame = Pointer<DngMap>(n7 + nowDngMap)->parts[0].mainFrame;
                            if (mainFrame)
                            {
                                sceVu0CopyVector(frame + 0x630, nowDngMap + n7 + 1440);
                                dngMap = Pointer<DngMap>(w.nowDngMap + n7);
                                fptosi2 = fptosi(asFloat(dngMap->parts[0].subTurns[0]));
                                i2 = fptosi2 + int16_t(Pointer<CDungeonParts>(dngMap.address + 1168)->mainTurns);
                                if (i2 >= 4)
                                    i2 -= 3;
                                if (i2 == 3)
                                    i2 = -1;
                                CFrame_SetRotation(mainFrame, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * Float(i2)) / 180.0f, 0.0f);
                                CFrame_SetPosition(mainFrame, frame + 0x630);
                                dunMoveCount = w.dunMoveCount;
                                pickUpNearPoly = CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, frame + 0x640);
                                w.dunMoveCount += pickUpNearPoly;
                            }
                            i++;
                        }
                        w.dunMoveCount = CDranMapField_AddCollision(w.nowDranMapField, n1_Alloc, w.dunMoveCount, frame + 0x640);
                        n8 = 1;
                        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5)
                            n8 = 8;
                        MoveCheck.from(0x1db5c10)(frame + 0xb0, 0x1dc2550, frame + 0x550, frame + 0x560, n1_Alloc, w.dunMoveCount, n8);
                        dunMoveCount2 = w.dunMoveCount;
                        if (dunMoveCount2 >= 400)
                            printf(int(0x1dc2f30), dunMoveCount2);
                        sceVu0SubVector(0x1f068a0, frame + 0x550, frame + 0xb0);
                        velY = asFloat(velo().velY);
                        veloOld().y = velY.bits;
                        f4 = velY - asFloat(*Pointer<uint32_t>(0x2a1870));
                        velo().velY = f4.bits;
                        if (f4 < -10.0f)
                            velo().velY = Float(-10.0f).bits;
                        sceVu0CopyVector(frame + 0xb0, frame + 0x550);
                        if (Pointer<MoveCheckInfo>(frame + 0x560)->onFloor)
                        {
                            velo().velY = 0;
                            i3 = frame + 0x5d0;
                            i4 = frame + 0x660;
                            i5 = 5;
                            do
                            {
                                quad = *Pointer<Quad>(i3);
                                i3 += 16;
                                i5--;
                                *Pointer<Quad>(i4) = quad;
                                i4 += 16;
                            } while (turn(i5 > 0));
                            btActStatus().floorAttrB = Member(MoveCharaFrame, floorAttrs3[1], frame + 0x6a2);
                            btActStatus().floorAttrA = Member(MoveCharaFrame, floorAttrs3[0], frame + 0x6a0);
                        }
                        if (Member(MoveCheckInfo, polyFound, frame + 0x5c0))
                            btActStatus().groundGap = (asFloat(Member(FVector, y, uint32_t(n6))) - asFloat(Member(MoveCharaFrame, check3.foot.y, frame + 0x624))).bits;
                        CCharacter_SetPosition(0x1ea1d20, frame + 0xb0);
                        if (asFloat(Member(FVector, y, uint32_t(n6))) <= -30.0f)
                            n5 = 1;
                    }
                    if (CGamePad_Down(0x1cbc540, w.dunActionButton) && !btActStatus().frozen && btActStatus().inHealZone)
                    {
                        SetSystemMes(71, 90, 8, 0, 0, 0);
                        dngMessMan().holdFrames = 90;
                        n3 = 0;
                    }
                    if (CGamePad_Down(0x1cbc540, w.dunActionButton) && int16_t(btActStatus().floorAttrA) == 10 && !btActStatus().frozen && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5)
                    {
                        SetSystemMes(80, 90, 8, 0, 0, 0);
                        dngMessMan().holdFrames = 90;
                        n3 = 0;
                    }
                    chara = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
                    if (chara != 1)
                    {
                        n9 = int8_t(chara);
                        if (n9 != 3 && n9 != 5)
                            goto L3;
                    }
                    if (n3 && !btActStatus().frozen)
                    {
                        CCharacter_SetRotation3(0x1ea2ed0, asFloat(w.dunEyePitch), asFloat(w.dunEyeYaw), 0.0f);
                        w.dunWeaponFlag = 1;
                        chara2 = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
                        if (chara2 != 5)
                        {
                            if (chara2 != 3)
                            {
                                if (chara2 == 1 && CGamePad_Down(0x1cbc540, w.dunActionButton))
                                    BattleActionOn_Jinn();
                            }
                            else if (CGamePad_Down(0x1cbc540, w.dunActionButton))
                                BattleActionOn_Ruby();
                        }
                        else if (CGamePad_Down(0x1cbc540, w.dunActionButton))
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
                            chara3 = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
                            if (chara3 != 5)
                            {
                                if (chara3 != 3)
                                {
                                    if (chara3 == 1)
                                        BattleActionPlay_Jinn(0x1ea2ed0, 1);
                                }
                                else
                                    BattleActionPlay_Ruby(0x1ea2ed0, 1);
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
                    if (CGamePad_Down(0x1cbc540, 16))
                    {
                        n10 = 1;
                        if (btActStatus().attackRunning)
                            n10 = 0;
                        if (btActStatus().frozen)
                            n10 = 1;
                        dunStatus7 = Pointer<CDngStatusData>(w.dunStatus);
                        if (int16_t(dunStatus7->hp[int8_t(dunStatus7->chara)]) <= 0)
                            n10 = 0;
                        if (n10)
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
                    dataSlotPos = Pointer<CDungeonEventData>(CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, frame + 0xb0));
                    if (dataSlotPos && Pointer<CDungeonEvent>(dataSlotPos->event)->hitKind != 0xffffffff)
                    {
                        btEventInfo().nextEvent = -1;
                        word20 = Pointer<CDungeonEvent>(dataSlotPos->event)->word20;
                        if (word20 != -1)
                        {
                            btEventInfo().nextEvent = word20;
                            btEventInfo().scriptReload = Pointer<CDungeonEvent>(dataSlotPos->event)->word38;
                            btEventInfo().eventStarted = 1;
                            btEventInfo().actionMode = 0;
                            sceVu0CopyVector(frame + 0x6b0, dataSlotPos.address + 16);
                            sceVu0CopyVector(frame + 0x6c0, dataSlotPos.address + 32);
                            sceVu0CopyVector(0x1d56740, frame + 0x6b0);
                            sceVu0CopyVector(0x1d56750, frame + 0x6c0);
                        }
                        if (btEventInfo().nextEvent != 0xffffffff)
                        {
                            n5 = 1;
                            btEventInfo().actionMode = 1;
                            btEventInfo().charaHelp = 0;
                            n4 = 400;
                        }
                    }
                    pendingEvent = Pointer<CMonstorUnit>(w.nowMonstorUnit)->pendingEvent;
                    if (pendingEvent != -1)
                    {
                        btEventInfo().nextEvent = pendingEvent;
                        btEventInfo().scriptReload = 1;
                        ResetStatusInfo();
                        w.dunPaused = 1;
                        EdFadeInit();
                        EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                        btEventInfo().fadeBetween = 0;
                        n4 = 550;
                        n5 = 1;
                    }
                    if (CUserStatus_CheckLife(w.dunStatus))
                    {
                        eventFlag2 = CMonstorUnit_CheckEventFlag2(w.nowMonstorUnit);
                        if (eventFlag2 != -1)
                        {
                            btEventInfo().nextEvent = eventFlag2;
                            btEventInfo().scriptReload = 0;
                            btActStatus().attackProtect = 0;
                            n4 = 400;
                            n5 = 1;
                        }
                    }
                    if (CUserStatus_CheckLife(w.dunStatus) && CMonstorUnit_GetMonstorNum(w.nowMonstorUnit) <= 0)
                    {
                        clearEvent = btEventInfo().clearEvent;
                        if (clearEvent != -1)
                        {
                            btEventInfo().nextEvent = clearEvent;
                            btEventInfo().scriptReload = btEventInfo().clearReload;
                            btEventInfo().clearEvent = -1;
                            btEventInfo().clearReload = 0;
                            btActStatus().attackProtect = 0;
                            printf(int(0x1dc2f10));
                            n4 = 400;
                            n5 = 1;
                        }
                    }
                    if (CUserStatus_CheckLife(w.dunStatus))
                    {
                        checkEvent = CStealItem_checkEvent(0x1ea8300);
                        if (checkEvent != -1)
                        {
                            BtGetAttach_Init(w.dunNumber, checkEvent);
                            dngMessMan().holdFrames = 120;
                            SndSePlay(223, -1, 0);
                        }
                    }
                    if (CUserStatus_CheckLife(w.dunStatus) <= 0 && !btActStatus().attackGuard)
                    {
                        dunStatus8 = Pointer<CDngStatusData>(w.dunStatus);
                        dunStatus8->hp[int8_t(dunStatus8->chara)] = 0;
                        w.dunTimer = 360;
                        w.dunTimer2 = 60;
                        LockOffTargte();
                        n4 = 200;
                        n5 = 1;
                    }
                    btCheckDamageProc = BtCheckDamageProc();
                    if (btCheckDamageProc)
                        n5 = 1;
                    if (CGamePad_Down(0x1cbc540, 2) || CGamePad_Down(0x1cbc540, 4) || CGamePad_Down(0x1cbc540, w.dunMenuButton) || n5)
                    {
                        w.dunWeaponFlag = 0;
                        CCameraFollow_FollowOn(w.dunCamera);
                        CCameraFollow_SetHeight(w.dunCamera, asFloat(w.dunCamDistance));
                        CCamera_SetSpeed(w.dunCamera, 1.0f);
                        dunCamera2 = Pointer<decomp::CCamera>(w.dunCamera);
                        callAt<void>(Pointer<CCameraVtbl>(dunCamera2->vtable)->step, int(dunCamera2.address), 1, Float(1.0f));
                        CCamera_SetSpeed(w.dunCamera, 8.0f);
                        CObject_GetRotation2(0x1ea1d20, frame + 0x6d0);
                        Member(MoveCharaFrame, objectTurn.y, frame + 0x6d4) = w.dunEyeYaw;
                        CCharacter_SetRotation(0x1ea1d20, frame + 0x6d0);
                        btActStatus().charaOn = 1;
                        w.dunEyeCameraOn = 0;
                        w.dunFloorKeep = *Pointer<uint32_t>(2766000);
                        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1)
                            EquipReAttach(w.dunPlayerChara, 0);
                        dunRubyShot2 = w.dunRubyShot;
                        if (dunRubyShot2 != -1 && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 3)
                        {
                            CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot2);
                            w.dunRubyShot = -1;
                        }
                        if (!btCheckDamageProc)
                        {
                            btActStatus().effectState = 0;
                            btActStatus().motion = 0;
                            btActStatus().attackRunning = 0;
                        }
                        w.dunMode = n4;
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
                if (CGamePad_Down(0x1cbc540, w.dunActionButton | w.dunMenuButton))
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
                if (CDispCtrl_GetRate(0x1dc4bd0) >= 128.0f)
                {
                    dunNumber = w.dunNumber;
                    if (uint32_t(dunNumber) < 7)
                    {
                        jumpTable();
                        switch (dunNumber)
                        {
                        case 0:
                            n11 = 0;
                            break;
                        case 1:
                            n11 = 1;
                            break;
                        case 2:
                            n11 = 19;
                            break;
                        case 3:
                            n11 = 42;
                            break;
                        case 4:
                            n11 = 23;
                            break;
                        case 5:
                            n11 = 38;
                            break;
                        default:
                            n11 = 60;
                            break;
                        }
                    }
                    MapJump(n11, -1);
                    w.dunExitFloor = 2;
                }
            }
            else if (dunMode == 175)
            {
                CDispCtrl_FadeInit(0x1dc4bd0, 0.0f);
                CDispCtrl_FadeOutStart(0x1dc4bd0, 8.0f);
                autoCamTrial();
                w.dunMode++;
            }
            else if (dunMode == 171)
            {
                if (BtEscape_Loop())
                {
                    CDispCtrl_FadeInit(0x1dc4bd0, 128.0f);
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
                if (CDispCtrl_GetRate(0x1dc4bd0) >= 128.0f)
                {
                    MapJump(800, -1);
                    w.dunExitFloor = 1;
                }
            }
            else if (dunMode == 151)
            {
                CDispCtrl_FadeInit(0x1dc4bd0, 0.0f);
                CDispCtrl_FadeOutStart(0x1dc4bd0, 8.0f);
                autoCamTrial();
                w.dunMode++;
            }
            else if (dunMode == 155)
            {
                if (CGamePad_Down(0x1cbc540, 2048))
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
                btUraDungeon = w.btUraDungeon;
                nowMonstorUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit);
                nowMonstorUnit->baseModelCount = 0;
                nowMonstorUnit->currentUnit = 0;
                for (i6 = 0; turn(i6 < 16); i6++)
                    nowMonstorUnit->allocs[i6] = (i6 << 4) + 0x1f066e0;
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
                btUraDungeon2 = w.btUraDungeon;
                nowMonstorUnit2 = Pointer<CMonstorUnit>(w.nowMonstorUnit);
                nowMonstorUnit2->baseModelCount = 0;
                nowMonstorUnit2->currentUnit = 0;
                for (i7 = 0; turn(i7 < 16); i7++)
                    nowMonstorUnit2->allocs[i7] = (i7 << 4) + 0x1f066e0;
                nowMonstorUnit2->pendingEvent = -1;
                CMonstorUnit_CleanViewMonstor(nowMonstorUnit2, btUraDungeon2);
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
                debugInfomationIF = DebugInfomationIF();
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
                                                CGamePad_AutoRepeatOff(0x1cbc540);
                                                w.dunPaused = 0;
                                                w.dunHudFlag3 = 0;
                                                w.dunHudFlag4 = 0;
                                                w.dunMode++;
                                            }
                                        }
                                        else
                                        {
                                            CGamePad_AutoRepeatOff(0x1cbc540);
                                            w.dunPaused = 0;
                                            w.dunHudFlag3 = 0;
                                            w.dunHudFlag4 = 0;
                                            w.dunMode = 227;
                                        }
                                    }
                                    else
                                    {
                                        CGamePad_AutoRepeatOff(0x1cbc540);
                                        w.dunPaused = 0;
                                        w.dunHudFlag3 = 0;
                                        w.dunHudFlag4 = 0;
                                        w.dunMode = 228;
                                    }
                                }
                                else
                                {
                                    CGamePad_AutoRepeatOff(0x1cbc540);
                                    w.dunPaused = 0;
                                    w.dunHudFlag3 = 0;
                                    w.dunHudFlag4 = 0;
                                    w.dunMode = 0;
                                }
                            }
                            else
                            {
                                CGamePad_AutoRepeatOff(0x1cbc540);
                                w.dunPaused = 0;
                                w.dunHudFlag3 = 0;
                                w.dunHudFlag4 = 0;
                                w.dunMapCalc = w.debugStatus.setting40;
                                w.dunMode = 0;
                            }
                        }
                        else
                        {
                            CGamePad_AutoRepeatOff(0x1cbc540);
                            for (i8 = 0; turn(i8 < 8); i8++)
                            {
                                atlaNo = Member(DngAtlaBall, atlaNo, uint32_t((i8 << 5) + w.nowDngMap + 48272));
                                if (atlaNo != -1)
                                {
                                    dunStatus9 = Pointer<CDngStatusData>(w.dunStatus);
                                    dunNumber2 = w.dunNumber;
                                    n12 = dunNumber2 * 15;
                                    getAtraToSaveData(Pointer<AtlaKind>(atlaNo * 12 + (n12 * 80 + dunStatus9.address) + 8312)->id, atlaNo, w.saveDataPtr, dunNumber2, int8_t(dunStatus9->floor));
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
                        CGamePad_AutoRepeatOff(0x1cbc540);
                        w.dunPaused = 0;
                        w.dunHudFlag3 = 0;
                        w.dunHudFlag4 = 0;
                        w.dunMode++;
                    }
                }
                else
                {
                    CGamePad_AutoRepeatOff(0x1cbc540);
                    setting44 = w.debugStatus.setting44;
                    if (uint32_t(setting44) < 6)
                    {
                        jumpTable();
                        switch (setting44)
                        {
                        case 0:
                            dunStatus10 = Pointer<CDngStatusData>(w.dunStatus);
                            dunStatus10->statusErrors[int8_t(dunStatus10->chara)] = 0;
                            dunStatus11 = Pointer<CDngStatusData>(w.dunStatus);
                            dunStatus11->statusTimers[int8_t(dunStatus11->chara)] = 0;
                            break;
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
                CGamePad_SetAutoRepeat(0x1cbc540, 61455, 20, 3);
                w.dunMode++;
            }
            else if (dunMode == 160)
            {
                btUraDungeon3 = w.btUraDungeon;
                nowMonstorUnit3 = Pointer<CMonstorUnit>(w.nowMonstorUnit);
                nowMonstorUnit3->baseModelCount = 0;
                nowMonstorUnit3->currentUnit = 0;
                for (i9 = 0; turn(i9 < 16); i9++)
                    nowMonstorUnit3->allocs[i9] = (i9 << 4) + 0x1f066e0;
                nowMonstorUnit3->pendingEvent = -1;
                CMonstorUnit_CleanViewMonstor(nowMonstorUnit3, btUraDungeon3);
                BtSetEventExtendTable();
                if (!w.btUraDungeon)
                {
                    w.btUraDungeon = 1;
                    w.nowDngMap = 0x1dd56f0;
                    w.dunEventMan = 0x1df5eb0;
                    CDungeonMap_RsetMimicEvent(w.nowDngMap);
                    w.dunRandomItem = 0x1ea7ce0;
                    CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
                    btUraDungeon4 = w.btUraDungeon;
                    nowMonstorUnit4 = Pointer<CMonstorUnit>(w.nowMonstorUnit);
                    nowMonstorUnit4->baseModelCount = 0;
                    nowMonstorUnit4->currentUnit = 0;
                    for (i10 = 0; turn(i10 < 16); i10++)
                        nowMonstorUnit4->allocs[i10] = (i10 << 4) + 0x1f066e0;
                    nowMonstorUnit4->pendingEvent = -1;
                    CMonstorUnit_CleanViewMonstor(nowMonstorUnit4, btUraDungeon4);
                    BtSetEventExtendTable();
                    BtLoadMonstor(1);
                    CMonstorUnit_ArrangementPos(w.nowMonstorUnit, 0x1dd56f0, 8, -1, 0);
                    nowDngMap2 = Pointer<DngMap>(w.nowDngMap);
                    CDungeonMap_DrawMapCalc(nowDngMap2, nowDngMap2->mapNumber);
                    w.dunMapCalc = 1;
                }
                else
                {
                    w.btUraDungeon = 0;
                    w.nowDngMap = 0x1dc4be0;
                    w.dunEventMan = 0x1df36b0;
                    w.nowMonstorUnit = 0x1df87d0;
                    CDungeonMap_RsetMimicEvent(w.nowDngMap);
                    w.dunRandomItem = 0x1ea76c0;
                    CMonstorUnit_CleanViewMonstor(0x1df87d0, w.btUraDungeon);
                    btUraDungeon5 = w.btUraDungeon;
                    mainMonstorUnit().baseModelCount = 0;
                    mainMonstorUnit().currentUnit = 0;
                    for (i11 = 0; turn(i11 < 16); i11++)
                        Element(CMonstorUnit, allocs, uint32_t((i11 << 2) + 0x1df87d0)) = (i11 << 4) + 0x1f066e0;
                    mainMonstorUnit().pendingEvent = -1;
                    CMonstorUnit_CleanViewMonstor(0x1df87d0, btUraDungeon5);
                    BtSetEventExtendTable();
                    BtLoadMonstor(0);
                    CMonstorUnit_ArrangementPos(0x1df87d0, 0x1dc4be0, 15, -1, 0);
                    nowDngMap3 = Pointer<DngMap>(w.nowDngMap);
                    CDungeonMap_DrawMapCalc(nowDngMap3, nowDngMap3->mapNumber);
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
                    printf(int(0x1dc2f78));
                    if (edEventInfo().result == 8)
                        w.dunExitFloor = 1;
                }
                SetBattleStyle(w.dunNumber, 1);
                request = btEventInfo().request;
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
                        if (Pointer<CDngStatusData>(w.dunStatus)->limitZone != 0xffffffff)
                        {
                            CDngMessageMan_LimmitZone(0x1ea7690);
                            SndSPSePlay(27, -1);
                        }
                        if (CUserStatus_CheckLife(w.dunStatus) <= 0)
                        {
                            dunStatus12 = Pointer<CDngStatusData>(w.dunStatus);
                            dunStatus12->hp[int8_t(dunStatus12->chara)] = 1;
                        }
                        w.dunFloorTitle = 1;
                        w.dunMiniMapStatus = 0;
                        w.dunMiniMapSaved = 0;
                        w.dunFloorTitleStep = -96;
                        w.dunFloorTitleFrame = 0;
                        w.dunMode = 0;
                        printf(int(0x1dc2f88));
                        break;
                    case 5:
                        btEventInfo().request = 0;
                        BtSystemScriptAfter();
                        btEventInfo().nextEvent = btEventInfo().requestEvent;
                        w.dunMode = 400;
                        break;
                    default:
                        btEventInfo().request = 0;
                        DngEscapeMsgInit(0x1eb7be0, 0x1eb6420, 0);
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
                charaMain().motionOverride = Float(-1.0f).bits;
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
                    printf(int(0x1dc2f40));
                    btCashBuffer().base = btScriptWorkBuffer().base;
                    btCashBuffer().size = 100000;
                    btCashBuffer().used = 0;
                }
                if (btEventInfo().scriptReload)
                {
                    printf(int(0x1dc2f60));
                    CTextureManager_DeleteTextureBlock(0x1c75870, 42);
                    CTextureManager_DeleteTextureBlock(0x1c75870, 38);
                    CTextureManager_CleanUpBuffer(0x1c75870);
                    CTextureManager_CleanUpTextureList(0x1c75870);
                    dunMonsterData = w.dunMonsterData;
                    for (i12 = 0; turn(i12 < 5); i12++)
                        CSHOT_EFFECT_Initialize(dunMonsterData + i12 * 41312);
                    CMonstorUnit_CleanViewMonstor(0x1df87d0, w.btUraDungeon);
                    monstorModelBuffer().used = 0;
                    btCashBuffer().base = monstorModelBuffer().base;
                    btCashBuffer().size = monstorModelBuffer().size + 35000;
                    btCashBuffer().used = 0;
                    w.readBuffer = w.dunDataBuffer + 560000;
                }
                if (!BtSystemScriptRun(btEventInfo().runEvent, 0x1f06850))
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
                        else if (CGamePad_Down(0x1cbc540, 2048))
                        {
                            printf(int(0x1dc2ef8), 2048);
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
                            cos4 = cos(fptodp(angleH));
                            dpmul4 = dpmul(fptodp(f), cos4);
                            dptofp2 = dptofp(dpadd(dpmul4, fptodp(lYf * sinf(angleH))));
                            f5 = dptofp2;
                            btActStatus().moveX = dptofp2.bits;
                            cos5 = cos(fptodp(angleH));
                            dpmul5 = dpmul(fptodp(lYf), cos5);
                            dptofp3 = dptofp(dpsub(dpmul5, fptodp(f * sinf(angleH))));
                            f6 = dptofp3;
                            btActStatus().moveZ = dptofp3.bits;
                            if (StatusErrCheck(64))
                            {
                                f5 /= 2.0f;
                                f6 /= 2.0f;
                            }
                            btActStatus().frozen = 0;
                            if (StatusErrCheck(4))
                            {
                                f = 0.0f;
                                f5 = 0.0f;
                                lYf = 0.0f;
                                f6 = 0.0f;
                                btActStatus().frozen = 1;
                            }
                            velo().velX = f5.bits;
                            velo().velZ = f6.bits;
                            cos6 = cos(fptodp(angleH));
                            dpmul6 = dpmul(fptodp(rXf), cos6);
                            velo2().x = dptofp(dpadd(dpmul6, fptodp(rYf * sinf(angleH)))).bits;
                            cos7 = cos(fptodp(angleH));
                            dpmul7 = dpmul(fptodp(rYf), cos7);
                            velo2().z = dptofp(dpsub(dpmul7, fptodp(rXf * sinf(angleH)))).bits;
                            distVector = DistVector(0x1dc2550);
                            w.dunMoveDist = distVector.bits;
                            btActStatus().moveDist = distVector.bits;
                            w.dunMoveDist2 = DistVector(0x1dc2550).bits;
                            btActStatus().word60 = 0;
                            if (w.dunTarget)
                            {
                                velo().velX = f5.bits;
                                velo().velZ = f6.bits;
                                if (int(btActStatus().camFastFrames) > 0)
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
                                    w.dunMoveScale = *Pointer<uint32_t>(0x2a1c18);
                                dunMoveScale = asFloat(w.dunMoveScale);
                                velo().velX = (f5 * dunMoveScale).bits;
                                velo().velZ = (f6 * dunMoveScale).bits;
                            }
                            if (asFloat(w.dunMoveDist) <= asFloat(*Pointer<uint32_t>(0x2a1c04)))
                                Pointer<CDngStatusData>(w.dunStatus)->word8B08 = 1;
                            else
                                Pointer<CDngStatusData>(w.dunStatus)->word8B08 = 0;
                            dunStatus13 = Pointer<CDngStatusData>(w.dunStatus);
                            n13 = dunStatus13.address + 17180;
                            if (dunStatus13->stockFull)
                            {
                                Member(CDngStatusData, stockFull, uint32_t(n13)) = 0;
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
                                if (CGamePad_Down(0x1cbc540, 16))
                                {
                                    n14 = 0;
                                    if (0.0f == f5 && 0.0f == f6 && !btActStatus().attackRunning)
                                        n14 = 1;
                                    dunStatus14 = Pointer<CDngStatusData>(w.dunStatus);
                                    if (int16_t(dunStatus14->hp[int8_t(dunStatus14->chara)]) <= 0)
                                        n14 = 0;
                                    if (btActStatus().frozen)
                                        n14 = 1;
                                    if (n14)
                                    {
                                        dunStatus14->stockFull = 0;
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
                                if ((0.0f != f5 || 0.0f != f6) && (!btActStatus().attackRunning || int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5))
                                {
                                    atan2f2 = atan2f(f5, f6);
                                    unitRotation2 = unitRotation(w.dunMainChara, atan2f2);
                                    CFrame_SetRotation(w.dunMainChara, 0.0f, unitRotation2, 0.0f);
                                }
                                Pointer<MotionInfo>(charaMain().keyData)->step = *Pointer<uint32_t>(0x2a1bd0);
                                btActStatus().motion = keyCtrl(f, lYf, charaMain().keyData);
                                dunStatus15 = Pointer<CDngStatusData>(w.dunStatus);
                                n15 = dunStatus15.address + 4;
                                if (int16_t(dunStatus15->hp[int8_t(dunStatus15->chara)]) <= 0)
                                    btActStatus().motion = 23;
                                if (btActStatus().hitRecover)
                                {
                                    if (asFloat(w.dunMoveDist) >= asFloat(*Pointer<uint32_t>(0x2a1bcc)) && !Member(CDngStatusData, chara, uint32_t(n15)))
                                        btActStatus().motion = 29;
                                    btActStatus().hitRecover--;
                                }
                                attackGuard = btActStatus().attackGuard;
                                if (attackGuard > 0)
                                    btActStatus().attackGuard = attackGuard - 1;
                                if (CGamePad_Down(0x1cbc540, 256) && int8_t(Pointer<CDngStatusData>(w.dunStatus)->partySize) >= 2 && !btActStatus().attackRunning)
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
                                    w.dunShownChara = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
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
                                    sceVu0CopyVector(frame + 0x130, w.dunMainChara + 544);
                                    if (int(w.dunMoveStatic[0]) >= 5)
                                    {
                                        CDungeonMap_checkMask.from(0x1db159c)(w.nowDngMap, asFloat(Pointer<FVector>(frame + 0x130)->x), asFloat(Member(FVector, z, frame + 0x138)));
                                        w.dunMoveStatic[0] = 0;
                                    }
                                    w.dunMoveStatic[0]++;
                                    if (!btActStatus().attackRunning)
                                    {
                                        if (CGamePad_Down(0x1cbc540, 32768))
                                        {
                                            SndSePlay(0, -1, 0);
                                            dunItemSlot = w.dunItemSlot;
                                            if (dunItemSlot < 2)
                                                w.dunItemSlot = 3;
                                            else
                                                w.dunItemSlot = dunItemSlot - 1;
                                            activeItem().selectedSlot = w.dunItemSlot;
                                        }
                                        if (CGamePad_Down(0x1cbc540, 8192))
                                        {
                                            SndSePlay(0, -1, 0);
                                            dunItemSlot2 = w.dunItemSlot;
                                            if (dunItemSlot2 >= 3)
                                                w.dunItemSlot = 1;
                                            else
                                                w.dunItemSlot = dunItemSlot2 + 1;
                                            activeItem().selectedSlot = w.dunItemSlot;
                                        }
                                    }
                                    if (CGamePad_Down(0x1cbc540, w.dunMenuButton))
                                    {
                                        dunLockOnIndex = w.dunLockOnIndex;
                                        if (dunLockOnIndex == -1)
                                        {
                                            CFrame_GetLWMatrix(w.dunMainChara, frame + 0x140);
                                            fptodp2 = fptodp(atan2f(asFloat(Member(FMatrix, m20, frame + 0x160)), asFloat(Member(FMatrix, m22, frame + 0x168))));
                                            dptofp4 = dptofp(dpsub(fptodp2, *Pointer<uint64_t>(0x2a1808)));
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
                                    if (CGamePad_Down(0x1cbc540, 4) && !btActStatus().frozen && w.dunTarget)
                                    {
                                        dunCursorTarget = w.dunCursorTarget;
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
                                    if (SetBattleStyle(w.dunNumber, 0) <= 60.0f && 0.0f == f5 && 0.0f == f6)
                                        btActStatus().motion = 18;
                                    if (w.dunTarget)
                                    {
                                        monsterModel = Pointer<MonsterModel>(w.nowMonstorUnit + w.dunLockOnIndex * 13584 + 0x1fcd0);
                                        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x180));
                                        n16 = frame + 0xb8;
                                        n17 = frame + 0x188;
                                        atan2f(asFloat(Pointer<FVector>(frame + 0xb0)->x) - asFloat(Pointer<FVector>(frame + 0x180)->x), asFloat(Member(FVector, z, uint32_t(n16))) - asFloat(Member(FVector, z, uint32_t(n17))));
                                        atan2f3 = atan2f(asFloat(Pointer<FVector>(frame + 0x180)->x) - asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, z, uint32_t(n17))) - asFloat(Member(FVector, z, uint32_t(n16))));
                                        if (asFloat(btActStatus().moveDist) <= 0.0f)
                                        {
                                            unitRotation3 = unitRotation(w.dunMainChara, atan2f3);
                                            CFrame_SetRotation(w.dunMainChara, 0.0f, unitRotation3, 0.0f);
                                        }
                                        else
                                            CFrame_SetRotation(w.dunMainChara, 0.0f, atan2f3, 0.0f);
                                        if (!btActStatus().attackRunning)
                                        {
                                            btActStatus().motion = 18;
                                            Member(MotionInfo, step, uint32_t(charaMain().keyData + 296)) = *Pointer<uint32_t>(0x2a1c50);
                                            f7 = atan2f3 - atan2f(f5, f6);
                                            if (f7 < asFloat(*Pointer<uint32_t>(0x2a1c54)))
                                                f7 += asFloat(*Pointer<uint32_t>(0x2a1c58));
                                            if (f7 > asFloat(*Pointer<uint32_t>(0x2a1c34)))
                                                f7 -= asFloat(*Pointer<uint32_t>(0x2a1c58));
                                            n18 = 18;
                                            if (f7 > asFloat(*Pointer<uint32_t>(0x2a1c5c)) && f7 < asFloat(*Pointer<uint32_t>(0x2a1af8)))
                                                n18 = 21;
                                            if (f7 < asFloat(*Pointer<uint32_t>(0x2a1c60)) || f7 > asFloat(*Pointer<uint32_t>(0x2a1c64)))
                                                n18 = 22;
                                            if (f7 > asFloat(*Pointer<uint32_t>(0x2a1af8)) && f7 < asFloat(*Pointer<uint32_t>(0x2a1c64)))
                                                n18 = 19;
                                            if (f7 < asFloat(*Pointer<uint32_t>(0x2a1c5c)) && f7 > asFloat(*Pointer<uint32_t>(0x2a1c60)))
                                                n18 = 20;
                                            if (asFloat(btActStatus().moveDist) > 0.0f)
                                            {
                                                btActStatus().motion = n18;
                                                f8 = asFloat(*Pointer<uint32_t>(0x2a1c50)) + asFloat(btActStatus().moveDist);
                                                if (f8 >= 1.0f)
                                                    f8 = 1.0f;
                                                Pointer<MotionInfo>((n18 << 4) + charaMain().keyData)->step = f8.bits;
                                            }
                                        }
                                    }
                                    if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1 && btActStatus().attackKind == 12 && (0.0f != f5 || 0.0f != f6))
                                    {
                                        atan2f4 = atan2f(f5, f6);
                                        unitRotation4 = unitRotation(w.dunMainChara, atan2f4);
                                        CFrame_SetRotation(w.dunMainChara, 0.0f, unitRotation4, 0.0f);
                                    }
                                    if (CGamePad_On(0x1cbc540, 8) && w.dunTarget && !btActStatus().frozen && !btActStatus().inHealZone && !btActStatus().attackRunning)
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
                                            f9 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[8].endFrame));
                                            motionFrame3 = asFloat(charaMain().motionFrame);
                                            if (motionFrame3 >= f9 - 1.0f && motionFrame3 < f9)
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
                                            if (!CGamePad_On(0x1cbc540, 8))
                                            {
                                                btActStatus().attackKind = 10;
                                                btActStatus().motion = 10;
                                                w.dunBattleTold = 1;
                                            }
                                        }
                                        if (btActStatus().attackKind == 10)
                                        {
                                            btActStatus().motion = 10;
                                            f10 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[10].endFrame));
                                            motionFrame4 = asFloat(charaMain().motionFrame);
                                            if (motionFrame4 >= f10 - 1.5f && motionFrame4 < f10)
                                                btActStatus().attackRunning = 0;
                                        }
                                    }
                                    pendingEvent2 = Pointer<CMonstorUnit>(w.nowMonstorUnit)->pendingEvent;
                                    if (pendingEvent2 != -1)
                                    {
                                        btEventInfo().nextEvent = pendingEvent2;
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
                                            eventFlag22 = CMonstorUnit_CheckEventFlag2(w.nowMonstorUnit);
                                            if (eventFlag22 != -1)
                                            {
                                                btEventInfo().nextEvent = eventFlag22;
                                                btEventInfo().scriptReload = 0;
                                                w.dunMode = 400;
                                                goto L2;
                                            }
                                        }
                                        if (CUserStatus_CheckLife(w.dunStatus) && !btActStatus().attackRunning && CMonstorUnit_GetMonstorNum(w.nowMonstorUnit) <= 0)
                                        {
                                            clearEvent2 = btEventInfo().clearEvent;
                                            if (clearEvent2 != -1)
                                            {
                                                btEventInfo().nextEvent = clearEvent2;
                                                btEventInfo().scriptReload = btEventInfo().clearReload;
                                                btEventInfo().clearEvent = -1;
                                                btEventInfo().clearReload = 0;
                                                printf(int(0x1dc2f10));
                                                w.dunMode = 400;
                                                goto L2;
                                            }
                                        }
                                        distTrapCircle = CDungeonMap_DistTrapCircle(w.nowDngMap);
                                        if (distTrapCircle)
                                        {
                                            SetSystemMes(Run_TrapCircle(distTrapCircle) + 300, 150, 8, 0, 0, 0);
                                            dngMessMan().holdFrames = 150;
                                        }
                                        if (CUserStatus_CheckLife(w.dunStatus))
                                        {
                                            checkErr = CRandomItem_checkErr(w.dunRandomItem);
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
                                            checkEvent2 = CRandomItem_checkEvent(w.dunRandomItem);
                                            if (checkEvent2 != -1)
                                            {
                                                n19 = checkEvent2 - 195;
                                                if (uint32_t(n19) < 12)
                                                {
                                                    jumpTable();
                                                    switch (n19)
                                                    {
                                                    case 2:
                                                    case 4:
                                                    case 5:
                                                        break;
                                                    default:
                                                        CDngStatusData_GetItem(w.dunStatus, checkEvent2, 0);
                                                        BtGetGateKey_Init(checkEvent2);
                                                        w.dunMode = 510;
                                                        goto L4;
                                                    }
                                                }
                                                BtGetAttach_Init(w.dunNumber, checkEvent2);
                                                dngMessMan().holdFrames = 120;
                                                SndSePlay(223, -1, 0);
                                                autoCamTrial();
                                            }
                                        }
                                    L4:
                                        if (CUserStatus_CheckLife(w.dunStatus))
                                        {
                                            checkEvent3 = CStealItem_checkEvent(0x1ea8300);
                                            if (checkEvent3 != -1)
                                            {
                                                BtGetAttach_Init(w.dunNumber, checkEvent3);
                                                dngMessMan().holdFrames = 120;
                                                SndSePlay(223, -1, 0);
                                                autoCamTrial();
                                            }
                                        }
                                        if (btActStatus().padOn && !btActStatus().frozen)
                                        {
                                            dataSlotPos2 = Pointer<CDungeonEventData>(CDungeonEventMan_SearchDataSlotPos2(w.dunEventMan, frame + 0xb0));
                                            if (dataSlotPos2 && Pointer<CDungeonEvent>(dataSlotPos2->event)->hitKind != 0xffffffff && dataSlotPos2->word3C == int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara))
                                                dataSlotPos2 = nullptr;
                                            btEventInfo().nextEvent = -1;
                                            if (dataSlotPos2)
                                            {
                                                word202 = Pointer<CDungeonEvent>(dataSlotPos2->event)->word20;
                                                if (word202 != -1)
                                                {
                                                    btEventInfo().nextEvent = word202;
                                                    btEventInfo().scriptReload = Pointer<CDungeonEvent>(dataSlotPos2->event)->word38;
                                                    btEventInfo().eventStarted = 1;
                                                    btEventInfo().actionMode = 0;
                                                    sceVu0CopyVector(frame + 0x190, dataSlotPos2.address + 16);
                                                    sceVu0CopyVector(frame + 0x1a0, dataSlotPos2.address + 32);
                                                    sceVu0CopyVector(0x1d56740, frame + 0x190);
                                                    sceVu0CopyVector(0x1d56750, frame + 0x1a0);
                                                }
                                            }
                                            if (btEventInfo().nextEvent != 0xffffffff)
                                            {
                                                if (Pointer<CDungeonEvent>(dataSlotPos2->event)->hitKind != 0xffffffff && CGamePad_Down(0x1cbc540, w.dunActionButton))
                                                {
                                                    chara4 = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
                                                    if (chara4 == Pointer<CDungeonEvent>(dataSlotPos2->event)->hitKind)
                                                        dataSlotPos2->word3C = chara4;
                                                    w.dunMode = 400;
                                                    btEventInfo().actionMode = 0;
                                                    btEventInfo().charaHelp = 1;
                                                }
                                                if (Pointer<CDungeonEvent>(dataSlotPos2->event)->word24)
                                                {
                                                    EdFadeInit();
                                                    EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                                                    btEventInfo().eventStarted = 0;
                                                    w.dunMode = 500;
                                                    goto L2;
                                                }
                                                if (dataSlotPos2->word30 && CGamePad_Down(0x1cbc540, 128))
                                                {
                                                    w.dunMode = 400;
                                                    btEventInfo().actionMode = 2;
                                                    goto L2;
                                                }
                                                if (CGamePad_Down(0x1cbc540, w.dunActionButton))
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
                                            btActStatus().gauge = Float(100.0f).bits;
                                            btActStatus().ozumondPending = 0;
                                            ResetMovePower();
                                        }
                                        if (CGamePad_Down(0x1cbc540, w.dunActionButton | 128) && !btActStatus().frozen && btActStatus().inHealZone)
                                        {
                                            SetSystemMes(71, 90, 8, 0, 0, 0);
                                            dngMessMan().holdFrames = 90;
                                            autoCamTrial();
                                            btActStatus().attackRunning = 0;
                                            btActStatus().effectState = 0;
                                            btActStatus().jumping = 0;
                                            btActStatus().attackProtect = 0;
                                            btActStatus().padOn = 1;
                                            btActStatus().gauge = Float(100.0f).bits;
                                            btActStatus().ozumondPending = 0;
                                            ResetMovePower();
                                        }
                                        else if (CGamePad_Down(0x1cbc540, w.dunActionButton) && int16_t(btActStatus().floorAttrA) == 10 && !btActStatus().frozen && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5)
                                        {
                                            SetSystemMes(80, 90, 8, 0, 0, 0);
                                            dngMessMan().holdFrames = 90;
                                            autoCamTrial();
                                        }
                                        else
                                        {
                                            w.dunTrapIndex = -1;
                                            activeIvent = CDungeonMap_GetActiveIvent(w.nowDngMap, w.dunMainChara);
                                            w.btBoxIndex = activeIvent;
                                            if (activeIvent != -1 && btActStatus().padOn && !btActStatus().frozen)
                                            {
                                                btBoxIndex = w.btBoxIndex;
                                                w.dunLockOn = Member(DngEvent, kind, uint32_t(btBoxIndex * 80 + w.nowDngMap + 36184));
                                                btEventInfo().eventStarted = 1;
                                                w.dunLockOn2 = 1;
                                            }
                                            else
                                            {
                                                w.btBoxIndex = -1;
                                                w.dunLockOn = -1;
                                                w.dunLockOn2 = 0;
                                            }
                                            if (CGamePad_Down(0x1cbc540, w.dunActionButton) && !btActStatus().frozen && !btActStatus().bombWait)
                                            {
                                                btBoxIndex2 = w.btBoxIndex;
                                                if (btBoxIndex2 != -1 && !btActStatus().hitRecover)
                                                {
                                                    n20 = 0;
                                                    nowDngMap4 = w.nowDngMap;
                                                    n21 = btBoxIndex2 * 80 + nowDngMap4;
                                                    kind = Member(DngEvent, kind, uint32_t(n21 + 36184));
                                                    if (kind == 8)
                                                    {
                                                        n22 = Member(DngEvent, index, uint32_t(n21 + 36216)) << 6;
                                                        unit = Member(DngTreasureBox, unit, uint32_t(n22 + nowDngMap4 + 46720));
                                                        nowMonstorUnit5 = w.nowMonstorUnit;
                                                        if (unit >= 0 && unit < 17)
                                                        {
                                                            n23 = unit * 5;
                                                            Member(MonsterSlot, mimicState, uint32_t(n23 * 80 + nowMonstorUnit5 + 0x1e4a4)) = 1;
                                                        }
                                                        Pointer<DngTreasureBox>(n22 + w.nowDngMap + 46688)->used = 0;
                                                        btBoxIndex3 = w.btBoxIndex;
                                                        Member(DngEvent, kind, uint32_t(btBoxIndex3 * 80 + w.nowDngMap + 36184)) = -1;
                                                        n20 = 1;
                                                    }
                                                    else if (kind != 3)
                                                    {
                                                        if (kind == 2)
                                                        {
                                                            btActStatus().motion = 0;
                                                            index = Member(DngEvent, index, uint32_t(n21 + 36216));
                                                            n24 = (index << 6) + nowDngMap4;
                                                            if (!Member(DngTreasureBox, type, uint32_t(n24 + 46728)))
                                                            {
                                                                itemTrap = Member(DngTreasureBox, itemTrap, uint32_t(n24 + 46736));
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
                                                                        n20 = 1;
                                                                        goto L5;
                                                                    }
                                                                    *Pointer<Quad>(frame + 0x1c0) = *Pointer<Quad>(0x1dc2780);
                                                                    sceVu0CopyVector(frame + 0x1b0, n21 + 36192);
                                                                    sceVu0CopyVector(0x1d56740, frame + 0x1b0);
                                                                    sceVu0CopyVector(0x1d56750, frame + 0x1c0);
                                                                    btBoxIndex4 = w.btBoxIndex;
                                                                    Member(DngEvent, kind, uint32_t(btBoxIndex4 * 80 + w.nowDngMap + 36184)) = -1;
                                                                    btEventInfo().nextEvent = 16;
                                                                    btEventInfo().scriptReload = 0;
                                                                    btEventInfo().itemTrapBox = index;
                                                                    btEventInfo().actionMode = 1;
                                                                    w.dunMode = 400;
                                                                    ResetMovePower();
                                                                    n20 = 1;
                                                                    goto L5;
                                                                }
                                                                w.dunMode = 120;
                                                                n20 = 1;
                                                            }
                                                            else
                                                            {
                                                                n20 = 1;
                                                                w.dunMode = 130;
                                                            }
                                                            SndSePlay(1, -1, 0);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        btActStatus().motion = 0;
                                                        if (Member(DngAtlaBall, active, uint32_t((Member(DngEvent, index, uint32_t(n21 + 36216)) << 5) + nowDngMap4 + 48276)))
                                                        {
                                                            chara5 = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
                                                            if (!chara5)
                                                            {
                                                                w.dunMode = 140;
                                                                n20 = 1;
                                                                SndSePlay(1, -1, 0);
                                                            }
                                                            else
                                                            {
                                                                NotGetAtraMes(int8_t(chara5), 90);
                                                                dngMessMan().holdFrames = 90;
                                                            }
                                                        }
                                                    }
                                                L5:
                                                    if (n20)
                                                        goto L2;
                                                }
                                                else
                                                {
                                                    chara6 = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
                                                    if (uint32_t(chara6) < 6)
                                                    {
                                                        jumpTable();
                                                        switch (chara6)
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
                                                chara7 = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
                                                if (uint32_t(chara7) < 6)
                                                {
                                                    jumpTable();
                                                    switch (chara7)
                                                    {
                                                    case 0:
                                                        ToanKey_Play();
                                                        break;
                                                    case 1:
                                                        BattleActionPlay_Jinn(0x1ea1d20, 0);
                                                        break;
                                                    case 2:
                                                        GoroKey_Play();
                                                        break;
                                                    case 3:
                                                        BattleActionPlay_Ruby(0x1ea1d20, 0);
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
                                            if (CGamePad_On(0x1cbc540, 128) && !btActStatus().frozen && !w.dunTarget)
                                            {
                                                if (!w.debugStatus.setting14)
                                                    w.dunPulseOn = 1;
                                                if (!btActStatus().attackRunning && w.dunMode != 240 && btActStatus().padOn)
                                                {
                                                    n25 = w.dunStatus + 17248;
                                                    if (CActiveItemPack_CheckStatusType(0x1ec7870) == 3)
                                                    {
                                                        dunItemSlot3 = w.dunItemSlot;
                                                        if (int16_t(Element(CDngStatusData, slotCounts, uint32_t((dunItemSlot3 << 1) + n25 + 6))) > 0)
                                                        {
                                                            w.dunPulseOn = 1;
                                                            n26 = ((dunItemSlot3 - 1) << 2) + w.dunStatus + 35604;
                                                            n27 = Element(CDngStatusData, activeItemUses, uint32_t(n26)) - 1;
                                                            Element(CDngStatusData, activeItemUses, uint32_t(n26)) = n27;
                                                            if (n27 <= 0)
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
                                            if (CGamePad_Down(0x1cbc540, 128) && !btActStatus().frozen && !btActStatus().attackRunning && w.dunMode != 240 && btActStatus().padOn)
                                            {
                                                n28 = w.dunStatus + 17248;
                                                checkItemUsed2 = checkItemUsed(w.dunItemSlot - 1);
                                                if (CActiveItemPack_CheckStatusType(0x1ec7870) == 2 && checkItemUsed2 && int16_t(Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n28 + 6))) > 0)
                                                {
                                                    w.dunHudFlag3 = 1;
                                                    w.dunHudFlag4 = 1;
                                                    btActStatus().attackRunning = 3;
                                                    btActStatus().padOn = 0;
                                                    btActStatus().attackProtect = 1;
                                                    if (activeItem().modelHandle == 0xffffffff)
                                                        activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, Element(ActiveItem, slotModels, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7884)));
                                                }
                                                if (CActiveItemPack_CheckStatusType(0x1ec7870) == 4 && checkItemUsed2 && int16_t(Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n28 + 6))) > 0)
                                                {
                                                    setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
                                                    SndSePlay(19, -1, 0);
                                                    usedActiveItem(w.dunStatus, Element(ActiveItem, itemIds, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7874)));
                                                    n29 = w.dunStatus + 17248;
                                                    n30 = (w.dunItemSlot << 1) + n29;
                                                    n31 = n30 + 6;
                                                    if (int16_t(Element(CDngStatusData, slotCounts, uint32_t(n30 + 6))) != 1)
                                                        Element(CDngStatusData, slotCounts, uint32_t(n31))--;
                                                    else
                                                    {
                                                        Element(CDngStatusData, slotItems, uint32_t(n30)) = 65535;
                                                        Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n29 + 6)) = 0;
                                                        n32 = w.dunItemSlot << 2;
                                                        if (Element(ActiveItem, slotModels, uint32_t(n32 + 0x1ec7884)) != 0xffffffff)
                                                        {
                                                            n33 = n32 + 0x1ec7884;
                                                            CMainItemModel_DeleteModel(activeItem().modelMan, Element(ActiveItem, slotModels, uint32_t(n33)));
                                                            Element(ActiveItem, slotModels, uint32_t(n33)) = -1;
                                                        }
                                                    }
                                                    SndSePlay(440, -1, 0);
                                                }
                                                if (CActiveItemPack_CheckStatusType(0x1ec7870) == 1 && btActStatus().padOn && checkItemUsed2 && btActStatus().attackRunning != 2 && int16_t(Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n28 + 6))) > 0)
                                                {
                                                    printf(int(0x1dc2f20));
                                                    if (w.dunTarget)
                                                    {
                                                        bombInfo().throwStep = 1;
                                                        btActStatus().attackRunning = 2;
                                                        btActStatus().motion = 27;
                                                        btActStatus().padOn = 0;
                                                        btActStatus().attackProtect = 1;
                                                        if (activeItem().modelHandle == 0xffffffff)
                                                            activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, Element(ActiveItem, slotModels, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7884)));
                                                    }
                                                    else
                                                    {
                                                        btActStatus().attackRunning = 2;
                                                        bombInfo().aiming = 1;
                                                        bombInfo().throwStep = -1;
                                                        sceVu0CopyVector(frame + 0x1d0, 0x1ea1d30);
                                                        getCharacterVector(0x1eb62f0, 0.0f);
                                                        targetX = asFloat(bombInfo().targetX);
                                                        bombInfo().targetX = (targetX + (asFloat(Pointer<FVector>(frame + 0x1d0)->x) + 30.0f * targetX)).bits;
                                                        bombInfo().targetY = Member(FVector, y, frame + 0x1d4);
                                                        targetZ = asFloat(bombInfo().targetZ);
                                                        bombInfo().targetZ = (targetZ + (asFloat(Member(FVector, z, frame + 0x1d8)) + 30.0f * targetZ)).bits;
                                                        btActStatus().motion = 26;
                                                        btActStatus().padOn = 0;
                                                        btActStatus().attackProtect = 1;
                                                        if (activeItem().modelHandle == 0xffffffff)
                                                            activeItem().modelHandle = CMainItemModel_SetHandModel(activeItem().modelMan, Element(ActiveItem, slotModels, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7884)));
                                                    }
                                                }
                                            }
                                            dataSlotPos3 = Pointer<CDungeonEventData>(CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, frame + 0xb0));
                                            if (dataSlotPos3 && btActStatus().padOn && Pointer<CDungeonEvent>(dataSlotPos3->event)->hitKind != 0xffffffff)
                                            {
                                                btEventInfo().nextEvent = -1;
                                                word203 = Pointer<CDungeonEvent>(dataSlotPos3->event)->word20;
                                                if (word203 != -1)
                                                {
                                                    btEventInfo().nextEvent = word203;
                                                    btEventInfo().scriptReload = Pointer<CDungeonEvent>(dataSlotPos3->event)->word38;
                                                    btEventInfo().actionMode = 0;
                                                    sceVu0CopyVector(frame + 0x1e0, dataSlotPos3.address + 16);
                                                    sceVu0CopyVector(frame + 0x1f0, dataSlotPos3.address + 32);
                                                    sceVu0CopyVector(0x1d56740, frame + 0x1e0);
                                                    sceVu0CopyVector(0x1d56750, frame + 0x1f0);
                                                }
                                                if (btEventInfo().nextEvent != 0xffffffff)
                                                {
                                                    w.dunMode = 400;
                                                    btEventInfo().actionMode = 1;
                                                    btEventInfo().charaHelp = 0;
                                                    goto L2;
                                                }
                                            }
                                            BattleActionThlow();
                                            BattleActionDrink();
                                            n34 = 1;
                                            if (btActStatus().attackRunning)
                                                n34 = 0;
                                            btActStatus().pushed = 0;
                                            if (btActStatus().attackRunning == 1)
                                            {
                                                n35 = 0;
                                                attackKind = btActStatus().attackKind;
                                                if (attackKind == 14 && !Pointer<CDngStatusData>(w.dunStatus)->chara)
                                                    n35 = 1;
                                                if (attackKind == 13 && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 2)
                                                    n35 = 1;
                                                if (n35)
                                                {
                                                    dunMoveDist = asFloat(w.dunMoveDist);
                                                    if (dunMoveDist >= asFloat(*Pointer<uint32_t>(0x2a1870)))
                                                    {
                                                        f11 = asFloat(*Pointer<uint32_t>(0x2a1b5c));
                                                        velo().velX = (asFloat(velo().velX) * f11).bits;
                                                        velo().velZ = (asFloat(velo().velZ) * f11).bits;
                                                        btActStatus().motion = 30;
                                                        Member(MotionInfo, step, uint32_t(charaMain().keyData + 488)) = (asFloat(*Pointer<uint32_t>(0x2a1d0c)) + dunMoveDist / 2.0f).bits;
                                                    }
                                                    n34 = 1;
                                                    btActStatus().pushed = 1;
                                                }
                                            }
                                            if (btActStatus().word60 == 5)
                                            {
                                                dunMoveDist2 = asFloat(w.dunMoveDist);
                                                if (dunMoveDist2 >= asFloat(*Pointer<uint32_t>(0x2a1870)))
                                                {
                                                    f12 = asFloat(*Pointer<uint32_t>(0x2a1b5c));
                                                    velo().velX = (asFloat(velo().velX) * f12).bits;
                                                    velo().velZ = (asFloat(velo().velZ) * f12).bits;
                                                    btActStatus().motion = 33;
                                                    Member(MotionInfo, step, uint32_t(charaMain().keyData + 536)) = (asFloat(*Pointer<uint32_t>(0x2a1d0c)) + dunMoveDist2 / 2.0f).bits;
                                                }
                                                n34 = 1;
                                                btActStatus().pushed = 1;
                                            }
                                            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5)
                                                n34 = 1;
                                            if (!n34 || !btActStatus().padOn)
                                            {
                                                velo().velZ = 0;
                                                velo().velY = 0;
                                                velo().velX = 0;
                                            }
                                            BtCheckDamageProc();
                                            if (btActStatus().attackRunning == 4)
                                            {
                                                f13 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[4].endFrame));
                                                motionFrame5 = asFloat(charaMain().motionFrame);
                                                if (motionFrame5 >= f13 - 2.0f && motionFrame5 <= f13)
                                                    btActStatus().attackRunning = 0;
                                                else
                                                    btActStatus().motion = 4;
                                            }
                                            if (btActStatus().attackRunning == 5)
                                            {
                                                f14 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[6].endFrame));
                                                motionFrame6 = asFloat(charaMain().motionFrame);
                                                if (motionFrame6 >= f14 - 2.0f && motionFrame6 <= f14)
                                                    btActStatus().attackRunning = 0;
                                                else
                                                    btActStatus().motion = 6;
                                            }
                                            if (CUserStatus_CheckLife(w.dunStatus) <= 0 && !btActStatus().attackGuard && btActStatus().attackRunning != 5)
                                            {
                                                dunStatus16 = Pointer<CDngStatusData>(w.dunStatus);
                                                dunStatus16->hp[int8_t(dunStatus16->chara)] = 0;
                                                w.dunTimer = 360;
                                                w.dunTimer2 = 60;
                                                btActStatus().frozen = 0;
                                                dunStatus17 = Pointer<CDngStatusData>(w.dunStatus);
                                                dunStatus17->statusErrors[int8_t(dunStatus17->chara)] = 0;
                                                dunStatus18 = Pointer<CDngStatusData>(w.dunStatus);
                                                dunStatus18->statusTimers[int8_t(dunStatus18->chara)] = 0;
                                                LockOffTargte();
                                                w.dunMode = 200;
                                            }
                                            else
                                            {
                                                if (btActStatus().attackRunning == 5)
                                                {
                                                    velo().velX = blowVelo().x;
                                                    velo().velZ = blowVelo().z;
                                                    for (i13 = 0; turn(i13 < 3); i13++)
                                                    {
                                                        fVector = Pointer<FVector>((i13 << 2) + 0x1dc2570);
                                                        x2 = asFloat(fVector->x);
                                                        if (x2 < 0.0f)
                                                        {
                                                            f15 = x2 + asFloat(*Pointer<uint32_t>(0x2a1d24));
                                                            fVector->x = f15.bits;
                                                            if (f15 >= asFloat(*Pointer<uint32_t>(0x2a1d28)))
                                                                fVector->x = 0;
                                                        }
                                                        else
                                                        {
                                                            f16 = x2 - asFloat(*Pointer<uint32_t>(0x2a1d24));
                                                            fVector->x = f16.bits;
                                                            if (f16 <= asFloat(*Pointer<uint32_t>(0x2a1c04)))
                                                                fVector->x = 0;
                                                        }
                                                    }
                                                }
                                                jumping = btActStatus().jumping;
                                                if (jumping > 0 && jumping == 1)
                                                {
                                                    velo().velX = (asFloat(velo().velX) + asFloat(btActStatus().jumpVelX)).bits;
                                                    jumpVelY = asFloat(btActStatus().jumpVelY);
                                                    velo().velY = (asFloat(velo().velY) + jumpVelY).bits;
                                                    velo().velZ = (asFloat(velo().velZ) + asFloat(btActStatus().jumpVelZ)).bits;
                                                    btActStatus().jumpVelY = (jumpVelY - asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
                                                }
                                                lungeSpeed = asFloat(btActStatus().lungeSpeed);
                                                if (lungeSpeed > 0.0f)
                                                {
                                                    sceVu0ScaleVectorXYZ(frame + 0x200, 0x1dc4580, lungeSpeed);
                                                    velo().velX = (asFloat(velo().velX) + asFloat(Pointer<FVector>(frame + 0x200)->x)).bits;
                                                    velo().velZ = (asFloat(velo().velZ) + asFloat(Member(FVector, z, frame + 0x208))).bits;
                                                    f17 = asFloat(btActStatus().lungeSpeed) - asFloat(btActStatus().lungeDecay);
                                                    btActStatus().lungeSpeed = f17.bits;
                                                    if (f17 <= 0.0f)
                                                        btActStatus().lungeSpeed = 0;
                                                }
                                                btActStatus().floorAttrA = 0;
                                                if (!w.debugStatus.setting14)
                                                {
                                                    Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) + asFloat(velo().velX)).bits;
                                                    Member(FVector, y, frame + 0xb4) = (asFloat(Member(FVector, y, frame + 0xb4)) + asFloat(velo().velY)).bits;
                                                    Member(FVector, z, frame + 0xb8) = (asFloat(Member(FVector, z, frame + 0xb8)) + asFloat(velo().velZ)).bits;
                                                }
                                                else if (Pointer<DngMap>(w.nowDngMap)->mapNumber != 1)
                                                {
                                                    Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
                                                    n1_Alloc2 = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                                                    x3 = asFloat(Pointer<FVector>(frame + 0xb0)->x);
                                                    Pointer<BoxCorners>(frame + 0x300)->maxX = (20.0f + x3).bits;
                                                    n36 = frame + 0xb4;
                                                    y2 = asFloat(Member(FVector, y, uint32_t(n36)));
                                                    Member(BoxCorners, maxY, frame + 0x304) = (20.0f + y2).bits;
                                                    z2 = asFloat(Member(FVector, z, frame + 0xb8));
                                                    Member(BoxCorners, maxZ, frame + 0x308) = (20.0f + z2).bits;
                                                    Member(BoxCorners, minX, frame + 0x310) = (x3 - 20.0f).bits;
                                                    Member(BoxCorners, minY, frame + 0x314) = (y2 - 40.0f).bits;
                                                    Member(BoxCorners, minZ, frame + 0x318) = (z2 - 20.0f).bits;
                                                    i14 = 0;
                                                    w.dunMoveCount = 0;
                                                    for (;;)
                                                    {
                                                        nowDngMap5 = w.nowDngMap;
                                                        n37 = i14 * 464;
                                                        if (!Pointer<CDungeonParts>(n37 + nowDngMap5)->subFrames[292])
                                                            break;
                                                        loopTurned();
                                                        if (i14 == -1)
                                                            mainFrame2 = 0;
                                                        else
                                                            mainFrame2 = Pointer<DngMap>(n37 + nowDngMap5)->parts[0].mainFrame;
                                                        if (mainFrame2)
                                                        {
                                                            sceVu0CopyVector(frame + 0x2f0, nowDngMap5 + n37 + 1440);
                                                            dngMap2 = Pointer<DngMap>(w.nowDngMap + n37);
                                                            fptosi3 = fptosi(asFloat(dngMap2->parts[0].subTurns[0]));
                                                            i15 = fptosi3 + int16_t(Pointer<CDungeonParts>(dngMap2.address + 1168)->mainTurns);
                                                            if (i15 >= 4)
                                                                i15 -= 3;
                                                            if (i15 == 3)
                                                                i15 = -1;
                                                            CFrame_SetRotation(mainFrame2, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * Float(i15)) / 180.0f, 0.0f);
                                                            CFrame_SetPosition(mainFrame2, frame + 0x2f0);
                                                            dunMoveCount3 = w.dunMoveCount;
                                                            pickUpNearPoly2 = CFrame_PickUpNearPoly(mainFrame2, n1_Alloc2 + dunMoveCount3 * 80, frame + 0x300);
                                                            w.dunMoveCount += pickUpNearPoly2;
                                                        }
                                                        i14++;
                                                    }
                                                    for (i16 = 0; turn(i16 < 24); i16++)
                                                    {
                                                        nowDngMap6 = Pointer<DngMap>(w.nowDngMap);
                                                        n38 = (i16 << 6) + nowDngMap6.address;
                                                        if (Pointer<DngTreasureBox>(n38 + 46688)->used)
                                                        {
                                                            treasureBoxCollision = nowDngMap6->treasureBoxCollision;
                                                            CFrame_SetPosition(treasureBoxCollision, n38 + 46704);
                                                            dunMoveCount4 = w.dunMoveCount;
                                                            pickUpNearPoly3 = CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc2 + dunMoveCount4 * 80, frame + 0x300);
                                                            w.dunMoveCount += pickUpNearPoly3;
                                                        }
                                                    }
                                                    w.dunMoveCount = CDungeonMap_CreateCollision(w.nowDngMap, n1_Alloc2, frame + 0x300, w.dunMoveCount);
                                                    w.dunMoveCount = CDranMapField_AddCollision(w.nowDranMapField, n1_Alloc2, w.dunMoveCount, frame + 0x300);
                                                    CMonstorUnit_MoveCheck(w.nowMonstorUnit, frame + 0xb0, 0x1dc2550, w.dunTarget);
                                                    n39 = 1;
                                                    if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5)
                                                        n39 = 8;
                                                    MoveCheck.from(0x1db39f4)(frame + 0xb0, 0x1dc2550, frame + 0x210, frame + 0x220, n1_Alloc2, w.dunMoveCount, n39);
                                                    dunMoveCount5 = w.dunMoveCount;
                                                    if (dunMoveCount5 >= 400)
                                                        printf(int(0x1dc2f30), dunMoveCount5);
                                                    sceVu0SubVector(0x1f068a0, frame + 0x210, frame + 0xb0);
                                                    velY2 = asFloat(velo().velY);
                                                    veloOld().y = velY2.bits;
                                                    f18 = velY2 - asFloat(*Pointer<uint32_t>(0x2a1870));
                                                    velo().velY = f18.bits;
                                                    if (f18 < -10.0f)
                                                        velo().velY = Float(-10.0f).bits;
                                                    sceVu0CopyVector(frame + 0xb0, frame + 0x210);
                                                    if (Pointer<MoveCheckInfo>(frame + 0x220)->onFloor)
                                                    {
                                                        velo().velY = 0;
                                                        i17 = frame + 0x290;
                                                        i18 = frame + 0x320;
                                                        i19 = 5;
                                                        do
                                                        {
                                                            quad2 = *Pointer<Quad>(i17);
                                                            i17 += 16;
                                                            i19--;
                                                            *Pointer<Quad>(i18) = quad2;
                                                            i18 += 16;
                                                        } while (turn(i19 > 0));
                                                        btActStatus().floorAttrB = Member(MoveCharaFrame, floorAttrs1[1], frame + 0x362);
                                                        btActStatus().floorAttrA = Member(MoveCharaFrame, floorAttrs1[0], frame + 0x360);
                                                    }
                                                    if (Member(MoveCheckInfo, polyFound, frame + 0x280))
                                                        btActStatus().groundGap = (asFloat(Member(FVector, y, uint32_t(n36))) - asFloat(Member(MoveCharaFrame, check1.foot.y, frame + 0x2e4))).bits;
                                                }
                                                else
                                                {
                                                    Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
                                                    n1_Alloc3 = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                                                    x4 = asFloat(Pointer<FVector>(frame + 0xb0)->x);
                                                    Pointer<BoxCorners>(frame + 0x450)->maxX = (20.0f + x4).bits;
                                                    n40 = frame + 0xb4;
                                                    y3 = asFloat(Member(FVector, y, uint32_t(n40)));
                                                    Member(BoxCorners, maxY, frame + 0x454) = (20.0f + y3).bits;
                                                    z3 = asFloat(Member(FVector, z, frame + 0xb8));
                                                    Member(BoxCorners, maxZ, frame + 0x458) = (20.0f + z3).bits;
                                                    Member(BoxCorners, minX, frame + 0x460) = (x4 - 20.0f).bits;
                                                    Member(BoxCorners, minY, frame + 0x464) = (y3 - 40.0f).bits;
                                                    Member(BoxCorners, minZ, frame + 0x468) = (z3 - 20.0f).bits;
                                                    w.dunMoveCount = 0;
                                                    for (i20 = 0; turn(i20 < 20); i20++)
                                                    {
                                                        for (i21 = 0; turn(i21 < 20); i21++)
                                                        {
                                                            nowDngMap7 = w.nowDngMap;
                                                            n41 = (i21 + i20 * 20) << 4;
                                                            part = Pointer<DngCell>(n41 + nowDngMap7 + 40016)->part;
                                                            if (part == -1)
                                                                mainFrame3 = 0;
                                                            else
                                                                mainFrame3 = Member(CDungeonParts, mainFrame, uint32_t(part * 464 + nowDngMap7 + 1180));
                                                            dngCell = Pointer<DngCell>(nowDngMap7 + n41 + 40016);
                                                            if (w.dunNumber == 5 && part >= 40 && part < 44)
                                                                dngCell->word08 = (asFloat(dngCell->word08) - 160.0f).bits;
                                                            if (mainFrame3 && asFloat(dngCell->word08) <= 240.0f)
                                                            {
                                                                nowDngMap8 = w.nowDngMap;
                                                                word04 = Member(DngCell, word04, uint32_t(n41 + nowDngMap8 + 40020));
                                                                if (part == -1)
                                                                    mainTurns = 0;
                                                                else
                                                                    mainTurns = int16_t(Member(CDungeonParts, mainTurns, uint32_t(part * 464 + nowDngMap8 + 1184)));
                                                                i22 = word04 + mainTurns;
                                                                if (i22 >= 4)
                                                                    i22 -= 3;
                                                                if (i22 == 3)
                                                                    i22 = -1;
                                                                CFrame_SetRotation(mainFrame3, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * Float(i22)) / 180.0f, 0.0f);
                                                                CFrame_SetPosition2(mainFrame3, 160.0f * Float(i21), 0.0f, 160.0f * Float(i20));
                                                                dunMoveCount6 = w.dunMoveCount;
                                                                pickUpNearPoly4 = CFrame_PickUpNearPoly(mainFrame3, n1_Alloc3 + dunMoveCount6 * 80, frame + 0x450);
                                                                w.dunMoveCount += pickUpNearPoly4;
                                                            }
                                                        }
                                                    }
                                                    for (i23 = 0; turn(i23 < 24); i23++)
                                                    {
                                                        nowDngMap9 = Pointer<DngMap>(w.nowDngMap);
                                                        n42 = (i23 << 6) + nowDngMap9.address;
                                                        if (Pointer<DngTreasureBox>(n42 + 46688)->used)
                                                        {
                                                            treasureBoxCollision2 = nowDngMap9->treasureBoxCollision;
                                                            CFrame_SetPosition(treasureBoxCollision2, n42 + 46704);
                                                            dunMoveCount7 = w.dunMoveCount;
                                                            pickUpNearPoly5 = CFrame_PickUpNearPoly(treasureBoxCollision2, n1_Alloc3 + dunMoveCount7 * 80, frame + 0x450);
                                                            w.dunMoveCount += pickUpNearPoly5;
                                                        }
                                                    }
                                                    w.dunMoveCount = CDungeonMap_CreateCollision(w.nowDngMap, n1_Alloc3, frame + 0x450, w.dunMoveCount);
                                                    CMonstorUnit_MoveCheck(w.nowMonstorUnit, frame + 0xb0, 0x1dc2550, w.dunTarget);
                                                    n43 = 1;
                                                    if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5)
                                                        n43 = 8;
                                                    MoveCheck.from(0x1db3ea0)(frame + 0xb0, 0x1dc2550, frame + 0x370, frame + 0x380, n1_Alloc3, w.dunMoveCount, n43);
                                                    dunMoveCount8 = w.dunMoveCount;
                                                    if (dunMoveCount8 >= 400)
                                                        printf(int(0x1dc2f30), dunMoveCount8);
                                                    sceVu0SubVector(0x1f068a0, frame + 0x370, frame + 0xb0);
                                                    velY3 = asFloat(velo().velY);
                                                    veloOld().y = velY3.bits;
                                                    f19 = velY3 - asFloat(*Pointer<uint32_t>(0x2a1870));
                                                    velo().velY = f19.bits;
                                                    if (f19 < -10.0f)
                                                        velo().velY = Float(-10.0f).bits;
                                                    sceVu0CopyVector(frame + 0xb0, frame + 0x370);
                                                    if (Pointer<MoveCheckInfo>(frame + 0x380)->onFloor)
                                                    {
                                                        velo().velY = 0;
                                                        i24 = frame + 0x3f0;
                                                        i25 = frame + 0x470;
                                                        i26 = 5;
                                                        do
                                                        {
                                                            quad3 = *Pointer<Quad>(i24);
                                                            i24 += 16;
                                                            i26--;
                                                            *Pointer<Quad>(i25) = quad3;
                                                            i25 += 16;
                                                        } while (turn(i26 > 0));
                                                        btActStatus().floorAttrB = Member(MoveCharaFrame, floorAttrs2[1], frame + 0x4b2);
                                                        btActStatus().floorAttrA = Member(MoveCharaFrame, floorAttrs2[0], frame + 0x4b0);
                                                    }
                                                    if (Member(MoveCheckInfo, polyFound, frame + 0x3e0))
                                                        btActStatus().groundGap = (asFloat(Member(FVector, y, uint32_t(n40))) - asFloat(Member(MoveCharaFrame, check2.foot.y, frame + 0x444))).bits;
                                                }
                                                if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) != 5)
                                                {
                                                    CCharacter_FootSoundEnable(0x1ea1d20, 1);
                                                    CCharacter_EventEnable(0x1ea1d20, 1);
                                                    CCharacter_SetFootSoundID(0x1ea1d20, int16_t(btActStatus().floorAttrB));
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
                                                    if (int(w.dunMoveStatic[1]) >= 5)
                                                    {
                                                        SndSeSeqPlayStop(460, 5, w.dunMoveStatic[2]);
                                                        w.dunMoveStatic[1] = 0;
                                                        w.dunMoveStatic[2]++;
                                                        if (int(w.dunMoveStatic[2]) >= 10)
                                                            w.dunMoveStatic[2] = 0;
                                                    }
                                                }
                                                n44 = frame + 0xb4;
                                                if (asFloat(Member(FVector, y, uint32_t(n44))) <= -30.0f && !w.dunNumber)
                                                {
                                                    dunStatus19 = Pointer<CDngStatusData>(w.dunStatus);
                                                    CUserStatus_AddNowLife(dunStatus19, int8_t(dunStatus19->chara), -40, 10.0f);
                                                    setUnitAmbientAnime(120.0f, 1.0f, 255.0f, 0.0f, 0.0f);
                                                    ResetStatusInfo();
                                                    btEventInfo().nextEvent = 5;
                                                    btEventInfo().scriptReload = 0;
                                                    EdFadeOut(120, 0.0f, 0.0f, 0.0f);
                                                    w.dunMode = 500;
                                                }
                                                else
                                                {
                                                    motionFrame7 = asFloat(charaMain().motionFrame);
                                                    if (motionFrame7 >= Float(303) && motionFrame7 <= 318.0f)
                                                    {
                                                        sceVu0CopyVector(frame + 0x4c0, w.dunMainChara + 544);
                                                        CRunEffect_Set(0x1eb6310, frame + 0x4c0);
                                                    }
                                                    if (!btActStatus().frozen)
                                                    {
                                                        n45 = 0;
                                                        motionFrame8 = asFloat(charaMain().motionFrame);
                                                        if (motionFrame8 >= 75.0f && motionFrame8 <= 76.0f)
                                                            n45 = 1;
                                                        if (motionFrame8 >= 77.0f && motionFrame8 <= 78.0f)
                                                            n45 = 1;
                                                        if (motionFrame8 >= 85.0f && motionFrame8 <= 86.0f)
                                                            n45 = 1;
                                                        if (motionFrame8 >= 87.0f && motionFrame8 <= 88.0f)
                                                            n45 = 1;
                                                        if (charaMain().motionNo == 2)
                                                        {
                                                            distVector2 = DistVector(0x1dc2550);
                                                            if (distVector2 < asFloat(*Pointer<uint32_t>(0x2a1b5c)))
                                                                n45 = 0;
                                                            else
                                                            {
                                                                if (motionFrame8 >= 38.0f && motionFrame8 <= 39.0f)
                                                                    n45 = 1;
                                                                if (motionFrame8 >= 45.0f && motionFrame8 <= 46.0f)
                                                                    n45 = 1;
                                                            }
                                                        }
                                                        if (n45)
                                                        {
                                                            sceVu0CopyVector(frame + 0x4d0, w.dunMainChara + 544);
                                                            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) != 5)
                                                                CRunEffect_Set(0x1eb6310, frame + 0x4d0);
                                                        }
                                                    }
                                                    HealingWater();
                                                    rXf2 = CGamePad_GetRXf(0x1cbc540);
                                                    f20 = -CGamePad_GetRYf(0x1cbc540);
                                                    CCameraFollow_AddHeight(w.dunCamera, f20);
                                                    if (CCameraFollow_GetHeight(w.dunCamera) >= 30.0f)
                                                        CCameraFollow_SetHeight(w.dunCamera, 30.0f);
                                                    CCameraFollow_AddAngle(w.dunCamera, asFloat(*Pointer<uint32_t>(0x2a19f4)) * -rXf2);
                                                    if (!w.dunTarget)
                                                    {
                                                        if (CGamePad_On(0x1cbc540, 8))
                                                            CCameraFollow_AddAngle(w.dunCamera, asFloat(*Pointer<uint32_t>(0x2a1d38)));
                                                        if (CGamePad_On(0x1cbc540, 4))
                                                            CCameraFollow_AddAngle(w.dunCamera, asFloat(*Pointer<uint32_t>(0x2a1d30)));
                                                    }
                                                    if (CGamePad_On(0x1cbc540, 1))
                                                    {
                                                        CFrame_GetLWMatrix(w.dunMainChara, frame + 0x4e0);
                                                        fptodp3 = fptodp(atan2f(asFloat(Member(FMatrix, m20, frame + 0x500)), asFloat(Member(FMatrix, m22, frame + 0x508))));
                                                        dptofp5 = dptofp(dpsub(fptodp3, *Pointer<uint64_t>(0x2a1808)));
                                                        CCameraFollow_SetAngle(w.dunCamera, dptofp5);
                                                    }
                                                    if (CGamePad_Down(0x1cbc540, 2) && !btActStatus().hitRecover && !btActStatus().attackProtect)
                                                    {
                                                        w.dunCamHeight = CCameraFollow_GetAngle(w.dunCamera).bits;
                                                        w.dunCamDistance = CCameraFollow_GetHeight(w.dunCamera).bits;
                                                        CCameraFollow_FollowOff(w.dunCamera);
                                                        btActStatus().charaOn = 0;
                                                        w.dunEyeCameraOn = 1;
                                                        InitEyeCamera_dun();
                                                        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1)
                                                            EquipReAttach(w.dunPlayerChara, 1);
                                                        btActStatus().effectState = 0;
                                                        btActStatus().motion = 0;
                                                        btActStatus().attackRunning = 0;
                                                        btActStatus().attackKind = 0;
                                                        LockOffTargte();
                                                        ResetMovePower();
                                                        dunRubyShot3 = w.dunRubyShot;
                                                        if (dunRubyShot3 != -1 && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 3)
                                                        {
                                                            CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot3);
                                                            w.dunRubyShot = -1;
                                                        }
                                                        w.dunMode = 10;
                                                    }
                                                    else
                                                    {
                                                        y4 = asFloat(Member(FVector, y, uint32_t(n44)));
                                                        if (y4 < -100.0f)
                                                            Member(FVector, y, uint32_t(n44)) = (y4 + 200.0f).bits;
                                                        n46 = frame + 0xb8;
                                                        CFrame_SetPosition2(w.dunMainChara, asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, y, uint32_t(n44))), asFloat(Member(FVector, z, uint32_t(n46))));
                                                        sceVu0CopyVector(frame + 0x520, frame + 0xb0);
                                                        Pointer<FVector>(frame + 0x520)->x = (asFloat(Pointer<FVector>(frame + 0x520)->x) + 7.0f * asFloat(refOff().x)).bits;
                                                        n47 = frame + 0x524;
                                                        Member(FVector, y, uint32_t(n47)) = (asFloat(Member(FVector, y, uint32_t(n47))) + (asFloat(btActStatus().shakeOffset) + (6.0f + (2.0f * asFloat(refOff().y) + asFloat(moveCharaReference().y))))).bits;
                                                        n48 = frame + 0x528;
                                                        Member(FVector, z, uint32_t(n48)) = (asFloat(Member(FVector, z, uint32_t(n48))) + 7.0f * asFloat(refOff().z)).bits;
                                                        x5 = asFloat(Pointer<FVector>(frame + 0x520)->x);
                                                        y5 = asFloat(Member(FVector, y, uint32_t(n47)));
                                                        z4 = asFloat(Member(FVector, z, uint32_t(n48)));
                                                        CCameraFollow_SetFollow(w.dunCamera, x5, y5, z4);
                                                        if (w.dunTarget)
                                                        {
                                                            monsterModel2 = Pointer<MonsterModel>(w.nowMonstorUnit + w.dunLockOnIndex * 13584 + 0x1fcd0);
                                                            callAt<void>(Pointer<CCharacterVtbl>(monsterModel2->charas[0].vtable)->getPositionPtr, int(monsterModel2.address), int(frame + 0x540), Float(x5), Float(y5), Float(z4));
                                                            distVector22 = DistVector2(frame + 0x540, frame + 0xb0);
                                                            Pointer<FVector>(frame + 0x530)->x = (asFloat(Pointer<FVector>(frame + 0x540)->x) - asFloat(Pointer<FVector>(frame + 0xb0)->x)).bits;
                                                            n49 = frame + 0x534;
                                                            Member(FVector, y, uint32_t(n49)) = (asFloat(Member(FVector, y, frame + 0x544)) - asFloat(Member(FVector, y, uint32_t(n44)))).bits;
                                                            n50 = frame + 0x538;
                                                            Member(FVector, z, uint32_t(n50)) = (asFloat(Member(FVector, z, frame + 0x548)) - asFloat(Member(FVector, z, uint32_t(n46)))).bits;
                                                            Member(FVector, w, frame + 0x53c) = Float(1.0f).bits;
                                                            if (distVector22 >= 20.0f)
                                                                distVector22 = 20.0f;
                                                            n51 = frame + 0x530;
                                                            sceVu0Normalize(n51, n51);
                                                            n52 = frame + 0x530;
                                                            sceVu0ScaleVectorXYZ(n52, n52, distVector22);
                                                            Member(FVector, y, uint32_t(n49)) = 0;
                                                            CCameraFollow_SetFollow(w.dunCamera, asFloat(Pointer<FVector>(frame + 0xb0)->x) + asFloat(Pointer<FVector>(frame + 0x530)->x), asFloat(btActStatus().shakeOffset) + (asFloat(Member(FVector, y, uint32_t(n49))) + (6.0f + asFloat(Member(FVector, y, uint32_t(n44))) + asFloat(moveCharaReference().y))), asFloat(Member(FVector, z, uint32_t(n46))) + asFloat(Member(FVector, z, uint32_t(n50))));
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
                dunMonsterData2 = w.dunMonsterData;
                for (i27 = 0; turn(i27 < 5); i27++)
                    CSHOT_EFFECT_Initialize(dunMonsterData2 + i27 * 41312);
                CMonstorUnit_CleanViewMonstor(w.nowMonstorUnit, w.btUraDungeon);
                Pointer<CMonstorUnit>(w.nowMonstorUnit)->pendingEvent = -1;
                w.dunPaused = 0;
                w.dunMode = 400;
            }
        }
    L2:
        if (w.dunFloorTitle)
        {
            dunFloorTitleFrame = w.dunFloorTitleFrame;
            if (dunFloorTitleFrame != -1)
            {
                if (dunFloorTitleFrame == 3)
                {
                    w.dunFloorTitle = 0;
                    w.dunFloorTitleFrame = -1;
                }
                else if (dunFloorTitleFrame == 2)
                {
                    alpha = rogoAlphaA().alpha;
                    if (alpha > 0)
                        rogoAlphaA().alpha = alpha - 4;
                    else if (w.dunFloorTitleStep >= 32)
                        w.dunFloorTitleFrame = dunFloorTitleFrame + 1;
                    dunFloorTitleStep = w.dunFloorTitleStep;
                    if (dunFloorTitleStep < 32)
                        w.dunFloorTitleStep = dunFloorTitleStep + 2;
                }
                else if (dunFloorTitleFrame != 1)
                {
                    if (!dunFloorTitleFrame)
                    {
                        alpha2 = rogoAlphaA().alpha;
                        if (alpha2 < 128)
                            rogoAlphaA().alpha = alpha2 + 4;
                        else
                        {
                            rogoAlphaW().wait = 120;
                            w.dunFloorTitleFrame = dunFloorTitleFrame + 1;
                        }
                        dunFloorTitleStep2 = w.dunFloorTitleStep;
                        if (dunFloorTitleStep2 < 32)
                            w.dunFloorTitleStep = dunFloorTitleStep2 + 2;
                    }
                }
                else
                {
                    wait = rogoAlphaW().wait;
                    if (wait > 0)
                        rogoAlphaW().wait = wait - 1;
                    else
                        w.dunFloorTitleFrame = dunFloorTitleFrame + 1;
                    dunFloorTitleStep3 = w.dunFloorTitleStep;
                    if (dunFloorTitleStep3 < 32)
                        w.dunFloorTitleStep = dunFloorTitleStep3 + 2;
                }
            }
            if (w.dunFloorTitleStep >= 32 && Pointer<CDngStatusData>(w.dunStatus)->minimapMode != 3)
            {
                w.dunMiniMapStatus = 1;
                w.dunMiniMapSaved = 1;
            }
        }
        motionDrive();
    }
    DC_OVERLAY_WAITS(dun, 0x1db08a0);
}
