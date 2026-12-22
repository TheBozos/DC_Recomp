// The fire bar shot (CSHOT_FIREBAR::Step, a weapon's effect in the dungeon): each of its 24 flames moves, shrinks
// by 4 a frame and turns, every 30th frame a hit set where it is (the battle's collision list, with the weapon's
// element), and dies at 32 or less. The 30-frame cycle and its first-call byte left guest RAM for the native world
// (world.h: fireBar...). The other shots (CSHOT::step, CSHOT_EFFECT::Step, CSHOT_MACHINGUN::Step) set their hits in the
// floor's collision data (world.h: dunCollision).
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

    // void CSHOT_FIREBAR::Step(): flame i has its position at + 16 i, its velocity at + 0x400 + 16 i, its turn at
    // + 0x800 + 4 i (up by gp - 0x7A3C's 0.06), its size at + 0x900 + 4 i, its hit size at + 0xA00 + 4 i and its
    // state at + 0xC00 + 4 i (0 alive, -1 dead). On the cycle's frame 0 a live flame's hit is set (CCollisionData::
    // Set on dunCollision's list: the position, the hit size, 2, 2, 2, 0, 0, 1.0), the new entry (+ 0x3D80's index,
    // 0xA0 each) given kind 5, 6, the player's (nowWeaponHave) attack (+ 0xEE, a half), the player + 0x1C, and the
    // weapon's element (GetWeaponElementAttr of + 0x16, a byte).
    DC_FUNCTION(0x1aefa0, "Step__13CSHOT_FIREBARFv", void, CSHOT_FIREBAR_Step, (Pointer<CSHOT_FIREBAR> self))
    {
        World &w = world();
        if (!w.fireBarStarted)
        {
            w.fireBarFrame = 0;
            w.fireBarStarted = 1;
        }
        w.fireBarFrame++;
        if (w.fireBarFrame >= 30)
            w.fireBarFrame = 0;
        for (int i = 0; turn(i < 24); i++)
        {
            int state = self->state[i];
            if (state != -1 && !state)
            {
                self->fade[i] -= 4.0f;
                self->turn[i] += 0.06f;
                if (!w.fireBarFrame)
                {
                    CCollisionData_Set(w.dunCollision, AddressOf(self, pos[i]), self->hitSize[i], 2, 4.0f, 1.0f, 2, 2, 0, 0);
                    Pointer<CCollisionData> dunCollision = w.dunCollision;
                    dunCollision->entries[dunCollision->lastSet].tagKind = 5;
                    dunCollision->entries[dunCollision->lastSet].tagId = 6;
                    Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                    dunCollision2->entries[dunCollision2->lastSet].word6C = w.nowWeaponHave->statusFlags;
                    Pointer<CCollisionData> dunCollision3 = w.dunCollision;
                    dunCollision3->entries[dunCollision3->lastSet].word64 = int(AddressOf(w.nowWeaponHave, vsValues[0]).address);
                    Pointer<CCollisionData> dunCollision4 = w.dunCollision;
                    int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
                    dunCollision4->entries[dunCollision4->lastSet].attribute = weaponElementAttr;
                }
                for (uint32_t n = 0; n < 12; n += 4)
                    *Pointer<uint32_t>(i * 16 + self.address + n) = (asFloat(*Pointer<uint32_t>(i * 16 + self.address + n)) + asFloat(*Pointer<uint32_t>(i * 16 + self.address + 1024 + n))).bits;
                if (self->fade[i] <= 32.0f)
                    self->state[i] = -1;
            }
        }
    }

    // void CSHOT::step(): the shots stepped (12).
    DC_FUNCTION(0x1abd10, "step__5CSHOTFv", void, CSHOT_step, (Pointer<CShot> self))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x70);
        World &w = world();
        for (int i = 0; turn(i < 12); i++)
        {
            if (self->active[i])
            {
                if (!self->stopped[i])
                {
                    int n = self.address + i * 16;
                    int pos = n + 64;
                    if (!checkCollision(vector, pos, n + 448, 2, 2.0f))
                    {
                        self->pos[i].x += self->vel[i].x;
                        self->pos[i].y += self->vel[i].y;
                        self->pos[i].z += self->vel[i].z;
                    }
                    else
                    {
                        CCollisionData_Set(w.dunCollision, pos, self->power[i], 1, 3.0f, 0.0f, 2, 2, 0, 0);
                        Pointer<CCollisionData> dunCollision = w.dunCollision;
                        dunCollision->entries[dunCollision->lastSet].tagKind = 1;
                        dunCollision->entries[dunCollision->lastSet].tagId = 0;
                        Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                        int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
                        dunCollision2->entries[dunCollision2->lastSet].attribute = weaponElementAttr;
                        Pointer<CCollisionData> dunCollision3 = w.dunCollision;
                        dunCollision3->entries[dunCollision3->lastSet].word6C = w.nowWeaponHave->statusFlags;
                        Pointer<CCollisionData> dunCollision4 = w.dunCollision;
                        dunCollision4->entries[dunCollision4->lastSet].word64 = AddressOf(w.nowWeaponHave, vsValues[0]).address;
                        self->active[i] = 0;
                    }
                }
                self->life[i]--;
                if (self->life[i] <= 0)
                    self->active[i] = 0;
            }
        }
    }

    // void CSHOT_EFFECT::Step(): a shot's effect stepped: its move, its hits set in the floor's collision data
    // (dunCollision).
    DC_FUNCTION(0x1ac180, "Step__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_Step, (Pointer<CShotEffect> self))
    {
        Frame<0x170> frame;
        Pointer<FVector> pos(frame + 0x110);
        Pointer<FVector> out(frame + 0x120);
        Pointer<FVector> vector(frame + 0x130);
        Pointer<FVector> direction2(frame + 0x140);
        Pointer<FVector> direction3(frame + 0x150);
        Pointer<FVector> direction4(frame + 0x160);
        World &w = world();
        for (int step = 0; turn(step < 8); step++)
        {
            if (self->partOn[step])
            {
                int steps = self->steps[step];
                Float motionFrame = self->charas[step].motionFrame;
                Float endFrame = Float(self->charas[step].keyData->motions[self->shotData->motions[steps]].endFrame);
                int loops = self->loops[step];
                if (loops != -1)
                {
                    if (steps < loops && motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
                    {
                        self->steps[step] = steps + 1;
                        self->charas[step].motionNo = self->shotData->motions[self->steps[step]];
                        self->charas[step].motionFlags = 4;
                        self->charas[step].motionOverride = -1.0f;
                    }
                }
                else
                {
                    if (!steps && motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
                    {
                        self->steps[step] = steps + 1;
                        int motions = self->shotData->motions[self->steps[step]];
                        if (motions == -1)
                        {
                            self->partOn[step] = 0;
                            goto L1;
                        }
                        self->charas[step].motionFrame = Float(self->charas[step].keyData->motions[motions].startFrame);
                        self->charas[step].motionNo = self->shotData->motions[self->steps[step]];
                        self->charas[step].motionFlags = 4;
                        self->charas[step].motionOverride = -1.0f;
                    }
                    self->charas[step].vtable->getPositionPtr(AddressOf(self, charas[step]), out);
                    self->charas[step].vtable->getPositionPtr(AddressOf(self, charas[step]), pos);
                    uint32_t checkCollision2 = 0;
                    int steps2 = self->steps[step];
                    if (steps2 < 2)
                    {
                        Pointer<BtShotEffect> shotData = self->shotData;
                        checkCollision2 = checkCollision(pos, out, AddressOf(self, partVecs[step]), shotData->targetMask, shotData->radii[steps2]);
                    }
                    int lifeTimes = self->lifeTimes[step];
                    if (lifeTimes > 0)
                        self->lifeTimes[step] = lifeTimes - 1;
                    Pointer<BtShotEffect> shotData = self->shotData;
                    Float radii = shotData->radii[self->steps[step]];
                    if (radii > 0.0f && self->lifeTimes[step])
                    {
                        int waitMark = self->waitMarks[step];
                        if (waitMark > 0)
                            self->waitMarks[step] = waitMark - 1;
                        else
                        {
                            int set = CCollisionData_Set(w.dunCollision, pos, self->damages[step], 2, radii, 1.0f, shotData->targetMask, shotData->hitKind, shotData->attribute, 0);
                            if (set != -1)
                            {
                                int setArg2 = self->setArg2[step];
                                Pointer<CCollisionData> dunCollision = w.dunCollision;
                                dunCollision->entries[dunCollision->lastSet].tagKind = self->userIds[step];
                                dunCollision->entries[dunCollision->lastSet].tagId = setArg2;
                                Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                                dunCollision2->entries[dunCollision2->lastSet].word6C = self->wepStatus[step];
                                Pointer<CCollisionData> dunCollision3 = w.dunCollision;
                                dunCollision3->entries[dunCollision3->lastSet].word64 = self->vsMonsters[step].address;
                                Pointer<CCollisionData> dunCollision4 = w.dunCollision;
                                dunCollision4->entries[dunCollision4->lastSet].ownerUnit = self->userIds2[step];
                                Pointer<CCollisionData> dunCollision5 = w.dunCollision;
                                dunCollision5->entries[dunCollision5->lastSet].word68 = self->enemyAttrs[step];
                                if (self->shotData->hitKind == 3)
                                {
                                    self->partVecs[step].w = 1.0f;
                                    if (self->shotData->speeds[self->steps[step]] <= 0.0f)
                                    {
                                        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
                                        *direction2 = {vector->x - out->x, 0.0f, vector->z - out->z, 1.0f};
                                        sceVu0Normalize(direction2, direction2);
                                        uint32_t dunCollision6 = w.dunCollision.address;
                                        sceVu0Normalize(direction3, direction2);
                                        radii = 1.0f;
                                        sceVu0ScaleVectorXYZ(dunCollision6 + set * 160 + 32, direction3, 1.0f);
                                    }
                                    else
                                    {
                                        uint32_t dunCollision6 = w.dunCollision.address;
                                        sceVu0Normalize(direction4, AddressOf(self, partVecs[step]));
                                        radii = 1.0f;
                                        sceVu0ScaleVectorXYZ(dunCollision6 + set * 160 + 32, direction4, 1.0f);
                                    }
                                }
                                self->waitMarks[step] = uint8_t(self->waits[step]);
                            }
                        }
                    }
                    if (checkCollision2)
                    {
                        int steps3 = self->steps[step];
                        if (steps3 == 1)
                        {
                            self->steps[step] = steps3 + 1;
                            int motions = self->shotData->motions[self->steps[step]];
                            if (motions == -1)
                            {
                                self->partOn[step] = 0;
                                Pointer<BtShotEffect> shotData2 = self->shotData;
                                if (shotData2->endAction != 100)
                                    goto L1;
                                SetBombEffect(pos, shotData2->targetMask, shotData2->bombDamage, shotData2->bombScale);
                                goto L1;
                            }
                            if (motions != -1)
                            {
                                self->charas[step].motionFrame = Float(self->charas[step].keyData->motions[motions].startFrame);
                                self->charas[step].motionNo = self->shotData->motions[self->steps[step]];
                                self->charas[step].motionFlags = 6;
                                self->charas[step].motionOverride = -1.0f;
                                Pointer<FVector> direction = AddressOf(self, partVecs[step]);
                                sceVu0Normalize(direction, direction);
                                sceVu0ScaleVectorXYZ(direction, direction, self->shotData->speeds[self->steps[step]]);
                                int sounds = self->shotData->sounds[self->steps[step]];
                                if (sounds != -1 && !self->noSound[step])
                                    SndSePlay(sounds, -1, 0);
                            }
                        }
                    }
                    else
                    {
                        out->x += self->partVecs[step].x;
                        out->y += self->partVecs[step].y;
                        out->z += self->partVecs[step].z;
                        self->charas[step].vtable->setPositionPtr(AddressOf(self, charas[step]), out);
                        if (self->steps[step] == 1)
                        {
                            int recWord38 = self->recWord38[step];
                            if (recWord38 != -1)
                            {
                                self->recWord38[step] = recWord38 - 1;
                                if (self->recWord38[step] == 0xffffffff)
                                {
                                    self->steps[step] += 2;
                                    int steps3 = self->steps[step];
                                    int motions = self->shotData->motions[steps3];
                                    if (motions == -1)
                                    {
                                        self->partOn[step] = 0;
                                        Pointer<BtShotEffect> shotData2 = self->shotData;
                                        if (shotData2->endAction != 100)
                                            goto L1;
                                        SetBombEffect(pos, shotData2->targetMask, shotData2->bombDamage, shotData2->bombScale);
                                        goto L1;
                                    }
                                    if (steps3 != -1)
                                    {
                                        self->charas[step].motionFrame = Float(self->charas[step].keyData->motions[motions].startFrame);
                                        self->charas[step].motionNo = self->shotData->motions[self->steps[step]];
                                        self->charas[step].motionFlags = 6;
                                        self->charas[step].motionOverride = -1.0f;
                                        Pointer<FVector> direction = AddressOf(self, partVecs[step]);
                                        sceVu0Normalize(direction, direction);
                                        sceVu0ScaleVectorXYZ(direction, direction, self->shotData->speeds[self->steps[step]]);
                                        int sounds = self->shotData->sounds[self->steps[step]];
                                        if (sounds != -1 && !self->noSound[step])
                                            SndSePlay(sounds, -1, 0);
                                    }
                                }
                            }
                        }
                    }
                    int steps3 = self->steps[step];
                    if (steps3 == 2 || steps3 == 3)
                    {
                        Float motionFrame2 = self->charas[step].motionFrame;
                        if (motionFrame2 >= endFrame - 1.0f && motionFrame2 < endFrame)
                        {
                            self->partOn[step] = 0;
                            Pointer<BtShotEffect> shotData2 = self->shotData;
                            if (shotData2->endAction == 100)
                                SetBombEffect(pos, shotData2->targetMask, shotData2->bombDamage, shotData2->bombScale);
                        }
                    }
                }
            }
        L1:
            ;
        }
    }

    // void CSHOT_MACHINGUN::Step(): the machine gun's shots stepped.
    DC_FUNCTION(0x1ae750, "Step__15CSHOT_MACHINGUNFv", void, CSHOT_MACHINGUN_Step, (Pointer<FVector> self))
    {
        World &w = world();
        for (int i = 0; turn(i < 16); i++)
        {
            if (self.as<CShotMachinegun>()->age[i] > 0)
            {
                self.as<CShotMachinegun>()->age[i]++;
                if (self.as<CShotMachinegun>()->age[i] >= 240)
                    self.as<CShotMachinegun>()->age[i] = 0;
                else
                {
                    int checkCollision2 = checkCollision(self + i, self + i, self + i + 16, 2, 2.0f);
                    if (checkCollision2 == 1)
                    {
                        CHIT_MACHINGUN_EFFECT_Set(OzumondShotEffect, self + i);
                        self.as<CShotMachinegun>()->age[i] = 0;
                    }
                    if (checkCollision2 == 3)
                    {
                        CCollisionData_Set(w.dunCollision, self + i, self.as<CShotMachinegun>()->power[i], 2, 4.0f, 1.0f, 2, 2, 0, 0);
                        Pointer<CCollisionData> dunCollision = w.dunCollision;
                        int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
                        dunCollision->entries[dunCollision->lastSet].attribute = weaponElementAttr;
                        Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                        dunCollision2->entries[dunCollision2->lastSet].word64 = AddressOf(w.nowWeaponHave, vsValues[0]).address;
                        Pointer<CCollisionData> dunCollision3 = w.dunCollision;
                        dunCollision3->entries[dunCollision3->lastSet].word6C = w.nowWeaponHave->statusFlags;
                        Pointer<CCollisionData> dunCollision4 = w.dunCollision;
                        dunCollision4->entries[dunCollision4->lastSet].tagKind = 5;
                        dunCollision4->entries[dunCollision4->lastSet].tagId = 6;
                        self.as<CShotMachinegun>()->age[i] = 0;
                    }
                    self[i].x += self[i + 16].x;
                    self[i].y += self[i + 16].y;
                    self[i].z += self[i + 16].z;
                }
            }
        }
    }

    // int checkCollision(float *, float *, float *, int, float): a shot's path checked against the floor's collision.
    DC_FUNCTION(0x1ab740, "checkCollision__FPfPfPfif", int, checkCollision, (Pointer<Float> a0, Pointer<FVector> vector, Pointer<Float> a2, int targetMask, Float radii))
    {
        Frame<0x100> frame;
        Pointer<ShotCheckCollisionFrame> shotCheckCollisionFrame(frame + 0x0);
        Pointer<FVector> q(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xd0);
        Pointer<uint32_t> values(frame + 0xe0);
        World &w = world();
        w.workBuffer->used = 0;
        Pointer<CollisionPoly> n1_Alloc(CDataAlloc2_1_Alloc(w.workBuffer, 1280));
        int setCollisionData2 = setCollisionData(w.nowDngMap, n1_Alloc, vector, 20.0f, 1.5f);
        if (setCollisionData2 >= 256)
            printf(0x29b4c0 /* "err %d\n" */, setCollisionData2);
        q->x = vector->x + *a2;
        q->y = vector->y + a2[1];
        q->z = vector->z + a2[2];
        if (targetMask != 2)
        {
            sceVu0CopyVector(vector2, AddressOf(CharaMain, posX));
            uint64_t heights45 = charaHitHeights().heights45;
            copyBytes(values, 0x26afe0, 16);
            *Pointer<uint64_t>(values.address + 16) = heights45;
            vector2->y += asFloat(values[w.dunStatus->chara]);
            if (DistVector2(vector2, q) <= 6.0f + radii)
            {
                sceVu0CopyVector(a0, vector2);
                return 2;
            }
        }
        if (targetMask != 1)
        {
            for (int slot = 0; turn(slot < 16); slot++)
            {
                Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
                if (nowMonstorUnit->slots[slot].state != -1)
                {
                    if (slot >= 0 && slot < 17)
                        shotCheckCollisionFrame->mimicState = nowMonstorUnit->slots[slot].mimicState;
                    if (shotCheckCollisionFrame->mimicState)
                    {
                        for (int radiu = 0; turn(radiu < 16); radiu++)
                        {
                            Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
                            if (nowMonstorUnit2->work[slot].used[radiu])
                            {
                                int n = radiu << 4;
                                Float distVector = DistVector2(slot * 1296 + nowMonstorUnit2.address + n + 0x55250, vector);
                                Pointer<CMonstorUnit> nowMonstorUnit3 = w.nowMonstorUnit;
                                if (distVector <= radii + nowMonstorUnit3->work[slot].radius[radiu])
                                {
                                    sceVu0CopyVector(a0, slot * 1296 + nowMonstorUnit3.address + n + 0x55250);
                                    return 3;
                                }
                            }
                        }
                    }
                }
            }
        }
        int hit = CheckHit(n1_Alloc, setCollisionData2, vector, q, a0, 1, 4);
        if (hit < 0)
        {
            sceVu0CopyVector(a0, vector);
            return 0;
        }
        int attr40 = int16_t(uint16_t(n1_Alloc[hit].attr40));
        if (attr40 > 0 && attr40 < 13)
        {
            Pointer<DranMapField> nowDranMapField = w.nowDranMapField;
            int pieceStates = nowDranMapField->pieceStates[attr40 - 1];
            if (pieceStates >= 2)
                nowDranMapField->pieceStates[attr40 - 1] = pieceStates - 1;
        }
        return 1;
    }

    // void CSHOT::draw(): a shot drawn (the equipped weapon's).
    DC_FUNCTION(0x1abc40, "draw__5CSHOTFv", void, CSHOT_draw, (Pointer<CShot> self))
    {
        for (int i = 0; turn(i < 12); i++)
        {
            if (self->active[i])
            {
                int n = world().nowWeaponHave->weaponId - 300;
                if (n <= 0)
                    n = 0;
                int i2 = n & 3;
                if (n < 0 && i2)
                    i2 -= 4;
                set3DCellModel2(AddressOf(self, pos[i]), 0x29b4c8 /* "basefx01" */, self->scale[i], i2 << 5, (n >> 2) << 5, 32, 32, 128);
            }
        }
    }

    // set3DCellModel(float *, char *, float, int, int, int, int, unsigned char): it calls CTextureManager::GetTexture,
    // MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1abb00, "set3DCellModel__FPfPcfiiiiUc", void, set3DCellModel2, (Pointer<Float> pos, Pointer<char> name, Float scale, int x, int y, int w, int h, int alpha))
    {
        Frame<0xe0> frame;
        Pointer<IntVector> intVector(frame + 0x90);
        Pointer<IntVector> intVector2(frame + 0xa0);
        Pointer<IntVector> intVector3(frame + 0xb0);
        Pointer<IntVector> intVector4(frame + 0xc0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        pos[3] = 1.0f;
        if (MGRotTransPers3DSprite(intVector, intVector4, pos, scale, scale / 2.0f, 0) != 1)
            return;
        *intVector2 = {intVector4->x, intVector->y, intVector->z};
        *intVector3 = {intVector->x, intVector4->y, intVector4->z};
        set3DSprite2(0, texture, Rect(x, y, w, h), intVector, intVector2, intVector3, intVector4, alpha);
    }

    // CSHOT_EFFECT::EndEffect(): a leaf (no calls).
    DC_FUNCTION(0x1acb30, "EndEffect__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_EndEffect, (Pointer<CShotEffect> self))
    {
        for (int step = 0; turn(step < 8); step++)
        {
            if (self->partOn[step])
            {
                int steps = self->steps[step];
                if (steps == 1 || !steps)
                {
                    self->steps[step] = 2;
                    int motion2 = self->shotData->motions[self->steps[step]];
                    if (motion2 != -1)
                    {
                        self->charas[step].motionFrame = Float(self->charas[step].keyData->motions[motion2].startFrame);
                        self->charas[step].motionNo = self->shotData->motions[self->steps[step]];
                        self->charas[step].motionFlags = 6;
                        self->charas[step].motionOverride = -1.0f;
                    }
                }
            }
        }
    }

    // CSHOT_EFFECT::OffEffect(int): a leaf (no calls).
    DC_FUNCTION(0x1acc10, "OffEffect__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_OffEffect, (Pointer<CShotEffect> self, int dunRubyShot))
    {
        if (dunRubyShot != -1)
        {
            self->partOn[dunRubyShot] = 0;
            return;
        }
        for (int i = 0; turn(i < 8); i++)
            self->partOn[i] = 0;
    }

    // CSHOT_EFFECT::SetLoop(int): a leaf (no calls).
    DC_FUNCTION(0x1add20, "SetLoop__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetLoop, (Pointer<CShotEffect> self, int loops))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->loops[lastPart] = loops;
    }

    // CSHOT_EFFECT::Set(float *, float *, int, int, int, CFrame *, int): it calls printf, sceVu0SubVector,
    // sceVu0Normalize, LookAtMatrixZ, CFrame::SetTransMatrix, CFrame::DeleteReference, CFrame::SetReference,
    // sceVu0ScaleVectorXYZ.
    DC_FUNCTION(0x1add60, "Set__12CSHOT_EFFECTFPfPfiiiP6CFramei", int, CSHOT_EFFECT_Set, (Pointer<CShotEffect> self, Pointer<Float> out, Pointer<Float> out2, int userIds, int element, int a5, Pointer<CFrame> parent, int steps))
    {
        Frame<0xf0> frame;
        Pointer<FMatrix> matrix(frame + 0xb0);
        uint32_t setArg2 = element;
        uint32_t setArg3 = a5;
        int chara2 = -1;
        self->lastPart = -1;
        Pointer<BtShotEffect> shotData = self->shotData;
        if (!shotData)
            return printf(0x29b500 /* "******** shot err ***********\n" */, shotData, out2, userIds, element, a5, parent, steps);
        for (int partCount = 0; turn(partCount < self->partCount); partCount++)
        {
            if (!self->partOn[partCount])
            {
                chara2 = partCount;
                break;
            }
        }
        if (chara2 == -1)
            return 0;
        int steps2 = 0;
        if (shotData->motions[0] == -1)
            steps2 = 1;
        self->steps[chara2] = steps2;
        if (steps != -1)
            self->steps[chara2] = steps;
        if (!self->shotData->fixed)
        {
            out[3] = 1.0f;
            out2[3] = 1.0f;
            Pointer<FVector> delta = AddressOf(self, partVecs[chara2]);
            sceVu0SubVector(delta, out2, out);
            sceVu0Normalize(delta, delta);
            if (!parent)
            {
                if (self->shotData->faceShot)
                {
                    LookAtMatrixZ(matrix, delta);
                    CFrame_SetTransMatrix(self->charas[chara2].rootFrame, matrix);
                }
                CFrame_DeleteReference(self->charas[chara2].rootFrame);
            }
            else
            {
                CFrame_SetReference(self->charas[chara2].rootFrame, parent);
                self->charas[chara2].vtable->setPositionXyz(AddressOf(self, charas[chara2]), 0.0f, 0.0f, 0.0f);
                self->charas[chara2].vtable->setRotationXyz(AddressOf(self, charas[chara2]), 0.0f, -1.5707964f, 0.0f);
            }
            sceVu0ScaleVectorXYZ(delta, delta, self->shotData->speeds[self->steps[chara2]]);
        }
        if (!self->steps[chara2])
        {
            self->charas[chara2].motionNo = self->shotData->motions[0];
            self->charas[chara2].motionFlags = 6;
            self->charas[chara2].motionOverride = -1.0f;
            self->charas[chara2].motionFrame = Float(self->charas[chara2].keyData->motions[self->shotData->motions[0]].startFrame);
        }
        else
        {
            self->charas[chara2].motionNo = self->shotData->motions[1];
            self->charas[chara2].motionFlags = 4;
            self->charas[chara2].motionOverride = -1.0f;
            self->charas[chara2].motionFrame = Float(self->charas[chara2].keyData->motions[self->shotData->motions[1]].startFrame);
        }
        if (!parent)
            self->charas[chara2].vtable->setPositionPtr(AddressOf(self, charas[chara2]), out);
        self->damages[chara2] = self->shotData->damage;
        self->recWord38[chara2] = self->shotData->word38;
        self->partOn[chara2] = 1;
        self->userIds[chara2] = userIds;
        self->setArg2[chara2] = setArg2;
        self->wepStatus[chara2] = 1;
        self->setArg3[chara2] = setArg3;
        self->loops[chara2] = -1;
        self->randomRates[chara2] = -1.0f;
        self->lifeTimes[chara2] = -1;
        self->wordA148 = 0;
        self->lastPart = chara2;
        self->userIds2[chara2] = -1;
        self->enemyAttrs[chara2] = -1;
        self->noSound[chara2] = 0;
        self->waits[chara2] = 0;
        self->waitMarks[chara2] = 0;
        return chara2;
    }

    // CSHOT_EFFECT::SetWait(int): a leaf (no calls).
    DC_FUNCTION(0x1ae1c0, "SetWait__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetWait, (Pointer<CShotEffect> self, int waits))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->waits[lastPart] = waits;
        self->waitMarks[self->lastPart] = 0;
    }

    // CSHOT_EFFECT::SetNoSound(): a leaf (no calls).
    DC_FUNCTION(0x1ae210, "SetNoSound__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_SetNoSound, (Pointer<CShotEffect> self))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->noSound[lastPart] = 1;
    }

    // CSHOT_EFFECT::SetRandomRate(float): a leaf (no calls).
    DC_FUNCTION(0x1ae250, "SetRandomRate__12CSHOT_EFFECTFf", void, CSHOT_EFFECT_SetRandomRate, (Pointer<CShotEffect> self, Float randomRates))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->randomRates[lastPart] = randomRates;
    }

    // CSHOT_EFFECT::SetLifeTime(int): a leaf (no calls).
    DC_FUNCTION(0x1ae290, "SetLifeTime__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetLifeTime, (Pointer<CShotEffect> self, int lifeTimes))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->lifeTimes[lastPart] = lifeTimes;
    }

    // CSHOT_EFFECT::SetEnemyAttr(int): a leaf (no calls).
    DC_FUNCTION(0x1ae2d0, "SetEnemyAttr__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetEnemyAttr, (Pointer<CShotEffect> self, int enemyAttrs))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->enemyAttrs[lastPart] = enemyAttrs;
    }

    // CSHOT_EFFECT::SetDmg(int): a leaf (no calls).
    DC_FUNCTION(0x1ae310, "SetDmg__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetDmg, (Pointer<CShotEffect> self, int damages))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->damages[lastPart] = damages;
    }

    // CSHOT_EFFECT::SetAttribute(int): a leaf (no calls).
    DC_FUNCTION(0x1ae350, "SetAttribute__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetAttribute, (Pointer<CShotEffect> self, int attribute))
    {
        if (self->lastPart == -1)
            return;
        self->shotData->attribute = attribute;
    }

    // CSHOT_EFFECT::SetWepStatus(int): a leaf (no calls).
    DC_FUNCTION(0x1ae380, "SetWepStatus__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetWepStatus, (Pointer<CShotEffect> self, int wepStatus))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->wepStatus[lastPart] = wepStatus;
    }

    // CSHOT_EFFECT::SetVsMonster(char *): a leaf (no calls).
    DC_FUNCTION(0x1ae3c0, "SetVsMonster__12CSHOT_EFFECTFPc", void, CSHOT_EFFECT_SetVsMonster, (Pointer<CShotEffect> self, Pointer<char> vsMonsters))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->vsMonsters[lastPart] = vsMonsters;
    }

    // CSHOT_EFFECT::SetUserID2(int): a leaf (no calls).
    DC_FUNCTION(0x1ae400, "SetUserID2__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetUserID2, (Pointer<CShotEffect> self, int userIds2))
    {
        int lastPart = self->lastPart;
        if (lastPart == -1)
            return;
        self->userIds2[lastPart] = userIds2;
    }

    // CSHOT_EFFECT::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x1ae440, "Initialize__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_Initialize, (Pointer<CShotEffect> self))
    {
        self->shotData = nullptr;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                self->lastPart = -1;
                return;
            }
            loopTurned();
            self->partOn[i] = 0;
            self->userIds[i] = -1;
            self->setArg2[i] = -1;
            self->partCount = 4;
            i++;
        }
    }

    // CSHOT_EFFECT_PACK::SetUserID2(int): it calls CSHOT_EFFECT::SetUserID2.
    DC_FUNCTION(0x1ae5c0, "SetUserID2__17CSHOT_EFFECT_PACKFi", void, CSHOT_EFFECT_PACK_SetUserID2, (Pointer<CShotEffectPack> self, int userIds))
    {
        int lastEffect = self->lastEffect;
        if (lastEffect == -1)
            return;
        CSHOT_EFFECT_SetUserID2(AddressOf(self, effects[lastEffect]), userIds);
    }

    // CSHOT_EFFECT_PACK::SetDmg(int): it calls CSHOT_EFFECT::SetDmg.
    DC_FUNCTION(0x1ae610, "SetDmg__17CSHOT_EFFECT_PACKFi", void, CSHOT_EFFECT_PACK_SetDmg, (Pointer<CShotEffectPack> self, int damages))
    {
        int lastEffect = self->lastEffect;
        if (lastEffect == -1)
            return;
        CSHOT_EFFECT_SetDmg(AddressOf(self, effects[lastEffect]), damages);
    }

    // CSHOT_MACHINGUN::Set(float *, float *, int, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1ae660, "Set__15CSHOT_MACHINGUNFPfPfii", void, CSHOT_MACHINGUN_Set, (Pointer<CShotMachinegun> self, Pointer<Float> a1, Pointer<Float> a2, int power, int a4))
    {
        int n = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (!self->age[i])
            {
                n = i;
                break;
            }
        }
        if (n == -1)
            return;
        Pointer<FVector> vector = AddressOf(self, pos[n]);
        sceVu0CopyVector(vector, a1);
        sceVu0CopyVector(vector + 16, a2);
        self->power[n] = power;
        self->word240[n] = a4;
        self->age[n] = 1;
    }

    // CHIT_MACHINGUN_EFFECT::Set(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1ae980, "Set__21CHIT_MACHINGUN_EFFECTFPf", void, CHIT_MACHINGUN_EFFECT_Set, (Pointer<int> self, Pointer<Float> a1))
    {
        int n = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (self[i + 64] < 0)
            {
                n = i;
                break;
            }
        }
        if (n == -1)
            return;
        sceVu0CopyVector(self + n * 4, a1);
        self[n + 64] = 17;
    }

    // CHIT_MACHINGUN_EFFECT::Draw(): it calls set3DCellModel.
    DC_FUNCTION(0x1aea20, "Draw__21CHIT_MACHINGUN_EFFECTFv", void, CHIT_MACHINGUN_EFFECT_Draw, (Pointer<int> self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            int n = self[i + 64];
            if (n >= 0)
                set3DCellModel2(self + i * 4, 0x29b520 /* "basefx00" */, 5.0f, (2 - n / 6) << 4, 112, 16, 16, 128);
        }
    }

    // CHIT_MACHINGUN_EFFECT::Step(): a leaf (no calls).
    DC_FUNCTION(0x1aead0, "Step__21CHIT_MACHINGUN_EFFECTFv", void, CHIT_MACHINGUN_EFFECT_Step, (Pointer<int> self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            if (self[i + 64] >= 0)
                self[i + 64]--;
        }
    }

    // CSHOT_FIREBAR::Init(float *, float *, int, int): it calls sceVu0Normalize, sceVu0ScaleVectorXYZ,
    // sceVu0CopyVector.
    DC_FUNCTION(0x1aeb20, "Init__13CSHOT_FIREBARFPfPfii", void, CSHOT_FIREBAR_Init, (Pointer<CSHOT_FIREBAR> self, Pointer<FVector> vector, Pointer<FVector> direction, int a3, int a4))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector2(frame + 0x70);
        direction->w = 1.0f;
        sceVu0Normalize(direction, direction);
        sceVu0ScaleVectorXYZ(vector2, direction, 2.0f);
        int i = 0;
        for (;;)
        {
            if (i >= 24)
            {
                self->word9FC = a3;
                self->wordAFC = a4;
                return;
            }
            loopTurned();
            sceVu0CopyVector(AddressOf(self, pos[i + self->firstFlame]), vector);
            Float f = Float(i);
            self->pos[i + self->firstFlame].x = vector->x + vector2->x * f;
            self->pos[i + self->firstFlame].y = vector->y + vector2->y * f;
            self->pos[i + self->firstFlame].z = vector->z + vector2->z * f;
            self->vel[i + self->firstFlame].x = 0.01f * direction->x;
            self->vel[i + self->firstFlame].y = 0.01f * direction->y;
            self->vel[i + self->firstFlame].z = 0.01f * direction->z;
            self->turn[i + self->firstFlame] = 3.0f + 0.3f * f;
            self->fade[i + self->firstFlame] = 180.0f - 8.0f * f;
            self->state[i + self->firstFlame] = 0;
            i++;
        }
    }

    // CSHOT_FIREBAR::Set(float *, float *, int, int): it calls sceVu0Normalize, sceVu0ScaleVectorXYZ, rand.
    DC_FUNCTION(0x1aed40, "Set__13CSHOT_FIREBARFPfPfii", void, CSHOT_FIREBAR_Set, (Pointer<CSHOT_FIREBAR> self, Pointer<FVector> vector, Pointer<FVector> direction, int hitSize, int kind))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector2(frame + 0x60);
        direction->w = 1.0f;
        sceVu0Normalize(direction, direction);
        sceVu0ScaleVectorXYZ(vector2, direction, 2.0f);
        for (int i = 0; turn(i < 24); i++)
        {
            Float f = Float(i);
            int firstFlame = self->firstFlame;
            Float f2 = 1.0f + 0.5f * f;
            self->vel[i + firstFlame].x = (vector->x + vector2->x * f - self->pos[i + firstFlame].x) / f2;
            int firstFlame2 = self->firstFlame;
            self->vel[i + firstFlame2].y = (vector->y + vector2->y * f - self->pos[i + firstFlame2].y) / f2;
            int firstFlame3 = self->firstFlame;
            self->vel[i + firstFlame3].z = (vector->z + vector2->z * f - self->pos[i + firstFlame3].z) / f2;
            self->state[i + self->firstFlame] = 0;
            Float f3 = 3.0f * Float(rand()) / 2.1474836e+09f;
            Float f4 = Float(i);
            self->turn[i + self->firstFlame] = 3.0f + 0.3f * f4 + f3;
            self->fade[i + self->firstFlame] = 180.0f - 8.0f * f4;
            self->hitSize[i] = hitSize;
            self->kind[i] = kind;
        }
    }

    // CSHOT_FIREBAR::Rset(): a leaf (no calls).
    DC_FUNCTION(0x1aef60, "Rset__13CSHOT_FIREBARFv", void, CSHOT_FIREBAR_Rset, (Pointer<CSHOT_FIREBAR> self))
    {
        for (int i = 0; turn(i < 24); i++)
            self->state[i] = -1;
    }

    // CSHOT_EFFECT::Entry(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls sprintf, LoadFile,
    // wait_now_loading_vsync, CObject::__as, CopyFrameVu1.
    // It waits (the loading screen): DC_WAITS.
    DC_FUNCTION(0x1acc70, "Entry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", int, CSHOT_EFFECT_Entry, (Pointer<CShotEffect> self, Pointer<BtShotEffect> shotData, Pointer<int> readBuffer, int textureGroup, int dataAlloc, int partCount))
    {
        Frame<0xd0> frame;
        Pointer<char> file(frame + 0x90);
        if (self->shotData)
            return 0;
        sprintf(file, 0x29b4e0 /* "dun/effect/%s.chr" */, shotData, textureGroup, dataAlloc, partCount);
        LoadFile(file, readBuffer, 0);
        wait_now_loading_vsync();
        self->textureGroup = textureGroup;
        sprintf(file, 0x29b4f8 /* "%s.cfg" */, shotData);
        self->chara.vtable->initialize(AddressOf(self, chara));
        self->chara.vtable->loadPackData3(AddressOf(self, chara), readBuffer, file, dataAlloc, self->textureGroup, dataAlloc, 1, 16);
        self->partCount = partCount;
        for (int chara2 = 0; turn(chara2 < partCount); chara2++)
        {
            CObject_assign(AddressOf(self, charas[chara2]), AddressOf(self, chara));
            self->charas[chara2].bodyRadius = self->chara.bodyRadius;
            self->charas[chara2].shopTalkScale = self->chara.shopTalkScale;
            self->charas[chara2].bodySizeC = self->chara.bodySizeC;
            self->charas[chara2].rootFrame = self->chara.rootFrame;
            self->charas[chara2].partFrame = self->chara.partFrame;
            Float texName1 = asFloat(self->chara.texName1);
            Float texName2 = asFloat(self->chara.texName2);
            Float texName3 = asFloat(self->chara.texName3);
            self->charas[chara2].texName0 = self->chara.texName0;
            self->charas[chara2].texName1 = texName1.bits;
            self->charas[chara2].texName2 = texName2.bits;
            self->charas[chara2].texName3 = texName3.bits;
            self->charas[chara2].infoCopy = self->chara.infoCopy;
            self->charas[chara2].infoSize = self->chara.infoSize;
            copyBlock(AddressOf(self, charas[chara2].texAnime), AddressOf(self, chara.texAnime), 496, 8);
            self->charas[chara2].frameData = self->chara.frameData;
            self->charas[chara2].shadowFrameData = self->chara.shadowFrameData;
            copyBlock(AddressOf(self, charas[chara2].gap2D4[12]), AddressOf(self, chara.gap2D4[12]), 128, 32);
            copyBlock(AddressOf(self, charas[chara2].gap35C[4]), AddressOf(self, chara.gap35C[4]), 128, 32);
            copyBlock(AddressOf(self, charas[chara2].motionKeyStart[0]), AddressOf(self, chara.motionKeyStart[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara2].motionKeyEnd[0]), AddressOf(self, chara.motionKeyEnd[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara2].gap420[0]), AddressOf(self, chara.gap420[0]), 1024, 8);
            copyBlock(AddressOf(self, charas[chara2].gap420[1024]), AddressOf(self, chara.gap420[1024]), 1024, 8);
            copyBlock(AddressOf(self, charas[chara2].motionTypes[0]), AddressOf(self, chara.motionTypes[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara2].shadowMotionTypes[0]), AddressOf(self, chara.shadowMotionTypes[0]), 32, 8);
            self->charas[chara2].motionOverride = self->chara.motionOverride;
            self->charas[chara2].motionFlags = self->chara.motionFlags;
            self->charas[chara2].motionNo = self->chara.motionNo;
            self->charas[chara2].wordC6C = self->chara.wordC6C;
            self->charas[chara2].motionState = self->chara.motionState;
            self->charas[chara2].cloths = self->chara.cloths;
            copyBlock(AddressOf(self, charas[chara2].clothSlots[0]), AddressOf(self, chara.clothSlots[0]), 32, 8);
            self->charas[chara2].clothWind = self->chara.clothWind;
            self->charas[chara2].lightDim = self->chara.lightDim;
            self->charas[chara2].tintTarget = self->chara.tintTarget;
            copyBlock(AddressOf(self, charas[chara2].tintColors[0]), AddressOf(self, chara.tintColors[0]), 32, 8);
            Float tint = self->chara.tint[1];
            Float tint2 = self->chara.tint[2];
            Float tint3 = self->chara.tint[3];
            self->charas[chara2].tint[0] = self->chara.tint[0];
            self->charas[chara2].tint[1] = tint;
            self->charas[chara2].tint[2] = tint2;
            self->charas[chara2].tint[3] = tint3;
            Float ambientAddG = self->chara.ambientAddG;
            Float ambientAddB = self->chara.ambientAddB;
            Float ambientAlpha = self->chara.ambientAlpha;
            self->charas[chara2].ambientAddR = self->chara.ambientAddR;
            self->charas[chara2].ambientAddG = ambientAddG;
            self->charas[chara2].ambientAddB = ambientAddB;
            self->charas[chara2].ambientAlpha = ambientAlpha;
            Float wordCF4 = asFloat(self->chara.wordCF4);
            Float wordCF8 = asFloat(self->chara.wordCF8);
            Float lightScaleMin = self->chara.lightScaleMin;
            self->charas[chara2].lightScale = self->chara.lightScale;
            self->charas[chara2].wordCF4 = wordCF4.bits;
            self->charas[chara2].wordCF8 = wordCF8.bits;
            self->charas[chara2].lightScaleMin = lightScaleMin;
            copyBlock(AddressOf(self, charas[chara2].pointLights[0]), AddressOf(self, chara.pointLights[0]), 96, 8);
            copyBlock(AddressOf(self, charas[chara2].footSounds[0]), AddressOf(self, chara.footSounds[0]), 120, 8);
            self->charas[chara2].footSoundId = self->chara.footSoundId;
            self->charas[chara2].footSoundOn = self->chara.footSoundOn;
            self->charas[chara2].footSoundWait = self->chara.footSoundWait;
            self->charas[chara2].eventsOn = self->chara.eventsOn;
            copyBlock(AddressOf(self, charas[chara2].events[0]), AddressOf(self, chara.events[0]), 640, 8);
            copyBlock(AddressOf(self, charas[chara2].slots1068[0]), AddressOf(self, chara.slots1068[0]), 320, 8);
            self->charas[chara2].motionTypes[0] = AddressOf(self, charas[chara2].gap2D4[12]).as<MotionSlot>();
            self->charas[chara2].rootFrame = CopyFrameVu1(self->chara.rootFrame, dataAlloc);
        }
        self->shotData = shotData;
        if (self->shotData)
            return 1;
        return 0;
    }
    DC_WAITS(0x1acc70);

    // CSHOT_EFFECT::Entry2(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls sprintf,
    // CObject::__as, CopyFrameVu1.
    DC_FUNCTION(0x1ad260, "Entry2__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", int, CSHOT_EFFECT_Entry2, (Pointer<CShotEffect> self, Pointer<BtShotEffect> shotData, Pointer<int> dunCharaShotData, int textureGroup, int dataAlloc, int partCount))
    {
        Frame<0xd0> frame;
        Pointer<char> text(frame + 0x90);
        if (self->shotData)
            return 0;
        sprintf(text, 0x29b4f8 /* "%s.cfg" */, shotData, textureGroup, dataAlloc, partCount);
        self->textureGroup = textureGroup;
        self->chara.vtable->initialize(AddressOf(self, chara));
        self->chara.vtable->loadPackData3(AddressOf(self, chara), dunCharaShotData, text, dataAlloc, textureGroup, dataAlloc, 1, 16);
        self->partCount = partCount;
        for (int chara2 = 0; turn(chara2 < partCount); chara2++)
        {
            CObject_assign(AddressOf(self, charas[chara2]), AddressOf(self, chara));
            self->charas[chara2].bodyRadius = self->chara.bodyRadius;
            self->charas[chara2].shopTalkScale = self->chara.shopTalkScale;
            self->charas[chara2].bodySizeC = self->chara.bodySizeC;
            self->charas[chara2].rootFrame = self->chara.rootFrame;
            self->charas[chara2].partFrame = self->chara.partFrame;
            Float texName1 = asFloat(self->chara.texName1);
            Float texName2 = asFloat(self->chara.texName2);
            Float texName3 = asFloat(self->chara.texName3);
            self->charas[chara2].texName0 = self->chara.texName0;
            self->charas[chara2].texName1 = texName1.bits;
            self->charas[chara2].texName2 = texName2.bits;
            self->charas[chara2].texName3 = texName3.bits;
            self->charas[chara2].infoCopy = self->chara.infoCopy;
            self->charas[chara2].infoSize = self->chara.infoSize;
            copyBlock(AddressOf(self, charas[chara2].texAnime), AddressOf(self, chara.texAnime), 496, 8);
            self->charas[chara2].frameData = self->chara.frameData;
            self->charas[chara2].shadowFrameData = self->chara.shadowFrameData;
            copyBlock(AddressOf(self, charas[chara2].gap2D4[12]), AddressOf(self, chara.gap2D4[12]), 128, 32);
            copyBlock(AddressOf(self, charas[chara2].gap35C[4]), AddressOf(self, chara.gap35C[4]), 128, 32);
            copyBlock(AddressOf(self, charas[chara2].motionKeyStart[0]), AddressOf(self, chara.motionKeyStart[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara2].motionKeyEnd[0]), AddressOf(self, chara.motionKeyEnd[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara2].gap420[0]), AddressOf(self, chara.gap420[0]), 1024, 8);
            copyBlock(AddressOf(self, charas[chara2].gap420[1024]), AddressOf(self, chara.gap420[1024]), 1024, 8);
            copyBlock(AddressOf(self, charas[chara2].motionTypes[0]), AddressOf(self, chara.motionTypes[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara2].shadowMotionTypes[0]), AddressOf(self, chara.shadowMotionTypes[0]), 32, 8);
            self->charas[chara2].motionOverride = self->chara.motionOverride;
            self->charas[chara2].motionFlags = self->chara.motionFlags;
            self->charas[chara2].motionNo = self->chara.motionNo;
            self->charas[chara2].wordC6C = self->chara.wordC6C;
            self->charas[chara2].motionState = self->chara.motionState;
            self->charas[chara2].cloths = self->chara.cloths;
            copyBlock(AddressOf(self, charas[chara2].clothSlots[0]), AddressOf(self, chara.clothSlots[0]), 32, 8);
            self->charas[chara2].clothWind = self->chara.clothWind;
            self->charas[chara2].lightDim = self->chara.lightDim;
            self->charas[chara2].tintTarget = self->chara.tintTarget;
            copyBlock(AddressOf(self, charas[chara2].tintColors[0]), AddressOf(self, chara.tintColors[0]), 32, 8);
            Float tint = self->chara.tint[1];
            Float tint2 = self->chara.tint[2];
            Float tint3 = self->chara.tint[3];
            self->charas[chara2].tint[0] = self->chara.tint[0];
            self->charas[chara2].tint[1] = tint;
            self->charas[chara2].tint[2] = tint2;
            self->charas[chara2].tint[3] = tint3;
            Float ambientAddG = self->chara.ambientAddG;
            Float ambientAddB = self->chara.ambientAddB;
            Float ambientAlpha = self->chara.ambientAlpha;
            self->charas[chara2].ambientAddR = self->chara.ambientAddR;
            self->charas[chara2].ambientAddG = ambientAddG;
            self->charas[chara2].ambientAddB = ambientAddB;
            self->charas[chara2].ambientAlpha = ambientAlpha;
            Float wordCF4 = asFloat(self->chara.wordCF4);
            Float wordCF8 = asFloat(self->chara.wordCF8);
            Float lightScaleMin = self->chara.lightScaleMin;
            self->charas[chara2].lightScale = self->chara.lightScale;
            self->charas[chara2].wordCF4 = wordCF4.bits;
            self->charas[chara2].wordCF8 = wordCF8.bits;
            self->charas[chara2].lightScaleMin = lightScaleMin;
            copyBlock(AddressOf(self, charas[chara2].pointLights[0]), AddressOf(self, chara.pointLights[0]), 96, 8);
            copyBlock(AddressOf(self, charas[chara2].footSounds[0]), AddressOf(self, chara.footSounds[0]), 120, 8);
            self->charas[chara2].footSoundId = self->chara.footSoundId;
            self->charas[chara2].footSoundOn = self->chara.footSoundOn;
            self->charas[chara2].footSoundWait = self->chara.footSoundWait;
            self->charas[chara2].eventsOn = self->chara.eventsOn;
            copyBlock(AddressOf(self, charas[chara2].events[0]), AddressOf(self, chara.events[0]), 640, 8);
            copyBlock(AddressOf(self, charas[chara2].slots1068[0]), AddressOf(self, chara.slots1068[0]), 320, 8);
            self->charas[chara2].motionTypes[0] = AddressOf(self, charas[chara2].gap2D4[12]).as<MotionSlot>();
            self->charas[chara2].rootFrame = CopyFrameVu1(self->chara.rootFrame, dataAlloc);
        }
        self->shotData = shotData;
        if (self->shotData)
            return 1;
        return 0;
    }

    // CSHOT_EFFECT::ReEntry(BT_SHOT_EFFECT *, CDataAlloc2<1> *): it calls CObject::__as, CopyFrameVu1.
    DC_FUNCTION(0x1ad810, "ReEntry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTP14CDataAlloc2<1>", void, CSHOT_EFFECT_ReEntry, (Pointer<CShotEffect> self, Pointer<BtShotEffect> shotData, int dataAlloc))
    {
        int chara2 = 0;
        for (;;)
        {
            if (chara2 >= self->partCount)
            {
                self->shotData = shotData;
                return;
            }
            loopTurned();
            CObject_assign(AddressOf(self, charas[chara2]), AddressOf(self, chara));
            self->charas[chara2].bodyRadius = self->chara.bodyRadius;
            self->charas[chara2].shopTalkScale = self->chara.shopTalkScale;
            self->charas[chara2].bodySizeC = self->chara.bodySizeC;
            self->charas[chara2].rootFrame = self->chara.rootFrame;
            self->charas[chara2].partFrame = self->chara.partFrame;
            Float texName1 = asFloat(self->chara.texName1);
            Float texName2 = asFloat(self->chara.texName2);
            Float texName3 = asFloat(self->chara.texName3);
            self->charas[chara2].texName0 = self->chara.texName0;
            self->charas[chara2].texName1 = texName1.bits;
            self->charas[chara2].texName2 = texName2.bits;
            self->charas[chara2].texName3 = texName3.bits;
            self->charas[chara2].infoCopy = self->chara.infoCopy;
            self->charas[chara2].infoSize = self->chara.infoSize;
            copyBlock(AddressOf(self, charas[chara2].texAnime), AddressOf(self, chara.texAnime), 496, 8);
            self->charas[chara2].frameData = self->chara.frameData;
            self->charas[chara2].shadowFrameData = self->chara.shadowFrameData;
            copyBlock(AddressOf(self, charas[chara2].gap2D4[12]), AddressOf(self, chara.gap2D4[12]), 128, 32);
            copyBlock(AddressOf(self, charas[chara2].gap35C[4]), AddressOf(self, chara.gap35C[4]), 128, 32);
            copyBlock(AddressOf(self, charas[chara2].motionKeyStart[0]), AddressOf(self, chara.motionKeyStart[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara2].motionKeyEnd[0]), AddressOf(self, chara.motionKeyEnd[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara2].gap420[0]), AddressOf(self, chara.gap420[0]), 1024, 8);
            copyBlock(AddressOf(self, charas[chara2].gap420[1024]), AddressOf(self, chara.gap420[1024]), 1024, 8);
            copyBlock(AddressOf(self, charas[chara2].motionTypes[0]), AddressOf(self, chara.motionTypes[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara2].shadowMotionTypes[0]), AddressOf(self, chara.shadowMotionTypes[0]), 32, 8);
            self->charas[chara2].motionOverride = self->chara.motionOverride;
            self->charas[chara2].motionFlags = self->chara.motionFlags;
            self->charas[chara2].motionNo = self->chara.motionNo;
            self->charas[chara2].wordC6C = self->chara.wordC6C;
            self->charas[chara2].motionState = self->chara.motionState;
            self->charas[chara2].cloths = self->chara.cloths;
            copyBlock(AddressOf(self, charas[chara2].clothSlots[0]), AddressOf(self, chara.clothSlots[0]), 32, 8);
            self->charas[chara2].clothWind = self->chara.clothWind;
            self->charas[chara2].lightDim = self->chara.lightDim;
            self->charas[chara2].tintTarget = self->chara.tintTarget;
            copyBlock(AddressOf(self, charas[chara2].tintColors[0]), AddressOf(self, chara.tintColors[0]), 32, 8);
            Float tint = self->chara.tint[1];
            Float tint2 = self->chara.tint[2];
            Float tint3 = self->chara.tint[3];
            self->charas[chara2].tint[0] = self->chara.tint[0];
            self->charas[chara2].tint[1] = tint;
            self->charas[chara2].tint[2] = tint2;
            self->charas[chara2].tint[3] = tint3;
            Float ambientAddG = self->chara.ambientAddG;
            Float ambientAddB = self->chara.ambientAddB;
            Float ambientAlpha = self->chara.ambientAlpha;
            self->charas[chara2].ambientAddR = self->chara.ambientAddR;
            self->charas[chara2].ambientAddG = ambientAddG;
            self->charas[chara2].ambientAddB = ambientAddB;
            self->charas[chara2].ambientAlpha = ambientAlpha;
            Float wordCF4 = asFloat(self->chara.wordCF4);
            Float wordCF8 = asFloat(self->chara.wordCF8);
            Float lightScaleMin = self->chara.lightScaleMin;
            self->charas[chara2].lightScale = self->chara.lightScale;
            self->charas[chara2].wordCF4 = wordCF4.bits;
            self->charas[chara2].wordCF8 = wordCF8.bits;
            self->charas[chara2].lightScaleMin = lightScaleMin;
            copyBlock(AddressOf(self, charas[chara2].pointLights[0]), AddressOf(self, chara.pointLights[0]), 96, 8);
            copyBlock(AddressOf(self, charas[chara2].footSounds[0]), AddressOf(self, chara.footSounds[0]), 120, 8);
            self->charas[chara2].footSoundId = self->chara.footSoundId;
            self->charas[chara2].footSoundOn = self->chara.footSoundOn;
            self->charas[chara2].footSoundWait = self->chara.footSoundWait;
            self->charas[chara2].eventsOn = self->chara.eventsOn;
            copyBlock(AddressOf(self, charas[chara2].events[0]), AddressOf(self, chara.events[0]), 640, 8);
            copyBlock(AddressOf(self, charas[chara2].slots1068[0]), AddressOf(self, chara.slots1068[0]), 320, 8);
            self->charas[chara2].motionTypes[0] = AddressOf(self, charas[chara2].gap2D4[12]).as<MotionSlot>();
            self->charas[chara2].rootFrame = CopyFrameVu1(self->chara.rootFrame, dataAlloc);
            chara2++;
        }
    }

    // CSHOT_EFFECT_PACK::Entry(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls
    // CSHOT_EFFECT::Entry.
    // It waits (the loading screen): DC_WAITS.
    DC_FUNCTION(0x1ae4c0, "Entry__17CSHOT_EFFECT_PACKFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", int, CSHOT_EFFECT_PACK_Entry, (Pointer<CShotEffectPack> self, Pointer<BtShotEffect> shotData, Pointer<int> readBuffer, int textureGroup, int dataAlloc, int partCount))
    {
        for (int effect = 0; turn(effect < 5); effect++)
        {
            if (self->effects[effect].shotData.address == shotData.address)
                return effect;
        }
        for (int i = 0; turn(i < 5); i++)
        {
            if (CSHOT_EFFECT_Entry(AddressOf(self, effects[i]), shotData, readBuffer, textureGroup, dataAlloc, partCount))
                return i;
        }
        return -1;
    }
    DC_WAITS(0x1ae4c0);
}
