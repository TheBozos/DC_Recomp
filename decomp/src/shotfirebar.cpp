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
            if (self->state[i] != -1 && !self->state[i])
            {
                self->fade[i] -= 4.0f;
                self->turn[i] += 0.06f;
                if (!w.fireBarFrame)
                {
                    CCollisionData_Set(w.dunCollision, AddressOf(self, pos[i]), self->hitSize[i], 2, 4.0f, 1.0f, 2, 2, 0, 0);
                    Pointer<CCollisionData> dunCollision = w.dunCollision;
                    dunCollision->entries[dunCollision->lastSet].tagKind = 5;
                    dunCollision->entries[dunCollision->lastSet].tagId = 6;
                    w.dunCollision->entries[w.dunCollision->lastSet].weaponStatus = w.nowWeaponHave->statusFlags;
                    w.dunCollision->entries[w.dunCollision->lastSet].weapon = int(AddressOf(w.nowWeaponHave, vsValues[0]).address);
                    dunCollision = w.dunCollision;
                    int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
                    dunCollision->entries[dunCollision->lastSet].attribute = weaponElementAttr;
                }
                for (uint32_t axis = 0; axis < 12; axis += 4)
                    *Pointer<uint32_t>(i * 16 + self.address + axis) = (asFloat(*Pointer<uint32_t>(i * 16 + self.address + axis)) + asFloat(*Pointer<uint32_t>(i * 16 + self.address + 1024 + axis))).bits;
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
                    int shotBase = self.address + i * 16;
                    int pos = shotBase + 64;
                    if (!checkCollision(vector, pos, shotBase + 448, 2, 2.0f))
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
                        dunCollision = w.dunCollision;
                        int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
                        dunCollision->entries[dunCollision->lastSet].attribute = weaponElementAttr;
                        w.dunCollision->entries[w.dunCollision->lastSet].weaponStatus = w.nowWeaponHave->statusFlags;
                        w.dunCollision->entries[w.dunCollision->lastSet].weapon = AddressOf(w.nowWeaponHave, vsValues[0]).address;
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
        Pointer<FVector> position(frame + 0x120);
        Pointer<FVector> position2(frame + 0x130);
        Pointer<FVector> direction(frame + 0x140);
        Pointer<FVector> direction2(frame + 0x150);
        Pointer<FVector> direction3(frame + 0x160);
        World &w = world();
        for (int step = 0; turn(step < 8); step++)
        {
            if (self->partOn[step])
            {
                int steps = self->steps[step];
                Float motionFrame = self->charas[step].motion.state.time;
                Float endFrame = Float(self->charas[step].motion.motionInfo[self->shotData->motions[steps]].endFrame);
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
                            continue;
                        }
                        self->charas[step].motion.state.time = Float(self->charas[step].motion.motionInfo[motions].startFrame);
                        self->charas[step].motionNo = self->shotData->motions[self->steps[step]];
                        self->charas[step].motionFlags = 4;
                        self->charas[step].motionOverride = -1.0f;
                    }
                    self->charas[step].vtable->getPositionPtr(AddressOf(self, charas[step]), position);
                    self->charas[step].vtable->getPositionPtr(AddressOf(self, charas[step]), pos);
                    uint32_t checkCollision2 = 0;
                    steps = self->steps[step];
                    if (steps < 2)
                    {
                        checkCollision2 = checkCollision(pos, position, AddressOf(self, partVecs[step]), self->shotData->targetMask, self->shotData->radii[steps]);
                    }
                    if (self->lifeTimes[step] > 0)
                        self->lifeTimes[step]--;
                    Pointer<BtShotEffect> shotData = self->shotData;
                    Float radii = shotData->radii[self->steps[step]];
                    if (radii > 0.0f && self->lifeTimes[step])
                    {
                        int waitMark = self->waitMarks[step];
                        if (waitMark > 0)
                            self->waitMarks[step] = waitMark - 1;
                        else
                        {
                            int entry = CCollisionData_Set(w.dunCollision, pos, self->damages[step], 2, radii, 1.0f, shotData->targetMask, shotData->hitKind, shotData->attribute, 0);
                            if (entry != -1)
                            {
                                int setArg = self->setArg2[step];
                                Pointer<CCollisionData> dunCollision = w.dunCollision;
                                dunCollision->entries[dunCollision->lastSet].tagKind = self->userIds[step];
                                dunCollision->entries[dunCollision->lastSet].tagId = setArg;
                                w.dunCollision->entries[w.dunCollision->lastSet].weaponStatus = self->wepStatus[step];
                                w.dunCollision->entries[w.dunCollision->lastSet].weapon = self->vsMonsters[step].address;
                                w.dunCollision->entries[w.dunCollision->lastSet].ownerUnit = self->userIds2[step];
                                w.dunCollision->entries[w.dunCollision->lastSet].onlyModelKind = self->enemyAttrs[step];
                                if (self->shotData->hitKind == 3)
                                {
                                    self->partVecs[step].w = 1.0f;
                                    if (self->shotData->speeds[self->steps[step]] <= 0.0f)
                                    {
                                        sceVu0CopyVector(position2, AddressOf(CharaMain, position));
                                        *direction = {position2->x - position->x, 0.0f, position2->z - position->z, 1.0f};
                                        sceVu0Normalize(direction, direction);
                                        uint32_t dunCollision2 = w.dunCollision.address;
                                        sceVu0Normalize(direction2, direction);
                                        radii = 1.0f;
                                        sceVu0ScaleVectorXYZ(dunCollision2 + entry * 160 + 32, direction2, 1.0f);
                                    }
                                    else
                                    {
                                        uint32_t dunCollision2 = w.dunCollision.address;
                                        sceVu0Normalize(direction3, AddressOf(self, partVecs[step]));
                                        radii = 1.0f;
                                        sceVu0ScaleVectorXYZ(dunCollision2 + entry * 160 + 32, direction3, 1.0f);
                                    }
                                }
                                self->waitMarks[step] = uint8_t(self->waits[step]);
                            }
                        }
                    }
                    if (checkCollision2)
                    {
                        if (self->steps[step] == 1)
                        {
                            self->steps[step]++;
                            int motions = self->shotData->motions[self->steps[step]];
                            if (motions == -1)
                            {
                                self->partOn[step] = 0;
                                if (self->shotData->endAction != 100)
                                    continue;
                                SetBombEffect(pos, self->shotData->targetMask, self->shotData->bombDamage, self->shotData->bombScale);
                                continue;
                            }
                            if (motions != -1)
                            {
                                self->charas[step].motion.state.time = Float(self->charas[step].motion.motionInfo[motions].startFrame);
                                self->charas[step].motionNo = self->shotData->motions[self->steps[step]];
                                self->charas[step].motionFlags = 6;
                                self->charas[step].motionOverride = -1.0f;
                                Pointer<FVector> direction4 = AddressOf(self, partVecs[step]);
                                sceVu0Normalize(direction4, direction4);
                                sceVu0ScaleVectorXYZ(direction4, direction4, self->shotData->speeds[self->steps[step]]);
                                int sounds = self->shotData->sounds[self->steps[step]];
                                if (sounds != -1 && !self->noSound[step])
                                    SndSePlay(sounds, -1, 0);
                            }
                        }
                    }
                    else
                    {
                        position->x += self->partVecs[step].x;
                        position->y += self->partVecs[step].y;
                        position->z += self->partVecs[step].z;
                        self->charas[step].vtable->setPositionPtr(AddressOf(self, charas[step]), position);
                        if (self->steps[step] == 1)
                        {
                            if (self->recWord38[step] != -1)
                            {
                                self->recWord38[step]--;
                                if (self->recWord38[step] == 0xffffffff)
                                {
                                    self->steps[step] += 2;
                                    int motions = self->shotData->motions[self->steps[step]];
                                    if (motions == -1)
                                    {
                                        self->partOn[step] = 0;
                                        if (self->shotData->endAction != 100)
                                            continue;
                                        SetBombEffect(pos, self->shotData->targetMask, self->shotData->bombDamage, self->shotData->bombScale);
                                        continue;
                                    }
                                    if (self->steps[step] != -1)
                                    {
                                        self->charas[step].motion.state.time = Float(self->charas[step].motion.motionInfo[motions].startFrame);
                                        self->charas[step].motionNo = self->shotData->motions[self->steps[step]];
                                        self->charas[step].motionFlags = 6;
                                        self->charas[step].motionOverride = -1.0f;
                                        Pointer<FVector> direction4 = AddressOf(self, partVecs[step]);
                                        sceVu0Normalize(direction4, direction4);
                                        sceVu0ScaleVectorXYZ(direction4, direction4, self->shotData->speeds[self->steps[step]]);
                                        int sounds = self->shotData->sounds[self->steps[step]];
                                        if (sounds != -1 && !self->noSound[step])
                                            SndSePlay(sounds, -1, 0);
                                    }
                                }
                            }
                        }
                    }
                    steps = self->steps[step];
                    if (steps == 2 || steps == 3)
                    {
                        motionFrame = self->charas[step].motion.state.time;
                        if (motionFrame >= endFrame - 1.0f && motionFrame < endFrame)
                        {
                            self->partOn[step] = 0;
                            if (self->shotData->endAction == 100)
                                SetBombEffect(pos, self->shotData->targetMask, self->shotData->bombDamage, self->shotData->bombScale);
                        }
                    }
                }
            }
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
                        w.dunCollision->entries[w.dunCollision->lastSet].weapon = AddressOf(w.nowWeaponHave, vsValues[0]).address;
                        w.dunCollision->entries[w.dunCollision->lastSet].weaponStatus = w.nowWeaponHave->statusFlags;
                        dunCollision = w.dunCollision;
                        dunCollision->entries[dunCollision->lastSet].tagKind = 5;
                        dunCollision->entries[dunCollision->lastSet].tagId = 6;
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
    DC_FUNCTION(0x1ab740, "checkCollision__FPfPfPfif", int, checkCollision, (Pointer<Float> hitPoint, Pointer<FVector> vector, Pointer<Float> ray, int targetMask, Float radii))
    {
        Frame<0x100> frame;
        Pointer<ShotCheckCollisionFrame> shotCheckCollisionFrame(frame + 0x0);
        Pointer<FVector> q(frame + 0xc0);
        Pointer<FVector> position(frame + 0xd0);
        Pointer<Float> values(frame + 0xe0);
        World &w = world();
        w.workBuffer->used = 0;
        Pointer<CollisionPoly> n1_Alloc(CDataAlloc2_1_Alloc(w.workBuffer, 1280));
        int polyCount = setCollisionData(w.nowDngMap, n1_Alloc, vector, 20.0f, 1.5f);
        if (polyCount >= 256)
            printf("err %d\n", polyCount);
        q->x = vector->x + *ray;
        q->y = vector->y + ray[1];
        q->z = vector->z + ray[2];
        if (targetMask != 2)
        {
            sceVu0CopyVector(position, AddressOf(CharaMain, position));
            uint64_t heights = charaHitHeights().heights45;
            setAll(values, {16.0f, 14.0f, 16.0f, 16.0f});
            *Pointer<uint64_t>(values.address + 16) = heights;
            position->y += values[w.dunStatus->chara];
            if (DistVector2(position, q) <= 6.0f + radii)
            {
                sceVu0CopyVector(hitPoint, position);
                return 2;
            }
        }
        if (targetMask != 1)
        {
            for (int slot = 0; turn(slot < 16); slot++)
            {
                if (w.nowMonstorUnit->slots[slot].state != -1)
                {
                    if (slot >= 0 && slot < 17)
                        shotCheckCollisionFrame->mimicState = w.nowMonstorUnit->slots[slot].mimicState;
                    if (shotCheckCollisionFrame->mimicState)
                    {
                        for (int area = 0; turn(area < 16); area++)
                        {
                            if (w.nowMonstorUnit->work[slot].used[area])
                            {
                                Float distance = DistVector2(AddressOf(w.nowMonstorUnit, work[slot].pos[area]), vector);
                                if (distance <= radii + w.nowMonstorUnit->work[slot].radius[area])
                                {
                                    sceVu0CopyVector(hitPoint, AddressOf(w.nowMonstorUnit, work[slot].pos[area]));
                                    return 3;
                                }
                            }
                        }
                    }
                }
            }
        }
        int hit = CheckHit(n1_Alloc, polyCount, vector, q, hitPoint, 1, 4);
        if (hit < 0)
        {
            sceVu0CopyVector(hitPoint, vector);
            return 0;
        }
        int attr = int16_t(uint16_t(n1_Alloc[hit].attr40));
        if (attr > 0 && attr < 13)
        {
            if (w.nowDranMapField->pieceStates[attr - 1] >= 2)
                w.nowDranMapField->pieceStates[attr - 1] = w.nowDranMapField->pieceStates[attr - 1] - 1;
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
                int weaponNo = world().nowWeaponHave->weaponId - 300;
                if (weaponNo <= 0)
                    weaponNo = 0;
                int i2 = weaponNo & 3;
                if (weaponNo < 0 && i2)
                    i2 -= 4;
                set3DCellModel2(AddressOf(self, pos[i]), "basefx01", self->scale[i], i2 << 5, (weaponNo >> 2) << 5, 32, 32, 128);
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
                    if (self->shotData->motions[self->steps[step]] != -1)
                    {
                        self->charas[step].motion.state.time = Float(self->charas[step].motion.motionInfo[self->shotData->motions[self->steps[step]]].startFrame);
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
        if (self->lastPart == -1)
            return;
        self->loops[self->lastPart] = loops;
    }

    // CSHOT_EFFECT::Set(float *, float *, int, int, int, CFrame *, int): it calls printf, sceVu0SubVector,
    // sceVu0Normalize, LookAtMatrixZ, CFrame::SetTransMatrix, CFrame::DeleteReference, CFrame::SetReference,
    // sceVu0ScaleVectorXYZ.
    DC_FUNCTION(0x1add60, "Set__12CSHOT_EFFECTFPfPfiiiP6CFramei", int, CSHOT_EFFECT_Set, (Pointer<CShotEffect> self, Pointer<Float> out, Pointer<Float> out2, int userIds, int element, int power, Pointer<CFrame> parent, int steps))
    {
        Frame<0xf0> frame;
        Pointer<FMatrix> transform(frame + 0xb0);
        int chara = -1;
        self->lastPart = -1;
        Pointer<BtShotEffect> shotData = self->shotData;
        if (!shotData)
            return printf("******** shot err ***********\n", shotData, out2, userIds, element, power, parent, steps);
        for (int partCount = 0; turn(partCount < self->partCount); partCount++)
        {
            if (!self->partOn[partCount])
            {
                chara = partCount;
                break;
            }
        }
        if (chara == -1)
            return 0;
        int steps2 = 0;
        if (shotData->motions[0] == -1)
            steps2 = 1;
        self->steps[chara] = steps2;
        if (steps != -1)
            self->steps[chara] = steps;
        if (!self->shotData->fixed)
        {
            out[3] = 1.0f;
            out2[3] = 1.0f;
            Pointer<FVector> delta = AddressOf(self, partVecs[chara]);
            sceVu0SubVector(delta, out2, out);
            sceVu0Normalize(delta, delta);
            if (!parent)
            {
                if (self->shotData->faceShot)
                {
                    LookAtMatrixZ(transform, delta);
                    CFrame_SetTransMatrix(self->charas[chara].rootFrame, transform);
                }
                CFrame_DeleteReference(self->charas[chara].rootFrame);
            }
            else
            {
                CFrame_SetReference(self->charas[chara].rootFrame, parent);
                self->charas[chara].vtable->setPositionXyz(AddressOf(self, charas[chara]), 0.0f, 0.0f, 0.0f);
                self->charas[chara].vtable->setRotationXyz(AddressOf(self, charas[chara]), 0.0f, -1.5707964f, 0.0f);
            }
            sceVu0ScaleVectorXYZ(delta, delta, self->shotData->speeds[self->steps[chara]]);
        }
        if (!self->steps[chara])
        {
            self->charas[chara].motionNo = self->shotData->motions[0];
            self->charas[chara].motionFlags = 6;
            self->charas[chara].motionOverride = -1.0f;
            self->charas[chara].motion.state.time = Float(self->charas[chara].motion.motionInfo[self->shotData->motions[0]].startFrame);
        }
        else
        {
            self->charas[chara].motionNo = self->shotData->motions[1];
            self->charas[chara].motionFlags = 4;
            self->charas[chara].motionOverride = -1.0f;
            self->charas[chara].motion.state.time = Float(self->charas[chara].motion.motionInfo[self->shotData->motions[1]].startFrame);
        }
        if (!parent)
            self->charas[chara].vtable->setPositionPtr(AddressOf(self, charas[chara]), out);
        self->damages[chara] = self->shotData->damage;
        self->recWord38[chara] = self->shotData->word38;
        self->partOn[chara] = 1;
        self->userIds[chara] = userIds;
        self->setArg2[chara] = element;
        self->wepStatus[chara] = 1;
        self->setArg3[chara] = power;
        self->loops[chara] = -1;
        self->randomRates[chara] = -1.0f;
        self->lifeTimes[chara] = -1;
        self->wordA148 = 0;
        self->lastPart = chara;
        self->userIds2[chara] = -1;
        self->enemyAttrs[chara] = -1;
        self->noSound[chara] = 0;
        self->waits[chara] = 0;
        self->waitMarks[chara] = 0;
        return chara;
    }

    // CSHOT_EFFECT::SetWait(int): a leaf (no calls).
    DC_FUNCTION(0x1ae1c0, "SetWait__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetWait, (Pointer<CShotEffect> self, int waits))
    {
        if (self->lastPart == -1)
            return;
        self->waits[self->lastPart] = waits;
        self->waitMarks[self->lastPart] = 0;
    }

    // CSHOT_EFFECT::SetNoSound(): a leaf (no calls).
    DC_FUNCTION(0x1ae210, "SetNoSound__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_SetNoSound, (Pointer<CShotEffect> self))
    {
        if (self->lastPart == -1)
            return;
        self->noSound[self->lastPart] = 1;
    }

    // CSHOT_EFFECT::SetRandomRate(float): a leaf (no calls).
    DC_FUNCTION(0x1ae250, "SetRandomRate__12CSHOT_EFFECTFf", void, CSHOT_EFFECT_SetRandomRate, (Pointer<CShotEffect> self, Float randomRates))
    {
        if (self->lastPart == -1)
            return;
        self->randomRates[self->lastPart] = randomRates;
    }

    // CSHOT_EFFECT::SetLifeTime(int): a leaf (no calls).
    DC_FUNCTION(0x1ae290, "SetLifeTime__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetLifeTime, (Pointer<CShotEffect> self, int lifeTimes))
    {
        if (self->lastPart == -1)
            return;
        self->lifeTimes[self->lastPart] = lifeTimes;
    }

    // CSHOT_EFFECT::SetEnemyAttr(int): a leaf (no calls).
    DC_FUNCTION(0x1ae2d0, "SetEnemyAttr__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetEnemyAttr, (Pointer<CShotEffect> self, int enemyAttrs))
    {
        if (self->lastPart == -1)
            return;
        self->enemyAttrs[self->lastPart] = enemyAttrs;
    }

    // CSHOT_EFFECT::SetDmg(int): a leaf (no calls).
    DC_FUNCTION(0x1ae310, "SetDmg__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetDmg, (Pointer<CShotEffect> self, int damages))
    {
        if (self->lastPart == -1)
            return;
        self->damages[self->lastPart] = damages;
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
        if (self->lastPart == -1)
            return;
        self->wepStatus[self->lastPart] = wepStatus;
    }

    // CSHOT_EFFECT::SetVsMonster(char *): a leaf (no calls).
    DC_FUNCTION(0x1ae3c0, "SetVsMonster__12CSHOT_EFFECTFPc", void, CSHOT_EFFECT_SetVsMonster, (Pointer<CShotEffect> self, Pointer<char> vsMonsters))
    {
        if (self->lastPart == -1)
            return;
        self->vsMonsters[self->lastPart] = vsMonsters;
    }

    // CSHOT_EFFECT::SetUserID2(int): a leaf (no calls).
    DC_FUNCTION(0x1ae400, "SetUserID2__12CSHOT_EFFECTFi", void, CSHOT_EFFECT_SetUserID2, (Pointer<CShotEffect> self, int userIds2))
    {
        if (self->lastPart == -1)
            return;
        self->userIds2[self->lastPart] = userIds2;
    }

    // CSHOT_EFFECT::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x1ae440, "Initialize__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_Initialize, (Pointer<CShotEffect> self))
    {
        self->shotData = nullptr;
        for (int i = 0; turn(i < 8); i++)
        {
            self->partOn[i] = 0;
            self->userIds[i] = -1;
            self->setArg2[i] = -1;
            self->partCount = 4;
        }
        self->lastPart = -1;
    }

    // CSHOT_EFFECT_PACK::SetUserID2(int): it calls CSHOT_EFFECT::SetUserID2.
    DC_FUNCTION(0x1ae5c0, "SetUserID2__17CSHOT_EFFECT_PACKFi", void, CSHOT_EFFECT_PACK_SetUserID2, (Pointer<CShotEffectPack> self, int userIds))
    {
        if (self->lastEffect == -1)
            return;
        CSHOT_EFFECT_SetUserID2(AddressOf(self, effects[self->lastEffect]), userIds);
    }

    // CSHOT_EFFECT_PACK::SetDmg(int): it calls CSHOT_EFFECT::SetDmg.
    DC_FUNCTION(0x1ae610, "SetDmg__17CSHOT_EFFECT_PACKFi", void, CSHOT_EFFECT_PACK_SetDmg, (Pointer<CShotEffectPack> self, int damages))
    {
        if (self->lastEffect == -1)
            return;
        CSHOT_EFFECT_SetDmg(AddressOf(self, effects[self->lastEffect]), damages);
    }

    // CSHOT_MACHINGUN::Set(float *, float *, int, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1ae660, "Set__15CSHOT_MACHINGUNFPfPfii", void, CSHOT_MACHINGUN_Set, (Pointer<CShotMachinegun> self, Pointer<Float> position, Pointer<Float> direction, int power, int power2))
    {
        int freeShot = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (!self->age[i])
            {
                freeShot = i;
                break;
            }
        }
        if (freeShot == -1)
            return;
        Pointer<FVector> vector = AddressOf(self, pos[freeShot]);
        sceVu0CopyVector(vector, position);
        sceVu0CopyVector(vector + 16, direction);
        self->power[freeShot] = power;
        self->word240[freeShot] = power2;
        self->age[freeShot] = 1;
    }

    // CHIT_MACHINGUN_EFFECT::Set(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1ae980, "Set__21CHIT_MACHINGUN_EFFECTFPf", void, CHIT_MACHINGUN_EFFECT_Set, (Pointer<int> self, Pointer<Float> pos))
    {
        int freeHit = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (self[i + 64] < 0)
            {
                freeHit = i;
                break;
            }
        }
        if (freeHit == -1)
            return;
        sceVu0CopyVector(self + freeHit * 4, pos);
        self[freeHit + 64] = 17;
    }

    // CHIT_MACHINGUN_EFFECT::Draw(): it calls set3DCellModel.
    DC_FUNCTION(0x1aea20, "Draw__21CHIT_MACHINGUN_EFFECTFv", void, CHIT_MACHINGUN_EFFECT_Draw, (Pointer<int> self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            if (self[i + 64] >= 0)
                set3DCellModel2(self + i * 4, "basefx00", 5.0f, (2 - self[i + 64] / 6) << 4, 112, 16, 16, 128);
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
    DC_FUNCTION(0x1aeb20, "Init__13CSHOT_FIREBARFPfPfii", void, CSHOT_FIREBAR_Init, (Pointer<CSHOT_FIREBAR> self, Pointer<FVector> vector, Pointer<FVector> direction, int power, int hitSize))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector2(frame + 0x70);
        direction->w = 1.0f;
        sceVu0Normalize(direction, direction);
        sceVu0ScaleVectorXYZ(vector2, direction, 2.0f);
        for (int i = 0; turn(i < 24); i++)
        {
            sceVu0CopyVector(AddressOf(self, pos[i + self->firstFlame]), vector);
            Float flameNo = Float(i);
            self->pos[i + self->firstFlame].x = vector->x + vector2->x * flameNo;
            self->pos[i + self->firstFlame].y = vector->y + vector2->y * flameNo;
            self->pos[i + self->firstFlame].z = vector->z + vector2->z * flameNo;
            self->vel[i + self->firstFlame].x = 0.01f * direction->x;
            self->vel[i + self->firstFlame].y = 0.01f * direction->y;
            self->vel[i + self->firstFlame].z = 0.01f * direction->z;
            self->turn[i + self->firstFlame] = 3.0f + 0.3f * flameNo;
            self->fade[i + self->firstFlame] = 180.0f - 8.0f * flameNo;
            self->state[i + self->firstFlame] = 0;
        }
        self->fade[63].bits = power;
        self->hitSize[63] = hitSize;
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
            Float distance = Float(i);
            int firstFlame = self->firstFlame;
            Float spread = 1.0f + 0.5f * distance;
            self->vel[i + firstFlame].x = (vector->x + vector2->x * distance - self->pos[i + firstFlame].x) / spread;
            self->vel[i + self->firstFlame].y = (vector->y + vector2->y * distance - self->pos[i + self->firstFlame].y) / spread;
            self->vel[i + self->firstFlame].z = (vector->z + vector2->z * distance - self->pos[i + self->firstFlame].z) / spread;
            self->state[i + self->firstFlame] = 0;
            distance = 3.0f * Float(rand()) / 2.1474836e+09f;
            self->turn[i + self->firstFlame] = 3.0f + 0.3f * Float(i) + distance;
            self->fade[i + self->firstFlame] = 180.0f - 8.0f * Float(i);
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
        sprintf(file, "dun/effect/%s.chr", shotData, textureGroup, dataAlloc, partCount);
        LoadFile(file, readBuffer, 0);
        wait_now_loading_vsync();
        self->textureGroup = textureGroup;
        sprintf(file, "%s.cfg", shotData);
        self->chara.vtable->initialize(AddressOf(self, chara));
        self->chara.vtable->loadPackData3(AddressOf(self, chara), readBuffer, file, dataAlloc, self->textureGroup, dataAlloc, 1, 16);
        self->partCount = partCount;
        for (int chara = 0; turn(chara < partCount); chara++)
        {
            CObject_assign(AddressOf(self, charas[chara]), AddressOf(self, chara));
            self->charas[chara].bodyRadius = self->chara.bodyRadius;
            self->charas[chara].shopTalkScale = self->chara.shopTalkScale;
            self->charas[chara].bodySizeC = self->chara.bodySizeC;
            self->charas[chara].rootFrame = self->chara.rootFrame;
            self->charas[chara].partFrame = self->chara.partFrame;
            uint32_t texName = self->chara.texNames[1];
            uint32_t texName2 = self->chara.texNames[2];
            uint32_t texName3 = self->chara.texNames[3];
            self->charas[chara].texNames[0] = self->chara.texNames[0];
            self->charas[chara].texNames[1] = texName;
            self->charas[chara].texNames[2] = texName2;
            self->charas[chara].texNames[3] = texName3;
            self->charas[chara].infoCopy = self->chara.infoCopy;
            self->charas[chara].infoSize = self->chara.infoSize;
            copyBlock(AddressOf(self, charas[chara].texAnime), AddressOf(self, chara.texAnime), 496, 8);
            self->charas[chara].frameData = self->chara.frameData;
            self->charas[chara].shadowFrameData = self->chara.shadowFrameData;
            copyBlock(AddressOf(self, charas[chara].motion), AddressOf(self, chara.motion), 128, 32);
            copyBlock(AddressOf(self, charas[chara].shadowMotion), AddressOf(self, chara.shadowMotion), 128, 32);
            copyBlock(AddressOf(self, charas[chara].motionKeyStart[0]), AddressOf(self, chara.motionKeyStart[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara].motionKeyEnd[0]), AddressOf(self, chara.motionKeyEnd[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara].motions), AddressOf(self, chara.motions), 1024, 8);
            copyBlock(AddressOf(self, charas[chara].shadowMotions), AddressOf(self, chara.shadowMotions), 1024, 8);
            copyBlock(AddressOf(self, charas[chara].motionTypes[0]), AddressOf(self, chara.motionTypes[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara].shadowMotionTypes[0]), AddressOf(self, chara.shadowMotionTypes[0]), 32, 8);
            self->charas[chara].motionOverride = self->chara.motionOverride;
            self->charas[chara].motionFlags = self->chara.motionFlags;
            self->charas[chara].motionNo = self->chara.motionNo;
            self->charas[chara].wordC6C = self->chara.wordC6C;
            self->charas[chara].motionState = self->chara.motionState;
            self->charas[chara].cloths = self->chara.cloths;
            copyBlock(AddressOf(self, charas[chara].clothSlots[0]), AddressOf(self, chara.clothSlots[0]), 32, 8);
            self->charas[chara].clothWind = self->chara.clothWind;
            self->charas[chara].lightDim = self->chara.lightDim;
            self->charas[chara].tintTarget = self->chara.tintTarget;
            copyBlock(AddressOf(self, charas[chara].tintColors[0]), AddressOf(self, chara.tintColors[0]), 32, 8);
            Float tint = self->chara.tint[1];
            Float tint2 = self->chara.tint[2];
            Float tint3 = self->chara.tint[3];
            self->charas[chara].tint[0] = self->chara.tint[0];
            self->charas[chara].tint[1] = tint;
            self->charas[chara].tint[2] = tint2;
            self->charas[chara].tint[3] = tint3;
            Float ambientAddG = self->chara.ambientAddG;
            Float ambientAddB = self->chara.ambientAddB;
            Float ambientAlpha = self->chara.ambientAlpha;
            self->charas[chara].ambientAddR = self->chara.ambientAddR;
            self->charas[chara].ambientAddG = ambientAddG;
            self->charas[chara].ambientAddB = ambientAddB;
            self->charas[chara].ambientAlpha = ambientAlpha;
            uint32_t wordCF = self->chara.wordCF4;
            uint32_t wordCF2 = self->chara.wordCF8;
            Float lightScaleMin = self->chara.lightScaleMin;
            self->charas[chara].lightScale = self->chara.lightScale;
            self->charas[chara].wordCF4 = wordCF;
            self->charas[chara].wordCF8 = wordCF2;
            self->charas[chara].lightScaleMin = lightScaleMin;
            copyBlock(AddressOf(self, charas[chara].pointLights[0]), AddressOf(self, chara.pointLights[0]), 96, 8);
            copyBlock(AddressOf(self, charas[chara].footSounds[0]), AddressOf(self, chara.footSounds[0]), 120, 8);
            self->charas[chara].footSoundId = self->chara.footSoundId;
            self->charas[chara].footSoundOn = self->chara.footSoundOn;
            self->charas[chara].footSoundWait = self->chara.footSoundWait;
            self->charas[chara].eventsOn = self->chara.eventsOn;
            copyBlock(AddressOf(self, charas[chara].events[0]), AddressOf(self, chara.events[0]), 640, 8);
            copyBlock(AddressOf(self, charas[chara].slots1068[0]), AddressOf(self, chara.slots1068[0]), 320, 8);
            self->charas[chara].motionTypes[0] = AddressOf(self, charas[chara].motion);
            self->charas[chara].rootFrame = CopyFrameVu1(self->chara.rootFrame, dataAlloc);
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
        sprintf(text, "%s.cfg", shotData, textureGroup, dataAlloc, partCount);
        self->textureGroup = textureGroup;
        self->chara.vtable->initialize(AddressOf(self, chara));
        self->chara.vtable->loadPackData3(AddressOf(self, chara), dunCharaShotData, text, dataAlloc, textureGroup, dataAlloc, 1, 16);
        self->partCount = partCount;
        for (int chara = 0; turn(chara < partCount); chara++)
        {
            CObject_assign(AddressOf(self, charas[chara]), AddressOf(self, chara));
            self->charas[chara].bodyRadius = self->chara.bodyRadius;
            self->charas[chara].shopTalkScale = self->chara.shopTalkScale;
            self->charas[chara].bodySizeC = self->chara.bodySizeC;
            self->charas[chara].rootFrame = self->chara.rootFrame;
            self->charas[chara].partFrame = self->chara.partFrame;
            uint32_t texName = self->chara.texNames[1];
            uint32_t texName2 = self->chara.texNames[2];
            uint32_t texName3 = self->chara.texNames[3];
            self->charas[chara].texNames[0] = self->chara.texNames[0];
            self->charas[chara].texNames[1] = texName;
            self->charas[chara].texNames[2] = texName2;
            self->charas[chara].texNames[3] = texName3;
            self->charas[chara].infoCopy = self->chara.infoCopy;
            self->charas[chara].infoSize = self->chara.infoSize;
            copyBlock(AddressOf(self, charas[chara].texAnime), AddressOf(self, chara.texAnime), 496, 8);
            self->charas[chara].frameData = self->chara.frameData;
            self->charas[chara].shadowFrameData = self->chara.shadowFrameData;
            copyBlock(AddressOf(self, charas[chara].motion), AddressOf(self, chara.motion), 128, 32);
            copyBlock(AddressOf(self, charas[chara].shadowMotion), AddressOf(self, chara.shadowMotion), 128, 32);
            copyBlock(AddressOf(self, charas[chara].motionKeyStart[0]), AddressOf(self, chara.motionKeyStart[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara].motionKeyEnd[0]), AddressOf(self, chara.motionKeyEnd[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara].motions), AddressOf(self, chara.motions), 1024, 8);
            copyBlock(AddressOf(self, charas[chara].shadowMotions), AddressOf(self, chara.shadowMotions), 1024, 8);
            copyBlock(AddressOf(self, charas[chara].motionTypes[0]), AddressOf(self, chara.motionTypes[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara].shadowMotionTypes[0]), AddressOf(self, chara.shadowMotionTypes[0]), 32, 8);
            self->charas[chara].motionOverride = self->chara.motionOverride;
            self->charas[chara].motionFlags = self->chara.motionFlags;
            self->charas[chara].motionNo = self->chara.motionNo;
            self->charas[chara].wordC6C = self->chara.wordC6C;
            self->charas[chara].motionState = self->chara.motionState;
            self->charas[chara].cloths = self->chara.cloths;
            copyBlock(AddressOf(self, charas[chara].clothSlots[0]), AddressOf(self, chara.clothSlots[0]), 32, 8);
            self->charas[chara].clothWind = self->chara.clothWind;
            self->charas[chara].lightDim = self->chara.lightDim;
            self->charas[chara].tintTarget = self->chara.tintTarget;
            copyBlock(AddressOf(self, charas[chara].tintColors[0]), AddressOf(self, chara.tintColors[0]), 32, 8);
            Float tint = self->chara.tint[1];
            Float tint2 = self->chara.tint[2];
            Float tint3 = self->chara.tint[3];
            self->charas[chara].tint[0] = self->chara.tint[0];
            self->charas[chara].tint[1] = tint;
            self->charas[chara].tint[2] = tint2;
            self->charas[chara].tint[3] = tint3;
            Float ambientAddG = self->chara.ambientAddG;
            Float ambientAddB = self->chara.ambientAddB;
            Float ambientAlpha = self->chara.ambientAlpha;
            self->charas[chara].ambientAddR = self->chara.ambientAddR;
            self->charas[chara].ambientAddG = ambientAddG;
            self->charas[chara].ambientAddB = ambientAddB;
            self->charas[chara].ambientAlpha = ambientAlpha;
            uint32_t wordCF = self->chara.wordCF4;
            uint32_t wordCF2 = self->chara.wordCF8;
            Float lightScaleMin = self->chara.lightScaleMin;
            self->charas[chara].lightScale = self->chara.lightScale;
            self->charas[chara].wordCF4 = wordCF;
            self->charas[chara].wordCF8 = wordCF2;
            self->charas[chara].lightScaleMin = lightScaleMin;
            copyBlock(AddressOf(self, charas[chara].pointLights[0]), AddressOf(self, chara.pointLights[0]), 96, 8);
            copyBlock(AddressOf(self, charas[chara].footSounds[0]), AddressOf(self, chara.footSounds[0]), 120, 8);
            self->charas[chara].footSoundId = self->chara.footSoundId;
            self->charas[chara].footSoundOn = self->chara.footSoundOn;
            self->charas[chara].footSoundWait = self->chara.footSoundWait;
            self->charas[chara].eventsOn = self->chara.eventsOn;
            copyBlock(AddressOf(self, charas[chara].events[0]), AddressOf(self, chara.events[0]), 640, 8);
            copyBlock(AddressOf(self, charas[chara].slots1068[0]), AddressOf(self, chara.slots1068[0]), 320, 8);
            self->charas[chara].motionTypes[0] = AddressOf(self, charas[chara].motion);
            self->charas[chara].rootFrame = CopyFrameVu1(self->chara.rootFrame, dataAlloc);
        }
        self->shotData = shotData;
        if (self->shotData)
            return 1;
        return 0;
    }

    // CSHOT_EFFECT::ReEntry(BT_SHOT_EFFECT *, CDataAlloc2<1> *): it calls CObject::__as, CopyFrameVu1.
    DC_FUNCTION(0x1ad810, "ReEntry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTP14CDataAlloc2<1>", void, CSHOT_EFFECT_ReEntry, (Pointer<CShotEffect> self, Pointer<BtShotEffect> shotData, int dataAlloc))
    {
        for (int chara = 0; turn(chara < self->partCount); chara++)
        {
            CObject_assign(AddressOf(self, charas[chara]), AddressOf(self, chara));
            self->charas[chara].bodyRadius = self->chara.bodyRadius;
            self->charas[chara].shopTalkScale = self->chara.shopTalkScale;
            self->charas[chara].bodySizeC = self->chara.bodySizeC;
            self->charas[chara].rootFrame = self->chara.rootFrame;
            self->charas[chara].partFrame = self->chara.partFrame;
            uint32_t texName = self->chara.texNames[1];
            uint32_t texName2 = self->chara.texNames[2];
            uint32_t texName3 = self->chara.texNames[3];
            self->charas[chara].texNames[0] = self->chara.texNames[0];
            self->charas[chara].texNames[1] = texName;
            self->charas[chara].texNames[2] = texName2;
            self->charas[chara].texNames[3] = texName3;
            self->charas[chara].infoCopy = self->chara.infoCopy;
            self->charas[chara].infoSize = self->chara.infoSize;
            copyBlock(AddressOf(self, charas[chara].texAnime), AddressOf(self, chara.texAnime), 496, 8);
            self->charas[chara].frameData = self->chara.frameData;
            self->charas[chara].shadowFrameData = self->chara.shadowFrameData;
            copyBlock(AddressOf(self, charas[chara].motion), AddressOf(self, chara.motion), 128, 32);
            copyBlock(AddressOf(self, charas[chara].shadowMotion), AddressOf(self, chara.shadowMotion), 128, 32);
            copyBlock(AddressOf(self, charas[chara].motionKeyStart[0]), AddressOf(self, chara.motionKeyStart[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara].motionKeyEnd[0]), AddressOf(self, chara.motionKeyEnd[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara].motions), AddressOf(self, chara.motions), 1024, 8);
            copyBlock(AddressOf(self, charas[chara].shadowMotions), AddressOf(self, chara.shadowMotions), 1024, 8);
            copyBlock(AddressOf(self, charas[chara].motionTypes[0]), AddressOf(self, chara.motionTypes[0]), 32, 8);
            copyBlock(AddressOf(self, charas[chara].shadowMotionTypes[0]), AddressOf(self, chara.shadowMotionTypes[0]), 32, 8);
            self->charas[chara].motionOverride = self->chara.motionOverride;
            self->charas[chara].motionFlags = self->chara.motionFlags;
            self->charas[chara].motionNo = self->chara.motionNo;
            self->charas[chara].wordC6C = self->chara.wordC6C;
            self->charas[chara].motionState = self->chara.motionState;
            self->charas[chara].cloths = self->chara.cloths;
            copyBlock(AddressOf(self, charas[chara].clothSlots[0]), AddressOf(self, chara.clothSlots[0]), 32, 8);
            self->charas[chara].clothWind = self->chara.clothWind;
            self->charas[chara].lightDim = self->chara.lightDim;
            self->charas[chara].tintTarget = self->chara.tintTarget;
            copyBlock(AddressOf(self, charas[chara].tintColors[0]), AddressOf(self, chara.tintColors[0]), 32, 8);
            Float tint = self->chara.tint[1];
            Float tint2 = self->chara.tint[2];
            Float tint3 = self->chara.tint[3];
            self->charas[chara].tint[0] = self->chara.tint[0];
            self->charas[chara].tint[1] = tint;
            self->charas[chara].tint[2] = tint2;
            self->charas[chara].tint[3] = tint3;
            Float ambientAddG = self->chara.ambientAddG;
            Float ambientAddB = self->chara.ambientAddB;
            Float ambientAlpha = self->chara.ambientAlpha;
            self->charas[chara].ambientAddR = self->chara.ambientAddR;
            self->charas[chara].ambientAddG = ambientAddG;
            self->charas[chara].ambientAddB = ambientAddB;
            self->charas[chara].ambientAlpha = ambientAlpha;
            uint32_t wordCF = self->chara.wordCF4;
            uint32_t wordCF2 = self->chara.wordCF8;
            Float lightScaleMin = self->chara.lightScaleMin;
            self->charas[chara].lightScale = self->chara.lightScale;
            self->charas[chara].wordCF4 = wordCF;
            self->charas[chara].wordCF8 = wordCF2;
            self->charas[chara].lightScaleMin = lightScaleMin;
            copyBlock(AddressOf(self, charas[chara].pointLights[0]), AddressOf(self, chara.pointLights[0]), 96, 8);
            copyBlock(AddressOf(self, charas[chara].footSounds[0]), AddressOf(self, chara.footSounds[0]), 120, 8);
            self->charas[chara].footSoundId = self->chara.footSoundId;
            self->charas[chara].footSoundOn = self->chara.footSoundOn;
            self->charas[chara].footSoundWait = self->chara.footSoundWait;
            self->charas[chara].eventsOn = self->chara.eventsOn;
            copyBlock(AddressOf(self, charas[chara].events[0]), AddressOf(self, chara.events[0]), 640, 8);
            copyBlock(AddressOf(self, charas[chara].slots1068[0]), AddressOf(self, chara.slots1068[0]), 320, 8);
            self->charas[chara].motionTypes[0] = AddressOf(self, charas[chara].motion);
            self->charas[chara].rootFrame = CopyFrameVu1(self->chara.rootFrame, dataAlloc);
        }
        self->shotData = shotData;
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
