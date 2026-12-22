// The fire bar shot (CSHOT_FIREBAR::Step, a weapon's effect in the dungeon): each of its 24 flames moves, shrinks
// by 4 a frame and turns, every 30th frame a hit set where it is (the battle's collision list, with the weapon's
// element), and dies at 32 or less. The 30-frame cycle and its first-call byte left guest RAM for the native world
// (world.h: fireBar...). The other shots (CSHOT::step, CSHOT_EFFECT::Step, CSHOT_MACHINGUN::Step) set their hits in the
// floor's collision data (world.h: dunCollision).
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CSHOT_FIREBAR::Step(): flame i has its position at + 16 i, its velocity at + 0x400 + 16 i, its turn at
    // + 0x800 + 4 i (up by gp - 0x7A3C's 0.06), its size at + 0x900 + 4 i, its hit size at + 0xA00 + 4 i and its
    // state at + 0xC00 + 4 i (0 alive, -1 dead). On the cycle's frame 0 a live flame's hit is set (CCollisionData::
    // Set on dunCollision's list: the position, the hit size, 2, 2, 2, 0, 0, 1.0), the new entry (+ 0x3D80's index,
    // 0xA0 each) given kind 5, 6, the player's (nowWeaponHave) attack (+ 0xEE, a half), the player + 0x1C, and the
    // weapon's element (GetWeaponElementAttr of + 0x16, a byte).
    DC_FUNCTION(0x1aefa0, "Step__13CSHOT_FIREBARFv", void, CSHOT_FIREBAR_Step, (int self))
    {
        World &w = world();
        if (!w.fireBarStarted)
        {
            w.fireBarFrame = 0;
            w.fireBarStarted = 1;
        }
        w.fireBarFrame++;
        if (int(w.fireBarFrame) >= 30)
            w.fireBarFrame = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            Pointer<CSHOT_FIREBAR> sHOT_FIREBAR((i << 2) + self);
            int n = sHOT_FIREBAR.address + 3072;
            int state = sHOT_FIREBAR->state[0];
            if (state != -1 && !state)
            {
                int n2 = sHOT_FIREBAR.address + 2304;
                sHOT_FIREBAR->fade[0] = (asFloat(sHOT_FIREBAR->fade[0]) - 4.0f).bits;
                sHOT_FIREBAR->turn[0] = (asFloat(sHOT_FIREBAR->turn[0]) + asFloat(*Pointer<uint32_t>(0x2a1db4))).bits;
                if (!w.fireBarFrame)
                {
                    CCollisionData_Set(w.dunCollision, self + (i << 4), sHOT_FIREBAR->hitSize[0], 2, 4.0f, 1.0f, 2, 2, 0, 0);
                    Pointer<CCollisionData> dunCollision(w.dunCollision);
                    int lastSet = dunCollision->lastSet;
                    dunCollision->entries[lastSet].tagKind = 5;
                    int lastSet2 = dunCollision->lastSet;
                    dunCollision->entries[lastSet2].tagId = 6;
                    Pointer<CCollisionData> dunCollision2(w.dunCollision);
                    int lastSet3 = dunCollision2->lastSet;
                    dunCollision2->entries[lastSet3].word6C = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags);
                    Pointer<CCollisionData> dunCollision3(w.dunCollision);
                    int lastSet4 = dunCollision3->lastSet;
                    dunCollision3->entries[lastSet4].word64 = w.nowWeaponHave + 28;
                    Pointer<CCollisionData> dunCollision4(w.dunCollision);
                    int weaponElementAttr = GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
                    int lastSet5 = dunCollision4->lastSet;
                    Pointer<CollisionEntry>((((lastSet5 << 2) + lastSet5) << 5) + dunCollision4.address)->attribute = weaponElementAttr;
                }
                int n3 = (i << 4) + self;
                for (uint32_t n4 = 0; n4 < 12; n4 += 4)
                    *Pointer<uint32_t>(n3 + n4) = (asFloat(*Pointer<uint32_t>(n3 + n4)) + asFloat(*Pointer<uint32_t>(n3 + 1024 + n4))).bits;
                if (asFloat(Element(CSHOT_FIREBAR, fade, uint32_t(n2))) <= 32.0f)
                    Element(CSHOT_FIREBAR, state, uint32_t(n)) = -1;
            }
            i++;
        }
    }

    // void CSHOT::step(): the shots stepped (12).
    DC_FUNCTION(0x1abd10, "step__5CSHOTFv", void, CSHOT_step, (int self))
    {
        Frame<0x80> frame;
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int n = i << 2;
            Pointer<CShot> shot(n + self);
            int n2 = shot.address + 976;
            if (shot->active[0])
            {
                if (!shot->stopped[0])
                {
                    int n3 = i << 4;
                    int n4 = self + n3;
                    int n5 = n4 + 64;
                    if (!checkCollision(frame + 0x70, n5, n4 + 448, 2, 2.0f))
                    {
                        int n6 = n3 + self;
                        Pointer<FVector>(n6 + 64)->x = (asFloat(Pointer<FVector>(n6 + 64)->x) + asFloat(Pointer<FVector>(n6 + 448)->x)).bits;
                        Member(FVector, y, uint32_t(n6 + 68)) = (asFloat(Member(FVector, y, uint32_t(n6 + 68))) + asFloat(Member(FVector, y, uint32_t(n6 + 452)))).bits;
                        Member(FVector, z, uint32_t(n6 + 72)) = (asFloat(Member(FVector, z, uint32_t(n6 + 72))) + asFloat(Member(FVector, z, uint32_t(n6 + 456)))).bits;
                    }
                    else
                    {
                        CCollisionData_Set(w.dunCollision, n5, Pointer<CShot>(n + self)->power[0], 1, 3.0f, 0.0f, 2, 2, 0, 0);
                        Pointer<CCollisionData> dunCollision(w.dunCollision);
                        int lastSet = dunCollision->lastSet;
                        Pointer<CollisionEntry>((((lastSet << 2) + lastSet) << 5) + dunCollision.address)->tagKind = 1;
                        int lastSet2 = dunCollision->lastSet;
                        Pointer<CollisionEntry>((((lastSet2 << 2) + lastSet2) << 5) + dunCollision.address)->tagId = 0;
                        Pointer<CCollisionData> dunCollision2(w.dunCollision);
                        int weaponElementAttr = GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
                        int lastSet3 = dunCollision2->lastSet;
                        Pointer<CollisionEntry>((((lastSet3 << 2) + lastSet3) << 5) + dunCollision2.address)->attribute = weaponElementAttr;
                        Pointer<CCollisionData> dunCollision3(w.dunCollision);
                        int lastSet4 = dunCollision3->lastSet;
                        Pointer<CollisionEntry>((((lastSet4 << 2) + lastSet4) << 5) + dunCollision3.address)->word6C = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags);
                        Pointer<CCollisionData> dunCollision4(w.dunCollision);
                        int lastSet5 = dunCollision4->lastSet;
                        Pointer<CollisionEntry>((((lastSet5 << 2) + lastSet5) << 5) + dunCollision4.address)->word64 = w.nowWeaponHave + 28;
                        Element(CShot, active, uint32_t(n2)) = 0;
                    }
                }
                Pointer<CShot> shot2(n + self);
                shot2->life[0]--;
                if (int(shot2->life[0]) <= 0)
                    Element(CShot, active, uint32_t(n2)) = 0;
            }
            i++;
        }
    }

    // void CSHOT_EFFECT::Step(): a shot's effect stepped: its move, its hits set in the floor's collision data
    // (dunCollision).
    DC_FUNCTION(0x1ac180, "Step__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_Step, (Pointer<CShotEffect> self))
    {
        Frame<0x170> frame;
        World &w = world();
        int i, n2, n3, n4, steps, n5, n6, n7, n9, loops;
        int motions, n10, steps2, n11, lifeTimes, n13, set, setArg2, lastSet, lastSet2;
        int lastSet3, lastSet4, lastSet5, lastSet6, n14, n15, steps3, motions2, n16, n17;
        int sounds, n18, n19, n20, recWord38, steps4, motions3, n21, n22, sounds2;
        int steps5;
        uint32_t n, n8, checkCollision2, n12, dunCollision6, dunCollision7;
        Float motionFrame, f, radii, motionFrame2;
        Pointer<CCharacter> character;
        Pointer<BtShotEffect> shotData, shotData2, shotData3, shotData4, shotData5;
        Pointer<CShotEffect> shotEffect, shotEffect2;
        Pointer<CCollisionData> dunCollision, dunCollision2, dunCollision3, dunCollision4, dunCollision5;
        i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            n = i << 1;
            n2 = n + self.address;
            n3 = n2 + 40960;
            if (Element(CShotEffect, partOn, uint32_t(n3)))
            {
                n4 = n2 + 40944;
                steps = int16_t(Element(CShotEffect, steps, uint32_t(n4)));
                n5 = i * 4528;
                n6 = n5 + self.address;
                n7 = n6 + 5296;
                motionFrame = asFloat(Member(CCharacter, motionFrame, uint32_t(n6 + 5296)));
                n8 = n6 + 5380;
                f = Float(int(*Pointer<uint32_t>((int16_t(Pointer<BtShotEffect>(self->shotData)->motions[steps]) << 4) + Member(CCharacter, keyData, uint32_t(n6 + 5380)) + 4)));
                n9 = i << 2;
                loops = Pointer<CShotEffect>(n9 + self.address)->loops[0];
                if (loops != -1)
                {
                    if (steps < loops && motionFrame >= f - 1.0f && motionFrame <= f)
                    {
                        Element(CShotEffect, steps, uint32_t(n4)) = steps + 1;
                        Member(CCharacter, motionNo, uint32_t(n6 + 7720)) = int16_t(Pointer<BtShotEffect>(self->shotData)->motions[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]);
                        Member(CCharacter, motionFlags, uint32_t(n6 + 7716)) = 4;
                        Member(CCharacter, motionOverride, uint32_t(n6 + 7712)) = Float(-1.0f).bits;
                    }
                }
                else
                {
                    if (!steps && motionFrame >= f - 1.0f && motionFrame <= f)
                    {
                        Element(CShotEffect, steps, uint32_t(n4)) = steps + 1;
                        motions = int16_t(Pointer<BtShotEffect>(self->shotData)->motions[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]);
                        if (motions == -1)
                        {
                            Element(CShotEffect, partOn, uint32_t(n3)) = 0;
                            goto L1;
                        }
                        Member(CCharacter, motionFrame, uint32_t(n7)) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(n8) + (motions << 4)))).bits;
                        Member(CCharacter, motionNo, uint32_t(n6 + 7720)) = int16_t(Pointer<BtShotEffect>(self->shotData)->motions[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]);
                        Member(CCharacter, motionFlags, uint32_t(n6 + 7716)) = 4;
                        Member(CCharacter, motionOverride, uint32_t(n6 + 7712)) = Float(-1.0f).bits;
                    }
                    n10 = self.address + n5;
                    character = Pointer<CCharacter>(n10 + 4544);
                    callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, uint32_t(n10 + 4704)))->getPositionPtr, int(character.address), int(frame + 0x120), int(-1), steps);
                    callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->getPositionPtr, int(character.address), int(frame + 0x110));
                    checkCollision2 = 0;
                    steps2 = int16_t(Element(CShotEffect, steps, uint32_t(n4)));
                    if (steps2 < 2)
                    {
                        shotData = Pointer<BtShotEffect>(self->shotData);
                        checkCollision2 = checkCollision(frame + 0x110, frame + 0x120, self.address + (i << 4) + 40768, shotData->targetMask, asFloat(shotData->radii[steps2]));
                    }
                    n11 = n9 + self.address + 41200;
                    lifeTimes = Element(CShotEffect, lifeTimes, uint32_t(n11));
                    if (lifeTimes > 0)
                        Element(CShotEffect, lifeTimes, uint32_t(n11)) = lifeTimes - 1;
                    shotData2 = Pointer<BtShotEffect>(self->shotData);
                    radii = asFloat(shotData2->radii[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]);
                    if (radii > 0.0f && Element(CShotEffect, lifeTimes, uint32_t(n11)))
                    {
                        n12 = i + self.address + 41280;
                        n13 = int8_t(*Pointer<uint8_t>(n12));
                        if (n13 > 0)
                            *Pointer<uint8_t>(n12) = n13 - 1;
                        else
                        {
                            set = CCollisionData_Set(w.dunCollision, frame + 0x110, Pointer<CShotEffect>(n9 + self.address)->damages[0], 2, radii, 1.0f, shotData2->targetMask, shotData2->hitKind, shotData2->attribute, 0);
                            if (set != -1)
                            {
                                shotEffect = Pointer<CShotEffect>(n9 + self.address);
                                setArg2 = shotEffect->setArg2[0];
                                shotEffect2 = Pointer<CShotEffect>(n + self.address);
                                dunCollision = Pointer<CCollisionData>(w.dunCollision);
                                lastSet = dunCollision->lastSet;
                                Pointer<CollisionEntry>((((lastSet << 2) + lastSet) << 5) + dunCollision.address)->tagKind = int16_t(shotEffect2->userIds[0]);
                                lastSet2 = dunCollision->lastSet;
                                Pointer<CollisionEntry>((((lastSet2 << 2) + lastSet2) << 5) + dunCollision.address)->tagId = setArg2;
                                dunCollision2 = Pointer<CCollisionData>(w.dunCollision);
                                lastSet3 = dunCollision2->lastSet;
                                Pointer<CollisionEntry>((((lastSet3 << 2) + lastSet3) << 5) + dunCollision2.address)->word6C = shotEffect->wepStatus[0];
                                dunCollision3 = Pointer<CCollisionData>(w.dunCollision);
                                lastSet4 = dunCollision3->lastSet;
                                Pointer<CollisionEntry>((((lastSet4 << 2) + lastSet4) << 5) + dunCollision3.address)->word64 = shotEffect->vsMonsters[0];
                                dunCollision4 = Pointer<CCollisionData>(w.dunCollision);
                                lastSet5 = dunCollision4->lastSet;
                                Pointer<CollisionEntry>((((lastSet5 << 2) + lastSet5) << 5) + dunCollision4.address)->ownerUnit = int16_t(shotEffect2->userIds2[0]);
                                dunCollision5 = Pointer<CCollisionData>(w.dunCollision);
                                lastSet6 = dunCollision5->lastSet;
                                Pointer<CollisionEntry>((((lastSet6 << 2) + lastSet6) << 5) + dunCollision5.address)->word68 = shotEffect->enemyAttrs[0];
                                if (Pointer<BtShotEffect>(self->shotData)->hitKind == 3)
                                {
                                    n14 = (i << 4) + self.address;
                                    Member(FVector, w, uint32_t(n14 + 40780)) = Float(1.0f).bits;
                                    if (asFloat(Pointer<BtShotEffect>(self->shotData)->speeds[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]) <= 0.0f)
                                    {
                                        sceVu0CopyVector(frame + 0x130, 0x1ea1d30);
                                        Pointer<FVector>(frame + 0x140)->x = (asFloat(Pointer<FVector>(frame + 0x130)->x) - asFloat(Pointer<FVector>(frame + 0x120)->x)).bits;
                                        Member(FVector, y, frame + 0x144) = 0;
                                        Member(FVector, z, frame + 0x148) = (asFloat(Member(FVector, z, frame + 0x138)) - asFloat(Member(FVector, z, frame + 0x128))).bits;
                                        Member(FVector, w, frame + 0x14c) = Float(1.0f).bits;
                                        n15 = frame + 0x140;
                                        sceVu0Normalize(n15, n15);
                                        dunCollision6 = w.dunCollision;
                                        sceVu0Normalize(frame + 0x150, frame + 0x140);
                                        radii = 1.0f;
                                        sceVu0ScaleVectorXYZ(dunCollision6 + (((set << 2) + set) << 5) + 32, frame + 0x150, 1.0f);
                                    }
                                    else
                                    {
                                        dunCollision7 = w.dunCollision;
                                        sceVu0Normalize(frame + 0x160, n14 + 40768);
                                        radii = 1.0f;
                                        sceVu0ScaleVectorXYZ(dunCollision7 + (((set << 2) + set) << 5) + 32, frame + 0x160, 1.0f);
                                    }
                                }
                                *Pointer<uint8_t>(n12) = Pointer<CShotEffect>(i + self.address)->waits[0];
                            }
                        }
                    }
                    if (checkCollision2)
                    {
                        steps3 = int16_t(Element(CShotEffect, steps, uint32_t(n4)));
                        if (steps3 == 1)
                        {
                            Element(CShotEffect, steps, uint32_t(n4)) = steps3 + 1;
                            motions2 = int16_t(Pointer<BtShotEffect>(self->shotData)->motions[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]);
                            if (motions2 == -1)
                            {
                                Element(CShotEffect, partOn, uint32_t(n3)) = 0;
                                shotData3 = Pointer<BtShotEffect>(self->shotData);
                                if (int16_t(shotData3->endAction) != 100)
                                    goto L1;
                                SetBombEffect(frame + 0x110, shotData3->targetMask, shotData3->bombDamage, asFloat(shotData3->bombScale));
                                goto L1;
                            }
                            if (motions2 != -1)
                            {
                                Member(CCharacter, motionFrame, uint32_t(n7)) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(n8) + (motions2 << 4)))).bits;
                                n16 = n5 + self.address;
                                Member(CCharacter, motionNo, uint32_t(n16 + 7720)) = int16_t(Pointer<BtShotEffect>(self->shotData)->motions[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]);
                                Member(CCharacter, motionFlags, uint32_t(n16 + 7716)) = 6;
                                Member(CCharacter, motionOverride, uint32_t(n16 + 7712)) = Float(-1.0f).bits;
                                n17 = self.address + (i << 4) + 40768;
                                sceVu0Normalize(n17, n17);
                                sceVu0ScaleVectorXYZ(n17, n17, asFloat(Pointer<BtShotEffect>(self->shotData)->speeds[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]));
                                sounds = Pointer<BtShotEffect>(self->shotData)->sounds[int16_t(Element(CShotEffect, steps, uint32_t(n4)))];
                                if (sounds != -1 && !Pointer<CShotEffect>(i + self.address)->noSound[0])
                                    SndSePlay(sounds, -1, 0);
                            }
                        }
                    }
                    else
                    {
                        n18 = i << 4;
                        n19 = n18 + self.address;
                        Pointer<FVector>(frame + 0x120)->x = (asFloat(Pointer<FVector>(frame + 0x120)->x) + asFloat(Pointer<FVector>(n19 + 40768)->x)).bits;
                        Member(FVector, y, frame + 0x124) = (asFloat(Member(FVector, y, frame + 0x124)) + asFloat(Member(FVector, y, uint32_t(n19 + 40772)))).bits;
                        Member(FVector, z, frame + 0x128) = (asFloat(Member(FVector, z, frame + 0x128)) + asFloat(Member(FVector, z, uint32_t(n19 + 40776)))).bits;
                        callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->setPositionPtr, int(character.address), int(frame + 0x120), Float(radii));
                        if (int16_t(Element(CShotEffect, steps, uint32_t(n4))) == 1)
                        {
                            n20 = n9 + self.address + 40912;
                            recWord38 = Element(CShotEffect, recWord38, uint32_t(n20));
                            if (recWord38 != -1)
                            {
                                Element(CShotEffect, recWord38, uint32_t(n20)) = recWord38 - 1;
                                if (Element(CShotEffect, recWord38, uint32_t(n20)) == 0xffffffff)
                                {
                                    Element(CShotEffect, steps, uint32_t(n4)) += 2;
                                    steps4 = int16_t(Element(CShotEffect, steps, uint32_t(n4)));
                                    motions3 = int16_t(Pointer<BtShotEffect>(self->shotData)->motions[steps4]);
                                    if (motions3 == -1)
                                    {
                                        Element(CShotEffect, partOn, uint32_t(n3)) = 0;
                                        shotData4 = Pointer<BtShotEffect>(self->shotData);
                                        if (int16_t(shotData4->endAction) != 100)
                                            goto L1;
                                        SetBombEffect(frame + 0x110, shotData4->targetMask, shotData4->bombDamage, asFloat(shotData4->bombScale));
                                        goto L1;
                                    }
                                    if (steps4 != -1)
                                    {
                                        Member(CCharacter, motionFrame, uint32_t(n7)) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(n8) + (motions3 << 4)))).bits;
                                        n21 = n5 + self.address;
                                        Member(CCharacter, motionNo, uint32_t(n21 + 7720)) = int16_t(Pointer<BtShotEffect>(self->shotData)->motions[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]);
                                        Member(CCharacter, motionFlags, uint32_t(n21 + 7716)) = 6;
                                        Member(CCharacter, motionOverride, uint32_t(n21 + 7712)) = Float(-1.0f).bits;
                                        n22 = self.address + n18 + 40768;
                                        sceVu0Normalize(n22, n22);
                                        sceVu0ScaleVectorXYZ(n22, n22, asFloat(Pointer<BtShotEffect>(self->shotData)->speeds[int16_t(Element(CShotEffect, steps, uint32_t(n4)))]));
                                        sounds2 = Pointer<BtShotEffect>(self->shotData)->sounds[int16_t(Element(CShotEffect, steps, uint32_t(n4)))];
                                        if (sounds2 != -1 && !Pointer<CShotEffect>(i + self.address)->noSound[0])
                                            SndSePlay(sounds2, -1, 0);
                                    }
                                }
                            }
                        }
                    }
                    steps5 = int16_t(Element(CShotEffect, steps, uint32_t(n4)));
                    if (steps5 == 2 || steps5 == 3)
                    {
                        motionFrame2 = asFloat(Member(CCharacter, motionFrame, uint32_t(n7)));
                        if (motionFrame2 >= f - 1.0f && motionFrame2 < f)
                        {
                            Element(CShotEffect, partOn, uint32_t(n3)) = 0;
                            shotData5 = Pointer<BtShotEffect>(self->shotData);
                            if (int16_t(shotData5->endAction) == 100)
                                SetBombEffect(frame + 0x110, shotData5->targetMask, shotData5->bombDamage, asFloat(shotData5->bombScale));
                        }
                    }
                }
            }
        L1:
            i++;
        }
    }

    // void CSHOT_MACHINGUN::Step(): the machine gun's shots stepped.
    DC_FUNCTION(0x1ae750, "Step__15CSHOT_MACHINGUNFv", void, CSHOT_MACHINGUN_Step, (int self))
    {
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = i << 2;
            Pointer<CShotMachinegun> shotMachinegun(n + self);
            int n2 = shotMachinegun.address + 640;
            if (int(shotMachinegun->age[0]) > 0)
            {
                Element(CShotMachinegun, age, uint32_t(n2))++;
                if (int(Element(CShotMachinegun, age, uint32_t(n2))) >= 240)
                    Element(CShotMachinegun, age, uint32_t(n2)) = 0;
                else
                {
                    int n3 = i << 4;
                    Pointer<FVector> fVector(self + n3);
                    int checkCollision2 = checkCollision(fVector, fVector, fVector.address + 256, 2, 2.0f);
                    if (checkCollision2 == 1)
                    {
                        CHIT_MACHINGUN_EFFECT_Set(0x1efc000, fVector);
                        Element(CShotMachinegun, age, uint32_t(n2)) = 0;
                    }
                    if (checkCollision2 == 3)
                    {
                        CCollisionData_Set(w.dunCollision, fVector, Pointer<CShotMachinegun>(n + self)->power[0], 2, 4.0f, 1.0f, 2, 2, 0, 0);
                        Pointer<CCollisionData> dunCollision(w.dunCollision);
                        int weaponElementAttr = GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
                        int lastSet = dunCollision->lastSet;
                        Pointer<CollisionEntry>((((lastSet << 2) + lastSet) << 5) + dunCollision.address)->attribute = weaponElementAttr;
                        Pointer<CCollisionData> dunCollision2(w.dunCollision);
                        int lastSet2 = dunCollision2->lastSet;
                        Pointer<CollisionEntry>((((lastSet2 << 2) + lastSet2) << 5) + dunCollision2.address)->word64 = w.nowWeaponHave + 28;
                        Pointer<CCollisionData> dunCollision3(w.dunCollision);
                        int lastSet3 = dunCollision3->lastSet;
                        Pointer<CollisionEntry>((((lastSet3 << 2) + lastSet3) << 5) + dunCollision3.address)->word6C = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags);
                        Pointer<CCollisionData> dunCollision4(w.dunCollision);
                        int lastSet4 = dunCollision4->lastSet;
                        Pointer<CollisionEntry>((((lastSet4 << 2) + lastSet4) << 5) + dunCollision4.address)->tagKind = 5;
                        int lastSet5 = dunCollision4->lastSet;
                        Pointer<CollisionEntry>((((lastSet5 << 2) + lastSet5) << 5) + dunCollision4.address)->tagId = 6;
                        Element(CShotMachinegun, age, uint32_t(n2)) = 0;
                    }
                    Pointer<FVector> fVector2(n3 + self);
                    fVector->x = (asFloat(fVector->x) + asFloat(Pointer<FVector>(fVector2.address + 256)->x)).bits;
                    fVector2->y = (asFloat(fVector2->y) + asFloat(Member(FVector, y, uint32_t(fVector2.address + 260)))).bits;
                    fVector2->z = (asFloat(fVector2->z) + asFloat(Member(FVector, z, uint32_t(fVector2.address + 264)))).bits;
                }
            }
            i++;
        }
    }

    // int checkCollision(float *, float *, float *, int, float): a shot's path checked against the floor's collision.
    DC_FUNCTION(0x1ab740, "checkCollision__FPfPfPfif", int, checkCollision, (int a0, Pointer<FVector> a1, int a2, int a3, Float a4))
    {
        Frame<0x100> frame;
        World &w = world();
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        Pointer<CollisionPoly> n1_Alloc(CDataAlloc2_1_Alloc(w.workBuffer, 1280));
        int setCollisionData2 = setCollisionData(w.nowDngMap, n1_Alloc, a1, 20.0f, 1.5f);
        if (setCollisionData2 >= 256)
            at_104698(0x29b4c0);
        Pointer<FVector>(frame + 0xc0)->x = (asFloat(a1->x) + asFloat(*Pointer<uint32_t>(a2))).bits;
        Member(FVector, y, frame + 0xc4) = (asFloat(a1->y) + asFloat(*Pointer<uint32_t>(a2 + 4))).bits;
        Member(FVector, z, frame + 0xc8) = (asFloat(a1->z) + asFloat(*Pointer<uint32_t>(a2 + 8))).bits;
        if (a3 != 2)
        {
            sceVu0CopyVector(frame + 0xd0, 0x1ea1d30);
            int n = frame + 0xe0;
            uint64_t heights45 = charaHitHeights().heights45;
            *Pointer<Quad>(n) = *Pointer<Quad>(0x26afe0);
            *Pointer<uint64_t>(n + 16) = heights45;
            Member(FVector, y, frame + 0xd4) = (asFloat(Member(FVector, y, frame + 0xd4)) + asFloat(*Pointer<uint32_t>((int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) << 2) + (frame + 0) + 224))).bits;
            if (DistVector2(frame + 0xd0, frame + 0xc0) <= 6.0f + a4)
            {
                sceVu0CopyVector(a0, frame + 0xd0);
                return 2;
            }
        }
        if (a3 != 1)
        {
            int n4;
            int n5;
            int n6;
            int n7;
            int n8;
            Float distVector2;
            int n9;
            for (int i = 0; turn(i < 16); i++)
            {
                int n2 = (i << 2) + i;
                int n3 = ((n2 + (n2 << 2)) << 4) + w.nowMonstorUnit;
                if (Pointer<MonsterSlot>(n3 + 0x1e3d0)->state != 0xffffffff)
                {
                    if (i >= 0 && i < 17)
                        Member(ShotCheckCollisionFrame, mimicState, frame + 0xb0) = int16_t(Member(MonsterSlot, mimicState, uint32_t(n3 + 0x1e4a4)));
                    if (Member(ShotCheckCollisionFrame, mimicState, frame + 0xb0))
                    {
                        for (int i2 = 0; turn(i2 < 16); i2++)
                        {
                            n4 = (i << 3) + i;
                            n5 = (n4 + (n4 << 3)) << 4;
                            n6 = n5 + w.nowMonstorUnit;
                            n7 = i2 << 2;
                            if (Element(MonsterUnitWork, used, uint32_t(n7 + n6 + 0x55450)))
                            {
                                n8 = i2 << 4;
                                distVector2 = DistVector2(n6 + n8 + 0x55250, a1);
                                n9 = n5 + w.nowMonstorUnit;
                                if (distVector2 <= a4 + asFloat(Element(MonsterUnitWork, radius, uint32_t(n7 + n9 + 0x55390))))
                                {
                                    sceVu0CopyVector(a0, n9 + n8 + 0x55250);
                                    return 3;
                                }
                            }
                        }
                    }
                }
            }
        }
        int hit = CheckHit(n1_Alloc, setCollisionData2, a1, frame + 0xc0, a0, 1, 4);
        if (hit < 0)
        {
            sceVu0CopyVector(a0, a1.address);
            return 0;
        }
        int attr40 = int16_t(uint16_t(n1_Alloc[hit].attr40));
        if (attr40 > 0 && attr40 < 13)
        {
            int n10 = (attr40 << 2) + w.nowDranMapField;
            int pieceStates = Element(DranMapField, pieceStates, uint32_t(n10 + 54380));
            if (pieceStates >= 2)
                Element(DranMapField, pieceStates, uint32_t(n10 + 54380)) = pieceStates - 1;
        }
        return 1;
    }

    // void CSHOT::draw(): a shot drawn (the equipped weapon's).
    DC_FUNCTION(0x1abc40, "draw__5CSHOTFv", void, CSHOT_draw, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int n = i << 2;
            if (Pointer<CShot>(n + self)->active[0])
            {
                int n2 = int16_t(Pointer<WeaponHave>(world().nowWeaponHave)->weaponId) - 300;
                if (n2 <= 0)
                    n2 = 0;
                int i2 = n2 & 3;
                if (n2 < 0 && i2)
                    i2 -= 4;
                set3DCellModel2(self + (i << 4) + 64, 0x29b4c8, asFloat(Pointer<CShot>(n + self)->scale[0]), i2 << 5, (n2 >> 2) << 5, 32, 32, 128);
            }
            i++;
        }
    }

    // set3DCellModel(float *, char *, float, int, int, int, int, unsigned char): it calls CTextureManager::GetTexture,
    // MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1abb00, "set3DCellModel__FPfPcfiiiiUc", void, set3DCellModel2, (int a0, int a1, Float a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xe0> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, a1, -1);
        *Pointer<uint32_t>(a0 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(frame + 0x90, frame + 0xc0, a0, a2, a2 / 2.0f, 0) != 1)
            return;
        Pointer<IntVector>(frame + 0xa0)->x = Pointer<IntVector>(frame + 0xc0)->x;
        Member(IntVector, y, frame + 0xa4) = Member(IntVector, y, frame + 0x94);
        Member(IntVector, z, frame + 0xa8) = Member(IntVector, z, frame + 0x98);
        Pointer<IntVector>(frame + 0xb0)->x = Pointer<IntVector>(frame + 0x90)->x;
        Member(IntVector, y, frame + 0xb4) = Member(IntVector, y, frame + 0xc4);
        Member(IntVector, z, frame + 0xb8) = Member(IntVector, z, frame + 0xc8);
        Pointer<IntRect>(frame + 0xd0)->x = a3;
        Member(IntRect, y, frame + 0xd4) = a4;
        Member(IntRect, w, frame + 0xd8) = a5;
        Member(IntRect, h, frame + 0xdc) = a6;
        set3DSprite2(0, texture2, frame + 0xd0, frame + 0x90, frame + 0xa0, frame + 0xb0, frame + 0xc0, a7);
    }

    // CSHOT_EFFECT::EndEffect(): a leaf (no calls).
    DC_FUNCTION(0x1acb30, "EndEffect__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_EndEffect, (Pointer<CShotEffect> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            Pointer<CShotEffect> shotEffect((i << 1) + self.address);
            if (shotEffect->partOn[0])
            {
                int n = shotEffect.address + 40944;
                int steps = int16_t(Element(CShotEffect, steps, uint32_t(n)));
                if (steps == 1 || !steps)
                {
                    Element(CShotEffect, steps, uint32_t(n)) = 2;
                    int n2 = int16_t(*Pointer<uint16_t>((int16_t(Element(CShotEffect, steps, uint32_t(n))) << 1) + self->shotData + 76));
                    if (n2 != -1)
                    {
                        int n3 = i * 4528 + self.address;
                        Member(CCharacter, motionFrame, uint32_t(n3 + 5296)) = Float(int(*Pointer<uint32_t>(Member(CCharacter, keyData, uint32_t(n3 + 5380)) + (n2 << 4)))).bits;
                        Member(CCharacter, motionNo, uint32_t(n3 + 7720)) = int16_t(Pointer<BtShotEffect>(self->shotData)->motions[int16_t(Element(CShotEffect, steps, uint32_t(n)))]);
                        Member(CCharacter, motionFlags, uint32_t(n3 + 7716)) = 6;
                        Member(CCharacter, motionOverride, uint32_t(n3 + 7712)) = Float(-1.0f).bits;
                    }
                }
            }
            i++;
        }
    }

    // CSHOT_EFFECT::OffEffect(int): a leaf (no calls).
    DC_FUNCTION(0x1acc10, "OffEffect__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_OffEffect, (Pointer<CShotEffect> self, int a1))
    {
        if (a1 != -1)
        {
            self->partOn[a1] = 0;
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            self->partOn[i] = 0;
            i++;
        }
    }

    // CSHOT_EFFECT::SetLoop(int): a leaf (no calls).
    DC_FUNCTION(0x1add20, "SetLoop__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetLoop, (Pointer<CShotEffect> self, int a1))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->loops[lastPart] = a1;
    }

    // CSHOT_EFFECT::Set(float *, float *, int, int, int, CFrame *, int): it calls printf, sceVu0SubVector,
    // sceVu0Normalize, LookAtMatrixZ, CFrame::SetTransMatrix, CFrame::DeleteReference, CFrame::SetReference,
    // sceVu0ScaleVectorXYZ.
    DC_ROUTINE(0x1add60, "Set__12CSHOT_EFFECTFPfPfiiiP6CFramei", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1addd0: goto L1addd0;
        case 0x1adde4: goto L1adde4;
        case 0x1adeac: goto L1adeac;
        case 0x1adebc: goto L1adebc;
        case 0x1adee4: goto L1adee4;
        case 0x1adf00: goto L1adf00;
        case 0x1adf18: goto L1adf18;
        case 0x1adf3c: goto L1adf3c;
        case 0x1adf68: goto L1adf68;
        case 0x1adf8c: goto L1adf8c;
        case 0x1adfb0: goto L1adfb0;
        case 0x1ae080: goto L1ae080;
        default: break;
        }
        call.open(0xf0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[30] = r[7];
        DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xac) = r[8].uw[0];
        DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xa8) = r[9].uw[0];
        r[19] = r[10];
        r[16].ud[0] = sx(0xffffffff);
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0) = r[16].uw[0];
        r[5].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0]));
        if (r[5].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29b500;
            if (call.callGuest(8, 0x104698, 0x1addd0)) // printf
                return;
        L1addd0:
        }
        else
        {
            r[4] = {};
            goto L1ade10;
        L1adde4:
            r[1].ud[0] = sx(((r[4].uw[0] << 1) + r[21].uw[0]) + 0x10000u);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, partOn, call.ram, r[1].uw[0] - 0x6000)));
            if (r[3].ud[0] == 0)
            {
                r[16] = r[4];
            }
            else
            {
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1ade10:
                r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
                r[3].ud[0] = sd(r[4].ud[0]) < sd(sx(DC_MEMBER(CShotEffect, partCount, call.ram, r[1].uw[0] - 0x5eb4))) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1adde4))
                        return;
                    goto L1adde4;
                }
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[16].ud[0] != r[3].ud[0])
            {
                r[4] = {};
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[0], call.ram, r[5].uw[0])));
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                }
                r[23].ud[0] = sx(r[16].uw[0] << 1);
                r[17].ud[0] = sx(((r[23].uw[0] + r[21].uw[0]) + 0x1ff8) + 0x7ff8);
                DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                r[2].ud[0] = sx(0xffffffff);
                if (r[11].ud[0] != r[2].ud[0])
                {
                    DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[11].uw[0]);
                }
                r[2].ud[0] = sx(DC_FIELD(BtShotEffect, fixed, call.ram, DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0])));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x3f800000;
                    word(call, r[20].uw[0] + 0xc) = r[2].uw[0];
                    word(call, r[6].uw[0] + 0xc) = r[2].uw[0];
                    r[2].ud[0] = sx(r[21].uw[0] + (r[16].uw[0] << 4));
                    r[18].ud[0] = sx((r[2].uw[0] + 0x1f48) + 0x7ff8);
                    r[4] = r[18];
                    r[5] = r[6];
                    r[6] = r[20];
                    if (call.callGuest(8, 0x1217b8, 0x1adeac)) // sceVu0SubVector
                        return;
                L1adeac:
                    r[4] = r[18];
                    r[5] = r[18];
                    if (call.callGuest(8, 0x121648, 0x1adebc)) // sceVu0Normalize
                        return;
                L1adebc:
                    if (r[19].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(BtShotEffect, faceShot, call.ram, DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0])));
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(call.sp() + 0xb0);
                            r[5] = r[18];
                            if (call.callGuest(8, 0x1236d0, 0x1adee4)) // LookAtMatrixZ
                                return;
                        L1adee4:
                            r[2].ud[0] = 0x11b0;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0] + 0x127c));
                            r[5].ud[0] = sx(call.sp() + 0xb0);
                            if (call.callGuest(8, 0x128560, 0x1adf00)) // C::SetTransMatrix
                                return;
                        }
                    L1adf00:
                        r[2].ud[0] = 0x11b0;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0] + 0x127c));
                        if (call.callGuest(8, 0x1281a0, 0x1adf18)) // C::DeleteReference
                            return;
                    L1adf18:
                    }
                    else
                    {
                        r[2].ud[0] = 0x11b0;
                        r[22].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[22].uw[0] + r[21].uw[0]);
                        r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0] + 0x127c));
                        r[5] = r[19];
                        if (call.callGuest(8, 0x128180, 0x1adf3c)) // C::SetReference
                            return;
                    L1adf3c:
                        f[12] = 0;
                        f[13] = f[12];
                        r[2].ud[0] = sx(r[21].uw[0] + r[22].uw[0]);
                        r[22].ud[0] = sx(r[2].uw[0] + 0x11c0);
                        f[14] = f[12];
                        r[4] = r[22];
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionXyz, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[2].uw[0] + 0x1260) + 0x18));
                        if (call.callGuest(8, r[25].uw[0], 0x1adf68))
                            return;
                    L1adf68:
                        f[14] = 0;
                        f[12] = f[14];
                        r[4] = r[22];
                        f[13] = gpWord(call, -0x7d08);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[22].uw[0] + 0xa0) + 0x30));
                        if (call.callGuest(8, r[25].uw[0], 0x1adf8c))
                            return;
                    }
                L1adf8c:
                    r[3].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                    r[2].ud[0] = sx((r[2].uw[0] << 2) + r[3].uw[0]);
                    r[4] = r[18];
                    r[5] = r[18];
                    f[12] = DC_ELEMENT(BtShotEffect, speeds, call.ram, r[2].uw[0] + 0x18);
                    if (call.callGuest(8, 0x122118, 0x1adfb0)) // sceVu0ScaleVectorXYZ
                        return;
                }
            L1adfb0:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[0], call.ram, r[2].uw[0])));
                    r[2].ud[0] = 0x11b0;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    DC_MEMBER(CCharacter, motionNo, call.ram, r[4].uw[0] + 0x1e28) = r[3].uw[0];
                    DC_MEMBER(CCharacter, motionFlags, call.ram, r[4].uw[0] + 0x1e24) = 6;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0x1e20) = r[2].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[0], call.ram, r[2].uw[0])));
                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(DC_MEMBER(CCharacter, keyData, call.ram, r[4].uw[0] + 0x1504) + r[3].uw[0]);
                    f[0] = bozo::ps2f::fromInt(DC_MEMBER(MotionInfo, startFrame, call.ram, r[2].uw[0]));
                    DC_MEMBER(CCharacter, motionFrame, call.ram, r[4].uw[0] + 0x14b0) = f[0];
                }
                else
                {
                    r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[1], call.ram, r[2].uw[0])));
                    r[2].ud[0] = 0x11b0;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    DC_MEMBER(CCharacter, motionNo, call.ram, r[4].uw[0] + 0x1e28) = r[3].uw[0];
                    DC_MEMBER(CCharacter, motionFlags, call.ram, r[4].uw[0] + 0x1e24) = 4;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0x1e20) = r[2].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[1], call.ram, r[2].uw[0])));
                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(DC_MEMBER(CCharacter, keyData, call.ram, r[4].uw[0] + 0x1504) + r[3].uw[0]);
                    f[0] = bozo::ps2f::fromInt(DC_MEMBER(MotionInfo, startFrame, call.ram, r[2].uw[0]));
                    DC_MEMBER(CCharacter, motionFrame, call.ram, r[4].uw[0] + 0x14b0) = f[0];
                }
                if (r[19].ud[0] == 0)
                {
                    r[2].ud[0] = 0x11b0;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x11c0);
                    r[5] = r[20];
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[2].uw[0] + 0x1260) + 0x14));
                    if (call.callGuest(8, r[25].uw[0], 0x1ae080))
                        return;
                }
            L1ae080:
                r[5].ud[0] = sx((r[16].uw[0] << 2) + r[21].uw[0]);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, damages, call.ram, r[1].uw[0] - 0x5ff0) = DC_FIELD(BtShotEffect, damage, call.ram, DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, recWord38, call.ram, r[1].uw[0] - 0x6030) = DC_FIELD(BtShotEffect, word38, call.ram, DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                r[3].ud[0] = 1;
                r[4].ud[0] = sx(r[23].uw[0] + r[21].uw[0]);
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, partOn, call.ram, r[1].uw[0] - 0x6000) = static_cast<uint16_t>(r[3].uw[0]);
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, userIds, call.ram, r[1].uw[0] - 0x5fb0) = static_cast<uint16_t>(r[30].uw[0]);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, setArg2, call.ram, r[1].uw[0] - 0x5f90) = DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xac);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, wepStatus, call.ram, r[1].uw[0] - 0x5fd0) = r[3].uw[0];
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, setArg3, call.ram, r[1].uw[0] - 0x6040) = static_cast<uint16_t>(DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xa8));
                r[3].ud[0] = sx(0xffffffff);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, loops, call.ram, r[1].uw[0] - 0x5f50) = r[3].uw[0];
                r[2].ud[0] = 0xffffffffbf800000ull;
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, randomRates, call.ram, r[1].uw[0] - 0x5f30) = r[2].uw[0];
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, lifeTimes, call.ram, r[1].uw[0] - 0x5f10) = r[3].uw[0];
                r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
                DC_MEMBER(CShotEffect, wordA148, call.ram, r[1].uw[0] - 0x5eb8) = 0;
                r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
                DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0) = r[16].uw[0];
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, userIds2, call.ram, r[1].uw[0] - 0x5fa0) = static_cast<uint16_t>(r[3].uw[0]);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, enemyAttrs, call.ram, r[1].uw[0] - 0x5ef0) = r[3].uw[0];
                r[2].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, noSound, call.ram, r[1].uw[0] - 0x5ed0) = static_cast<uint8_t>(0);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, waits, call.ram, r[1].uw[0] - 0x5ec8) = static_cast<uint8_t>(0);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, waitMarks, call.ram, r[1].uw[0] - 0x5ec0) = static_cast<uint8_t>(0);
                r[2] = r[16];
            }
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1add60, 0x1addd0, 0x1adde4, 0x1adeac, 0x1adebc, 0x1adee4, 0x1adf00, 0x1adf18, 0x1adf3c, 0x1adf68,
               0x1adf8c, 0x1adfb0, 0x1ae080);

    // CSHOT_EFFECT::SetWait(int): a leaf (no calls).
    DC_FUNCTION(0x1ae1c0, "SetWait__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetWait, (Pointer<CShotEffect> self, int a1))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        Pointer<CShotEffect>(lastPart + self.address)->waits[0] = a1;
        Pointer<CShotEffect>(self->lastPart + self.address)->waitMarks[0] = 0;
    }

    // CSHOT_EFFECT::SetNoSound(): a leaf (no calls).
    DC_FUNCTION(0x1ae210, "SetNoSound__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_SetNoSound, (Pointer<CShotEffect> self))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        Pointer<CShotEffect>(lastPart + self.address)->noSound[0] = 1;
    }

    // CSHOT_EFFECT::SetRandomRate(float): a leaf (no calls).
    DC_FUNCTION(0x1ae250, "SetRandomRate__12CSHOT_EFFECTFf", void, CSHOT_EFFECT_SetRandomRate, (Pointer<CShotEffect> self, Float a1))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->randomRates[lastPart] = a1.bits;
    }

    // CSHOT_EFFECT::SetLifeTime(int): a leaf (no calls).
    DC_FUNCTION(0x1ae290, "SetLifeTime__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetLifeTime, (Pointer<CShotEffect> self, int a1))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->lifeTimes[lastPart] = a1;
    }

    // CSHOT_EFFECT::SetEnemyAttr(int): a leaf (no calls).
    DC_FUNCTION(0x1ae2d0, "SetEnemyAttr__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetEnemyAttr, (Pointer<CShotEffect> self, int a1))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->enemyAttrs[lastPart] = a1;
    }

    // CSHOT_EFFECT::SetDmg(int): a leaf (no calls).
    DC_FUNCTION(0x1ae310, "SetDmg__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetDmg, (Pointer<CShotEffect> self, int a1))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->damages[lastPart] = a1;
    }

    // CSHOT_EFFECT::SetAttribute(int): a leaf (no calls).
    DC_FUNCTION(0x1ae350, "SetAttribute__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetAttribute, (Pointer<CShotEffect> self, int a1))
    {
        if (self->lastPart == 0xffffffff)
            return;
        Pointer<BtShotEffect>(self->shotData)->attribute = a1;
    }

    // CSHOT_EFFECT::SetWepStatus(int): a leaf (no calls).
    DC_FUNCTION(0x1ae380, "SetWepStatus__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetWepStatus, (Pointer<CShotEffect> self, int a1))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->wepStatus[lastPart] = a1;
    }

    // CSHOT_EFFECT::SetVsMonster(char *): a leaf (no calls).
    DC_FUNCTION(0x1ae3c0, "SetVsMonster__12CSHOT_EFFECTFPc", void, CSHOT_EFFECT_SetVsMonster, (Pointer<CShotEffect> self, int a1))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->vsMonsters[lastPart] = a1;
    }

    // CSHOT_EFFECT::SetUserID2(int): a leaf (no calls).
    DC_FUNCTION(0x1ae400, "SetUserID2__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetUserID2, (Pointer<CShotEffect> self, int a1))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->userIds2[lastPart] = a1;
    }

    // CSHOT_EFFECT::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x1ae440, "Initialize__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_Initialize, (Pointer<CShotEffect> self))
    {
        self->shotData = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                self->lastPart = -1;
                return;
            }
            loopTurned();
            Pointer<CShotEffect> shotEffect((i << 1) + self.address);
            shotEffect->partOn[0] = 0;
            shotEffect->userIds[0] = 65535;
            self->setArg2[i] = -1;
            self->partCount = 4;
            i++;
        }
    }

    // CSHOT_EFFECT_PACK::SetUserID2(int): it calls CSHOT_EFFECT::SetUserID2.
    DC_FUNCTION(0x1ae5c0, "SetUserID2__17CSHOT_EFFECT_PACKFi", void, CSHOT_EFFECT_PACK_SetUserID2, (Pointer<CShotEffectPack> self, int a1))
    {
        int lastEffect = self->lastEffect;
        if (lastEffect == -1)
            return;
        CSHOT_EFFECT_SetUserID2(self.address + lastEffect * 41312, a1);
    }

    // CSHOT_EFFECT_PACK::SetDmg(int): it calls CSHOT_EFFECT::SetDmg.
    DC_FUNCTION(0x1ae610, "SetDmg__17CSHOT_EFFECT_PACKFi", void, CSHOT_EFFECT_PACK_SetDmg, (Pointer<CShotEffectPack> self, int a1))
    {
        int lastEffect = self->lastEffect;
        if (lastEffect == -1)
            return;
        CSHOT_EFFECT_SetDmg(self.address + lastEffect * 41312, a1);
    }

    // CSHOT_MACHINGUN::Set(float *, float *, int, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1ae660, "Set__15CSHOT_MACHINGUNFPfPfii", int, CSHOT_MACHINGUN_Set, (Pointer<CShotMachinegun> self, int a1, int a2, int a3, int a4))
    {
        int n, i, n2;
        Pointer<CShotMachinegun> shotMachinegun;
        n = -1;
        i = 0;
        for (;;)
        {
            if (i >= 16)
                goto L1;
            loopTurned();
            if (!self->age[i])
                break;
            i++;
        }
        n = i;
    L1:
        if (n == -1)
            return -1;
        n2 = self.address + (n << 4);
        sceVu0CopyVector(n2, a1);
        sceVu0CopyVector(n2 + 256, a2);
        shotMachinegun = Pointer<CShotMachinegun>((n << 2) + self.address);
        shotMachinegun->power[0] = a3;
        shotMachinegun->word240[0] = a4;
        shotMachinegun->age[0] = 1;
        return n;
    }

    // CHIT_MACHINGUN_EFFECT::Set(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1ae980, "Set__21CHIT_MACHINGUN_EFFECTFPf", void, CHIT_MACHINGUN_EFFECT_Set, (int self, int a1))
    {
        int n, i;
        n = -1;
        i = 0;
        for (;;)
        {
            if (i >= 16)
                goto L1;
            loopTurned();
            if (int(*Pointer<uint32_t>((i << 2) + self + 256)) < 0)
                break;
            i++;
        }
        n = i;
    L1:
        if (n == -1)
            return;
        sceVu0CopyVector(self + (n << 4), a1);
        *Pointer<uint32_t>((n << 2) + self + 256) = 17;
    }

    // CHIT_MACHINGUN_EFFECT::Draw(): it calls set3DCellModel.
    DC_ROUTINE(0x1aea20, "Draw__21CHIT_MACHINGUN_EFFECTFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1aeaa8: goto L1aeaa8;
        case 0x1aea40: goto L1aea40;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1aeaac;
        for (;;)
        {
        L1aea40:
            r[3].ud[0] = sx(word(call, ((r[16].uw[0] << 2) + r[17].uw[0]) + 0x100));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[2].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x1aea64; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[3].ud[0] = sx(2u - r[3].uw[0]);
                r[4].ud[0] = sx(r[17].uw[0] + (r[16].uw[0] << 4));
                f[12] = 0x40a00000;
                r[6].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b520;
                r[7].ud[0] = 0x70;
                r[8].ud[0] = 0x10;
                r[9] = r[8];
                r[10].ud[0] = 0x80;
                if (call.callGuest(8, 0x1abb00, 0x1aeaa8)) // set3DCellModel
                    return;
            }
        L1aeaa8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aeaac:
            r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aea40))
                return;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1aea20, 0x1aeaa8, 0x1aea40);

    // CHIT_MACHINGUN_EFFECT::Step(): a leaf (no calls).
    DC_FUNCTION(0x1aead0, "Step__21CHIT_MACHINGUN_EFFECTFv", void, CHIT_MACHINGUN_EFFECT_Step, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = (i << 2) + self;
            int n2 = n + 256;
            if (int(*Pointer<uint32_t>(n + 256)) >= 0)
                --*Pointer<uint32_t>(n2);
            i++;
        }
    }

    // CSHOT_FIREBAR::Init(float *, float *, int, int): it calls sceVu0Normalize, sceVu0ScaleVectorXYZ,
    // sceVu0CopyVector.
    DC_FUNCTION(0x1aeb20, "Init__13CSHOT_FIREBARFPfPfii", int, CSHOT_FIREBAR_Init, (Pointer<CSHOT_FIREBAR> self, Pointer<FVector> a1, Pointer<FVector> a2, int a3, int a4))
    {
        Frame<0x80> frame;
        a2->w = Float(1.0f).bits;
        sceVu0Normalize(a2.address, a2.address);
        sceVu0ScaleVectorXYZ(frame + 0x70, a2.address, 2.0f);
        int i = 0;
        for (;;)
        {
            if (i >= 24)
            {
                self->word9FC = a3;
                self->wordAFC = a4;
                return -1;
            }
            loopTurned();
            sceVu0CopyVector(self.address + ((i + self->firstFlame) << 4), a1.address);
            Float f = Float(i);
            self->pos[i + self->firstFlame].x = (asFloat(a1->x) + asFloat(Pointer<FVector>(frame + 0x70)->x) * f).bits;
            self->pos[i + self->firstFlame].y = (asFloat(a1->y) + asFloat(Member(FVector, y, frame + 0x74)) * f).bits;
            self->pos[i + self->firstFlame].z = (asFloat(a1->z) + asFloat(Member(FVector, z, frame + 0x78)) * f).bits;
            self->vel[i + self->firstFlame].x = (asFloat(*Pointer<uint32_t>(0x2a1c04)) * asFloat(a2->x)).bits;
            self->vel[i + self->firstFlame].y = (asFloat(*Pointer<uint32_t>(0x2a1c04)) * asFloat(a2->y)).bits;
            self->vel[i + self->firstFlame].z = (asFloat(*Pointer<uint32_t>(0x2a1c04)) * asFloat(a2->z)).bits;
            self->turn[i + self->firstFlame] = (3.0f + asFloat(*Pointer<uint32_t>(0x2a1a80)) * f).bits;
            self->fade[i + self->firstFlame] = (180.0f - 8.0f * f).bits;
            self->state[i + self->firstFlame] = 0;
            i++;
        }
    }

    // CSHOT_FIREBAR::Set(float *, float *, int, int): it calls sceVu0Normalize, sceVu0ScaleVectorXYZ, rand.
    DC_FUNCTION(0x1aed40, "Set__13CSHOT_FIREBARFPfPfii", int, CSHOT_FIREBAR_Set, (Pointer<CSHOT_FIREBAR> self, Pointer<FVector> a1, Pointer<FVector> a2, int a3, int a4))
    {
        Frame<0x70> frame;
        a2->w = Float(1.0f).bits;
        sceVu0Normalize(a2.address, a2.address);
        sceVu0ScaleVectorXYZ(frame + 0x60, a2.address, 2.0f);
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return -1;
            loopTurned();
            Float f = Float(i);
            Pointer<CSHOT_FIREBAR> sHOT_FIREBAR(self.address + ((i + self->firstFlame) << 4));
            Float f2 = 1.0f + 0.5f * f;
            sHOT_FIREBAR->vel[0].x = ((asFloat(a1->x) + asFloat(Pointer<FVector>(frame + 0x60)->x) * f - asFloat(sHOT_FIREBAR->pos[0].x)) / f2).bits;
            Pointer<CSHOT_FIREBAR> sHOT_FIREBAR2(((i + self->firstFlame) << 4) + self.address);
            sHOT_FIREBAR2->vel[0].y = ((asFloat(a1->y) + asFloat(Member(FVector, y, frame + 0x64)) * f - asFloat(sHOT_FIREBAR2->pos[0].y)) / f2).bits;
            Pointer<CSHOT_FIREBAR> sHOT_FIREBAR3(((i + self->firstFlame) << 4) + self.address);
            sHOT_FIREBAR3->vel[0].z = ((asFloat(a1->z) + asFloat(Member(FVector, z, frame + 0x68)) * f - asFloat(sHOT_FIREBAR3->pos[0].z)) / f2).bits;
            self->state[i + self->firstFlame] = 0;
            Float f3 = 3.0f * Float(at_1046f8()) / 2.1474836e+09f;
            Float f4 = Float(i);
            self->turn[i + self->firstFlame] = (3.0f + asFloat(*Pointer<uint32_t>(0x2a1a80)) * f4 + f3).bits;
            self->fade[i + self->firstFlame] = (180.0f - 8.0f * f4).bits;
            Pointer<CSHOT_FIREBAR> sHOT_FIREBAR4((i << 2) + self.address);
            sHOT_FIREBAR4->hitSize[0] = a3;
            sHOT_FIREBAR4->kind[0] = a4;
            i++;
        }
    }

    // CSHOT_FIREBAR::Rset(): a leaf (no calls).
    DC_FUNCTION(0x1aef60, "Rset__13CSHOT_FIREBARFv", void, CSHOT_FIREBAR_Rset, (Pointer<CSHOT_FIREBAR> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            self->state[i] = -1;
            i++;
        }
    }

    // CSHOT_EFFECT::Entry(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls sprintf, LoadFile,
    // wait_now_loading_vsync, CObject::__as, CopyFrameVu1.
    // It waits (the loading screen): DC_WAITS.
    DC_ROUTINE(0x1acc70, "Entry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1acce0: goto L1acce0;
        case 0x1accf4: goto L1accf4;
        case 0x1accfc: goto L1accfc;
        case 0x1acd20: goto L1acd20;
        case 0x1acd34: goto L1acd34;
        case 0x1acd6c: goto L1acd6c;
        case 0x1acda0: goto L1acda0;
        case 0x1ace0c: goto L1ace0c;
        case 0x1ace50: goto L1ace50;
        case 0x1ace84: goto L1ace84;
        case 0x1aceb8: goto L1aceb8;
        case 0x1aceec: goto L1aceec;
        case 0x1acf20: goto L1acf20;
        case 0x1acf54: goto L1acf54;
        case 0x1acf8c: goto L1acf8c;
        case 0x1acfc0: goto L1acfc0;
        case 0x1ad024: goto L1ad024;
        case 0x1ad070: goto L1ad070;
        case 0x1ad104: goto L1ad104;
        case 0x1ad138: goto L1ad138;
        case 0x1ad18c: goto L1ad18c;
        case 0x1ad1c0: goto L1ad1c0;
        case 0x1ad1fc: goto L1ad1fc;
        case 0x1acd84: goto L1acd84;
        default: break;
        }
        call.open(0xd0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[21] = r[6];
        r[16] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b4e0;
            r[6] = r[19];
            if (call.callGuest(8, 0x105058, 0x1acce0)) // sprintf
                return;
        L1acce0:
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5] = r[21];
            r[6] = {};
            if (call.callGuest(8, 0x13f360, 0x1accf4)) // LoadFile
                return;
        L1accf4:
            if (call.callGuest(8, 0x153f70, 0x1accfc)) // wait_now_loading_vsync
                return;
        L1accfc:
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            DC_MEMBER(CShotEffect, textureGroup, call.ram, r[1].uw[0] - 0x5eac) = r[16].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b4f8;
            r[6] = r[19];
            if (call.callGuest(8, 0x105058, 0x1acd20)) // sprintf
                return;
        L1acd20:
            r[4].ud[0] = sx(r[20].uw[0] + 0x10);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CShotEffect, chara.vtable, call.ram, r[20].uw[0]) + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x1acd34))
                return;
        L1acd34:
            r[4].ud[0] = sx(r[20].uw[0] + 0x10);
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[7] = r[18];
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            r[8].ud[0] = sx(DC_MEMBER(CShotEffect, textureGroup, call.ram, r[1].uw[0] - 0x5eac));
            r[9] = r[18];
            r[10].ud[0] = 1;
            r[11].ud[0] = 0x10;
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData3, call.ram, DC_FIELD(CShotEffect, chara.vtable, call.ram, r[20].uw[0]) + 0xc0));
            if (call.callGuest(8, r[25].uw[0], 0x1acd6c))
                return;
        L1acd6c:
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            DC_MEMBER(CShotEffect, partCount, call.ram, r[1].uw[0] - 0x5eb4) = r[17].uw[0];
            r[21] = {};
            goto L1ad204;
            for (;;)
            {
            L1acd84:
                r[2].ud[0] = 0x11b0;
                r[22].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
                r[23].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
                r[4].ud[0] = sx(r[23].uw[0] + 0x11c0);
                r[5].ud[0] = sx(r[20].uw[0] + 0x10);
                if (call.callGuest(8, 0x1431e0, 0x1acda0)) // CObject::__as
                    return;
            L1acda0:
                r[3] = r[23];
                DC_MEMBER(CCharacter, bodyRadius, call.ram, r[3].uw[0] + 0x1270) = DC_FIELD(CShotEffect, chara.bodyRadius, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, shopTalkScale, call.ram, r[3].uw[0] + 0x1274) = DC_FIELD(CShotEffect, chara.shopTalkScale, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, bodySizeC, call.ram, r[3].uw[0] + 0x1278) = DC_FIELD(CShotEffect, chara.bodySizeC, call.ram, r[20].uw[0]);
                r[16].ud[0] = sx(r[3].uw[0] + 0x127c);
                DC_MEMBER(CCharacter, rootFrame, call.ram, r[3].uw[0] + 0x127c) = DC_FIELD(CShotEffect, chara.rootFrame, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, partFrame, call.ram, r[3].uw[0] + 0x1280) = DC_FIELD(CShotEffect, chara.partFrame, call.ram, r[20].uw[0]);
                f[3] = DC_FIELD(CShotEffect, chara.texName0, call.ram, r[20].uw[0]);
                f[2] = DC_FIELD(CShotEffect, chara.texName1, call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.texName2, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.texName3, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, texName0, call.ram, r[3].uw[0] + 0x1284) = f[3];
                DC_MEMBER(CCharacter, texName1, call.ram, r[3].uw[0] + 0x1288) = f[2];
                DC_MEMBER(CCharacter, texName2, call.ram, r[3].uw[0] + 0x128c) = f[1];
                DC_MEMBER(CCharacter, texName3, call.ram, r[3].uw[0] + 0x1290) = f[0];
                DC_MEMBER(CCharacter, infoCopy, call.ram, r[3].uw[0] + 0x1294) = DC_FIELD(CShotEffect, chara.infoCopy, call.ram, r[20].uw[0]);
                r[2].ud[0] = sx(DC_FIELD(CShotEffect, chara.infoSize, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, infoSize, call.ram, r[3].uw[0] + 0x1298) = r[2].uw[0];
                r[6].ud[0] = sx(r[20].uw[0] + 0xec);
                r[5].ud[0] = sx(r[3].uw[0] + 0x129c);
                r[4].ud[0] = 0x3e;
                for (;;)
                {
                L1ace0c:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ace0c))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, frameData, call.ram, r[3].uw[0] + 0x148c) = DC_FIELD(CShotEffect, chara.frameData, call.ram, r[20].uw[0]);
                r[2].ud[0] = sx(DC_FIELD(CShotEffect, chara.shadowFrameData, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, shadowFrameData, call.ram, r[3].uw[0] + 0x1490) = r[2].uw[0];
                r[6].ud[0] = sx(r[20].uw[0] + 0x2f0);
                r[5].ud[0] = sx(r[3].uw[0] + 0x14a0);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1ace50:
                    lq(call.ram, r[6].uw[0], &r[3]);
                    lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    sq(call.ram, r[5].uw[0], &r[3]);
                    sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ace50))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x370);
                r[5].ud[0] = sx(r[2].uw[0] + 0x1520);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1ace84:
                    lq(call.ram, r[6].uw[0], &r[3]);
                    lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    sq(call.ram, r[5].uw[0], &r[3]);
                    sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ace84))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x3f0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x15a0);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1aceb8:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1aceb8))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x410);
                r[5].ud[0] = sx(r[2].uw[0] + 0x15c0);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1aceec:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1aceec))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x430);
                r[5].ud[0] = sx(r[2].uw[0] + 0x15e0);
                r[4].ud[0] = 0x80;
                for (;;)
                {
                L1acf20:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1acf20))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x830);
                r[5].ud[0] = sx(r[2].uw[0] + 0x19e0);
                r[4].ud[0] = 0x80;
                for (;;)
                {
                L1acf54:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1acf54))
                        return;
                }
                r[2].ud[0] = sx((r[22].uw[0] + r[20].uw[0]) + 0x1de0);
                r[7].ud[0] = sx(r[20].uw[0] + 0xc30);
                r[5].ud[0] = 4;
                r[6] = r[2];
                for (;;)
                {
                L1acf8c:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1acf8c))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[7].ud[0] = sx(r[20].uw[0] + 0xc50);
                r[6].ud[0] = sx(r[3].uw[0] + 0x1e00);
                r[5].ud[0] = 4;
                for (;;)
                {
                L1acfc0:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1acfc0))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0x1e20) = DC_FIELD(CShotEffect, chara.motionOverride, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, motionFlags, call.ram, r[4].uw[0] + 0x1e24) = DC_FIELD(CShotEffect, chara.motionFlags, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, motionNo, call.ram, r[4].uw[0] + 0x1e28) = DC_FIELD(CShotEffect, chara.motionNo, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.wordC6C, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, wordC6C, call.ram, r[4].uw[0] + 0x1e2c) = f[0];
                DC_MEMBER(CCharacter, motionState, call.ram, r[4].uw[0] + 0x1e30) = DC_FIELD(CShotEffect, chara.motionState, call.ram, r[20].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.cloths, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, cloths, call.ram, r[4].uw[0] + 0x1e34) = r[3].uw[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xc88);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1e38);
                r[5].ud[0] = 4;
                for (;;)
                {
                L1ad024:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad024))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, clothWind, call.ram, r[4].uw[0] + 0x1e58) = DC_FIELD(CShotEffect, chara.clothWind, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, lightDim, call.ram, r[4].uw[0] + 0x1e5c) = DC_FIELD(CShotEffect, chara.lightDim, call.ram, r[20].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.tintTarget, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, tintTarget, call.ram, r[4].uw[0] + 0x1e60) = r[3].uw[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xcc0);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1e70);
                r[5].ud[0] = 4;
                for (;;)
                {
                L1ad070:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad070))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                f[2] = DC_FIELD(CShotEffect, chara.tint[1], call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.tint[2], call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.tint[3], call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, tint[0], call.ram, r[3].uw[0] + 0x1e90) = DC_FIELD(CShotEffect, chara.tint[0], call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, tint[1], call.ram, r[3].uw[0] + 0x1e94) = f[2];
                DC_MEMBER(CCharacter, tint[2], call.ram, r[3].uw[0] + 0x1e98) = f[1];
                DC_MEMBER(CCharacter, tint[3], call.ram, r[3].uw[0] + 0x1e9c) = f[0];
                f[2] = DC_FIELD(CShotEffect, chara.ambientAddG, call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.ambientAddB, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.ambientAlpha, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, ambientAddR, call.ram, r[3].uw[0] + 0x1ea0) = DC_FIELD(CShotEffect, chara.ambientAddR, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, ambientAddG, call.ram, r[3].uw[0] + 0x1ea4) = f[2];
                DC_MEMBER(CCharacter, ambientAddB, call.ram, r[3].uw[0] + 0x1ea8) = f[1];
                DC_MEMBER(CCharacter, ambientAlpha, call.ram, r[3].uw[0] + 0x1eac) = f[0];
                f[3] = DC_FIELD(CShotEffect, chara.lightScale, call.ram, r[20].uw[0]);
                f[2] = DC_FIELD(CShotEffect, chara.wordCF4, call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.wordCF8, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.lightScaleMin, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, lightScale, call.ram, r[3].uw[0] + 0x1eb0) = f[3];
                DC_MEMBER(CCharacter, wordCF4, call.ram, r[3].uw[0] + 0x1eb4) = f[2];
                DC_MEMBER(CCharacter, wordCF8, call.ram, r[3].uw[0] + 0x1eb8) = f[1];
                DC_MEMBER(CCharacter, lightScaleMin, call.ram, r[3].uw[0] + 0x1ebc) = f[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xd10);
                r[6].ud[0] = sx(r[3].uw[0] + 0x1ec0);
                r[5].ud[0] = 0xc;
                for (;;)
                {
                L1ad104:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad104))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[7].ud[0] = sx(r[20].uw[0] + 0xd70);
                r[6].ud[0] = sx(r[3].uw[0] + 0x1f20);
                r[5].ud[0] = 0xf;
                for (;;)
                {
                L1ad138:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad138))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, footSoundId, call.ram, r[4].uw[0] + 0x1f98) = DC_FIELD(CShotEffect, chara.footSoundId, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, footSoundOn, call.ram, r[4].uw[0] + 0x1f9c) = DC_FIELD(CShotEffect, chara.footSoundOn, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, footSoundWait, call.ram, r[4].uw[0] + 0x1fa0) = DC_FIELD(CShotEffect, chara.footSoundWait, call.ram, r[20].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.eventsOn, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, eventsOn, call.ram, r[4].uw[0] + 0x1fa4) = r[3].uw[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xdf8);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1fa8);
                r[5].ud[0] = 0x50;
                for (;;)
                {
                L1ad18c:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad18c))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[7].ud[0] = sx(r[20].uw[0] + 0x1078);
                r[6].ud[0] = sx(r[3].uw[0] + 0x2228);
                r[5].ud[0] = 0x28;
                for (;;)
                {
                L1ad1c0:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad1c0))
                        return;
                }
                r[3].ud[0] = sx(r[23].uw[0] + 0x14a0);
                DC_ELEMENT(CCharacter, motionTypes, call.ram, r[2].uw[0]) = r[3].uw[0];
                r[4].ud[0] = sx(DC_FIELD(CShotEffect, chara.rootFrame, call.ram, r[20].uw[0]));
                r[5] = r[18];
                if (call.callGuest(8, 0x127610, 0x1ad1fc)) // CopyFrameVu1
                    return;
            L1ad1fc:
                DC_MEMBER(CCharacter, rootFrame, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            L1ad204:
                r[2].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1acd84))
                    return;
            }
            DC_FIELD(CShotEffect, shotData, call.ram, r[20].uw[0]) = r[19].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[20].uw[0]));
            r[2] = {};
            r[3].ud[0] = 1;
            if (r[4].ud[0] != 0) r[2].ud[0] = r[3].ud[0];
        }
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1acc70, 0x1acce0, 0x1accf4, 0x1accfc, 0x1acd20, 0x1acd34, 0x1acd6c, 0x1acda0, 0x1ace0c, 0x1ace50,
               0x1ace84, 0x1aceb8, 0x1aceec, 0x1acf20, 0x1acf54, 0x1acf8c, 0x1acfc0, 0x1ad024, 0x1ad070, 0x1ad104,
               0x1ad138, 0x1ad18c, 0x1ad1c0, 0x1ad1fc, 0x1acd84);
    DC_WAITS(0x1acc70);

    // CSHOT_EFFECT::Entry2(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls sprintf,
    // CObject::__as, CopyFrameVu1.
    DC_FUNCTION(0x1ad260, "Entry2__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", int, CSHOT_EFFECT_Entry2, (Pointer<CShotEffect> self, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xd0> frame;
        if (self->shotData)
            return 0;
        at_105058(frame + 0x90, 0x29b4f8);
        self->textureGroup = a3;
        callAt<void>(Pointer<CCharacterVtbl>(self->chara.vtable)->initialize, int(self.address + 16));
        callAt<void>(Pointer<CCharacterVtbl>(self->chara.vtable)->loadPackData3, int(self.address + 16), a2, int(frame + 0x90), a4, a3, a4, 1, 16);
        self->partCount = a5;
        for (int i = 0; turn(i < a5); i++)
        {
            int n = i * 4528;
            int n2 = self.address + n;
            CObject_assign(n2 + 4544, self.address + 16);
            Member(CCharacter, bodyRadius, uint32_t(n2 + 4720)) = self->chara.bodyRadius;
            Member(CCharacter, shopTalkScale, uint32_t(n2 + 4724)) = self->chara.shopTalkScale;
            Member(CCharacter, bodySizeC, uint32_t(n2 + 4728)) = self->chara.bodySizeC;
            int n3 = n2 + 4732;
            Member(CCharacter, rootFrame, uint32_t(n2 + 4732)) = self->chara.rootFrame;
            Member(CCharacter, partFrame, uint32_t(n2 + 4736)) = self->chara.partFrame;
            Float texName1 = asFloat(self->chara.texName1);
            Float texName2 = asFloat(self->chara.texName2);
            Float texName3 = asFloat(self->chara.texName3);
            Member(CCharacter, texName0, uint32_t(n2 + 4740)) = self->chara.texName0;
            Member(CCharacter, texName1, uint32_t(n2 + 4744)) = texName1.bits;
            Member(CCharacter, texName2, uint32_t(n2 + 4748)) = texName2.bits;
            Member(CCharacter, texName3, uint32_t(n2 + 4752)) = texName3.bits;
            Member(CCharacter, infoCopy, uint32_t(n2 + 4756)) = self->chara.infoCopy;
            Member(CCharacter, infoSize, uint32_t(n2 + 4760)) = self->chara.infoSize;
            int i2 = self.address + 236;
            int i3 = n2 + 4764;
            int i4 = 62;
            do
            {
                int n4 = *Pointer<uint32_t>(i2);
                int n5 = *Pointer<uint32_t>(i2 + 4);
                i2 += 8;
                i4--;
                *Pointer<uint32_t>(i3) = n4;
                *Pointer<uint32_t>(i3 + 4) = n5;
                i3 += 8;
            } while (turn(i4 > 0));
            int n6 = n + self.address;
            Member(CCharacter, frameData, uint32_t(n6 + 5260)) = self->chara.frameData;
            Member(CCharacter, shadowFrameData, uint32_t(n6 + 5264)) = self->chara.shadowFrameData;
            int i5 = self.address + 752;
            int i6 = n6 + 5280;
            int i7 = 4;
            do
            {
                Quad quad = *Pointer<Quad>(i5);
                Quad quad2 = *Pointer<Quad>(i5 + 16);
                i5 += 32;
                i7--;
                *Pointer<Quad>(i6) = quad;
                *Pointer<Quad>(i6 + 16) = quad2;
                i6 += 32;
            } while (turn(i7 > 0));
            int i8 = self.address + 880;
            int i9 = n + self.address + 5408;
            int i10 = 4;
            do
            {
                Quad quad3 = *Pointer<Quad>(i8);
                Quad quad4 = *Pointer<Quad>(i8 + 16);
                i8 += 32;
                i10--;
                *Pointer<Quad>(i9) = quad3;
                *Pointer<Quad>(i9 + 16) = quad4;
                i9 += 32;
            } while (turn(i10 > 0));
            int i11 = self.address + 1008;
            int i12 = n + self.address + 5536;
            int i13 = 4;
            do
            {
                int n7 = *Pointer<uint32_t>(i11);
                int n8 = *Pointer<uint32_t>(i11 + 4);
                i11 += 8;
                i13--;
                *Pointer<uint32_t>(i12) = n7;
                *Pointer<uint32_t>(i12 + 4) = n8;
                i12 += 8;
            } while (turn(i13 > 0));
            int i14 = self.address + 1040;
            int i15 = n + self.address + 5568;
            int i16 = 4;
            do
            {
                int n9 = *Pointer<uint32_t>(i14);
                int n10 = *Pointer<uint32_t>(i14 + 4);
                i14 += 8;
                i16--;
                *Pointer<uint32_t>(i15) = n9;
                *Pointer<uint32_t>(i15 + 4) = n10;
                i15 += 8;
            } while (turn(i16 > 0));
            int i17 = self.address + 1072;
            int i18 = n + self.address + 5600;
            int i19 = 128;
            do
            {
                int n11 = *Pointer<uint32_t>(i17);
                int n12 = *Pointer<uint32_t>(i17 + 4);
                i17 += 8;
                i19--;
                *Pointer<uint32_t>(i18) = n11;
                *Pointer<uint32_t>(i18 + 4) = n12;
                i18 += 8;
            } while (turn(i19 > 0));
            int i20 = self.address + 2096;
            int i21 = n + self.address + 6624;
            int i22 = 128;
            do
            {
                int n13 = *Pointer<uint32_t>(i20);
                int n14 = *Pointer<uint32_t>(i20 + 4);
                i20 += 8;
                i22--;
                *Pointer<uint32_t>(i21) = n13;
                *Pointer<uint32_t>(i21 + 4) = n14;
                i21 += 8;
            } while (turn(i22 > 0));
            int n15 = n + self.address + 7648;
            int i23 = self.address + 3120;
            int i24 = 4;
            int i25 = n15;
            do
            {
                int n16 = *Pointer<uint32_t>(i23);
                int n17 = *Pointer<uint32_t>(i23 + 4);
                i23 += 8;
                i24--;
                *Pointer<uint32_t>(i25) = n16;
                *Pointer<uint32_t>(i25 + 4) = n17;
                i25 += 8;
            } while (turn(i24 > 0));
            int i26 = self.address + 3152;
            int i27 = n + self.address + 7680;
            int i28 = 4;
            do
            {
                int n18 = *Pointer<uint32_t>(i26);
                int n19 = *Pointer<uint32_t>(i26 + 4);
                i26 += 8;
                i28--;
                *Pointer<uint32_t>(i27) = n18;
                *Pointer<uint32_t>(i27 + 4) = n19;
                i27 += 8;
            } while (turn(i28 > 0));
            int n20 = n + self.address;
            Member(CCharacter, motionOverride, uint32_t(n20 + 7712)) = self->chara.motionOverride;
            Member(CCharacter, motionFlags, uint32_t(n20 + 7716)) = self->chara.motionFlags;
            Member(CCharacter, motionNo, uint32_t(n20 + 7720)) = self->chara.motionNo;
            Member(CCharacter, wordC6C, uint32_t(n20 + 7724)) = self->chara.wordC6C;
            Member(CCharacter, motionState, uint32_t(n20 + 7728)) = self->chara.motionState;
            Member(CCharacter, cloths, uint32_t(n20 + 7732)) = self->chara.cloths;
            int i29 = self.address + 3208;
            int i30 = n20 + 7736;
            int i31 = 4;
            do
            {
                int n21 = *Pointer<uint32_t>(i29);
                int n22 = *Pointer<uint32_t>(i29 + 4);
                i29 += 8;
                i31--;
                *Pointer<uint32_t>(i30) = n21;
                *Pointer<uint32_t>(i30 + 4) = n22;
                i30 += 8;
            } while (turn(i31 > 0));
            int n23 = n + self.address;
            Member(CCharacter, clothWind, uint32_t(n23 + 7768)) = self->chara.clothWind;
            Member(CCharacter, lightDim, uint32_t(n23 + 7772)) = self->chara.lightDim;
            Member(CCharacter, tintTarget, uint32_t(n23 + 7776)) = self->chara.tintTarget;
            int i32 = self.address + 3264;
            int i33 = n23 + 7792;
            int i34 = 4;
            do
            {
                int n24 = *Pointer<uint32_t>(i32);
                int n25 = *Pointer<uint32_t>(i32 + 4);
                i32 += 8;
                i34--;
                *Pointer<uint32_t>(i33) = n24;
                *Pointer<uint32_t>(i33 + 4) = n25;
                i33 += 8;
            } while (turn(i34 > 0));
            Pointer<CCharacter> character(n + self.address);
            Float tint = asFloat(self->chara.tint[1]);
            Float tint2 = asFloat(self->chara.tint[2]);
            Float tint3 = asFloat(self->chara.tint[3]);
            character->tint[1136] = self->chara.tint[0];
            character->tint[1137] = tint.bits;
            character->tint[1138] = tint2.bits;
            character->tint[1139] = tint3.bits;
            Float ambientAddG = asFloat(self->chara.ambientAddG);
            Float ambientAddB = asFloat(self->chara.ambientAddB);
            Float ambientAlpha = asFloat(self->chara.ambientAlpha);
            Member(CCharacter, ambientAddR, uint32_t(character.address + 7840)) = self->chara.ambientAddR;
            Member(CCharacter, ambientAddG, uint32_t(character.address + 7844)) = ambientAddG.bits;
            Member(CCharacter, ambientAddB, uint32_t(character.address + 7848)) = ambientAddB.bits;
            Member(CCharacter, ambientAlpha, uint32_t(character.address + 7852)) = ambientAlpha.bits;
            Float wordCF4 = asFloat(self->chara.wordCF4);
            Float wordCF8 = asFloat(self->chara.wordCF8);
            Float lightScaleMin = asFloat(self->chara.lightScaleMin);
            Member(CCharacter, lightScale, uint32_t(character.address + 7856)) = self->chara.lightScale;
            Member(CCharacter, wordCF4, uint32_t(character.address + 7860)) = wordCF4.bits;
            Member(CCharacter, wordCF8, uint32_t(character.address + 7864)) = wordCF8.bits;
            Member(CCharacter, lightScaleMin, uint32_t(character.address + 7868)) = lightScaleMin.bits;
            int i35 = self.address + 3344;
            int i36 = character.address + 7872;
            int i37 = 12;
            do
            {
                int n26 = *Pointer<uint32_t>(i35);
                int n27 = *Pointer<uint32_t>(i35 + 4);
                i35 += 8;
                i37--;
                *Pointer<uint32_t>(i36) = n26;
                *Pointer<uint32_t>(i36 + 4) = n27;
                i36 += 8;
            } while (turn(i37 > 0));
            int i38 = self.address + 3440;
            int i39 = n + self.address + 7968;
            int i40 = 15;
            do
            {
                int n28 = *Pointer<uint32_t>(i38);
                int n29 = *Pointer<uint32_t>(i38 + 4);
                i38 += 8;
                i40--;
                *Pointer<uint32_t>(i39) = n28;
                *Pointer<uint32_t>(i39 + 4) = n29;
                i39 += 8;
            } while (turn(i40 > 0));
            int n30 = n + self.address;
            Member(CCharacter, footSoundId, uint32_t(n30 + 8088)) = self->chara.footSoundId;
            Member(CCharacter, footSoundOn, uint32_t(n30 + 8092)) = self->chara.footSoundOn;
            Member(CCharacter, footSoundWait, uint32_t(n30 + 8096)) = self->chara.footSoundWait;
            Member(CCharacter, eventsOn, uint32_t(n30 + 8100)) = self->chara.eventsOn;
            int i41 = self.address + 3576;
            int i42 = n30 + 8104;
            int i43 = 80;
            do
            {
                int n31 = *Pointer<uint32_t>(i41);
                int n32 = *Pointer<uint32_t>(i41 + 4);
                i41 += 8;
                i43--;
                *Pointer<uint32_t>(i42) = n31;
                *Pointer<uint32_t>(i42 + 4) = n32;
                i42 += 8;
            } while (turn(i43 > 0));
            int i44 = self.address + 4216;
            int i45 = n + self.address + 8744;
            int i46 = 40;
            do
            {
                int n33 = *Pointer<uint32_t>(i44);
                int n34 = *Pointer<uint32_t>(i44 + 4);
                i44 += 8;
                i46--;
                *Pointer<uint32_t>(i45) = n33;
                *Pointer<uint32_t>(i45 + 4) = n34;
                i45 += 8;
            } while (turn(i46 > 0));
            Element(CCharacter, motionTypes, uint32_t(n15)) = n2 + 5280;
            Member(CCharacter, rootFrame, uint32_t(n3)) = CopyFrameVu1(self->chara.rootFrame, a4);
        }
        self->shotData = a1;
        if (self->shotData)
            return 1;
        return 0;
    }

    // CSHOT_EFFECT::ReEntry(BT_SHOT_EFFECT *, CDataAlloc2<1> *): it calls CObject::__as, CopyFrameVu1.
    DC_FUNCTION(0x1ad810, "ReEntry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTP14CDataAlloc2<1>", int, CSHOT_EFFECT_ReEntry, (Pointer<CShotEffect> self, int a1, int a2))
    {
        int i = 0;
        for (;;)
        {
            if (i >= int(self->partCount))
            {
                self->shotData = a1;
                return 1;
            }
            loopTurned();
            int n = i * 4528;
            int n2 = self.address + n;
            CObject_assign(n2 + 4544, self.address + 16);
            Member(CCharacter, bodyRadius, uint32_t(n2 + 4720)) = self->chara.bodyRadius;
            Member(CCharacter, shopTalkScale, uint32_t(n2 + 4724)) = self->chara.shopTalkScale;
            Member(CCharacter, bodySizeC, uint32_t(n2 + 4728)) = self->chara.bodySizeC;
            int n3 = n2 + 4732;
            Member(CCharacter, rootFrame, uint32_t(n2 + 4732)) = self->chara.rootFrame;
            Member(CCharacter, partFrame, uint32_t(n2 + 4736)) = self->chara.partFrame;
            Float texName1 = asFloat(self->chara.texName1);
            Float texName2 = asFloat(self->chara.texName2);
            Float texName3 = asFloat(self->chara.texName3);
            Member(CCharacter, texName0, uint32_t(n2 + 4740)) = self->chara.texName0;
            Member(CCharacter, texName1, uint32_t(n2 + 4744)) = texName1.bits;
            Member(CCharacter, texName2, uint32_t(n2 + 4748)) = texName2.bits;
            Member(CCharacter, texName3, uint32_t(n2 + 4752)) = texName3.bits;
            Member(CCharacter, infoCopy, uint32_t(n2 + 4756)) = self->chara.infoCopy;
            Member(CCharacter, infoSize, uint32_t(n2 + 4760)) = self->chara.infoSize;
            int i2 = self.address + 236;
            int i3 = n2 + 4764;
            int i4 = 62;
            do
            {
                int n4 = *Pointer<uint32_t>(i2);
                int n5 = *Pointer<uint32_t>(i2 + 4);
                i2 += 8;
                i4--;
                *Pointer<uint32_t>(i3) = n4;
                *Pointer<uint32_t>(i3 + 4) = n5;
                i3 += 8;
            } while (turn(i4 > 0));
            int n6 = n + self.address;
            Member(CCharacter, frameData, uint32_t(n6 + 5260)) = self->chara.frameData;
            Member(CCharacter, shadowFrameData, uint32_t(n6 + 5264)) = self->chara.shadowFrameData;
            int i5 = self.address + 752;
            int i6 = n6 + 5280;
            int i7 = 4;
            do
            {
                Quad quad = *Pointer<Quad>(i5);
                Quad quad2 = *Pointer<Quad>(i5 + 16);
                i5 += 32;
                i7--;
                *Pointer<Quad>(i6) = quad;
                *Pointer<Quad>(i6 + 16) = quad2;
                i6 += 32;
            } while (turn(i7 > 0));
            int i8 = self.address + 880;
            int i9 = n + self.address + 5408;
            int i10 = 4;
            do
            {
                Quad quad3 = *Pointer<Quad>(i8);
                Quad quad4 = *Pointer<Quad>(i8 + 16);
                i8 += 32;
                i10--;
                *Pointer<Quad>(i9) = quad3;
                *Pointer<Quad>(i9 + 16) = quad4;
                i9 += 32;
            } while (turn(i10 > 0));
            int i11 = self.address + 1008;
            int i12 = n + self.address + 5536;
            int i13 = 4;
            do
            {
                int n7 = *Pointer<uint32_t>(i11);
                int n8 = *Pointer<uint32_t>(i11 + 4);
                i11 += 8;
                i13--;
                *Pointer<uint32_t>(i12) = n7;
                *Pointer<uint32_t>(i12 + 4) = n8;
                i12 += 8;
            } while (turn(i13 > 0));
            int i14 = self.address + 1040;
            int i15 = n + self.address + 5568;
            int i16 = 4;
            do
            {
                int n9 = *Pointer<uint32_t>(i14);
                int n10 = *Pointer<uint32_t>(i14 + 4);
                i14 += 8;
                i16--;
                *Pointer<uint32_t>(i15) = n9;
                *Pointer<uint32_t>(i15 + 4) = n10;
                i15 += 8;
            } while (turn(i16 > 0));
            int i17 = self.address + 1072;
            int i18 = n + self.address + 5600;
            int i19 = 128;
            do
            {
                int n11 = *Pointer<uint32_t>(i17);
                int n12 = *Pointer<uint32_t>(i17 + 4);
                i17 += 8;
                i19--;
                *Pointer<uint32_t>(i18) = n11;
                *Pointer<uint32_t>(i18 + 4) = n12;
                i18 += 8;
            } while (turn(i19 > 0));
            int i20 = self.address + 2096;
            int i21 = n + self.address + 6624;
            int i22 = 128;
            do
            {
                int n13 = *Pointer<uint32_t>(i20);
                int n14 = *Pointer<uint32_t>(i20 + 4);
                i20 += 8;
                i22--;
                *Pointer<uint32_t>(i21) = n13;
                *Pointer<uint32_t>(i21 + 4) = n14;
                i21 += 8;
            } while (turn(i22 > 0));
            int n15 = n + self.address + 7648;
            int i23 = self.address + 3120;
            int i24 = 4;
            int i25 = n15;
            do
            {
                int n16 = *Pointer<uint32_t>(i23);
                int n17 = *Pointer<uint32_t>(i23 + 4);
                i23 += 8;
                i24--;
                *Pointer<uint32_t>(i25) = n16;
                *Pointer<uint32_t>(i25 + 4) = n17;
                i25 += 8;
            } while (turn(i24 > 0));
            int i26 = self.address + 3152;
            int i27 = n + self.address + 7680;
            int i28 = 4;
            do
            {
                int n18 = *Pointer<uint32_t>(i26);
                int n19 = *Pointer<uint32_t>(i26 + 4);
                i26 += 8;
                i28--;
                *Pointer<uint32_t>(i27) = n18;
                *Pointer<uint32_t>(i27 + 4) = n19;
                i27 += 8;
            } while (turn(i28 > 0));
            int n20 = n + self.address;
            Member(CCharacter, motionOverride, uint32_t(n20 + 7712)) = self->chara.motionOverride;
            Member(CCharacter, motionFlags, uint32_t(n20 + 7716)) = self->chara.motionFlags;
            Member(CCharacter, motionNo, uint32_t(n20 + 7720)) = self->chara.motionNo;
            Member(CCharacter, wordC6C, uint32_t(n20 + 7724)) = self->chara.wordC6C;
            Member(CCharacter, motionState, uint32_t(n20 + 7728)) = self->chara.motionState;
            Member(CCharacter, cloths, uint32_t(n20 + 7732)) = self->chara.cloths;
            int i29 = self.address + 3208;
            int i30 = n20 + 7736;
            int i31 = 4;
            do
            {
                int n21 = *Pointer<uint32_t>(i29);
                int n22 = *Pointer<uint32_t>(i29 + 4);
                i29 += 8;
                i31--;
                *Pointer<uint32_t>(i30) = n21;
                *Pointer<uint32_t>(i30 + 4) = n22;
                i30 += 8;
            } while (turn(i31 > 0));
            int n23 = n + self.address;
            Member(CCharacter, clothWind, uint32_t(n23 + 7768)) = self->chara.clothWind;
            Member(CCharacter, lightDim, uint32_t(n23 + 7772)) = self->chara.lightDim;
            Member(CCharacter, tintTarget, uint32_t(n23 + 7776)) = self->chara.tintTarget;
            int i32 = self.address + 3264;
            int i33 = n23 + 7792;
            int i34 = 4;
            do
            {
                int n24 = *Pointer<uint32_t>(i32);
                int n25 = *Pointer<uint32_t>(i32 + 4);
                i32 += 8;
                i34--;
                *Pointer<uint32_t>(i33) = n24;
                *Pointer<uint32_t>(i33 + 4) = n25;
                i33 += 8;
            } while (turn(i34 > 0));
            Pointer<CCharacter> character(n + self.address);
            Float tint = asFloat(self->chara.tint[1]);
            Float tint2 = asFloat(self->chara.tint[2]);
            Float tint3 = asFloat(self->chara.tint[3]);
            character->tint[1136] = self->chara.tint[0];
            character->tint[1137] = tint.bits;
            character->tint[1138] = tint2.bits;
            character->tint[1139] = tint3.bits;
            Float ambientAddG = asFloat(self->chara.ambientAddG);
            Float ambientAddB = asFloat(self->chara.ambientAddB);
            Float ambientAlpha = asFloat(self->chara.ambientAlpha);
            Member(CCharacter, ambientAddR, uint32_t(character.address + 7840)) = self->chara.ambientAddR;
            Member(CCharacter, ambientAddG, uint32_t(character.address + 7844)) = ambientAddG.bits;
            Member(CCharacter, ambientAddB, uint32_t(character.address + 7848)) = ambientAddB.bits;
            Member(CCharacter, ambientAlpha, uint32_t(character.address + 7852)) = ambientAlpha.bits;
            Float wordCF4 = asFloat(self->chara.wordCF4);
            Float wordCF8 = asFloat(self->chara.wordCF8);
            Float lightScaleMin = asFloat(self->chara.lightScaleMin);
            Member(CCharacter, lightScale, uint32_t(character.address + 7856)) = self->chara.lightScale;
            Member(CCharacter, wordCF4, uint32_t(character.address + 7860)) = wordCF4.bits;
            Member(CCharacter, wordCF8, uint32_t(character.address + 7864)) = wordCF8.bits;
            Member(CCharacter, lightScaleMin, uint32_t(character.address + 7868)) = lightScaleMin.bits;
            int i35 = self.address + 3344;
            int i36 = character.address + 7872;
            int i37 = 12;
            do
            {
                int n26 = *Pointer<uint32_t>(i35);
                int n27 = *Pointer<uint32_t>(i35 + 4);
                i35 += 8;
                i37--;
                *Pointer<uint32_t>(i36) = n26;
                *Pointer<uint32_t>(i36 + 4) = n27;
                i36 += 8;
            } while (turn(i37 > 0));
            int i38 = self.address + 3440;
            int i39 = n + self.address + 7968;
            int i40 = 15;
            do
            {
                int n28 = *Pointer<uint32_t>(i38);
                int n29 = *Pointer<uint32_t>(i38 + 4);
                i38 += 8;
                i40--;
                *Pointer<uint32_t>(i39) = n28;
                *Pointer<uint32_t>(i39 + 4) = n29;
                i39 += 8;
            } while (turn(i40 > 0));
            int n30 = n + self.address;
            Member(CCharacter, footSoundId, uint32_t(n30 + 8088)) = self->chara.footSoundId;
            Member(CCharacter, footSoundOn, uint32_t(n30 + 8092)) = self->chara.footSoundOn;
            Member(CCharacter, footSoundWait, uint32_t(n30 + 8096)) = self->chara.footSoundWait;
            Member(CCharacter, eventsOn, uint32_t(n30 + 8100)) = self->chara.eventsOn;
            int i41 = self.address + 3576;
            int i42 = n30 + 8104;
            int i43 = 80;
            do
            {
                int n31 = *Pointer<uint32_t>(i41);
                int n32 = *Pointer<uint32_t>(i41 + 4);
                i41 += 8;
                i43--;
                *Pointer<uint32_t>(i42) = n31;
                *Pointer<uint32_t>(i42 + 4) = n32;
                i42 += 8;
            } while (turn(i43 > 0));
            int i44 = self.address + 4216;
            int i45 = n + self.address + 8744;
            int i46 = 40;
            do
            {
                int n33 = *Pointer<uint32_t>(i44);
                int n34 = *Pointer<uint32_t>(i44 + 4);
                i44 += 8;
                i46--;
                *Pointer<uint32_t>(i45) = n33;
                *Pointer<uint32_t>(i45 + 4) = n34;
                i45 += 8;
            } while (turn(i46 > 0));
            Element(CCharacter, motionTypes, uint32_t(n15)) = n2 + 5280;
            Member(CCharacter, rootFrame, uint32_t(n3)) = CopyFrameVu1(self->chara.rootFrame, a2);
            i++;
        }
    }

    // CSHOT_EFFECT_PACK::Entry(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls
    // CSHOT_EFFECT::Entry.
    // It waits (the loading screen): DC_WAITS.
    DC_ROUTINE(0x1ae4c0, "Entry__17CSHOT_EFFECT_PACKFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ae508: goto L1ae508;
        case 0x1ae56c: goto L1ae56c;
        case 0x1ae544: goto L1ae544;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[2] = {};
        goto L1ae52c;
    L1ae508:
        r[3].ud[0] = 0xa160;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[22].uw[0] + r[3].uw[0]));
        if (r[3].ud[0] == r[21].ud[0])
        {
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L1ae52c:
            r[3].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ae508))
                    return;
                goto L1ae508;
            }
            r[16] = {};
            goto L1ae584;
            for (;;)
            {
            L1ae544:
                r[2].ud[0] = 0xa160;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[4].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[5] = r[21];
                r[6] = r[20];
                r[7] = r[19];
                r[8] = r[18];
                r[9] = r[17];
                if (call.callGuest(8, 0x1acc70, 0x1ae56c)) // CSHOT_E::Entry
                    return;
            L1ae56c:
                if (r[2].ud[0] != 0)
                {
                    r[2] = r[16];
                    goto L1ae594;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1ae584:
                r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1ae544))
                    return;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
    L1ae594:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1ae4c0, 0x1ae508, 0x1ae56c, 0x1ae544);
    DC_WAITS(0x1ae4c0);
}
