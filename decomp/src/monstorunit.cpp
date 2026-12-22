// The monsters' units (CMonstorUnit): the lock-on cursor drawn over the monster locked on (world.h: dunLockOnFrame).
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

    // void CMonstorUnit::DrawMonstorCursor(): the lock-on cursor over this monster when it is the one locked.
    DC_FUNCTION(0x1d9210, "DrawMonstorCursor__12CMonstorUnitFv", void, CMonstorUnit_DrawMonstorCursor, (int self))
    {
        Frame<0x50> frame;
        World &w = world();
        for (int i = 0; turn(i < 16); i++)
        {
            if (Member(MonsterSlot, woken, uint32_t(i * 400 + self + 0x1e4b8)))
            {
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i * 13584 + 0x1fd70))->getPositionPtr, int(self + i * 13584 + 0x1fcd0), int(frame + 0x40));
                *Pointer<uint32_t>(frame + 0x44) = (asFloat(*Pointer<uint32_t>(frame + 0x44)) + Member(MonsterModel, charas[0].shopTalkScale, uint32_t(i * 13584 + self + 0x1fd84))).bits;
                CFrame_SetPosition(w.dunLockOnFrame, frame + 0x40);
                MGDraw(w.dunLockOnFrame);
            }
        }
    }

    // void CMonstorUnit::SetKey(): the monsters' keys (their AI's moves) set.
    DC_FUNCTION(0x1d7c80, "SetKey__12CMonstorUnitFv", void, CMonstorUnit_SetKey, (Pointer<CMonstorUnit> self))
    {
        Frame<0x90> frame;
        World &w = world();
        int i = 0;
        Float choice2 = asFloat(keyChoices().choice2);
        *Pointer<uint64_t>(frame + 0x80) = *Pointer<uint64_t>(0x2917f0);
        *Pointer<uint32_t>(frame + 0x80 + 8) = choice2.bits;
        if (self->uraDungeon)
            return;
        int dunNumber = w.dunNumber;
        if (dunNumber == 2 && w.dunStatus->floor == 16)
            return;
        int i2 = 1;
        if (dunNumber == 1)
            i2 = 3;
        if (self->liveCount < 2)
            return;
        int i3 = 0;
        int n;
        for (;;)
        {
            int rand2 = rand();
            int liveCount = self->liveCount;
            int fptosi2 = fptosi(Float(liveCount) * Float(rand2) / 2.1474836e+09f);
            if (fptosi2 < 0 || fptosi2 >= liveCount)
                fptosi2 = 0;
            if (self->slots[fptosi2].state != -1)
            {
                int dunNumber2 = w.dunNumber;
                if (uint32_t(dunNumber2) < 7)
                {
                    jumpTable();
                    switch (dunNumber2)
                    {
                    case 0:
                        n = 195;
                        break;
                    case 1:
                        n = *Pointer<uint32_t>(i * 4 + (frame + 0) + 128);
                        break;
                    case 2:
                        n = 201;
                        break;
                    case 3:
                        n = 202;
                        break;
                    case 4:
                        n = 203;
                        break;
                    case 5:
                        n = 204;
                        break;
                    default:
                        n = 206;
                        break;
                    }
                }
                else
                    n = -1;
                if (self->slots[fptosi2].dropItem2 == -1 && self->slots[fptosi2].half0DA)
                {
                    printf(int(0x29cf10 /* "check ---> %d\n" */), int(CDngStatusData_SearchItemIndexNo(w.dunStatus, n)));
                    if (CDngStatusData_SearchItemIndexNo(w.dunStatus, n) < 0 && !CRandomItem_CheckItemNo(w.dunRandomItem, n))
                        self->slots[fptosi2].dropItem2 = n;
                    i++;
                    i2--;
                    if (i2 <= 0)
                        return;
                }
                i3++;
                if (i3 < 9999)
                    loopTurned();
                else
                {
                    self->slots[fptosi2].half0DA = 1;
                    loopTurned();
                }
            }
            else
                loopTurned();
        }
    }

    // void CMonstorUnit::SetupBaseModel(int, int, int, CDataAlloc2<1> *): a monster's base model set up.
    DC_FUNCTION(0x1dfe90, "SetupBaseModel__12CMonstorUnitFiiiP14CDataAlloc2<1>", int, CMonstorUnit_SetupBaseModel, (Pointer<CMonstorUnit> self, int a1, int a2, int a3, Pointer<CDataAlloc2> a4))
    {
        Frame<0x150> frame;
        Pointer<FrameAttributes> frameAttributes(frame + 0xe0);
        Pointer<FileSize> fileSize(frame + 0x14c);
        World &w = world();
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        sprintf(int(frame + 0xa0), int(0x29cfc0 /* "dun/monstor/%s.chr" */), int((MonstorTable + a2).address), a3, int(a4.address));
        LoadFile(frame + 0xa0, w.readBuffer, 0);
        wait_now_loading_vsync();
        CCharacter_InitializeTexAnime(AddressOf(self, baseModels[a1]), MonsterTexAnim, 320);
        callAt<void>(self->baseModels[a1].charas[0].vtable->loadPackData3, int(AddressOf(self, baseModels[a1]).address), int(w.readBuffer), int(0x29cfd8 /* "info.cfg" */), int(a4.address), 42, int(a4.address), 1, 0);
        CFrame_SetAttr(self->baseModels[a1].charas[0].rootFrame, frameAttributes, 1, 64);
        SetFrameAttr(self->baseModels[a1].charas[0].rootFrame, 1);
        for (int i = 0; turn(i < 3); i++)
        {
            if (MonstorTable[a2].partNames[i].name[0])
            {
                sprintf(int(frame + 0xa0), int(0x29cfc0 /* "dun/monstor/%s.chr" */), int(AddressOf(MonstorTable + a2, gap000[(i + 1) * 16]).address));
                LoadFile(frame + 0xa0, w.readBuffer, 0);
                wait_now_loading_vsync();
                callAt<void>(self->baseModels[a1].charas[i + 1].vtable->loadPackData, int(AddressOf(self, baseModels[a1].charas[i + 1]).address), int(w.readBuffer), int(0x29cfd8 /* "info.cfg" */), int(a4.address), int(a4.address));
                CFrame_SetAttr(self->baseModels[a1].charas[i + 1].rootFrame, frameAttributes, 1, 64);
                SetFrameAttr(self->baseModels[a1].charas[i + 1].rootFrame, 1);
            }
        }
        sprintf(int(frame + 0xa0), int(0x29cff0 /* "dun/monstor/%s.stb" */), int(AddressOf(MonstorTable + a2, gap040[0]).address));
        LoadFile(frame + 0xa0, w.readBuffer, fileSize);
        wait_now_loading_vsync();
        self->baseData[a1] = a4->base + (a4->used << 4);
        CDataAlloc2_1_Alloc(a4, (((fileSize->size >> 6) + 1) << 6) >> 4);
        memcpy(self->baseData[a1], w.readBuffer, fileSize->size);
        memcpy(int(AddressOf(self, params[a1]).address), (MonstorTable + a2).address, 156);
        int n = 2;
        if (MonstorTable[a2].half078 == 2)
            n = 6;
        int shot = MonstorTable[a2].shot;
        if (shot != -1)
        {
            int eFFECT_PACK_Entry = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, BtEntryEffectTbl->effects[shot], w.readBuffer, a3, a4, n);
            if (eFFECT_PACK_Entry == -1)
                printf(int(0x29d010 /* "******* ShotEntry Error !!***********\n" */));
            else
                self->params[a1].shot = eFFECT_PACK_Entry;
        }
        int shot2 = MonstorTable[a2].shot2;
        if (shot2 != -1)
        {
            int eFFECT_PACK_Entry = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, BtEntryEffectTbl->effects[shot2], w.readBuffer, a3, a4, n);
            if (eFFECT_PACK_Entry == -1)
                printf(int(0x29d010 /* "******* ShotEntry Error !!***********\n" */));
            else
                self->params[a1].shot2 = eFFECT_PACK_Entry;
        }
        self->baseModelCount++;
        return 1;
    }
    DC_WAITS(0x1dfe90);

    // void CMonstorUnit::Step(int): the monsters' frame: their moves, attacks, deaths and drops. The ABS gain's
    // instruction (0x1DF2A0) stays the port's cheats' hook.
    DC_FUNCTION(0x1dd540, "Step__12CMonstorUnitFi", void, CMonstorUnit_Step, (Pointer<CMonstorUnit> self, int a1))
    {
        Frame<0x180> frame;
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> vector2(frame + 0xa0);
        Pointer<BoxCorners> boxCorners(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xf0);
        Pointer<FVector> vector4(frame + 0x100);
        Pointer<FVector> vector5(frame + 0x120);
        Pointer<FVector> vector6(frame + 0x130);
        Pointer<FVector> vector7(frame + 0x140);
        Pointer<FVector> vector8(frame + 0x150);
        Pointer<FVector> vector9(frame + 0x160);
        Pointer<FVector> vector10(frame + 0x170);
        World &w = world();
        int currentUnit, currentUnit2;
        Pointer<MonsterModel> monsterModel;
        CMonstorUnit_CheckViewLevel(self);
        if (a1)
        {
            self->stepHeld = 1;
            return;
        }
        if (self->stepHeld)
        {
            for (int i = 0; turn(i < 16); i++)
            {
                if (self->slots[i].state == 2)
                {
                    self->slots[i].nextMotionFlags &= -5;
                    if (self->slots[i].nextMotionFlags == 2)
                    {
                        self->units[i].charas[0].motionNo = self->slots[i].nextMotion;
                        self->units[i].charas[0].motionFlags = 2;
                        self->units[i].charas[0].motionOverride = -1.0f;
                        Float nextMotionOverride = self->slots[i].nextMotionOverride;
                        if (nextMotionOverride >= 0.0f)
                            self->units[i].charas[0].motionOverride = nextMotionOverride;
                        for (int i2 = 0; turn(i2 < self->slots[i].partCount); i2++)
                        {
                            self->units[i].charas[i2 + 1].motionNo = self->slots[i].nextMotion;
                            self->units[i].charas[i2 + 1].motionFlags = 2;
                            self->units[i].charas[i2 + 1].motionOverride = -1.0f;
                            Float nextMotionOverride2 = self->slots[i].nextMotionOverride;
                            if (nextMotionOverride2 >= 0.0f)
                                self->units[i].charas[i2 + 1].motionOverride = nextMotionOverride2;
                        }
                    }
                    else
                    {
                        self->units[i].charas[0].motionNo = self->slots[i].nextMotion;
                        self->units[i].charas[0].motionFlags = 0;
                        self->units[i].charas[0].motionOverride = -1.0f;
                        Float nextMotionOverride = self->slots[i].nextMotionOverride;
                        if (nextMotionOverride >= 0.0f)
                            self->units[i].charas[0].motionOverride = nextMotionOverride;
                        for (int i2 = 0; turn(i2 < self->slots[i].partCount); i2++)
                        {
                            self->units[i].charas[i2 + 1].motionNo = self->slots[i].nextMotion;
                            self->units[i].charas[i2 + 1].motionFlags = 0;
                            self->units[i].charas[i2 + 1].motionOverride = -1.0f;
                            Float nextMotionOverride2 = self->slots[i].nextMotionOverride;
                            if (nextMotionOverride2 >= 0.0f)
                                self->units[i].charas[i2 + 1].motionOverride = nextMotionOverride2;
                        }
                    }
                }
            }
            self->stepHeld = 0;
        }
        btActStatus().wordA8 = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (self->slots[i].state == 2)
            {
                self->currentUnit = i;
                int currentUnit3 = self->currentUnit;
                if (self->slots[currentUnit3].half0F4)
                {
                    self->slots[currentUnit3].nextMotionFlags &= -5;
                    int currentUnit4 = self->currentUnit;
                    if (self->slots[currentUnit4].nextMotionFlags == 2)
                    {
                        self->units[currentUnit4].charas[0].motionNo = self->slots[currentUnit4].nextMotion;
                        self->units[currentUnit4].charas[0].motionFlags = 2;
                        self->units[currentUnit4].charas[0].motionOverride = -1.0f;
                        int currentUnit5 = self->currentUnit;
                        Float nextMotionOverride = self->slots[currentUnit5].nextMotionOverride;
                        if (nextMotionOverride >= 0.0f)
                            self->units[currentUnit5].charas[0].motionOverride = nextMotionOverride;
                        int i2 = 0;
                        for (;;)
                        {
                            int currentUnit6 = self->currentUnit;
                            if (i2 >= self->slots[currentUnit6].partCount)
                                break;
                            loopTurned();
                            self->units[currentUnit6].charas[i2 + 1].motionNo = self->slots[currentUnit6].nextMotion;
                            self->units[currentUnit6].charas[i2 + 1].motionFlags = 2;
                            self->units[currentUnit6].charas[i2 + 1].motionOverride = -1.0f;
                            int currentUnit7 = self->currentUnit;
                            Float nextMotionOverride2 = self->slots[currentUnit7].nextMotionOverride;
                            if (nextMotionOverride2 >= 0.0f)
                                self->units[currentUnit7].charas[i2 + 1].motionOverride = nextMotionOverride2;
                            i2++;
                        }
                    }
                    else
                    {
                        self->units[currentUnit4].charas[0].motionNo = self->slots[currentUnit4].nextMotion;
                        self->units[currentUnit4].charas[0].motionFlags = 0;
                        self->units[currentUnit4].charas[0].motionOverride = -1.0f;
                        int i2 = 0;
                        for (;;)
                        {
                            int currentUnit5 = self->currentUnit;
                            if (i2 >= self->slots[currentUnit5].partCount)
                                break;
                            loopTurned();
                            self->units[currentUnit5].charas[i2 + 1].motionNo = self->slots[currentUnit5].nextMotion;
                            self->units[currentUnit5].charas[i2 + 1].motionFlags = 0;
                            self->units[currentUnit5].charas[i2 + 1].motionOverride = -1.0f;
                            int currentUnit6 = self->currentUnit;
                            Float nextMotionOverride = self->slots[currentUnit6].nextMotionOverride;
                            if (nextMotionOverride >= 0.0f)
                                self->units[currentUnit6].charas[i2 + 1].motionOverride = nextMotionOverride;
                            i2++;
                        }
                    }
                    self->slots[self->currentUnit].half0F4 = 0;
                }
                int currentUnit4 = self->currentUnit;
                if (self->slots[currentUnit4].mimicState)
                {
                    if (self->uraDungeon)
                        self->slots[currentUnit4].bin2 = 180;
                    w.workBuffer->used = 0;
                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    self->slots[self->currentUnit].polys = n1_Alloc;
                    Pointer<MonsterModel> monsterModel2 = AddressOf(self, units[self->currentUnit]);
                    callAt<void>(monsterModel2->charas[0].vtable->getPositionPtr, int(monsterModel2.address), int(vector.address));
                    int setCollisionData2 = setCollisionData(w.nowDngMap, self->slots[self->currentUnit].polys, vector, 30.0f, 5.0f);
                    self->slots[self->currentUnit].polyCount = setCollisionData2;
                    int polyCount = self->slots[self->currentUnit].polyCount;
                    Float x4 = vector->x;
                    boxCorners->maxX = 30.0f + x4;
                    Float y4 = vector->y;
                    boxCorners->maxY = 80.0f + y4;
                    Float z = vector->z;
                    boxCorners->maxZ = 30.0f + z;
                    boxCorners->minX = x4 - 30.0f;
                    boxCorners->minY = y4 - 80.0f;
                    boxCorners->minZ = z - 30.0f;
                    for (int i2 = 0; turn(i2 < 16); i2++)
                    {
                        if (i2 != self->currentUnit && self->slots[i2].state == 2)
                        {
                            callAt<void>(self->units[i2].charas[0].vtable->getPositionPtr, int(AddressOf(self, units[i2]).address), int(frame + 0xe0));
                            CFrame_SetPosition(self->frame, frame + 0xe0);
                            Float f2 = 2.0f * (0.1f * self->slots[i2].collisionWidth);
                            CFrame_SetScale2(self->frame, f2, f2, f2);
                            int currentUnit5 = self->currentUnit;
                            int polyCount2 = self->slots[currentUnit5].polyCount;
                            int pickUpNearPoly = CFrame_PickUpNearPoly(self->frame, self->slots[currentUnit5].polys + polyCount2 * 80, boxCorners);
                            int currentUnit6 = self->currentUnit;
                            self->slots[currentUnit6].polyCount += pickUpNearPoly;
                        }
                    }
                    int polyCount2 = self->slots[self->currentUnit].polyCount;
                    if (polyCount2 >= 400)
                        printf(int(0x29cf88 /* "err %d\n" */), polyCount2);
                    int dmg = CMonstorUnit_CheckDmg(self);
                    if (dmg != 2)
                    {
                        if (dmg == 1)
                        {
                            int currentUnit5 = self->currentUnit;
                            CRunScript_run(AddressOf(self, scripts[currentUnit5]), 110);
                            self->word50[self->currentUnit] = 1;
                        }
                    }
                    else
                    {
                        int currentUnit5 = self->currentUnit;
                        CRunScript_run(AddressOf(self, scripts[currentUnit5]), 120);
                        self->word50[self->currentUnit] = 1;
                    }
                    int currentUnit5 = self->currentUnit;
                    if (self->slots[currentUnit5].timer08 > 0)
                    {
                        CMonstorUnit_PalletStep(self);
                        int currentUnit6 = self->currentUnit;
                        int muteki = self->slots[currentUnit6].muteki;
                        if (muteki > 0)
                            self->slots[currentUnit6].muteki = muteki - 1;
                    }
                    else
                    {
                        if (!self->word50[currentUnit5])
                        {
                            if (self->slots[currentUnit5].mimicState == 1)
                            {
                                CRunScript_run(AddressOf(self, scripts[currentUnit5]), 50);
                                self->slots[self->currentUnit].mimicState = -1;
                            }
                            else
                                CRunScript_run(AddressOf(self, scripts[currentUnit5]), 100);
                            self->word50[self->currentUnit] = 1;
                        }
                        else
                        {
                            CRunScript_resume(AddressOf(self, scripts[currentUnit5]));
                            int currentUnit6 = self->currentUnit;
                            if (self->scripts[currentUnit6].finished)
                                self->word50[currentUnit6] = 0;
                        }
                        Pointer<MonsterModel> monsterModel3 = AddressOf(self, units[self->currentUnit]);
                        callAt<void>(monsterModel3->charas[0].vtable->getPositionPtr, int(monsterModel3.address), int(vector.address));
                        int currentUnit6 = self->currentUnit;
                        if (self->slots[currentUnit6].push > 0.0f)
                        {
                            sceVu0CopyVector(int(AddressOf(self, slots[currentUnit6].dirX).address), int(AddressOf(self, slots[currentUnit6].vec170).address));
                            int currentUnit7 = self->currentUnit;
                            self->slots[currentUnit7].move = self->slots[currentUnit7].push;
                            int currentUnit8 = self->currentUnit;
                            self->slots[currentUnit8].push -= self->slots[currentUnit8].pushDecel;
                            int currentUnit9 = self->currentUnit;
                            if (self->slots[currentUnit9].push <= 0.0f)
                            {
                                self->slots[currentUnit9].push = 0.0f;
                                self->slots[self->currentUnit].move = 0.0f;
                            }
                        }
                        if (self->slots[self->currentUnit].colOff <= 0)
                            CMonstorUnit_MoveCheck2(self);
                        if (self->slots[self->currentUnit].colOff <= 0)
                            CMonstorUnit_MoveChecMonster(self);
                        self->slots[self->currentUnit].polyCount = polyCount;
                        int currentUnit7 = self->currentUnit;
                        Float move = self->slots[currentUnit7].move;
                        if (0.0f != move || (self->slots[currentUnit7].fall && 0.0f == move))
                        {
                            vector2->x = vector->x + 10.0f * self->slots[currentUnit7].dirX;
                            vector2->y = vector->y + 10.0f * self->slots[self->currentUnit].dirY;
                            vector2->z = vector->z + 10.0f * self->slots[self->currentUnit].dirZ;
                            vector->y += 5.0f;
                            vector2->y += 5.0f;
                            int currentUnit8 = self->currentUnit;
                            if (CheckHit(self->slots[currentUnit8].polys, self->slots[currentUnit8].polyCount, vector, vector2, frame + 0xb0, 0, 0) >= 0 && self->slots[self->currentUnit].colOff <= 0)
                            {
                                vector->y -= 5.0f;
                                self->slots[self->currentUnit].move = 0.0f;
                                Pointer<MonsterModel> monsterModel4 = AddressOf(self, units[self->currentUnit]);
                                callAt<void>(monsterModel4->charas[0].vtable->setPositionPtr, int(monsterModel4.address), int(vector.address));
                                goto L1;
                            }
                            vector->y -= 5.0f;
                            currentUnit = self->currentUnit;
                            if (self->slots[currentUnit].fall && self->slots[currentUnit].height > 0.0001f)
                            {
                                vector2->x = vector->x + self->slots[currentUnit].dirX * self->slots[currentUnit].move;
                                int currentUnit9 = self->currentUnit;
                                vector2->y = vector->y + (self->slots[currentUnit9].dirY * self->slots[currentUnit9].move - 0.2f);
                                int currentUnit10 = self->currentUnit;
                                vector2->z = vector->z + self->slots[currentUnit10].dirZ * self->slots[currentUnit10].move;
                            }
                            else
                            {
                                vector2->x = vector->x + self->slots[currentUnit].dirX * self->slots[currentUnit].move;
                                int currentUnit9 = self->currentUnit;
                                vector2->y = vector->y + self->slots[currentUnit9].dirY * self->slots[currentUnit9].move;
                                int currentUnit10 = self->currentUnit;
                                vector2->z = vector->z + self->slots[currentUnit10].dirZ * self->slots[currentUnit10].move;
                            }
                            monsterModel = AddressOf(self, units[self->currentUnit]);
                            callAt<void>(monsterModel->charas[0].vtable->setPositionPtr, int(monsterModel.address), int(vector2.address));
                            currentUnit2 = self->currentUnit;
                            if (self->slots[currentUnit2].fall && self->slots[currentUnit2].height > 0.0001f)
                            {
                                Float distVector2 = DistVector2(vector2, vector);
                                self->slots[self->currentUnit].move = distVector2;
                                vector2->x -= vector->x;
                                vector2->y -= vector->y;
                                vector2->z -= vector->z;
                                int currentUnit9 = self->currentUnit;
                                int n = currentUnit9 * 5;
                                sceVu0Normalize(self.address + n * 80 + 0x1e430, vector2.address);
                            }
                        L1:
                            Pointer<MonsterModel> monsterModel4 = AddressOf(self, units[self->currentUnit]);
                            callAt<void>(monsterModel4->charas[0].vtable->getPositionPtr, int(monsterModel4.address), int(vector3.address));
                            vector3->y += 5.0f;
                            int currentUnit9 = self->currentUnit;
                            if (CheckWidth(self->slots[currentUnit9].polys, self->slots[currentUnit9].polyCount, vector3, self->slots[currentUnit9].radius, vector4, 0))
                            {
                                vector4->y -= 5.0f;
                                Pointer<MonsterModel> monsterModel5 = AddressOf(self, units[self->currentUnit]);
                                callAt<void>(monsterModel5->charas[0].vtable->setPositionPtr, int(monsterModel5.address), int(vector4.address));
                            }
                        }
                        self->slots[self->currentUnit].height = 0.0f;
                        Pointer<MonsterModel> monsterModel4 = AddressOf(self, units[self->currentUnit]);
                        callAt<void>(monsterModel4->charas[0].vtable->getPositionPtr, int(monsterModel4.address), int(vector.address));
                        vector->y += 10.0f;
                        int currentUnit8 = self->currentUnit;
                        if (CheckHitVertical(self->slots[currentUnit8].polys, self->slots[currentUnit8].polyCount, vector, -130.0f, frame + 0xb0, 0) >= 0)
                        {
                            Float f2 = vector->y - 10.0f;
                            vector->y = f2;
                            Float f3 = asFloat(*Pointer<uint32_t>(frame + 0xb4));
                            if (f2 < f3)
                            {
                                vector->y = f3;
                                int currentUnit9 = self->currentUnit;
                                if (self->slots[currentUnit9].fall)
                                {
                                    self->slots[currentUnit9].dirY *= -1.0f;
                                    int currentUnit10 = self->currentUnit;
                                    Float dirY = self->slots[currentUnit10].dirY;
                                    if (dirY > 0.0f)
                                    {
                                        self->slots[currentUnit10].move *= 0.5f * (2.0f - dirY);
                                        int currentUnit11 = self->currentUnit;
                                        if (self->slots[currentUnit11].move < 0.2f)
                                            self->slots[currentUnit11].move = 0.0f;
                                    }
                                }
                            }
                            self->slots[self->currentUnit].height = vector->y - asFloat(*Pointer<uint32_t>(frame + 0xb4));
                            self->slots[self->currentUnit].groundY.bits = *Pointer<uint32_t>(frame + 0xb4);
                            int currentUnit9 = self->currentUnit;
                            if (self->slots[currentUnit9].fall)
                            {
                                callAt<void>(self->units[currentUnit9].charas[0].vtable->setPositionPtr, int(AddressOf(self, units[currentUnit9]).address), int(vector.address));
                                int currentUnit10 = self->currentUnit;
                                if (!self->slots[currentUnit10].gravity)
                                    callAt<void>(self->units[currentUnit10].charas[0].vtable->setPositionPtr, int(AddressOf(self, units[currentUnit10]).address), int(frame + 0xb0));
                            }
                        }
                        int currentUnit9 = self->currentUnit;
                        if (0.0f != self->slots[currentUnit9].rotation)
                        {
                            callAt<void>(self->units[currentUnit9].charas[0].vtable->getPositionPtr, int(AddressOf(self, units[currentUnit9]).address), int(frame + 0x110));
                            Pointer<MonsterModel> monsterModel5 = AddressOf(self, units[self->currentUnit]);
                            callAt<void>(monsterModel5->charas[0].vtable->getRotationPtr, int(monsterModel5.address), int(vector5.address));
                            int currentUnit10 = self->currentUnit;
                            int n = currentUnit10 * 5;
                            sceVu0SubVector(vector6.address, self.address + n * 80 + 0x1e440, frame + 0x110);
                            Float atan2f2 = atan2f(vector6->x, vector6->z);
                            Float y5 = vector5->y;
                            Float rotation = self->slots[self->currentUnit].rotation;
                            vector5->y = AngleInterpolate(y5, atan2f2, rotation, 0);
                            Pointer<MonsterModel> monsterModel6 = AddressOf(self, units[self->currentUnit]);
                            callAt<void>(monsterModel6->charas[0].vtable->setRotationPtr, int(monsterModel6.address), int(vector5.address), Float(y5), Float(atan2f2), Float(rotation));
                            if (!AngleCmp(vector5->y, atan2f2, 0.05235988f))
                                self->slots[self->currentUnit].rotation = 0.0f;
                        }
                        int currentUnit10 = self->currentUnit;
                        int muteki = self->slots[currentUnit10].muteki;
                        if (muteki > 0)
                            self->slots[currentUnit10].muteki = muteki - 1;
                        int currentUnit11 = self->currentUnit;
                        int colOff = self->slots[currentUnit11].colOff;
                        if (colOff > 0)
                            self->slots[currentUnit11].colOff = colOff - 1;
                        int currentUnit12 = self->currentUnit;
                        if (self->shots[currentUnit12].state == 2)
                        {
                            int shot = self->slots[currentUnit12].shot;
                            Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                            CSHOT_EFFECT_Set(AddressOf(dunMonsterData, effects[shot]), AddressOf(self, shots[currentUnit12].vec10[0]), AddressOf(self, shots[currentUnit12]), -1, -1, 0, 0, -1);
                            dunMonsterData->lastEffect = shot;
                            CSHOT_EFFECT_PACK_SetUserID2(w.dunMonsterData, self->currentUnit);
                            int dmg2 = self->shots[self->currentUnit].dmg;
                            if (dmg2 != -1)
                                CSHOT_EFFECT_PACK_SetDmg(w.dunMonsterData, dmg2);
                            self->shots[self->currentUnit].state = 0;
                        }
                        int currentUnit13 = self->currentUnit;
                        if (self->shots2[currentUnit13].state == 2)
                        {
                            int shot2 = self->slots[currentUnit13].shot2;
                            Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                            CSHOT_EFFECT_Set(AddressOf(dunMonsterData, effects[shot2]), AddressOf(self, shots2[currentUnit13].vec10[0]), AddressOf(self, shots2[currentUnit13]), -1, -1, 0, 0, -1);
                            dunMonsterData->lastEffect = shot2;
                            CSHOT_EFFECT_PACK_SetUserID2(w.dunMonsterData, self->currentUnit);
                            int dmg2 = self->shots2[self->currentUnit].dmg;
                            if (dmg2 != -1)
                                CSHOT_EFFECT_PACK_SetDmg(w.dunMonsterData, dmg2);
                            self->shots2[self->currentUnit].state = 0;
                        }
                        CMonstorUnit_PalletStep(self);
                        CMonstorUnit_SoundCheck(self);
                        if (self->slots[self->currentUnit].state == -1)
                        {
                            Pointer<CDngStatusData> dunStatus = w.dunStatus;
                            int chara2 = dunStatus->chara;
                            int weaponSlots = Pointer<CDngStatusData>(chara2 + dunStatus.address)->weaponSlots[0];
                            int n = 0;
                            if (!CDngStatusData_CheckDefaultWeapon(dunStatus, chara2))
                                n = 1;
                            if (dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
                                n = 1;
                            if (self->slots[self->currentUnit].killedBy == chara2 && !n)
                            {
                                int weaponMaxExp = GetWeaponMaxExp(AddressOf(dunStatus, charaWeapons[chara2].weapons[weaponSlots]));
                                int currentUnit14 = self->currentUnit;
                                int points = self->slots[currentUnit14].points;
                                if (self->uraDungeon)
                                    points = points << 1;
                                if (self->work[currentUnit14].hitStatus & 8192)
                                    points = fptosi(Float(points) * 1.2f);
                                if (w.dunStatus->limitZone == 10)
                                {
                                    dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs -= points;
                                    if (dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs <= 0)
                                        dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs = 0;
                                }
                                else
                                {
                                    int n2 = portSite(0x1df2a0, {{7, uint32_t(points)}, {19, uint32_t(int(AddressOf(dunStatus, charaWeapons[chara2].weapons[weaponSlots]).address))}}, 7);
                                    int abs2 = dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs;
                                    if (abs2 < weaponMaxExp)
                                    {
                                        int n3 = abs2 + n2;
                                        if (n3 >= weaponMaxExp)
                                        {
                                            dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs = weaponMaxExp;
                                            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId);
                                            dngMessMan().itemValue1 = dunStatus->charaWeapons[chara2].weapons[weaponSlots].level;
                                            dngMessMan().messageId = 150;
                                            dngMessMan().framesLeft = 480;
                                            dngMessMan().altWindow = 0;
                                            dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs = weaponMaxExp;
                                        }
                                        else
                                            dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs = n3;
                                    }
                                }
                            }
                            if (self->work[self->currentUnit].hitStatus & 16)
                                CUserStatus_AddDrink(w.dunStatus, chara2, 10, 255.0f);
                            int currentUnit14 = self->currentUnit;
                            if (self->slots[currentUnit14].dropItem > 0)
                            {
                                callAt<void>(self->units[currentUnit14].charas[0].vtable->getPositionPtr, int(AddressOf(self, units[currentUnit14]).address), int(vector7.address));
                                vector7->x += 1.5f;
                                vector7->y -= self->slots[self->currentUnit].height;
                                vector7->x += 1.5f;
                                CRandomItem_Set(w.dunRandomItem, vector7, 1, self->slots[self->currentUnit].dropItem, -1);
                                self->slots[self->currentUnit].dropChance = 0;
                            }
                            int currentUnit15 = self->currentUnit;
                            if (self->slots[currentUnit15].half040 != 2 && self->slots[currentUnit15].half0DA)
                            {
                                printf(int(0x29cf90 /* "************ item = %d ************ \n" */), int(self->slots[currentUnit15].dropItem2));
                                int currentUnit16 = self->currentUnit;
                                if (self->slots[currentUnit16].dropItem2 == -1 && self->slots[currentUnit16].item0E0 != -1 && 100.0f * Float(rand()) / 2.1474836e+09f < 10.0f)
                                {
                                    int currentUnit17 = self->currentUnit;
                                    self->slots[currentUnit17].dropItem2 = uint16_t(self->slots[currentUnit17].item0E0);
                                }
                                int dropItem2 = self->slots[self->currentUnit].dropItem2;
                                if (dropItem2 != -1)
                                {
                                    if (SetGateKeyStack(dropItem2))
                                    {
                                        Pointer<MonsterModel> monsterModel5 = AddressOf(self, units[self->currentUnit]);
                                        callAt<void>(monsterModel5->charas[0].vtable->getPositionPtr, int(monsterModel5.address), int(vector8.address));
                                        vector8->y -= self->slots[self->currentUnit].height;
                                        CRandomItem_Set(w.dunRandomItem, vector8, 1, -1, self->slots[self->currentUnit].dropItem2);
                                    }
                                }
                                else
                                {
                                    int selectAttachi = CMonstorUnit_SelectAttachi(self);
                                    int currentUnit17 = self->currentUnit;
                                    if (self->slots[currentUnit17].killedBy == 0xffffffff && selectAttachi != -1)
                                    {
                                        callAt<void>(self->units[currentUnit17].charas[0].vtable->getPositionPtr, int(AddressOf(self, units[currentUnit17]).address), int(vector9.address), int(currentUnit17 * 400));
                                        vector9->y -= self->slots[self->currentUnit].height;
                                        CRandomItem_Set(w.dunRandomItem, vector9, 1, -1, selectAttachi);
                                        self->slots[self->currentUnit].dropItem2 = selectAttachi;
                                    }
                                    else
                                        self->slots[currentUnit17].dropItem2 = -1;
                                }
                                if (self->slots[self->currentUnit].dropItem2 == -1)
                                {
                                    int fptosi2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                                    int currentUnit17 = self->currentUnit;
                                    if (fptosi2 < self->slots[currentUnit17].dropChance)
                                    {
                                        int dropAmount = self->slots[currentUnit17].dropAmount;
                                        Float f2 = Float(dropAmount) * Float(rand()) / 2.0f / 2.1474836e+09f;
                                        int dptoli2 = dropAmount + fptosi(f2);
                                        int hitStatus = self->work[currentUnit17].hitStatus;
                                        if (hitStatus & 2)
                                            dptoli2 = dptoli2 << 1;
                                        if (hitStatus & 4 && dptoli2 >= 2)
                                            dptoli2 = dptoli(dpmul(litodp(dptoli2), 0x3fe0000000000000));
                                        callAt<void>(self->units[currentUnit17].charas[0].vtable->getPositionPtr, int(AddressOf(self, units[currentUnit17]).address), int(vector10.address), Float(f2));
                                        vector10->y -= self->slots[self->currentUnit].height;
                                        CRandomItem_Set(w.dunRandomItem, vector10, 1, dptoli2, -1);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // void CMonstorUnit::CheckDmg(): the monsters hit: the damage, its elements, the hit values shown. The HP's
    // subtraction (0x1DC3F4) stays the port's cheats' hook.
    DC_FUNCTION(0x1d9f10, "CheckDmg__12CMonstorUnitFv", int, CMonstorUnit_CheckDmg, (Pointer<CMonstorUnit> self))
    {
        Frame<0x270> frame;
        Pointer<FVector> vector(frame + 0x110);
        Pointer<FVector> vector2(frame + 0x120);
        Pointer<FVector> vector3(frame + 0x1d0);
        Pointer<FVector> vector4(frame + 0x1e0);
        Pointer<FVector> vector5(frame + 0x1f0);
        Pointer<FVector> vector6(frame + 0x210);
        Pointer<FVector> vector7(frame + 0x220);
        Pointer<FVector> vector8(frame + 0x230);
        World &w = world();
        int n = 0;
        int n2 = 0;
        if (self->slots[self->currentUnit].timer08 <= 0)
        {
            for (int i = 0; turn(i < 16); i++)
            {
                int currentUnit = self->currentUnit;
                if (self->dmgCols[currentUnit].used[i])
                {
                    Float motionFrame = self->units[currentUnit].charas[0].motionFrame;
                    if (self->dmgCols[currentUnit].frameFrom[i] < motionFrame && self->dmgCols[currentUnit].frameTo[i] > motionFrame)
                    {
                        int damage = self->dmgCols[currentUnit].damage[i];
                        if (self->slots[currentUnit].bin2 > 0)
                            damage = damage << 1;
                        Float radius = self->dmgCols[currentUnit].radius[i];
                        int set = CCollisionData_Set(w.dunCollision, AddressOf(self, dmgCols[currentUnit].pos[i]), damage, 2, radius, 0.0f, 1, self->dmgCols[currentUnit].kind[i], self->dmgCols[currentUnit].attribute[i], 0);
                        int currentUnit2 = self->currentUnit;
                        Pointer<CCollisionData> dunCollision = w.dunCollision;
                        dunCollision->entries[dunCollision->lastSet].tagKind = currentUnit2 * 5 + 200;
                        dunCollision->entries[dunCollision->lastSet].tagId = i;
                        int currentUnit3 = self->currentUnit;
                        if (self->dmgCols[currentUnit3].kind[i] == 3)
                        {
                            Float knockAngle = self->dmgCols[currentUnit3].knockAngle[i];
                            if (0.0f == knockAngle)
                            {
                                sceVu0CopyVector(vector.address, 0x1ea1d30);
                                Pointer<MonsterModel> monsterModel = AddressOf(self, units[self->currentUnit]);
                                callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(vector2.address), Float(radius), Float(0.0f));
                                vector->x -= vector2->x;
                                vector->y = 0.0f;
                                vector->z -= vector2->z;
                                vector->w = 1.0f;
                                sceVu0Normalize(vector.address, vector.address);
                                int dunCollision2 = w.dunCollision.address;
                                sceVu0Normalize(frame + 0x250, vector.address);
                                sceVu0ScaleVectorXYZ(dunCollision2 + set * 160 + 32, frame + 0x250, 1.0f);
                            }
                            else
                            {
                                if (knockAngle >= 180.0f)
                                    knockAngle -= 360.0f;
                                int n3 = callAt<int>(self->units[currentUnit3].charas[0].vtable->getRotation, int(AddressOf(self, units[currentUnit3]).address), Float(radius), Float(0.0f));
                                Float f2 = 0.017453292f * knockAngle + asFloat(*Pointer<uint32_t>(n3 + 4));
                                if (f2 > 6.2831855f)
                                    f2 -= 6.2831855f;
                                if (f2 < -3.1415927f)
                                    f2 += 6.2831855f;
                                *Pointer<Quad>(frame + 0x130) = *Pointer<Quad>(0x291820);
                                sceVu0UnitMatrix(frame + 0x180);
                                sceVu0RotMatrixY(frame + 0x140, frame + 0x180, f2);
                                sceVu0ApplyMatrix(frame + 0x130, frame + 0x140, frame + 0x130);
                                int dunCollision2 = w.dunCollision.address;
                                sceVu0Normalize(frame + 0x260, frame + 0x130);
                                sceVu0ScaleVectorXYZ(dunCollision2 + set * 160 + 32, frame + 0x260, 1.0f);
                            }
                        }
                    }
                }
            }
        }
        int currentUnit = self->currentUnit;
        if (self->slots[currentUnit].life <= 0)
        {
            if (self->slots[currentUnit].timer08 > 0)
            {
                self->slots[currentUnit].timer08 = 0;
                self->slots[self->currentUnit].half0F4 = 1;
            }
            return 0;
        }
        self->slots[currentUnit].dmgId = -1;
        int currentUnit2 = self->currentUnit;
        if (self->slots[currentUnit2].timer08 > 0)
        {
            self->slots[currentUnit2].tintR = 160.0f;
            self->slots[self->currentUnit].tintG = 160.0f;
            self->slots[self->currentUnit].tintB = 160.0f;
            self->slots[self->currentUnit].tintOn = 1;
            int currentUnit3 = self->currentUnit;
            self->slots[currentUnit3].timer08--;
            int currentUnit4 = self->currentUnit;
            if (!self->slots[currentUnit4].timer08)
                self->slots[currentUnit4].half0F4 = 1;
        }
        int currentUnit3 = self->currentUnit;
        if (self->slots[currentUnit3].timer14 > 0)
        {
            self->slots[currentUnit3].tintR = 25.0f;
            self->slots[self->currentUnit].tintG = 37.5f;
            self->slots[self->currentUnit].tintB = 63.75f;
            self->slots[self->currentUnit].tintOn = 1;
        }
        int currentUnit4 = self->currentUnit;
        if (self->slots[currentUnit4].bin2 > 0)
        {
            self->slots[currentUnit4].tintR = 127.5f;
            self->slots[self->currentUnit].tintG = 80.0f;
            self->slots[self->currentUnit].tintB = 15.0f;
            self->slots[self->currentUnit].tintOn = 1;
            int currentUnit5 = self->currentUnit;
            self->slots[currentUnit5].bin2--;
        }
        int currentUnit5 = self->currentUnit;
        if (self->slots[currentUnit5].timer0C > 0)
        {
            self->slots[currentUnit5].tintR = 47.0f;
            self->slots[self->currentUnit].tintG = 0.5f;
            self->slots[self->currentUnit].tintB = 63.75f;
            self->slots[self->currentUnit].tintOn = 1;
            int currentUnit6 = self->currentUnit;
            self->slots[currentUnit6].timer0C--;
            int currentUnit7 = self->currentUnit;
            if (!self->slots[currentUnit7].timer0C)
            {
                self->slots[currentUnit7].timer0C = 180;
                int currentUnit8 = self->currentUnit;
                Float f2 = 0.1f * Float(self->slots[currentUnit8].maxLife);
                self->slots[currentUnit8].life -= fptosi(f2);
                n = 1;
                int currentUnit9 = self->currentUnit;
                if (self->slots[currentUnit9].life <= 0)
                {
                    self->slots[currentUnit9].life = 0;
                    self->liveCount--;
                    n = 2;
                    CDngStatusData_AddKills(w.dunStatus);
                }
                Pointer<MonsterModel> monsterModel = AddressOf(self, units[self->currentUnit]);
                callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(frame + 0x1c0), Float(f2));
                *Pointer<uint32_t>(frame + 0x1c4) = (asFloat(*Pointer<uint32_t>(frame + 0x1c4)) + self->units[self->currentUnit].charas[0].shopTalkScale).bits;
                int fptosi2 = fptosi(f2);
                HitValueEntry(w.dunHitValues, frame + 0x1c0, fptosi2, 0, 0);
            }
        }
        int currentUnit6 = self->currentUnit;
        if (self->slots[currentUnit6].muteki > 0)
            return n;
        self->slots[currentUnit6].wordE4 = 0;
        uint32_t n3 = 0;
        int n4;
        int i;
        int i2;
        for (;;)
        {
            if (int(n3) >= 16)
                return n;
            loopTurned();
            int currentUnit7 = self->currentUnit;
            if (self->work[currentUnit7].used[int(n3)])
            {
                int n5 = 1;
                Float frameFrom = self->work[currentUnit7].frameFrom[int(n3)];
                if (0.0f != frameFrom)
                {
                    Float motionFrame = self->units[currentUnit7].charas[0].motionFrame;
                    if (frameFrom >= motionFrame || self->work[currentUnit7].frameTo[int(n3)] < motionFrame)
                        n5 = 0;
                }
                if (n5)
                {
                    Float radius = self->work[currentUnit7].radius[int(n3)];
                    n4 = n3 << 4;
                    int n6 = currentUnit7 * 1296 + self.address + n4 + 0x55250;
                    Pointer<CCollisionData> dunCollision = w.dunCollision;
                    i = 0;
                    for (;;)
                    {
                        if (i >= 96)
                        {
                            i = -1;
                            break;
                        }
                        loopTurned();
                        if (dunCollision->used[i] && dunCollision->entries[i].targetMask & 2 && dunCollision->entries[i].hitTimer == dunCollision->entries[i].hitInterval)
                        {
                            Float distVector2 = DistVector2(n6, AddressOf(dunCollision, entries[i]));
                            if (distVector2 <= radius + dunCollision->entries[i].radius)
                                break;
                        }
                        i++;
                    }
                    int n7 = 0;
                    if (i != -1)
                    {
                        Pointer<CollisionEntry> dunCollision2 = w.dunCollision.as<CollisionEntry>();
                        int ownerUnit = dunCollision2[i].ownerUnit;
                        int currentUnit8 = self->currentUnit;
                        if (ownerUnit == currentUnit8)
                            n7 = 1;
                        if (ownerUnit != -1 && ownerUnit != currentUnit8)
                        {
                            Float f2 = 100.0f * Float(rand()) / 2.1474836e+09f;
                            if (dunCollision2[i].attribute & 4096)
                            {
                                int currentUnit9 = self->currentUnit;
                                if (f2 < Float(self->slots[currentUnit9].statusChance) && !self->slots[currentUnit9].bin2)
                                {
                                    self->slots[currentUnit9].bin2 = 1800;
                                    self->slots[self->currentUnit].timer0C = 0;
                                    self->slots[self->currentUnit].timer14 = 0;
                                    SndSePlay(111, -1, 0);
                                }
                            }
                            n7 = 1;
                        }
                    }
                    if (i != -1 && !n7)
                    {
                        for (int i3 = 0; turn(i3 < 3); i3++)
                        {
                            int currentUnit8 = self->currentUnit;
                            if (self->guards[currentUnit8].used[i3])
                            {
                                Float motionFrame = self->units[currentUnit8].charas[0].motionFrame;
                                if (self->guards[currentUnit8].frameFrom[i3] <= motionFrame && self->guards[currentUnit8].frameTo[i3] >= motionFrame)
                                {
                                    int n8 = i * 160;
                                    Pointer<CollisionEntry> collisionEntry(w.dunCollision.address + n8);
                                    if (collisionEntry->kickBackKind == 2)
                                    {
                                        callAt<void>(self->units[currentUnit8].charas[0].vtable->getPositionPtr, int(AddressOf(self, units[currentUnit8]).address), int(vector3.address), i3);
                                        sceVu0CopyVector(vector4.address, int(AddressOf(collisionEntry, kickBackX).address));
                                        vector3->y = 0.0f;
                                        vector4->y = 0.0f;
                                        int currentUnit9 = self->currentUnit;
                                        int n9 = currentUnit9 * 5;
                                        sceVu0SubVector(self.address + n9 * 80 + 0x1e540, vector3.address, vector4.address);
                                        int currentUnit10 = self->currentUnit;
                                        int n10 = currentUnit10 * 5;
                                        int n11 = self.address + n10 * 80 + 0x1e540;
                                        sceVu0Normalize(n11, n11);
                                        int currentUnit11 = self->currentUnit;
                                        self->slots[currentUnit11].push = 1.5f * collisionEntry->word90 * self->slots[currentUnit11].pushScale;
                                        int currentUnit12 = self->currentUnit;
                                        self->slots[currentUnit12].pushDecel = 1.5f * collisionEntry->word94 * self->slots[currentUnit12].pushScale;
                                    }
                                    Pointer<CollisionEntry> collisionEntry2(n8 + w.dunCollision.address);
                                    int tagKind = collisionEntry2->tagKind;
                                    if (!collisionEntry2->tagId && (!tagKind || tagKind == 2 || tagKind == 4))
                                        SwordDmgCheck1.from(0x1dae9c, n8)(0.1f, self->slots[self->currentUnit].half092);
                                    vector5->x = 0.0f;
                                    vector5->y = 2.5f;
                                    vector5->z = 0.0f;
                                    vector5->w = 1.0f;
                                    int currentUnit9 = self->currentUnit;
                                    int monDmgKind = w.monDmgKind;
                                    int n9 = monDmgKind * 17;
                                    int n10 = currentUnit9 * 9;
                                    CHitMark_Set(HitMark + n9 * 96, self.address + n10 * 144 + n4 + 0x55250, vector5, 2, 0.8f, 0.005f, 0.02f, 1.3f, 32, self->slots[currentUnit9].groundY);
                                    int currentUnit10 = self->currentUnit;
                                    int n11 = currentUnit10 * 9;
                                    Pointer<CHitPointMark> hitPointMark = (HitPointMark + w.monDmgKind * 32).as<CHitPointMark>();
                                    sceVu0CopyVector(hitPointMark.address, self.address + n11 * 144 + n4 + 0x55250);
                                    hitPointMark->shown = 1;
                                    hitPointMark->blink = 0;
                                    hitPointMark->timer = 16;
                                    SndSePlay(162, -1, 0);
                                    n7 = 1;
                                    i3 = 3;
                                }
                            }
                        }
                    }
                    i2 = -1;
                    if (i != -1 && !n7)
                        break;
                }
            }
            n3++;
        }
        uint32_t n5 = int(AddressOf(w.dunCollision, entries[i]).address);
        self->work[self->currentUnit].word500 = n3;
        Pointer<CollisionEntry> collisionEntry = AddressOf(w.dunCollision, entries[i]);
        int tagId = collisionEntry->tagId;
        int tagKind = collisionEntry->tagKind;
        if (tagKind != -1)
            i2 = tagKind * 10;
        if (tagId != -1)
            i2 += tagId;
        self->slots[self->currentUnit].dmgId = i2;
        self->work[self->currentUnit].hitStatus = w.dunCollision->entries[i].word6C;
        uint32_t attribute = w.dunCollision->entries[i].attribute;
        printf(int(0x29cf68 /* "element = %d\n" */), attribute);
        int n6 = attribute;
        Pointer<WeaponHave> weaponHave;
        if (n6 != 16)
        {
            if (n6 != 8)
            {
                if (n6 != 4)
                {
                    if (n6 != 2)
                    {
                        if (n6 != 1)
                            weaponHave = Pointer<WeaponHave>(5);
                        else
                            weaponHave = nullptr;
                    }
                    else
                        weaponHave = Pointer<WeaponHave>(1);
                }
                else
                    weaponHave = Pointer<WeaponHave>(2);
            }
            else
                weaponHave = Pointer<WeaponHave>(3);
        }
        else
            weaponHave = Pointer<WeaponHave>(4);
        self->slots[self->currentUnit].wordC8 = weaponHave;
        int currentUnit7 = self->currentUnit;
        if (self->slots[currentUnit7].stealItem != -1 && self->work[currentUnit7].hitStatus & 128)
        {
            Float f2 = 100.0f * Float(rand()) / 2.1474836e+09f;
            if (fptosi(f2) < 10 && !CDngStatusData_CheckItemGet(w.dunStatus, self->slots[self->currentUnit].stealItem))
            {
                Pointer<MonsterModel> monsterModel = AddressOf(self, units[self->currentUnit]);
                callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(frame + 0x200), Float(f2));
                *Pointer<uint32_t>(frame + 0x204) = (asFloat(*Pointer<uint32_t>(frame + 0x204)) + 12.0f).bits;
                CStealItem_Set(StealItem, frame + 0x200, self->slots[self->currentUnit].stealItem);
                self->slots[self->currentUnit].stealItem = -1;
            }
        }
        int tagKind2 = w.dunCollision->entries[i].tagKind;
        if (!tagKind2 || tagKind2 == 2 || tagKind2 == 4)
            SwordDmgCheck1.from(0x1db390, i * 160)(1.0f, self->slots[self->currentUnit].half092);
        n = 1;
        int n7 = 0;
        int dunNumber = w.dunNumber;
        if (!dunNumber && w.dunStatus->floor == 14)
            n7 = 1;
        if (dunNumber == 5 && w.dunStatus->floor == 24)
            n7 = 1;
        if (!n7)
        {
            if (tagKind == 5 && w.dunCollision->entries[i].tagId == 6)
                n = 0;
            if (tagKind == 1)
                n = 0;
        }
        Pointer<CollisionEntry> collisionEntry2 = AddressOf(w.dunCollision, entries[i]);
        if (collisionEntry2->kickBackKind == 2)
        {
            Pointer<MonsterModel> monsterModel = AddressOf(self, units[self->currentUnit]);
            callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(vector6.address));
            sceVu0CopyVector(vector7.address, int(AddressOf(collisionEntry2, kickBackX).address));
            vector6->y = 0.0f;
            vector7->y = 0.0f;
            int currentUnit8 = self->currentUnit;
            int n8 = currentUnit8 * 5;
            sceVu0SubVector(self.address + n8 * 80 + 0x1e540, vector6.address, vector7.address);
            int currentUnit9 = self->currentUnit;
            int n9 = currentUnit9 * 5;
            int n10 = self.address + n9 * 80 + 0x1e540;
            sceVu0Normalize(n10, n10);
            int currentUnit10 = self->currentUnit;
            self->slots[currentUnit10].push = collisionEntry2->word90 * self->slots[currentUnit10].pushScale;
            int currentUnit11 = self->currentUnit;
            self->slots[currentUnit11].pushDecel = collisionEntry2->word94 * self->slots[currentUnit11].pushScale;
        }
        vector8->x = 0.0f;
        vector8->y = 1.1f;
        vector8->z = 0.0f;
        vector8->w = 1.0f;
        int currentUnit8 = self->currentUnit;
        int monDmgKind = w.monDmgKind;
        int n8 = monDmgKind * 17;
        int n9 = currentUnit8 * 9;
        CHitMark_Set(HitMark + n8 * 96, self.address + n9 * 144 + n4 + 0x55250, vector8, 0, 0.5f, 0.01f, 0.02f, 1.0f, 32, self->slots[currentUnit8].groundY);
        int currentUnit9 = self->currentUnit;
        int n10 = currentUnit9 * 9;
        uint32_t n11 = (HitPointMark + w.monDmgKind * 32).address;
        sceVu0CopyVector(n11, self.address + n10 * 144 + n4 + 0x55250);
        Pointer<CHitPointMark>(n11)->shown = 1;
        Pointer<CHitPointMark>(n11)->blink = 0;
        Pointer<CHitPointMark>(n11)->timer = 16;
        int monDmgKind2 = w.monDmgKind;
        if (monDmgKind2 == 15)
            w.monDmgKind = 0;
        else
            w.monDmgKind = monDmgKind2 + 1;
        if (int(weaponHave.address) < 5)
        {
            int dunStatus = w.dunStatus.address;
            int weaponSlots = Pointer<CDngStatusData>(tagKind + dunStatus)->weaponSlots[0];
            Float f2 = Float(Pointer<WeaponHave>(Member(WeaponHave, element, uint32_t(dunStatus + tagKind * 2728 + weaponSlots * 248 + 17698)))->elementValues[dunStatus + tagKind * 2728 + weaponSlots * 248 + 17676]);
            if (!w.monDmgStaticSet)
            {
                w.monDmgStatic = 0;
                w.monDmgStaticSet = 1;
            }
            int currentUnit10 = self->currentUnit;
            int n12 = currentUnit10 * 9;
            int n13 = self.address + n12 * 144 + n4 + 0x55250;
            int monDmgStatic = w.monDmgStatic;
            CWeaponElement_Set(CWeaponElFx + monDmgStatic * 1984, n13, n13, f2, weaponHave.address, self->slots[currentUnit10].radius);
            int monDmgStatic2 = w.monDmgStatic;
            if (monDmgStatic2 >= 3)
                w.monDmgStatic = 0;
            else
                w.monDmgStatic = monDmgStatic2 + 1;
        }
        Float f2 = 100.0f * Float(rand()) / 2.1474836e+09f;
        if (self->work[self->currentUnit].hitStatus & 32)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 10.0f)
            {
                int currentUnit10 = self->currentUnit;
                if (f2 < Float(self->slots[currentUnit10].statusChance))
                {
                    self->slots[currentUnit10].timer0C = 180;
                    self->slots[self->currentUnit].timer14 = 0;
                    goto L1;
                }
            }
            if (tagKind == -1)
                n2 = 1;
        }
    L1:
        if (self->work[self->currentUnit].hitStatus & 64)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 4.0f)
            {
                int currentUnit10 = self->currentUnit;
                if (f2 < Float(self->slots[currentUnit10].statusChance))
                {
                    if (self->slots[currentUnit10].timer08 > 0)
                    {
                        self->slots[currentUnit10].timer08 = 0;
                        goto L2;
                    }
                    self->slots[currentUnit10].timer08 = 300;
                    self->slots[self->currentUnit].timer0C = 0;
                    self->slots[self->currentUnit].timer14 = 0;
                    self->slots[self->currentUnit].bin2 = 0;
                    self->slots[self->currentUnit].move = 0.0f;
                    goto L2;
                }
            }
            if (tagKind == -1)
                n2 = 1;
        }
    L2:
        int currentUnit10 = self->currentUnit;
        int statusChance = self->slots[currentUnit10].statusChance;
        Float f3;
        if (!statusChance)
            f3 = 100.0f;
        else
            f3 = 0.0f;
        if (Pointer<CollisionEntry>(n5)->attribute & 512)
        {
            if (f3 < Float(statusChance))
            {
                if (!self->slots[currentUnit10].timer08 && !self->slots[currentUnit10].bin2)
                {
                    self->slots[currentUnit10].timer0C = 180;
                    self->slots[self->currentUnit].timer14 = 0;
                }
            }
            else if (tagKind == -1)
                n2 = 1;
        }
        if (Pointer<CollisionEntry>(n5)->attribute & 256)
        {
            int currentUnit11 = self->currentUnit;
            if (f3 < Float(self->slots[currentUnit11].statusChance))
            {
                if (self->slots[currentUnit11].timer08 <= 0)
                {
                    self->slots[currentUnit11].timer08 = 300;
                    self->slots[self->currentUnit].timer0C = 0;
                    self->slots[self->currentUnit].timer14 = 0;
                    self->slots[self->currentUnit].bin2 = 0;
                    self->slots[self->currentUnit].move = 0.0f;
                }
                else
                    self->slots[currentUnit11].timer08 = 0;
            }
            else if (tagKind == -1)
                n2 = 1;
        }
        if (Pointer<CollisionEntry>(n5)->attribute & 2048)
        {
            int currentUnit11 = self->currentUnit;
            if (f3 < Float(self->slots[currentUnit11].statusChance))
            {
                if (!self->slots[currentUnit11].timer08 && !self->slots[currentUnit11].timer0C && !self->slots[currentUnit11].bin2)
                    self->slots[currentUnit11].timer14 = 180;
            }
            else if (tagKind == -1)
                n2 = 1;
        }
        Float f4 = Float(collisionEntry2->word34);
        if (tagKind == 1 || tagKind == 3 || tagKind == 5)
        {
            sceVu0CopyVector(frame + 0x240, 0x1ea1d30);
            Float distVector2 = DistVector2(frame + 0x240, collisionEntry2);
            if (distVector2 <= 20.0f)
            {
                f4 *= 1.5f;
                printf(int(0x29cf78 /* "c_dist = %.3f\n" */), 0);
            }
            if (distVector2 >= 50.0f)
            {
                Float f5 = (100.0f - (distVector2 - 50.0f)) / 100.0f;
                if (f5 < 0.5f)
                    f5 = 0.5f;
                f4 *= f5;
                printf(int(0x29cf78 /* "c_dist = %.3f\n" */), int(fptodp(f5)));
            }
        }
        uint32_t currentUnit11 = self->currentUnit;
        Float f5 = Float(self->slots[int(currentUnit11)].half090);
        if (tagKind == 3)
            f5 /= 2.0f;
        Float f6 = f4 - f5;
        if (f6 <= 0.0f)
            f6 = 1.0f;
        if (attribute)
        {
            Float f7 = f6;
            Float f8 = 0.0f;
            if (tagKind != -1)
            {
                int dunStatus = w.dunStatus.address;
                int weaponSlots = Pointer<CDngStatusData>(tagKind + dunStatus)->weaponSlots[0];
                f8 = f6 * (0.005f * Float(Member(WeaponHave, magic, uint32_t(dunStatus + tagKind * 2728 + weaponSlots * 248 + 17686))) + 0.004f * Float(weaponHave->elementValues[dunStatus + tagKind * 2728 + weaponSlots * 248 + 17676]));
            }
            f6 = (f6 + f8) * (0.01f * Float(self->slots[int(currentUnit11)].halves02A[weaponHave.address]));
            if (f6 <= 0.0f && f7 > 0.0f)
                n2 = 1;
        }
        int word64 = collisionEntry2->word64;
        if (word64)
            f6 += f6 * (0.015f * Float(int8_t(*Pointer<uint8_t>(word64 + self->slots[int(currentUnit11)].half028))));
        if (tagKind != -1)
        {
            Float f7 = f6;
            f6 = f6 / 100.0f * Float(self->work[int(currentUnit11)].charRate[n3 * 6 + tagKind]);
            if (f6 <= 0.0f)
                f6 = 0.0f;
            if (f6 <= 0.0f && f7 > 0.0f)
                n2 = 1;
        }
        int word68 = w.dunCollision->entries[i].word68;
        if (word68 != -1 && self->slots[int(currentUnit11)].half028 != word68)
        {
            f6 = 0.0f;
            n2 = 1;
        }
        if (self->slots[int(currentUnit11)].bin2 > 0)
            f6 /= 2.0f;
        if (tagKind == -1)
            f6 *= 0.01f * Float(self->slots[int(currentUnit11)].half0DC);
        if (f6 <= 0.0f)
            f6 = 0.0f;
        int fptosi2 = fptosi(f6);
        int i3 = fptosi2;
        if (f6 - Float(fptosi2) > 0.0f)
            i3++;
        if (self->work[int(currentUnit11)].hitStatus & 1024 && f6 >= 100.0f)
        {
            uint32_t dunStatus = w.dunStatus.address;
            if (int16_t(*Pointer<uint16_t>(tagKind * 2 + dunStatus + 18)) > 0)
            {
                Float f7 = 0.01f * f6;
                fptosi(f7);
                CUserStatus_AddNowLife(dunStatus, tagKind, int16_t(fptosi(f7)), 255.0f);
            }
        }
        int currentUnit12 = self->currentUnit;
        if (self->work[currentUnit12].hitStatus & 4096 && self->slots[currentUnit12].half040 != 2 && 100.0f * Float(rand()) / 2.1474836e+09f < 1.0f)
            i3 = self->slots[self->currentUnit].life;
        if (i3 > 0 && (!tagKind || tagKind == 2 || tagKind == 4) && int(weaponHave.address) >= 0 && int(weaponHave.address) < 5)
            SndSePlay(int(AddressOf(weaponHave, attach[1].vsValues[8]).address), -1, 0);
        btActStatus().wordA8 = tagKind;
        int currentUnit13 = self->currentUnit;
        int life = self->slots[currentUnit13].life;
        int n12 = portSite(0x1dc3f4, {{2, uint32_t(life)}, {20, uint32_t(i3)}}, 20);
        self->slots[currentUnit13].life = life - n12;
        int currentUnit14 = self->currentUnit;
        if (self->slots[currentUnit14].life <= 0)
        {
            self->slots[currentUnit14].killedBy = tagKind;
            self->slots[self->currentUnit].life = 0;
            self->liveCount--;
            n = 2;
            CDngStatusData_AddKills.from(0x1dc484, self.address, tagKind)(w.dunStatus);
            int currentUnit15 = self->currentUnit;
            if (self->slots[currentUnit15].half0F6 != -1)
                self->slots[currentUnit15].half0F8 = 1;
        }
        if (!n2)
        {
            self->slots[self->currentUnit].flashR = 255.0f;
            self->slots[self->currentUnit].flashG = 0.0f;
            self->slots[self->currentUnit].flashB = 0.0f;
            self->slots[self->currentUnit].pallet = 1;
            self->slots[self->currentUnit].pulseStep = 0.08f;
            self->slots[self->currentUnit].pulse = 0.0f;
            int currentUnit15 = self->currentUnit;
            int n13 = currentUnit15 * 9;
            HitValueEntry(w.dunHitValues, self.address + n13 * 144 + n4 + 0x55250, n12, 0, 0);
            SndSePlay(160, -1, 0);
        }
        else
        {
            int currentUnit15 = self->currentUnit;
            int n13 = currentUnit15 * 9;
            HitValueEntry(w.dunHitValues, self.address + n13 * 144 + n4 + 0x55250, 0, -1, 0);
            self->slots[self->currentUnit].flashR = 255.0f;
            self->slots[self->currentUnit].flashG = 255.0f;
            self->slots[self->currentUnit].flashB = 255.0f;
            self->slots[self->currentUnit].pallet = 1;
            self->slots[self->currentUnit].pulseStep = 0.08f;
            self->slots[self->currentUnit].pulse = 0.0f;
            SndSePlay(159, -1, 0);
        }
        Pointer<CCollisionData> dunCollision = w.dunCollision;
        if (dunCollision->entries[i].targetMask != 3)
            dunCollision->used[i] = 0;
        if (n == 2)
            return 2;
        return n;
    }

    // int CRandomItem::CheckPosition(): whether a random item's place is free.
    DC_FUNCTION(0x1d6fa0, "CheckPosition__11CRandomItemFv", int, CRandomItem_CheckPosition, (Pointer<CRandomItem> self))
    {
        Frame<0xd0> frame;
        World &w = world();
        int i = 0;
        sceVu0CopyVector(frame + 0xc0, 0x1ea1d30);
        for (int i2 = 0; turn(i2 < 32); i2++)
        {
            if (self->kinds[i2] != -1 && self->states[i2] == 1)
            {
                int n = int(AddressOf(self, places[i2]).address);
                self->dists[i2] = DistVector2(n, frame + 0xc0);
                if (self->getErrors[i2] > 0 && self->dists[i2] >= 8.5f)
                    self->getErrors[i2] = 0;
                if (!self->getErrors[i2] && self->dists[i2] <= 5.0f)
                {
                    if (self->amounts[i2] == -1)
                    {
                        int itemNos = self->itemNos[i2];
                        if (itemNos != -1)
                        {
                            int itemGet = CDngStatusData_CheckItemGet(w.dunStatus, itemNos);
                            if (itemGet)
                            {
                                self->getErrors[i2] = itemGet;
                                goto L1;
                            }
                            self->pendingItems[i2] = self->itemNos[i2];
                            self->kinds[i2] = -1;
                            goto L1;
                        }
                    }
                    self->states[i2] = 2;
                    if (self->itemNos[i2] == 0xffffffff)
                        SndSePlay(223, -1, 0);
                    i += self->amounts[i2];
                    self->places[i2].y += 5.0f;
                    HitValueEntry(w.dunHitValues, n, i, 1, 0);
                    self->places[i2].y -= 5.0f;
                }
            }
        L1:
            ;
        }
        return i;
    }

    // void CMonstorUnit::CheckViewLevel(): the monsters' view levels by their distance.
    DC_FUNCTION(0x1d99a0, "CheckViewLevel__12CMonstorUnitFv", void, CMonstorUnit_CheckViewLevel, (int self))
    {
        Frame<0x100> frame;
        Pointer<CheckViewLevelFrame> checkViewLevelFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x60);
        World &w = world();
        sceVu0CopyVector(vector.address, 0x1ea1d30);
        int i = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
            checkViewLevelFrame->inView[i2] = -1;
        for (int i2 = 0; turn(i2 < 16); i2++)
        {
            checkViewLevelFrame->levels[i2] = -1;
            Member(MonsterSlot, woken, uint32_t(i2 * 400 + self + 0x1e4b8)) = 0;
            if (Pointer<MonsterSlot>(i2 * 400 + self + 0x1e3d0)->state != -1 && Member(MonsterSlot, mimicState, uint32_t(i2 * 400 + self + 0x1e4a4)))
            {
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i2 * 13584 + 0x1fd70))->getPositionPtr, int(self + i2 * 13584 + 0x1fcd0), int(frame + 0x70));
                *Pointer<uint32_t>(frame + 0x7c) = 0x3f800000;
                vector->w = 1.0f;
                Float distVector2 = DistVector2(vector, frame + 0x70);
                Member(MonsterSlot, viewDistance, uint32_t(i2 * 400 + self + 0x1e3e8)) = distVector2;
                if (Pointer<MonsterSlot>(i2 * 400 + self + 0x1e3d0)->state == 1 && distVector2 < Member(MonsterSlot, clipLevel, uint32_t(i2 * 400 + self + 0x1e474)))
                    Pointer<MonsterSlot>(i2 * 400 + self + 0x1e3d0)->state = 2;
                if (Pointer<MonsterSlot>(i2 * 400 + self + 0x1e3d0)->state == 2 && distVector2 > 10.0f + Member(MonsterSlot, clipLevel, uint32_t(i2 * 400 + self + 0x1e474)))
                    Pointer<MonsterSlot>(i2 * 400 + self + 0x1e3d0)->state = 1;
                if (Member(MonsterSlot, life, uint32_t(i2 * 400 + self + 0x1e3f4)) <= 0)
                    Pointer<MonsterSlot>(i2 * 400 + self + 0x1e3d0)->state = 2;
                if (Pointer<MonsterSlot>(i2 * 400 + self + 0x1e3d0)->state == 2)
                {
                    checkViewLevelFrame->inView[i] = i2;
                    i++;
                }
            }
        }
        int i2 = 0;
        if (i < 5)
            return;
        if (w.dunStatus->floor + 1 == maxFloorTbl_2[w.dunNumber])
            return;
        for (int i3 = 0; turn(i3 < i); i3++)
        {
            int n = -1;
            Float f2 = 3200.0f;
            for (int i4 = 0; turn(i4 < i); i4++)
            {
                int inView = checkViewLevelFrame->inView[i4];
                if (inView != -1)
                {
                    Float viewDistance = Member(MonsterSlot, viewDistance, uint32_t(inView * 400 + self + 0x1e3e8));
                    if (f2 > viewDistance)
                    {
                        f2 = viewDistance;
                        n = i4;
                    }
                }
            }
            if (n != -1)
            {
                checkViewLevelFrame->levels[i2] = checkViewLevelFrame->inView[n];
                checkViewLevelFrame->inView[n] = -1;
                i2++;
            }
        }
        for (int i3 = 4; turn(i3 < i); i3++)
        {
            int levels = checkViewLevelFrame->levels[i3];
            if (levels != -1 && Pointer<MonsterSlot>(levels * 400 + self + 0x1e3d0)->state == 2 && Member(MonsterSlot, life, uint32_t(levels * 400 + self + 0x1e3f4)) > 0 && Member(MonsterSlot, half040, uint32_t(levels * 400 + self + 0x1e410)) != 2)
            {
                Pointer<MonsterSlot>(levels * 400 + self + 0x1e3d0)->state = 1;
                Member(MonsterSlot, woken, uint32_t(levels * 400 + self + 0x1e4b8)) = 1;
            }
        }
    }

    // void CMainItemModel::Step(): the floor's item models stepped (16).
    DC_FUNCTION(0x1d4e20, "Step__14CMainItemModelFv", void, CMainItemModel_Step, (Pointer<CMainItemModel> self))
    {
        Frame<0x80> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x27eb00);
        for (int i = 0; turn(i < 16); i++)
        {
            int states = self->states[i];
            if (states && states != -1 && states != 3 && states == 2)
            {
                int n = int(AddressOf(self, frames[i]).address);
                sceVu0CopyVector(frame + 0x60, n + 544);
                int itemThrowStep = ItemThrowStep(frame + 0x60, AddressOf(self, throwVecs[i]));
                CFrame_SetPosition(n, frame + 0x60);
                if (itemThrowStep == 2)
                    self->throwTimers[i] = 45;
                self->throwTimers[i]++;
                if (self->throwTimers[i] >= 45)
                {
                    self->throwTimers[i] = 0;
                    int cashItems = self->cashItems[int(self->cashes[i])];
                    if (cashItems != 165 && cashItems != 164 && cashItems != 163 && cashItems != 162 && cashItems != 161)
                    {
                        if (cashItems != 152)
                        {
                            if (cashItems != 159)
                            {
                                if (cashItems == 169)
                                {
                                    CCollisionData_Set(w.dunCollision, frame + 0x60, 2, 5, 8.0f, 1.0f, 2, 2, 512, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                                if (cashItems == 166)
                                {
                                    CCollisionData_Set(w.dunCollision, frame + 0x60, 2, 5, 8.0f, 1.0f, 2, 2, 256, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                                if (cashItems == 167)
                                {
                                    CCollisionData_Set(w.dunCollision, frame + 0x60, 8, 5, 8.0f, 1.0f, 2, 2, 2048, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                                if (cashItems == 160)
                                {
                                    CCollisionData_Set(w.dunCollision, frame + 0x60, 8, 5, 8.0f, 1.0f, 2, 2, 0, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                            }
                            int n2 = w.dunNumber + 1;
                            SetBombEffect(frame + 0x60, 3, n2 * 30, 1.0f);
                            CMainItemModel_DeleteModel(self, i);
                        }
                        else
                        {
                            SndSePlay(105, -1, 0);
                            SndSePlay(108, -1, 0);
                            CSHOT_EFFECT_Set(0x1e83900, frame + 0x60, frame + 0x70, -1, -1, 0, 0, -1);
                            CSHOT_EFFECT_SetDmg(0x1e83900, fptosi(30.0f * Float(w.dunNumber + 1)));
                            CSHOT_EFFECT_SetEnemyAttr(0x1e83900, 1);
                            CSHOT_EFFECT_SetWait(0x1e83900, 2);
                            CMainItemModel_DeleteModel(self, i);
                        }
                    }
                    else
                    {
                        SndSePlay(cashItems - 60, -1, 0);
                        SndSePlay(108, -1, 0);
                        int n2 = (MasekiEffect + (cashItems - 161) * 41312).address;
                        CSHOT_EFFECT_Set(n2, frame + 0x60, frame + 0x70, -1, -1, 0, 0, -1);
                        CSHOT_EFFECT_SetDmg(n2, fptosi(30.0f * Float(w.dunNumber + 1)));
                        CSHOT_EFFECT_SetLifeTime(n2, 10);
                        CSHOT_EFFECT_SetWait(n2, 5);
                        CMainItemModel_DeleteModel(self, i);
                    }
                }
            }
        L1:
            ;
        }
    }

    // int CMonstorUnit::SetupViewMonstor(int, float *, int): the monsters in view of a point set up (their distance and
    // angle, the active character's reach).
    DC_FUNCTION(0x1e02b0, "SetupViewMonstor__12CMonstorUnitFiPfi", void, CMonstorUnit_SetupViewMonstor, (Pointer<CMonstorUnit> self, int a1, Pointer<FVector> a2, int a3))
    {
        World &w = world();
        self->currentUnit = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (self->slots[i].state == -1)
            {
                self->currentUnit = i;
                break;
            }
        }
        int currentUnit = self->currentUnit;
        if (currentUnit == -1)
            return;
        self->allocs[currentUnit]->used = 0;
        int currentUnit2 = self->currentUnit;
        BtSetEventScript(AddressOf(self, scripts[currentUnit2]), self->baseData[a1], self->allocs[currentUnit2]);
        Pointer<MonsterModel> monsterModel = AddressOf(self, units[self->currentUnit]);
        CObject_assign(monsterModel, AddressOf(self, baseModels[a1]));
        monsterModel->charas[0].bodyRadius = self->baseModels[a1].charas[0].bodyRadius;
        monsterModel->charas[0].shopTalkScale = self->baseModels[a1].charas[0].shopTalkScale;
        monsterModel->charas[0].bodySizeC = self->baseModels[a1].charas[0].bodySizeC;
        monsterModel->charas[0].rootFrame = self->baseModels[a1].charas[0].rootFrame;
        monsterModel->charas[0].partFrame = self->baseModels[a1].charas[0].partFrame;
        Float texName1 = asFloat(self->baseModels[a1].charas[0].texName1);
        Float texName2 = asFloat(self->baseModels[a1].charas[0].texName2);
        Float texName3 = asFloat(self->baseModels[a1].charas[0].texName3);
        monsterModel->charas[0].texName0 = self->baseModels[a1].charas[0].texName0;
        monsterModel->charas[0].texName1 = texName1.bits;
        monsterModel->charas[0].texName2 = texName2.bits;
        monsterModel->charas[0].texName3 = texName3.bits;
        monsterModel->charas[0].infoCopy = self->baseModels[a1].charas[0].infoCopy;
        monsterModel->charas[0].infoSize = self->baseModels[a1].charas[0].infoSize;
        int i = int(AddressOf(self, baseModels[a1].charas[0].texAnime).address);
        int i2 = int(AddressOf(monsterModel, charas[0].texAnime).address);
        int i3 = 62;
        do
        {
            int n = *Pointer<uint32_t>(i);
            int n2 = *Pointer<uint32_t>(i + 4);
            i += 8;
            i3--;
            *Pointer<uint32_t>(i2) = n;
            *Pointer<uint32_t>(i2 + 4) = n2;
            i2 += 8;
        } while (turn(i3 > 0));
        monsterModel->charas[0].frameData = self->baseModels[a1].charas[0].frameData;
        monsterModel->charas[0].shadowFrameData = self->baseModels[a1].charas[0].shadowFrameData;
        int i4 = int(AddressOf(self, baseModels[a1].charas[0].gap2D4[12]).address);
        int i5 = int(AddressOf(monsterModel, charas[0].gap2D4[12]).address);
        int i6 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            Quad quad2 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad;
            *Pointer<Quad>(i5 + 16) = quad2;
            i5 += 32;
        } while (turn(i6 > 0));
        int i7 = int(AddressOf(self, baseModels[a1].charas[0].gap35C[4]).address);
        int i8 = int(AddressOf(monsterModel, charas[0].gap35C[4]).address);
        int i9 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i7);
            Quad quad2 = *Pointer<Quad>(i7 + 16);
            i7 += 32;
            i9--;
            *Pointer<Quad>(i8) = quad;
            *Pointer<Quad>(i8 + 16) = quad2;
            i8 += 32;
        } while (turn(i9 > 0));
        int i10 = int(AddressOf(self, baseModels[a1].charas[0].motionKeyStart[0]).address);
        int i11 = int(AddressOf(monsterModel, charas[0].motionKeyStart[0]).address);
        int i12 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i10);
            int n2 = *Pointer<uint32_t>(i10 + 4);
            i10 += 8;
            i12--;
            *Pointer<uint32_t>(i11) = n;
            *Pointer<uint32_t>(i11 + 4) = n2;
            i11 += 8;
        } while (turn(i12 > 0));
        int i13 = int(AddressOf(self, baseModels[a1].charas[0].motionKeyEnd[0]).address);
        int i14 = int(AddressOf(monsterModel, charas[0].motionKeyEnd[0]).address);
        int i15 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i13);
            int n2 = *Pointer<uint32_t>(i13 + 4);
            i13 += 8;
            i15--;
            *Pointer<uint32_t>(i14) = n;
            *Pointer<uint32_t>(i14 + 4) = n2;
            i14 += 8;
        } while (turn(i15 > 0));
        int i16 = int(AddressOf(self, baseModels[a1].charas[0].gap420[0]).address);
        int i17 = int(AddressOf(monsterModel, charas[0].gap420[0]).address);
        int i18 = 128;
        do
        {
            int n = *Pointer<uint32_t>(i16);
            int n2 = *Pointer<uint32_t>(i16 + 4);
            i16 += 8;
            i18--;
            *Pointer<uint32_t>(i17) = n;
            *Pointer<uint32_t>(i17 + 4) = n2;
            i17 += 8;
        } while (turn(i18 > 0));
        int i19 = int(AddressOf(self, baseModels[a1].charas[0].gap420[1024]).address);
        int i20 = int(AddressOf(monsterModel, charas[0].gap420[1024]).address);
        int i21 = 128;
        do
        {
            int n = *Pointer<uint32_t>(i19);
            int n2 = *Pointer<uint32_t>(i19 + 4);
            i19 += 8;
            i21--;
            *Pointer<uint32_t>(i20) = n;
            *Pointer<uint32_t>(i20 + 4) = n2;
            i20 += 8;
        } while (turn(i21 > 0));
        int i22 = int(AddressOf(self, baseModels[a1].charas[0].motionTypes[0]).address);
        int i23 = int(AddressOf(monsterModel, charas[0].motionTypes[0]).address);
        int i24 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i22);
            int n2 = *Pointer<uint32_t>(i22 + 4);
            i22 += 8;
            i24--;
            *Pointer<uint32_t>(i23) = n;
            *Pointer<uint32_t>(i23 + 4) = n2;
            i23 += 8;
        } while (turn(i24 > 0));
        int i25 = int(AddressOf(self, baseModels[a1].charas[0].shadowMotionTypes[0]).address);
        int i26 = int(AddressOf(monsterModel, charas[0].shadowMotionTypes[0]).address);
        int i27 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i25);
            int n2 = *Pointer<uint32_t>(i25 + 4);
            i25 += 8;
            i27--;
            *Pointer<uint32_t>(i26) = n;
            *Pointer<uint32_t>(i26 + 4) = n2;
            i26 += 8;
        } while (turn(i27 > 0));
        monsterModel->charas[0].motionOverride = self->baseModels[a1].charas[0].motionOverride;
        monsterModel->charas[0].motionFlags = self->baseModels[a1].charas[0].motionFlags;
        monsterModel->charas[0].motionNo = self->baseModels[a1].charas[0].motionNo;
        monsterModel->charas[0].wordC6C = self->baseModels[a1].charas[0].wordC6C;
        monsterModel->charas[0].motionState = self->baseModels[a1].charas[0].motionState;
        monsterModel->charas[0].cloths = self->baseModels[a1].charas[0].cloths;
        int i28 = int(AddressOf(self, baseModels[a1].charas[0].clothSlots[0]).address);
        int i29 = int(AddressOf(monsterModel, charas[0].clothSlots[0]).address);
        int i30 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i28);
            int n2 = *Pointer<uint32_t>(i28 + 4);
            i28 += 8;
            i30--;
            *Pointer<uint32_t>(i29) = n;
            *Pointer<uint32_t>(i29 + 4) = n2;
            i29 += 8;
        } while (turn(i30 > 0));
        monsterModel->charas[0].clothWind = self->baseModels[a1].charas[0].clothWind;
        monsterModel->charas[0].lightDim = self->baseModels[a1].charas[0].lightDim;
        monsterModel->charas[0].tintTarget = self->baseModels[a1].charas[0].tintTarget;
        int i31 = int(AddressOf(self, baseModels[a1].charas[0].tintColors[0]).address);
        int i32 = int(AddressOf(monsterModel, charas[0].tintColors[0]).address);
        int i33 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i31);
            int n2 = *Pointer<uint32_t>(i31 + 4);
            i31 += 8;
            i33--;
            *Pointer<uint32_t>(i32) = n;
            *Pointer<uint32_t>(i32 + 4) = n2;
            i32 += 8;
        } while (turn(i33 > 0));
        Float tint = self->baseModels[a1].charas[0].tint[1];
        Float tint2 = self->baseModels[a1].charas[0].tint[2];
        Float tint3 = self->baseModels[a1].charas[0].tint[3];
        monsterModel->charas[0].tint[0] = self->baseModels[a1].charas[0].tint[0];
        monsterModel->charas[0].tint[1] = tint;
        monsterModel->charas[0].tint[2] = tint2;
        monsterModel->charas[0].tint[3] = tint3;
        Float ambientAddG = self->baseModels[a1].charas[0].ambientAddG;
        Float ambientAddB = self->baseModels[a1].charas[0].ambientAddB;
        Float ambientAlpha = self->baseModels[a1].charas[0].ambientAlpha;
        monsterModel->charas[0].ambientAddR = self->baseModels[a1].charas[0].ambientAddR;
        monsterModel->charas[0].ambientAddG = ambientAddG;
        monsterModel->charas[0].ambientAddB = ambientAddB;
        monsterModel->charas[0].ambientAlpha = ambientAlpha;
        Float wordCF4 = asFloat(self->baseModels[a1].charas[0].wordCF4);
        Float wordCF8 = asFloat(self->baseModels[a1].charas[0].wordCF8);
        Float lightScaleMin = self->baseModels[a1].charas[0].lightScaleMin;
        monsterModel->charas[0].lightScale = self->baseModels[a1].charas[0].lightScale;
        monsterModel->charas[0].wordCF4 = wordCF4.bits;
        monsterModel->charas[0].wordCF8 = wordCF8.bits;
        monsterModel->charas[0].lightScaleMin = lightScaleMin;
        int i34 = int(AddressOf(self, baseModels[a1].charas[0].pointLights[0]).address);
        int i35 = int(AddressOf(monsterModel, charas[0].pointLights[0]).address);
        int i36 = 12;
        do
        {
            int n = *Pointer<uint32_t>(i34);
            int n2 = *Pointer<uint32_t>(i34 + 4);
            i34 += 8;
            i36--;
            *Pointer<uint32_t>(i35) = n;
            *Pointer<uint32_t>(i35 + 4) = n2;
            i35 += 8;
        } while (turn(i36 > 0));
        int i37 = int(AddressOf(self, baseModels[a1].charas[0].footSounds[0]).address);
        int i38 = int(AddressOf(monsterModel, charas[0].footSounds[0]).address);
        int i39 = 15;
        do
        {
            int n = *Pointer<uint32_t>(i37);
            int n2 = *Pointer<uint32_t>(i37 + 4);
            i37 += 8;
            i39--;
            *Pointer<uint32_t>(i38) = n;
            *Pointer<uint32_t>(i38 + 4) = n2;
            i38 += 8;
        } while (turn(i39 > 0));
        monsterModel->charas[0].footSoundId = self->baseModels[a1].charas[0].footSoundId;
        monsterModel->charas[0].footSoundOn = self->baseModels[a1].charas[0].footSoundOn;
        monsterModel->charas[0].footSoundWait = self->baseModels[a1].charas[0].footSoundWait;
        monsterModel->charas[0].eventsOn = self->baseModels[a1].charas[0].eventsOn;
        int i40 = int(AddressOf(self, baseModels[a1].charas[0].events[0]).address);
        int i41 = int(AddressOf(monsterModel, charas[0].events[0]).address);
        int i42 = 80;
        do
        {
            int n = *Pointer<uint32_t>(i40);
            int n2 = *Pointer<uint32_t>(i40 + 4);
            i40 += 8;
            i42--;
            *Pointer<uint32_t>(i41) = n;
            *Pointer<uint32_t>(i41 + 4) = n2;
            i41 += 8;
        } while (turn(i42 > 0));
        int i43 = int(AddressOf(self, baseModels[a1].charas[0].slots1068[0]).address);
        int i44 = int(AddressOf(monsterModel, charas[0].slots1068[0]).address);
        int i45 = 40;
        do
        {
            int n = *Pointer<uint32_t>(i43);
            int n2 = *Pointer<uint32_t>(i43 + 4);
            i43 += 8;
            i45--;
            *Pointer<uint32_t>(i44) = n;
            *Pointer<uint32_t>(i44 + 4) = n2;
            i44 += 8;
        } while (turn(i45 > 0));
        int n = self.address + self->currentUnit * 13584;
        Member(MonsterModel, charas[0].motionTypes[0], uint32_t(n + 0x208f0)) = Pointer<MotionSlot>(n + 0x1ffb0);
        Pointer<MonsterModel> monsterModel2 = AddressOf(self, units[self->currentUnit]);
        callAt<void>(monsterModel2->charas[0].vtable->setPositionPtr, int(monsterModel2.address), int(a2.address), i43);
        Pointer<MonsterModel> monsterModel3 = AddressOf(self, units[self->currentUnit]);
        callAt<void>(monsterModel3->charas[0].vtable->setRotationXyz, int(monsterModel3.address), Float(0.0f), Float(0.0f), Float(0.0f));
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        if (dunStatus->dungeon == 3 && dunStatus->floor == 17 && self->currentUnit == 1)
            InitBee(self->units[1].charas[0].rootFrame, 15);
        self->slots[self->currentUnit].partCount = 0;
        for (int i46 = 0; turn(i46 < 3); i46++)
        {
            if (self->params[a1].partNames[i46].name[0])
            {
                int n2 = (i46 + 1) * 4528;
                Pointer<CCharacter> character2(self.address + self->currentUnit * 13584 + n2 + 0x1fcd0);
                CObject_assign(character2, self.address + a1 * 13584 + n2 + 160);
                character2->bodyRadius = self->baseModels[a1].charas[i46 + 1].bodyRadius;
                character2->shopTalkScale = self->baseModels[a1].charas[i46 + 1].shopTalkScale;
                character2->bodySizeC = self->baseModels[a1].charas[i46 + 1].bodySizeC;
                character2->rootFrame = self->baseModels[a1].charas[i46 + 1].rootFrame;
                character2->partFrame = self->baseModels[a1].charas[i46 + 1].partFrame;
                character2->texName0 = self->baseModels[a1].charas[i46 + 1].texName0;
                character2->texName1 = self->baseModels[a1].charas[i46 + 1].texName1;
                character2->texName2 = self->baseModels[a1].charas[i46 + 1].texName2;
                character2->texName3 = self->baseModels[a1].charas[i46 + 1].texName3;
                character2->infoCopy = self->baseModels[a1].charas[i46 + 1].infoCopy;
                character2->infoSize = self->baseModels[a1].charas[i46 + 1].infoSize;
                int i47 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].texAnime).address);
                int i48 = int(AddressOf(character2, texAnime).address);
                int i49 = 62;
                do
                {
                    int n3 = *Pointer<uint32_t>(i47);
                    int n4 = *Pointer<uint32_t>(i47 + 4);
                    i47 += 8;
                    i49--;
                    *Pointer<uint32_t>(i48) = n3;
                    *Pointer<uint32_t>(i48 + 4) = n4;
                    i48 += 8;
                } while (turn(i49 > 0));
                character2->frameData = self->baseModels[a1].charas[i46 + 1].frameData;
                character2->shadowFrameData = self->baseModels[a1].charas[i46 + 1].shadowFrameData;
                int i50 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].gap2D4[12]).address);
                int i51 = int(AddressOf(character2, gap2D4[12]).address);
                int i52 = 4;
                do
                {
                    Quad quad = *Pointer<Quad>(i50);
                    Quad quad2 = *Pointer<Quad>(i50 + 16);
                    i50 += 32;
                    i52--;
                    *Pointer<Quad>(i51) = quad;
                    *Pointer<Quad>(i51 + 16) = quad2;
                    i51 += 32;
                } while (turn(i52 > 0));
                int i53 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].gap35C[4]).address);
                int i54 = int(AddressOf(character2, gap35C[4]).address);
                int i55 = 4;
                do
                {
                    Quad quad = *Pointer<Quad>(i53);
                    Quad quad2 = *Pointer<Quad>(i53 + 16);
                    i53 += 32;
                    i55--;
                    *Pointer<Quad>(i54) = quad;
                    *Pointer<Quad>(i54 + 16) = quad2;
                    i54 += 32;
                } while (turn(i55 > 0));
                int i56 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].motionKeyStart[0]).address);
                int i57 = int(AddressOf(character2, motionKeyStart[0]).address);
                int i58 = 4;
                do
                {
                    int n3 = *Pointer<uint32_t>(i56);
                    int n4 = *Pointer<uint32_t>(i56 + 4);
                    i56 += 8;
                    i58--;
                    *Pointer<uint32_t>(i57) = n3;
                    *Pointer<uint32_t>(i57 + 4) = n4;
                    i57 += 8;
                } while (turn(i58 > 0));
                int i59 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].motionKeyEnd[0]).address);
                int i60 = int(AddressOf(character2, motionKeyEnd[0]).address);
                int i61 = 4;
                do
                {
                    int n3 = *Pointer<uint32_t>(i59);
                    int n4 = *Pointer<uint32_t>(i59 + 4);
                    i59 += 8;
                    i61--;
                    *Pointer<uint32_t>(i60) = n3;
                    *Pointer<uint32_t>(i60 + 4) = n4;
                    i60 += 8;
                } while (turn(i61 > 0));
                int i62 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].gap420[0]).address);
                int i63 = int(AddressOf(character2, gap420[0]).address);
                int i64 = 128;
                do
                {
                    int n3 = *Pointer<uint32_t>(i62);
                    int n4 = *Pointer<uint32_t>(i62 + 4);
                    i62 += 8;
                    i64--;
                    *Pointer<uint32_t>(i63) = n3;
                    *Pointer<uint32_t>(i63 + 4) = n4;
                    i63 += 8;
                } while (turn(i64 > 0));
                int i65 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].gap420[1024]).address);
                int i66 = int(AddressOf(character2, gap420[1024]).address);
                int i67 = 128;
                do
                {
                    int n3 = *Pointer<uint32_t>(i65);
                    int n4 = *Pointer<uint32_t>(i65 + 4);
                    i65 += 8;
                    i67--;
                    *Pointer<uint32_t>(i66) = n3;
                    *Pointer<uint32_t>(i66 + 4) = n4;
                    i66 += 8;
                } while (turn(i67 > 0));
                int i68 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].motionTypes[0]).address);
                int i69 = int(AddressOf(character2, motionTypes[0]).address);
                int i70 = 4;
                do
                {
                    int n3 = *Pointer<uint32_t>(i68);
                    int n4 = *Pointer<uint32_t>(i68 + 4);
                    i68 += 8;
                    i70--;
                    *Pointer<uint32_t>(i69) = n3;
                    *Pointer<uint32_t>(i69 + 4) = n4;
                    i69 += 8;
                } while (turn(i70 > 0));
                int i71 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].shadowMotionTypes[0]).address);
                int i72 = int(AddressOf(character2, shadowMotionTypes[0]).address);
                int i73 = 4;
                do
                {
                    int n3 = *Pointer<uint32_t>(i71);
                    int n4 = *Pointer<uint32_t>(i71 + 4);
                    i71 += 8;
                    i73--;
                    *Pointer<uint32_t>(i72) = n3;
                    *Pointer<uint32_t>(i72 + 4) = n4;
                    i72 += 8;
                } while (turn(i73 > 0));
                character2->motionOverride = self->baseModels[a1].charas[i46 + 1].motionOverride;
                character2->motionFlags = self->baseModels[a1].charas[i46 + 1].motionFlags;
                character2->motionNo = self->baseModels[a1].charas[i46 + 1].motionNo;
                character2->wordC6C = self->baseModels[a1].charas[i46 + 1].wordC6C;
                character2->motionState = self->baseModels[a1].charas[i46 + 1].motionState;
                character2->cloths = self->baseModels[a1].charas[i46 + 1].cloths;
                int i74 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].clothSlots[0]).address);
                int i75 = int(AddressOf(character2, clothSlots[0]).address);
                int i76 = 4;
                do
                {
                    int n3 = *Pointer<uint32_t>(i74);
                    int n4 = *Pointer<uint32_t>(i74 + 4);
                    i74 += 8;
                    i76--;
                    *Pointer<uint32_t>(i75) = n3;
                    *Pointer<uint32_t>(i75 + 4) = n4;
                    i75 += 8;
                } while (turn(i76 > 0));
                character2->clothWind = self->baseModels[a1].charas[i46 + 1].clothWind;
                character2->lightDim = self->baseModels[a1].charas[i46 + 1].lightDim;
                character2->tintTarget = self->baseModels[a1].charas[i46 + 1].tintTarget;
                int i77 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].tintColors[0]).address);
                int i78 = int(AddressOf(character2, tintColors[0]).address);
                int i79 = 4;
                do
                {
                    int n3 = *Pointer<uint32_t>(i77);
                    int n4 = *Pointer<uint32_t>(i77 + 4);
                    i77 += 8;
                    i79--;
                    *Pointer<uint32_t>(i78) = n3;
                    *Pointer<uint32_t>(i78 + 4) = n4;
                    i78 += 8;
                } while (turn(i79 > 0));
                Float tint4 = self->baseModels[a1].charas[i46 + 1].tint[1];
                Float tint5 = self->baseModels[a1].charas[i46 + 1].tint[2];
                Float tint6 = self->baseModels[a1].charas[i46 + 1].tint[3];
                character2->tint[0] = self->baseModels[a1].charas[i46 + 1].tint[0];
                character2->tint[1] = tint4;
                character2->tint[2] = tint5;
                character2->tint[3] = tint6;
                character2->ambientAddR = self->baseModels[a1].charas[i46 + 1].ambientAddR;
                character2->ambientAddG = self->baseModels[a1].charas[i46 + 1].ambientAddG;
                character2->ambientAddB = self->baseModels[a1].charas[i46 + 1].ambientAddB;
                character2->ambientAlpha = self->baseModels[a1].charas[i46 + 1].ambientAlpha;
                character2->lightScale = self->baseModels[a1].charas[i46 + 1].lightScale;
                character2->wordCF4 = self->baseModels[a1].charas[i46 + 1].wordCF4;
                character2->wordCF8 = self->baseModels[a1].charas[i46 + 1].wordCF8;
                character2->lightScaleMin = self->baseModels[a1].charas[i46 + 1].lightScaleMin;
                int i80 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].pointLights[0]).address);
                int i81 = int(AddressOf(character2, pointLights[0]).address);
                int i82 = 12;
                do
                {
                    int n3 = *Pointer<uint32_t>(i80);
                    int n4 = *Pointer<uint32_t>(i80 + 4);
                    i80 += 8;
                    i82--;
                    *Pointer<uint32_t>(i81) = n3;
                    *Pointer<uint32_t>(i81 + 4) = n4;
                    i81 += 8;
                } while (turn(i82 > 0));
                int i83 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].footSounds[0]).address);
                int i84 = int(AddressOf(character2, footSounds[0]).address);
                int i85 = 15;
                do
                {
                    int n3 = *Pointer<uint32_t>(i83);
                    int n4 = *Pointer<uint32_t>(i83 + 4);
                    i83 += 8;
                    i85--;
                    *Pointer<uint32_t>(i84) = n3;
                    *Pointer<uint32_t>(i84 + 4) = n4;
                    i84 += 8;
                } while (turn(i85 > 0));
                character2->footSoundId = self->baseModels[a1].charas[i46 + 1].footSoundId;
                character2->footSoundOn = self->baseModels[a1].charas[i46 + 1].footSoundOn;
                character2->footSoundWait = self->baseModels[a1].charas[i46 + 1].footSoundWait;
                character2->eventsOn = self->baseModels[a1].charas[i46 + 1].eventsOn;
                int i86 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].events[0]).address);
                int i87 = int(AddressOf(character2, events[0]).address);
                int i88 = 80;
                do
                {
                    int n3 = *Pointer<uint32_t>(i86);
                    int n4 = *Pointer<uint32_t>(i86 + 4);
                    i86 += 8;
                    i88--;
                    *Pointer<uint32_t>(i87) = n3;
                    *Pointer<uint32_t>(i87 + 4) = n4;
                    i87 += 8;
                } while (turn(i88 > 0));
                int i89 = int(AddressOf(self, baseModels[a1].charas[i46 + 1].slots1068[0]).address);
                int i90 = int(AddressOf(character2, slots1068[0]).address);
                int i91 = 40;
                do
                {
                    int n3 = *Pointer<uint32_t>(i89);
                    int n4 = *Pointer<uint32_t>(i89 + 4);
                    i89 += 8;
                    i91--;
                    *Pointer<uint32_t>(i90) = n3;
                    *Pointer<uint32_t>(i90 + 4) = n4;
                    i90 += 8;
                } while (turn(i91 > 0));
                int n3 = self.address + self->currentUnit * 13584;
                Element(CCharacter, motionTypes, uint32_t(i46 * 4528 + n3 + 0x21aa0)) = Pointer<MotionSlot>(n3 + n2 + 0x1ffb0);
                int n4 = self->currentUnit * 13584 + self.address;
                CFrame_SetParent(Member(CCharacter, rootFrame, uint32_t(i46 * 4528 + n4 + 0x20f3c)), Member(MonsterModel, charas[0].rootFrame, uint32_t(n4 + 0x1fd8c)));
                int currentUnit3 = self->currentUnit;
                self->slots[currentUnit3].partCount++;
            }
        }
        self->slots[self->currentUnit].state = 1;
        self->slots[self->currentUnit].baseModel = a1;
        self->slots[self->currentUnit].maxLife = self->params[a1].life;
        self->slots[self->currentUnit].life = self->params[a1].life;
        self->slots[self->currentUnit].half028 = uint16_t(self->params[a1].half054);
        for (int i46 = 0; turn(i46 < 5); i46++)
            self->slots[self->currentUnit].halves02A[i46] = uint16_t(self->params[a1].halves056[i46]);
        self->slots[self->currentUnit].half090 = uint16_t(self->params[a1].half064);
        self->slots[self->currentUnit].half092 = uint16_t(self->params[a1].half066);
        self->slots[self->currentUnit].dropAmount = self->params[a1].dropAmount;
        self->slots[self->currentUnit].dropChance = self->params[a1].dropChance;
        self->slots[self->currentUnit].half040 = uint16_t(self->params[a1].half078);
        self->slots[self->currentUnit].half042 = uint16_t(self->params[a1].half07C);
        self->slots[self->currentUnit].radius = self->params[a1].radius;
        self->slots[self->currentUnit].collisionWidth = self->params[a1].radius;
        self->slots[self->currentUnit].shot = uint16_t(self->params[a1].shot);
        self->slots[self->currentUnit].shot2 = uint16_t(self->params[a1].shot2);
        self->slots[self->currentUnit].points = self->params[a1].points;
        self->slots[self->currentUnit].stealItem = uint16_t(self->params[a1].stealItem);
        self->slots[self->currentUnit].half0DA = uint16_t(self->params[a1].half082);
        self->slots[self->currentUnit].half0DC = uint16_t(self->params[a1].half084);
        self->slots[self->currentUnit].statusChance = uint16_t(self->params[a1].half086);
        self->slots[self->currentUnit].item0E0 = uint16_t(self->params[a1].item088);
        self->slots[self->currentUnit].half0F6 = a3;
        self->slots[self->currentUnit].pushScale = self->params[a1].pushScale;
        for (int i46 = 0; turn(i46 < 16); i46++)
        {
            for (int i47 = 0; turn(i47 < 6); i47++)
                self->work[self->currentUnit].charRate[i47 + i46 * 6] = self->params[a1].halves08A[i47];
        }
        if (self->params[a1].half054 == 8)
        {
            self->slots[self->currentUnit].mimicState = 0;
            int half078 = self->params[a1].half078;
            if (half078 != 4)
            {
                if (half078 == 3)
                    CDungeonMap_SetMimicEvent(w.nowDngMap, a2->x, a2->y, a2->z, self->currentUnit, 1);
            }
            else
                CDungeonMap_SetMimicEvent(w.nowDngMap, a2->x, a2->y, a2->z, self->currentUnit, 0);
        }
        else
            self->slots[self->currentUnit].mimicState = -1;
        for (int i46 = 0; turn(i46 < 3); i46++)
            self->guards[self->currentUnit].used[i46] = 0;
        int currentUnit3 = self->currentUnit;
        if (CRunScript_check_program(AddressOf(self, scripts[currentUnit3]), 1))
        {
            int currentUnit4 = self->currentUnit;
            CRunScript_run(AddressOf(self, scripts[currentUnit4]), 1);
        }
        self->word50[self->currentUnit] = 0;
        self->liveCount++;
    }

    // int CMonstorUnit::MoveCheck(float *, float *, int): a move checked against the monsters (the player's, by the
    // cheats' hook too).
    DC_FUNCTION(0x1dc820, "MoveCheck__12CMonstorUnitFPfPfi", void, CMonstorUnit_MoveCheck, (int self, int a1, Pointer<FVector> a2, int a3))
    {
        Frame<0x150> frame;
        Pointer<UnitMoveCheckFrame> unitMoveCheckFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        Pointer<FVector> vector4(frame + 0xe0);
        Pointer<FVector> vector5(frame + 0xf0);
        Pointer<FVector> vector6(frame + 0x100);
        Pointer<FVector> vector7(frame + 0x110);
        Pointer<FVector> vector8(frame + 0x120);
        sceVu0CopyVector(vector.address, a1);
        vector4->x = vector->x + a2->x;
        vector4->y = vector->y + a2->y;
        vector4->z = vector->z + a2->z;
        a2->w = 1.0f;
        sceVu0Normalize(vector6.address, a2.address);
        vector6->y = 1.0f;
        sceVu0CopyVector(vector7.address, vector4.address);
        sceVu0CopyVector(vector8.address, vector4.address);
        uint64_t heights45 = unitCharaHitHeights().heights45;
        *Pointer<Quad>(frame + 0x130) = *Pointer<Quad>(0x27eb70);
        *Pointer<uint64_t>(frame + 0x130 + 16) = heights45;
        vector7->y += unitMoveCheckFrame->heights[world().dunStatus->chara];
        vector8->y = 1.0f;
        Float y4 = vector7->y;
        Float y5 = vector4->y;
        for (int i = 0; turn(i < 16); i++)
        {
            if (Pointer<MonsterSlot>(i * 400 + self + 0x1e3d0)->state == 2 && Member(MonsterSlot, mimicState, uint32_t(i * 400 + self + 0x1e4a4)))
            {
                if (!Member(MoveCols, count, uint32_t(i * 352 + self + 0x5d9a0)))
                {
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i * 13584 + 0x1fd70))->getPositionPtr, int(self + i * 13584 + 0x1fcd0), int(vector2.address), int(i * 5));
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i * 13584 + 0x1fd70))->getPositionPtr, int(self + i * 13584 + 0x1fcd0), int(vector3.address));
                    vector3->y = 1.0f;
                    if (a3)
                    {
                        vector2->y = 1.0f;
                        y5 = 1.0f;
                    }
                    Float distVector2 = DistVector2(vector3, vector8);
                    Float radius = Member(MonsterSlot, radius, uint32_t(i * 400 + self + 0x1e414));
                    if (distVector2 < 6.0f + radius)
                    {
                        int n = 1;
                        Float y6 = vector2->y;
                        Float f2 = y6 + 2.0f * radius;
                        if (f2 >= y4 && y6 < y4)
                            n = 0;
                        if (f2 >= y5 && y6 < y5)
                            n = 0;
                        if (f2 <= y4 && y6 > y5)
                            n = 0;
                        if (f2 >= y4 && y6 < y5)
                            n = 0;
                        if (!n)
                        {
                            vector5->x = vector2->x - vector->x;
                            vector5->z = vector2->z - vector->z;
                            vector5->y = 0.0f;
                            vector5->w = 1.0f;
                            sceVu0Normalize(vector5.address, vector5.address);
                            if (sceVu0InnerProduct(vector6.address, vector5.address) > 0.33333334f)
                            {
                                a2->x = 0.0f;
                                a2->y -= 2.0f;
                                a2->z = 0.0f;
                                return;
                            }
                        }
                    }
                }
                else
                {
                    for (int i2 = 0; turn(i2 < Member(MoveCols, count, uint32_t(i * 352 + self + 0x5d9a0))); i2++)
                    {
                        int n = self + i * 352 + (i2 << 4) + 0x5d850;
                        sceVu0CopyVector(vector2.address, n);
                        sceVu0CopyVector(vector3.address, n);
                        vector3->y = 1.0f;
                        Float distVector2 = DistVector2(vector3, vector8);
                        if (distVector2 <= 6.0f + Element(MoveCols, radius, uint32_t(i2 * 4 + (i * 352 + self) + 0x5d940)))
                        {
                            if (a3)
                            {
                                vector2->y = 1.0f;
                                y5 = 1.0f;
                            }
                            int n2 = 1;
                            Float y6 = vector2->y;
                            Float radius = Element(MoveCols, radius, uint32_t(i2 * 4 + (i * 352 + self) + 0x5d940));
                            Float f2 = y6 - radius;
                            Float f3 = y6 + radius;
                            if (f2 > y4 && f3 < y4)
                                n2 = 0;
                            if (f2 > y5 && f3 < y5)
                                n2 = 0;
                            if (f2 < y4 && f3 > y5)
                                n2 = 0;
                            if (f2 > y4 && f3 < y5)
                                n2 = 0;
                            if (!n2)
                            {
                                vector5->x = vector2->x - vector->x;
                                vector5->z = vector2->z - vector->z;
                                vector5->y = 0.0f;
                                vector5->w = 1.0f;
                                sceVu0Normalize(vector5.address, vector5.address);
                                if (sceVu0InnerProduct(vector6.address, vector5.address) > 0.33333334f)
                                {
                                    a2->x = 0.0f;
                                    a2->y -= 2.0f;
                                    a2->z = 0.0f;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // void CMonstorUnit::DrawMonstor(): the monsters drawn.
    DC_FUNCTION(0x1d8cd0, "DrawMonstor__12CMonstorUnitFv", void, CMonstorUnit_DrawMonstor, (Pointer<CMonstorUnit> self))
    {
        Frame<0x90> frame;
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x291800);
        MGGetAmbient(frame + 0x80);
        CTextureManager_ReloadTexture(TexManager, 0, 42);
        for (int i = 0; turn(i < 16); i++)
        {
            if (self->slots[i].state == 2 && self->slots[i].mimicState)
            {
                self->currentUnit = i;
                CCharacter_TextureAnime(AddressOf(self, units[i]), 42);
                CMonstorUnit_PalletSet(self);
                if (self->stepHeld || self->slots[i].timer08 > 0)
                {
                    self->units[i].charas[0].motionNo = self->units[i].charas[0].motionNo;
                    self->units[i].charas[0].motionFlags = 1;
                    self->units[i].charas[0].motionOverride = -1.0f;
                    for (int i2 = 0; turn(i2 < self->slots[i].partCount); i2++)
                    {
                        if (self->units[i].charas[i2 + 1].rootFrame)
                        {
                            self->units[i].charas[i2 + 1].motionNo = self->units[i].charas[i2 + 1].motionNo;
                            self->units[i].charas[i2 + 1].motionFlags = 1;
                            self->units[i].charas[i2 + 1].motionOverride = -1.0f;
                        }
                    }
                }
                callAt<void>(self->units[i].charas[0].vtable->step, int(AddressOf(self, units[i]).address));
                callAt<void>(self->units[i].charas[0].vtable->draw, int(AddressOf(self, units[i]).address));
                for (int i2 = 0; turn(i2 < self->slots[i].partCount); i2++)
                {
                    if (self->units[i].charas[i2 + 1].rootFrame)
                        callAt<void>(self->units[i].charas[i2 + 1].vtable->step, int(AddressOf(self, units[i].charas[i2 + 1]).address));
                }
                Pointer<CDngStatusData> dunStatus = world().dunStatus;
                if (dunStatus->dungeon == 3 && dunStatus->floor == 17 && i == 1)
                    DrawBee(self->units[i].charas[0].rootFrame, 15);
                MGSetAmbient(frame + 0x80);
                for (int i2 = 0; turn(i2 < 16); i2++)
                {
                    if (self->work[i].used[i2])
                        CFrame_GetWorldPosition(self->work[i].frame[i2], AddressOf(self, work[i].pos[i2]), frame + 0x70);
                }
                for (int i2 = 0; turn(i2 < 16); i2++)
                {
                    if (self->dmgCols[i].used[i2])
                        CFrame_GetWorldPosition(self->dmgCols[i].frame[i2], AddressOf(self, dmgCols[i].pos[i2]), frame + 0x70);
                }
                if (self->shots[i].state == 1)
                {
                    CFrame_GetWorldPosition(self->shots[i].frame, AddressOf(self, shots[i].vec10[0]), frame + 0x70);
                    self->shots[i].state = 2;
                }
                if (self->shots2[i].state == 1)
                {
                    CFrame_GetWorldPosition(self->shots2[i].frame, AddressOf(self, shots2[i].vec10[0]), frame + 0x70);
                    self->shots2[i].state = 2;
                }
                int lockOnTrg = self->slots[i].lockOnTrg;
                if (lockOnTrg)
                    CFrame_GetWorldPosition(lockOnTrg, AddressOf(self, slots[i].gap100[0]), frame + 0x70);
                for (int i2 = 0; turn(i2 < self->movCols[i].count); i2++)
                {
                    int frame2 = self->movCols[i].frame[i2].address;
                    if (!frame2)
                        break;
                    CFrame_GetWorldPosition(frame2, AddressOf(self, movCols[i].pos[i2]), frame + 0x70);
                }
            }
        }
    }

    // void CMonstorUnit::DrawMapSymbol(float *): the dungeon's monsters drawn on the minimap.
    DC_FUNCTION(0x1d7aa0, "DrawMapSymbol__12CMonstorUnitFPf", void, CMonstorUnit_DrawMapSymbol, (int self, int a1))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        World &w = world();
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29cf00 /* "itempack" */, -1);
        int n;
        for (int i = 0; turn(i < 16); i++)
        {
            int state = Pointer<MonsterSlot>(i * 400 + self + 0x1e3d0)->state;
            if (state != -1 && Member(MonsterSlot, mimicState, uint32_t(i * 400 + self + 0x1e4a4)))
            {
                if (!w.equipMasuisyou && !w.debugStatus.setting0C)
                {
                    if (state == 2)
                        n = 1;
                    else
                        n = 0;
                }
                else
                    n = 1;
                if (n == 1)
                {
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i * 13584 + 0x1fd70))->getPositionPtr, int(self + i * 13584 + 0x1fcd0), int(vector.address));
                    Float f2 = 0.1f * vector->x;
                    fptosi(f2);
                    Float f3 = 0.1f * vector->z;
                    fptosi(f3);
                    intRect2->x = 72;
                    intRect2->y = 96;
                    intRect2->w = 8;
                    intRect2->h = 8;
                    intRect->x = fptosi(f2) + 384;
                    intRect->y = fptosi(f3) + 68;
                    intRect->w = 8;
                    intRect->h = 8;
                    set2DSprite(0, texture2, intRect, intRect2);
                }
            }
        }
    }

    // CMainItemModel::AllReleasItem(): it calls CMainItemModel::DeleteModel.
    DC_FUNCTION(0x1d4940, "AllReleasItem__14CMainItemModelFv", void, CMainItemModel_AllReleasItem, (Pointer<CMainItemModel> self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            if (self->states[i] == 1)
                CMainItemModel_DeleteModel(self, i);
        }
    }

    // CMainItemModel::SetThrowModel(int, float *, float *): it calls CMainItemModel::GetFreeModelNo, sceVu0CopyVector,
    // CFrame::SetPosition, CFrame::SetRotation.
    DC_FUNCTION(0x1d49c0, "SetThrowModel__14CMainItemModelFiPfPf", void, CMainItemModel_SetThrowModel, (Pointer<CMainItemModel> self, int a1, int a2, int a3))
    {
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        self->states[freeModelNo] = 2;
        sceVu0CopyVector(int(AddressOf(self, throwVecs[freeModelNo]).address), a3);
        int n = int(AddressOf(self, frames[freeModelNo]).address);
        CFrame_SetPosition(n, a2);
        CFrame_SetRotation(n, 1.5707964f, 0.0f, 0.0f);
        self->throwTimers[freeModelNo] = 0;
        self->cashes[freeModelNo] = self->cashes[a1];
        Pointer<CMainItemModel> mainItemModel2 = AddressOf(self, cashFrames[int(self->cashes[a1])]).as<CMainItemModel>();
        mainItemModel2->cashRefs[0]++;
    }

    // CMainItemModel::Draw(): it calls CFrame::SearchFrame, CTextureManager::ReloadTexture, sceVu0CopyVector,
    // CFrame::GetRotation, CFrame::SetPosition, CFrame::SetRotation, CFrame::SetReference, MGDraw and others.
    DC_FUNCTION(0x1d4ad0, "Draw__14CMainItemModelFv", void, CMainItemModel_Draw, (Pointer<CMainItemModel> self))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x70);
        int frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x29ce80 /* "item" */);
        for (int i = 0; turn(i < 16); i++)
        {
            int states = self->states[i];
            if (states && states != -1)
            {
                if (states != 3)
                {
                    if (states != 2)
                    {
                        if (states == 1)
                        {
                            CTextureManager_ReloadTexture(TexManager, 0, self->cashes[i] + 56);
                            int n = int(AddressOf(self, frames[i]).address);
                            sceVu0CopyVector(frame + 0x60, n + 544);
                            CFrame_GetRotation(n, vector);
                            CFrame_SetPosition(self->cashFrames[int(self->cashes[i])], frame + 0x60);
                            CFrame_SetRotation(self->cashFrames[int(self->cashes[i])], vector->x, vector->y, vector->z);
                            CFrame_SetReference(self->cashFrames[int(self->cashes[i])], frame2);
                            MGDraw(self->cashFrames[int(self->cashes[i])]);
                        }
                    }
                    else
                    {
                        CTextureManager_ReloadTexture(TexManager, 0, self->cashes[i] + 56);
                        int n = int(AddressOf(self, frames[i]).address);
                        sceVu0CopyVector(frame + 0x60, n + 544);
                        CFrame_GetRotation(n, vector);
                        CFrame_SetPosition(n, frame + 0x60);
                        CFrame_SetPosition(self->cashFrames[int(self->cashes[i])], frame + 0x60);
                        CFrame_SetRotation(self->cashFrames[int(self->cashes[i])], vector->x, vector->y, vector->z);
                        CFrame_DeleteReference(self->cashFrames[int(self->cashes[i])]);
                        MGDraw(self->cashFrames[int(self->cashes[i])]);
                    }
                }
                else
                {
                    CTextureManager_ReloadTexture(TexManager, 0, self->cashes[i] + 56);
                    CFrame_DeleteReference(self->cashFrames[int(self->cashes[i])]);
                    int n = int(AddressOf(self, frames[i]).address);
                    sceVu0CopyVector(frame + 0x60, n + 544);
                    CFrame_GetRotation(n, vector);
                    CFrame_SetPosition(self->cashFrames[int(self->cashes[i])], frame + 0x60);
                    CFrame_SetRotation(self->cashFrames[int(self->cashes[i])], vector->x, vector->y, vector->z);
                    MGDraw(self->cashFrames[int(self->cashes[i])]);
                }
            }
        }
    }

    // CShockWave::Step(): it calls sinf.
    DC_FUNCTION(0x1d64e0, "Step__10CShockWaveFv", void, CShockWave_Step, (Pointer<CShockWave> self))
    {
        if (!self->active)
            return;
        Float phase = self->phase;
        if (phase < 1.5707964f)
        {
            Float f2 = phase + 1.5707964f / self->duration;
            self->phase = f2;
            Float sinf2 = sinf(f2);
            self->alpha = 160.0f * sinf2;
            self->size = self->baseSize + self->sizeGrowth * sinf2;
        }
        if (self->phase < 1.5707964f)
            return;
        Float f2 = self->alpha - 5.0f;
        self->alpha = f2;
        if (f2 > 0.0f)
            return;
        self->alpha = 0.0f;
        self->active = 0;
    }

    // CWeaponEffect::InitSet(CFrame *, char *, char *): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x1d65c0, "InitSet__13CWeaponEffectFP6CFramePcPc", void, CWeaponEffect_InitSet, (Pointer<CWeaponEffect> self, int a1, int a2, int a3))
    {
        self->frameB = nullptr;
        self->frameA = nullptr;
        if (!a1)
            return;
        self->frameA = Pointer<CFrame>(CFrame_SearchFrame(a1, a2));
        self->frameB = Pointer<CFrame>(CFrame_SearchFrame(a1, a3));
    }

    // CWeaponEffect::Set(int, float, float): it calls CFrame::GetWorldPosition.
    DC_FUNCTION(0x1d6640, "Set__13CWeaponEffectFiff", void, CWeaponEffect_Set, (Pointer<CWeaponEffect> self, int a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x27eb30);
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        self->holdFrames = a1;
        self->pairFade = a2;
        self->fade = 255.0f;
        self->holdCount = 0;
        self->fadeFall = a3;
        CFrame_GetWorldPosition(self->frameA, AddressOf(self, pairs[int(self->head)]), frame + 0x20);
        CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, frame + 0x20);
        self->pairs[int(self->head)].b.w = 1.0f;
        Member(CWeaponEffect, pairs[0].a.w, int(AddressOf(self, pairs[int(self->head)].a.w).address)) = 1.0f;
        self->pairFades[int(self->head)] = 128.0f;
        self->pairLive[int(self->head)] = 1;
        self->head++;
        if (int(self->head) < 32)
            return;
        self->head = 0;
    }

    // CWeaponEffect::Step(): it calls CFrame::GetWorldPosition.
    DC_FUNCTION(0x1d6760, "Step__13CWeaponEffectFv", void, CWeaponEffect_Step, (Pointer<CWeaponEffect> self))
    {
        Frame<0x30> frame;
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x27eb40);
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        int holdCount = self->holdCount;
        if (holdCount < self->holdFrames)
            self->holdCount = holdCount + 1;
        else
        {
            Float f2 = self->fade - self->fadeFall;
            self->fade = f2;
            if (f2 <= 0.0f)
                self->fade = 0.0f;
        }
        if (self->fade > 0.0f)
        {
            self->head++;
            if (int(self->head) >= 32)
                self->head = 0;
            CFrame_GetWorldPosition(self->frameA, AddressOf(self, pairs[int(self->head)]), frame + 0x20);
            CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, frame + 0x20);
            self->pairs[int(self->head)].b.w = 1.0f;
            Member(CWeaponEffect, pairs[0].a.w, int(AddressOf(self, pairs[int(self->head)].a.w).address)) = 1.0f;
            self->pairFades[int(self->head)] = self->fade;
            self->pairLive[int(self->head)] = 1;
        }
        for (int i = 0; turn(i < 32); i++)
        {
            if (self->pairLive[i])
            {
                Float f2 = self->pairFades[i] - self->pairFade;
                self->pairFades[i] = f2;
                if (f2 <= 0.0f)
                    self->pairLive[i] = 0;
            }
        }
    }

    // CWeaponEffect::Draw(): it calls MGSetGsALPHA, MGSetGsZBUF, MGRotTransPers, fptoui, set3DColSprite.
    DC_FUNCTION(0x1d6940, "Draw__13CWeaponEffectFv", void, CWeaponEffect_Draw, (Pointer<CWeaponEffect> self))
    {
        Frame<0xc0> frame;
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xb0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xb8);
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        int i = 0;
        int n;
        for (;;)
        {
            if (i >= 32)
            {
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
                return;
            }
            loopTurned();
            if (!i)
                n = 31;
            else
                n = i - 1;
            if (self->pairLive[i] && self->pairLive[n] && MGRotTransPers(frame + 0x70, AddressOf(self, pairs[n]), 0) && MGRotTransPers(frame + 0x80, self.address + (((n << 1) + 1) << 4) + 16, 0) && MGRotTransPers(frame + 0x90, AddressOf(self, pairs[i]), 0) && MGRotTransPers(frame + 0xa0, self.address + (((i << 1) + 1) << 4) + 16, 0))
            {
                self->color0Alpha = fptoui(self->pairFades[n]);
                self->color1Alpha = fptoui(self->pairFades[n]);
                self->color2Alpha = fptoui(self->pairFades[i]);
                self->color3Alpha = fptoui(self->pairFades[i]);
                set3DColSprite(0, frame + 0x70, frame + 0x90, frame + 0x80, frame + 0xa0, AddressOf(self, gap510[0]), AddressOf(self, gap518[0]), AddressOf(self, gap514[0]), AddressOf(self, gap51C[0]));
            }
            i++;
        }
    }

    // CRandomItem::Draw(): it calls sceVu0CopyVector, sinf, BtSet3DCellModel.
    DC_FUNCTION(0x1d6be0, "Draw__11CRandomItemFv", void, CRandomItem_Draw, (Pointer<CRandomItem> self))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x40);
        int n;
        int n2;
        for (int i = 0; turn(i < 32); i++)
        {
            if (self->kinds[i] != -1 && self->dists[i] <= 200.0f)
            {
                sceVu0CopyVector(vector.address, int(AddressOf(self, places[i]).address));
                Float f2 = 8.0f * sinf(self->phases[i]);
                vector->y += f2;
                if (self->amounts[i] != -1)
                {
                    n = 64;
                    n2 = 0;
                }
                else
                {
                    int itemNos = self->itemNos[i];
                    int n3 = itemNos - 195;
                    if (uint32_t(n3) < 12)
                    {
                        jumpTable();
                        switch (n3)
                        {
                        case 1:
                            n = 64;
                            n2 = 64;
                            goto L1;
                        case 2:
                        case 4:
                        case 5:
                            break;
                        case 3:
                            n = 0;
                            n2 = 64;
                            goto L1;
                        default:
                            n = 0;
                            n2 = 0;
                            goto L1;
                        }
                    }
                    n = 64;
                    n2 = 192;
                L1:
                    if (itemNos >= 81 && itemNos < 86)
                    {
                        n = 0;
                        n2 = 128;
                    }
                    if (itemNos >= 111 && itemNos < 121)
                    {
                        n = 64;
                        n2 = 128;
                    }
                }
                BtSet3DCellModel(vector, self->freeMapTexture, 3.5f, n, n2, 64, 64, 128);
            }
        }
    }

    // CRandomItem::MapSymbolDraw(): it calls CTextureManager::GetTexture, fptosi, set2DSprite.
    DC_FUNCTION(0x1d6da0, "MapSymbolDraw__11CRandomItemFv", void, CRandomItem_MapSymbolDraw, (Pointer<CRandomItem> self))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29cef0 /* "itempack" */, -1);
        for (int i = 0; turn(i < 32); i++)
        {
            if (self->kinds[i] != -1 && self->amounts[i] == -1)
            {
                int fptosi2 = fptosi(0.1f * (self->places[i].x - 80.0f));
                int fptosi3 = fptosi(0.1f * (self->places[i].z - 80.0f));
                intRect2->x = 80;
                intRect2->y = 104;
                intRect2->w = 8;
                intRect2->h = 8;
                intRect->x = fptosi2 + 388;
                intRect->y = fptosi3 + 72;
                intRect->w = 8;
                intRect->h = 8;
                set2DSprite(0, texture2, intRect, intRect2);
            }
        }
    }

    // CRandomItem::checkEvent(): a leaf (no calls).
    DC_FUNCTION(0x1d6ef0, "checkEvent__11CRandomItemFv", int, CRandomItem_checkEvent, (Pointer<CRandomItem> self))
    {
        for (int i = 0; turn(i < 32); i++)
        {
            int pendingItems = self->pendingItems[i];
            if (pendingItems != -1)
            {
                self->pendingItems[i] = -1;
                return pendingItems;
            }
        }
        return -1;
    }

    // CRandomItem::checkErr(): a leaf (no calls).
    DC_FUNCTION(0x1d6f40, "checkErr__11CRandomItemFv", int, CRandomItem_checkErr, (Pointer<CRandomItem> self))
    {
        for (int i = 0; turn(i < 32); i++)
        {
            int getErrors = self->getErrors[i];
            if (getErrors > 0 && getErrors < 3)
            {
                self->getErrors[i] = 3;
                return 1;
            }
        }
        return 0;
    }

    // CRandomItem::Set(float *, int, int, int): it calls CRandomItem::CheckID, sceVu0CopyVector.
    DC_FUNCTION(0x1d71f0, "Set__11CRandomItemFPfiii", void, CRandomItem_Set, (Pointer<CRandomItem> self, int a1, int a2, int a3, int a4))
    {
        int iD = CRandomItem_CheckID(self);
        if (iD == -1)
            return;
        sceVu0CopyVector(int(AddressOf(self, places[iD]).address), a1);
        self->places[iD].y += 1.75f;
        self->kinds[iD] = a2;
        self->amounts[iD] = a3;
        self->itemNos[iD] = a4;
        self->pendingItems[iD] = -1;
        self->states[iD] = 0;
        self->phases[iD] = 0.0f;
        self->getErrors[iD] = 0;
    }

    // CRandomItem::CheckID(): a leaf (no calls).
    DC_FUNCTION(0x1d72d0, "CheckID__11CRandomItemFv", int, CRandomItem_CheckID, (Pointer<CRandomItem> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
            {
                self->phase = 0.0f;
                return -1;
            }
            loopTurned();
            if (self->kinds[i] == -1)
                return i;
            i++;
        }
    }

    // CRandomItem::CheckItemNo(int): a leaf (no calls).
    DC_FUNCTION(0x1d7320, "CheckItemNo__11CRandomItemFi", int, CRandomItem_CheckItemNo, (Pointer<CRandomItem> self, int a1))
    {
        for (int i = 0; turn(i < 32); i++)
        {
            if (self->kinds[i] != -1 && self->itemNos[i] == a1)
                return a1;
        }
        return 0;
    }

    // CRandomItem::Step(): it calls SndSePlay.
    DC_FUNCTION(0x1d7380, "Step__11CRandomItemFv", void, CRandomItem_Step, (Pointer<CRandomItem> self))
    {
        Float f2 = self->phase + 0.05235988f;
        self->phase = f2;
        if (f2 > 3.1415927f)
            self->phase -= 3.1415927f;
        for (int i = 0; turn(i < 32); i++)
        {
            if (self->kinds[i] != -1)
            {
                int states = self->states[i];
                if (states != 2)
                {
                    if (states != 1 && !states)
                    {
                        Float f3 = self->phases[i] + 0.10471976f;
                        self->phases[i] = f3;
                        if (f3 > 3.1415927f)
                        {
                            self->states[i] = 1;
                            self->phases[i] = 0.0f;
                            if (self->itemNos[i] == 0xffffffff)
                                SndSePlay(221, -1, 0);
                            else
                                SndSePlay(222, -1, 0);
                        }
                    }
                }
                else
                {
                    Float f3 = self->phases[i] + 0.10471976f;
                    self->phases[i] = f3;
                    if (f3 > 2.5132742f)
                        self->kinds[i] = -1;
                }
            }
        }
    }

    // CStealItem::Initialize(CFrameVu1 *): a leaf (no calls).
    DC_FUNCTION(0x1d74e0, "Initialize__10CStealItemFP9CFrameVu1", void, CStealItem_Initialize, (Pointer<CStealItem> self, int a1))
    {
        self->model = Pointer<CFrameVu1>(a1);
        for (int i = 0; turn(i < 8); i++)
        {
            self->state[i] = -1;
            self->wordF0[i] = -1;
        }
    }

    // CStealItem::Set(float *, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1d7520, "Set__10CStealItemFPfi", void, CStealItem_Set, (Pointer<CStealItem> self, int a1, int a2))
    {
        int n = -1;
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->state[i] == -1)
            {
                n = i;
                break;
            }
        }
        if (n == -1)
            return;
        sceVu0CopyVector(int(AddressOf(self, pos[n]).address), a1);
        self->baseY[n].bits = *Pointer<uint32_t>(a1 + 4);
        self->state[n] = 0;
        self->speed[n] = 0.5f;
        self->phase[n] = 0.0f;
        self->item[n] = a2;
        self->spinAngle = 0.0f;
    }

    // CStealItem::Step(): it calls sceVu0CopyVector, sinf, sceVu0Normalize, sceVu0ScaleVectorXYZ, DistVector.
    DC_FUNCTION(0x1d7600, "Step__10CStealItemFv", void, CStealItem_Step, (Pointer<CStealItem> self))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        sceVu0CopyVector(vector.address, 0x1ea1d30);
        vector->y = 15.0f;
        Float f2 = self->spinAngle + 0.31415927f;
        self->spinAngle = f2;
        if (f2 >= 6.2831855f)
            self->spinAngle -= 6.2831855f;
        for (int i = 0; turn(i < 8); i++)
        {
            int state = self->state[i];
            if (state != -1 && state != 2)
            {
                if (state != 1)
                {
                    if (!state)
                    {
                        self->speed[i] += 0.05f;
                        Float f3 = 12.0f * sinf(self->phase[i]);
                        self->pos[i].y = self->baseY[i] + f3;
                        self->phase[i] += 0.034906585f;
                        vector2->x = vector->x - self->pos[i].x;
                        vector2->y = vector->y - self->pos[i].y;
                        vector2->z = vector->z - self->pos[i].z;
                        vector2->w = 1.0f;
                        sceVu0Normalize(vector2.address, vector2.address);
                        sceVu0ScaleVectorXYZ(vector2.address, vector2.address, self->speed[i]);
                        self->pos[i].x += vector2->x;
                        self->pos[i].y += vector2->y;
                        self->pos[i].z += vector2->z;
                        if (self->phase[i] >= 1.5707964f)
                            self->state[i] = 1;
                    }
                }
                else if (DistVector2(vector, AddressOf(self, pos[i])) <= 5.0f)
                    self->state[i] = 2;
                else
                {
                    self->speed[i] += 0.02f;
                    vector2->x = vector->x - self->pos[i].x;
                    vector2->y = vector->y - self->pos[i].y;
                    vector2->z = vector->z - self->pos[i].z;
                    vector2->w = 1.0f;
                    sceVu0Normalize(vector2.address, vector2.address);
                    sceVu0ScaleVectorXYZ(vector2.address, vector2.address, self->speed[i]);
                    self->pos[i].x += vector2->x;
                    self->pos[i].y += vector2->y;
                    self->pos[i].z += vector2->z;
                }
            }
        }
    }

    // CStealItem::Draw(): it calls CFrame::SetPosition, CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1d7940, "Draw__10CStealItemFv", void, CStealItem_Draw, (Pointer<CStealItem> self))
    {
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->state[i] != -1)
            {
                CFrame_SetPosition(self->model, AddressOf(self, pos[i]));
                CFrame_SetRotation(self->model, self->spinAngle, 0.0f, 0.0f);
                MGDraw(self->model);
            }
        }
    }

    // CStealItem::checkEvent(): a leaf (no calls).
    DC_FUNCTION(0x1d79e0, "checkEvent__10CStealItemFv", int, CStealItem_checkEvent, (Pointer<CStealItem> self))
    {
        for (int i = 0; turn(i < 8); i++)
        {
            int state = self->state[i];
            if (state != -1 && state == 2)
            {
                self->state[i] = -1;
                return self->item[i];
            }
        }
        return -1;
    }

    // CMonstorUnit::GetMonstorNum(): a leaf (no calls).
    DC_FUNCTION(0x1d7a40, "GetMonstorNum__12CMonstorUnitFv", int, CMonstorUnit_GetMonstorNum, (int self))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
        {
            if (Pointer<MonsterSlot>(i2 * 400 + self + 0x1e3d0)->state != -1)
                i++;
        }
        return i;
    }

    // CMonstorUnit::CheckEventFlag2(): a leaf (no calls).
    DC_FUNCTION(0x1d7f30, "CheckEventFlag2__12CMonstorUnitFv", int, CMonstorUnit_CheckEventFlag2, (int self))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            if (Pointer<MonsterSlot>(i * 400 + self + 0x1e3d0)->state == 2 && Member(MonsterSlot, half0F8, uint32_t(i * 400 + self + 0x1e4c8)))
            {
                Member(MonsterSlot, half0F8, uint32_t(i * 400 + self + 0x1e4c8)) = 0;
                return Member(MonsterSlot, half0F6, uint32_t(i * 400 + self + 0x1e4c6));
            }
        }
        return -1;
    }

    // CMonstorUnit::ArrangementPos(CDungeonMap *, int, int, int): it calls SearchiDoPutArea,
    // CDungeonMap::CheckTreasureBox, CDungeonMap::CheckAtra, CDungeonMap::CheckTrapCircle, DistVector, rand, fptosi,
    // CMonstorUnit::SetupViewMonstor and others.
    DC_FUNCTION(0x1d7fc0, "ArrangementPos__12CMonstorUnitFP11CDungeonMapiii", void, CMonstorUnit_ArrangementPos, (Pointer<CMonstorUnit> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        for (int i = 0; turn(i < 10); i++)
            *Pointer<uint32_t>(i * 4 + (frame + 0) + 192) = 0;
        int i = 0;
        for (;;)
        {
            if (i >= a2)
            {
                CMonstorUnit_SetKey(self);
                return;
            }
            loopTurned();
            int n = 0;
            int i2 = 0;
            while (turn(!n))
            {
                i2++;
                if (i2 >= 65000)
                    n = 1;
                SearchiDoPutArea(a1 + 40016, 0, 0, 20, 20, frame + 0xa0);
                if (CDungeonMap_CheckTreasureBox(a1, frame + 0xa0, 20.0f) && CDungeonMap_CheckAtra(a1, frame + 0xa0, 20.0f) && !CDungeonMap_CheckTrapCircle(a1, frame + 0xa0, 20.0f))
                {
                    int n2 = 0;
                    for (int i3 = 0; turn(i3 < 16); i3++)
                    {
                        if (self->slots[i3].state != -1)
                        {
                            callAt<void>(self->units[i3].charas[0].vtable->getPositionPtr, int(AddressOf(self, units[i3]).address), int(frame + 0xb0));
                            if (DistVector2(frame + 0xb0, frame + 0xa0) <= 25.0f)
                                n2 = 1;
                        }
                    }
                    if (!n2)
                    {
                        int i3 = 0;
                        for (int i4 = 0; turn(i4 < 16); i4++)
                        {
                            if (self->slots[i4].state != -1)
                            {
                                callAt<void>(self->units[i4].charas[0].vtable->getPositionPtr, int(AddressOf(self, units[i4]).address), int(frame + 0xb0));
                                if (DistVector2(frame + 0xb0, frame + 0xa0) <= 480.0f)
                                    i3++;
                            }
                        }
                        if (i3 < 3)
                        {
                            int fptosi2 = a3;
                            if (a3 == -1)
                            {
                                int rand2 = rand();
                                fptosi2 = fptosi(Float(self->baseModelCount) * Float(rand2) / 2.1474836e+09f);
                                int half078 = self->params[fptosi2].half078;
                                if (half078 && half078 != 3)
                                {
                                    if (*Pointer<uint32_t>(fptosi2 * 4 + (frame + 0) + 192))
                                        continue;
                                    *Pointer<uint32_t>(fptosi2 * 4 + (frame + 0) + 192) = 1;
                                }
                            }
                            CMonstorUnit_SetupViewMonstor(self, fptosi2, frame + 0xa0, -1);
                            n = 1;
                        }
                    }
                }
            }
            i++;
        }
    }

    // CMonstorUnit::AllBin2(): a leaf (no calls).
    DC_FUNCTION(0x1d8360, "AllBin2__12CMonstorUnitFv", void, CMonstorUnit_AllBin2, (int self))
    {
        for (int i = 0; turn(i < 16); i++)
            Member(MonsterSlot, bin2, uint32_t(i * 400 + self + 0x1e3e0)) = 300;
    }

    // CMonstorUnit::PalletSet(): it calls MGGetAmbient, MGSetAmbient.
    DC_FUNCTION(0x1d83b0, "PalletSet__12CMonstorUnitFv", void, CMonstorUnit_PalletSet, (Pointer<CMonstorUnit> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        MGGetAmbient(vector);
        int currentUnit = self->currentUnit;
        if (self->slots[currentUnit].pallet > 0)
        {
            vector->x = self->slots[currentUnit].colorR;
            vector->y = self->slots[self->currentUnit].colorG;
            vector->z = self->slots[self->currentUnit].colorB;
        }
        vector->w = self->slots[self->currentUnit].alphaNow;
        int currentUnit2 = self->currentUnit;
        if (self->slots[currentUnit2].tintOn)
        {
            vector->x = self->slots[currentUnit2].tintR;
            vector->y = self->slots[self->currentUnit].tintG;
            vector->z = self->slots[self->currentUnit].tintB;
            self->slots[self->currentUnit].tintOn = 0;
        }
        MGSetAmbient(vector);
    }

    // CMonstorUnit::PalletStep(): it calls MGGetAmbient, sceVu0CopyVector.
    DC_FUNCTION(0x1d8570, "PalletStep__12CMonstorUnitFv", void, CMonstorUnit_PalletStep, (Pointer<CMonstorUnit> self))
    {
        Frame<0x30> frame;
        int currentUnit = self->currentUnit;
        int alphaWait = self->slots[currentUnit].alphaWait;
        if (!alphaWait)
        {
            self->slots[currentUnit].alphaNow -= self->slots[currentUnit].alpha;
            int currentUnit2 = self->currentUnit;
            if (self->slots[currentUnit2].alphaNow <= 0.0f)
                self->slots[currentUnit2].alphaNow = 0.0f;
            int currentUnit3 = self->currentUnit;
            if (self->slots[currentUnit3].alphaNow >= 128.0f)
                self->slots[currentUnit3].alphaNow = 128.0f;
        }
        else
            self->slots[currentUnit].alphaWait = alphaWait - 1;
        int currentUnit2 = self->currentUnit;
        self->slots[currentUnit2].shadowOn = uint16_t(self->slots[currentUnit2].shadowFlag);
        int currentUnit3 = self->currentUnit;
        if (self->slots[currentUnit3].alphaNow <= 32.0f)
            self->slots[currentUnit3].shadowOn = 0;
        MGGetAmbient(frame + 0x20);
        int currentUnit4 = self->currentUnit;
        int n = currentUnit4 * 5;
        sceVu0CopyVector(self.address + n * 80 + 0x1e510, frame + 0x20);
        int currentUnit5 = self->currentUnit;
        if (self->slots[currentUnit5].pallet <= 0)
            return;
        self->slots[currentUnit5].pulse += self->slots[currentUnit5].pulseStep;
        int currentUnit6 = self->currentUnit;
        if (self->slots[currentUnit6].pulseStep <= 0.0f)
        {
            if (self->slots[currentUnit6].pulse <= 0.0f)
            {
                self->slots[currentUnit6].pulse = 0.0f;
                int currentUnit7 = self->currentUnit;
                self->slots[currentUnit7].pulseStep *= -1.0f;
                int currentUnit8 = self->currentUnit;
                self->slots[currentUnit8].pallet--;
            }
        }
        else if (self->slots[currentUnit6].pulse >= 1.0f)
        {
            self->slots[currentUnit6].pulse = 1.0f;
            int currentUnit7 = self->currentUnit;
            self->slots[currentUnit7].pulseStep *= -1.0f;
        }
        for (int i = 0; turn(i < 3); i++)
        {
            int currentUnit7 = self->currentUnit;
            *Pointer<uint32_t>(i * 4 + (currentUnit7 * 400 + self.address) + 0x1e510) = (asFloat(*Pointer<uint32_t>(i * 4 + (currentUnit7 * 400 + self.address) + 0x1e510)) + self->slots[currentUnit7].pulse * (asFloat(*Pointer<uint32_t>(i * 4 + (currentUnit7 * 400 + self.address) + 0x1e500)) - asFloat(*Pointer<uint32_t>(i * 4 + (frame + 0) + 32)))).bits;
        }
    }

    // CMonstorUnit::SoundCheck(): it calls SndSeSeqPlayStop, SndGetVolPan, SndSetSeVolf, SndSetSePanf, SndSePlay.
    DC_FUNCTION(0x1d8990, "SoundCheck__12CMonstorUnitFv", void, CMonstorUnit_SoundCheck, (Pointer<CMonstorUnit> self))
    {
        Frame<0x70> frame;
        Pointer<MonstorSoundCheckFrame> monstorSoundCheckFrame(frame + 0x0);
        Pointer<MonsterModel> monsterModel = AddressOf(self, units[self->currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(frame + 0x50));
        int currentUnit = self->currentUnit;
        Float motionFrame = self->units[currentUnit].charas[0].motionFrame;
        Float f2 = 50.0f;
        Float f3 = 500.0f;
        if (self->slots[currentUnit].half040 == 2)
        {
            f2 = 350.0f;
            f3 = 1000.0f;
        }
        if (self->sounds[currentUnit].loopFrom <= motionFrame && self->sounds[currentUnit].loopTo > motionFrame)
        {
            SndSeSeqPlayStop(self->sounds[currentUnit].loopSe, self->sounds[currentUnit].loopLength, currentUnit << 1);
            SndGetVolPan(frame + 0x60, frame + 0x64, frame + 0x50, f2, f3);
            int currentUnit2 = self->currentUnit;
            SndSetSeVolf(self->sounds[currentUnit2].loopSe, monstorSoundCheckFrame->volume, currentUnit2 << 1);
            int currentUnit3 = self->currentUnit;
            SndSetSePanf(self->sounds[currentUnit3].loopSe, monstorSoundCheckFrame->pan, currentUnit3 << 1);
        }
        for (int i = 0; turn(i < 16); i++)
        {
            int currentUnit2 = self->currentUnit;
            int frameWait2 = self->sounds[currentUnit2].frameWait[i];
            if (frameWait2 > 0)
                self->sounds[currentUnit2].frameWait[i] = frameWait2 - 1;
            else
            {
                int frameSe = self->sounds[currentUnit2].frameSe[i];
                if (frameSe != -1 && self->sounds[currentUnit2].frameFrom[i] <= motionFrame && self->sounds[currentUnit2].frameTo[i] > motionFrame)
                {
                    SndSePlay(frameSe, -1, 0);
                    SndGetVolPan(frame + 0x68, frame + 0x6c, frame + 0x50, f2, f3);
                    SndSetSeVolf(self->sounds[self->currentUnit].frameSe[i], monstorSoundCheckFrame->volume2, 0);
                    SndSetSePanf(self->sounds[self->currentUnit].frameSe[i], monstorSoundCheckFrame->pan2, 0);
                    self->sounds[self->currentUnit].frameWait[i] = 10;
                }
            }
        }
    }

    // set3DCellModel(float *, char *, float, int, int, int, int): it calls CTextureManager::GetTexture,
    // MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1d92f0, "set3DCellModel__FPfPcfiiii", void, set3DCellModel, (int a0, int a1, Float a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        Pointer<IntVector> intVector(frame + 0x80);
        Pointer<IntVector> intVector2(frame + 0x90);
        Pointer<IntVector> intVector3(frame + 0xa0);
        Pointer<IntVector> intVector4(frame + 0xb0);
        Pointer<IntRect> intRect(frame + 0xc0);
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
        set3DSprite2(0, texture2, intRect, intVector, intVector2, intVector3, intVector4, 128);
    }

    // InitBee(CFrame *, int): it calls CFrame::GetFrameNum, printf, rand, fptosi.
    DC_FUNCTION(0x1d9420, "InitBee__FP6CFramei", void, InitBee, (int a0, int a1))
    {
        int frameNum = CFrame_GetFrameNum(a0);
        printf(int(0x29cf40 /* "bee num = %d\n" */), frameNum);
        for (int i = 0; turn(i < frameNum * a1); i++)
        {
            BeeTbl[i].frame = 6.0f * Float(rand()) / 2.1474836e+09f;
            BeeTbl[i].row = fptosi(2.0f * Float(rand()) / 2.1474836e+09f);
        }
        int i = 0;
        for (;;)
        {
            if (i >= frameNum)
            {
                printf(int(0x29cf50 /* "INIT BEE END!!\n" */));
                return;
            }
            loopTurned();
            *Pointer<uint16_t>(a0 + i * 624 + 176) = 0;
            i++;
        }
    }

    // DrawBee(CFrame *, int): it calls CFrame::GetFrameNum, MGSetGsZBUF, setAlphaFlag, CFrame::GetLWMatrix,
    // sceVu0InterVectorXYZ, fptosi, set3DCellModel, MGSetGsALPHA.
    DC_FUNCTION(0x1d9590, "DrawBee__FP6CFramei", void, DrawBee, (int a0, int a1))
    {
        Frame<0x130> frame;
        Pointer<FVector> vector(frame + 0x110);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x120);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x128);
        int frameNum = CFrame_GetFrameNum(a0);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend &= -13;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        setAlphaFlag(0, gsAlphaFields);
        int i = 0;
        int i2 = 2;
        for (;;)
        {
            if (i2 >= frameNum)
            {
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
                return;
            }
            loopTurned();
            CFrame_GetLWMatrix(a0 + i2 * 624, frame + 0x90);
            CFrame_GetLWMatrix(Pointer<CFrame>(a0 + i2 * 624)->parent, frame + 0xd0);
            for (int i3 = 0; turn(i3 < a1); i3++)
            {
                sceVu0InterVectorXYZ(vector.address, frame + 0x100, frame + 0xc0, 1.0f / Float(a1) * Float(i3));
                vector->w = 1.0f;
                int fptosi2 = fptosi(BeeTbl[i].frame);
                int n = BeeTbl[i].row << 6;
                int n2 = fptosi2 << 6;
                set3DCellModel(vector, 0x29cf60 /* "c15a03" */, 7.0f, n2, n, n2 + 64, n + 64);
                Float f2 = BeeTbl[i].frame + 0.2f;
                BeeTbl[i].frame = f2;
                if (f2 > 5.0f)
                    BeeTbl[i].frame = 0.0f;
                i++;
            }
            i2++;
        }
    }

    // CMonstorUnit::DrawShadowMonstor(): it calls CFrame::SetPosition, CFrame::SetRotation, MGDrawShadowFast.
    DC_FUNCTION(0x1d9800, "DrawShadowMonstor__12CMonstorUnitFv", void, CMonstorUnit_DrawShadowMonstor, (int self))
    {
        Frame<0x90> frame;
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x291810);
        for (int i = 0; turn(i < 16); i++)
        {
            if (Pointer<MonsterSlot>(i * 400 + self + 0x1e3d0)->state == 2 && Member(MonsterSlot, shadowOn, uint32_t(i * 400 + self + 0x1e4a0)) && Member(MonsterSlot, mimicState, uint32_t(i * 400 + self + 0x1e4a4)) && Member(MonsterModel, charas[0].partFrame, uint32_t(i * 13584 + self + 0x1fd90)))
            {
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(i * 13584 + self + 0x1fd70))->shadowStep, int(i * 13584 + self + 0x1fcd0), int(i * 400 + self));
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(i * 13584 + self + 0x1fd70))->getPositionPtr, int(i * 13584 + self + 0x1fcd0), int(frame + 0x60));
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(i * 13584 + self + 0x1fd70))->getRotationPtr, int(i * 13584 + self + 0x1fcd0), int(frame + 0x70));
                CFrame_SetPosition(Member(MonsterModel, charas[0].partFrame, uint32_t(i * 13584 + self + 0x1fd90)), frame + 0x60);
                CFrame_SetRotation(Member(MonsterModel, charas[0].partFrame, uint32_t(i * 13584 + self + 0x1fd90)), 0.0f, asFloat(*Pointer<uint32_t>(frame + 0x74)), 0.0f);
                *Pointer<uint32_t>(frame + 0x64) = (asFloat(*Pointer<uint32_t>(frame + 0x64)) - Member(MonsterSlot, shadowLen, uint32_t(i * 400 + self + 0x1e49c))).bits;
                MGDrawShadowFast(Member(MonsterModel, charas[0].partFrame, uint32_t(i * 13584 + self + 0x1fd90)), frame + 0x60, frame + 0x80);
            }
        }
    }

    // CMonstorUnit::SelectAttachi(): it calls rand, fptosi.
    DC_FUNCTION(0x1d9d60, "SelectAttachi__12CMonstorUnitFv", int, CMonstorUnit_SelectAttachi, (Pointer<CMonstorUnit> self))
    {
        if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 71)
            return -1;
        int fptosi2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
        int n = 0;
        int n2 = 0;
        for (int i = 1; turn(i < 5); i++)
        {
            int currentUnit = self->currentUnit;
            if (self->slots[currentUnit].halves02A[n2] < self->slots[currentUnit].halves02A[i])
            {
                n2 = i;
                n = 1;
            }
        }
        if (fptosi2 < 30 && n)
        {
            int n3 = n2 + 81;
            if (n3 >= 81 && n3 < 86)
                return n3;
            return -1;
        }
        int n3 = self->slots[self->currentUnit].half028 + 111;
        if (n3 >= 111 && n3 < 121)
            return n3;
        return -1;
    }

    // CMonstorUnit::MoveCheck2(): it calls sceVu0CopyVector, sceVu0Normalize, DistVector, sceVu0InnerProduct.
    DC_FUNCTION(0x1dcdd0, "MoveCheck2__12CMonstorUnitFv", void, CMonstorUnit_MoveCheck2, (Pointer<CMonstorUnit> self))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<FVector> vector3(frame + 0x60);
        Pointer<FVector> vector4(frame + 0x80);
        Pointer<FVector> vector5(frame + 0x90);
        Pointer<FVector> vector6(frame + 0xa0);
        Pointer<FVector> vector7(frame + 0xb0);
        sceVu0CopyVector(vector.address, 0x1ea1d30);
        Pointer<MonsterModel> monsterModel = AddressOf(self, units[self->currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(vector3.address));
        int currentUnit = self->currentUnit;
        Float x4 = vector3->x;
        vector2->x = x4 + self->slots[currentUnit].dirX * self->slots[currentUnit].move;
        int currentUnit2 = self->currentUnit;
        vector2->y = vector3->y + self->slots[currentUnit2].dirY * self->slots[currentUnit2].move;
        int currentUnit3 = self->currentUnit;
        Float z = vector3->z;
        vector2->z = z + self->slots[currentUnit3].dirZ * self->slots[currentUnit3].move;
        vector4->x = vector2->x - x4;
        vector4->y = 0.0f;
        vector4->z = vector2->z - z;
        vector4->w = 1.0f;
        sceVu0Normalize(vector4.address, vector4.address);
        int currentUnit4 = self->currentUnit;
        int n = currentUnit4 * 5;
        sceVu0Normalize(frame + 0x70, self.address + n * 80 + 0x1e430);
        sceVu0CopyVector(vector6.address, vector.address);
        sceVu0CopyVector(vector7.address, vector2.address);
        vector6->y = 1.0f;
        vector7->y = 1.0f;
        Float distVector2 = DistVector2(vector6, vector7);
        if (distVector2 > 6.0f + self->slots[self->currentUnit].radius)
            return;
        if (vector2->y >= 18.0f + vector->y)
            return;
        vector5->x = vector->x - vector3->x;
        vector5->z = vector->z - vector3->z;
        vector5->y = 0.0f;
        vector5->w = 1.0f;
        sceVu0Normalize(vector5.address, vector5.address);
        if (sceVu0InnerProduct(vector4.address, vector5.address) <= 0.0f)
            return;
        self->slots[self->currentUnit].dirX = 0.0f;
        self->slots[self->currentUnit].dirY = 0.0f;
        self->slots[self->currentUnit].dirZ = 0.0f;
        self->slots[self->currentUnit].move = 0.0f;
    }

    // CMonstorUnit::MoveChecMonster(): it calls sceVu0Normalize, sceVu0CopyVector, DistVector, sceVu0InnerProduct.
    DC_FUNCTION(0x1dd140, "MoveChecMonster__12CMonstorUnitFv", void, CMonstorUnit_MoveChecMonster, (Pointer<CMonstorUnit> self))
    {
        Frame<0xe0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0xa0);
        Pointer<FVector> vector5(frame + 0xb0);
        Pointer<FVector> vector6(frame + 0xc0);
        Pointer<FVector> vector7(frame + 0xd0);
        Pointer<MonsterModel> monsterModel = AddressOf(self, units[self->currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(vector3.address));
        int currentUnit = self->currentUnit;
        Float x4 = vector3->x;
        vector2->x = x4 + self->slots[currentUnit].dirX * self->slots[currentUnit].move;
        int currentUnit2 = self->currentUnit;
        vector2->y = vector3->y + self->slots[currentUnit2].dirY * self->slots[currentUnit2].move;
        int currentUnit3 = self->currentUnit;
        Float z = vector3->z;
        vector2->z = z + self->slots[currentUnit3].dirZ * self->slots[currentUnit3].move;
        vector4->x = vector2->x - x4;
        vector4->y = 0.0f;
        vector4->z = vector2->z - z;
        vector4->w = 1.0f;
        sceVu0Normalize(vector4.address, vector4.address);
        int currentUnit4 = self->currentUnit;
        int n = currentUnit4 * 5;
        sceVu0Normalize(frame + 0x90, self.address + n * 80 + 0x1e430);
        sceVu0CopyVector(vector7.address, vector2.address);
        vector7->y = 1.0f;
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            if (self->slots[i].state == 2 && i != self->currentUnit)
            {
                callAt<void>(self->units[i].charas[0].vtable->getPositionPtr, int(AddressOf(self, units[i]).address), int(vector.address));
                sceVu0CopyVector(vector6.address, vector.address);
                vector6->y = 1.0f;
                Float distVector2 = DistVector2(vector6, vector7);
                Float collisionWidth = self->slots[i].collisionWidth;
                if (distVector2 <= collisionWidth + self->slots[self->currentUnit].collisionWidth && vector2->y < vector->y + 2.0f * collisionWidth)
                {
                    vector5->x = vector->x - vector3->x;
                    vector5->z = vector->z - vector3->z;
                    vector5->y = 0.0f;
                    vector5->w = 1.0f;
                    sceVu0Normalize(vector5.address, vector5.address);
                    if (sceVu0InnerProduct(vector4.address, vector5.address) > 0.0f)
                        break;
                }
            }
            i++;
        }
        self->slots[self->currentUnit].dirX = 0.0f;
        self->slots[self->currentUnit].dirY = 0.0f;
        self->slots[self->currentUnit].dirZ = 0.0f;
        self->slots[self->currentUnit].move = 0.0f;
    }

    // CMonstorUnit::CleanViewMonstor(int): a leaf (no calls).
    DC_FUNCTION(0x1df9f0, "CleanViewMonstor__12CMonstorUnitFi", void, CMonstorUnit_CleanViewMonstor, (Pointer<CMonstorUnit> self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
            {
                self->uraDungeon = a1;
                self->liveCount = 0;
                return;
            }
            loopTurned();
            self->slots[i].state = -1;
            self->slots[i].timer08 = 0;
            self->slots[i].timer0C = 0;
            self->slots[i].bin2 = 0;
            self->slots[i].timer14 = 0;
            self->slots[i].polyCount = 0;
            self->slots[i].dirZ = 0.0f;
            self->slots[i].dirY = 0.0f;
            self->slots[i].dirX = 0.0f;
            self->slots[i].lookAtZ = 0.0f;
            self->slots[i].lookAtY = 0.0f;
            self->slots[i].lookAtX = 0.0f;
            self->slots[i].move = 0.0f;
            self->slots[i].rotation = 0.0f;
            self->slots[i].fall = 1;
            self->slots[i].radius = 13.0f;
            self->slots[i].collisionWidth = 13.0f;
            self->slots[i].half094 = 0;
            self->slots[i].muteki = 0;
            self->slots[i].dropItem2 = -1;
            self->slots[i].clipLevel = 300.0f;
            self->slots[i].colOff = 0;
            self->slots[i].shot = -1;
            self->slots[i].shot2 = -1;
            self->slots[i].hitDmgVol = -1;
            self->slots[i].shadowLen = 1.0f;
            self->slots[i].lockOnTrg = 0;
            self->slots[i].lockOnWidth = 1.0f;
            self->slots[i].lockOnHeight = 1.0f;
            self->slots[i].lockOnDist = 120.0f;
            self->slots[i].lockOnSw = 1;
            self->slots[i].mimicState = -1;
            self->slots[i].stealItem = -1;
            self->slots[i].dropItem = 0;
            self->slots[i].half0F6 = -1;
            self->slots[i].half0F8 = 0;
            self->slots[i].alphaNow = 128.0f;
            self->slots[i].alpha = 0.0f;
            self->slots[i].alphaWait = 0;
            self->slots[i].pallet = 0;
            self->slots[i].gravity = 0;
            self->slots[i].tintOn = 0;
            self->slots[i].half0F4 = 0;
            self->slots[i].woken = 0;
            self->slots[i].partCount = 0;
            self->slots[i].shadowOn = 1;
            self->slots[i].shadowFlag = 1;
            self->slots[i].vec170.x = 0.0f;
            self->slots[i].vec170.y = 0.0f;
            self->slots[i].vec170.z = 0.0f;
            self->slots[i].vec170.w = 1.0f;
            self->slots[i].push = 0.0f;
            self->slots[i].pushDecel = 0.0f;
            self->slots[i].pushScale = 1.0f;
            self->word50[i] = 0;
            Pointer<CDataAlloc2> allocs = self->allocs[i];
            if (allocs)
                allocs->used = 0;
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                self->work[i].used[i2] = 0;
                self->work[i].frameFrom[i2] = 0.0f;
            }
            for (int i2 = 0; turn(i2 < 16); i2++)
                self->dmgCols[i].used[i2] = 0;
            for (int i2 = 0; turn(i2 < 12); i2++)
            {
                self->movCols[i].frame[i2] = nullptr;
                self->movCols[i].used[i2] = 0;
                self->movCols[i].count = 0;
            }
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                self->sounds[i].frameSe[i2] = -1;
                self->sounds[i].frameWait[i2] = 0;
            }
            self->sounds[i].loopSe = -1;
            self->shots[i].frame = 0;
            self->shots[i].state = 0;
            self->shots2[i].frame = 0;
            self->shots2[i].state = 0;
            i++;
        }
    }
}
