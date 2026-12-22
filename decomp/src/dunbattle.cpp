// The dungeon's damage checks (BtCheckDamageProc) and motions (motionDrive): their statics left guest RAM for the
// native world (world.h: btDamage..., motion...).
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
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> out(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        Pointer<FVector> vector4(frame + 0xe0);
        Pointer<FVector> vector5(frame + 0xf0);
        Pointer<FVector> vector6(frame + 0x100);
        World &w = world();
        int flag = 0;
        int flag2 = 0;
        if (!w.btDamageSoundWaitSet)
        {
            w.btDamageSoundWait = 0;
            w.btDamageSoundWaitSet = 1;
        }
        int btDamageSoundWait = w.btDamageSoundWait;
        if (btDamageSoundWait > 0)
            w.btDamageSoundWait = btDamageSoundWait - 1;
        if (w.debugStatus.setting50 == 2)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            int chara2 = dunStatus->chara;
            dunStatus->hp[chara2] = uint16_t(dunStatus->hpMax[chara2]);
            return 0;
        }
        if (!btActStatus().hitRecover && !btActStatus().attackGuard)
        {
            sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
            uint64_t heights45 = dunCharaHitHeights().heights45;
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x1dc1b40);
            *AddressOf(btCheckDamageProcFrame, heights[4]).as<uint64_t>() = heights45;
            int hitUser = CCollisionData_CheckHitUser.from(0x1dbb0e0)(w.dunCollision, vector, 1, btCheckDamageProcFrame->heights[w.dunStatus->chara]);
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
                int dunRubyShot = w.dunRubyShot;
                if (dunRubyShot != -1 && w.dunStatus->chara == 3)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                    w.dunRubyShot = -1;
                }
                Pointer<CCollisionData> dunCollision = w.dunCollision;
                int word34 = dunCollision->entries[hitUser].word34;
                Pointer<CDngStatusData> dunStatus = w.dunStatus;
                int defense = dunStatus->defense[dunStatus->chara];
                if (StatusErrCheck(8))
                    defense = defense << 1;
                int hitDmgVol = word34 - defense;
                if (hitDmgVol <= 0)
                    hitDmgVol = 0;
                int tagKind = w.dunCollision->entries[hitUser].tagKind;
                int slot = -1;
                if (tagKind != -1)
                {
                    slot = (tagKind - 200) / 5;
                    Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                    if (slot >= 0 && slot < 16)
                        nowMonstorUnit->slots[slot].hitDmgVol = hitDmgVol;
                    Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
                    nowMonstorUnit2->units[slot].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit2, units[slot]), out);
                }
                int n = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                if (dunCollision->entries[hitUser].attribute & 0x40000 && n < 20 && slot != -1)
                {
                    Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                    int money = dunStatus2->money;
                    if (money >= 11)
                    {
                        int n2 = money / 5;
                        dunStatus2->money -= n2;
                        SndSePlay(223, -1, 0);
                        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                        nowMonstorUnit->slots[slot].dropItem += n2;
                        dngMessMan().messageId = 181;
                        dngMessMan().framesLeft = 180;
                        dngMessMan().altWindow = 0;
                    }
                }
                if (dunCollision->entries[hitUser].attribute & 4096 && n < 65)
                    BtSetStatusErr(8);
                if (dunCollision->entries[hitUser].attribute & 0x100000)
                    BtSetStatusErr(4);
                if (dunCollision->entries[hitUser].attribute & 256 && n < 65)
                {
                    int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 132);
                    if (actItemSlot == -1)
                        BtSetStatusErr(4);
                    else
                    {
                        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                        int activeItemUses = dunStatus2->activeItemUses[actItemSlot] - 1;
                        dunStatus2->activeItemUses[actItemSlot] = activeItemUses;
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
                if (dunCollision->entries[hitUser].attribute & 512 && n < 65)
                {
                    Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                    if (!(dunStatus2->statusErrors[dunStatus2->chara] & 16))
                    {
                        int actItemSlot = CDngStatusData_CheckActItemSlot(dunStatus2, 135);
                        if (actItemSlot == -1)
                        {
                            BtSetStatusErr(16);
                            dngMessMan().messageId = 187;
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                        else
                        {
                            Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
                            int activeItemUses = dunStatus3->activeItemUses[actItemSlot] - 1;
                            dunStatus3->activeItemUses[actItemSlot] = activeItemUses;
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
                if (dunCollision->entries[hitUser].attribute & 1024 && n < 65)
                {
                    Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                    if (!(dunStatus2->statusErrors[dunStatus2->chara] & 32))
                    {
                        int actItemSlot = CDngStatusData_CheckActItemSlot(dunStatus2, 133);
                        if (actItemSlot == -1)
                        {
                            BtSetStatusErr(32);
                            dngMessMan().messageId = 185;
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                        else
                        {
                            Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
                            int activeItemUses = dunStatus3->activeItemUses[actItemSlot] - 1;
                            dunStatus3->activeItemUses[actItemSlot] = activeItemUses;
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
                if (dunCollision->entries[hitUser].attribute & 2048 && n < 65)
                {
                    Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                    if (!(dunStatus2->statusErrors[dunStatus2->chara] & 64))
                    {
                        int actItemSlot = CDngStatusData_CheckActItemSlot(dunStatus2, 134);
                        if (actItemSlot == -1)
                        {
                            BtSetStatusErr(64);
                            dngMessMan().messageId = 186;
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                        else
                        {
                            Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
                            int activeItemUses = dunStatus3->activeItemUses[actItemSlot] - 1;
                            dunStatus3->activeItemUses[actItemSlot] = activeItemUses;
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
                    Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                    hitDmgVol = dunStatus2->hpMax[dunStatus2->chara] >> 1;
                }
                Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                if (dunCollision2->entries[hitUser].word4C == 3)
                {
                    sceVu0CopyVector(vector2, AddressOf(dunCollision2, entries[hitUser]));
                    CGamePad_SetVibration(GamePad, 1, 230, 22);
                    if (btActStatus().attackKind == 9)
                    {
                        sceVu0CopyVector(g_blowVelo, AddressOf(w.dunCollision, entries[hitUser].vec20[0]));
                        velo().velX = blowVelo().x / 10.0f;
                        velo().velZ = blowVelo().z / 10.0f;
                        Pointer<CCollisionData> dunCollision3 = w.dunCollision;
                        if (dunCollision3->entries[hitUser].targetMask != 3)
                            dunCollision3->used[hitUser] = 0;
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
                        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                        CUserStatus_AddNowLife(dunStatus2, dunStatus2->chara, int16_t(0 - hitDmgVol), 10.0f);
                        *vector3 = *Pointer<FVector>(0x1dc2840);
                        uint64_t heights452 = dunCharaHitHeights().heights45;
                        *Pointer<Quad>(frame + 0x130) = *Pointer<Quad>(0x1dc1b40);
                        *AddressOf(btCheckDamageProcFrame, blowHeights[4]).as<uint64_t>() = heights452;
                        btCheckDamageProcFrame->blowPos.y.bits = btCheckDamageProcFrame->blowHeights[w.dunStatus->chara];
                        HitValueEntry(w.dunHitValues, vector3, hitDmgVol, 2, charaMain().rootFrame);
                        sceVu0CopyVector(g_blowVelo, AddressOf(w.dunCollision, entries[hitUser].vec20[0]));
                        unitBlowActionRot(g_blowVelo);
                        Pointer<CCollisionData> dunCollision3 = w.dunCollision;
                        if (dunCollision3->entries[hitUser].targetMask != 3)
                            dunCollision3->used[hitUser] = 0;
                        Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
                        if (hitDmgVol < dunStatus3->hp[dunStatus3->chara])
                        {
                            btActStatus().attackRunning = 5;
                            btActStatus().motion = 6;
                            charaMain().motionFrame = Float(charaMain().keyData->motions[6].startFrame);
                        }
                        else
                        {
                            btActStatus().attackRunning = 4;
                            btActStatus().motion = 4;
                            charaMain().motionFrame = Float(charaMain().keyData->motions[4].startFrame);
                        }
                        w.dunBattleTold = 1;
                        w.dunTarget = 0;
                        btActStatus().hitRecover = 160;
                    }
                }
                Pointer<CCollisionData> dunCollision3 = w.dunCollision;
                int word4C = dunCollision3->entries[hitUser].word4C;
                if (word4C == 2 || word4C == 4)
                {
                    sceVu0CopyVector(vector4, AddressOf(dunCollision3, entries[hitUser]));
                    CGamePad_SetVibration(GamePad, 1, 220, 12);
                    if (flag2)
                    {
                        sceVu0CopyVector(vector5, AddressOf(CharaMain, posX));
                        if (slot != -1)
                        {
                            vector5->x -= out->x;
                            vector5->y = 0.0f;
                            vector5->z -= out->z;
                        }
                        else
                        {
                            vector5->x -= vector4->x;
                            vector5->y = 0.0f;
                            vector5->z -= vector4->z;
                        }
                        sceVu0CopyVector(MyHitPointMark, vector4);
                        myHitPointMark().shown = 1;
                        myHitPointMark().blink = 0;
                        myHitPointMark().timer = 16;
                        velo().velX = vector5->x / 2.0f;
                        velo().velZ = vector5->z / 2.0f;
                        Pointer<CCollisionData> dunCollision4 = w.dunCollision;
                        if (dunCollision4->entries[hitUser].targetMask != 3)
                            dunCollision4->used[hitUser] = 0;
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
                        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                        CUserStatus_AddNowLife(dunStatus2, dunStatus2->chara, int16_t(0 - hitDmgVol), 10.0f);
                        Pointer<CCollisionData> dunCollision4 = w.dunCollision;
                        if (dunCollision4->entries[hitUser].targetMask != 3)
                            dunCollision4->used[hitUser] = 0;
                        *vector6 = *Pointer<FVector>(0x1dc2850);
                        uint64_t heights452 = dunCharaHitHeights().heights45;
                        *Pointer<Quad>(frame + 0x150) = *Pointer<Quad>(0x1dc1b40);
                        *AddressOf(btCheckDamageProcFrame, trapHeights[4]).as<uint64_t>() = heights452;
                        btCheckDamageProcFrame->trapPos.y.bits = btCheckDamageProcFrame->trapHeights[w.dunStatus->chara];
                        HitValueEntry(w.dunHitValues, vector6, hitDmgVol, 2, charaMain().rootFrame);
                        if (!w.btDamageEffectSlotSet)
                        {
                            w.btDamageEffectSlot = 0;
                            w.btDamageEffectSlotSet = 1;
                        }
                        int btDamageEffectSlot = w.btDamageEffectSlot;
                        sceVu0CopyVector(AddressOf(MyHitPointMark, gap000[btDamageEffectSlot * 32]), vector4);
                        AddressOf(MyHitPointMark, gap000[btDamageEffectSlot * 32]).as<CHitPointMark>()->shown = 1;
                        AddressOf(MyHitPointMark, gap000[btDamageEffectSlot * 32]).as<CHitPointMark>()->blink = 0;
                        AddressOf(MyHitPointMark, gap000[btDamageEffectSlot * 32]).as<CHitPointMark>()->timer = 16;
                        int btDamageEffectSlot2 = w.btDamageEffectSlot;
                        if (btDamageEffectSlot2 >= 15)
                            w.btDamageEffectSlot = 0;
                        else
                            w.btDamageEffectSlot = btDamageEffectSlot2 + 1;
                        if (w.dunMoveDist < 0.8f)
                        {
                            btActStatus().attackRunning = 4;
                            btActStatus().motion = 4;
                            charaMain().motionFrame = Float(charaMain().keyData->motions[4].startFrame);
                        }
                        else
                        {
                            btActStatus().attackRunning = 0;
                            btActStatus().motion = 29;
                        }
                        w.dunBattleTold = 1;
                        btActStatus().hitRecover = 80;
                        if (w.dunCollision->entries[hitUser].word4C == 4)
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
        if (w.debugStatus.setting50 > 0)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            int chara2 = dunStatus->chara;
            dunStatus->hp[chara2] = uint16_t(dunStatus->hpMax[chara2]);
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
        Pointer<FVector> position2(frame + 0x50);
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        World &w = world();
        int chara2 = w.dunStatus->chara;
        if (!w.dunAllDraw)
            return;
        if (!w.dunEventMode)
            CMonstorUnit_Step(w.nowMonstorUnit, w.dunPaused | w.dunHudFlag3);
        if (btActStatus().charaOn && edEventInfo().npcDraw)
        {
            sceVu0CopyVector(position2, w.dunMainChara + 544);
            CFrame_GetRotation(w.dunMainChara, out);
            CCharacter_SetPosition(CharaMain, position2);
            CCharacter_SetRotation3(CharaMain, out->x, out->y, out->z);
            int motionFlags = 0;
            if (w.dunBattleTold)
            {
                motionFlags = 4;
                w.dunBattleTold = 0;
            }
            if (!w.dunPaused && !edEventInfo().npcStop && !btActStatus().frozen)
            {
                int motion2 = btActStatus().motion;
                if (btActStatus().lastMotion != motion2)
                {
                    charaMain().motionNo = motion2;
                    charaMain().motionFlags = motionFlags;
                    charaMain().motionOverride = -1.0f;
                    if (chara2 == 1)
                    {
                        Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
                        dunPlayerChara->motionNo = motion2;
                        dunPlayerChara->motionFlags = motionFlags;
                        dunPlayerChara->motionOverride = -1.0f;
                    }
                    btActStatus().lastMotion = btActStatus().motion;
                }
            }
            else
            {
                int motion2 = btActStatus().motion;
                charaMain().motionNo = motion2;
                charaMain().motionFlags = 1;
                charaMain().motionOverride = -1.0f;
                if (chara2 == 1)
                {
                    Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
                    dunPlayerChara->motionNo = motion2;
                    dunPlayerChara->motionFlags = 1;
                    dunPlayerChara->motionOverride = -1.0f;
                }
                btActStatus().lastMotion = -1;
            }
            if (w.dunStatus->chara == 5)
            {
                Pointer<CFrame> frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30a0 /* "tukene1" */);
                Pointer<CFrame> frame3 = CFrame_SearchFrame(charaMain().partFrame, 0x1dc30a8 /* "obj46" */);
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
                charaMain().heldFrame = CFrame_SearchFrame(w.dunMainChara, 0x1dc30b0 /* "jnt2_1" */).address;
                sceVu0CopyVector(AddressOf(CharaMain, gap31C[4]), AddressOf(g_BtActStatus, tipX));
                charaMain().frameHeld = 1;
                charaMain().heldMode = 2;
            }
            else
                charaMain().frameHeld = 0;
            CCharacter_Step(CharaMain);
            if (chara2 == 1)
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
            uint64_t heights45 = dunCharaHitHeights().heights45;
            *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x1dc1b40);
            *AddressOf(motionDriveFrame, heights[4]).as<uint64_t>() = heights45;
            vector->y += motionDriveFrame->heights[w.dunStatus->chara] - 3.0f;
            Pointer<CCharacter> motion2 = AddressOf(vector, x).as<CCharacter>();
            CCharacter_SetPosition(CharaHand, motion2);
            int motionFlags = 0;
            if (w.dunBattleTold)
            {
                motionFlags = 4;
                w.dunBattleTold = 0;
            }
            if (!w.dunPaused && !btActStatus().frozen)
            {
                motion2 = Pointer<CCharacter>(btActStatus().motion);
                if (btActStatus().lastMotion2 != motion2.address)
                {
                    charaHand().motionNo = motion2.address;
                    charaHand().motionFlags = motionFlags;
                    charaHand().motionOverride = -1.0f;
                    if (chara2 == 1)
                    {
                        Pointer<CCharacter> dunPlayerChara = w.dunPlayerChara;
                        dunPlayerChara->motionNo = motion2.address;
                        dunPlayerChara->motionFlags = motionFlags;
                        dunPlayerChara->motionOverride = -1.0f;
                    }
                    btActStatus().lastMotion2 = btActStatus().motion;
                }
            }
            else
            {
                int motion3 = btActStatus().motion;
                charaHand().motionNo = motion3;
                charaHand().motionFlags = 1;
                charaHand().motionOverride = -1.0f;
                if (chara2 == 1)
                {
                    motion2 = w.dunPlayerChara;
                    motion2->motionNo = motion3;
                    motion2->motionFlags = 1;
                    motion2->motionOverride = -1.0f;
                }
                btActStatus().lastMotion2 = -1;
            }
            if (chara2 == 1)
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
                    int n = i * 33;
                    Pointer<CNPCharacter> nPCharacter(n * 160 + NPCUnit.address);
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
            int chara3 = dunStatus->chara;
            int weaponSlot = dunStatus->weaponSlots[chara3];
            if (dunStatus->charaWeapons[chara3].weapons[weaponSlot].whp <= 10.0f)
            {
                int weaponSlot2 = int8_t(chara3);
                if (dunStatus->charaWeapons[weaponSlot2].weapons[dunStatus->weaponSlots[weaponSlot2]].weaponId != defWeapon_6[weaponSlot2])
                {
                    if (!w.motionSoundWaitSet)
                    {
                        w.motionSoundWait = 0;
                        w.motionSoundWaitSet = 1;
                    }
                    int whp = fptosi(dunStatus->charaWeapons[chara3].weapons[weaponSlot].whp);
                    int motionSoundWait = whp * 10;
                    if (motionSoundWait < 11)
                        motionSoundWait = 10;
                    int motionSoundWait2 = w.motionSoundWait;
                    if (motionSoundWait2 <= 0)
                    {
                        w.motionSoundWait = motionSoundWait;
                        SndSePlay(22, -1, 0);
                    }
                    else
                        w.motionSoundWait = motionSoundWait2 - 1;
                }
            }
        }
        if (btActStatus().charaOn && edEventInfo().npcDraw)
            CCharacter_ClothStep(CharaMain, 0);
        if (!btActStatus().word6C)
        {
            Pointer<CCamera> dunCamera = w.dunCamera;
            dunCamera->vtable->step(dunCamera, 1);
        }
        if (w.btWaterSplashed)
        {
            CCharacter_Step(Water_Splash);
            Float f = Float(waterSplash().keyData->motions[0].endFrame);
            Float motionFrame = waterSplash().motionFrame;
            if (motionFrame >= f - 0.5f && motionFrame < f)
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
        int holdFrames = dngMessMan().holdFrames;
        if (holdFrames > 0)
            dngMessMan().holdFrames = holdFrames - 1;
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
                    Float vecScale = dunCollision->entries[entry].vecScale;
                    if (0.0f != vecScale)
                    {
                        int n = int(AddressOf(dunCollision, entries[entry].vec10[0]).address);
                        sceVu0ScaleVectorXYZ(n, n, vecScale);
                    }
                }
            }
        }
        if (StatusErrCheck(4) || StatusErrCheck(8))
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            int chara3 = dunStatus->chara;
            if (dunStatus->statusTimers[chara3] > 0)
            {
                int statusTimer = int8_t(chara3);
                dunStatus->statusTimers[statusTimer]--;
                Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
                int chara4 = dunStatus2->chara;
                if (!dunStatus2->statusTimers[chara4])
                {
                    dunStatus2->statusErrors[int8_t(chara4)] = 0;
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
            Float f = Float(w.nowWeaponHave->speed) / 30.0f;
            if (StatusErrCheck(64))
                f /= 2.0f;
            if (StatusErrCheck(8))
                f *= 2.0f;
            if (f < 1.0f)
                f = 1.0f;
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            if (!dunStatus->chara)
            {
                if (!btActStatus().gaugeGainBlock)
                    f *= 0.25f;
                else
                    f = 0.0f;
                btActStatus().gaugeGainBlock = 0;
            }
            if (dunStatus->chara == 4)
            {
                if (!btActStatus().gaugeGainBlock)
                    f *= 0.25f;
                else
                    f = 0.0f;
                btActStatus().gaugeGainBlock = 0;
            }
            int chara3 = dunStatus->chara;
            if (chara3 == 5)
            {
                if (btActStatus().weaponEffectKind != 1)
                {
                    if (!btActStatus().ozumondPending)
                        f = 0.0f;
                    else
                        f *= 0.5f;
                }
                else
                    f *= 1.5f;
            }
            if (int8_t(chara3) == 1)
                f *= 1.5f;
            if (int8_t(chara3) == 3)
                f *= 1.5f;
            Float gauge = btActStatus().gauge + f;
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
        int chara3 = dunStatus->chara;
        Float waterMax = dunStatus->waterMax[chara3];
        Float water = dunStatus->water[chara3];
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
                int chara4 = dunStatus->chara;
                if (dunStatus->hp[chara4] > 0)
                    CUserStatus_AddNowLife(dunStatus, int8_t(chara4), 1, 255.0f);
            }
            w.motionRegenFrames = 0;
        }
        CUserStatus_Step.from(0x1db829c)(w.dunStatus, 0);
        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
        CDngMessageMan_SetStatus_Dry(g_DngMessMan, waterMax, water, dunStatus2->water[dunStatus2->chara]);
        BtStatusAlarmAnime();
        for (int teigiFrameAnimCount = 0; turn(teigiFrameAnimCount < w.teigiFrameAnimCount); teigiFrameAnimCount++)
            ObjAnimePlay(FrameObjAnim + teigiFrameAnimCount);
        Pointer<DngMap> nowDngMap = w.nowDngMap;
        CFireOmni_FireStep(AddressOf(nowDngMap, gap048[8]));
        CFireOmni_RasterStep(AddressOf(nowDngMap, gap048[8]));
        CWeaponEffect_Step(g_CWeaponFx);
        for (int i = 0; turn(i < 4); i++)
            CWeaponElement_Step(CWeaponElFx + i * 1984);
        for (int i = 0; turn(i < 32); i++)
            CHitValue_Step(HitValue + i * 96);
        CMainItemModel_Step(g_mainItemModel);
        CHitMark_Step(WeaponCrashEffect);
        for (int i = 0; turn(i < 16); i++)
        {
            int n = i * 17;
            CHitMark_Step(HitMark + n * 96);
            int n2 = i << 5;
            CHitPointMark_Step(n2 + HitPointMark.address);
            CHitPointMark_Step(n2 + MyHitPointMark.address);
        }
        if (w.dunSeStopped)
        {
            CCharacter_Step(NewChangeFx);
            Float endFrame = Float(newChangeFx().keyData->motions[0].endFrame);
            Float motionFrame = newChangeFx().motionFrame;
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
        int position = CRandomItem_CheckPosition(w.dunRandomItem);
        Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
        int money = dunStatus3->money + position;
        if (money >= 65535)
            dunStatus3->money = 65535;
        else
            dunStatus3->money = money;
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
        Pointer<FVector> out(frame + 0x80);
        Pointer<FVector> direction(frame + 0x90);
        Pointer<FVector> local(frame + 0xa0);
        Pointer<FVector> out2(frame + 0xb0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> local2(frame + 0xd0);
        World &w = world();
        Float motionFrame = c->motionFrame;
        int attack = w.nowWeaponHave->attack;
        if (StatusErrCheck(8))
            attack = attack << 1;
        if (btActStatus().attackKind == 11)
        {
            if (!CGamePad_On(GamePad, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 11;
            Float f = Float(c->keyData->motions[11].endFrame);
            if (motionFrame >= f - 2.0f && motionFrame <= f)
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
                    *local = *Pointer<FVector>(0x1dc28c0);
                    Pointer<CFrame> frame2 = CFrame_SearchFrame(w.dunPlayerChara->rootFrame, 0x1dc3398 /* "eff30" */);
                    if (frame2)
                    {
                        CFrame_GetWorldPosition(frame2, out, local);
                        if (!w.dunTarget)
                        {
                            Pointer<FVector> rotation = CObject_GetRotation(CharaMain);
                            setShotVector(direction, 5.0f, rotation->y, 0.0f);
                        }
                        else
                        {
                            direction->x = btActStatus().tipX - out->x;
                            direction->y = btActStatus().tipY - out->y;
                            direction->z = btActStatus().tipZ - out->z;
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
                                int n = dunShots.address + (i << 4);
                                sceVu0CopyVector(n + 64, out);
                                sceVu0CopyVector(n + 448, direction);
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
                *local2 = *Pointer<FVector>(0x1dc28d0);
                Pointer<CFrame> frame2 = CFrame_SearchFrame(w.dunPlayerChara->rootFrame, 0x1dc3398 /* "eff30" */);
                if (frame2)
                {
                    CFrame_GetWorldPosition(frame2, out2, local2);
                    setShotVector(vector, 3.5f, w.dunEyeYaw, w.dunEyePitch);
                    Pointer<CShot> dunShots = w.dunShots;
                    for (int i = 0; turn(i < 12); i++)
                    {
                        if (!dunShots->active[i])
                        {
                            int n = dunShots.address + (i << 4);
                            sceVu0CopyVector(n + 64, out2);
                            sceVu0CopyVector(n + 448, vector);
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
            Float f = Float(c->keyData->motions[13].endFrame);
            if (motionFrame >= f - 2.0f && motionFrame <= f)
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
        if (!CGamePad_On(GamePad, w.dunActionButton))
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
        uint64_t chara4And5 = drinkFrame().chara4And5;
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x1dc28a0);
        *AddressOf(battleActionDrinkFrame, drinkFrames[4]).as<uint64_t>() = chara4And5;
        btActStatus().motion = 28;
        Float drinkFrames = battleActionDrinkFrame->drinkFrames[w.dunStatus->chara];
        Float motionFrame = charaMain().motionFrame;
        if (motionFrame >= drinkFrames && motionFrame < 0.3f + drinkFrames)
            SndSePlay(151, -1, 0);
        if (motionFrame >= 10.0f + drinkFrames && motionFrame < 10.3f + drinkFrames)
        {
            setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            SndSePlay(19, -1, 0);
        }
        Float f = Float(charaMain().keyData->motions[28].endFrame);
        Float motionFrame2 = charaMain().motionFrame;
        if (motionFrame2 < f - 1.0f)
            return;
        if (motionFrame2 > f)
            return;
        usedActiveItem(w.dunStatus, g_activeItem->itemIds[int(activeItem().selectedSlot)]);
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int dunItemSlot = w.dunItemSlot;
        if (dunStatus->slotCounts[dunItemSlot - 1] == 1)
        {
            dunStatus->slotItems[dunItemSlot - 1] = -1;
            dunStatus->slotCounts[w.dunItemSlot - 1] = 0;
        }
        else
            dunStatus->slotCounts[dunItemSlot - 1]--;
        int modelHandle = activeItem().modelHandle;
        if (modelHandle != -1)
            CMainItemModel_DeleteModel(activeItem().modelMan, modelHandle);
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
    DC_OVERLAY_FUNCTION(dun, 0x1dbcf80, "BattleActionShotRuby__FP10CCharacterifi", void, BattleActionShotRuby, (Pointer<CCharacter> character2, int a1, Float a2, int a3))
    {
        Frame<0x70> frame;
        Pointer<FVector> local(frame + 0x60);
        World &w = world();
        Pointer<WeaponHave> nowWeaponHave = w.nowWeaponHave;
        int element = nowWeaponHave->element;
        int damages = fptosi(Float((nowWeaponHave->attack >> 1) + (nowWeaponHave->magic >> 1)) * a2);
        if (StatusErrCheck(8))
            damages = damages << 1;
        if (a3)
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
        if (a1)
        {
            *local = *Pointer<FVector>(0x1dc28e0);
            CFrame_GetWorldPosition(CFrame_SearchFrame(character2->rootFrame, 0x1dc30e0 /* "weapon" */), ruby_effect_pos, local);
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
        getFramePos(character2->rootFrame, 0x1dc30e0 /* "weapon" */, ruby_effect_pos);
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
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> out(frame + 0x90);
        Pointer<FVector> local(frame + 0xa0);
        Pointer<FVector> direction(frame + 0xb0);
        Pointer<FVector> out2(frame + 0xc0);
        Pointer<FVector> local2(frame + 0xd0);
        World &w = world();
        Float angle2 = CCameraFollow_GetAngle(w.dunCamera);
        if (btActStatus().attackRunning == 2)
        {
            if (bombInfo().aiming)
            {
                if (CGamePad_On(GamePad, 128))
                {
                    Float lXf = CGamePad_GetLXf(GamePad);
                    Float lYf = CGamePad_GetLYf(GamePad);
                    sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
                    uint64_t cos2 = cos(fptodp(angle2));
                    uint64_t dpmul2 = dpmul(fptodp(lXf), cos2);
                    uint64_t dpadd2 = dpadd(fptodp(bombInfo().targetX), dpmul2);
                    vector2->x = dptofp(dpadd(dpadd2, fptodp(lYf * sinf(angle2))));
                    uint64_t cos3 = cos(fptodp(angle2));
                    uint64_t dpmul3 = dpmul(fptodp(lYf), cos3);
                    uint64_t dpadd3 = dpadd(fptodp(bombInfo().targetZ), dpmul3);
                    vector2->z = dptofp(dpsub(dpadd3, fptodp(lXf * sinf(angle2))));
                    vector2->y = bombInfo().targetY;
                    vector2->w = 1.0f;
                    Float distVector = DistVector2(vector2, vector);
                    if (distVector >= 30.0f && distVector <= 120.0f)
                        sceVu0CopyVector(g_BombInfo, vector2);
                    Float atan2f2 = atan2f(vector2->x - vector->x, vector2->z - vector->z);
                    Float unitRotation2 = unitRotation(w.dunMainChara, atan2f2);
                    CFrame_SetRotation(w.dunMainChara, 0.0f, unitRotation2, 0.0f);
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
                uint64_t chara4And5 = throwReleaseFrame().chara4And5;
                *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x1dc2860);
                *AddressOf(battleActionThlowFrame, releaseFrames[4]).as<uint64_t>() = chara4And5;
                Float motionFrame = charaMain().motionFrame;
                if (motionFrame >= battleActionThlowFrame->releaseFrames[w.dunStatus->chara] && motionFrame <= Float(charaMain().keyData->motions[27].endFrame))
                {
                    SndSePlay(150, -1, 0);
                    Pointer<CDngStatusData> dunStatus = w.dunStatus;
                    int dunItemSlot = w.dunItemSlot;
                    if (dunStatus->slotCounts[dunItemSlot - 1] == 1)
                    {
                        dunStatus->slotItems[dunItemSlot - 1] = -1;
                        dunStatus->slotCounts[w.dunItemSlot - 1] = 0;
                    }
                    else
                        dunStatus->slotCounts[dunItemSlot - 1]--;
                    if (!w.dunTarget)
                    {
                        int modelHandle = activeItem().modelHandle;
                        if (modelHandle != -1)
                            CMainItemModel_DeleteModel(activeItem().modelMan, modelHandle);
                        activeItem().modelHandle = -1;
                        *local = *Pointer<FVector>(0x1dc2880);
                        CFrame_GetWorldPosition(CFrame_SearchFrame(charaMain().rootFrame, 0x1dc3390 /* "item" */), out, local);
                        DistVector2(out, g_BombInfo);
                        ParabolicInitialVector(vector3, out, g_BombInfo, 0.12f, 20.0f);
                        sceVu0ScaleVectorXYZ(vector3, vector3, 0.8f);
                        if (activeItem().modelHandle == -1)
                            CMainItemModel_SetThrowModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)], out, vector3);
                        bombInfo().throwStep++;
                    }
                    else
                    {
                        int modelHandle = activeItem().modelHandle;
                        if (modelHandle != -1)
                            CMainItemModel_DeleteModel(activeItem().modelMan, modelHandle);
                        activeItem().modelHandle = -1;
                        *local2 = *Pointer<FVector>(0x1dc2890);
                        Pointer<CFrame> frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc3390 /* "item" */);
                        if (frame2)
                            CFrame_GetWorldPosition(frame2, out2, local2);
                        direction->x = btActStatus().tipX - out2->x;
                        direction->y = 5.0f + (btActStatus().tipY - out2->y);
                        direction->z = btActStatus().tipZ - out2->z;
                        sceVu0Normalize(direction, direction);
                        direction->x *= 4.5f;
                        direction->y *= 4.5f;
                        direction->z *= 4.5f;
                        if (activeItem().modelHandle == -1)
                            CMainItemModel_SetThrowModel(activeItem().modelMan, g_activeItem->slotModels[int(activeItem().selectedSlot)], out2, direction);
                        bombInfo().throwStep++;
                    }
                }
                btActStatus().motion = 27;
            }
            if (bombInfo().throwStep == 2)
            {
                btActStatus().motion = 27;
                Float f = Float(charaMain().keyData->motions[27].endFrame);
                Float motionFrame = charaMain().motionFrame;
                if (motionFrame >= f - 2.0f && motionFrame <= f)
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
    DC_OVERLAY_FUNCTION(dun, 0x1dbd350, "BattleActionPlay_Ruby__FP10CCharacteri", void, BattleActionPlay_Ruby, (Pointer<CCharacter> character2, int a1))
    {
        Frame<0x90> frame;
        Pointer<FVector> out(frame + 0x50);
        Pointer<FVector> out2(frame + 0x60);
        Pointer<FVector> out3(frame + 0x70);
        Pointer<FVector> out4(frame + 0x80);
        World &w = world();
        Float motionFrame = character2->motionFrame;
        int element = w.nowWeaponHave->element;
        if (btActStatus().attackKind == 11)
        {
            if (!CGamePad_On(GamePad, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 11;
            w.dunRubyShot = -1;
            if (!a1)
            {
                if (motionFrame >= 126.0f && motionFrame < 126.3f && !btActStatus().buttonReleased)
                {
                    btActStatus().motion = 14;
                    btActStatus().attackKind = 14;
                    btActStatus().attackScale = 0.0f;
                    Pointer<CFrame> frame2 = CFrame_SearchFrame(character2->rootFrame, 0x1dc3390 /* "item" */);
                    w.dunRubyShot = CSHOT_EFFECT_Set(w.dunShotEffect, out, out2, 3, element, 0, frame2, 0);
                    CSHOT_EFFECT_SetLoop(w.dunShotEffect, 1);
                }
                if (motionFrame >= 128.0f && motionFrame < 128.3f)
                {
                    BattleActionShotRuby(character2, a1, 1.0f, 0);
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
                    Pointer<CFrame> frame2 = CFrame_SearchFrame(character2->rootFrame, 0x1dc3390 /* "item" */);
                    w.dunRubyShot = CSHOT_EFFECT_Set(w.dunShotEffect, out3, out4, 3, element, 0, frame2, 0);
                    CSHOT_EFFECT_SetLoop(w.dunShotEffect, 1);
                }
                if (motionFrame >= 128.0f && motionFrame < 128.3f)
                {
                    BattleActionShotRuby(character2, a1, 1.0f, 0);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(0.8f, 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(420, -1, 0);
                }
            }
            Float f = Float(character2->keyData->motions[11].endFrame);
            if (motionFrame >= f - 1.0f && motionFrame <= f)
            {
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                if (w.dunTarget && !a1)
                    btActStatus().motion = 18;
            }
        }
        if (btActStatus().attackKind == 14)
        {
            if (!CGamePad_On(GamePad, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 14;
            SndSeSeqPlayStop(403, 5, 0);
            Float attackScale = btActStatus().attackScale + 1.0f;
            btActStatus().attackScale = attackScale;
            if (attackScale >= 60.0f)
                btActStatus().attackScale = 60.0f;
            Float attackScale2 = btActStatus().attackScale;
            if (attackScale2 >= 58.0f && attackScale2 < 58.5f)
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
                int dunRubyShot = w.dunRubyShot;
                if (dunRubyShot != -1)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                    w.dunRubyShot = -1;
                }
            }
            if (motionFrame >= 216.5f && motionFrame < 216.9f)
            {
                BattleActionShotRuby(character2, a1, 1.5f, 0);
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
                int dunRubyShot = w.dunRubyShot;
                if (dunRubyShot != -1)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                    w.dunRubyShot = -1;
                }
            }
            if (!a1)
            {
                if (motionFrame >= 216.0f && motionFrame < 216.4f)
                {
                    BattleActionShotRuby(character2, a1, 2.2f, 0);
                    BattleActionShotRuby(character2, a1, 2.2f, 1);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(1.8f, 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(422, -1, 0);
                }
            }
            else if (motionFrame >= 216.0f && motionFrame < 216.3f)
            {
                BattleActionShotRuby(character2, a1, 2.2f, 0);
                BattleActionShotRuby(character2, a1, 2.2f, 1);
                btActStatus().sinceAttack = 0;
                SwordDmgCheck1(1.8f, 0);
                SndSePlay(400, -1, 0);
                SndSePlay(422, -1, 0);
            }
        }
        Float f = Float(character2->keyData->motions[16].endFrame);
        if (motionFrame < f - 1.0f)
            return;
        if (motionFrame > f)
            return;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        if (!w.dunTarget)
            return;
        if (a1)
            return;
        btActStatus().motion = 18;
    }

    // void LoadWeapon2(uint *, uint *, uint *, int, int): the dungeon's weapon model loaded.
    DC_OVERLAY_FUNCTION(dun, 0x1db9840, "LoadWeapon2__FPUiPUiPUiii", void, LoadWeapon2, (Pointer<int> pack, Pointer<int> pack2, Pointer<int> pack3, int pathPrefixe, int a4))
    {
        Frame<0x120> frame;
        Pointer<LoadWeapon2Frame> loadWeapon2Frame(frame + 0x0);
        Pointer<char> text(frame + 0xa0);
        Pointer<char> name(frame + 0xe0);
        World &w = world();
        uint64_t dword10 = loadWeapon2Table().dword10;
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x1dc27b0);
        *AddressOf(loadWeapon2Frame, table[4]).as<uint64_t>() = dword10;
        uint64_t chara4And5 = dunCharaFirstWeapon().chara4And5;
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x1dc27d0);
        *AddressOf(loadWeapon2Frame, firstWeapons[4]).as<uint64_t>() = chara4And5;
        if (a4)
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
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int chara2 = dunStatus->chara;
        BtGetWeaponNamePath2(text, name, pathPrefixe, dunStatus->charaWeapons[chara2].weapons[dunStatus->weaponSlots[chara2]].weaponId - loadWeapon2Frame->firstWeapons[pathPrefixe]);
        CCharacter_Initialize(MainWeapon);
        CCharacter_LoadPackData3(MainWeapon, pack3, name, WeaponModelBuffer, 29, WeaponModelBuffer, 1, 0);
        EquipWeaponFrame(MainWeapon, pathPrefixe, w.dunWeaponFlag);
        int used = weaponModelBuffer().used;
        wEffectModelBuffer().base = weaponModelBuffer().base + (used << 4);
        wEffectModelBuffer().size = 210000 - charaModelBuffer().used - used;
        wEffectModelBuffer().used = 0;
        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
        int chara3 = dunStatus2->chara;
        int weaponSlots = dunStatus2->weaponSlots[chara3];
        MenuWeaponSpSet(w.dunPlayerChara, AddressOf(dunStatus2, charaWeapons[chara3].weapons[weaponSlots]));
        btActStatus().gauge = 100.0f;
        btActStatus().ozumondPending = 0;
    }

    // void SwordDmgCheck1(float, int): the sword's damage checked against the monsters.
    DC_OVERLAY_FUNCTION(dun, 0x1db9b30, "SwordDmgCheck1__Ffi", void, SwordDmgCheck1, (Float a0, int half))
    {
        Frame<0x80> frame;
        Pointer<FVector> direction(frame + 0x40);
        Pointer<FVector> local(frame + 0x50);
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        World &w = world();
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int chara2 = dunStatus->chara;
        int weaponSlots = dunStatus->weaponSlots[chara2];
        Float whp = dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp;
        uint64_t litodp2 = litodp(dunStatus->charaWeapons[chara2].weapons[weaponSlots].maxWhp);
        Float dptofp2 = dptofp(dpmul(0x3fc999999999999a, litodp2));
        int battleSubWeaponDmg = BattleSubWeaponDmg.from(0x1db9bc4)(a0, half);
        if (dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId == 272 && dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp <= dptofp2 && whp >= dptofp2)
        {
            SetWeaponAttachStatus(w.nowWeaponHave);
            dngMessMan().messageId = 184;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
            SndSePlay(111, -1, 0);
            MenuWeaponSpSet(w.dunPlayerChara, AddressOf(dunStatus, charaWeapons[chara2].weapons[weaponSlots]));
        }
        if (battleSubWeaponDmg)
        {
            *direction = *Pointer<FVector>(0x1dc27f0);
            *local = *Pointer<FVector>(0x1dc2800);
            sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
            Pointer<CFrame> frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30e0 /* "weapon" */);
            if (frame2)
            {
                CFrame_GetWorldPosition(frame2, out, local);
                CHitMark_Set(WeaponCrashEffect, out, direction, 4, 1.5f, 0.01f, 0.01f, 0.3f, 32, vector->y);
            }
            if (battleSubWeaponDmg == 1)
            {
                EquipWeaponFrame(CrashWeapon, w.dunStatus->chara, w.dunWeaponFlag);
                int chara3 = w.dunStatus->chara;
                if (chara3 == 5 || int8_t(chara3) == 3)
                {
                    w.dunShotEffect = CharaMainEffectCrash;
                    btActStatus().weaponEffectKind = 0;
                    btActStatus().attackRunning = 0;
                }
            }
            if (battleSubWeaponDmg == 2)
            {
                EquipWeaponFrame(DefaultWeapon, w.dunStatus->chara, w.dunWeaponFlag);
                int chara3 = w.dunStatus->chara;
                if (chara3 == 5 || int8_t(chara3) == 3)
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
        Pointer<CFrame> frame2;
        if (dunWeaponFlag && chara2 == 1)
            frame2 = CFrame_SearchFrame(charaHand().rootFrame, 0x1dc30d8 /* "pati1" */);
        else
            frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30e0 /* "weapon" */);
        if (!frame2)
        {
            printf(0x1dc30f0 /* "no weapon frame !!\n" */);
            return;
        }
        Pointer<CCharacter> dunPlayerChara2 = w.dunPlayerChara;
        dunPlayerChara2->vtable->setPositionXyz(dunPlayerChara2, 0.0f, 0.0f, 0.0f);
        Pointer<CCharacter> dunPlayerChara3 = w.dunPlayerChara;
        dunPlayerChara3->vtable->setRotationXyz(dunPlayerChara3, 0.0f, 0.0f, 0.0f);
        CFrame_SetReference(w.dunPlayerChara->rootFrame, frame2);
        Pointer<CCharacter> dunPlayerChara4 = w.dunPlayerChara;
        dunPlayerChara4->vtable->step(dunPlayerChara4);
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
        CWeaponEffect_InitSet(g_CWeaponFx, w.dunPlayerChara->rootFrame, 0x1dc2f98 /* "dcol0" */, 0x1dc2fa0 /* "dcol1" */);
        SetWeaponColor();
    }

    // void BtLoadMonstor(int): the floor's monsters loaded (dunMonsterData).
    DC_OVERLAY_FUNCTION(dun, 0x1db9330, "BtLoadMonstor__Fi", void, BtLoadMonstor, (int a0))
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
        LoadFile(0x1dc30c0 /* "dun/etc/atrcol.mds" */, w.readBuffer, 0);
        wait_now_loading_vsync();
        int loadCollisionFile = LoadCollisionFile2(w.readBuffer, MonstorModelBuffer);
        w.nowMonstorUnit->frame = Pointer<CFrame>(loadCollisionFile);
        Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
        for (int i = 0; turn(i < 5); i++)
            CSHOT_EFFECT_Initialize(AddressOf(dunMonsterData, effects[i]));
        int i = 0;
        Pointer<int> tables;
        if (!a0)
            tables = Element(DunMonsterTables, tables, (BtEnemyLayoutList + w.dunNumber).address);
        else
            tables = Element(DunMonsterTables, tables2, (BtUraEnemyLayoutList + w.dunNumber).address);
        int floor2 = w.dunStatus->floor;
        for (int i2 = 0; turn(i2 < 9); i2++)
        {
            int n = tables[i2 * 3 + floor2 * 28 + 1];
            if (n == -1)
                break;
            i += CMonstorUnit_SetupBaseModel(w.nowMonstorUnit, i, n, 38, MonstorModelBuffer);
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
        int gaugeY = enemyLifeGage().gaugeY;
        if (gaugeY >= 481)
            return;
        if (gaugeY < 0)
            return;
        set2DSpriteC4(0, Rect(x - 1, gaugeY - 1, 66, 6), ELifeB1, ELifeB2, ELifeB1, ELifeB2);
        int gaugeY2 = enemyLifeGage().gaugeY;
        set2DSpriteC4(0, Rect(x, gaugeY2, 64, 4), ELifeN1, ELifeN1, ELifeN1, ELifeN1);
        int gaugeY3 = enemyLifeGage().gaugeY;
        set2DSpriteC4(0, Rect(x, gaugeY3, w, 4), ELife1, ELife2, ELife1, ELife2);
    }

    // EquipReAttach(CCharacter *, int): it calls CFrame::SearchFrame, CFrame::SetReference.
    DC_OVERLAY_FUNCTION(dun, 0x1db9590, "EquipReAttach__FP10CCharacteri", void, EquipReAttach, (Pointer<CCharacter> character2, int a1))
    {
        Pointer<CFrame> frame2;
        if (a1)
            frame2 = CFrame_SearchFrame(charaHand().rootFrame, 0x1dc30d8 /* "pati1" */);
        else
            frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30e0 /* "weapon" */);
        character2->vtable->setPositionXyz(character2, 0.0f, 0.0f, 0.0f);
        character2->vtable->setRotationXyz(character2, 0.0f, 0.0f, 0.0f);
        CFrame_SetReference(character2->rootFrame, frame2);
    }
}
