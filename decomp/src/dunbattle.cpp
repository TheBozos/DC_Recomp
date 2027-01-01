// The dungeon's damage checks (BtCheckDamageProc) and motions (motionDrive): their statics left guest RAM for the
// native world (world.h: btDamage..., motion...).
#include "dc/decomp/actions.h"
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

    // void BtCheckDamageProc(): the dungeon's damage checks for a frame: the hit wait counted down
    // (btDamageSoundWait, a function static); the party's state (its status errors: BtSetStatusErr), the active
    // items used up when their slot runs out (CDngStatusData::CheckActItemSlot, DelActiveItem, their system message),
    // the life added (CUserStatus::AddNowLife), the hit sound 0xA2 (SndSePlay, then 30 frames' wait), the units'
    // ambient animation, the hit values (HitValueEntry into the ring at 0x1EC4940: btDamageEffectSlot, 16 slots of
    // 32 bytes, a function static). Its statics left guest RAM for the native world (world.h: btDamage...).
    DC_OVERLAY_FUNCTION(dun, 0x1dbafd0, "BtCheckDamageProc__Fv", int, BtCheckDamageProc, ())
    {
        Frame<0x170> frame;
        Pointer<BtCheckDamageProcFrame> btCheckDamageProcFrame(frame + 0x0);
        Pointer<FVector> position(frame + 0xa0);
        Pointer<FVector> position2(frame + 0xb0);
        Pointer<FVector> entries(frame + 0xc0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> entries2(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0xf0);
        Pointer<FVector> vector3(frame + 0x100);
        World &w = world();
        int flag = 0;
        int flag2 = 0;
        if (!w.btDamageSoundWaitSet)
        {
            w.btDamageSoundWait = 0;
            w.btDamageSoundWaitSet = 1;
        }
        if (w.btDamageSoundWait > 0)
            w.btDamageSoundWait--;
        if (w.debugStatus.ultraMan == 2)
        {
            w.dunStatus->hp[w.dunStatus->chara] = uint16_t(w.dunStatus->hpMax[w.dunStatus->chara]);
            return 0;
        }
        if (!btActStatus().hitRecover && !btActStatus().attackGuard)
        {
            sceVu0CopyVector(position, AddressOf(CharaMain, position));
            uint64_t heights = dunCharaHitHeights().heights45;
            *Pointer<FVector>(frame + 0x110) = FVector{16.0f, 14.0f, 16.0f, 16.0f};
            *AddressOf(btCheckDamageProcFrame, heights[4]).as<uint64_t>() = heights;
            int hitUser = CCollisionData_CheckHitUser.from(0x1dbb0e0)(w.dunCollision, position, 1, btCheckDamageProcFrame->heights[w.dunStatus->chara]);
            if (hitUser != -1)
            {
                flag = 1;
                if (btActStatus().attackRunning == 6)
                    flag2 = 1;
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
                btActStatus().lungeSpeed = 0.0f;
                btActStatus().ozumondPending = 0;
                btActStatus().gauge = 100.0f;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                if (w.dunRubyShot != -1 && w.dunStatus->chara == 3)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, w.dunRubyShot);
                    w.dunRubyShot = -1;
                }
                Pointer<CCollisionData> dunCollision = w.dunCollision;
                int attack = dunCollision->entries[hitUser].attack;
                int defense = w.dunStatus->defense[w.dunStatus->chara];
                if (StatusErrCheck(8))
                    defense = defense << 1;
                int hitDmgVol = attack - defense;
                if (hitDmgVol <= 0)
                    hitDmgVol = 0;
                int slot = -1;
                if (w.dunCollision->entries[hitUser].tagKind != -1)
                {
                    slot = (w.dunCollision->entries[hitUser].tagKind - 200) / 5;
                    Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                    if (slot >= 0 && slot < 16)
                        nowMonstorUnit->slots[slot].hitDmgVol = hitDmgVol;
                    nowMonstorUnit = w.nowMonstorUnit;
                    nowMonstorUnit->units[slot].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[slot]), position2);
                }
                int pick = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                if (dunCollision->entries[hitUser].attribute & 0x40000 && pick < 20 && slot != -1)
                {
                    int money = w.dunStatus->money;
                    if (money >= 11)
                    {
                        int lostMoney = money / 5;
                        w.dunStatus->money -= lostMoney;
                        SndSePlay(223, -1, 0);
                        w.nowMonstorUnit->slots[slot].dropItem += lostMoney;
                        dngMessMan().messageId = 181;
                        dngMessMan().framesLeft = 180;
                        dngMessMan().altWindow = 0;
                    }
                }
                if (dunCollision->entries[hitUser].attribute & 4096 && pick < 65)
                    BtSetStatusErr(8);
                if (dunCollision->entries[hitUser].attribute & 0x100000)
                    BtSetStatusErr(4);
                if (dunCollision->entries[hitUser].attribute & 256 && pick < 65)
                {
                    int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 132);
                    if (actItemSlot == -1)
                        BtSetStatusErr(4);
                    else
                    {
                        int activeItemUses = w.dunStatus->activeItemUses[actItemSlot] - 1;
                        w.dunStatus->activeItemUses[actItemSlot] = activeItemUses;
                        if (activeItemUses <= 0)
                        {
                            DelActiveItem(actItemSlot + 1);
                            dngMessMan().messageId = 183;
                            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(132);
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                    }
                }
                if (dunCollision->entries[hitUser].attribute & 512 && pick < 65)
                {
                    if (!(w.dunStatus->statusErrors[w.dunStatus->chara] & 16))
                    {
                        int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 135);
                        if (actItemSlot == -1)
                        {
                            BtSetStatusErr(16);
                            dngMessMan().messageId = 187;
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                        else
                        {
                            int activeItemUses = w.dunStatus->activeItemUses[actItemSlot] - 1;
                            w.dunStatus->activeItemUses[actItemSlot] = activeItemUses;
                            if (activeItemUses <= 0)
                            {
                                DelActiveItem(actItemSlot + 1);
                                dngMessMan().messageId = 183;
                                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(135);
                                dngMessMan().framesLeft = 180;
                                dngMessMan().altWindow = 0;
                            }
                        }
                    }
                }
                if (dunCollision->entries[hitUser].attribute & 1024 && pick < 65)
                {
                    if (!(w.dunStatus->statusErrors[w.dunStatus->chara] & 32))
                    {
                        int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 133);
                        if (actItemSlot == -1)
                        {
                            BtSetStatusErr(32);
                            dngMessMan().messageId = 185;
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                        else
                        {
                            int activeItemUses = w.dunStatus->activeItemUses[actItemSlot] - 1;
                            w.dunStatus->activeItemUses[actItemSlot] = activeItemUses;
                            if (activeItemUses <= 0)
                            {
                                DelActiveItem(actItemSlot + 1);
                                dngMessMan().messageId = 183;
                                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(133);
                                dngMessMan().framesLeft = 180;
                                dngMessMan().altWindow = 0;
                            }
                        }
                    }
                }
                if (dunCollision->entries[hitUser].attribute & 2048 && pick < 65)
                {
                    if (!(w.dunStatus->statusErrors[w.dunStatus->chara] & 64))
                    {
                        int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 134);
                        if (actItemSlot == -1)
                        {
                            BtSetStatusErr(64);
                            dngMessMan().messageId = 186;
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                        else
                        {
                            int activeItemUses = w.dunStatus->activeItemUses[actItemSlot] - 1;
                            w.dunStatus->activeItemUses[actItemSlot] = activeItemUses;
                            if (activeItemUses <= 0)
                            {
                                DelActiveItem(actItemSlot + 1);
                                dngMessMan().messageId = 183;
                                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(134);
                                dngMessMan().framesLeft = 180;
                                dngMessMan().altWindow = 0;
                            }
                        }
                    }
                }
                if (dunCollision->entries[hitUser].attribute & 0x80000)
                {
                    hitDmgVol = w.dunStatus->hpMax[w.dunStatus->chara] >> 1;
                }
                if (w.dunCollision->entries[hitUser].hitKind == 3)
                {
                    sceVu0CopyVector(entries, AddressOf(w.dunCollision, entries[hitUser]));
                    CGamePad_SetVibration(GamePad, 1, 230, 22);
                    if (btActStatus().attackKind == 9)
                    {
                        sceVu0CopyVector(g_blowVelo, AddressOf(w.dunCollision, entries[hitUser].vec20[0]));
                        velo().velX = blowVelo().x / 10.0f;
                        velo().velZ = blowVelo().z / 10.0f;
                        if (w.dunCollision->entries[hitUser].targetMask != 3)
                            w.dunCollision->used[hitUser] = 0;
                        if (w.btDamageSoundWait <= 0)
                        {
                            SndSePlay(162, -1, 0);
                            w.btDamageSoundWait = 30;
                        }
                    }
                    else
                    {
                        SndSePlay(431, -1, 0);
                        SndSePlay(161, -1, 0);
                        btActStatus().hurtFrames = 15;
                        setUnitAmbientAnime(160.0f, 1.0f, 255.0f, 0.0f, 0.0f);
                        CUserStatus_AddNowLife(w.dunStatus, w.dunStatus->chara, int16_t(0 - hitDmgVol), 10.0f);
                        *vector = FVector{0.0f, 0.0f, 0.0f, 1.0f};
                        uint64_t heights2 = dunCharaHitHeights().heights45;
                        *Pointer<FVector>(frame + 0x130) = FVector{16.0f, 14.0f, 16.0f, 16.0f};
                        *AddressOf(btCheckDamageProcFrame, blowHeights[4]).as<uint64_t>() = heights2;
                        btCheckDamageProcFrame->blowPos.y.bits = btCheckDamageProcFrame->blowHeights[w.dunStatus->chara];
                        HitValueEntry(w.dunHitValues, vector, hitDmgVol, 2, charaMain().rootFrame);
                        sceVu0CopyVector(g_blowVelo, AddressOf(w.dunCollision, entries[hitUser].vec20[0]));
                        unitBlowActionRot(g_blowVelo);
                        if (w.dunCollision->entries[hitUser].targetMask != 3)
                            w.dunCollision->used[hitUser] = 0;
                        if (hitDmgVol < w.dunStatus->hp[w.dunStatus->chara])
                        {
                            btActStatus().attackRunning = 5;
                            btActStatus().motion = 6;
                            charaMain().motion.state.time = Float(charaMain().motion.motionInfo[6].startFrame);
                        }
                        else
                        {
                            btActStatus().attackRunning = 4;
                            btActStatus().motion = 4;
                            charaMain().motion.state.time = Float(charaMain().motion.motionInfo[4].startFrame);
                        }
                        w.dunBattleTold = 1;
                        w.dunTarget = 0;
                        btActStatus().hitRecover = 160;
                    }
                }
                int hitKind = w.dunCollision->entries[hitUser].hitKind;
                if (hitKind == 2 || hitKind == 4)
                {
                    sceVu0CopyVector(entries2, AddressOf(w.dunCollision, entries[hitUser]));
                    CGamePad_SetVibration(GamePad, 1, 220, 12);
                    if (flag2)
                    {
                        sceVu0CopyVector(vector2, AddressOf(CharaMain, position));
                        if (slot != -1)
                        {
                            vector2->x -= position2->x;
                            vector2->y = 0.0f;
                            vector2->z -= position2->z;
                        }
                        else
                        {
                            vector2->x -= entries2->x;
                            vector2->y = 0.0f;
                            vector2->z -= entries2->z;
                        }
                        sceVu0CopyVector(MyHitPointMark, entries2);
                        myHitPointMark().shown = 1;
                        myHitPointMark().blink = 0;
                        myHitPointMark().timer = 16;
                        velo().velX = vector2->x / 2.0f;
                        velo().velZ = vector2->z / 2.0f;
                        if (w.dunCollision->entries[hitUser].targetMask != 3)
                            w.dunCollision->used[hitUser] = 0;
                        if (w.btDamageSoundWait <= 0)
                        {
                            SndSePlay(162, -1, 0);
                            w.btDamageSoundWait = 30;
                        }
                    }
                    else
                    {
                        SndSePlay(430, -1, 0);
                        SndSePlay(161, -1, 0);
                        btActStatus().hurtFrames = 25;
                        setUnitAmbientAnime(80.0f, 1.0f, 255.0f, 0.0f, 0.0f);
                        CUserStatus_AddNowLife(w.dunStatus, w.dunStatus->chara, int16_t(0 - hitDmgVol), 10.0f);
                        if (w.dunCollision->entries[hitUser].targetMask != 3)
                            w.dunCollision->used[hitUser] = 0;
                        *vector3 = FVector{0.0f, 0.0f, 0.0f, 1.0f};
                        uint64_t heights2 = dunCharaHitHeights().heights45;
                        *Pointer<FVector>(frame + 0x150) = FVector{16.0f, 14.0f, 16.0f, 16.0f};
                        *AddressOf(btCheckDamageProcFrame, trapHeights[4]).as<uint64_t>() = heights2;
                        btCheckDamageProcFrame->trapPos.y.bits = btCheckDamageProcFrame->trapHeights[w.dunStatus->chara];
                        HitValueEntry(w.dunHitValues, vector3, hitDmgVol, 2, charaMain().rootFrame);
                        if (!w.btDamageEffectSlotSet)
                        {
                            w.btDamageEffectSlot = 0;
                            w.btDamageEffectSlotSet = 1;
                        }
                        int btDamageEffectSlot = w.btDamageEffectSlot;
                        sceVu0CopyVector(MyHitPointMark + btDamageEffectSlot, entries2);
                        MyHitPointMark[btDamageEffectSlot].shown = 1;
                        MyHitPointMark[btDamageEffectSlot].blink = 0;
                        MyHitPointMark[btDamageEffectSlot].timer = 16;
                        if (w.btDamageEffectSlot >= 15)
                            w.btDamageEffectSlot = 0;
                        else
                            w.btDamageEffectSlot++;
                        if (w.dunMoveDist < 0.8f)
                        {
                            btActStatus().attackRunning = 4;
                            btActStatus().motion = 4;
                            charaMain().motion.state.time = Float(charaMain().motion.motionInfo[4].startFrame);
                        }
                        else
                        {
                            btActStatus().attackRunning = 0;
                            btActStatus().motion = 29;
                        }
                        w.dunBattleTold = 1;
                        btActStatus().hitRecover = 80;
                        if (w.dunCollision->entries[hitUser].hitKind == 4)
                        {
                            btActStatus().hitRecover = 8;
                            setUnitAmbientAnime(10.0f, 1.0f, 255.0f, 0.0f, 0.0f);
                        }
                        else
                            setUnitAmbientAnime(80.0f, 1.0f, 255.0f, 0.0f, 0.0f);
                    }
                }
            }
        }
        if (w.debugStatus.ultraMan > 0)
        {
            w.dunStatus->hp[w.dunStatus->chara] = uint16_t(w.dunStatus->hpMax[w.dunStatus->chara]);
        }
        return flag;
    }

    // void motionDrive(): one frame of the dungeon's motions: the characters and motion models stepped
    // (CCharacter::Step, CMotionModel::Step), their frames placed and turned (CFrame::SearchFrame, SetRotType,
    // SetRotation; a spinning part turned by gp - 0x7A60 a frame, kept within pi: motionSpin, a function static), the
    // status errors (StatusErrCheck) with their sound 0x16 every few frames (motionSoundWait, a static), the shots'
    // effects and the hit marks (CSHOT_EFFECT, CHitMark, CHitPointMark); with the 0x800 status every 240 frames
    // (motionRegenFrames, a static) the life added (CUserStatus::AddNowLife). Its statics left guest RAM for the
    // native world (world.h: motion...).
    DC_OVERLAY_FUNCTION(dun, 0x1db7450, "motionDrive__Fv", void, motionDrive, ())
    {
        Frame<0xa0> frame;
        Pointer<MotionDriveFrame> motionDriveFrame(frame + 0x0);
        Pointer<FVector> position(frame + 0x50);
        Pointer<FVector> rotation(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        World &w = world();
        int chara = w.dunStatus->chara;
        if (!w.dunAllDraw)
            return;
        if (!w.dunEventMode)
            CMonstorUnit_Step(w.nowMonstorUnit, w.dunPaused | w.dunHudFlag3);
        if (btActStatus().charaOn && edEventInfo().npcDraw)
        {
            sceVu0CopyVector(position, w.dunMainChara + 544);
            CFrame_GetRotation(w.dunMainChara, rotation);
            CCharacter_SetPosition(CharaMain, position);
            CCharacter_SetRotation3(CharaMain, rotation->x, rotation->y, rotation->z);
            int motionFlags = 0;
            if (w.dunBattleTold)
            {
                motionFlags = 4;
                w.dunBattleTold = 0;
            }
            if (!w.dunPaused && !edEventInfo().npcStop && !btActStatus().frozen)
            {
                int motion = btActStatus().motion;
                if (btActStatus().lastMotion != motion)
                {
                    charaMain().motionNo = motion;
                    charaMain().motionFlags = motionFlags;
                    charaMain().motionOverride = -1.0f;
                    if (chara == 1)
                    {
                        Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
                        dunPlayerChara->motionNo = motion;
                        dunPlayerChara->motionFlags = motionFlags;
                        dunPlayerChara->motionOverride = -1.0f;
                    }
                    btActStatus().lastMotion = btActStatus().motion;
                }
            }
            else
            {
                int motion = btActStatus().motion;
                charaMain().motionNo = motion;
                charaMain().motionFlags = 1;
                charaMain().motionOverride = -1.0f;
                if (chara == 1)
                {
                    Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
                    dunPlayerChara->motionNo = motion;
                    dunPlayerChara->motionFlags = 1;
                    dunPlayerChara->motionOverride = -1.0f;
                }
                btActStatus().lastMotion = -1;
            }
            if (w.dunStatus->chara == 5)
            {
                Pointer<CFrame> frame2 = CFrame_SearchFrame(charaMain().rootFrame, "tukene1");
                Pointer<CFrame> frame3 = CFrame_SearchFrame(charaMain().partFrame, "obj46");
                if (frame2)
                {
                    if (!w.motionSpinSet)
                    {
                        w.motionSpin = 0.0f;
                        w.motionSpinSet = 1;
                    }
                    Float motionSpin = w.motionSpin + 0.3569991f;
                    w.motionSpin = motionSpin;
                    if (motionSpin >= 3.141592f)
                        w.motionSpin -= 6.283184f;
                    CFrame_SetRotType(frame2, 2);
                    CFrame_SetRotation(frame2, 0.0f, AngleLimit(w.motionSpin), 0.0f);
                    if (frame3)
                    {
                        CFrame_SetRotType(frame3, 2);
                        CFrame_SetRotation(frame3, 0.0f, AngleLimit(w.motionSpin), 0.0f);
                    }
                }
            }
            if (w.dunTarget && w.dunStatus->chara == 1 && !w.dunWeaponFlag)
            {
                charaMain().motion.state.lookFrame = CFrame_SearchFrame(w.dunMainChara, "jnt2_1").address;
                sceVu0CopyVector(AddressOf(CharaMain, motion.state.lookPoint), AddressOf(g_BtActStatus, tipX));
                charaMain().motion.state.lookAtOn = 1;
                charaMain().motion.state.lookConstraint = 2;
            }
            else
                charaMain().motion.state.lookAtOn = 0;
            CCharacter_Step(CharaMain);
            if (chara == 1)
            {
                Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
                dunPlayerChara->vtable->step(dunPlayerChara);
            }
            if (btActStatus().shadowOn)
                CCharacter_ShadowStep(CharaMain);
        }
        if ((w.dunWeaponFlag && w.dunStatus->chara == 1) || w.dunStatus->chara == 3)
        {
            sceVu0CopyVector(vector, w.dunMainChara + 544);
            uint64_t heights = dunCharaHitHeights().heights45;
            *Pointer<FVector>(frame + 0x80) = FVector{16.0f, 14.0f, 16.0f, 16.0f};
            *AddressOf(motionDriveFrame, heights[4]).as<uint64_t>() = heights;
            vector->y += motionDriveFrame->heights[w.dunStatus->chara] - 3.0f;
            Pointer<CCharacter> motion = AddressOf(vector, x).as<CCharacter>();
            CCharacter_SetPosition(CharaHand, motion);
            int motionFlags = 0;
            if (w.dunBattleTold)
            {
                motionFlags = 4;
                w.dunBattleTold = 0;
            }
            if (!w.dunPaused && !btActStatus().frozen)
            {
                motion = Pointer<CCharacter>(btActStatus().motion);
                if (btActStatus().lastMotion2 != motion.address)
                {
                    charaHand().motionNo = motion.address;
                    charaHand().motionFlags = motionFlags;
                    charaHand().motionOverride = -1.0f;
                    if (chara == 1)
                    {
                        Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
                        dunPlayerChara->motionNo = motion.address;
                        dunPlayerChara->motionFlags = motionFlags;
                        dunPlayerChara->motionOverride = -1.0f;
                    }
                    btActStatus().lastMotion2 = btActStatus().motion;
                }
            }
            else
            {
                int motion2 = btActStatus().motion;
                charaHand().motionNo = motion2;
                charaHand().motionFlags = 1;
                charaHand().motionOverride = -1.0f;
                if (chara == 1)
                {
                    motion = w.dunPlayerChara;
                    motion->motionNo = motion2;
                    motion->motionFlags = 1;
                    motion->motionOverride = -1.0f;
                }
                btActStatus().lastMotion2 = -1;
            }
            if (chara == 1)
            {
                Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
                dunPlayerChara->vtable->step(dunPlayerChara);
            }
            CCharacter_Step(CharaHand);
        }
        if (w.dunEventMode)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                if (!g_EdEventInfo->npcStopOf[i])
                {
                    Pointer<CNPCharacter> nPCharacter(NPCUnit + i);
                    CNPCharacter_ShadowStep(nPCharacter);
                    CNPCharacter_Step(nPCharacter);
                }
            }
        }
        if (w.dunPaused == 1)
            return;
        int bombWait = btActStatus().bombWait;
        if (bombWait > 0)
            btActStatus().bombWait = bombWait - 1;
        if (!w.dunEventMode)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            chara = dunStatus->chara;
            int weaponSlot = dunStatus->weaponSlots[chara];
            if (dunStatus->charaWeapons[chara].weapons[weaponSlot].whp <= 10.0f)
            {
                if (dunStatus->charaWeapons[int8_t(chara)].weapons[dunStatus->weaponSlots[int8_t(chara)]].weaponId != defWeapon_6[int8_t(chara)])
                {
                    if (!w.motionSoundWaitSet)
                    {
                        w.motionSoundWait = 0;
                        w.motionSoundWaitSet = 1;
                    }
                    int whp = fptosi(dunStatus->charaWeapons[chara].weapons[weaponSlot].whp);
                    int motionSoundWait = whp * 10;
                    if (motionSoundWait < 11)
                        motionSoundWait = 10;
                    if (w.motionSoundWait <= 0)
                    {
                        w.motionSoundWait = motionSoundWait;
                        SndSePlay(22, -1, 0);
                    }
                    else
                        w.motionSoundWait--;
                }
            }
        }
        if (btActStatus().charaOn && edEventInfo().npcDraw)
            CCharacter_ClothStep(CharaMain, 0);
        if (!btActStatus().cameraHeld)
        {
            Pointer<CCamera> dunCamera = w.dunCamera;
            dunCamera->vtable->step(dunCamera, 1);
        }
        if (w.btWaterSplashed)
        {
            CCharacter_Step(Water_Splash);
            Float endFrame = Float(waterSplash().motion.motionInfo[0].endFrame);
            Float motionFrame = waterSplash().motion.state.time;
            if (motionFrame >= endFrame - 0.5f && motionFrame < endFrame)
                w.btWaterSplashed = 0;
        }
        StepWaterLing();
        CDungeonMap_StepTrapCircle(w.nowDngMap);
        CCharacter_Step(Trap_Circle);
        if (w.btEscapeShown)
            CCharacter_Step(EscapeEffect);
        CMenuItemStep_LoopStep(ItemVolumeStep, 60);
        CDungeonMap_StepNPC(w.nowDngMap);
        CDranMapField_Step(w.nowDranMapField);
        ClsMes_Step(DngMesStb);
        int framesLeft = dngMessMan().framesLeft;
        if (framesLeft > 0)
        {
            dngMessMan().framesLeft = framesLeft - 1;
            if (!dngMessMan().framesLeft)
            {
                dngMessMan().altWindow = 0;
                dngMessMan().messageId = -1;
            }
        }
        if (dngMessMan().holdFrames > 0)
            dngMessMan().holdFrames--;
        else
            dngMessMan().holdFrames = 0;
        Pointer<CCollisionData> dunCollision = w.dunCollision;
        for (int entry = 0; turn(entry < 96); entry++)
        {
            if (dunCollision->used[entry])
            {
                if (dunCollision->entries[entry].hitTimer > 0)
                    dunCollision->entries[entry].hitTimer--;
                else
                    dunCollision->entries[entry].hitTimer = dunCollision->entries[entry].hitInterval;
                dunCollision->entries[entry].life--;
                if (dunCollision->entries[entry].life <= 0)
                {
                    dunCollision->used[entry] = 0;
                    dunCollision->entries[entry].vecScale = 0.0f;
                }
                else
                {
                    dunCollision->entries[entry].radius += dunCollision->entries[entry].radiusGrowth;
                    if (0.0f != dunCollision->entries[entry].vecScale)
                    {
                        int address = int(AddressOf(dunCollision, entries[entry].moveDirection[0]).address);
                        sceVu0ScaleVectorXYZ(address, address, dunCollision->entries[entry].vecScale);
                    }
                }
            }
        }
        if (StatusErrCheck(4) || StatusErrCheck(8))
        {
            if (w.dunStatus->statusTimers[w.dunStatus->chara] > 0)
            {
                int statusTimer = int8_t(w.dunStatus->chara);
                w.dunStatus->statusTimers[statusTimer]--;
                if (!w.dunStatus->statusTimers[w.dunStatus->chara])
                {
                    w.dunStatus->statusErrors[int8_t(w.dunStatus->chara)] = 0;
                    btActStatus().frozen = 0;
                }
            }
        }
        int attackCooldown = btActStatus().attackCooldown;
        if (attackCooldown > 0)
            btActStatus().attackCooldown = attackCooldown - 1;
        if (fptosi(btActStatus().gauge) >= 100)
        {
            int gaugeFullBlink = btActStatus().gaugeFullBlink;
            if (gaugeFullBlink > 0)
                btActStatus().gaugeFullBlink = gaugeFullBlink - 1;
        }
        else
        {
            int comboTimer = btActStatus().comboTimer;
            if (comboTimer < 10)
                btActStatus().comboTimer = comboTimer + 1;
            Float chargeStep = Float(w.nowWeaponHave->speed) / 30.0f;
            if (StatusErrCheck(64))
                chargeStep /= 2.0f;
            if (StatusErrCheck(8))
                chargeStep *= 2.0f;
            if (chargeStep < 1.0f)
                chargeStep = 1.0f;
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            if (!dunStatus->chara)
            {
                if (!btActStatus().gaugeGainBlock)
                    chargeStep *= 0.25f;
                else
                    chargeStep = 0.0f;
                btActStatus().gaugeGainBlock = 0;
            }
            if (dunStatus->chara == 4)
            {
                if (!btActStatus().gaugeGainBlock)
                    chargeStep *= 0.25f;
                else
                    chargeStep = 0.0f;
                btActStatus().gaugeGainBlock = 0;
            }
            chara = dunStatus->chara;
            if (chara == 5)
            {
                if (btActStatus().weaponEffectKind != 1)
                {
                    if (!btActStatus().ozumondPending)
                        chargeStep = 0.0f;
                    else
                        chargeStep *= 0.5f;
                }
                else
                    chargeStep *= 1.5f;
            }
            if (int8_t(chara) == 1)
                chargeStep *= 1.5f;
            if (int8_t(chara) == 3)
                chargeStep *= 1.5f;
            Float gauge = btActStatus().gauge + chargeStep;
            btActStatus().gauge = gauge;
            if (fptosi(gauge) >= 100)
            {
                btActStatus().gauge = 100.0f;
                btActStatus().gaugeFullBlink = 10;
                btActStatus().ozumondPending = 0;
            }
        }
        if (btActStatus().hurtFrames > 0)
        {
            btActStatus().hurtShake = fptosi(16.0f * Float(rand()) / 2.1474836e+09f) - 8;
            btActStatus().hurtFrames--;
        }
        btActStatus().sinceAttack++;
        if (btActStatus().sinceAttack >= 3600)
            btActStatus().sinceAttack = 3600;
        if (!w.dunStatus->pickUpShown)
            BtStatusErrStep();
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        Float waterMax = dunStatus->waterMax[dunStatus->chara];
        Float water = dunStatus->water[dunStatus->chara];
        if (!w.motionRegenFramesSet)
        {
            w.motionRegenFrames = 0;
            w.motionRegenFramesSet = 1;
        }
        w.motionRegenFrames++;
        if (w.motionRegenFrames >= 240)
        {
            if (w.nowWeaponHave->statusFlags & 2048)
            {
                if (dunStatus->hp[dunStatus->chara] > 0)
                    CUserStatus_AddNowLife(dunStatus, int8_t(dunStatus->chara), 1, 255.0f);
            }
            w.motionRegenFrames = 0;
        }
        CUserStatus_Step.from(0x1db829c)(w.dunStatus, 0);
        CDngMessageMan_SetStatus_Dry(g_DngMessMan, waterMax, water, w.dunStatus->water[w.dunStatus->chara]);
        BtStatusAlarmAnime();
        for (int teigiFrameAnimCount = 0; turn(teigiFrameAnimCount < w.teigiFrameAnimCount); teigiFrameAnimCount++)
            ObjAnimePlay(FrameObjAnim + teigiFrameAnimCount);
        Pointer<DngMap> nowDngMap = w.nowDngMap;
        CFireOmni_FireStep(AddressOf(nowDngMap, fire));
        CFireOmni_RasterStep(AddressOf(nowDngMap, fire));
        CWeaponEffect_Step(g_CWeaponFx);
        for (int i = 0; turn(i < 4); i++)
            CWeaponElement_Step(CWeaponElFx + i * 1984);
        for (int i = 0; turn(i < 32); i++)
            CHitValue_Step(HitValue + i * 96);
        CMainItemModel_Step(g_mainItemModel);
        CHitMark_Step(WeaponCrashEffect);
        for (int i = 0; turn(i < 16); i++)
        {
            CHitMark_Step(HitMark + i);
            CHitPointMark_Step(HitPointMark + i);
            CHitPointMark_Step(MyHitPointMark + i);
        }
        if (w.dunSeStopped)
        {
            CCharacter_Step(NewChangeFx);
            Float endFrame = Float(newChangeFx().motion.motionInfo[0].endFrame);
            Float motionFrame = newChangeFx().motion.state.time;
            if (motionFrame >= endFrame - 0.3f && motionFrame < endFrame)
                w.dunSeStopped = 0;
        }
        if (w.btAtraShortStarted && w.dunLampState)
            CCharacter_Step(g_shortAtraEffect);
        if (w.btSmallBoxShown == 1)
        {
            CMotionModel_Step(g_itemOpenSmall);
            CMotionModel_Step(g_itemOpenSmallFx);
        }
        if (w.btBigBoxShown == 1)
        {
            CMotionModel_Step(g_itemOpenBig);
            CMotionModel_Step(g_itemOpenBigFx);
        }
        if (w.dunHudFlag4)
            return;
        if (w.dunEventMode)
            return;
        if (btActStatus().shakeFrames > 0)
        {
            Float shakeAmount = btActStatus().shakeAmount;
            btActStatus().shakeOffset = 2.0f * (shakeAmount * Float(rand())) / 2.1474836e+09f - shakeAmount;
            btActStatus().shakeAmount -= btActStatus().shakeDecay;
            btActStatus().shakeFrames--;
        }
        else
            btActStatus().shakeOffset = 0.0f;
        int camFastFrames = btActStatus().camFastFrames;
        if (camFastFrames > 0)
            btActStatus().camFastFrames = camFastFrames - 1;
        int position2 = CRandomItem_CheckPosition(w.dunRandomItem);
        int money = w.dunStatus->money + position2;
        if (money >= 65535)
            w.dunStatus->money = 65535;
        else
            w.dunStatus->money = money;
        CRandomItem_Step(w.dunRandomItem);
        CStealItem_Step(StealItem);
        for (int i = 0; turn(i < 3); i++)
            CItemBombEffect_Step(CBomb_2 + i * 192);
        for (int i = 0; turn(i < 5); i++)
            CSHOT_EFFECT_Step(MasekiEffect + i * 41312);
        CShockWave_Step(w.dunBombLight);
        Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
        for (int i = 0; turn(i < 5); i++)
            CSHOT_EFFECT_Step(AddressOf(dunMonsterData, effects[i]));
        CSHOT_MACHINGUN_Step(OzumondShot);
        CSHOT_FIREBAR_Step(g_OzumondFire);
        CHIT_MACHINGUN_EFFECT_Step(OzumondShotEffect);
        CSHOT_EFFECT_Step(w.dunShotEffect);
        CSHOT_step(w.dunShots);
        CHealEffect_Step(g_HealEffect);
    }

    // int BattleActionPlay_Jinn(CCharacter *c, int frame): one frame of the genie's attack (unless a status error,
    // StatusErrCheck): the button held (CGamePad::On) charges it between frames 251 and 252, its sounds; at the
    // weapon's tip (CFrame::SearchFrame, GetWorldPosition) aimed at the target (dunTarget) or ahead by the
    // character's turn (setShotVector, 5.0), the shot started in the first free one of the shots (dunShots: their
    // 12 places and velocities at + 0x40 / + 0x1C0, active flags at + 0x3D0), its sound; the sword's damage
    // (SwordDmgCheck1).
    DC_OVERLAY_FUNCTION(dun, 0x1dbc930, "BattleActionPlay_Jinn__FP10CCharacteri", void, BattleActionPlay_Jinn, (Pointer<CCharacter> c, int cframe))
    {
        Frame<0xe0> frame;
        Pointer<FVector> worldPos(frame + 0x80);
        Pointer<FVector> direction(frame + 0x90);
        Pointer<FVector> local(frame + 0xa0);
        Pointer<FVector> worldPos2(frame + 0xb0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> local2(frame + 0xd0);
        World &w = world();
        Float motionFrame = c->motion.state.time;
        int attack = w.nowWeaponHave->attack;
        if (StatusErrCheck(8))
            attack = attack << 1;
        if (btActStatus().attackKind == 11)
        {
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 11;
            Float endFrame = Float(c->motion.motionInfo[11].endFrame);
            if (motionFrame >= endFrame - 2.0f && motionFrame <= endFrame)
            {
                if (!btActStatus().buttonReleased)
                    btActStatus().attackKind = 12;
                else
                    btActStatus().attackKind = 13;
            }
        }
        if (btActStatus().attackKind == 13)
        {
            btActStatus().motion = 13;
            if (!cframe)
            {
                if (motionFrame > 251.0f && motionFrame < 252.0f)
                {
                    SndSePlay(401, -1, 0);
                    SndSePlay(421, -1, 0);
                    *local = FVector{0.0f, 0.0f, 0.0f, 1.0f};
                    Pointer<CFrame> frame2 = CFrame_SearchFrame(w.dunPlayerChara->rootFrame, "eff30");
                    if (frame2)
                    {
                        CFrame_GetWorldPosition(frame2, worldPos, local);
                        if (!w.dunTarget)
                        {
                            Pointer<FVector> rotation = CObject_GetRotation(CharaMain);
                            setShotVector(direction, 5.0f, rotation->y, 0.0f);
                        }
                        else
                        {
                            direction->x = btActStatus().tipX - worldPos->x;
                            direction->y = btActStatus().tipY - worldPos->y;
                            direction->z = btActStatus().tipZ - worldPos->z;
                            sceVu0Normalize(direction, direction);
                            direction->x *= 5.0f;
                            direction->y *= 5.0f;
                            direction->z *= 5.0f;
                        }
                        Pointer<CShot> dunShots = w.dunShots;
                        for (int i = 0; turn(i < 12); i++)
                        {
                            if (!dunShots->active[i])
                            {
                                int address = dunShots.address + (i << 4);
                                sceVu0CopyVector(address + 64, worldPos);
                                sceVu0CopyVector(address + 448, direction);
                                dunShots->life[i] = 120;
                                dunShots->power[i] = attack;
                                dunShots->scale[i] = 1.0f;
                                dunShots->stopped[i] = 0;
                                dunShots->word3A0[i] = 0;
                                dunShots->active[i] = 1;
                                break;
                            }
                        }
                        btActStatus().sinceAttack = 0;
                    }
                    SwordDmgCheck1(1.0f, 0);
                }
            }
            else if (motionFrame > 21.0f && motionFrame < 21.5f)
            {
                SndSePlay(401, -1, 0);
                SndSePlay(421, -1, 0);
                *local2 = FVector{0.0f, 0.0f, 0.0f, 1.0f};
                Pointer<CFrame> frame2 = CFrame_SearchFrame(w.dunPlayerChara->rootFrame, "eff30");
                if (frame2)
                {
                    CFrame_GetWorldPosition(frame2, worldPos2, local2);
                    setShotVector(vector, 3.5f, w.dunEyeYaw, w.dunEyePitch);
                    Pointer<CShot> dunShots = w.dunShots;
                    for (int i = 0; turn(i < 12); i++)
                    {
                        if (!dunShots->active[i])
                        {
                            int address = dunShots.address + (i << 4);
                            sceVu0CopyVector(address + 64, worldPos2);
                            sceVu0CopyVector(address + 448, vector);
                            dunShots->life[i] = 120;
                            dunShots->power[i] = attack;
                            dunShots->scale[i] = 1.0f;
                            dunShots->stopped[i] = 0;
                            dunShots->word3A0[i] = 0;
                            dunShots->active[i] = 1;
                            break;
                        }
                    }
                    btActStatus().sinceAttack = 0;
                }
                SwordDmgCheck1(1.0f, 0);
            }
            Float endFrame = Float(c->motion.motionInfo[13].endFrame);
            if (motionFrame >= endFrame - 2.0f && motionFrame <= endFrame)
            {
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                if (w.dunTarget)
                    btActStatus().motion = 18;
            }
        }
        if (btActStatus().attackKind != 12)
            return;
        if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
            btActStatus().buttonReleased = 1;
        btActStatus().motion = 12;
        w.dunBattleTold = 1;
        if (!btActStatus().buttonReleased)
            return;
        w.dunBattleTold = 1;
        btActStatus().attackKind = 13;
    }

    // void BattleActionDrink(): the main character drinks the item in use: its motion, the item's effect, the HUD.
    DC_OVERLAY_FUNCTION(dun, 0x1dbc600, "BattleActionDrink__Fv", void, BattleActionDrink, ())
    {
        Frame<0x40> frame;
        Pointer<BattleActionDrinkFrame> battleActionDrinkFrame(frame + 0x0);
        World &w = world();
        if (btActStatus().attackRunning != 3)
            return;
        uint64_t chara4And = drinkFrame().chara4And5;
        *Pointer<FVector>(frame + 0x20) = FVector{628.0f, 474.0f, 285.0f, 474.0f};
        *AddressOf(battleActionDrinkFrame, drinkFrames[4]).as<uint64_t>() = chara4And;
        btActStatus().motion = 28;
        Float drinkFrames = battleActionDrinkFrame->drinkFrames[w.dunStatus->chara];
        Float motionFrame = charaMain().motion.state.time;
        if (motionFrame >= drinkFrames && motionFrame < 0.3f + drinkFrames)
            SndSePlay(151, -1, 0);
        if (motionFrame >= 10.0f + drinkFrames && motionFrame < 10.3f + drinkFrames)
        {
            setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            SndSePlay(19, -1, 0);
        }
        Float endFrame = Float(charaMain().motion.motionInfo[28].endFrame);
        if (charaMain().motion.state.time < endFrame - 1.0f)
            return;
        if (charaMain().motion.state.time > endFrame)
            return;
        usedActiveItem(w.dunStatus, g_activeItem->itemIds[int(activeItem().selectedSlot)]);
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        if (dunStatus->slotCounts[w.dunItemSlot - 1] == 1)
        {
            dunStatus->slotItems[w.dunItemSlot - 1] = -1;
            dunStatus->slotCounts[w.dunItemSlot - 1] = 0;
        }
        else
            dunStatus->slotCounts[w.dunItemSlot - 1]--;
        if (activeItem().modelHandle != -1)
            CMainItemModel_DeleteModel(activeItem().modelMan, activeItem().modelHandle);
        activeItem().modelHandle = -1;
        SndSePlay(440, -1, 0);
        btActStatus().attackRunning = 0;
        btActStatus().padOn = 1;
        w.dunBattleTold = 1;
        btActStatus().attackProtect = 0;
        btActStatus().motion = 0;
        w.dunHudFlag3 = 0;
        w.dunHudFlag4 = 0;
        dngMessMan().messageId = -1;
        dngMessMan().framesLeft = 0;
        dngMessMan().altWindow = 0;
        dngMessMan().word20 = 0;
        dngMessMan().holdFrames = 0;
    }

    // void BattleActionShotRuby(CCharacter *, int, float, int): Ruby's magic shot toward the target, from the eye
    // camera's turn and tilt when it is on.
    DC_OVERLAY_FUNCTION(dun, 0x1dbcf80, "BattleActionShotRuby__FP10CCharacterifi", void, BattleActionShotRuby, (Pointer<CCharacter> character2, int charged, Float rate, int homing))
    {
        Frame<0x70> frame;
        Pointer<FVector> local(frame + 0x60);
        World &w = world();
        int element = w.nowWeaponHave->element;
        int damages = fptosi(Float((w.nowWeaponHave->attack >> 1) + (w.nowWeaponHave->magic >> 1)) * rate);
        if (StatusErrCheck(8))
            damages = damages << 1;
        if (homing)
        {
            if (CSHOT_EFFECT_Set(w.dunShotEffect, ruby_effect_pos, ruby_effect_vec, 3, element, 0, 0, 1) == -1)
                return;
            CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, w.nowWeaponHave->statusFlags);
            CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, AddressOf(w.nowWeaponHave, vsValues[0]));
            CSHOT_EFFECT_SetDmg(w.dunShotEffect, damages);
            CSHOT_EFFECT_SetRandomRate(w.dunShotEffect, 2.0f);
            CSHOT_EFFECT_SetNoSound(w.dunShotEffect);
            return;
        }
        if (charged)
        {
            *local = FVector{0.0f, 0.0f, 0.0f, 1.0f};
            CFrame_GetWorldPosition(CFrame_SearchFrame(character2->rootFrame, "weapon"), ruby_effect_pos, local);
            setShotVector(ruby_effect_vec, 3.5f, w.dunEyeYaw, w.dunEyePitch);
            rubyEffectVec().destX += rubyEffectPos().x;
            rubyEffectVec().destY += rubyEffectPos().y;
            rubyEffectVec().destZ += rubyEffectPos().z;
            if (CSHOT_EFFECT_Set(w.dunShotEffect, ruby_effect_pos, ruby_effect_vec, 3, element, 0, 0, 1) == -1)
                return;
            CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, w.nowWeaponHave->statusFlags);
            CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, AddressOf(w.nowWeaponHave, vsValues[0]));
            CSHOT_EFFECT_SetDmg(w.dunShotEffect, damages);
            return;
        }
        getFramePos(character2->rootFrame, "weapon", ruby_effect_pos);
        int eFFECT_Set;
        if (!w.dunTarget)
        {
            getCharacterVector(ruby_effect_vec, 0.0f);
            rubyEffectVec().destX += rubyEffectPos().x;
            rubyEffectVec().destY += rubyEffectPos().y;
            rubyEffectVec().destZ += rubyEffectPos().z;
            eFFECT_Set = CSHOT_EFFECT_Set(w.dunShotEffect, ruby_effect_pos, ruby_effect_vec, 3, element, 0, 0, 1);
        }
        else
        {
            sceVu0CopyVector(ruby_effect_vec, AddressOf(g_BtActStatus, tipX));
            eFFECT_Set = CSHOT_EFFECT_Set(w.dunShotEffect, ruby_effect_pos, ruby_effect_vec, 3, element, 0, 0, 1);
        }
        if (eFFECT_Set == -1)
            return;
        CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, w.nowWeaponHave->statusFlags);
        CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, AddressOf(w.nowWeaponHave, vsValues[0]));
        CSHOT_EFFECT_SetDmg(w.dunShotEffect, damages);
    }

    // void BattleActionThlow(): the main character throws the active item (dunItemSlot) toward the target.
    DC_OVERLAY_FUNCTION(dun, 0x1dbbee0, "BattleActionThlow__Fv", void, BattleActionThlow, ())
    {
        Frame<0xe0> frame;
        Pointer<BattleActionThlowFrame> battleActionThlowFrame(frame + 0x0);
        Pointer<FVector> position(frame + 0x40);
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x80);
        Pointer<FVector> worldPos(frame + 0x90);
        Pointer<FVector> local(frame + 0xa0);
        Pointer<FVector> direction(frame + 0xb0);
        Pointer<FVector> worldPos2(frame + 0xc0);
        Pointer<FVector> local2(frame + 0xd0);
        World &w = world();
        Float angle = CCameraFollow_GetAngle(w.dunCamera);
        if (btActStatus().attackRunning == 2)
        {
            if (bombInfo().aiming)
            {
                if (CGamePad_On(GamePad, actionButtons(actions::UseItem)))
                {
                    Float lXf = CGamePad_GetLXf(GamePad);
                    Float lYf = CGamePad_GetLYf(GamePad);
                    sceVu0CopyVector(position, AddressOf(CharaMain, position));
                    Double aimX = bombInfo().targetX + lXf * cos(angle);
                    vector->x = Float(aimX + lYf * sinf(angle));
                    Double aimZ = bombInfo().targetZ + lYf * cos(angle);
                    vector->z = Float(aimZ - lXf * sinf(angle));
                    vector->y = bombInfo().targetY;
                    vector->w = 1.0f;
                    Float distance = DistVector2(vector, position);
                    if (distance >= 30.0f && distance <= 120.0f)
                        sceVu0CopyVector(g_BombInfo, vector);
                    Float angle2 = atan2f(vector->x - position->x, vector->z - position->z);
                    Float facing = unitRotation(w.dunMainChara, angle2);
                    CFrame_SetRotation(w.dunMainChara, 0.0f, facing, 0.0f);
                    btActStatus().motion = 26;
                }
                else
                {
                    bombInfo().aiming = 0;
                    bombInfo().throwStep = 1;
                    btActStatus().motion = 27;
                }
            }
            if (bombInfo().throwStep == 1)
            {
                uint64_t chara4And = throwReleaseFrame().chara4And5;
                *Pointer<FVector>(frame + 0x60) = FVector{548.0f, 452.0f, 267.0f, 347.0f};
                *AddressOf(battleActionThlowFrame, releaseFrames[4]).as<uint64_t>() = chara4And;
                Float motionFrame = charaMain().motion.state.time;
                if (motionFrame >= battleActionThlowFrame->releaseFrames[w.dunStatus->chara] && motionFrame <= Float(charaMain().motion.motionInfo[27].endFrame))
                {
                    SndSePlay(150, -1, 0);
                    Pointer<CDngStatusData> dunStatus = w.dunStatus;
                    if (dunStatus->slotCounts[w.dunItemSlot - 1] == 1)
                    {
                        dunStatus->slotItems[w.dunItemSlot - 1] = -1;
                        dunStatus->slotCounts[w.dunItemSlot - 1] = 0;
                    }
                    else
                        dunStatus->slotCounts[w.dunItemSlot - 1]--;
                    if (!w.dunTarget)
                    {
                        if (activeItem().modelHandle != -1)
                            CMainItemModel_DeleteModel(activeItem().modelMan, activeItem().modelHandle);
                        activeItem().modelHandle = -1;
                        *local = FVector{0.0f, 0.0f, 0.0f, 1.0f};
                        CFrame_GetWorldPosition(CFrame_SearchFrame(charaMain().rootFrame, "item"), worldPos, local);
                        DistVector2(worldPos, g_BombInfo);
                        ParabolicInitialVector(vector2, worldPos, g_BombInfo, 0.12f, 20.0f);
                        sceVu0ScaleVectorXYZ(vector2, vector2, 0.8f);
                        if (activeItem().modelHandle == -1)
                            CMainItemModel_SetThrowModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)], worldPos, vector2);
                        bombInfo().throwStep++;
                    }
                    else
                    {
                        if (activeItem().modelHandle != -1)
                            CMainItemModel_DeleteModel(activeItem().modelMan, activeItem().modelHandle);
                        activeItem().modelHandle = -1;
                        *local2 = FVector{0.0f, 0.0f, 0.0f, 1.0f};
                        Pointer<CFrame> frame2 = CFrame_SearchFrame(charaMain().rootFrame, "item");
                        if (frame2)
                            CFrame_GetWorldPosition(frame2, worldPos2, local2);
                        direction->x = btActStatus().tipX - worldPos2->x;
                        direction->y = 5.0f + (btActStatus().tipY - worldPos2->y);
                        direction->z = btActStatus().tipZ - worldPos2->z;
                        sceVu0Normalize(direction, direction);
                        direction->x *= 4.5f;
                        direction->y *= 4.5f;
                        direction->z *= 4.5f;
                        if (activeItem().modelHandle == -1)
                            CMainItemModel_SetThrowModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)], worldPos2, direction);
                        bombInfo().throwStep++;
                    }
                }
                btActStatus().motion = 27;
            }
            if (bombInfo().throwStep == 2)
            {
                btActStatus().motion = 27;
                Float endFrame = Float(charaMain().motion.motionInfo[27].endFrame);
                Float motionFrame = charaMain().motion.state.time;
                if (motionFrame >= endFrame - 2.0f && motionFrame <= endFrame)
                {
                    btActStatus().attackRunning = 0;
                    btActStatus().padOn = 1;
                    btActStatus().effectState = 0;
                    w.dunBattleTold = 1;
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().attackProtect = 0;
                    btActStatus().motion = 0;
                }
            }
        }
    }

    // void BattleActionPlay_Ruby(CCharacter *, int): Ruby's attack: her magic charged and shot (dunRubyShot).
    DC_OVERLAY_FUNCTION(dun, 0x1dbd350, "BattleActionPlay_Ruby__FP10CCharacteri", void, BattleActionPlay_Ruby, (Pointer<CCharacter> character2, int stopped))
    {
        Frame<0x90> frame;
        Pointer<FVector> out(frame + 0x50);
        Pointer<FVector> out2(frame + 0x60);
        Pointer<FVector> out3(frame + 0x70);
        Pointer<FVector> out4(frame + 0x80);
        World &w = world();
        Float motionFrame = character2->motion.state.time;
        int element = w.nowWeaponHave->element;
        if (btActStatus().attackKind == 11)
        {
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 11;
            w.dunRubyShot = -1;
            if (!stopped)
            {
                if (motionFrame >= 126.0f && motionFrame < 126.3f && !btActStatus().buttonReleased)
                {
                    btActStatus().motion = 14;
                    btActStatus().attackKind = 14;
                    btActStatus().attackScale = 0.0f;
                    Pointer<CFrame> frame2 = CFrame_SearchFrame(character2->rootFrame, "item");
                    w.dunRubyShot = CSHOT_EFFECT_Set(w.dunShotEffect, out, out2, 3, element, 0, frame2, 0);
                    CSHOT_EFFECT_SetLoop(w.dunShotEffect, 1);
                }
                if (motionFrame >= 128.0f && motionFrame < 128.3f)
                {
                    BattleActionShotRuby(character2, stopped, 1.0f, 0);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(0.8f, 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(420, -1, 0);
                }
            }
            else
            {
                if (motionFrame >= 126.0f && motionFrame < 126.3f && !btActStatus().buttonReleased)
                {
                    btActStatus().motion = 14;
                    btActStatus().attackKind = 14;
                    btActStatus().attackScale = 0.0f;
                    Pointer<CFrame> frame2 = CFrame_SearchFrame(character2->rootFrame, "item");
                    w.dunRubyShot = CSHOT_EFFECT_Set(w.dunShotEffect, out3, out4, 3, element, 0, frame2, 0);
                    CSHOT_EFFECT_SetLoop(w.dunShotEffect, 1);
                }
                if (motionFrame >= 128.0f && motionFrame < 128.3f)
                {
                    BattleActionShotRuby(character2, stopped, 1.0f, 0);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(0.8f, 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(420, -1, 0);
                }
            }
            Float endFrame = Float(character2->motion.motionInfo[11].endFrame);
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                if (w.dunTarget && !stopped)
                    btActStatus().motion = 18;
            }
        }
        if (btActStatus().attackKind == 14)
        {
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 14;
            SndSeSeqPlayStop(403, 5, 0);
            Float attackScale = btActStatus().attackScale + 1.0f;
            btActStatus().attackScale = attackScale;
            if (attackScale >= 60.0f)
                btActStatus().attackScale = 60.0f;
            attackScale = btActStatus().attackScale;
            if (attackScale >= 58.0f && attackScale < 58.5f)
                setUnitAmbientAnime(15.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            if (btActStatus().buttonReleased)
            {
                btActStatus().attackKind = 16;
                btActStatus().gauge = 0.0f;
            }
        }
        if (btActStatus().attackKind != 16)
            return;
        btActStatus().motion = 16;
        if (btActStatus().attackScale < 60.0f)
        {
            if (motionFrame >= 216.5f && motionFrame < 217.5f)
            {
                if (w.dunRubyShot != -1)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, w.dunRubyShot);
                    w.dunRubyShot = -1;
                }
            }
            if (motionFrame >= 216.5f && motionFrame < 216.9f)
            {
                BattleActionShotRuby(character2, stopped, 1.5f, 0);
                btActStatus().sinceAttack = 0;
                SwordDmgCheck1(1.2f, 0);
                SndSePlay(400, -1, 0);
                SndSePlay(422, -1, 0);
            }
        }
        else
        {
            if (motionFrame >= 216.0f && motionFrame < 217.5f)
            {
                if (w.dunRubyShot != -1)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, w.dunRubyShot);
                    w.dunRubyShot = -1;
                }
            }
            if (!stopped)
            {
                if (motionFrame >= 216.0f && motionFrame < 216.4f)
                {
                    BattleActionShotRuby(character2, stopped, 2.2f, 0);
                    BattleActionShotRuby(character2, stopped, 2.2f, 1);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(1.8f, 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(422, -1, 0);
                }
            }
            else if (motionFrame >= 216.0f && motionFrame < 216.3f)
            {
                BattleActionShotRuby(character2, stopped, 2.2f, 0);
                BattleActionShotRuby(character2, stopped, 2.2f, 1);
                btActStatus().sinceAttack = 0;
                SwordDmgCheck1(1.8f, 0);
                SndSePlay(400, -1, 0);
                SndSePlay(422, -1, 0);
            }
        }
        Float endFrame = Float(character2->motion.motionInfo[16].endFrame);
        if (motionFrame < endFrame - 1.0f)
            return;
        if (motionFrame > endFrame)
            return;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        if (!w.dunTarget)
            return;
        if (stopped)
            return;
        btActStatus().motion = 18;
    }

    // void LoadWeapon2(uint *, uint *, uint *, int, int): the dungeon's weapon model loaded.
    DC_OVERLAY_FUNCTION(dun, 0x1db9840, "LoadWeapon2__FPUiPUiPUiii", void, LoadWeapon2, (Pointer<int> pack, Pointer<int> pack2, Pointer<int> pack3, int pathPrefixe, int reload))
    {
        Frame<0x120> frame;
        Pointer<LoadWeapon2Frame> loadWeapon2Frame(frame + 0x0);
        Pointer<char> text(frame + 0xa0);
        Pointer<char> name(frame + 0xe0);
        World &w = world();
        uint64_t dword = loadWeapon2Table().dword10;
        copyBytes(frame + 0x60, 0x1dc27b0 /* 1, 4, 6, 5 */, 16);
        *AddressOf(loadWeapon2Frame, table[4]).as<uint64_t>() = dword;
        uint64_t chara4And = dunCharaFirstWeapon().chara4And5;
        copyBytes(frame + 0x80, 0x1dc27d0 /* 257, 299, 314, 331 */, 16);
        *AddressOf(loadWeapon2Frame, firstWeapons[4]).as<uint64_t>() = chara4And;
        if (reload)
        {
            CTextureManager_DeleteTextureBlock(TexManager, 29);
            CTextureManager_DeleteTextureBlock(TexManager, 16);
            CTextureManager_CleanUpBuffer(TexManager);
            CTextureManager_CleanUpTextureList(TexManager);
            weaponModelBuffer().used = 0;
            wEffectModelBuffer().used = 0;
        }
        BtGetWeaponNamePath2(text, name, pathPrefixe, 0);
        CCharacter_Initialize(CrashWeapon);
        CCharacter_LoadPackData3(CrashWeapon, pack, name, WeaponModelBuffer, 29, WeaponModelBuffer, 1, 0);
        BtGetWeaponNamePath2(text, name, pathPrefixe, 1);
        CCharacter_Initialize(DefaultWeapon);
        CCharacter_LoadPackData3(DefaultWeapon, pack2, name, WeaponModelBuffer, 29, WeaponModelBuffer, 1, 0);
        int chara = w.dunStatus->chara;
        BtGetWeaponNamePath2(text, name, pathPrefixe, w.dunStatus->charaWeapons[chara].weapons[w.dunStatus->weaponSlots[chara]].weaponId - loadWeapon2Frame->firstWeapons[pathPrefixe]);
        CCharacter_Initialize(MainWeapon);
        CCharacter_LoadPackData3(MainWeapon, pack3, name, WeaponModelBuffer, 29, WeaponModelBuffer, 1, 0);
        EquipWeaponFrame(MainWeapon, pathPrefixe, w.dunWeaponFlag);
        int used = weaponModelBuffer().used;
        wEffectModelBuffer().base = weaponModelBuffer().base + (used << 4);
        wEffectModelBuffer().size = 210000 - charaModelBuffer().used - used;
        wEffectModelBuffer().used = 0;
        MenuWeaponSpSet(w.dunPlayerChara, AddressOf(w.dunStatus, charaWeapons[w.dunStatus->chara].weapons[w.dunStatus->weaponSlots[w.dunStatus->chara]]));
        btActStatus().gauge = 100.0f;
        btActStatus().ozumondPending = 0;
    }

    // void SwordDmgCheck1(float, int): the sword's damage checked against the monsters.
    DC_OVERLAY_FUNCTION(dun, 0x1db9b30, "SwordDmgCheck1__Ffi", void, SwordDmgCheck1, (Float rate, int bonus))
    {
        Frame<0x80> frame;
        Pointer<FVector> direction(frame + 0x40);
        Pointer<FVector> local(frame + 0x50);
        Pointer<FVector> worldPos(frame + 0x60);
        Pointer<FVector> position(frame + 0x70);
        World &w = world();
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int chara = dunStatus->chara;
        int weaponSlots = dunStatus->weaponSlots[chara];
        Float whp = dunStatus->charaWeapons[chara].weapons[weaponSlots].whp;
        Float lowWhp = Float(0.2 * Double(dunStatus->charaWeapons[chara].weapons[weaponSlots].maxWhp));
        int battleSubWeaponDmg = BattleSubWeaponDmg.from(0x1db9bc4)(rate, bonus);
        if (dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId == 272 && dunStatus->charaWeapons[chara].weapons[weaponSlots].whp <= lowWhp && whp >= lowWhp)
        {
            SetWeaponAttachStatus(w.nowWeaponHave);
            dngMessMan().messageId = 184;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
            SndSePlay(111, -1, 0);
            MenuWeaponSpSet(w.dunPlayerChara, AddressOf(dunStatus, charaWeapons[chara].weapons[weaponSlots]));
        }
        if (battleSubWeaponDmg)
        {
            *direction = FVector{0.0f, 1.0f, 0.0f, 1.0f};
            *local = FVector{0.0f, 0.0f, 0.0f, 1.0f};
            sceVu0CopyVector(position, AddressOf(CharaMain, position));
            Pointer<CFrame> frame2 = CFrame_SearchFrame(charaMain().rootFrame, "weapon");
            if (frame2)
            {
                CFrame_GetWorldPosition(frame2, worldPos, local);
                CHitMark_Set(WeaponCrashEffect, worldPos, direction, 4, 1.5f, 0.01f, 0.01f, 0.3f, 32, position->y);
            }
            if (battleSubWeaponDmg == 1)
            {
                EquipWeaponFrame(CrashWeapon, w.dunStatus->chara, w.dunWeaponFlag);
                if (w.dunStatus->chara == 5 || int8_t(w.dunStatus->chara) == 3)
                {
                    w.dunShotEffect = CharaMainEffectCrash;
                    btActStatus().weaponEffectKind = 0;
                    btActStatus().attackRunning = 0;
                }
            }
            if (battleSubWeaponDmg == 2)
            {
                EquipWeaponFrame(DefaultWeapon, w.dunStatus->chara, w.dunWeaponFlag);
                if (w.dunStatus->chara == 5 || int8_t(w.dunStatus->chara) == 3)
                {
                    w.dunShotEffect = CharaMainEffectCrash;
                    btActStatus().weaponEffectKind = 0;
                    btActStatus().attackRunning = 0;
                }
            }
        }
    }

    // void BattleActionOn_Jinn(): the Jinn character's action started.
    DC_OVERLAY_FUNCTION(dun, 0x1dbc8a0, "BattleActionOn_Jinn__Fv", void, BattleActionOn_Jinn, ())
    {
        if (btActStatus().attackRunning)
            return;
        if (fptosi(btActStatus().gauge) != 100)
            return;
        btActStatus().buttonReleased = 0;
        btActStatus().attackScale = 0.0f;
        btActStatus().attackKind = 11;
        btActStatus().attackRunning = 1;
        btActStatus().gauge = 0.0f;
        world().dunBattleTold = 1;
        SndSePlay(400, -1, 0);
    }

    // void BattleActionOn_Ruby(): Ruby's action started.
    DC_OVERLAY_FUNCTION(dun, 0x1dbcf00, "BattleActionOn_Ruby__Fv", void, BattleActionOn_Ruby, ())
    {
        if (btActStatus().attackRunning)
            return;
        if (fptosi(btActStatus().gauge) != 100)
            return;
        btActStatus().buttonReleased = 0;
        btActStatus().attackKind = 11;
        btActStatus().attackRunning = 1;
        btActStatus().gauge = 0.0f;
        btActStatus().attackScale = 0.0f;
        world().dunBattleTold = 1;
    }

    // void EquipWeaponFrame(CCharacter *, int, int): the weapon put on the character's frame, its colour set.
    DC_OVERLAY_FUNCTION(dun, 0x1db9660, "EquipWeaponFrame__FP10CCharacterii", void, EquipWeaponFrame, (Pointer<CCharacter> dunPlayerChara, int chara2, int dunWeaponFlag))
    {
        World &w = world();
        w.dunPlayerChara = dunPlayerChara;
        Pointer<CFrame> frame;
        if (dunWeaponFlag && chara2 == 1)
            frame = CFrame_SearchFrame(charaHand().rootFrame, "pati1");
        else
            frame = CFrame_SearchFrame(charaMain().rootFrame, "weapon");
        if (!frame)
        {
            printf("no weapon frame !!\n");
            return;
        }
        Pointer<CCharacter> dunPlayerChara2 = w.dunPlayerChara;
        dunPlayerChara2->vtable->setPositionXyz(dunPlayerChara2, 0.0f, 0.0f, 0.0f);
        dunPlayerChara2 = w.dunPlayerChara;
        dunPlayerChara2->vtable->setRotationXyz(dunPlayerChara2, 0.0f, 0.0f, 0.0f);
        CFrame_SetReference(w.dunPlayerChara->rootFrame, frame);
        dunPlayerChara2 = w.dunPlayerChara;
        dunPlayerChara2->vtable->step(dunPlayerChara2);
        for (int i = 0; turn(i < 32); i++)
            g_CWeaponFx->words490[i] = 0;
        weaponFx().colorR2 = 64;
        weaponFx().colorR = 64;
        weaponFx().colorG2 = 64;
        weaponFx().colorG = 64;
        weaponFx().colorB2 = 64;
        weaponFx().colorB = 64;
        weaponFx().glowR2 = 6;
        weaponFx().glowR = 6;
        weaponFx().glowG2 = 6;
        weaponFx().glowG = 6;
        weaponFx().glowB2 = 6;
        weaponFx().glowB = 6;
        weaponFx().word520 = 0;
        weaponFx().word524 = 0;
        CWeaponEffect_InitSet(g_CWeaponFx, w.dunPlayerChara->rootFrame, "dcol0", "dcol1");
        SetWeaponColor();
    }

    // void BtLoadMonstor(int): the floor's monsters loaded (dunMonsterData).
    DC_OVERLAY_FUNCTION(dun, 0x1db9330, "BtLoadMonstor__Fi", void, BtLoadMonstor, (int reload))
    {
        World &w = world();
        monstorModelBuffer().used = 0;
        int btUraDungeon = w.btUraDungeon;
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->baseModelCount = 0;
        nowMonstorUnit->currentUnit = 0;
        for (int alloc = 0; turn(alloc < 16); alloc++)
            nowMonstorUnit->allocs[alloc] = MonstorScriptBuffer + alloc;
        nowMonstorUnit->pendingEvent = -1;
        CMonstorUnit_CleanViewMonstor(nowMonstorUnit, btUraDungeon);
        BtSetEventExtendTable();
        for (int i = 0; turn(i < 320); i++)
            CTexAnimeData_Initialize(MonsterTexAnim + i * 88);
        CTextureManager_DeleteTextureBlock(TexManager, 42);
        CTextureManager_DeleteTextureBlock(TexManager, 38);
        CTextureManager_CleanUpBuffer(TexManager);
        CTextureManager_CleanUpTextureList(TexManager);
        LoadFile("dun/etc/atrcol.mds", w.readBuffer, 0);
        wait_now_loading_vsync();
        int collisionModel = LoadCollisionFile2(w.readBuffer, MonstorModelBuffer);
        w.nowMonstorUnit->frame = Pointer<CFrame>(collisionModel);
        Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
        for (int i = 0; turn(i < 5); i++)
            CSHOT_EFFECT_Initialize(AddressOf(dunMonsterData, effects[i]));
        int baseModel = 0;
        Pointer<int> tables;
        if (!reload)
            tables = Element(DunMonsterTables, tables, (BtEnemyLayoutList + w.dunNumber).address);
        else
            tables = Element(DunMonsterTables, tables2, (BtUraEnemyLayoutList + w.dunNumber).address);
        int floor = w.dunStatus->floor;
        for (int i = 0; turn(i < 9); i++)
        {
            if (tables[i * 3 + floor * 28 + 1] == -1)
                break;
            baseModel += CMonstorUnit_SetupBaseModel(w.nowMonstorUnit, baseModel, tables[i * 3 + floor * 28 + 1], 38, MonstorModelBuffer);
        }
        MemoryMapDump();
    }
    DC_OVERLAY_WAITS(dun, 0x1db9330);

    // void DrawTargetLife(): the target's life bar drawn (if the config shows it).
    DC_OVERLAY_FUNCTION(dun, 0x1dbfd10, "DrawTargetLife__Fv", void, DrawTargetLife, ())
    {
        if (!enemyLifeGage().targetSet)
            return;
        if (!enemyLifeGage().barEnabled)
            return;
        Pointer<CSaveData> configData = CSaveData_GetConfigData(world().saveDataPtr);
        if (configData->targetLife)
            return;
        int x = enemyLifeGage().gaugeX - 32;
        enemyLifeGage().gaugeY = (enemyLifeGage().gaugeY >> 1) << 1;
        int w = fptosi(64.0f / Float(enemyLifeGage().lifeMax) * Float(enemyLifeGage().lifeNow));
        if (x >= 577)
            return;
        if (x < 0)
            return;
        if (enemyLifeGage().gaugeY >= 481)
            return;
        if (enemyLifeGage().gaugeY < 0)
            return;
        set2DSpriteC4(0, Rect(x - 1, enemyLifeGage().gaugeY - 1, 66, 6), ELifeB1, ELifeB2, ELifeB1, ELifeB2);
        set2DSpriteC4(0, Rect(x, enemyLifeGage().gaugeY, 64, 4), ELifeN1, ELifeN1, ELifeN1, ELifeN1);
        set2DSpriteC4(0, Rect(x, enemyLifeGage().gaugeY, w, 4), ELife1, ELife2, ELife1, ELife2);
    }

    // EquipReAttach(CCharacter *, int): it calls CFrame::SearchFrame, CFrame::SetReference.
    DC_OVERLAY_FUNCTION(dun, 0x1db9590, "EquipReAttach__FP10CCharacteri", void, EquipReAttach, (Pointer<CCharacter> character2, int redraw))
    {
        Pointer<CFrame> frame;
        if (redraw)
            frame = CFrame_SearchFrame(charaHand().rootFrame, "pati1");
        else
            frame = CFrame_SearchFrame(charaMain().rootFrame, "weapon");
        character2->vtable->setPositionXyz(character2, 0.0f, 0.0f, 0.0f);
        character2->vtable->setRotationXyz(character2, 0.0f, 0.0f, 0.0f);
        CFrame_SetReference(character2->rootFrame, frame);
    }
}
