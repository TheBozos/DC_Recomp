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
        World &w = world();
        for (int i = 0; turn(i < 12); i++)
        {
            if (self->active[i])
            {
                if (!self->stopped[i])
                {
                    int n = self.address + i * 16;
                    int n2 = n + 64;
                    if (!checkCollision(frame + 0x70, n2, n + 448, 2, 2.0f))
                    {
                        self->pos[i].x += self->vel[i].x;
                        self->pos[i].y += self->vel[i].y;
                        self->pos[i].z += self->vel[i].z;
                    }
                    else
                    {
                        CCollisionData_Set(w.dunCollision, n2, self->power[i], 1, 3.0f, 0.0f, 2, 2, 0, 0);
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
        Pointer<FVector> vector(frame + 0x120);
        Pointer<FVector> vector2(frame + 0x130);
        Pointer<FVector> vector3(frame + 0x140);
        World &w = world();
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->partOn[i])
            {
                int steps = self->steps[i];
                Float motionFrame = self->charas[i].motionFrame;
                Float f2 = Float(self->charas[i].keyData->motions[self->shotData->motions[steps]].endFrame);
                int loops = self->loops[i];
                if (loops != -1)
                {
                    if (steps < loops && motionFrame >= f2 - 1.0f && motionFrame <= f2)
                    {
                        self->steps[i] = steps + 1;
                        self->charas[i].motionNo = self->shotData->motions[self->steps[i]];
                        self->charas[i].motionFlags = 4;
                        self->charas[i].motionOverride = -1.0f;
                    }
                }
                else
                {
                    if (!steps && motionFrame >= f2 - 1.0f && motionFrame <= f2)
                    {
                        self->steps[i] = steps + 1;
                        int motions = self->shotData->motions[self->steps[i]];
                        if (motions == -1)
                        {
                            self->partOn[i] = 0;
                            goto L1;
                        }
                        self->charas[i].motionFrame = Float(self->charas[i].keyData->motions[motions].startFrame);
                        self->charas[i].motionNo = self->shotData->motions[self->steps[i]];
                        self->charas[i].motionFlags = 4;
                        self->charas[i].motionOverride = -1.0f;
                    }
                    callAt<void>(self->charas[i].vtable->getPositionPtr, int(AddressOf(self, charas[i]).address), int(vector.address), int(-1), steps);
                    callAt<void>(self->charas[i].vtable->getPositionPtr, int(AddressOf(self, charas[i]).address), int(frame + 0x110));
                    uint32_t checkCollision2 = 0;
                    int steps2 = self->steps[i];
                    if (steps2 < 2)
                    {
                        Pointer<BtShotEffect> shotData = self->shotData;
                        checkCollision2 = checkCollision(frame + 0x110, vector, AddressOf(self, partVecs[i]), shotData->targetMask, shotData->radii[steps2]);
                    }
                    int lifeTimes = self->lifeTimes[i];
                    if (lifeTimes > 0)
                        self->lifeTimes[i] = lifeTimes - 1;
                    Pointer<BtShotEffect> shotData = self->shotData;
                    Float radii = shotData->radii[self->steps[i]];
                    if (radii > 0.0f && self->lifeTimes[i])
                    {
                        int n = self->waitMarks[i];
                        if (n > 0)
                            self->waitMarks[i] = n - 1;
                        else
                        {
                            int set = CCollisionData_Set(w.dunCollision, frame + 0x110, self->damages[i], 2, radii, 1.0f, shotData->targetMask, shotData->hitKind, shotData->attribute, 0);
                            if (set != -1)
                            {
                                int setArg2 = self->setArg2[i];
                                Pointer<CCollisionData> dunCollision = w.dunCollision;
                                dunCollision->entries[dunCollision->lastSet].tagKind = self->userIds[i];
                                dunCollision->entries[dunCollision->lastSet].tagId = setArg2;
                                Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                                dunCollision2->entries[dunCollision2->lastSet].word6C = self->wepStatus[i];
                                Pointer<CCollisionData> dunCollision3 = w.dunCollision;
                                dunCollision3->entries[dunCollision3->lastSet].word64 = self->vsMonsters[i];
                                Pointer<CCollisionData> dunCollision4 = w.dunCollision;
                                dunCollision4->entries[dunCollision4->lastSet].ownerUnit = self->userIds2[i];
                                Pointer<CCollisionData> dunCollision5 = w.dunCollision;
                                dunCollision5->entries[dunCollision5->lastSet].word68 = self->enemyAttrs[i];
                                if (self->shotData->hitKind == 3)
                                {
                                    self->partVecs[i].w = 1.0f;
                                    if (self->shotData->speeds[self->steps[i]] <= 0.0f)
                                    {
                                        sceVu0CopyVector(vector2.address, 0x1ea1d30);
                                        vector3->x = vector2->x - vector->x;
                                        vector3->y = 0.0f;
                                        vector3->z = vector2->z - vector->z;
                                        vector3->w = 1.0f;
                                        sceVu0Normalize(vector3.address, vector3.address);
                                        uint32_t dunCollision6 = w.dunCollision.address;
                                        sceVu0Normalize(frame + 0x150, vector3.address);
                                        radii = 1.0f;
                                        sceVu0ScaleVectorXYZ(dunCollision6 + set * 160 + 32, frame + 0x150, 1.0f);
                                    }
                                    else
                                    {
                                        uint32_t dunCollision6 = w.dunCollision.address;
                                        sceVu0Normalize(frame + 0x160, int(AddressOf(self, partVecs[i]).address));
                                        radii = 1.0f;
                                        sceVu0ScaleVectorXYZ(dunCollision6 + set * 160 + 32, frame + 0x160, 1.0f);
                                    }
                                }
                                self->waitMarks[i] = uint8_t(Pointer<CShotEffect>(i + self.address)->waits[0]);
                            }
                        }
                    }
                    if (checkCollision2)
                    {
                        int steps3 = self->steps[i];
                        if (steps3 == 1)
                        {
                            self->steps[i] = steps3 + 1;
                            int motions = self->shotData->motions[self->steps[i]];
                            if (motions == -1)
                            {
                                self->partOn[i] = 0;
                                Pointer<BtShotEffect> shotData2 = self->shotData;
                                if (shotData2->endAction != 100)
                                    goto L1;
                                SetBombEffect(frame + 0x110, shotData2->targetMask, shotData2->bombDamage, shotData2->bombScale);
                                goto L1;
                            }
                            if (motions != -1)
                            {
                                self->charas[i].motionFrame = Float(self->charas[i].keyData->motions[motions].startFrame);
                                self->charas[i].motionNo = self->shotData->motions[self->steps[i]];
                                self->charas[i].motionFlags = 6;
                                self->charas[i].motionOverride = -1.0f;
                                int n = int(AddressOf(self, partVecs[i]).address);
                                sceVu0Normalize(n, n);
                                sceVu0ScaleVectorXYZ(n, n, self->shotData->speeds[self->steps[i]]);
                                int sounds = self->shotData->sounds[self->steps[i]];
                                if (sounds != -1 && !Pointer<CShotEffect>(i + self.address)->noSound[0])
                                    SndSePlay(sounds, -1, 0);
                            }
                        }
                    }
                    else
                    {
                        vector->x += self->partVecs[i].x;
                        vector->y += self->partVecs[i].y;
                        vector->z += self->partVecs[i].z;
                        callAt<void>(self->charas[i].vtable->setPositionPtr, int(AddressOf(self, charas[i]).address), int(vector.address), Float(radii));
                        if (self->steps[i] == 1)
                        {
                            int recWord38 = self->recWord38[i];
                            if (recWord38 != -1)
                            {
                                self->recWord38[i] = recWord38 - 1;
                                if (self->recWord38[i] == 0xffffffff)
                                {
                                    self->steps[i] += 2;
                                    int steps3 = self->steps[i];
                                    int motions = self->shotData->motions[steps3];
                                    if (motions == -1)
                                    {
                                        self->partOn[i] = 0;
                                        Pointer<BtShotEffect> shotData2 = self->shotData;
                                        if (shotData2->endAction != 100)
                                            goto L1;
                                        SetBombEffect(frame + 0x110, shotData2->targetMask, shotData2->bombDamage, shotData2->bombScale);
                                        goto L1;
                                    }
                                    if (steps3 != -1)
                                    {
                                        self->charas[i].motionFrame = Float(self->charas[i].keyData->motions[motions].startFrame);
                                        self->charas[i].motionNo = self->shotData->motions[self->steps[i]];
                                        self->charas[i].motionFlags = 6;
                                        self->charas[i].motionOverride = -1.0f;
                                        int n = int(AddressOf(self, partVecs[i]).address);
                                        sceVu0Normalize(n, n);
                                        sceVu0ScaleVectorXYZ(n, n, self->shotData->speeds[self->steps[i]]);
                                        int sounds = self->shotData->sounds[self->steps[i]];
                                        if (sounds != -1 && !Pointer<CShotEffect>(i + self.address)->noSound[0])
                                            SndSePlay(sounds, -1, 0);
                                    }
                                }
                            }
                        }
                    }
                    int steps3 = self->steps[i];
                    if (steps3 == 2 || steps3 == 3)
                    {
                        Float motionFrame2 = self->charas[i].motionFrame;
                        if (motionFrame2 >= f2 - 1.0f && motionFrame2 < f2)
                        {
                            self->partOn[i] = 0;
                            Pointer<BtShotEffect> shotData2 = self->shotData;
                            if (shotData2->endAction == 100)
                                SetBombEffect(frame + 0x110, shotData2->targetMask, shotData2->bombDamage, shotData2->bombScale);
                        }
                    }
                }
            }
        L1:
            ;
        }
    }

    // void CSHOT_MACHINGUN::Step(): the machine gun's shots stepped.
    DC_FUNCTION(0x1ae750, "Step__15CSHOT_MACHINGUNFv", void, CSHOT_MACHINGUN_Step, (Pointer<CShotMachinegun> self))
    {
        World &w = world();
        for (int i = 0; turn(i < 16); i++)
        {
            if (self->age[i] > 0)
            {
                self->age[i]++;
                if (self->age[i] >= 240)
                    self->age[i] = 0;
                else
                {
                    int checkCollision2 = checkCollision(AddressOf(self, pos[i]), AddressOf(self, pos[i]), AddressOf(self, vel[i]), 2, 2.0f);
                    if (checkCollision2 == 1)
                    {
                        CHIT_MACHINGUN_EFFECT_Set(OzumondShotEffect, AddressOf(self, pos[i]));
                        self->age[i] = 0;
                    }
                    if (checkCollision2 == 3)
                    {
                        CCollisionData_Set(w.dunCollision, AddressOf(self, pos[i]), self->power[i], 2, 4.0f, 1.0f, 2, 2, 0, 0);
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
                        self->age[i] = 0;
                    }
                    self->pos[i].x += self->vel[i].x;
                    self->pos[i].y += self->vel[i].y;
                    self->pos[i].z += self->vel[i].z;
                }
            }
        }
    }

    // int checkCollision(float *, float *, float *, int, float): a shot's path checked against the floor's collision.
    DC_FUNCTION(0x1ab740, "checkCollision__FPfPfPfif", int, checkCollision, (int a0, Pointer<FVector> a1, int a2, int a3, Float a4))
    {
        Frame<0x100> frame;
        Pointer<ShotCheckCollisionFrame> shotCheckCollisionFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xd0);
        World &w = world();
        w.workBuffer->used = 0;
        Pointer<CollisionPoly> n1_Alloc(CDataAlloc2_1_Alloc(w.workBuffer, 1280));
        int setCollisionData2 = setCollisionData(w.nowDngMap, n1_Alloc, a1, 20.0f, 1.5f);
        if (setCollisionData2 >= 256)
            printf(int(0x29b4c0 /* "err %d\n" */), setCollisionData2);
        vector->x = a1->x + asFloat(*Pointer<uint32_t>(a2));
        vector->y = a1->y + asFloat(*Pointer<uint32_t>(a2 + 4));
        vector->z = a1->z + asFloat(*Pointer<uint32_t>(a2 + 8));
        if (a3 != 2)
        {
            sceVu0CopyVector(vector2.address, 0x1ea1d30);
            uint64_t heights45 = charaHitHeights().heights45;
            *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x26afe0);
            *Pointer<uint64_t>(frame + 0xe0 + 16) = heights45;
            vector2->y += asFloat(*Pointer<uint32_t>((w.dunStatus->chara << 2) + shotCheckCollisionFrame.address + 224));
            if (DistVector2(vector2, vector) <= 6.0f + a4)
            {
                sceVu0CopyVector(a0, vector2.address);
                return 2;
            }
        }
        if (a3 != 1)
        {
            for (int i = 0; turn(i < 16); i++)
            {
                int n = i * 5;
                int n2 = n * 80 + w.nowMonstorUnit.address;
                if (Pointer<MonsterSlot>(n2 + 0x1e3d0)->state != -1)
                {
                    if (i >= 0 && i < 17)
                        shotCheckCollisionFrame->mimicState = Member(MonsterSlot, mimicState, uint32_t(n2 + 0x1e4a4));
                    if (shotCheckCollisionFrame->mimicState)
                    {
                        for (int i2 = 0; turn(i2 < 16); i2++)
                        {
                            int n3 = i * 9;
                            int n4 = n3 * 144;
                            int n5 = n4 + w.nowMonstorUnit.address;
                            if (Element(MonsterUnitWork, used, uint32_t(i2 * 4 + n5 + 0x55450)))
                            {
                                int n6 = i2 << 4;
                                Float distVector2 = DistVector2(n5 + n6 + 0x55250, a1);
                                int n7 = n4 + w.nowMonstorUnit.address;
                                if (distVector2 <= a4 + Element(MonsterUnitWork, radius, uint32_t(i2 * 4 + n7 + 0x55390)))
                                {
                                    sceVu0CopyVector(a0, n7 + n6 + 0x55250);
                                    return 3;
                                }
                            }
                        }
                    }
                }
            }
        }
        int hit = CheckHit(n1_Alloc, setCollisionData2, a1, vector, a0, 1, 4);
        if (hit < 0)
        {
            sceVu0CopyVector(a0, a1.address);
            return 0;
        }
        int attr40 = int16_t(uint16_t(n1_Alloc[hit].attr40));
        if (attr40 > 0 && attr40 < 13)
        {
            int n = (attr40 << 2) + w.nowDranMapField.address;
            int pieceStates = Element(DranMapField, pieceStates, uint32_t(n + 54380));
            if (pieceStates >= 2)
                Element(DranMapField, pieceStates, uint32_t(n + 54380)) = pieceStates - 1;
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
    DC_FUNCTION(0x1abb00, "set3DCellModel__FPfPcfiiiiUc", void, set3DCellModel2, (int a0, int a1, Float a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xe0> frame;
        Pointer<IntVector> intVector(frame + 0x90);
        Pointer<IntVector> intVector2(frame + 0xa0);
        Pointer<IntVector> intVector3(frame + 0xb0);
        Pointer<IntVector> intVector4(frame + 0xc0);
        Pointer<IntRect> intRect(frame + 0xd0);
        int texture2 = CTextureManager_GetTexture2(TexManager, a1, -1);
        *Pointer<uint32_t>(a0 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(intVector, intVector4, a0, a2, a2 / 2.0f, 0) != 1)
            return;
        intVector2->x = intVector4->x;
        intVector2->y = intVector->y;
        intVector2->z = intVector->z;
        intVector3->x = intVector->x;
        intVector3->y = intVector4->y;
        intVector3->z = intVector4->z;
        intRect->x = a3;
        intRect->y = a4;
        intRect->w = a5;
        intRect->h = a6;
        set3DSprite2(0, texture2, intRect, intVector, intVector2, intVector3, intVector4, a7);
    }

    // CSHOT_EFFECT::EndEffect(): a leaf (no calls).
    DC_FUNCTION(0x1acb30, "EndEffect__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_EndEffect, (Pointer<CShotEffect> self))
    {
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->partOn[i])
            {
                int steps = self->steps[i];
                if (steps == 1 || !steps)
                {
                    self->steps[i] = 2;
                    int n = self->shotData->motions[self->steps[i]];
                    if (n != -1)
                    {
                        self->charas[i].motionFrame = Float(self->charas[i].keyData->motions[n].startFrame);
                        self->charas[i].motionNo = self->shotData->motions[self->steps[i]];
                        self->charas[i].motionFlags = 6;
                        self->charas[i].motionOverride = -1.0f;
                    }
                }
            }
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
        for (int i = 0; turn(i < 8); i++)
            self->partOn[i] = 0;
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
    DC_FUNCTION(0x1add60, "Set__12CSHOT_EFFECTFPfPfiiiP6CFramei", int, CSHOT_EFFECT_Set, (Pointer<CShotEffect> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xf0> frame;
        uint32_t n = a4;
        uint32_t n2 = a5;
        int n3 = -1;
        self->lastPart = -1;
        Pointer<BtShotEffect> shotData = self->shotData;
        if (!shotData)
            return printf(int(0x29b500 /* "******** shot err ***********\n" */), int(shotData.address), a2, a3, a4, a5, a6, a7);
        for (int i = 0; turn(i < self->partCount); i++)
        {
            if (!self->partOn[i])
            {
                n3 = i;
                break;
            }
        }
        if (n3 == -1)
            return 0;
        int n4 = 0;
        if (shotData->motions[0] == -1)
            n4 = 1;
        self->steps[n3] = n4;
        if (a7 != -1)
            self->steps[n3] = a7;
        if (!self->shotData->fixed)
        {
            *Pointer<uint32_t>(a1 + 12) = 0x3f800000;
            *Pointer<uint32_t>(a2 + 12) = 0x3f800000;
            int n5 = int(AddressOf(self, partVecs[n3]).address);
            sceVu0SubVector(n5, a2, a1);
            sceVu0Normalize(n5, n5);
            if (!a6)
            {
                if (self->shotData->faceShot)
                {
                    LookAtMatrixZ(frame + 0xb0, n5);
                    CFrame_SetTransMatrix(self->charas[n3].rootFrame, frame + 0xb0);
                }
                CFrame_DeleteReference(self->charas[n3].rootFrame);
            }
            else
            {
                CFrame_SetReference(self->charas[n3].rootFrame, a6);
                callAt<void>(self->charas[n3].vtable->setPositionXyz, int(AddressOf(self, charas[n3]).address), a6, a1, a3, a4, a5, a6, a7, Float(0.0f), Float(0.0f), Float(0.0f));
                callAt<void>(self->charas[n3].vtable->setRotationXyz, int(AddressOf(self, charas[n3]).address), Float(0.0f), Float(-1.5707964f), Float(0.0f));
            }
            sceVu0ScaleVectorXYZ(n5, n5, self->shotData->speeds[self->steps[n3]]);
        }
        if (!self->steps[n3])
        {
            self->charas[n3].motionNo = self->shotData->motions[0];
            self->charas[n3].motionFlags = 6;
            self->charas[n3].motionOverride = -1.0f;
            self->charas[n3].motionFrame = Float(self->charas[n3].keyData->motions[self->shotData->motions[0]].startFrame);
        }
        else
        {
            self->charas[n3].motionNo = self->shotData->motions[1];
            self->charas[n3].motionFlags = 4;
            self->charas[n3].motionOverride = -1.0f;
            self->charas[n3].motionFrame = Float(self->charas[n3].keyData->motions[self->shotData->motions[1]].startFrame);
        }
        if (!a6)
            callAt<void>(self->charas[n3].vtable->setPositionPtr, int(AddressOf(self, charas[n3]).address), a1);
        self->damages[n3] = self->shotData->damage;
        self->recWord38[n3] = self->shotData->word38;
        self->partOn[n3] = 1;
        self->userIds[n3] = a3;
        self->setArg2[n3] = n;
        self->wepStatus[n3] = 1;
        self->setArg3[n3] = n2;
        self->loops[n3] = -1;
        self->randomRates[n3] = -1.0f;
        self->lifeTimes[n3] = -1;
        self->wordA148 = 0;
        self->lastPart = n3;
        self->userIds2[n3] = -1;
        self->enemyAttrs[n3] = -1;
        Pointer<CShotEffect>(n3 + self.address)->noSound[0] = 0;
        Pointer<CShotEffect>(n3 + self.address)->waits[0] = 0;
        Pointer<CShotEffect>(n3 + self.address)->waitMarks[0] = 0;
        return n3;
    }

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
        self->randomRates[lastPart] = a1;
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
        if (self->lastPart == -1)
            return;
        self->shotData->attribute = a1;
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
    DC_FUNCTION(0x1ae5c0, "SetUserID2__17CSHOT_EFFECT_PACKFi", void, CSHOT_EFFECT_PACK_SetUserID2, (Pointer<CShotEffectPack> self, int a1))
    {
        int lastEffect = self->lastEffect;
        if (lastEffect == -1)
            return;
        CSHOT_EFFECT_SetUserID2(AddressOf(self, effects[lastEffect]), a1);
    }

    // CSHOT_EFFECT_PACK::SetDmg(int): it calls CSHOT_EFFECT::SetDmg.
    DC_FUNCTION(0x1ae610, "SetDmg__17CSHOT_EFFECT_PACKFi", void, CSHOT_EFFECT_PACK_SetDmg, (Pointer<CShotEffectPack> self, int a1))
    {
        int lastEffect = self->lastEffect;
        if (lastEffect == -1)
            return;
        CSHOT_EFFECT_SetDmg(AddressOf(self, effects[lastEffect]), a1);
    }

    // CSHOT_MACHINGUN::Set(float *, float *, int, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1ae660, "Set__15CSHOT_MACHINGUNFPfPfii", void, CSHOT_MACHINGUN_Set, (Pointer<CShotMachinegun> self, int a1, int a2, int a3, int a4))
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
        int n2 = int(AddressOf(self, pos[n]).address);
        sceVu0CopyVector(n2, a1);
        sceVu0CopyVector(n2 + 256, a2);
        self->power[n] = a3;
        self->word240[n] = a4;
        self->age[n] = 1;
    }

    // CHIT_MACHINGUN_EFFECT::Set(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1ae980, "Set__21CHIT_MACHINGUN_EFFECTFPf", void, CHIT_MACHINGUN_EFFECT_Set, (int self, int a1))
    {
        int n = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (int(*Pointer<uint32_t>(i * 4 + self + 256)) < 0)
            {
                n = i;
                break;
            }
        }
        if (n == -1)
            return;
        sceVu0CopyVector(self + (n << 4), a1);
        *Pointer<uint32_t>(n * 4 + self + 256) = 17;
    }

    // CHIT_MACHINGUN_EFFECT::Draw(): it calls set3DCellModel.
    DC_FUNCTION(0x1aea20, "Draw__21CHIT_MACHINGUN_EFFECTFv", void, CHIT_MACHINGUN_EFFECT_Draw, (int self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            int n = *Pointer<uint32_t>(i * 4 + self + 256);
            if (n >= 0)
                set3DCellModel2(self + (i << 4), 0x29b520 /* "basefx00" */, 5.0f, (2 - n / 6) << 4, 112, 16, 16, 128);
        }
    }

    // CHIT_MACHINGUN_EFFECT::Step(): a leaf (no calls).
    DC_FUNCTION(0x1aead0, "Step__21CHIT_MACHINGUN_EFFECTFv", void, CHIT_MACHINGUN_EFFECT_Step, (int self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            if (int(*Pointer<uint32_t>(i * 4 + self + 256)) >= 0)
                --*Pointer<uint32_t>(i * 4 + self + 256);
        }
    }

    // CSHOT_FIREBAR::Init(float *, float *, int, int): it calls sceVu0Normalize, sceVu0ScaleVectorXYZ,
    // sceVu0CopyVector.
    DC_FUNCTION(0x1aeb20, "Init__13CSHOT_FIREBARFPfPfii", void, CSHOT_FIREBAR_Init, (Pointer<CSHOT_FIREBAR> self, Pointer<FVector> a1, Pointer<FVector> a2, int a3, int a4))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x70);
        a2->w = 1.0f;
        sceVu0Normalize(a2.address, a2.address);
        sceVu0ScaleVectorXYZ(vector.address, a2.address, 2.0f);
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
            sceVu0CopyVector(int(AddressOf(self, pos[i + self->firstFlame]).address), a1.address);
            Float f2 = Float(i);
            self->pos[i + self->firstFlame].x = a1->x + vector->x * f2;
            self->pos[i + self->firstFlame].y = a1->y + vector->y * f2;
            self->pos[i + self->firstFlame].z = a1->z + vector->z * f2;
            self->vel[i + self->firstFlame].x = 0.01f * a2->x;
            self->vel[i + self->firstFlame].y = 0.01f * a2->y;
            self->vel[i + self->firstFlame].z = 0.01f * a2->z;
            self->turn[i + self->firstFlame] = 3.0f + 0.3f * f2;
            self->fade[i + self->firstFlame] = 180.0f - 8.0f * f2;
            self->state[i + self->firstFlame] = 0;
            i++;
        }
    }

    // CSHOT_FIREBAR::Set(float *, float *, int, int): it calls sceVu0Normalize, sceVu0ScaleVectorXYZ, rand.
    DC_FUNCTION(0x1aed40, "Set__13CSHOT_FIREBARFPfPfii", void, CSHOT_FIREBAR_Set, (Pointer<CSHOT_FIREBAR> self, Pointer<FVector> a1, Pointer<FVector> a2, int a3, int a4))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x60);
        a2->w = 1.0f;
        sceVu0Normalize(a2.address, a2.address);
        sceVu0ScaleVectorXYZ(vector.address, a2.address, 2.0f);
        for (int i = 0; turn(i < 24); i++)
        {
            Float f2 = Float(i);
            Pointer<CSHOT_FIREBAR> sHOT_FIREBAR = AddressOf(self, pos[i + self->firstFlame]).as<CSHOT_FIREBAR>();
            Float f3 = 1.0f + 0.5f * f2;
            sHOT_FIREBAR->vel[0].x = (a1->x + vector->x * f2 - sHOT_FIREBAR->pos[0].x) / f3;
            Pointer<CSHOT_FIREBAR> sHOT_FIREBAR2 = AddressOf(self, pos[i + self->firstFlame]).as<CSHOT_FIREBAR>();
            sHOT_FIREBAR2->vel[0].y = (a1->y + vector->y * f2 - sHOT_FIREBAR2->pos[0].y) / f3;
            Pointer<CSHOT_FIREBAR> sHOT_FIREBAR3 = AddressOf(self, pos[i + self->firstFlame]).as<CSHOT_FIREBAR>();
            sHOT_FIREBAR3->vel[0].z = (a1->z + vector->z * f2 - sHOT_FIREBAR3->pos[0].z) / f3;
            self->state[i + self->firstFlame] = 0;
            Float f4 = 3.0f * Float(rand()) / 2.1474836e+09f;
            Float f5 = Float(i);
            self->turn[i + self->firstFlame] = 3.0f + 0.3f * f5 + f4;
            self->fade[i + self->firstFlame] = 180.0f - 8.0f * f5;
            self->hitSize[i] = a3;
            self->kind[i] = a4;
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
    DC_FUNCTION(0x1acc70, "Entry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", int, CSHOT_EFFECT_Entry, (Pointer<CShotEffect> self, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xd0> frame;
        if (self->shotData)
            return 0;
        sprintf(int(frame + 0x90), int(0x29b4e0 /* "dun/effect/%s.chr" */), a1, a3, a4, a5);
        LoadFile(frame + 0x90, a2, 0);
        wait_now_loading_vsync();
        self->textureGroup = a3;
        sprintf(int(frame + 0x90), int(0x29b4f8 /* "%s.cfg" */), a1);
        callAt<void>(self->chara.vtable->initialize, int(AddressOf(self, chara).address));
        callAt<void>(self->chara.vtable->loadPackData3, int(AddressOf(self, chara).address), a2, int(frame + 0x90), a4, int(self->textureGroup), a4, 1, 16);
        self->partCount = a5;
        for (int i = 0; turn(i < a5); i++)
        {
            CObject_assign(AddressOf(self, charas[i]), AddressOf(self, chara));
            self->charas[i].bodyRadius = self->chara.bodyRadius;
            self->charas[i].shopTalkScale = self->chara.shopTalkScale;
            self->charas[i].bodySizeC = self->chara.bodySizeC;
            self->charas[i].rootFrame = self->chara.rootFrame;
            self->charas[i].partFrame = self->chara.partFrame;
            Float texName1 = asFloat(self->chara.texName1);
            Float texName2 = asFloat(self->chara.texName2);
            Float texName3 = asFloat(self->chara.texName3);
            self->charas[i].texName0 = self->chara.texName0;
            self->charas[i].texName1 = texName1.bits;
            self->charas[i].texName2 = texName2.bits;
            self->charas[i].texName3 = texName3.bits;
            self->charas[i].infoCopy = self->chara.infoCopy;
            self->charas[i].infoSize = self->chara.infoSize;
            int i2 = int(AddressOf(self, chara.texAnime).address);
            int i3 = int(AddressOf(self, charas[i].texAnime).address);
            int i4 = 62;
            do
            {
                int n = *Pointer<uint32_t>(i2);
                int n2 = *Pointer<uint32_t>(i2 + 4);
                i2 += 8;
                i4--;
                *Pointer<uint32_t>(i3) = n;
                *Pointer<uint32_t>(i3 + 4) = n2;
                i3 += 8;
            } while (turn(i4 > 0));
            self->charas[i].frameData = self->chara.frameData;
            self->charas[i].shadowFrameData = self->chara.shadowFrameData;
            int i5 = int(AddressOf(self, chara.gap2D4[12]).address);
            int i6 = int(AddressOf(self, charas[i].gap2D4[12]).address);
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
            int i8 = int(AddressOf(self, chara.gap35C[4]).address);
            int i9 = int(AddressOf(self, charas[i].gap35C[4]).address);
            int i10 = 4;
            do
            {
                Quad quad = *Pointer<Quad>(i8);
                Quad quad2 = *Pointer<Quad>(i8 + 16);
                i8 += 32;
                i10--;
                *Pointer<Quad>(i9) = quad;
                *Pointer<Quad>(i9 + 16) = quad2;
                i9 += 32;
            } while (turn(i10 > 0));
            int i11 = int(AddressOf(self, chara.motionKeyStart[0]).address);
            int i12 = int(AddressOf(self, charas[i].motionKeyStart[0]).address);
            int i13 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i11);
                int n2 = *Pointer<uint32_t>(i11 + 4);
                i11 += 8;
                i13--;
                *Pointer<uint32_t>(i12) = n;
                *Pointer<uint32_t>(i12 + 4) = n2;
                i12 += 8;
            } while (turn(i13 > 0));
            int i14 = int(AddressOf(self, chara.motionKeyEnd[0]).address);
            int i15 = int(AddressOf(self, charas[i].motionKeyEnd[0]).address);
            int i16 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i14);
                int n2 = *Pointer<uint32_t>(i14 + 4);
                i14 += 8;
                i16--;
                *Pointer<uint32_t>(i15) = n;
                *Pointer<uint32_t>(i15 + 4) = n2;
                i15 += 8;
            } while (turn(i16 > 0));
            int i17 = int(AddressOf(self, chara.gap420[0]).address);
            int i18 = int(AddressOf(self, charas[i].gap420[0]).address);
            int i19 = 128;
            do
            {
                int n = *Pointer<uint32_t>(i17);
                int n2 = *Pointer<uint32_t>(i17 + 4);
                i17 += 8;
                i19--;
                *Pointer<uint32_t>(i18) = n;
                *Pointer<uint32_t>(i18 + 4) = n2;
                i18 += 8;
            } while (turn(i19 > 0));
            int i20 = int(AddressOf(self, chara.gap420[1024]).address);
            int i21 = int(AddressOf(self, charas[i].gap420[1024]).address);
            int i22 = 128;
            do
            {
                int n = *Pointer<uint32_t>(i20);
                int n2 = *Pointer<uint32_t>(i20 + 4);
                i20 += 8;
                i22--;
                *Pointer<uint32_t>(i21) = n;
                *Pointer<uint32_t>(i21 + 4) = n2;
                i21 += 8;
            } while (turn(i22 > 0));
            int i23 = int(AddressOf(self, chara.motionTypes[0]).address);
            int i24 = 4;
            int i25 = int(AddressOf(self, charas[i].motionTypes[0]).address);
            do
            {
                int n = *Pointer<uint32_t>(i23);
                int n2 = *Pointer<uint32_t>(i23 + 4);
                i23 += 8;
                i24--;
                *Pointer<uint32_t>(i25) = n;
                *Pointer<uint32_t>(i25 + 4) = n2;
                i25 += 8;
            } while (turn(i24 > 0));
            int i26 = int(AddressOf(self, chara.shadowMotionTypes[0]).address);
            int i27 = int(AddressOf(self, charas[i].shadowMotionTypes[0]).address);
            int i28 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i26);
                int n2 = *Pointer<uint32_t>(i26 + 4);
                i26 += 8;
                i28--;
                *Pointer<uint32_t>(i27) = n;
                *Pointer<uint32_t>(i27 + 4) = n2;
                i27 += 8;
            } while (turn(i28 > 0));
            self->charas[i].motionOverride = self->chara.motionOverride;
            self->charas[i].motionFlags = self->chara.motionFlags;
            self->charas[i].motionNo = self->chara.motionNo;
            self->charas[i].wordC6C = self->chara.wordC6C;
            self->charas[i].motionState = self->chara.motionState;
            self->charas[i].cloths = self->chara.cloths;
            int i29 = int(AddressOf(self, chara.clothSlots[0]).address);
            int i30 = int(AddressOf(self, charas[i].clothSlots[0]).address);
            int i31 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i29);
                int n2 = *Pointer<uint32_t>(i29 + 4);
                i29 += 8;
                i31--;
                *Pointer<uint32_t>(i30) = n;
                *Pointer<uint32_t>(i30 + 4) = n2;
                i30 += 8;
            } while (turn(i31 > 0));
            self->charas[i].clothWind = self->chara.clothWind;
            self->charas[i].lightDim = self->chara.lightDim;
            self->charas[i].tintTarget = self->chara.tintTarget;
            int i32 = int(AddressOf(self, chara.tintColors[0]).address);
            int i33 = int(AddressOf(self, charas[i].tintColors[0]).address);
            int i34 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i32);
                int n2 = *Pointer<uint32_t>(i32 + 4);
                i32 += 8;
                i34--;
                *Pointer<uint32_t>(i33) = n;
                *Pointer<uint32_t>(i33 + 4) = n2;
                i33 += 8;
            } while (turn(i34 > 0));
            Float tint = self->chara.tint[1];
            Float tint2 = self->chara.tint[2];
            Float tint3 = self->chara.tint[3];
            self->charas[i].tint[0] = self->chara.tint[0];
            self->charas[i].tint[1] = tint;
            self->charas[i].tint[2] = tint2;
            self->charas[i].tint[3] = tint3;
            Float ambientAddG = self->chara.ambientAddG;
            Float ambientAddB = self->chara.ambientAddB;
            Float ambientAlpha = self->chara.ambientAlpha;
            self->charas[i].ambientAddR = self->chara.ambientAddR;
            self->charas[i].ambientAddG = ambientAddG;
            self->charas[i].ambientAddB = ambientAddB;
            self->charas[i].ambientAlpha = ambientAlpha;
            Float wordCF4 = asFloat(self->chara.wordCF4);
            Float wordCF8 = asFloat(self->chara.wordCF8);
            Float lightScaleMin = self->chara.lightScaleMin;
            self->charas[i].lightScale = self->chara.lightScale;
            self->charas[i].wordCF4 = wordCF4.bits;
            self->charas[i].wordCF8 = wordCF8.bits;
            self->charas[i].lightScaleMin = lightScaleMin;
            int i35 = int(AddressOf(self, chara.pointLights[0]).address);
            int i36 = int(AddressOf(self, charas[i].pointLights[0]).address);
            int i37 = 12;
            do
            {
                int n = *Pointer<uint32_t>(i35);
                int n2 = *Pointer<uint32_t>(i35 + 4);
                i35 += 8;
                i37--;
                *Pointer<uint32_t>(i36) = n;
                *Pointer<uint32_t>(i36 + 4) = n2;
                i36 += 8;
            } while (turn(i37 > 0));
            int i38 = int(AddressOf(self, chara.footSounds[0]).address);
            int i39 = int(AddressOf(self, charas[i].footSounds[0]).address);
            int i40 = 15;
            do
            {
                int n = *Pointer<uint32_t>(i38);
                int n2 = *Pointer<uint32_t>(i38 + 4);
                i38 += 8;
                i40--;
                *Pointer<uint32_t>(i39) = n;
                *Pointer<uint32_t>(i39 + 4) = n2;
                i39 += 8;
            } while (turn(i40 > 0));
            self->charas[i].footSoundId = self->chara.footSoundId;
            self->charas[i].footSoundOn = self->chara.footSoundOn;
            self->charas[i].footSoundWait = self->chara.footSoundWait;
            self->charas[i].eventsOn = self->chara.eventsOn;
            int i41 = int(AddressOf(self, chara.events[0]).address);
            int i42 = int(AddressOf(self, charas[i].events[0]).address);
            int i43 = 80;
            do
            {
                int n = *Pointer<uint32_t>(i41);
                int n2 = *Pointer<uint32_t>(i41 + 4);
                i41 += 8;
                i43--;
                *Pointer<uint32_t>(i42) = n;
                *Pointer<uint32_t>(i42 + 4) = n2;
                i42 += 8;
            } while (turn(i43 > 0));
            int i44 = int(AddressOf(self, chara.slots1068[0]).address);
            int i45 = int(AddressOf(self, charas[i].slots1068[0]).address);
            int i46 = 40;
            do
            {
                int n = *Pointer<uint32_t>(i44);
                int n2 = *Pointer<uint32_t>(i44 + 4);
                i44 += 8;
                i46--;
                *Pointer<uint32_t>(i45) = n;
                *Pointer<uint32_t>(i45 + 4) = n2;
                i45 += 8;
            } while (turn(i46 > 0));
            self->charas[i].motionTypes[0] = AddressOf(self, charas[i].gap2D4[12]).as<MotionSlot>();
            self->charas[i].rootFrame = Pointer<CFrame>(CopyFrameVu1(self->chara.rootFrame, a4));
        }
        self->shotData = Pointer<BtShotEffect>(a1);
        if (self->shotData)
            return 1;
        return 0;
    }
    DC_WAITS(0x1acc70);

    // CSHOT_EFFECT::Entry2(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls sprintf,
    // CObject::__as, CopyFrameVu1.
    DC_FUNCTION(0x1ad260, "Entry2__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", int, CSHOT_EFFECT_Entry2, (Pointer<CShotEffect> self, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xd0> frame;
        if (self->shotData)
            return 0;
        sprintf(int(frame + 0x90), int(0x29b4f8 /* "%s.cfg" */), a1, a3, a4, a5);
        self->textureGroup = a3;
        callAt<void>(self->chara.vtable->initialize, int(AddressOf(self, chara).address));
        callAt<void>(self->chara.vtable->loadPackData3, int(AddressOf(self, chara).address), a2, int(frame + 0x90), a4, a3, a4, 1, 16);
        self->partCount = a5;
        for (int i = 0; turn(i < a5); i++)
        {
            CObject_assign(AddressOf(self, charas[i]), AddressOf(self, chara));
            self->charas[i].bodyRadius = self->chara.bodyRadius;
            self->charas[i].shopTalkScale = self->chara.shopTalkScale;
            self->charas[i].bodySizeC = self->chara.bodySizeC;
            self->charas[i].rootFrame = self->chara.rootFrame;
            self->charas[i].partFrame = self->chara.partFrame;
            Float texName1 = asFloat(self->chara.texName1);
            Float texName2 = asFloat(self->chara.texName2);
            Float texName3 = asFloat(self->chara.texName3);
            self->charas[i].texName0 = self->chara.texName0;
            self->charas[i].texName1 = texName1.bits;
            self->charas[i].texName2 = texName2.bits;
            self->charas[i].texName3 = texName3.bits;
            self->charas[i].infoCopy = self->chara.infoCopy;
            self->charas[i].infoSize = self->chara.infoSize;
            int i2 = int(AddressOf(self, chara.texAnime).address);
            int i3 = int(AddressOf(self, charas[i].texAnime).address);
            int i4 = 62;
            do
            {
                int n = *Pointer<uint32_t>(i2);
                int n2 = *Pointer<uint32_t>(i2 + 4);
                i2 += 8;
                i4--;
                *Pointer<uint32_t>(i3) = n;
                *Pointer<uint32_t>(i3 + 4) = n2;
                i3 += 8;
            } while (turn(i4 > 0));
            self->charas[i].frameData = self->chara.frameData;
            self->charas[i].shadowFrameData = self->chara.shadowFrameData;
            int i5 = int(AddressOf(self, chara.gap2D4[12]).address);
            int i6 = int(AddressOf(self, charas[i].gap2D4[12]).address);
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
            int i8 = int(AddressOf(self, chara.gap35C[4]).address);
            int i9 = int(AddressOf(self, charas[i].gap35C[4]).address);
            int i10 = 4;
            do
            {
                Quad quad = *Pointer<Quad>(i8);
                Quad quad2 = *Pointer<Quad>(i8 + 16);
                i8 += 32;
                i10--;
                *Pointer<Quad>(i9) = quad;
                *Pointer<Quad>(i9 + 16) = quad2;
                i9 += 32;
            } while (turn(i10 > 0));
            int i11 = int(AddressOf(self, chara.motionKeyStart[0]).address);
            int i12 = int(AddressOf(self, charas[i].motionKeyStart[0]).address);
            int i13 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i11);
                int n2 = *Pointer<uint32_t>(i11 + 4);
                i11 += 8;
                i13--;
                *Pointer<uint32_t>(i12) = n;
                *Pointer<uint32_t>(i12 + 4) = n2;
                i12 += 8;
            } while (turn(i13 > 0));
            int i14 = int(AddressOf(self, chara.motionKeyEnd[0]).address);
            int i15 = int(AddressOf(self, charas[i].motionKeyEnd[0]).address);
            int i16 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i14);
                int n2 = *Pointer<uint32_t>(i14 + 4);
                i14 += 8;
                i16--;
                *Pointer<uint32_t>(i15) = n;
                *Pointer<uint32_t>(i15 + 4) = n2;
                i15 += 8;
            } while (turn(i16 > 0));
            int i17 = int(AddressOf(self, chara.gap420[0]).address);
            int i18 = int(AddressOf(self, charas[i].gap420[0]).address);
            int i19 = 128;
            do
            {
                int n = *Pointer<uint32_t>(i17);
                int n2 = *Pointer<uint32_t>(i17 + 4);
                i17 += 8;
                i19--;
                *Pointer<uint32_t>(i18) = n;
                *Pointer<uint32_t>(i18 + 4) = n2;
                i18 += 8;
            } while (turn(i19 > 0));
            int i20 = int(AddressOf(self, chara.gap420[1024]).address);
            int i21 = int(AddressOf(self, charas[i].gap420[1024]).address);
            int i22 = 128;
            do
            {
                int n = *Pointer<uint32_t>(i20);
                int n2 = *Pointer<uint32_t>(i20 + 4);
                i20 += 8;
                i22--;
                *Pointer<uint32_t>(i21) = n;
                *Pointer<uint32_t>(i21 + 4) = n2;
                i21 += 8;
            } while (turn(i22 > 0));
            int i23 = int(AddressOf(self, chara.motionTypes[0]).address);
            int i24 = 4;
            int i25 = int(AddressOf(self, charas[i].motionTypes[0]).address);
            do
            {
                int n = *Pointer<uint32_t>(i23);
                int n2 = *Pointer<uint32_t>(i23 + 4);
                i23 += 8;
                i24--;
                *Pointer<uint32_t>(i25) = n;
                *Pointer<uint32_t>(i25 + 4) = n2;
                i25 += 8;
            } while (turn(i24 > 0));
            int i26 = int(AddressOf(self, chara.shadowMotionTypes[0]).address);
            int i27 = int(AddressOf(self, charas[i].shadowMotionTypes[0]).address);
            int i28 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i26);
                int n2 = *Pointer<uint32_t>(i26 + 4);
                i26 += 8;
                i28--;
                *Pointer<uint32_t>(i27) = n;
                *Pointer<uint32_t>(i27 + 4) = n2;
                i27 += 8;
            } while (turn(i28 > 0));
            self->charas[i].motionOverride = self->chara.motionOverride;
            self->charas[i].motionFlags = self->chara.motionFlags;
            self->charas[i].motionNo = self->chara.motionNo;
            self->charas[i].wordC6C = self->chara.wordC6C;
            self->charas[i].motionState = self->chara.motionState;
            self->charas[i].cloths = self->chara.cloths;
            int i29 = int(AddressOf(self, chara.clothSlots[0]).address);
            int i30 = int(AddressOf(self, charas[i].clothSlots[0]).address);
            int i31 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i29);
                int n2 = *Pointer<uint32_t>(i29 + 4);
                i29 += 8;
                i31--;
                *Pointer<uint32_t>(i30) = n;
                *Pointer<uint32_t>(i30 + 4) = n2;
                i30 += 8;
            } while (turn(i31 > 0));
            self->charas[i].clothWind = self->chara.clothWind;
            self->charas[i].lightDim = self->chara.lightDim;
            self->charas[i].tintTarget = self->chara.tintTarget;
            int i32 = int(AddressOf(self, chara.tintColors[0]).address);
            int i33 = int(AddressOf(self, charas[i].tintColors[0]).address);
            int i34 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i32);
                int n2 = *Pointer<uint32_t>(i32 + 4);
                i32 += 8;
                i34--;
                *Pointer<uint32_t>(i33) = n;
                *Pointer<uint32_t>(i33 + 4) = n2;
                i33 += 8;
            } while (turn(i34 > 0));
            Float tint = self->chara.tint[1];
            Float tint2 = self->chara.tint[2];
            Float tint3 = self->chara.tint[3];
            self->charas[i].tint[0] = self->chara.tint[0];
            self->charas[i].tint[1] = tint;
            self->charas[i].tint[2] = tint2;
            self->charas[i].tint[3] = tint3;
            Float ambientAddG = self->chara.ambientAddG;
            Float ambientAddB = self->chara.ambientAddB;
            Float ambientAlpha = self->chara.ambientAlpha;
            self->charas[i].ambientAddR = self->chara.ambientAddR;
            self->charas[i].ambientAddG = ambientAddG;
            self->charas[i].ambientAddB = ambientAddB;
            self->charas[i].ambientAlpha = ambientAlpha;
            Float wordCF4 = asFloat(self->chara.wordCF4);
            Float wordCF8 = asFloat(self->chara.wordCF8);
            Float lightScaleMin = self->chara.lightScaleMin;
            self->charas[i].lightScale = self->chara.lightScale;
            self->charas[i].wordCF4 = wordCF4.bits;
            self->charas[i].wordCF8 = wordCF8.bits;
            self->charas[i].lightScaleMin = lightScaleMin;
            int i35 = int(AddressOf(self, chara.pointLights[0]).address);
            int i36 = int(AddressOf(self, charas[i].pointLights[0]).address);
            int i37 = 12;
            do
            {
                int n = *Pointer<uint32_t>(i35);
                int n2 = *Pointer<uint32_t>(i35 + 4);
                i35 += 8;
                i37--;
                *Pointer<uint32_t>(i36) = n;
                *Pointer<uint32_t>(i36 + 4) = n2;
                i36 += 8;
            } while (turn(i37 > 0));
            int i38 = int(AddressOf(self, chara.footSounds[0]).address);
            int i39 = int(AddressOf(self, charas[i].footSounds[0]).address);
            int i40 = 15;
            do
            {
                int n = *Pointer<uint32_t>(i38);
                int n2 = *Pointer<uint32_t>(i38 + 4);
                i38 += 8;
                i40--;
                *Pointer<uint32_t>(i39) = n;
                *Pointer<uint32_t>(i39 + 4) = n2;
                i39 += 8;
            } while (turn(i40 > 0));
            self->charas[i].footSoundId = self->chara.footSoundId;
            self->charas[i].footSoundOn = self->chara.footSoundOn;
            self->charas[i].footSoundWait = self->chara.footSoundWait;
            self->charas[i].eventsOn = self->chara.eventsOn;
            int i41 = int(AddressOf(self, chara.events[0]).address);
            int i42 = int(AddressOf(self, charas[i].events[0]).address);
            int i43 = 80;
            do
            {
                int n = *Pointer<uint32_t>(i41);
                int n2 = *Pointer<uint32_t>(i41 + 4);
                i41 += 8;
                i43--;
                *Pointer<uint32_t>(i42) = n;
                *Pointer<uint32_t>(i42 + 4) = n2;
                i42 += 8;
            } while (turn(i43 > 0));
            int i44 = int(AddressOf(self, chara.slots1068[0]).address);
            int i45 = int(AddressOf(self, charas[i].slots1068[0]).address);
            int i46 = 40;
            do
            {
                int n = *Pointer<uint32_t>(i44);
                int n2 = *Pointer<uint32_t>(i44 + 4);
                i44 += 8;
                i46--;
                *Pointer<uint32_t>(i45) = n;
                *Pointer<uint32_t>(i45 + 4) = n2;
                i45 += 8;
            } while (turn(i46 > 0));
            self->charas[i].motionTypes[0] = AddressOf(self, charas[i].gap2D4[12]).as<MotionSlot>();
            self->charas[i].rootFrame = Pointer<CFrame>(CopyFrameVu1(self->chara.rootFrame, a4));
        }
        self->shotData = Pointer<BtShotEffect>(a1);
        if (self->shotData)
            return 1;
        return 0;
    }

    // CSHOT_EFFECT::ReEntry(BT_SHOT_EFFECT *, CDataAlloc2<1> *): it calls CObject::__as, CopyFrameVu1.
    DC_FUNCTION(0x1ad810, "ReEntry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTP14CDataAlloc2<1>", void, CSHOT_EFFECT_ReEntry, (Pointer<CShotEffect> self, int a1, int a2))
    {
        int i = 0;
        for (;;)
        {
            if (i >= self->partCount)
            {
                self->shotData = Pointer<BtShotEffect>(a1);
                return;
            }
            loopTurned();
            CObject_assign(AddressOf(self, charas[i]), AddressOf(self, chara));
            self->charas[i].bodyRadius = self->chara.bodyRadius;
            self->charas[i].shopTalkScale = self->chara.shopTalkScale;
            self->charas[i].bodySizeC = self->chara.bodySizeC;
            self->charas[i].rootFrame = self->chara.rootFrame;
            self->charas[i].partFrame = self->chara.partFrame;
            Float texName1 = asFloat(self->chara.texName1);
            Float texName2 = asFloat(self->chara.texName2);
            Float texName3 = asFloat(self->chara.texName3);
            self->charas[i].texName0 = self->chara.texName0;
            self->charas[i].texName1 = texName1.bits;
            self->charas[i].texName2 = texName2.bits;
            self->charas[i].texName3 = texName3.bits;
            self->charas[i].infoCopy = self->chara.infoCopy;
            self->charas[i].infoSize = self->chara.infoSize;
            int i2 = int(AddressOf(self, chara.texAnime).address);
            int i3 = int(AddressOf(self, charas[i].texAnime).address);
            int i4 = 62;
            do
            {
                int n = *Pointer<uint32_t>(i2);
                int n2 = *Pointer<uint32_t>(i2 + 4);
                i2 += 8;
                i4--;
                *Pointer<uint32_t>(i3) = n;
                *Pointer<uint32_t>(i3 + 4) = n2;
                i3 += 8;
            } while (turn(i4 > 0));
            self->charas[i].frameData = self->chara.frameData;
            self->charas[i].shadowFrameData = self->chara.shadowFrameData;
            int i5 = int(AddressOf(self, chara.gap2D4[12]).address);
            int i6 = int(AddressOf(self, charas[i].gap2D4[12]).address);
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
            int i8 = int(AddressOf(self, chara.gap35C[4]).address);
            int i9 = int(AddressOf(self, charas[i].gap35C[4]).address);
            int i10 = 4;
            do
            {
                Quad quad = *Pointer<Quad>(i8);
                Quad quad2 = *Pointer<Quad>(i8 + 16);
                i8 += 32;
                i10--;
                *Pointer<Quad>(i9) = quad;
                *Pointer<Quad>(i9 + 16) = quad2;
                i9 += 32;
            } while (turn(i10 > 0));
            int i11 = int(AddressOf(self, chara.motionKeyStart[0]).address);
            int i12 = int(AddressOf(self, charas[i].motionKeyStart[0]).address);
            int i13 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i11);
                int n2 = *Pointer<uint32_t>(i11 + 4);
                i11 += 8;
                i13--;
                *Pointer<uint32_t>(i12) = n;
                *Pointer<uint32_t>(i12 + 4) = n2;
                i12 += 8;
            } while (turn(i13 > 0));
            int i14 = int(AddressOf(self, chara.motionKeyEnd[0]).address);
            int i15 = int(AddressOf(self, charas[i].motionKeyEnd[0]).address);
            int i16 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i14);
                int n2 = *Pointer<uint32_t>(i14 + 4);
                i14 += 8;
                i16--;
                *Pointer<uint32_t>(i15) = n;
                *Pointer<uint32_t>(i15 + 4) = n2;
                i15 += 8;
            } while (turn(i16 > 0));
            int i17 = int(AddressOf(self, chara.gap420[0]).address);
            int i18 = int(AddressOf(self, charas[i].gap420[0]).address);
            int i19 = 128;
            do
            {
                int n = *Pointer<uint32_t>(i17);
                int n2 = *Pointer<uint32_t>(i17 + 4);
                i17 += 8;
                i19--;
                *Pointer<uint32_t>(i18) = n;
                *Pointer<uint32_t>(i18 + 4) = n2;
                i18 += 8;
            } while (turn(i19 > 0));
            int i20 = int(AddressOf(self, chara.gap420[1024]).address);
            int i21 = int(AddressOf(self, charas[i].gap420[1024]).address);
            int i22 = 128;
            do
            {
                int n = *Pointer<uint32_t>(i20);
                int n2 = *Pointer<uint32_t>(i20 + 4);
                i20 += 8;
                i22--;
                *Pointer<uint32_t>(i21) = n;
                *Pointer<uint32_t>(i21 + 4) = n2;
                i21 += 8;
            } while (turn(i22 > 0));
            int i23 = int(AddressOf(self, chara.motionTypes[0]).address);
            int i24 = 4;
            int i25 = int(AddressOf(self, charas[i].motionTypes[0]).address);
            do
            {
                int n = *Pointer<uint32_t>(i23);
                int n2 = *Pointer<uint32_t>(i23 + 4);
                i23 += 8;
                i24--;
                *Pointer<uint32_t>(i25) = n;
                *Pointer<uint32_t>(i25 + 4) = n2;
                i25 += 8;
            } while (turn(i24 > 0));
            int i26 = int(AddressOf(self, chara.shadowMotionTypes[0]).address);
            int i27 = int(AddressOf(self, charas[i].shadowMotionTypes[0]).address);
            int i28 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i26);
                int n2 = *Pointer<uint32_t>(i26 + 4);
                i26 += 8;
                i28--;
                *Pointer<uint32_t>(i27) = n;
                *Pointer<uint32_t>(i27 + 4) = n2;
                i27 += 8;
            } while (turn(i28 > 0));
            self->charas[i].motionOverride = self->chara.motionOverride;
            self->charas[i].motionFlags = self->chara.motionFlags;
            self->charas[i].motionNo = self->chara.motionNo;
            self->charas[i].wordC6C = self->chara.wordC6C;
            self->charas[i].motionState = self->chara.motionState;
            self->charas[i].cloths = self->chara.cloths;
            int i29 = int(AddressOf(self, chara.clothSlots[0]).address);
            int i30 = int(AddressOf(self, charas[i].clothSlots[0]).address);
            int i31 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i29);
                int n2 = *Pointer<uint32_t>(i29 + 4);
                i29 += 8;
                i31--;
                *Pointer<uint32_t>(i30) = n;
                *Pointer<uint32_t>(i30 + 4) = n2;
                i30 += 8;
            } while (turn(i31 > 0));
            self->charas[i].clothWind = self->chara.clothWind;
            self->charas[i].lightDim = self->chara.lightDim;
            self->charas[i].tintTarget = self->chara.tintTarget;
            int i32 = int(AddressOf(self, chara.tintColors[0]).address);
            int i33 = int(AddressOf(self, charas[i].tintColors[0]).address);
            int i34 = 4;
            do
            {
                int n = *Pointer<uint32_t>(i32);
                int n2 = *Pointer<uint32_t>(i32 + 4);
                i32 += 8;
                i34--;
                *Pointer<uint32_t>(i33) = n;
                *Pointer<uint32_t>(i33 + 4) = n2;
                i33 += 8;
            } while (turn(i34 > 0));
            Float tint = self->chara.tint[1];
            Float tint2 = self->chara.tint[2];
            Float tint3 = self->chara.tint[3];
            self->charas[i].tint[0] = self->chara.tint[0];
            self->charas[i].tint[1] = tint;
            self->charas[i].tint[2] = tint2;
            self->charas[i].tint[3] = tint3;
            Float ambientAddG = self->chara.ambientAddG;
            Float ambientAddB = self->chara.ambientAddB;
            Float ambientAlpha = self->chara.ambientAlpha;
            self->charas[i].ambientAddR = self->chara.ambientAddR;
            self->charas[i].ambientAddG = ambientAddG;
            self->charas[i].ambientAddB = ambientAddB;
            self->charas[i].ambientAlpha = ambientAlpha;
            Float wordCF4 = asFloat(self->chara.wordCF4);
            Float wordCF8 = asFloat(self->chara.wordCF8);
            Float lightScaleMin = self->chara.lightScaleMin;
            self->charas[i].lightScale = self->chara.lightScale;
            self->charas[i].wordCF4 = wordCF4.bits;
            self->charas[i].wordCF8 = wordCF8.bits;
            self->charas[i].lightScaleMin = lightScaleMin;
            int i35 = int(AddressOf(self, chara.pointLights[0]).address);
            int i36 = int(AddressOf(self, charas[i].pointLights[0]).address);
            int i37 = 12;
            do
            {
                int n = *Pointer<uint32_t>(i35);
                int n2 = *Pointer<uint32_t>(i35 + 4);
                i35 += 8;
                i37--;
                *Pointer<uint32_t>(i36) = n;
                *Pointer<uint32_t>(i36 + 4) = n2;
                i36 += 8;
            } while (turn(i37 > 0));
            int i38 = int(AddressOf(self, chara.footSounds[0]).address);
            int i39 = int(AddressOf(self, charas[i].footSounds[0]).address);
            int i40 = 15;
            do
            {
                int n = *Pointer<uint32_t>(i38);
                int n2 = *Pointer<uint32_t>(i38 + 4);
                i38 += 8;
                i40--;
                *Pointer<uint32_t>(i39) = n;
                *Pointer<uint32_t>(i39 + 4) = n2;
                i39 += 8;
            } while (turn(i40 > 0));
            self->charas[i].footSoundId = self->chara.footSoundId;
            self->charas[i].footSoundOn = self->chara.footSoundOn;
            self->charas[i].footSoundWait = self->chara.footSoundWait;
            self->charas[i].eventsOn = self->chara.eventsOn;
            int i41 = int(AddressOf(self, chara.events[0]).address);
            int i42 = int(AddressOf(self, charas[i].events[0]).address);
            int i43 = 80;
            do
            {
                int n = *Pointer<uint32_t>(i41);
                int n2 = *Pointer<uint32_t>(i41 + 4);
                i41 += 8;
                i43--;
                *Pointer<uint32_t>(i42) = n;
                *Pointer<uint32_t>(i42 + 4) = n2;
                i42 += 8;
            } while (turn(i43 > 0));
            int i44 = int(AddressOf(self, chara.slots1068[0]).address);
            int i45 = int(AddressOf(self, charas[i].slots1068[0]).address);
            int i46 = 40;
            do
            {
                int n = *Pointer<uint32_t>(i44);
                int n2 = *Pointer<uint32_t>(i44 + 4);
                i44 += 8;
                i46--;
                *Pointer<uint32_t>(i45) = n;
                *Pointer<uint32_t>(i45 + 4) = n2;
                i45 += 8;
            } while (turn(i46 > 0));
            self->charas[i].motionTypes[0] = AddressOf(self, charas[i].gap2D4[12]).as<MotionSlot>();
            self->charas[i].rootFrame = Pointer<CFrame>(CopyFrameVu1(self->chara.rootFrame, a2));
            i++;
        }
    }

    // CSHOT_EFFECT_PACK::Entry(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls
    // CSHOT_EFFECT::Entry.
    // It waits (the loading screen): DC_WAITS.
    DC_FUNCTION(0x1ae4c0, "Entry__17CSHOT_EFFECT_PACKFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", int, CSHOT_EFFECT_PACK_Entry, (int self, int a1, int a2, int a3, int a4, int a5))
    {
        for (int i = 0; turn(i < 5); i++)
        {
            if (*Pointer<uint32_t>(self + i * 41312) == a1)
                return i;
        }
        for (int i = 0; turn(i < 5); i++)
        {
            if (CSHOT_EFFECT_Entry(self + i * 41312, a1, a2, a3, a4, a5))
                return i;
        }
        return -1;
    }
    DC_WAITS(0x1ae4c0);
}
