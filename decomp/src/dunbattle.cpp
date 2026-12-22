// The dungeon's damage checks (BtCheckDamageProc) and motions (motionDrive): their statics left guest RAM for the
// native world (world.h: btDamage..., motion...).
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

    // void BtCheckDamageProc(): the dungeon's damage checks for a frame: the hit wait counted down
    // (btDamageSoundWait, a function static); the party's state (its status errors: BtSetStatusErr), the active
    // items used up when their slot runs out (CDngStatusData::CheckActItemSlot, DelActiveItem, their system message),
    // the life added (CUserStatus::AddNowLife), the hit sound 0xA2 (SndSePlay, then 30 frames' wait), the units'
    // ambient animation, the hit values (HitValueEntry into the ring at 0x1EC4940: btDamageEffectSlot, 16 slots of
    // 32 bytes, a function static). Its statics left guest RAM for the native world (world.h: btDamage...).
    DC_OVERLAY_FUNCTION(dun, 0x1dbafd0, "BtCheckDamageProc__Fv", int, BtCheckDamageProc, ())
    {
        Frame<0x170> frame;
        World &w = world();
        int n = 0;
        int n2 = 0;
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
            Pointer<CDngStatusData> dunStatus(w.dunStatus);
            Pointer<CDngStatusData> dngStatusData((int8_t(dunStatus->chara) << 1) + dunStatus.address);
            dngStatusData->hp[0] = dngStatusData->hpMax[0];
            return 0;
        }
        if (!btActStatus().hitRecover && !btActStatus().attackGuard)
        {
            sceVu0CopyVector(frame + 0xa0, 0x1ea1d30);
            int n3 = frame + 0x110;
            uint64_t heights45 = dunCharaHitHeights().heights45;
            *Pointer<Quad>(n3) = *Pointer<Quad>(0x1dc1b40);
            *Pointer<uint64_t>(n3 + 16) = heights45;
            int hitUser = CCollisionData_CheckHitUser(w.dunCollision, frame + 0xa0, 1, asFloat(Pointer<BtCheckDamageProcFrame>(frame + 0)->heights[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]));
            if (hitUser != -1)
            {
                n = 1;
                if (btActStatus().attackRunning == 6)
                    n2 = 1;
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
                btActStatus().lungeSpeed = 0;
                btActStatus().ozumondPending = 0;
                btActStatus().gauge = Float(100.0f).bits;
                w.dunHudFlag3 = 0;
                w.dunHudFlag4 = 0;
                int dunRubyShot = w.dunRubyShot;
                if (dunRubyShot != -1 && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 3)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                    w.dunRubyShot = -1;
                }
                int n4 = hitUser * 160;
                Pointer<CollisionEntry> collisionEntry(w.dunCollision + n4);
                int word34 = collisionEntry->word34;
                Pointer<CDngStatusData> dunStatus2(w.dunStatus);
                int defense = dunStatus2->defense[int8_t(dunStatus2->chara)];
                if (StatusErrCheck(8))
                    defense = defense << 1;
                int n5 = word34 - defense;
                if (n5 <= 0)
                    n5 = 0;
                int n6 = *Pointer<uint32_t>(n4 + w.dunCollision + 88);
                int n7 = -1;
                if (n6 != -1)
                {
                    n7 = (n6 - 200) / 5;
                    int nowMonstorUnit = w.nowMonstorUnit;
                    if (n7 >= 0 && n7 < 16)
                    {
                        int n8 = n7 * 5;
                        Member(MonsterSlot, hitDmgVol, uint32_t(n8 * 80 + nowMonstorUnit + 0x1e490)) = n5;
                    }
                    Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + n7 * 13584 + 0x1fcd0);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0xb0));
                }
                int fptosi2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                if (collisionEntry->attribute & 0x40000 && fptosi2 < 20 && n7 != -1)
                {
                    Pointer<CDngStatusData> dunStatus3(w.dunStatus);
                    int n9 = dunStatus3.address + 17222;
                    int money = dunStatus3->money;
                    if (money >= 11)
                    {
                        int n10 = money / 5;
                        Member(CDngStatusData, money, uint32_t(n9)) -= n10;
                        SndSePlay(223, -1, 0);
                        int n11 = n7 * 5;
                        int n12 = n11 * 80 + w.nowMonstorUnit;
                        Member(MonsterSlot, dropItem, uint32_t(n12 + 0x1e40c)) += n10;
                        dngMessMan().messageId = 181;
                        dngMessMan().framesLeft = 180;
                        dngMessMan().altWindow = 0;
                    }
                }
                if (collisionEntry->attribute & 4096 && fptosi2 < 65)
                    BtSetStatusErr(8);
                if (collisionEntry->attribute & 0x100000)
                    BtSetStatusErr(4);
                if (collisionEntry->attribute & 256 && fptosi2 < 65)
                {
                    int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 132);
                    if (actItemSlot == -1)
                        BtSetStatusErr(4);
                    else
                    {
                        int n13 = (actItemSlot << 2) + w.dunStatus + 35604;
                        int n14 = Element(CDngStatusData, activeItemUses, uint32_t(n13)) - 1;
                        Element(CDngStatusData, activeItemUses, uint32_t(n13)) = n14;
                        if (n14 <= 0)
                        {
                            DelActiveItem(actItemSlot + 1);
                            dngMessMan().messageId = 183;
                            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(132);
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                    }
                }
                if (collisionEntry->attribute & 512 && fptosi2 < 65)
                {
                    Pointer<CDngStatusData> dunStatus4(w.dunStatus);
                    if (!(dunStatus4->statusErrors[int8_t(dunStatus4->chara)] & 16))
                    {
                        int actItemSlot2 = CDngStatusData_CheckActItemSlot(dunStatus4, 135);
                        if (actItemSlot2 == -1)
                        {
                            BtSetStatusErr(16);
                            dngMessMan().messageId = 187;
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                        else
                        {
                            int n15 = (actItemSlot2 << 2) + w.dunStatus + 35604;
                            int n16 = Element(CDngStatusData, activeItemUses, uint32_t(n15)) - 1;
                            Element(CDngStatusData, activeItemUses, uint32_t(n15)) = n16;
                            if (n16 <= 0)
                            {
                                DelActiveItem(actItemSlot2 + 1);
                                dngMessMan().messageId = 183;
                                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(135);
                                dngMessMan().framesLeft = 180;
                                dngMessMan().altWindow = 0;
                            }
                        }
                    }
                }
                if (collisionEntry->attribute & 1024 && fptosi2 < 65)
                {
                    Pointer<CDngStatusData> dunStatus5(w.dunStatus);
                    if (!(dunStatus5->statusErrors[int8_t(dunStatus5->chara)] & 32))
                    {
                        int actItemSlot3 = CDngStatusData_CheckActItemSlot(dunStatus5, 133);
                        if (actItemSlot3 == -1)
                        {
                            BtSetStatusErr(32);
                            dngMessMan().messageId = 185;
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                        else
                        {
                            int n17 = (actItemSlot3 << 2) + w.dunStatus + 35604;
                            int n18 = Element(CDngStatusData, activeItemUses, uint32_t(n17)) - 1;
                            Element(CDngStatusData, activeItemUses, uint32_t(n17)) = n18;
                            if (n18 <= 0)
                            {
                                DelActiveItem(actItemSlot3 + 1);
                                dngMessMan().messageId = 183;
                                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(133);
                                dngMessMan().framesLeft = 180;
                                dngMessMan().altWindow = 0;
                            }
                        }
                    }
                }
                if (collisionEntry->attribute & 2048 && fptosi2 < 65)
                {
                    Pointer<CDngStatusData> dunStatus6(w.dunStatus);
                    if (!(dunStatus6->statusErrors[int8_t(dunStatus6->chara)] & 64))
                    {
                        int actItemSlot4 = CDngStatusData_CheckActItemSlot(dunStatus6, 134);
                        if (actItemSlot4 == -1)
                        {
                            BtSetStatusErr(64);
                            dngMessMan().messageId = 186;
                            dngMessMan().framesLeft = 180;
                            dngMessMan().altWindow = 0;
                        }
                        else
                        {
                            int n19 = (actItemSlot4 << 2) + w.dunStatus + 35604;
                            int n20 = Element(CDngStatusData, activeItemUses, uint32_t(n19)) - 1;
                            Element(CDngStatusData, activeItemUses, uint32_t(n19)) = n20;
                            if (n20 <= 0)
                            {
                                DelActiveItem(actItemSlot4 + 1);
                                dngMessMan().messageId = 183;
                                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(134);
                                dngMessMan().framesLeft = 180;
                                dngMessMan().altWindow = 0;
                            }
                        }
                    }
                }
                if (collisionEntry->attribute & 0x80000)
                {
                    Pointer<CDngStatusData> dunStatus7(w.dunStatus);
                    n5 = int16_t(dunStatus7->hpMax[int8_t(dunStatus7->chara)]) >> 1;
                }
                Pointer<CollisionEntry> collisionEntry2(n4 + w.dunCollision);
                if (collisionEntry2->word4C == 3)
                {
                    sceVu0CopyVector(frame + 0xc0, collisionEntry2.address);
                    CGamePad_SetVibration(0x1cbc540, 1, 230, 22);
                    if (btActStatus().attackKind == 9)
                    {
                        sceVu0CopyVector(0x1dc2570, w.dunCollision + n4 + 32);
                        velo().velX = (asFloat(blowVelo().x) / 10.0f).bits;
                        velo().velZ = (asFloat(blowVelo().z) / 10.0f).bits;
                        Pointer<CCollisionData> dunCollision(w.dunCollision);
                        if (Pointer<CollisionEntry>(n4 + dunCollision.address)->targetMask != 3)
                            dunCollision->used[hitUser] = 0;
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
                        Pointer<CDngStatusData> dunStatus8(w.dunStatus);
                        CUserStatus_AddNowLife(dunStatus8, int8_t(dunStatus8->chara), int16_t(0 - n5), 10.0f);
                        int n21 = frame + 0xd0;
                        *Pointer<Quad>(n21) = *Pointer<Quad>(0x1dc2840);
                        int n22 = frame + 0x130;
                        uint64_t heights452 = dunCharaHitHeights().heights45;
                        *Pointer<Quad>(n22) = *Pointer<Quad>(0x1dc1b40);
                        *Pointer<uint64_t>(n22 + 16) = heights452;
                        Member(BtCheckDamageProcFrame, blowPos.y, frame + 0xd4) = Pointer<BtCheckDamageProcFrame>(frame + 0)->blowHeights[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)];
                        HitValueEntry(w.dunHitValues, n21, n5, 2, charaMain().rootFrame);
                        sceVu0CopyVector(0x1dc2570, w.dunCollision + n4 + 32);
                        unitBlowActionRot(0x1dc2570);
                        Pointer<CCollisionData> dunCollision2(w.dunCollision);
                        if (Pointer<CollisionEntry>(n4 + dunCollision2.address)->targetMask != 3)
                            dunCollision2->used[hitUser] = 0;
                        Pointer<CDngStatusData> dunStatus9(w.dunStatus);
                        if (n5 < int16_t(dunStatus9->hp[int8_t(dunStatus9->chara)]))
                        {
                            btActStatus().attackRunning = 5;
                            btActStatus().motion = 6;
                            charaMain().motionFrame = Float(int(Pointer<MotionInfo>(charaMain().keyData + 96)->startFrame)).bits;
                        }
                        else
                        {
                            btActStatus().attackRunning = 4;
                            btActStatus().motion = 4;
                            charaMain().motionFrame = Float(int(Pointer<MotionInfo>(charaMain().keyData + 64)->startFrame)).bits;
                        }
                        w.dunBattleTold = 1;
                        w.dunTarget = 0;
                        btActStatus().hitRecover = 160;
                    }
                }
                int dunCollision3 = w.dunCollision;
                int word4C = Pointer<CollisionEntry>(n4 + dunCollision3)->word4C;
                if (word4C == 2 || word4C == 4)
                {
                    sceVu0CopyVector(frame + 0xe0, dunCollision3 + n4);
                    CGamePad_SetVibration(0x1cbc540, 1, 220, 12);
                    if (n2)
                    {
                        sceVu0CopyVector(frame + 0xf0, 0x1ea1d30);
                        if (n7 != -1)
                        {
                            Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) - asFloat(Pointer<FVector>(frame + 0xb0)->x)).bits;
                            Member(FVector, y, frame + 0xf4) = 0;
                            Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xf8)) - asFloat(Member(FVector, z, frame + 0xb8))).bits;
                        }
                        else
                        {
                            Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) - asFloat(Pointer<FVector>(frame + 0xe0)->x)).bits;
                            Member(FVector, y, frame + 0xf4) = 0;
                            Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xf8)) - asFloat(Member(FVector, z, frame + 0xe8))).bits;
                        }
                        sceVu0CopyVector(0x1ec4940, frame + 0xe0);
                        myHitPointMark().shown = 1;
                        myHitPointMark().blink = 0;
                        myHitPointMark().timer = 16;
                        velo().velX = (asFloat(Pointer<FVector>(frame + 0xf0)->x) / 2.0f).bits;
                        velo().velZ = (asFloat(Member(FVector, z, frame + 0xf8)) / 2.0f).bits;
                        Pointer<CCollisionData> dunCollision4(w.dunCollision);
                        if (Pointer<CollisionEntry>(n4 + dunCollision4.address)->targetMask != 3)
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
                        Pointer<CDngStatusData> dunStatus10(w.dunStatus);
                        CUserStatus_AddNowLife(dunStatus10, int8_t(dunStatus10->chara), int16_t(0 - n5), 10.0f);
                        Pointer<CCollisionData> dunCollision5(w.dunCollision);
                        if (Pointer<CollisionEntry>(n4 + dunCollision5.address)->targetMask != 3)
                            dunCollision5->used[hitUser] = 0;
                        int n23 = frame + 0x100;
                        *Pointer<Quad>(n23) = *Pointer<Quad>(0x1dc2850);
                        int n24 = frame + 0x150;
                        uint64_t heights453 = dunCharaHitHeights().heights45;
                        *Pointer<Quad>(n24) = *Pointer<Quad>(0x1dc1b40);
                        *Pointer<uint64_t>(n24 + 16) = heights453;
                        Member(BtCheckDamageProcFrame, trapPos.y, frame + 0x104) = Pointer<BtCheckDamageProcFrame>(frame + 0)->trapHeights[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)];
                        HitValueEntry(w.dunHitValues, n23, n5, 2, charaMain().rootFrame);
                        if (!w.btDamageEffectSlotSet)
                        {
                            w.btDamageEffectSlot = 0;
                            w.btDamageEffectSlotSet = 1;
                        }
                        Pointer<CHitPointMark> hitPointMark((w.btDamageEffectSlot << 5) + 0x1ec4940);
                        sceVu0CopyVector(hitPointMark.address, frame + 0xe0);
                        hitPointMark->shown = 1;
                        hitPointMark->blink = 0;
                        hitPointMark->timer = 16;
                        int btDamageEffectSlot = w.btDamageEffectSlot;
                        if (btDamageEffectSlot >= 15)
                            w.btDamageEffectSlot = 0;
                        else
                            w.btDamageEffectSlot = btDamageEffectSlot + 1;
                        if (asFloat(w.dunMoveDist) < asFloat(*Pointer<uint32_t>(0x2a1bcc)))
                        {
                            btActStatus().attackRunning = 4;
                            btActStatus().motion = 4;
                            charaMain().motionFrame = Float(int(Pointer<MotionInfo>(charaMain().keyData + 64)->startFrame)).bits;
                        }
                        else
                        {
                            btActStatus().attackRunning = 0;
                            btActStatus().motion = 29;
                        }
                        w.dunBattleTold = 1;
                        btActStatus().hitRecover = 80;
                        if (*Pointer<uint32_t>(n4 + w.dunCollision + 76) == 4)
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
            Pointer<CDngStatusData> dunStatus11(w.dunStatus);
            Pointer<CDngStatusData> dngStatusData2((int8_t(dunStatus11->chara) << 1) + dunStatus11.address);
            dngStatusData2->hp[0] = dngStatusData2->hpMax[0];
        }
        return n;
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
        World &w = world();
        int chara = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
        if (!w.dunAllDraw)
            return;
        if (!w.dunEventMode)
            CMonstorUnit_Step(w.nowMonstorUnit, w.dunPaused | w.dunHudFlag3);
        if (btActStatus().charaOn && edEventInfo().npcDraw)
        {
            sceVu0CopyVector(frame + 0x50, w.dunMainChara + 544);
            CFrame_GetRotation(w.dunMainChara, frame + 0x60);
            CCharacter_SetPosition(0x1ea1d20, frame + 0x50);
            CCharacter_SetRotation3(0x1ea1d20, asFloat(Pointer<FVector>(frame + 0x60)->x), asFloat(Member(FVector, y, frame + 0x64)), asFloat(Member(FVector, z, frame + 0x68)));
            int n = 0;
            if (w.dunBattleTold)
            {
                n = 4;
                w.dunBattleTold = 0;
            }
            if (!w.dunPaused && !edEventInfo().npcStop && !btActStatus().frozen)
            {
                int motion = btActStatus().motion;
                if (btActStatus().lastMotion != motion)
                {
                    charaMain().motionNo = motion;
                    charaMain().motionFlags = n;
                    charaMain().motionOverride = Float(-1.0f).bits;
                    if (chara == 1)
                    {
                        Pointer<CCharacter> dunPlayerChara(w.dunPlayerChara);
                        dunPlayerChara->motionNo = motion;
                        dunPlayerChara->motionFlags = n;
                        dunPlayerChara->motionOverride = Float(-1.0f).bits;
                    }
                    btActStatus().lastMotion = btActStatus().motion;
                }
            }
            else
            {
                int motion2 = btActStatus().motion;
                charaMain().motionNo = motion2;
                charaMain().motionFlags = 1;
                charaMain().motionOverride = Float(-1.0f).bits;
                if (chara == 1)
                {
                    Pointer<CCharacter> dunPlayerChara2(w.dunPlayerChara);
                    dunPlayerChara2->motionNo = motion2;
                    dunPlayerChara2->motionFlags = 1;
                    dunPlayerChara2->motionOverride = Float(-1.0f).bits;
                }
                btActStatus().lastMotion = -1;
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5)
            {
                int frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30a0);
                int frame3 = CFrame_SearchFrame(charaMain().partFrame, 0x1dc30a8);
                if (frame2)
                {
                    if (!w.motionSpinSet)
                    {
                        w.motionSpin = 0;
                        w.motionSpinSet = 1;
                    }
                    Float f = asFloat(w.motionSpin) + asFloat(*Pointer<uint32_t>(0x2a1d90));
                    w.motionSpin = f.bits;
                    if (f >= asFloat(*Pointer<uint32_t>(0x2a1c34)))
                        w.motionSpin = (asFloat(w.motionSpin) - asFloat(*Pointer<uint32_t>(0x2a1d94))).bits;
                    CFrame_SetRotType(frame2, 2);
                    CFrame_SetRotation(frame2, 0.0f, AngleLimit(asFloat(w.motionSpin)), 0.0f);
                    if (frame3)
                    {
                        CFrame_SetRotType(frame3, 2);
                        CFrame_SetRotation(frame3, 0.0f, AngleLimit(asFloat(w.motionSpin)), 0.0f);
                    }
                }
            }
            if (w.dunTarget && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1 && !w.dunWeaponFlag)
            {
                charaMain().heldFrame = CFrame_SearchFrame(w.dunMainChara, 0x1dc30b0);
                sceVu0CopyVector(0x1ea2040, 0x1dc4500);
                charaMain().frameHeld = 1;
                charaMain().heldMode = 2;
            }
            else
                charaMain().frameHeld = 0;
            CCharacter_Step(0x1ea1d20);
            if (chara == 1)
            {
                Pointer<CCharacter> dunPlayerChara3(w.dunPlayerChara);
                callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara3->vtable)->step, int(dunPlayerChara3.address));
            }
            if (btActStatus().shadowOn)
                CCharacter_ShadowStep(0x1ea1d20);
        }
        if ((w.dunWeaponFlag && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1) || int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 3)
        {
            sceVu0CopyVector(frame + 0x70, w.dunMainChara + 544);
            int n2 = frame + 0x80;
            uint64_t heights45 = dunCharaHitHeights().heights45;
            *Pointer<Quad>(n2) = *Pointer<Quad>(0x1dc1b40);
            *Pointer<uint64_t>(n2 + 16) = heights45;
            Member(FVector, y, frame + 0x74) = (asFloat(Member(FVector, y, frame + 0x74)) + (asFloat(Pointer<MotionDriveFrame>(frame + 0)->heights[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]) - 3.0f)).bits;
            Pointer<CCharacter> motion3(frame + 0x70);
            CCharacter_SetPosition(0x1ea2ed0, motion3);
            int n3 = 0;
            if (w.dunBattleTold)
            {
                n3 = 4;
                w.dunBattleTold = 0;
            }
            if (!w.dunPaused && !btActStatus().frozen)
            {
                motion3 = Pointer<CCharacter>(btActStatus().motion);
                if (btActStatus().lastMotion2 != motion3.address)
                {
                    charaHand().motionNo = motion3.address;
                    charaHand().motionFlags = n3;
                    charaHand().motionOverride = Float(-1.0f).bits;
                    if (chara == 1)
                    {
                        Pointer<CCharacter> dunPlayerChara4(w.dunPlayerChara);
                        dunPlayerChara4->motionNo = motion3.address;
                        dunPlayerChara4->motionFlags = n3;
                        dunPlayerChara4->motionOverride = Float(-1.0f).bits;
                    }
                    btActStatus().lastMotion2 = btActStatus().motion;
                }
            }
            else
            {
                int motion4 = btActStatus().motion;
                charaHand().motionNo = motion4;
                charaHand().motionFlags = 1;
                charaHand().motionOverride = Float(-1.0f).bits;
                if (chara == 1)
                {
                    motion3 = Pointer<CCharacter>(w.dunPlayerChara);
                    motion3->motionNo = motion4;
                    motion3->motionFlags = 1;
                    motion3->motionOverride = Float(-1.0f).bits;
                }
                btActStatus().lastMotion2 = -1;
            }
            if (chara == 1)
            {
                Pointer<CCharacter> dunPlayerChara5(w.dunPlayerChara);
                callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara5->vtable)->step, int(dunPlayerChara5.address), int(motion3.address));
            }
            CCharacter_Step(0x1ea2ed0);
        }
        if (w.dunEventMode)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                if (!Element(EdEventInfo, npcStopOf, uint32_t((i << 2) + 0x1d3d344)))
                {
                    int n4 = i * 33;
                    int n5 = n4 * 160 + 0x1ea8460;
                    CNPCharacter_ShadowStep(n5);
                    CNPCharacter_Step(n5);
                }
            }
        }
        if (w.dunPaused == 1)
            return;
        int bombWait = int16_t(btActStatus().bombWait);
        if (bombWait > 0)
            btActStatus().bombWait = bombWait - 1;
        if (!w.dunEventMode)
        {
            Pointer<CDngStatusData> dunStatus(w.dunStatus);
            int chara2 = int8_t(dunStatus->chara);
            int n6 = dunStatus.address + 17216;
            int n7 = int8_t(*Pointer<uint8_t>(n6 + chara2));
            int n8 = dunStatus.address + chara2 * 2728 + n7 * 248;
            Pointer<WeaponHave> weaponHave(n8 + 17676);
            if (asFloat(Member(WeaponHave, whp, uint32_t(n8 + 17692))) <= 10.0f)
            {
                int n9 = int8_t(chara2);
                int n10 = int8_t(*Pointer<uint8_t>(n6 + n9));
                if (int16_t(Pointer<WeaponHave>(n10 * 248 + (n9 * 2728 + dunStatus.address) + 17676)->weaponId) != *Pointer<uint32_t>((n9 << 2) + 0x1dc1b00))
                {
                    if (!w.motionSoundWaitSet)
                    {
                        w.motionSoundWait = 0;
                        w.motionSoundWaitSet = 1;
                    }
                    int fptosi2 = fptosi(asFloat(weaponHave->whp));
                    int n11 = fptosi2 * 10;
                    if (n11 < 11)
                        n11 = 10;
                    int motionSoundWait = w.motionSoundWait;
                    if (motionSoundWait <= 0)
                    {
                        w.motionSoundWait = n11;
                        SndSePlay(22, -1, 0);
                    }
                    else
                        w.motionSoundWait = motionSoundWait - 1;
                }
            }
        }
        if (btActStatus().charaOn && edEventInfo().npcDraw)
            CCharacter_ClothStep(0x1ea1d20, 0);
        if (!btActStatus().word6C)
        {
            Pointer<decomp::CCamera> dunCamera(w.dunCamera);
            callAt<void>(Pointer<CCameraVtbl>(dunCamera->vtable)->step, int(dunCamera.address), 1);
        }
        if (w.btWaterSplashed)
        {
            CCharacter_Step(0x1eb0020);
            Float f2 = Float(int(Pointer<MotionTable>(waterSplash().keyData)->motions[0].endFrame));
            Float motionFrame = asFloat(waterSplash().motionFrame);
            if (motionFrame >= f2 - 0.5f && motionFrame < f2)
                w.btWaterSplashed = 0;
        }
        StepWaterLing();
        CDungeonMap_StepTrapCircle(w.nowDngMap);
        CCharacter_Step(0x1eb11d0);
        if (w.btEscapeShown)
            CCharacter_Step(0x1eb2900);
        CMenuItemStep_LoopStep(0x1dabc10, 60);
        CDungeonMap_StepNPC(w.nowDngMap);
        CDranMapField_Step(w.nowDranMapField);
        ClsMes_Step(0x1eb93a0);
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
        int dunCollision = w.dunCollision;
        for (int i2 = 0; turn(i2 < 96); i2++)
        {
            int n12 = i2 << 2;
            Pointer<CCollisionData> collisionData(n12 + dunCollision);
            int n13 = collisionData.address + 15360;
            if (collisionData->used[0])
            {
                int n14 = (n12 + i2) << 5;
                Pointer<CollisionEntry> collisionEntry(n14 + dunCollision);
                int n15 = collisionEntry.address + 112;
                if (int(collisionEntry->hitTimer) > 0)
                    Member(CollisionEntry, hitTimer, uint32_t(n15))--;
                else
                    Member(CollisionEntry, hitTimer, uint32_t(n15)) = collisionEntry->hitInterval;
                Pointer<CollisionEntry> collisionEntry2(n14 + dunCollision);
                collisionEntry2->life--;
                if (int(collisionEntry2->life) <= 0)
                {
                    Element(CCollisionData, used, uint32_t(n13)) = 0;
                    collisionEntry2->vecScale = 0;
                }
                else
                {
                    collisionEntry2->radius = (asFloat(collisionEntry2->radius) + asFloat(collisionEntry2->radiusGrowth)).bits;
                    Float vecScale = asFloat(collisionEntry2->vecScale);
                    if (0.0f != vecScale)
                    {
                        int n16 = collisionEntry2.address + 16;
                        sceVu0ScaleVectorXYZ(n16, n16, vecScale);
                    }
                }
            }
        }
        if (StatusErrCheck(4) || StatusErrCheck(8))
        {
            Pointer<CDngStatusData> dunStatus2(w.dunStatus);
            int chara3 = int8_t(dunStatus2->chara);
            int n17 = dunStatus2.address + 17120;
            if (int16_t(Element(CDngStatusData, statusTimers, uint32_t(n17 + (chara3 << 1)))) > 0)
            {
                int n18 = n17 + (int8_t(chara3) << 1);
                Element(CDngStatusData, statusTimers, uint32_t(n18))--;
                Pointer<CDngStatusData> dunStatus3(w.dunStatus);
                int chara4 = int8_t(dunStatus3->chara);
                if (!dunStatus3->statusTimers[chara4])
                {
                    dunStatus3->statusErrors[int8_t(chara4)] = 0;
                    btActStatus().frozen = 0;
                }
            }
        }
        int attackCooldown = int16_t(btActStatus().attackCooldown);
        if (attackCooldown > 0)
            btActStatus().attackCooldown = attackCooldown - 1;
        if (fptosi(asFloat(btActStatus().gauge)) >= 100)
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
            Float f3 = Float(int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->speed)) / 30.0f;
            if (StatusErrCheck(64))
                f3 /= 2.0f;
            if (StatusErrCheck(8))
                f3 *= 2.0f;
            if (f3 < 1.0f)
                f3 = 1.0f;
            Pointer<CDngStatusData> dunStatus4(w.dunStatus);
            int n19 = dunStatus4.address + 4;
            if (!dunStatus4->chara)
            {
                if (!btActStatus().gaugeGainBlock)
                    f3 *= 0.25f;
                else
                    f3 = 0.0f;
                btActStatus().gaugeGainBlock = 0;
            }
            if (int8_t(Member(CDngStatusData, chara, uint32_t(n19))) == 4)
            {
                if (!btActStatus().gaugeGainBlock)
                    f3 *= 0.25f;
                else
                    f3 = 0.0f;
                btActStatus().gaugeGainBlock = 0;
            }
            int chara5 = int8_t(Member(CDngStatusData, chara, uint32_t(n19)));
            if (chara5 == 5)
            {
                if (btActStatus().weaponEffectKind != 1)
                {
                    if (!btActStatus().ozumondPending)
                        f3 = 0.0f;
                    else
                        f3 *= 0.5f;
                }
                else
                    f3 *= 1.5f;
            }
            if (int8_t(chara5) == 1)
                f3 *= 1.5f;
            if (int8_t(chara5) == 3)
                f3 *= 1.5f;
            Float f4 = asFloat(btActStatus().gauge) + f3;
            btActStatus().gauge = f4.bits;
            if (fptosi(f4) >= 100)
            {
                btActStatus().gauge = Float(100.0f).bits;
                btActStatus().gaugeFullBlink = 10;
                btActStatus().ozumondPending = 0;
            }
        }
        if (int16_t(btActStatus().hurtFrames) > 0)
        {
            btActStatus().hurtShake = fptosi(16.0f * Float(rand()) / 2.1474836e+09f) - 8;
            btActStatus().hurtFrames--;
        }
        btActStatus().sinceAttack++;
        if (int(btActStatus().sinceAttack) >= 3600)
            btActStatus().sinceAttack = 3600;
        if (!Pointer<CDngStatusData>(w.dunStatus)->pickUpShown)
            BtStatusErrStep();
        Pointer<CDngStatusData> dunStatus5(w.dunStatus);
        int n20 = dunStatus5.address + 4;
        Pointer<CDngStatusData> dngStatusData((int8_t(dunStatus5->chara) << 2) + dunStatus5.address);
        Float waterMax = asFloat(dngStatusData->waterMax[0]);
        Float water = asFloat(dngStatusData->water[0]);
        if (!w.motionRegenFramesSet)
        {
            w.motionRegenFrames = 0;
            w.motionRegenFramesSet = 1;
        }
        w.motionRegenFrames++;
        if (w.motionRegenFrames >= 240)
        {
            if (int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags) & 2048)
            {
                int chara6 = int8_t(Member(CDngStatusData, chara, uint32_t(n20)));
                if (int16_t(dunStatus5->hp[chara6]) > 0)
                    CUserStatus_AddNowLife(dunStatus5, int8_t(chara6), 1, 255.0f);
            }
            w.motionRegenFrames = 0;
        }
        CUserStatus_Step(w.dunStatus, 0);
        Pointer<CDngStatusData> dunStatus6(w.dunStatus);
        CDngMessageMan_SetStatus_Dry(0x1ea7690, waterMax, water, asFloat(dunStatus6->water[int8_t(dunStatus6->chara)]));
        BtStatusAlarmAnime();
        for (int i3 = 0; turn(i3 < w.teigiFrameAnimCount); i3++)
            ObjAnimePlay(i3 * 144 + 0x1d81f20);
        int nowDngMap = w.nowDngMap;
        CFireOmni_FireStep(nowDngMap + 80);
        CFireOmni_RasterStep(nowDngMap + 80);
        CWeaponEffect_Step(0x1e58f40);
        for (int i4 = 0; turn(i4 < 4); i4++)
            CWeaponElement_Step(i4 * 1984 + 0x1e59480);
        for (int i5 = 0; turn(i5 < 32); i5++)
            CHitValue_Step(i5 * 96 + 0x1ec7940);
        CMainItemModel_Step(0x1ec5060);
        CHitMark_Step(0x1ebdae0);
        for (int i6 = 0; turn(i6 < 16); i6++)
        {
            int n21 = i6 * 17;
            CHitMark_Step(n21 * 96 + 0x1ebe140);
            int n22 = i6 << 5;
            CHitPointMark_Step(n22 + 0x1ec4740);
            CHitPointMark_Step(n22 + 0x1ec4940);
        }
        if (w.dunSeStopped)
        {
            CCharacter_Step(0x1eb3ad0);
            Float f5 = Float(int(Pointer<MotionInfo>(newChangeFx().keyData)->endFrame));
            Float motionFrame2 = asFloat(newChangeFx().motionFrame);
            if (motionFrame2 >= f5 - asFloat(*Pointer<uint32_t>(0x2a1a80)) && motionFrame2 < f5)
                w.dunSeStopped = 0;
        }
        if (w.btAtraShortStarted && w.dunLampState)
            CCharacter_Step(0x1eb4ca0);
        if (w.btSmallBoxShown == 1)
        {
            CMotionModel_Step(0x1eb5e50);
            CMotionModel_Step(0x1eb5ef0);
        }
        if (w.btBigBoxShown == 1)
        {
            CMotionModel_Step(0x1eb5f90);
            CMotionModel_Step(0x1eb6030);
        }
        if (w.dunHudFlag4)
            return;
        if (w.dunEventMode)
            return;
        if (int(btActStatus().shakeFrames) > 0)
        {
            Float shakeAmount = asFloat(btActStatus().shakeAmount);
            btActStatus().shakeOffset = (2.0f * (shakeAmount * Float(rand())) / 2.1474836e+09f - shakeAmount).bits;
            btActStatus().shakeAmount = (asFloat(btActStatus().shakeAmount) - asFloat(btActStatus().shakeDecay)).bits;
            btActStatus().shakeFrames--;
        }
        else
            btActStatus().shakeOffset = 0;
        int camFastFrames = btActStatus().camFastFrames;
        if (camFastFrames > 0)
            btActStatus().camFastFrames = camFastFrames - 1;
        int position = CRandomItem_CheckPosition(w.dunRandomItem);
        Pointer<CDngStatusData> dunStatus7(w.dunStatus);
        int n23 = dunStatus7->money + position;
        if (n23 >= 65535)
            dunStatus7->money = 65535;
        else
            dunStatus7->money = n23;
        CRandomItem_Step(w.dunRandomItem);
        CStealItem_Step(0x1ea8300);
        for (int i7 = 0; turn(i7 < 3); i7++)
            CItemBombEffect_Step(i7 * 192 + 0x1effed0);
        for (int i8 = 0; turn(i8 < 5); i8++)
            CSHOT_EFFECT_Step(i8 * 41312 + 0x1e5b380);
        CShockWave_Step(w.dunBombLight);
        int dunMonsterData = w.dunMonsterData;
        for (int i9 = 0; turn(i9 < 5); i9++)
            CSHOT_EFFECT_Step(dunMonsterData + i9 * 41312);
        CSHOT_MACHINGUN_Step(0x1efb030);
        CSHOT_FIREBAR_Step(0x1efb2f0);
        CHIT_MACHINGUN_EFFECT_Step(0x1efc000);
        CSHOT_EFFECT_Step(w.dunShotEffect);
        CSHOT_step(w.dunShots);
        CHealEffect_Step(0x1ec4b40);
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
        World &w = world();
        Float motionFrame, f, f2;
        int attack, frame2, n, n2, n3, dunShots, i, n4, n5, n6;
        int frame3, dunShots2, i2, n7, n8, n9;
        Pointer<FVector> rotation;
        Pointer<CShot> shot, shot2, shot3, shot4;
        motionFrame = asFloat(c->motionFrame);
        attack = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->attack);
        if (StatusErrCheck(8))
            attack = attack << 1;
        if (btActStatus().attackKind == 11)
        {
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 11;
            f = Float(int(Member(MotionInfo, endFrame, c->keyData + 180)));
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
                    *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x1dc28c0);
                    frame2 = CFrame_SearchFrame(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc3398);
                    if (frame2)
                    {
                        CFrame_GetWorldPosition(frame2, frame + 0x80, frame + 0xa0);
                        if (!w.dunTarget)
                        {
                            rotation = Pointer<FVector>(CObject_GetRotation(0x1ea1d20));
                            setShotVector(frame + 0x90, 5.0f, asFloat(rotation->y), 0.0f);
                        }
                        else
                        {
                            Pointer<FVector>(frame + 0x90)->x = (asFloat(btActStatus().tipX) - asFloat(Pointer<FVector>(frame + 0x80)->x)).bits;
                            n = frame + 0x94;
                            Member(FVector, y, uint32_t(n)) = (asFloat(btActStatus().tipY) - asFloat(Member(FVector, y, frame + 0x84))).bits;
                            n2 = frame + 0x98;
                            Member(FVector, z, uint32_t(n2)) = (asFloat(btActStatus().tipZ) - asFloat(Member(FVector, z, frame + 0x88))).bits;
                            n3 = frame + 0x90;
                            sceVu0Normalize(n3, n3);
                            Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x90)->x) * 5.0f).bits;
                            Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) * 5.0f).bits;
                            Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) * 5.0f).bits;
                        }
                        dunShots = w.dunShots;
                        i = 0;
                        for (;;)
                        {
                            if (i >= 12)
                                goto L1;
                            loopTurned();
                            n4 = i << 2;
                            shot = Pointer<CShot>(n4 + dunShots);
                            n5 = shot.address + 976;
                            if (!shot->active[0])
                                break;
                            i++;
                        }
                        n6 = dunShots + (i << 4);
                        sceVu0CopyVector(n6 + 64, frame + 0x80);
                        sceVu0CopyVector(n6 + 448, frame + 0x90);
                        shot2 = Pointer<CShot>(n4 + dunShots);
                        shot2->life[0] = 120;
                        shot2->power[0] = attack;
                        shot2->scale[0] = Float(1.0f).bits;
                        shot2->stopped[0] = 0;
                        shot2->word3A0[0] = 0;
                        Element(CShot, active, uint32_t(n5)) = 1;
                    L1:
                        btActStatus().sinceAttack = 0;
                    }
                    SwordDmgCheck1(1.0f, 0);
                }
            }
            else if (motionFrame > 21.0f && motionFrame < 21.5f)
            {
                SndSePlay(401, -1, 0);
                SndSePlay(421, -1, 0);
                *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x1dc28d0);
                frame3 = CFrame_SearchFrame(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc3398);
                if (frame3)
                {
                    CFrame_GetWorldPosition(frame3, frame + 0xb0, frame + 0xd0);
                    setShotVector(frame + 0xc0, 3.5f, asFloat(w.dunEyeYaw), asFloat(w.dunEyePitch));
                    dunShots2 = w.dunShots;
                    i2 = 0;
                    for (;;)
                    {
                        if (i2 >= 12)
                            goto L2;
                        loopTurned();
                        n7 = i2 << 2;
                        shot3 = Pointer<CShot>(n7 + dunShots2);
                        n8 = shot3.address + 976;
                        if (!shot3->active[0])
                            break;
                        i2++;
                    }
                    n9 = dunShots2 + (i2 << 4);
                    sceVu0CopyVector(n9 + 64, frame + 0xb0);
                    sceVu0CopyVector(n9 + 448, frame + 0xc0);
                    shot4 = Pointer<CShot>(n7 + dunShots2);
                    shot4->life[0] = 120;
                    shot4->power[0] = attack;
                    shot4->scale[0] = Float(1.0f).bits;
                    shot4->stopped[0] = 0;
                    shot4->word3A0[0] = 0;
                    Element(CShot, active, uint32_t(n8)) = 1;
                L2:
                    btActStatus().sinceAttack = 0;
                }
                SwordDmgCheck1(1.0f, 0);
            }
            f2 = Float(int(Member(MotionInfo, endFrame, c->keyData + 212)));
            if (motionFrame >= f2 - 2.0f && motionFrame <= f2)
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
        if (!CGamePad_On(0x1cbc540, w.dunActionButton))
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
        World &w = world();
        if (btActStatus().attackRunning != 3)
            return;
        int n = frame + 0x20;
        uint64_t chara4And5 = drinkFrame().chara4And5;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1dc28a0);
        *Pointer<uint64_t>(n + 16) = chara4And5;
        btActStatus().motion = 28;
        Float drinkFrames = asFloat(Pointer<BattleActionDrinkFrame>(frame + 0)->drinkFrames[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]);
        Float motionFrame = asFloat(charaMain().motionFrame);
        if (motionFrame >= drinkFrames && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1a80)) + drinkFrames)
            SndSePlay(151, -1, 0);
        if (motionFrame >= 10.0f + drinkFrames && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1d14)) + drinkFrames)
        {
            setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            SndSePlay(19, -1, 0);
        }
        Float f = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[28].endFrame));
        Float motionFrame2 = asFloat(charaMain().motionFrame);
        if (motionFrame2 < f - 1.0f)
            return;
        if (motionFrame2 > f)
            return;
        usedActiveItem(w.dunStatus, Element(ActiveItem, itemIds, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7874)));
        int n2 = w.dunStatus + 17248;
        int n3 = (w.dunItemSlot << 1) + n2;
        int n4 = n3 + 6;
        if (int16_t(Element(CDngStatusData, slotCounts, uint32_t(n3 + 6))) == 1)
        {
            Element(CDngStatusData, slotItems, uint32_t(n3)) = 65535;
            Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n2 + 6)) = 0;
        }
        else
            Element(CDngStatusData, slotCounts, uint32_t(n4))--;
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
    DC_OVERLAY_FUNCTION(dun, 0x1dbcf80, "BattleActionShotRuby__FP10CCharacterifi", void, BattleActionShotRuby, (Pointer<CCharacter> a0, int a1, Float a2, int a3))
    {
        Frame<0x70> frame;
        World &w = world();
        Pointer<WeaponHave> nowWeaponHave(w.nowWeaponHave);
        int element = int8_t(nowWeaponHave->element);
        int fptosi2 = fptosi(Float((int16_t(nowWeaponHave->attack) >> 1) + (int16_t(nowWeaponHave->magic) >> 1)) * a2);
        if (StatusErrCheck(8))
            fptosi2 = fptosi2 << 1;
        if (a3)
        {
            if (CSHOT_EFFECT_Set(w.dunShotEffect, 0x1f068b0, 0x1f068c0, 3, element, 0, 0, 1) == -1)
                return;
            CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
            CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
            CSHOT_EFFECT_SetDmg(w.dunShotEffect, fptosi2);
            CSHOT_EFFECT_SetRandomRate(w.dunShotEffect, 2.0f);
            CSHOT_EFFECT_SetNoSound(w.dunShotEffect);
            return;
        }
        if (a1)
        {
            *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x1dc28e0);
            CFrame_GetWorldPosition(CFrame_SearchFrame(a0->rootFrame, 0x1dc30e0), 0x1f068b0, frame + 0x60);
            setShotVector(0x1f068c0, 3.5f, asFloat(w.dunEyeYaw), asFloat(w.dunEyePitch));
            rubyEffectVec().destX = (asFloat(rubyEffectVec().destX) + asFloat(rubyEffectPos().x)).bits;
            rubyEffectVec().destY = (asFloat(rubyEffectVec().destY) + asFloat(rubyEffectPos().y)).bits;
            rubyEffectVec().destZ = (asFloat(rubyEffectVec().destZ) + asFloat(rubyEffectPos().z)).bits;
            if (CSHOT_EFFECT_Set(w.dunShotEffect, 0x1f068b0, 0x1f068c0, 3, element, 0, 0, 1) == -1)
                return;
            CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
            CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
            CSHOT_EFFECT_SetDmg(w.dunShotEffect, fptosi2);
            return;
        }
        getFramePos(a0->rootFrame, 0x1dc30e0, 0x1f068b0);
        int eFFECT_Set;
        if (!w.dunTarget)
        {
            getCharacterVector(0x1f068c0, 0.0f);
            rubyEffectVec().destX = (asFloat(rubyEffectVec().destX) + asFloat(rubyEffectPos().x)).bits;
            rubyEffectVec().destY = (asFloat(rubyEffectVec().destY) + asFloat(rubyEffectPos().y)).bits;
            rubyEffectVec().destZ = (asFloat(rubyEffectVec().destZ) + asFloat(rubyEffectPos().z)).bits;
            eFFECT_Set = CSHOT_EFFECT_Set(w.dunShotEffect, 0x1f068b0, 0x1f068c0, 3, element, 0, 0, 1);
        }
        else
        {
            sceVu0CopyVector(0x1f068c0, 0x1dc4500);
            eFFECT_Set = CSHOT_EFFECT_Set(w.dunShotEffect, 0x1f068b0, 0x1f068c0, 3, element, 0, 0, 1);
        }
        if (eFFECT_Set == -1)
            return;
        CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
        CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
        CSHOT_EFFECT_SetDmg(w.dunShotEffect, fptosi2);
    }

    // void BattleActionThlow(): the main character throws the active item (dunItemSlot) toward the target.
    DC_OVERLAY_FUNCTION(dun, 0x1dbbee0, "BattleActionThlow__Fv", void, BattleActionThlow, ())
    {
        Frame<0xe0> frame;
        World &w = world();
        Float angle = CCameraFollow_GetAngle(w.dunCamera);
        if (btActStatus().attackRunning == 2)
        {
            if (bombInfo().aiming)
            {
                if (CGamePad_On(0x1cbc540, 128))
                {
                    Float lXf = CGamePad_GetLXf(0x1cbc540);
                    Float lYf = CGamePad_GetLYf(0x1cbc540);
                    sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
                    uint64_t cos2 = cos(fptodp(angle));
                    uint64_t dpmul2 = dpmul(fptodp(lXf), cos2);
                    uint64_t dpadd2 = dpadd(fptodp(asFloat(bombInfo().targetX)), dpmul2);
                    Pointer<FVector>(frame + 0x50)->x = dptofp(dpadd(dpadd2, fptodp(lYf * sinf(angle)))).bits;
                    uint64_t cos3 = cos(fptodp(angle));
                    uint64_t dpmul3 = dpmul(fptodp(lYf), cos3);
                    uint64_t dpadd3 = dpadd(fptodp(asFloat(bombInfo().targetZ)), dpmul3);
                    Float dptofp2 = dptofp(dpsub(dpadd3, fptodp(lXf * sinf(angle))));
                    int n = frame + 0x58;
                    Member(FVector, z, uint32_t(n)) = dptofp2.bits;
                    Member(FVector, y, frame + 0x54) = bombInfo().targetY;
                    Member(FVector, w, frame + 0x5c) = Float(1.0f).bits;
                    Float distVector2 = DistVector2(frame + 0x50, frame + 0x40);
                    if (distVector2 >= 30.0f && distVector2 <= 120.0f)
                        sceVu0CopyVector(0x1eb62f0, frame + 0x50);
                    Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0x50)->x) - asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(Member(FVector, z, uint32_t(n))) - asFloat(Member(FVector, z, frame + 0x48)));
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
                int n2 = frame + 0x60;
                uint64_t chara4And5 = throwReleaseFrame().chara4And5;
                *Pointer<Quad>(n2) = *Pointer<Quad>(0x1dc2860);
                *Pointer<uint64_t>(n2 + 16) = chara4And5;
                Float motionFrame = asFloat(charaMain().motionFrame);
                if (motionFrame >= asFloat(Pointer<BattleActionThlowFrame>(frame + 0)->releaseFrames[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]) && motionFrame <= Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[27].endFrame)))
                {
                    SndSePlay(150, -1, 0);
                    int n3 = w.dunStatus + 17248;
                    int n4 = (w.dunItemSlot << 1) + n3;
                    int n5 = n4 + 6;
                    if (int16_t(Element(CDngStatusData, slotCounts, uint32_t(n4 + 6))) == 1)
                    {
                        Element(CDngStatusData, slotItems, uint32_t(n4)) = 65535;
                        Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n3 + 6)) = 0;
                    }
                    else
                        Element(CDngStatusData, slotCounts, uint32_t(n5))--;
                    if (!w.dunTarget)
                    {
                        int modelHandle = activeItem().modelHandle;
                        if (modelHandle != -1)
                            CMainItemModel_DeleteModel(activeItem().modelMan, modelHandle);
                        activeItem().modelHandle = -1;
                        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x1dc2880);
                        CFrame_GetWorldPosition(CFrame_SearchFrame(charaMain().rootFrame, 0x1dc3390), frame + 0x90, frame + 0xa0);
                        DistVector2(frame + 0x90, 0x1eb62f0);
                        ParabolicInitialVector(frame + 0x80, frame + 0x90, 0x1eb62f0, asFloat(*Pointer<uint32_t>(0x2a1d10)), 20.0f);
                        int n6 = frame + 0x80;
                        sceVu0ScaleVectorXYZ(n6, n6, asFloat(*Pointer<uint32_t>(0x2a1bcc)));
                        if (activeItem().modelHandle == 0xffffffff)
                            CMainItemModel_SetThrowModel(activeItem().modelMan, Element(ActiveItem, slotModels, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7884)), frame + 0x90, frame + 0x80);
                        bombInfo().throwStep++;
                    }
                    else
                    {
                        int modelHandle2 = activeItem().modelHandle;
                        if (modelHandle2 != -1)
                            CMainItemModel_DeleteModel(activeItem().modelMan, modelHandle2);
                        activeItem().modelHandle = -1;
                        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x1dc2890);
                        int frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc3390);
                        if (frame2)
                            CFrame_GetWorldPosition(frame2, frame + 0xc0, frame + 0xd0);
                        Pointer<FVector>(frame + 0xb0)->x = (asFloat(btActStatus().tipX) - asFloat(Pointer<FVector>(frame + 0xc0)->x)).bits;
                        int n7 = frame + 0xb4;
                        Member(FVector, y, uint32_t(n7)) = (5.0f + (asFloat(btActStatus().tipY) - asFloat(Member(FVector, y, frame + 0xc4)))).bits;
                        int n8 = frame + 0xb8;
                        Member(FVector, z, uint32_t(n8)) = (asFloat(btActStatus().tipZ) - asFloat(Member(FVector, z, frame + 0xc8))).bits;
                        int n9 = frame + 0xb0;
                        sceVu0Normalize(n9, n9);
                        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) * 4.5f).bits;
                        Member(FVector, y, uint32_t(n7)) = (asFloat(Member(FVector, y, uint32_t(n7))) * 4.5f).bits;
                        Member(FVector, z, uint32_t(n8)) = (asFloat(Member(FVector, z, uint32_t(n8))) * 4.5f).bits;
                        if (activeItem().modelHandle == 0xffffffff)
                            CMainItemModel_SetThrowModel(activeItem().modelMan, Element(ActiveItem, slotModels, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7884)), frame + 0xc0, frame + 0xb0);
                        bombInfo().throwStep++;
                    }
                }
                btActStatus().motion = 27;
            }
            if (bombInfo().throwStep == 2)
            {
                btActStatus().motion = 27;
                Float f = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[27].endFrame));
                Float motionFrame2 = asFloat(charaMain().motionFrame);
                if (motionFrame2 >= f - 2.0f && motionFrame2 <= f)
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
    DC_OVERLAY_FUNCTION(dun, 0x1dbd350, "BattleActionPlay_Ruby__FP10CCharacteri", void, BattleActionPlay_Ruby, (Pointer<CCharacter> a0, int a1))
    {
        Frame<0x90> frame;
        World &w = world();
        Float motionFrame = asFloat(a0->motionFrame);
        int element = int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element);
        if (btActStatus().attackKind == 11)
        {
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 11;
            w.dunRubyShot = -1;
            if (!a1)
            {
                if (motionFrame >= 126.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cd4)) && !btActStatus().buttonReleased)
                {
                    btActStatus().motion = 14;
                    btActStatus().attackKind = 14;
                    btActStatus().attackScale = 0;
                    int frame2 = CFrame_SearchFrame(a0->rootFrame, 0x1dc3390);
                    w.dunRubyShot = CSHOT_EFFECT_Set(w.dunShotEffect, frame + 0x50, frame + 0x60, 3, element, 0, frame2, 0);
                    CSHOT_EFFECT_SetLoop(w.dunShotEffect, 1);
                }
                if (motionFrame >= 128.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cd8)))
                {
                    BattleActionShotRuby(a0, a1, 1.0f, 0);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1bcc)), 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(420, -1, 0);
                }
            }
            else
            {
                if (motionFrame >= 126.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cd4)) && !btActStatus().buttonReleased)
                {
                    btActStatus().motion = 14;
                    btActStatus().attackKind = 14;
                    btActStatus().attackScale = 0;
                    int frame3 = CFrame_SearchFrame(a0->rootFrame, 0x1dc3390);
                    w.dunRubyShot = CSHOT_EFFECT_Set(w.dunShotEffect, frame + 0x70, frame + 0x80, 3, element, 0, frame3, 0);
                    CSHOT_EFFECT_SetLoop(w.dunShotEffect, 1);
                }
                if (motionFrame >= 128.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cd8)))
                {
                    BattleActionShotRuby(a0, a1, 1.0f, 0);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1bcc)), 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(420, -1, 0);
                }
            }
            Float f = Float(int(Member(MotionInfo, endFrame, a0->keyData + 180)));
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
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 14;
            SndSeSeqPlayStop(403, 5, 0);
            Float f2 = asFloat(btActStatus().attackScale) + 1.0f;
            btActStatus().attackScale = f2.bits;
            if (f2 >= 60.0f)
                btActStatus().attackScale = Float(60.0f).bits;
            Float attackScale = asFloat(btActStatus().attackScale);
            if (attackScale >= 58.0f && attackScale < 58.5f)
                setUnitAmbientAnime(15.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            if (btActStatus().buttonReleased)
            {
                btActStatus().attackKind = 16;
                btActStatus().gauge = 0;
            }
        }
        if (btActStatus().attackKind != 16)
            return;
        btActStatus().motion = 16;
        if (asFloat(btActStatus().attackScale) < 60.0f)
        {
            if (motionFrame >= asFloat(*Pointer<uint32_t>(0x2a1ce8)) && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cdc)))
            {
                int dunRubyShot = w.dunRubyShot;
                if (dunRubyShot != -1)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                    w.dunRubyShot = -1;
                }
            }
            if (motionFrame >= asFloat(*Pointer<uint32_t>(0x2a1ce8)) && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cec)))
            {
                BattleActionShotRuby(a0, a1, 1.5f, 0);
                btActStatus().sinceAttack = 0;
                SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1af8)), 0);
                SndSePlay(400, -1, 0);
                SndSePlay(422, -1, 0);
            }
        }
        else
        {
            if (motionFrame >= 216.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cdc)))
            {
                int dunRubyShot2 = w.dunRubyShot;
                if (dunRubyShot2 != -1)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot2);
                    w.dunRubyShot = -1;
                }
            }
            if (!a1)
            {
                if (motionFrame >= 216.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1ce0)))
                {
                    BattleActionShotRuby(a0, a1, asFloat(*Pointer<uint32_t>(0x2a1acc)), 0);
                    BattleActionShotRuby(a0, a1, asFloat(*Pointer<uint32_t>(0x2a1acc)), 1);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1c74)), 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(422, -1, 0);
                }
            }
            else if (motionFrame >= 216.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1ce4)))
            {
                BattleActionShotRuby(a0, a1, asFloat(*Pointer<uint32_t>(0x2a1acc)), 0);
                BattleActionShotRuby(a0, a1, asFloat(*Pointer<uint32_t>(0x2a1acc)), 1);
                btActStatus().sinceAttack = 0;
                SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1c74)), 0);
                SndSePlay(400, -1, 0);
                SndSePlay(422, -1, 0);
            }
        }
        Float f3 = Float(int(Member(MotionInfo, endFrame, a0->keyData + 260)));
        if (motionFrame < f3 - 1.0f)
            return;
        if (motionFrame > f3)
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
    DC_OVERLAY_FUNCTION(dun, 0x1db9840, "LoadWeapon2__FPUiPUiPUiii", void, LoadWeapon2, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x120> frame;
        World &w = world();
        int n = frame + 0x60;
        uint64_t dword10 = loadWeapon2Table().dword10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1dc27b0);
        *Pointer<uint64_t>(n + 16) = dword10;
        int n2 = frame + 0x80;
        uint64_t chara4And5 = dunCharaFirstWeapon().chara4And5;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x1dc27d0);
        *Pointer<uint64_t>(n2 + 16) = chara4And5;
        int n3 = a3 << 2;
        if (a4)
        {
            CTextureManager_DeleteTextureBlock(0x1c75870, 29);
            CTextureManager_DeleteTextureBlock(0x1c75870, 16);
            CTextureManager_CleanUpBuffer(0x1c75870);
            CTextureManager_CleanUpTextureList(0x1c75870);
            weaponModelBuffer().used = 0;
            wEffectModelBuffer().used = 0;
        }
        BtGetWeaponNamePath2(frame + 0xa0, frame + 0xe0, a3, 0);
        CCharacter_Initialize(0x1ea63e0);
        CCharacter_LoadPackData3(0x1ea63e0, a0, frame + 0xe0, 0x1f06670, 29, 0x1f06670, 1, 0);
        BtGetWeaponNamePath2(frame + 0xa0, frame + 0xe0, a3, 1);
        CCharacter_Initialize(0x1ea5230);
        CCharacter_LoadPackData3(0x1ea5230, a1, frame + 0xe0, 0x1f06670, 29, 0x1f06670, 1, 0);
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int chara = int8_t(dunStatus->chara);
        int weaponSlots = int8_t(Pointer<CDngStatusData>(chara + dunStatus.address)->weaponSlots[0]);
        BtGetWeaponNamePath2(frame + 0xa0, frame + 0xe0, a3, int16_t(Pointer<WeaponHave>(weaponSlots * 248 + (chara * 2728 + dunStatus.address) + 17676)->weaponId) - Pointer<LoadWeapon2Frame>(n3 + (frame + 0))->firstWeapons[0]);
        CCharacter_Initialize(0x1ea4080);
        CCharacter_LoadPackData3(0x1ea4080, a2, frame + 0xe0, 0x1f06670, 29, 0x1f06670, 1, 0);
        EquipWeaponFrame(0x1ea4080, a3, w.dunWeaponFlag);
        int used = weaponModelBuffer().used;
        wEffectModelBuffer().base = weaponModelBuffer().base + (used << 4);
        wEffectModelBuffer().size = 210000 - charaModelBuffer().used - used;
        wEffectModelBuffer().used = 0;
        Pointer<CDngStatusData> dunStatus2(w.dunStatus);
        int chara2 = int8_t(dunStatus2->chara);
        int weaponSlots2 = int8_t(Pointer<CDngStatusData>(chara2 + dunStatus2.address)->weaponSlots[0]);
        MenuWeaponSpSet(w.dunPlayerChara, dunStatus2.address + chara2 * 2728 + weaponSlots2 * 248 + 17676);
        btActStatus().gauge = Float(100.0f).bits;
        btActStatus().ozumondPending = 0;
    }

    // void SwordDmgCheck1(float, int): the sword's damage checked against the monsters.
    DC_OVERLAY_ROUTINE(dun, 0x1db9b30, "SwordDmgCheck1__Ffi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1db9b94: goto L1db9b94;
        case 0x1db9ba4: goto L1db9ba4;
        case 0x1db9bb0: goto L1db9bb0;
        case 0x1db9bc4: goto L1db9bc4;
        case 0x1db9c08: goto L1db9c08;
        case 0x1db9c3c: goto L1db9c3c;
        case 0x1db9c4c: goto L1db9c4c;
        case 0x1db9c90: goto L1db9c90;
        case 0x1db9ca8: goto L1db9ca8;
        case 0x1db9cc4: goto L1db9cc4;
        case 0x1db9cfc: goto L1db9cfc;
        case 0x1db9d24: goto L1db9d24;
        case 0x1db9d90: goto L1db9d90;
        default: break;
        }
        call.open(0x80, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[22] = f[12];
        r[16] = r[4];
        r[6].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[4].uw[0] + r[6].uw[0]) + 0x4340)));
        r[3].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx((r[6].uw[0] + r[2].uw[0]) + r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0x450c);
        f[20] = DC_MEMBER(WeaponHave, whp, call.ram, r[2].uw[0] + 0x451c);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, maxWhp, call.ram, r[2].uw[0] + 0x4518)));
        if (call.callGuest(8, 0x1103f0, 0x1db9b94)) // litodp
            return;
    L1db9b94:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7fd8));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1db9ba4)) // dpmul
            return;
    L1db9ba4:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db9bb0)) // dptofp
            return;
    L1db9bb0:
        f[21] = f[0];
        f[12] = f[22];
        r[4] = r[16];
        if (call.callGuest(8, 0x1b5d90, 0x1db9bc4)) // BattleSubWeaponDmg
            return;
    L1db9bc4:
        r[16] = r[2];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
        r[3].ud[0] = 0x110;
        if (r[4].ud[0] == r[3].ud[0])
        {
            f[0] = DC_FIELD(WeaponHave, whp, call.ram, r[17].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[21]);
                call.leaveCondition(c);
                if (!c)
                    goto L1db9c4c;
            }
            {
                const bool c = bozo::ps2f::lt(f[20], f[21]);
                call.leaveCondition(c);
                if (c)
                    goto L1db9c4c;
            }
            r[4].ud[0] = sx(world().nowWeaponHave);
            if (call.callGuest(8, 0x225aa0, 0x1db9c08)) // SetWeaponAttachStatus
                return;
        L1db9c08:
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).messageId = 0xb8;
            r[2].ud[0] = 0xf0;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).framesLeft = r[2].uw[0];
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).altWindow = 0;
            r[4].ud[0] = 0x6f;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1db9c3c)) // SndSePlay
                return;
        L1db9c3c:
            r[4].ud[0] = sx(world().dunPlayerChara);
            r[5] = r[17];
            if (call.callGuest(8, 0x20cf30, 0x1db9c4c)) // MenuWeaponSpSet
                return;
        }
    L1db9c4c:
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 0x1dc0000;
            r[2].ud[0] = 0x1dc27f0;
            r[3].ud[0] = sx(call.sp() + 0x40);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = 0x1dc0000;
            r[2].ud[0] = 0x1dc2800;
            r[3].ud[0] = sx(call.sp() + 0x50);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x1db9c90)) // sceVu0CopyVector
                return;
        L1db9c90:
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
            r[2].ud[0] = 0x1dc0000;
            r[5].ud[0] = 0x1dc30e0;
            if (call.callGuest(8, 0x128700, 0x1db9ca8)) // CFrame::SearchFrame
                return;
        L1db9ca8:
            r[4] = r[2];
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x128d60, 0x1db9cc4)) // CFrame::GetWorldPosition
                    return;
            L1db9cc4:
                f[12] = 0x3fc00000;
                r[2].ud[0] = 0x1ec0000;
                r[4].ud[0] = 0x1ebdae0;
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6].ud[0] = sx(call.sp() + 0x40);
                r[7].ud[0] = 4;
                f[13] = gpWord(call, -0x7bec);
                f[14] = f[13];
                f[15] = gpWord(call, -0x7d70);
                r[8].ud[0] = 0x20;
                f[16] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74);
                if (call.callGuest(8, 0x1b2e90, 0x1db9cfc)) // CHitMark::Set
                    return;
            }
        L1db9cfc:
            r[3].ud[0] = 1;
            if (r[16].ud[0] == r[3].ud[0])
            {
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea63e0;
                r[6].ud[0] = sx(w.dunWeaponFlag);
                if (call.callGuest(8, 0x1db9660, 0x1db9d24)) // EquipWeaponFrame
                    return;
            L1db9d24:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
                r[3].ud[0] = 5;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 56) >> 56);
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] != r[3].ud[0])
                        goto L1db9d68;
                }
                r[3].ud[0] = 0x1e90000;
                r[3].ud[0] = 0x1e97bc0;
                world().dunShotEffect = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
            }
        L1db9d68:
            r[3].ud[0] = 2;
            if (r[16].ud[0] == r[3].ud[0])
            {
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea5230;
                r[6].ud[0] = sx(w.dunWeaponFlag);
                if (call.callGuest(8, 0x1db9660, 0x1db9d90)) // EquipWeaponFrame
                    return;
            L1db9d90:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
                r[3].ud[0] = 5;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 56) >> 56);
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] != r[3].ud[0])
                        goto L1db9dd4;
                }
                r[3].ud[0] = 0x1e90000;
                r[3].ud[0] = 0x1e97bc0;
                world().dunShotEffect = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
            }
        }
    L1db9dd4:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x80, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db9b30, 0x1db9b94, 0x1db9ba4, 0x1db9bb0, 0x1db9bc4, 0x1db9c08, 0x1db9c3c, 0x1db9c4c,
                            0x1db9c90, 0x1db9ca8, 0x1db9cc4, 0x1db9cfc, 0x1db9d24, 0x1db9d90);

    // void BattleActionOn_Jinn(): the Jinn character's action started.
    DC_OVERLAY_FUNCTION(dun, 0x1dbc8a0, "BattleActionOn_Jinn__Fv", void, BattleActionOn_Jinn, ())
    {
        if (btActStatus().attackRunning)
            return;
        if (fptosi(asFloat(btActStatus().gauge)) != 100)
            return;
        btActStatus().buttonReleased = 0;
        btActStatus().attackScale = 0;
        btActStatus().attackKind = 11;
        btActStatus().attackRunning = 1;
        btActStatus().gauge = 0;
        world().dunBattleTold = 1;
        SndSePlay(400, -1, 0);
    }

    // void BattleActionOn_Ruby(): Ruby's action started.
    DC_OVERLAY_FUNCTION(dun, 0x1dbcf00, "BattleActionOn_Ruby__Fv", void, BattleActionOn_Ruby, ())
    {
        if (btActStatus().attackRunning)
            return;
        if (fptosi(asFloat(btActStatus().gauge)) != 100)
            return;
        btActStatus().buttonReleased = 0;
        btActStatus().attackKind = 11;
        btActStatus().attackRunning = 1;
        btActStatus().gauge = 0;
        btActStatus().attackScale = 0;
        world().dunBattleTold = 1;
    }

    // void EquipWeaponFrame(CCharacter *, int, int): the weapon put on the character's frame, its colour set.
    DC_OVERLAY_FUNCTION(dun, 0x1db9660, "EquipWeaponFrame__FP10CCharacterii", void, EquipWeaponFrame, (int a0, int a1, int a2))
    {
        World &w = world();
        w.dunPlayerChara = a0;
        int frame2;
        if (a2 && a1 == 1)
            frame2 = CFrame_SearchFrame(charaHand().rootFrame, 0x1dc30d8);
        else
            frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30e0);
        if (!frame2)
        {
            printf(int(0x1dc30f0));
            return;
        }
        Pointer<CCharacter> dunPlayerChara(w.dunPlayerChara);
        callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara->vtable)->setPositionXyz, int(dunPlayerChara.address), Float(0.0f), Float(0.0f), Float(0.0f));
        Pointer<CCharacter> dunPlayerChara2(w.dunPlayerChara);
        callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara2->vtable)->setRotationXyz, int(dunPlayerChara2.address), Float(0.0f), Float(0.0f), Float(0.0f));
        int n = frame2;
        CFrame_SetReference(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, n);
        Pointer<CCharacter> dunPlayerChara3(w.dunPlayerChara);
        callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara3->vtable)->step, int(dunPlayerChara3.address), n);
        for (int i = 0; turn(i < 32); i++)
            Element(CWeaponFx, words490, uint32_t((i << 2) + 0x1e593d0)) = 0;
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
        CWeaponEffect_InitSet(0x1e58f40, Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc2f98, 0x1dc2fa0);
        SetWeaponColor();
    }

    // void BtLoadMonstor(int): the floor's monsters loaded (dunMonsterData).
    DC_OVERLAY_ROUTINE(dun, 0x1db9330, "BtLoadMonstor__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db936c: goto L1db936c;
        case 0x1db93a8: goto L1db93a8;
        case 0x1db93b0: goto L1db93b0;
        case 0x1db93e4: goto L1db93e4;
        case 0x1db93bc: goto L1db93bc;
        case 0x1db9408: goto L1db9408;
        case 0x1db941c: goto L1db941c;
        case 0x1db942c: goto L1db942c;
        case 0x1db943c: goto L1db943c;
        case 0x1db9454: goto L1db9454;
        case 0x1db945c: goto L1db945c;
        case 0x1db9470: goto L1db9470;
        case 0x1db949c: goto L1db949c;
        case 0x1db9488: goto L1db9488;
        case 0x1db9554: goto L1db9554;
        case 0x1db9518: goto L1db9518;
        case 0x1db9570: goto L1db9570;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[1].ud[0] = 0x1f00000;
        monstorModelBuffer(call.ram).used = 0;
        r[5].ud[0] = sx(world().btUraDungeon);
        r[4].ud[0] = sx(world().nowMonstorUnit);
        DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]) = 0;
        r[6] = {};
        goto L1db938c;
        for (;;)
        {
        L1db936c:
            r[2].ud[0] = 0x1f00000;
            r[3].ud[0] = sx(0x1f066e0u + (r[6].uw[0] << 4));
            r[2].ud[0] = sx(r[4].uw[0] + (r[6].uw[0] << 2));
            DC_ELEMENT(CMonstorUnit, allocs, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1db938c:
            r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db936c))
                return;
        }
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CMonstorUnit, pendingEvent, call.ram, r[4].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x1df9f0, 0x1db93a8)) // CMonstorUnit::CleanViewMonstor
            return;
    L1db93a8:
        if (call.callGuest(8, 0x1e67a0, 0x1db93b0)) // BtSetEventExtendTable
            return;
    L1db93b0:
        r[16] = {};
        goto L1db93e8;
        for (;;)
        {
        L1db93bc:
            r[3].ud[0] = sx(((((r[16].uw[0] << 2) + r[16].uw[0]) << 1) + r[16].uw[0]) << 3);
            r[2].ud[0] = 0x1d90000;
            r[2].ud[0] = 0x1d88c80;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x1db93e4)) // CTexAnimeData::Initialize
                return;
        L1db93e4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1db93e8:
            r[2].ud[0] = sd(r[16].ud[0]) < 320 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db93bc))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x2a;
        if (call.callGuest(8, 0x133700, 0x1db9408)) // CTextureManager::DeleteTextureBlock
            return;
    L1db9408:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x26;
        if (call.callGuest(8, 0x133700, 0x1db941c)) // CTextureManager::DeleteTextureBlock
            return;
    L1db941c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x1337f0, 0x1db942c)) // CTextureManager::CleanUpBuffer
            return;
    L1db942c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x1db943c)) // CTextureManager::CleanUpTextureList
            return;
    L1db943c:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc30c0;
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db9454)) // LoadFile
            return;
    L1db9454:
        if (call.callGuest(8, 0x153f70, 0x1db945c)) // wait_now_loading_vsync
            return;
    L1db945c:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = 0x1f066d0;
        if (call.callGuest(8, 0x126f70, 0x1db9470)) // LoadCollisionFile
            return;
    L1db9470:
        r[3].ud[0] = sx(world().nowMonstorUnit);
        DC_FIELD(CMonstorUnit, frame, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[18].ud[0] = sx(w.dunMonsterData);
        r[16] = {};
        goto L1db94a0;
        for (;;)
        {
        L1db9488:
            r[2].ud[0] = 0xa160;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            if (call.callGuest(8, 0x1ae440, 0x1db949c)) // CSHOT_EFFECT::Initialize
                return;
        L1db949c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1db94a0:
            r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db9488))
                return;
        }
        r[16] = {};
        if (r[17].ud[0] == 0)
        {
            r[3].ud[0] = sx(world().dunNumber << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x2917b0u + r[3].uw[0]);
            r[17].ud[0] = sx(DC_ELEMENT(DunMonsterTables, tables, call.ram, r[2].uw[0]));
        }
        else
        {
            r[3].ud[0] = sx(world().dunNumber << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x2917d0u + r[3].uw[0]);
            r[17].ud[0] = sx(DC_ELEMENT(DunMonsterTables, tables2, call.ram, r[2].uw[0]));
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, world().dunStatus)));
        r[2].ud[0] = sx(((r[3].uw[0] << 3) - r[3].uw[0]) << 4);
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[18] = {};
        goto L1db955c;
    L1db9518:
        r[6].ud[0] = sx(word(call, ((((r[18].uw[0] << 1) + r[18].uw[0]) << 2) + r[17].uw[0]) + 0x4));
        r[2].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[2].ud[0])
        {
            r[4].ud[0] = sx(world().nowMonstorUnit);
            r[5] = r[16];
            r[7].ud[0] = 0x26;
            r[2].ud[0] = 0x1f00000;
            r[8].ud[0] = 0x1f066d0;
            if (call.callGuest(8, 0x1dfe90, 0x1db9554)) // CMonstorUnit::SetupBaseModel
                return;
        L1db9554:
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1db955c:
            r[2].ud[0] = sd(r[18].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1db9518))
                    return;
                goto L1db9518;
            }
        }
        if (call.callGuest(8, 0x1dac070, 0x1db9570)) // MemoryMapDump
            return;
    L1db9570:
        call.close(0x40, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db9330, 0x1db936c, 0x1db93a8, 0x1db93b0, 0x1db93e4, 0x1db93bc, 0x1db9408, 0x1db941c,
                            0x1db942c, 0x1db943c, 0x1db9454, 0x1db945c, 0x1db9470, 0x1db949c, 0x1db9488, 0x1db9554,
                            0x1db9518, 0x1db9570);
    DC_OVERLAY_WAITS(dun, 0x1db9330);

    // void DrawTargetLife(): the target's life bar drawn (if the config shows it).
    DC_OVERLAY_FUNCTION(dun, 0x1dbfd10, "DrawTargetLife__Fv", void, DrawTargetLife, ())
    {
        Frame<0x60> frame;
        World &w = world();
        if (!enemyLifeGage().targetSet)
            return;
        if (!enemyLifeGage().barEnabled)
            return;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        if (configData->targetLife)
            return;
        int n = enemyLifeGage().gaugeX - 32;
        enemyLifeGage().gaugeY = (int(enemyLifeGage().gaugeY) >> 1) << 1;
        int fptosi2 = fptosi(64.0f / Float(int(enemyLifeGage().lifeMax)) * Float(int(enemyLifeGage().lifeNow)));
        if (n >= 577)
            return;
        if (n < 0)
            return;
        int gaugeY = enemyLifeGage().gaugeY;
        if (gaugeY >= 481)
            return;
        if (gaugeY < 0)
            return;
        Pointer<IntRect>(frame + 0x30)->x = n - 1;
        Member(IntRect, y, frame + 0x34) = gaugeY - 1;
        Member(IntRect, w, frame + 0x38) = Float(Float::raw(0x42)).bits;
        Member(IntRect, h, frame + 0x3c) = Float(Float::raw(0x6)).bits;
        set2DSpriteC4(0, frame + 0x30, 0x2a2308, 0x2a230c, 0x2a2308, 0x2a230c);
        int gaugeY2 = enemyLifeGage().gaugeY;
        Pointer<IntRect>(frame + 0x40)->x = n;
        Member(IntRect, y, frame + 0x44) = gaugeY2;
        Member(IntRect, w, frame + 0x48) = Float(Float::raw(0x40)).bits;
        Member(IntRect, h, frame + 0x4c) = Float(Float::raw(0x4)).bits;
        set2DSpriteC4(0, frame + 0x40, 0x2a2310, 0x2a2310, 0x2a2310, 0x2a2310);
        int gaugeY3 = enemyLifeGage().gaugeY;
        Pointer<IntRect>(frame + 0x50)->x = n;
        Member(IntRect, y, frame + 0x54) = gaugeY3;
        Member(IntRect, w, frame + 0x58) = fptosi2;
        Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0x4)).bits;
        set2DSpriteC4(0, frame + 0x50, 0x2a2300, 0x2a2304, 0x2a2300, 0x2a2304);
    }

    // EquipReAttach(CCharacter *, int): it calls CFrame::SearchFrame, CFrame::SetReference.
    DC_OVERLAY_FUNCTION(dun, 0x1db9590, "EquipReAttach__FP10CCharacteri", void, EquipReAttach, (Pointer<CCharacter> a0, int a1))
    {
        int frame2;
        if (a1)
            frame2 = CFrame_SearchFrame(charaHand().rootFrame, 0x1dc30d8);
        else
            frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30e0);
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->setPositionXyz, int(a0.address), Float(0.0f), Float(0.0f), Float(0.0f));
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->setRotationXyz, int(a0.address), Float(0.0f), Float(0.0f), Float(0.0f));
        CFrame_SetReference(a0->rootFrame, frame2);
    }
}
