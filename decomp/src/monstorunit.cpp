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
    DC_FUNCTION(0x1d9210, "DrawMonstorCursor__12CMonstorUnitFv", void, CMonstorUnit_DrawMonstorCursor, (Pointer<CMonstorUnit> self))
    {
        Frame<0x50> frame;
        Pointer<FVector> position(frame + 0x40);
        World &w = world();
        for (int unit = 0; turn(unit < 16); unit++)
        {
            if (self->slots[unit].woken)
            {
                self->units[unit].charas[0].vtable->getPositionPtr(AddressOf(self, units[unit]), position);
                position->y += self->units[unit].charas[0].shopTalkScale;
                CFrame_SetPosition(w.dunLockOnFrame, position);
                MGDraw(w.dunLockOnFrame);
            }
        }
    }

    // void CMonstorUnit::SetKey(): the monsters' keys (their AI's moves) set.
    DC_FUNCTION(0x1d7c80, "SetKey__12CMonstorUnitFv", void, CMonstorUnit_SetKey, (Pointer<CMonstorUnit> self))
    {
        Frame<0x90> frame;
        Pointer<uint32_t> values(frame + 0x80);
        World &w = world();
        int i = 0;
        uint32_t choice = keyChoices().choice2;
        setAll(values, {196, 198});
        values[2] = choice;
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
        int count = 0;
        int dropItem;
        for (;;)
        {
            int roll = rand();
            int liveCount = self->liveCount;
            int slot = fptosi(Float(liveCount) * Float(roll) / 2.1474836e+09f);
            if (slot < 0 || slot >= liveCount)
                slot = 0;
            if (self->slots[slot].state != -1)
            {
                dunNumber = w.dunNumber;
                if (uint32_t(dunNumber) < 7)
                {
                    jumpTable();
                    switch (dunNumber)
                    {
                    case 0:
                        dropItem = 195;
                        break;
                    case 1:
                        dropItem = values[i];
                        break;
                    case 2:
                        dropItem = 201;
                        break;
                    case 3:
                        dropItem = 202;
                        break;
                    case 4:
                        dropItem = 203;
                        break;
                    case 5:
                        dropItem = 204;
                        break;
                    default:
                        dropItem = 206;
                        break;
                    }
                }
                else
                    dropItem = -1;
                if (self->slots[slot].dropItem2 == -1 && self->slots[slot].mayDrop)
                {
                    printf("check ---> %d\n", CDngStatusData_SearchItemIndexNo(w.dunStatus, dropItem));
                    if (CDngStatusData_SearchItemIndexNo(w.dunStatus, dropItem) < 0 && !CRandomItem_CheckItemNo(w.dunRandomItem, dropItem))
                        self->slots[slot].dropItem2 = dropItem;
                    i++;
                    i2--;
                    if (i2 <= 0)
                        return;
                }
                count++;
                if (count < 9999)
                    loopTurned();
                else
                {
                    self->slots[slot].mayDrop = 1;
                    loopTurned();
                }
            }
            else
                loopTurned();
        }
    }

    // void CMonstorUnit::SetupBaseModel(int, int, int, CDataAlloc2<1> *): a monster's base model set up.
    DC_FUNCTION(0x1dfe90, "SetupBaseModel__12CMonstorUnitFiiiP14CDataAlloc2<1>", int, CMonstorUnit_SetupBaseModel, (Pointer<CMonstorUnit> self, int baseModel, int monstorNo, int textureGroup, Pointer<CDataAlloc2> dataAlloc))
    {
        Frame<0x150> frame;
        Pointer<char> file(frame + 0xa0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xe0);
        Pointer<FileSize> fileSize(frame + 0x14c);
        World &w = world();
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        sprintf(file, "dun/monstor/%s.chr", MonstorTable + monstorNo, textureGroup, dataAlloc);
        LoadFile(file, w.readBuffer, 0);
        wait_now_loading_vsync();
        CCharacter_InitializeTexAnime(AddressOf(self, baseModels[baseModel]), MonsterTexAnim, 320);
        self->baseModels[baseModel].charas[0].vtable->loadPackData3(AddressOf(self, baseModels[baseModel]), w.readBuffer, "info.cfg", dataAlloc, 42, dataAlloc, 1, 0);
        CFrame_SetAttr(self->baseModels[baseModel].charas[0].rootFrame, frameAttributes, 1, 64);
        SetFrameAttr(self->baseModels[baseModel].charas[0].rootFrame, 1);
        for (int partName = 0; turn(partName < 3); partName++)
        {
            if (MonstorTable[monstorNo].partNames[partName].name[0])
            {
                sprintf(file, "dun/monstor/%s.chr", AddressOf(MonstorTable + monstorNo, modelName.name[(partName + 1) * 16]));
                LoadFile(file, w.readBuffer, 0);
                wait_now_loading_vsync();
                self->baseModels[baseModel].charas[partName + 1].vtable->loadPackData(AddressOf(self, baseModels[baseModel].charas[partName + 1]), w.readBuffer, "info.cfg", dataAlloc, dataAlloc);
                CFrame_SetAttr(self->baseModels[baseModel].charas[partName + 1].rootFrame, frameAttributes, 1, 64);
                SetFrameAttr(self->baseModels[baseModel].charas[partName + 1].rootFrame, 1);
            }
        }
        sprintf(file, "dun/monstor/%s.stb", AddressOf(MonstorTable + monstorNo, scriptName));
        LoadFile(file, w.readBuffer, fileSize);
        wait_now_loading_vsync();
        self->baseData[baseModel] = dataAlloc->base + (dataAlloc->used << 4);
        CDataAlloc2_1_Alloc(dataAlloc, (((fileSize->size >> 6) + 1) << 6) >> 4);
        memcpy(self->baseData[baseModel], w.readBuffer, fileSize->size);
        memcpy(AddressOf(self, params[baseModel]), MonstorTable + monstorNo, 156);
        int partCount = 2;
        if (MonstorTable[monstorNo].rank == 2)
            partCount = 6;
        int shot = MonstorTable[monstorNo].shot;
        if (shot != -1)
        {
            int eFFECT_PACK_Entry = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, BtEntryEffectTbl->effects[shot], w.readBuffer, textureGroup, dataAlloc, partCount);
            if (eFFECT_PACK_Entry == -1)
                printf("******* ShotEntry Error !!***********\n");
            else
                self->params[baseModel].shot = eFFECT_PACK_Entry;
        }
        shot = MonstorTable[monstorNo].shot2;
        if (shot != -1)
        {
            int eFFECT_PACK_Entry = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, BtEntryEffectTbl->effects[shot], w.readBuffer, textureGroup, dataAlloc, partCount);
            if (eFFECT_PACK_Entry == -1)
                printf("******* ShotEntry Error !!***********\n");
            else
                self->params[baseModel].shot2 = eFFECT_PACK_Entry;
        }
        self->baseModelCount++;
        return 1;
    }
    DC_WAITS(0x1dfe90);

    // void CMonstorUnit::Step(int): the monsters' frame: their moves, attacks, deaths and drops. The ABS gain's
    // instruction (0x1DF2A0) stays the port's cheats' hook.
    DC_FUNCTION(0x1dd540, "Step__12CMonstorUnitFi", void, CMonstorUnit_Step, (Pointer<CMonstorUnit> self, int stopped))
    {
        Frame<0x180> frame;
        Pointer<FVector> position(frame + 0x90);
        Pointer<FVector> q(frame + 0xa0);
        Pointer<FVector> out(frame + 0xb0);
        Pointer<BoxCorners> boxCorners(frame + 0xc0);
        Pointer<FVector> position2(frame + 0xe0);
        Pointer<FVector> position3(frame + 0xf0);
        Pointer<FVector> vector(frame + 0x100);
        Pointer<FVector> out2(frame + 0x110);
        Pointer<FVector> xyz(frame + 0x120);
        Pointer<FVector> delta(frame + 0x130);
        Pointer<FVector> out3(frame + 0x140);
        Pointer<FVector> out4(frame + 0x150);
        Pointer<FVector> out5(frame + 0x160);
        Pointer<FVector> out6(frame + 0x170);
        World &w = world();
        CMonstorUnit_CheckViewLevel(self);
        if (stopped)
        {
            self->stepHeld = 1;
            return;
        }
        if (self->stepHeld)
        {
            for (int unit = 0; turn(unit < 16); unit++)
            {
                if (self->slots[unit].state == 2)
                {
                    self->slots[unit].nextMotionFlags &= -5;
                    if (self->slots[unit].nextMotionFlags == 2)
                    {
                        self->units[unit].charas[0].motionNo = self->slots[unit].nextMotion;
                        self->units[unit].charas[0].motionFlags = 2;
                        self->units[unit].charas[0].motionOverride = -1.0f;
                        Float nextMotionOverride = self->slots[unit].nextMotionOverride;
                        if (nextMotionOverride >= 0.0f)
                            self->units[unit].charas[0].motionOverride = nextMotionOverride;
                        for (int partCount = 0; turn(partCount < self->slots[unit].partCount); partCount++)
                        {
                            self->units[unit].charas[partCount + 1].motionNo = self->slots[unit].nextMotion;
                            self->units[unit].charas[partCount + 1].motionFlags = 2;
                            self->units[unit].charas[partCount + 1].motionOverride = -1.0f;
                            Float nextMotionOverride2 = self->slots[unit].nextMotionOverride;
                            if (nextMotionOverride2 >= 0.0f)
                                self->units[unit].charas[partCount + 1].motionOverride = nextMotionOverride2;
                        }
                    }
                    else
                    {
                        self->units[unit].charas[0].motionNo = self->slots[unit].nextMotion;
                        self->units[unit].charas[0].motionFlags = 0;
                        self->units[unit].charas[0].motionOverride = -1.0f;
                        Float nextMotionOverride = self->slots[unit].nextMotionOverride;
                        if (nextMotionOverride >= 0.0f)
                            self->units[unit].charas[0].motionOverride = nextMotionOverride;
                        for (int partCount = 0; turn(partCount < self->slots[unit].partCount); partCount++)
                        {
                            self->units[unit].charas[partCount + 1].motionNo = self->slots[unit].nextMotion;
                            self->units[unit].charas[partCount + 1].motionFlags = 0;
                            self->units[unit].charas[partCount + 1].motionOverride = -1.0f;
                            Float nextMotionOverride2 = self->slots[unit].nextMotionOverride;
                            if (nextMotionOverride2 >= 0.0f)
                                self->units[unit].charas[partCount + 1].motionOverride = nextMotionOverride2;
                        }
                    }
                }
            }
            self->stepHeld = 0;
        }
        btActStatus().hitTagKind = -1;
        for (int currentUnit = 0; turn(currentUnit < 16); currentUnit++)
        {
            if (self->slots[currentUnit].state == 2)
            {
                self->currentUnit = currentUnit;
                if (self->slots[self->currentUnit].stopEnded)
                {
                    self->slots[self->currentUnit].nextMotionFlags &= -5;
                    int currentUnit2 = self->currentUnit;
                    if (self->slots[currentUnit2].nextMotionFlags == 2)
                    {
                        self->units[currentUnit2].charas[0].motionNo = self->slots[currentUnit2].nextMotion;
                        self->units[currentUnit2].charas[0].motionFlags = 2;
                        self->units[currentUnit2].charas[0].motionOverride = -1.0f;
                        int currentUnit3 = self->currentUnit;
                        Float nextMotionOverride = self->slots[currentUnit3].nextMotionOverride;
                        if (nextMotionOverride >= 0.0f)
                            self->units[currentUnit3].charas[0].motionOverride = nextMotionOverride;
                        int partCount = 0;
                        for (;;)
                        {
                            int currentUnit4 = self->currentUnit;
                            if (partCount >= self->slots[currentUnit4].partCount)
                                break;
                            loopTurned();
                            self->units[currentUnit4].charas[partCount + 1].motionNo = self->slots[currentUnit4].nextMotion;
                            self->units[currentUnit4].charas[partCount + 1].motionFlags = 2;
                            self->units[currentUnit4].charas[partCount + 1].motionOverride = -1.0f;
                            int currentUnit5 = self->currentUnit;
                            Float nextMotionOverride2 = self->slots[currentUnit5].nextMotionOverride;
                            if (nextMotionOverride2 >= 0.0f)
                                self->units[currentUnit5].charas[partCount + 1].motionOverride = nextMotionOverride2;
                            partCount++;
                        }
                    }
                    else
                    {
                        self->units[currentUnit2].charas[0].motionNo = self->slots[currentUnit2].nextMotion;
                        self->units[currentUnit2].charas[0].motionFlags = 0;
                        self->units[currentUnit2].charas[0].motionOverride = -1.0f;
                        int partCount = 0;
                        for (;;)
                        {
                            int currentUnit3 = self->currentUnit;
                            if (partCount >= self->slots[currentUnit3].partCount)
                                break;
                            loopTurned();
                            self->units[currentUnit3].charas[partCount + 1].motionNo = self->slots[currentUnit3].nextMotion;
                            self->units[currentUnit3].charas[partCount + 1].motionFlags = 0;
                            self->units[currentUnit3].charas[partCount + 1].motionOverride = -1.0f;
                            int currentUnit4 = self->currentUnit;
                            Float nextMotionOverride = self->slots[currentUnit4].nextMotionOverride;
                            if (nextMotionOverride >= 0.0f)
                                self->units[currentUnit4].charas[partCount + 1].motionOverride = nextMotionOverride;
                            partCount++;
                        }
                    }
                    self->slots[self->currentUnit].stopEnded = 0;
                }
                if (self->slots[self->currentUnit].mimicState)
                {
                    if (self->uraDungeon)
                        self->slots[self->currentUnit].bin2 = 180;
                    w.workBuffer->used = 0;
                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    self->slots[self->currentUnit].polys = n1_Alloc;
                    int currentUnit2 = self->currentUnit;
                    self->units[currentUnit2].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit2]), position);
                    int polyCount3 = setCollisionData(w.nowDngMap, self->slots[self->currentUnit].polys, position, 30.0f, 5.0f);
                    self->slots[self->currentUnit].polyCount = polyCount3;
                    int polyCount = self->slots[self->currentUnit].polyCount;
                    Float x = position->x;
                    boxCorners->maxX = 30.0f + x;
                    Float y = position->y;
                    boxCorners->maxY = 80.0f + y;
                    Float z = position->z;
                    boxCorners->maxZ = 30.0f + z;
                    boxCorners->minX = x - 30.0f;
                    boxCorners->minY = y - 80.0f;
                    boxCorners->minZ = z - 30.0f;
                    for (int slot = 0; turn(slot < 16); slot++)
                    {
                        if (slot != self->currentUnit && self->slots[slot].state == 2)
                        {
                            self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), position2);
                            CFrame_SetPosition(self->frame, position2);
                            Float x2 = 2.0f * (0.1f * self->slots[slot].collisionWidth);
                            CFrame_SetScale2(self->frame, x2, x2, x2);
                            int polyCount2 = self->slots[self->currentUnit].polyCount;
                            int polyCount4 = CFrame_PickUpNearPoly(self->frame, self->slots[self->currentUnit].polys + polyCount2 * 80, boxCorners);
                            self->slots[self->currentUnit].polyCount += polyCount4;
                        }
                    }
                    if (self->slots[self->currentUnit].polyCount >= 400)
                        printf("err %d\n", self->slots[self->currentUnit].polyCount);
                    int dmg = CMonstorUnit_CheckDmg(self);
                    if (dmg != 2)
                    {
                        if (dmg == 1)
                        {
                            CRunScript_run(AddressOf(self, scripts[self->currentUnit]), 110);
                            self->word50[self->currentUnit] = 1;
                        }
                    }
                    else
                    {
                        CRunScript_run(AddressOf(self, scripts[self->currentUnit]), 120);
                        self->word50[self->currentUnit] = 1;
                    }
                    int currentUnit3 = self->currentUnit;
                    if (self->slots[currentUnit3].stopTimer > 0)
                    {
                        CMonstorUnit_PalletStep(self);
                        if (self->slots[self->currentUnit].muteki > 0)
                            self->slots[self->currentUnit].muteki--;
                    }
                    else
                    {
                        if (!self->word50[currentUnit3])
                        {
                            if (self->slots[currentUnit3].mimicState == 1)
                            {
                                CRunScript_run(AddressOf(self, scripts[currentUnit3]), 50);
                                self->slots[self->currentUnit].mimicState = -1;
                            }
                            else
                                CRunScript_run(AddressOf(self, scripts[currentUnit3]), 100);
                            self->word50[self->currentUnit] = 1;
                        }
                        else
                        {
                            CRunScript_resume(AddressOf(self, scripts[currentUnit3]));
                            if (self->scripts[self->currentUnit].finished)
                                self->word50[self->currentUnit] = 0;
                        }
                        int currentUnit4 = self->currentUnit;
                        self->units[currentUnit4].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit4]), position);
                        if (self->slots[self->currentUnit].push > 0.0f)
                        {
                            sceVu0CopyVector(AddressOf(self, slots[self->currentUnit].dirX), AddressOf(self, slots[self->currentUnit].pushDirection));
                            self->slots[self->currentUnit].move = self->slots[self->currentUnit].push;
                            self->slots[self->currentUnit].push -= self->slots[self->currentUnit].pushDecel;
                            if (self->slots[self->currentUnit].push <= 0.0f)
                            {
                                self->slots[self->currentUnit].push = 0.0f;
                                self->slots[self->currentUnit].move = 0.0f;
                            }
                        }
                        if (self->slots[self->currentUnit].colOff <= 0)
                            CMonstorUnit_MoveCheck2(self);
                        if (self->slots[self->currentUnit].colOff <= 0)
                            CMonstorUnit_MoveChecMonster(self);
                        self->slots[self->currentUnit].polyCount = polyCount;
                        if (0.0f != self->slots[self->currentUnit].move || (self->slots[self->currentUnit].fall && 0.0f == self->slots[self->currentUnit].move))
                        {
                            q->x = position->x + 10.0f * self->slots[self->currentUnit].dirX;
                            q->y = position->y + 10.0f * self->slots[self->currentUnit].dirY;
                            q->z = position->z + 10.0f * self->slots[self->currentUnit].dirZ;
                            position->y += 5.0f;
                            q->y += 5.0f;
                            if (CheckHit(self->slots[self->currentUnit].polys, self->slots[self->currentUnit].polyCount, position, q, out, 0, 0) >= 0 && self->slots[self->currentUnit].colOff <= 0)
                            {
                                position->y -= 5.0f;
                                self->slots[self->currentUnit].move = 0.0f;
                                int currentUnit5 = self->currentUnit;
                                self->units[currentUnit5].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit5]), position);
                            }
                            else
                            {
                                position->y -= 5.0f;
                                int currentUnit5 = self->currentUnit;
                                if (self->slots[currentUnit5].fall && self->slots[currentUnit5].height > 0.0001f)
                                {
                                    q->x = position->x + self->slots[currentUnit5].dirX * self->slots[currentUnit5].move;
                                    q->y = position->y + (self->slots[self->currentUnit].dirY * self->slots[self->currentUnit].move - 0.2f);
                                    q->z = position->z + self->slots[self->currentUnit].dirZ * self->slots[self->currentUnit].move;
                                }
                                else
                                {
                                    q->x = position->x + self->slots[currentUnit5].dirX * self->slots[currentUnit5].move;
                                    q->y = position->y + self->slots[self->currentUnit].dirY * self->slots[self->currentUnit].move;
                                    q->z = position->z + self->slots[self->currentUnit].dirZ * self->slots[self->currentUnit].move;
                                }
                                int currentUnit6 = self->currentUnit;
                                self->units[currentUnit6].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit6]), q);
                                if (self->slots[self->currentUnit].fall && self->slots[self->currentUnit].height > 0.0001f)
                                {
                                    Float distance = DistVector2(q, position);
                                    self->slots[self->currentUnit].move = distance;
                                    q->x -= position->x;
                                    q->y -= position->y;
                                    q->z -= position->z;
                                    sceVu0Normalize(self.address + (self->currentUnit * 5) * 80 + 0x1e430, q);
                                }
                            }
                            int currentUnit5 = self->currentUnit;
                            self->units[currentUnit5].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit5]), position3);
                            position3->y += 5.0f;
                            if (CheckWidth(self->slots[self->currentUnit].polys, self->slots[self->currentUnit].polyCount, position3, self->slots[self->currentUnit].radius, vector, 0))
                            {
                                vector->y -= 5.0f;
                                int currentUnit6 = self->currentUnit;
                                self->units[currentUnit6].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit6]), vector);
                            }
                        }
                        self->slots[self->currentUnit].height = 0.0f;
                        int currentUnit5 = self->currentUnit;
                        self->units[currentUnit5].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit5]), position);
                        position->y += 10.0f;
                        if (CheckHitVertical(self->slots[self->currentUnit].polys, self->slots[self->currentUnit].polyCount, position, -130.0f, out, 0) >= 0)
                        {
                            Float y2 = position->y - 10.0f;
                            position->y = y2;
                            Float y3 = out->y;
                            if (y2 < y3)
                            {
                                position->y = y3;
                                if (self->slots[self->currentUnit].fall)
                                {
                                    self->slots[self->currentUnit].dirY *= -1.0f;
                                    if (self->slots[self->currentUnit].dirY > 0.0f)
                                    {
                                        self->slots[self->currentUnit].move *= 0.5f * (2.0f - self->slots[self->currentUnit].dirY);
                                        if (self->slots[self->currentUnit].move < 0.2f)
                                            self->slots[self->currentUnit].move = 0.0f;
                                    }
                                }
                            }
                            self->slots[self->currentUnit].height = position->y - out->y;
                            self->slots[self->currentUnit].groundY = out->y;
                            int currentUnit6 = self->currentUnit;
                            if (self->slots[currentUnit6].fall)
                            {
                                self->units[currentUnit6].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit6]), position);
                                int currentUnit7 = self->currentUnit;
                                if (!self->slots[currentUnit7].gravity)
                                    self->units[currentUnit7].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit7]), out);
                            }
                        }
                        int currentUnit6 = self->currentUnit;
                        if (0.0f != self->slots[currentUnit6].rotation)
                        {
                            self->units[currentUnit6].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit6]), out2);
                            int currentUnit7 = self->currentUnit;
                            self->units[currentUnit7].charas[0].vtable->getRotationPtr(AddressOf(self, units[currentUnit7]), xyz);
                            sceVu0SubVector(delta, self.address + (self->currentUnit * 5) * 80 + 0x1e440, out2);
                            Float angle = atan2f(delta->x, delta->z);
                            xyz->y = AngleInterpolate(xyz->y, angle, self->slots[self->currentUnit].rotation, 0);
                            int currentUnit8 = self->currentUnit;
                            self->units[currentUnit8].charas[0].vtable->setRotationPtr(AddressOf(self, units[currentUnit8]), xyz);
                            if (!AngleCmp(xyz->y, angle, 0.05235988f))
                                self->slots[self->currentUnit].rotation = 0.0f;
                        }
                        if (self->slots[self->currentUnit].muteki > 0)
                            self->slots[self->currentUnit].muteki--;
                        if (self->slots[self->currentUnit].colOff > 0)
                            self->slots[self->currentUnit].colOff--;
                        if (self->shots[self->currentUnit].state == 2)
                        {
                            int shot = self->slots[self->currentUnit].shot;
                            Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                            CSHOT_EFFECT_Set(AddressOf(dunMonsterData, effects[shot]), AddressOf(self, shots[self->currentUnit].vec10[0]), AddressOf(self, shots[self->currentUnit]), -1, -1, 0, 0, -1);
                            dunMonsterData->lastEffect = shot;
                            CSHOT_EFFECT_PACK_SetUserID2(w.dunMonsterData, self->currentUnit);
                            if (self->shots[self->currentUnit].dmg != -1)
                                CSHOT_EFFECT_PACK_SetDmg(w.dunMonsterData, self->shots[self->currentUnit].dmg);
                            self->shots[self->currentUnit].state = 0;
                        }
                        if (self->shots2[self->currentUnit].state == 2)
                        {
                            int shot = self->slots[self->currentUnit].shot2;
                            Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                            CSHOT_EFFECT_Set(AddressOf(dunMonsterData, effects[shot]), AddressOf(self, shots2[self->currentUnit].vec10[0]), AddressOf(self, shots2[self->currentUnit]), -1, -1, 0, 0, -1);
                            dunMonsterData->lastEffect = shot;
                            CSHOT_EFFECT_PACK_SetUserID2(w.dunMonsterData, self->currentUnit);
                            if (self->shots2[self->currentUnit].dmg != -1)
                                CSHOT_EFFECT_PACK_SetDmg(w.dunMonsterData, self->shots2[self->currentUnit].dmg);
                            self->shots2[self->currentUnit].state = 0;
                        }
                        CMonstorUnit_PalletStep(self);
                        CMonstorUnit_SoundCheck(self);
                        if (self->slots[self->currentUnit].state == -1)
                        {
                            Pointer<CDngStatusData> dunStatus = w.dunStatus;
                            int chara = dunStatus->chara;
                            int weaponSlots = dunStatus->weaponSlots[chara];
                            int flag = 0;
                            if (!CDngStatusData_CheckDefaultWeapon(dunStatus, chara))
                                flag = 1;
                            if (dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
                                flag = 1;
                            if (self->slots[self->currentUnit].killedBy == chara && !flag)
                            {
                                int weaponMaxExp = GetWeaponMaxExp(AddressOf(dunStatus, charaWeapons[chara].weapons[weaponSlots]));
                                int points = self->slots[self->currentUnit].points;
                                if (self->uraDungeon)
                                    points = points << 1;
                                if (self->work[self->currentUnit].hitStatus & 8192)
                                    points = fptosi(Float(points) * 1.2f);
                                if (w.dunStatus->limitZone == 10)
                                {
                                    dunStatus->charaWeapons[chara].weapons[weaponSlots].abs -= points;
                                    if (dunStatus->charaWeapons[chara].weapons[weaponSlots].abs <= 0)
                                        dunStatus->charaWeapons[chara].weapons[weaponSlots].abs = 0;
                                }
                                else
                                {
                                    int added = portSite(0x1df2a0, {{7, points}, {19, AddressOf(dunStatus, charaWeapons[chara].weapons[weaponSlots])}}, 7);
                                    int held = dunStatus->charaWeapons[chara].weapons[weaponSlots].abs;
                                    if (held < weaponMaxExp)
                                    {
                                        int total = held + added;
                                        if (total >= weaponMaxExp)
                                        {
                                            dunStatus->charaWeapons[chara].weapons[weaponSlots].abs = weaponMaxExp;
                                            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId);
                                            dngMessMan().itemValue1 = dunStatus->charaWeapons[chara].weapons[weaponSlots].level;
                                            dngMessMan().messageId = 150;
                                            dngMessMan().framesLeft = 480;
                                            dngMessMan().altWindow = 0;
                                            dunStatus->charaWeapons[chara].weapons[weaponSlots].abs = weaponMaxExp;
                                        }
                                        else
                                            dunStatus->charaWeapons[chara].weapons[weaponSlots].abs = total;
                                    }
                                }
                            }
                            if (self->work[self->currentUnit].hitStatus & 16)
                                CUserStatus_AddDrink(w.dunStatus, chara, 10, 255.0f);
                            int currentUnit7 = self->currentUnit;
                            if (self->slots[currentUnit7].dropItem > 0)
                            {
                                self->units[currentUnit7].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit7]), out3);
                                out3->x += 1.5f;
                                out3->y -= self->slots[self->currentUnit].height;
                                out3->x += 1.5f;
                                CRandomItem_Set(w.dunRandomItem, out3, 1, self->slots[self->currentUnit].dropItem, -1);
                                self->slots[self->currentUnit].dropChance = 0;
                            }
                            if (self->slots[self->currentUnit].rank != 2 && self->slots[self->currentUnit].mayDrop)
                            {
                                printf("************ item = %d ************ \n", self->slots[self->currentUnit].dropItem2);
                                int currentUnit8 = self->currentUnit;
                                if (self->slots[currentUnit8].dropItem2 == -1 && self->slots[currentUnit8].item0E0 != -1 && 100.0f * Float(rand()) / 2.1474836e+09f < 10.0f)
                                {
                                    self->slots[self->currentUnit].dropItem2 = uint16_t(self->slots[self->currentUnit].item0E0);
                                }
                                int dropItem = self->slots[self->currentUnit].dropItem2;
                                if (dropItem != -1)
                                {
                                    if (SetGateKeyStack(dropItem))
                                    {
                                        int currentUnit9 = self->currentUnit;
                                        self->units[currentUnit9].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit9]), out4);
                                        out4->y -= self->slots[self->currentUnit].height;
                                        CRandomItem_Set(w.dunRandomItem, out4, 1, -1, self->slots[self->currentUnit].dropItem2);
                                    }
                                }
                                else
                                {
                                    int selectAttachi = CMonstorUnit_SelectAttachi(self);
                                    int currentUnit9 = self->currentUnit;
                                    if (self->slots[currentUnit9].killedBy == 0xffffffff && selectAttachi != -1)
                                    {
                                        self->units[currentUnit9].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit9]), out5);
                                        out5->y -= self->slots[self->currentUnit].height;
                                        CRandomItem_Set(w.dunRandomItem, out5, 1, -1, selectAttachi);
                                        self->slots[self->currentUnit].dropItem2 = selectAttachi;
                                    }
                                    else
                                        self->slots[currentUnit9].dropItem2 = -1;
                                }
                                if (self->slots[self->currentUnit].dropItem2 == -1)
                                {
                                    int dropChance = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                                    int currentUnit9 = self->currentUnit;
                                    if (dropChance < self->slots[currentUnit9].dropChance)
                                    {
                                        int dropAmount = self->slots[currentUnit9].dropAmount;
                                        Float roll = Float(dropAmount) * Float(rand()) / 2.0f / 2.1474836e+09f;
                                        int amounts = dropAmount + fptosi(roll);
                                        if (self->work[currentUnit9].hitStatus & 2)
                                            amounts = amounts << 1;
                                        if (self->work[currentUnit9].hitStatus & 4 && amounts >= 2)
                                            amounts = int(Double(amounts) * 0.5);
                                        self->units[currentUnit9].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit9]), out6);
                                        out6->y -= self->slots[self->currentUnit].height;
                                        CRandomItem_Set(w.dunRandomItem, out6, 1, amounts, -1);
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
        Pointer<FVector> position(frame + 0x110);
        Pointer<FVector> position2(frame + 0x120);
        Pointer<FVector> transformed(frame + 0x130);
        Pointer<FMatrix> rotation(frame + 0x140);
        Pointer<FMatrix> matrix(frame + 0x180);
        Pointer<FVector> out(frame + 0x1c0);
        Pointer<FVector> out2(frame + 0x1d0);
        Pointer<FVector> kickBack(frame + 0x1e0);
        Pointer<FVector> direction(frame + 0x1f0);
        Pointer<FVector> out3(frame + 0x200);
        Pointer<FVector> out4(frame + 0x210);
        Pointer<FVector> kickBack2(frame + 0x220);
        Pointer<FVector> direction2(frame + 0x230);
        Pointer<FVector> vector(frame + 0x240);
        Pointer<FVector> direction3(frame + 0x250);
        Pointer<FVector> direction4(frame + 0x260);
        World &w = world();
        int result = 0;
        int flag = 0;
        if (self->slots[self->currentUnit].stopTimer <= 0)
        {
            for (int tagId = 0; turn(tagId < 16); tagId++)
            {
                int currentUnit = self->currentUnit;
                if (self->dmgCols[currentUnit].used[tagId])
                {
                    Float motionFrame = self->units[currentUnit].charas[0].motion.state.time;
                    if (self->dmgCols[currentUnit].frameFrom[tagId] < motionFrame && self->dmgCols[currentUnit].frameTo[tagId] > motionFrame)
                    {
                        int damage = self->dmgCols[currentUnit].damage[tagId];
                        if (self->slots[currentUnit].bin2 > 0)
                            damage = damage << 1;
                        int entry = CCollisionData_Set(w.dunCollision, AddressOf(self, dmgCols[currentUnit].pos[tagId]), damage, 2, self->dmgCols[currentUnit].radius[tagId], 0.0f, 1, self->dmgCols[currentUnit].kind[tagId], self->dmgCols[currentUnit].attribute[tagId], 0);
                        Pointer<CCollisionData> dunCollision = w.dunCollision;
                        dunCollision->entries[dunCollision->lastSet].tagKind = self->currentUnit * 5 + 200;
                        dunCollision->entries[dunCollision->lastSet].tagId = tagId;
                        currentUnit = self->currentUnit;
                        if (self->dmgCols[currentUnit].kind[tagId] == 3)
                        {
                            Float knockAngle = self->dmgCols[currentUnit].knockAngle[tagId];
                            if (0.0f == knockAngle)
                            {
                                sceVu0CopyVector(position, AddressOf(CharaMain, position));
                                int currentUnit2 = self->currentUnit;
                                self->units[currentUnit2].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit2]), position2);
                                position->x -= position2->x;
                                position->y = 0.0f;
                                position->z -= position2->z;
                                position->w = 1.0f;
                                sceVu0Normalize(position, position);
                                dunCollision = w.dunCollision;
                                sceVu0Normalize(direction3, position);
                                sceVu0ScaleVectorXYZ(AddressOf(dunCollision, entries[entry].vec20[0]), direction3, 1.0f);
                            }
                            else
                            {
                                if (knockAngle >= 180.0f)
                                    knockAngle -= 360.0f;
                                Pointer<Float> rotation2(self->units[currentUnit].charas[0].vtable->getRotation(AddressOf(self, units[currentUnit])));
                                Float knockDir = 0.017453292f * knockAngle + rotation2[1];
                                if (knockDir > 6.2831855f)
                                    knockDir -= 6.2831855f;
                                if (knockDir < -3.1415927f)
                                    knockDir += 6.2831855f;
                                *transformed = {0.0f, 0.0f, 1.0f, 0.0f};
                                sceVu0UnitMatrix(matrix);
                                sceVu0RotMatrixY(rotation, matrix, knockDir);
                                sceVu0ApplyMatrix(transformed, rotation, transformed);
                                dunCollision = w.dunCollision;
                                sceVu0Normalize(direction4, transformed);
                                sceVu0ScaleVectorXYZ(AddressOf(dunCollision, entries[entry].vec20[0]), direction4, 1.0f);
                            }
                        }
                    }
                }
            }
        }
        int currentUnit = self->currentUnit;
        if (self->slots[currentUnit].life <= 0)
        {
            if (self->slots[currentUnit].stopTimer > 0)
            {
                self->slots[currentUnit].stopTimer = 0;
                self->slots[self->currentUnit].stopEnded = 1;
            }
            return 0;
        }
        self->slots[currentUnit].dmgId = -1;
        if (self->slots[self->currentUnit].stopTimer > 0)
        {
            self->slots[self->currentUnit].tintR = 160.0f;
            self->slots[self->currentUnit].tintG = 160.0f;
            self->slots[self->currentUnit].tintB = 160.0f;
            self->slots[self->currentUnit].tintOn = 1;
            self->slots[self->currentUnit].stopTimer--;
            if (!self->slots[self->currentUnit].stopTimer)
                self->slots[self->currentUnit].stopEnded = 1;
        }
        if (self->slots[self->currentUnit].slowTimer > 0)
        {
            self->slots[self->currentUnit].tintR = 25.0f;
            self->slots[self->currentUnit].tintG = 37.5f;
            self->slots[self->currentUnit].tintB = 63.75f;
            self->slots[self->currentUnit].tintOn = 1;
        }
        if (self->slots[self->currentUnit].bin2 > 0)
        {
            self->slots[self->currentUnit].tintR = 127.5f;
            self->slots[self->currentUnit].tintG = 80.0f;
            self->slots[self->currentUnit].tintB = 15.0f;
            self->slots[self->currentUnit].tintOn = 1;
            self->slots[self->currentUnit].bin2--;
        }
        currentUnit = self->currentUnit;
        if (self->slots[currentUnit].poisonTimer > 0)
        {
            self->slots[currentUnit].tintR = 47.0f;
            self->slots[self->currentUnit].tintG = 0.5f;
            self->slots[self->currentUnit].tintB = 63.75f;
            self->slots[self->currentUnit].tintOn = 1;
            self->slots[self->currentUnit].poisonTimer--;
            currentUnit = self->currentUnit;
            if (!self->slots[currentUnit].poisonTimer)
            {
                self->slots[currentUnit].poisonTimer = 180;
                currentUnit = self->currentUnit;
                Float maxLife = 0.1f * Float(self->slots[currentUnit].maxLife);
                self->slots[currentUnit].life -= fptosi(maxLife);
                result = 1;
                if (self->slots[self->currentUnit].life <= 0)
                {
                    self->slots[self->currentUnit].life = 0;
                    self->liveCount--;
                    result = 2;
                    CDngStatusData_AddKills(w.dunStatus);
                }
                currentUnit = self->currentUnit;
                self->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit]), out);
                out->y += self->units[self->currentUnit].charas[0].shopTalkScale;
                int hitDmgVol = fptosi(maxLife);
                HitValueEntry(w.dunHitValues, out, hitDmgVol, 0, 0);
            }
        }
        currentUnit = self->currentUnit;
        if (self->slots[currentUnit].muteki > 0)
            return result;
        self->slots[currentUnit].wordE4 = 0;
        int area = 0;
        int entry;
        int dmgId;
        for (;; area++)
        {
            if (area >= 16)
                return result;
            loopTurned();
            currentUnit = self->currentUnit;
            if (self->work[currentUnit].used[area])
            {
                Float frameFrom = self->work[currentUnit].frameFrom[area];
                if (0.0f != frameFrom)
                {
                    Float motionFrame = self->units[currentUnit].charas[0].motion.state.time;
                    if (frameFrom >= motionFrame || self->work[currentUnit].frameTo[area] < motionFrame)
                        continue;
                }
                Float radius = self->work[currentUnit].radius[area];
                Pointer<FVector> spot = AddressOf(self, work[currentUnit].pos[area]);
                Pointer<CCollisionData> dunCollision = w.dunCollision;
                entry = 0;
                for (; turn(entry < 96); entry++)
                {
                    if (dunCollision->used[entry] && dunCollision->entries[entry].targetMask & 2 && dunCollision->entries[entry].hitTimer == dunCollision->entries[entry].hitInterval)
                    {
                        Float distance = DistVector2(spot, AddressOf(dunCollision, entries[entry]));
                        if (distance <= radius + dunCollision->entries[entry].radius)
                            break;
                    }
                }
                if (entry >= 96)
                    entry = -1;
                int flag2 = 0;
                if (entry != -1)
                {
                    dunCollision = w.dunCollision;
                    int ownerUnit = dunCollision->entries[entry].ownerUnit;
                    int currentUnit2 = self->currentUnit;
                    if (ownerUnit == currentUnit2)
                        flag2 = 1;
                    if (ownerUnit != -1 && ownerUnit != currentUnit2)
                    {
                        Float roll = 100.0f * Float(rand()) / 2.1474836e+09f;
                        if (dunCollision->entries[entry].attribute & 4096)
                        {
                            if (roll < Float(self->slots[self->currentUnit].statusChance) && !self->slots[self->currentUnit].bin2)
                            {
                                self->slots[self->currentUnit].bin2 = 1800;
                                self->slots[self->currentUnit].poisonTimer = 0;
                                self->slots[self->currentUnit].slowTimer = 0;
                                SndSePlay(111, -1, 0);
                            }
                        }
                        flag2 = 1;
                    }
                }
                if (entry != -1 && !flag2)
                {
                    for (int i = 0; turn(i < 3); i++)
                    {
                        int currentUnit2 = self->currentUnit;
                        if (self->guards[currentUnit2].used[i])
                        {
                            Float motionFrame = self->units[currentUnit2].charas[0].motion.state.time;
                            if (self->guards[currentUnit2].frameFrom[i] <= motionFrame && self->guards[currentUnit2].frameTo[i] >= motionFrame)
                            {
                                dunCollision = w.dunCollision;
                                if (dunCollision->entries[entry].kickBackKind == 2)
                                {
                                    self->units[currentUnit2].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit2]), out2);
                                    sceVu0CopyVector(kickBack, AddressOf(dunCollision, entries[entry].kickBackX));
                                    out2->y = 0.0f;
                                    kickBack->y = 0.0f;
                                    sceVu0SubVector(AddressOf(self, slots[self->currentUnit].pushDirection), out2, kickBack);
                                    Pointer<FVector> knock = AddressOf(self, slots[self->currentUnit].pushDirection);
                                    sceVu0Normalize(knock, knock);
                                    self->slots[self->currentUnit].push = 1.5f * dunCollision->entries[entry].pushSpeed * self->slots[self->currentUnit].pushScale;
                                    self->slots[self->currentUnit].pushDecel = 1.5f * dunCollision->entries[entry].pushDecel * self->slots[self->currentUnit].pushScale;
                                }
                                int tagKind = w.dunCollision->entries[entry].tagKind;
                                if (!w.dunCollision->entries[entry].tagId && (!tagKind || tagKind == 2 || tagKind == 4))
                                    SwordDmgCheck1.from(0x1dae9c, entry * 160)(0.1f, self->slots[self->currentUnit].weaponWear);
                                *direction = {0.0f, 2.5f, 0.0f, 1.0f};
                                int monDmgKind = w.monDmgKind;
                                CHitMark_Set(HitMark + monDmgKind, AddressOf(self, work[self->currentUnit].pos[area]), direction, 2, 0.8f, 0.005f, 0.02f, 1.3f, 32, self->slots[self->currentUnit].groundY);
                                monDmgKind = w.monDmgKind;
                                sceVu0CopyVector(HitPointMark + monDmgKind, AddressOf(self, work[self->currentUnit].pos[area]));
                                HitPointMark[monDmgKind].shown = 1;
                                HitPointMark[monDmgKind].blink = 0;
                                HitPointMark[monDmgKind].timer = 16;
                                SndSePlay(162, -1, 0);
                                flag2 = 1;
                                i = 3;
                            }
                        }
                    }
                }
                dmgId = -1;
                if (entry != -1 && !flag2)
                    break;
            }
        }
        Pointer<CCollisionData> dunCollision = w.dunCollision;
        self->work[self->currentUnit].word500 = area;
        Pointer<CCollisionData> dunCollision2 = w.dunCollision;
        int tagId = dunCollision2->entries[entry].tagId;
        int tagKind = dunCollision2->entries[entry].tagKind;
        if (tagKind != -1)
            dmgId = tagKind * 10;
        if (tagId != -1)
            dmgId += tagId;
        self->slots[self->currentUnit].dmgId = dmgId;
        self->work[self->currentUnit].hitStatus = w.dunCollision->entries[entry].weaponStatus;
        uint32_t attribute = w.dunCollision->entries[entry].attribute;
        printf("element = %d\n", attribute);
        Pointer<WeaponHave> kind;
        switch (int(attribute))
        {
        case 1:
            kind = nullptr;
            break;
        case 2:
            kind = Pointer<WeaponHave>(1);
            break;
        case 4:
            kind = Pointer<WeaponHave>(2);
            break;
        case 8:
            kind = Pointer<WeaponHave>(3);
            break;
        case 16:
            kind = Pointer<WeaponHave>(4);
            break;
        default:
            kind = Pointer<WeaponHave>(5);
            break;
        }
        self->slots[self->currentUnit].hitElement = kind;
        currentUnit = self->currentUnit;
        if (self->slots[currentUnit].stealItem != -1 && self->work[currentUnit].hitStatus & 128)
        {
            Float roll = 100.0f * Float(rand()) / 2.1474836e+09f;
            if (fptosi(roll) < 10 && !CDngStatusData_CheckItemGet(w.dunStatus, self->slots[self->currentUnit].stealItem))
            {
                currentUnit = self->currentUnit;
                self->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit]), out3);
                out3->y += 12.0f;
                CStealItem_Set(StealItem, out3, self->slots[self->currentUnit].stealItem);
                self->slots[self->currentUnit].stealItem = -1;
            }
        }
        if (!w.dunCollision->entries[entry].tagKind || w.dunCollision->entries[entry].tagKind == 2 || w.dunCollision->entries[entry].tagKind == 4)
            SwordDmgCheck1.from(0x1db390, entry * 160)(1.0f, self->slots[self->currentUnit].weaponWear);
        result = 1;
        int flag2 = 0;
        if (!w.dunNumber && w.dunStatus->floor == 14)
            flag2 = 1;
        if ((w.dunNumber != 5 || w.dunStatus->floor != 24) && !flag2)
        {
            if (tagKind == 5 && w.dunCollision->entries[entry].tagId == 6)
                result = 0;
            if (tagKind == 1)
                result = 0;
        }
        dunCollision2 = w.dunCollision;
        if (dunCollision2->entries[entry].kickBackKind == 2)
        {
            currentUnit = self->currentUnit;
            self->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit]), out4);
            sceVu0CopyVector(kickBack2, AddressOf(dunCollision2, entries[entry].kickBackX));
            out4->y = 0.0f;
            kickBack2->y = 0.0f;
            sceVu0SubVector(AddressOf(self, slots[self->currentUnit].pushDirection), out4, kickBack2);
            Pointer<FVector> knock = AddressOf(self, slots[self->currentUnit].pushDirection);
            sceVu0Normalize(knock, knock);
            self->slots[self->currentUnit].push = dunCollision2->entries[entry].pushSpeed * self->slots[self->currentUnit].pushScale;
            self->slots[self->currentUnit].pushDecel = dunCollision2->entries[entry].pushDecel * self->slots[self->currentUnit].pushScale;
        }
        *direction2 = {0.0f, 1.1f, 0.0f, 1.0f};
        int monDmgKind = w.monDmgKind;
        CHitMark_Set(HitMark + monDmgKind, AddressOf(self, work[self->currentUnit].pos[area]), direction2, 0, 0.5f, 0.01f, 0.02f, 1.0f, 32, self->slots[self->currentUnit].groundY);
        currentUnit = self->currentUnit;
        monDmgKind = w.monDmgKind;
        sceVu0CopyVector(HitPointMark + monDmgKind, AddressOf(self, work[currentUnit].pos[area]));
        HitPointMark[monDmgKind].shown = 1;
        HitPointMark[monDmgKind].blink = 0;
        HitPointMark[monDmgKind].timer = 16;
        if (w.monDmgKind == 15)
            w.monDmgKind = 0;
        else
            w.monDmgKind++;
        if (int(kind.address) < 5)
        {
            int weaponSlots = w.dunStatus->weaponSlots[tagKind];
            Float charge = Float(Pointer<WeaponHave>(w.dunStatus->charaWeapons[tagKind].weapons[weaponSlots].element)->elementValues[int(AddressOf(w.dunStatus, charaWeapons[tagKind].weapons[weaponSlots]).address)]);
            if (!w.monDmgStaticSet)
            {
                w.monDmgStatic = 0;
                w.monDmgStaticSet = 1;
            }
            Pointer<FMatrix> anchor = AddressOf(self, work[self->currentUnit].pos[area]).as<FMatrix>();
            int monDmgStatic = w.monDmgStatic;
            CWeaponElement_Set(CWeaponElFx + monDmgStatic * 1984, anchor, anchor, charge, kind.address, self->slots[self->currentUnit].radius);
            monDmgStatic = w.monDmgStatic;
            if (monDmgStatic >= 3)
                w.monDmgStatic = 0;
            else
                w.monDmgStatic = monDmgStatic + 1;
        }
        Float roll = 100.0f * Float(rand()) / 2.1474836e+09f;
        if (self->work[self->currentUnit].hitStatus & 32)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 10.0f && roll < Float(self->slots[self->currentUnit].statusChance))
            {
                self->slots[self->currentUnit].poisonTimer = 180;
                self->slots[self->currentUnit].slowTimer = 0;
            }
            else if (tagKind == -1)
                flag = 1;
        }
        if (self->work[self->currentUnit].hitStatus & 64)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 4.0f && roll < Float(self->slots[self->currentUnit].statusChance))
            {
                if (self->slots[self->currentUnit].stopTimer > 0)
                    self->slots[self->currentUnit].stopTimer = 0;
                else
                {
                    self->slots[self->currentUnit].stopTimer = 300;
                    self->slots[self->currentUnit].poisonTimer = 0;
                    self->slots[self->currentUnit].slowTimer = 0;
                    self->slots[self->currentUnit].bin2 = 0;
                    self->slots[self->currentUnit].move = 0.0f;
                }
            }
            else if (tagKind == -1)
                flag = 1;
        }
        currentUnit = self->currentUnit;
        if (!self->slots[currentUnit].statusChance)
            roll = 100.0f;
        else
            roll = 0.0f;
        if (dunCollision->entries[entry].attribute & 512)
        {
            if (roll < Float(self->slots[currentUnit].statusChance))
            {
                if (!self->slots[currentUnit].stopTimer && !self->slots[currentUnit].bin2)
                {
                    self->slots[currentUnit].poisonTimer = 180;
                    self->slots[self->currentUnit].slowTimer = 0;
                }
            }
            else if (tagKind == -1)
                flag = 1;
        }
        if (dunCollision->entries[entry].attribute & 256)
        {
            if (roll < Float(self->slots[self->currentUnit].statusChance))
            {
                if (self->slots[self->currentUnit].stopTimer <= 0)
                {
                    self->slots[self->currentUnit].stopTimer = 300;
                    self->slots[self->currentUnit].poisonTimer = 0;
                    self->slots[self->currentUnit].slowTimer = 0;
                    self->slots[self->currentUnit].bin2 = 0;
                    self->slots[self->currentUnit].move = 0.0f;
                }
                else
                    self->slots[self->currentUnit].stopTimer = 0;
            }
            else if (tagKind == -1)
                flag = 1;
        }
        if (dunCollision->entries[entry].attribute & 2048)
        {
            currentUnit = self->currentUnit;
            if (roll < Float(self->slots[currentUnit].statusChance))
            {
                if (!self->slots[currentUnit].stopTimer && !self->slots[currentUnit].poisonTimer && !self->slots[currentUnit].bin2)
                    self->slots[currentUnit].slowTimer = 180;
            }
            else if (tagKind == -1)
                flag = 1;
        }
        roll = Float(dunCollision2->entries[entry].attack);
        if (tagKind == 1 || tagKind == 3 || tagKind == 5)
        {
            sceVu0CopyVector(vector, AddressOf(CharaMain, position));
            Float distance = DistVector2(vector, AddressOf(dunCollision2, entries[entry]));
            if (distance <= 20.0f)
            {
                roll *= 1.5f;
                printf("c_dist = %.3f\n", Double(1.5));
            }
            if (distance >= 50.0f)
            {
                Float closeness = (100.0f - (distance - 50.0f)) / 100.0f;
                if (closeness < 0.5f)
                    closeness = 0.5f;
                roll *= closeness;
                printf("c_dist = %.3f\n", Double(closeness));
            }
        }
        uint32_t currentUnit2 = self->currentUnit;
        Float halfDefence = Float(self->slots[int(currentUnit2)].defence);
        if (tagKind == 3)
            halfDefence /= 2.0f;
        roll -= halfDefence;
        if (roll <= 0.0f)
            roll = 1.0f;
        if (attribute)
        {
            Float before = roll;
            Float tagBonus = 0.0f;
            if (tagKind != -1)
            {
                int weaponSlots = w.dunStatus->weaponSlots[tagKind];
                tagBonus = roll * (0.005f * Float(w.dunStatus->charaWeapons[tagKind].weapons[weaponSlots].magic) + 0.004f * Float(kind->elementValues[int(AddressOf(w.dunStatus, charaWeapons[tagKind].weapons[weaponSlots]).address)]));
            }
            roll = (roll + tagBonus) * (0.01f * Float(self->slots[int(currentUnit2)].halves02A[kind.address]));
            if (roll <= 0.0f && before > 0.0f)
                flag = 1;
        }
        int weapon = dunCollision2->entries[entry].weapon;
        if (weapon)
            roll += roll * (0.015f * Float(int8_t(*Pointer<uint8_t>(weapon + self->slots[int(currentUnit2)].modelKind))));
        if (tagKind != -1)
        {
            Float before = roll;
            roll = roll / 100.0f * Float(self->work[int(currentUnit2)].charRate[area * 6 + tagKind]);
            if (roll <= 0.0f)
                roll = 0.0f;
            if (roll <= 0.0f && before > 0.0f)
                flag = 1;
        }
        weapon = w.dunCollision->entries[entry].onlyModelKind;
        if (weapon != -1 && self->slots[int(currentUnit2)].modelKind != weapon)
        {
            roll = 0.0f;
            flag = 1;
        }
        if (self->slots[int(currentUnit2)].bin2 > 0)
            roll /= 2.0f;
        if (tagKind == -1)
            roll *= 0.01f * Float(self->slots[int(currentUnit2)].otherDmgRate);
        if (roll <= 0.0f)
            roll = 0.0f;
        int whole = fptosi(roll);
        int i = whole;
        if (roll - Float(whole) > 0.0f)
            i++;
        if (self->work[int(currentUnit2)].hitStatus & 1024 && roll >= 100.0f)
        {
            uint32_t dunStatus = w.dunStatus.address;
            if (int16_t(*Pointer<uint16_t>(tagKind * 2 + dunStatus + 18)) > 0)
            {
                roll = 0.01f * roll;
                fptosi(roll);
                CUserStatus_AddNowLife(dunStatus, tagKind, int16_t(fptosi(roll)), 255.0f);
            }
        }
        currentUnit = self->currentUnit;
        if (self->work[currentUnit].hitStatus & 4096 && self->slots[currentUnit].rank != 2 && 100.0f * Float(rand()) / 2.1474836e+09f < 1.0f)
            i = self->slots[self->currentUnit].life;
        if (i > 0 && (!tagKind || tagKind == 2 || tagKind == 4) && int(kind.address) >= 0 && int(kind.address) < 5)
            SndSePlay(int(AddressOf(kind, attach[1].vsValues[8]).address), -1, 0);
        btActStatus().hitTagKind = tagKind;
        currentUnit = self->currentUnit;
        int life = self->slots[currentUnit].life;
        int hitDmgVol = portSite(0x1dc3f4, {{2, life}, {20, i}}, 20);
        self->slots[currentUnit].life = life - hitDmgVol;
        currentUnit = self->currentUnit;
        if (self->slots[currentUnit].life <= 0)
        {
            self->slots[currentUnit].killedBy = tagKind;
            self->slots[self->currentUnit].life = 0;
            self->liveCount--;
            result = 2;
            CDngStatusData_AddKills.from(0x1dc484, self.address, tagKind)(w.dunStatus);
            if (self->slots[self->currentUnit].killEvent != -1)
                self->slots[self->currentUnit].killEventDone = 1;
        }
        if (!flag)
        {
            self->slots[self->currentUnit].flashR = 255.0f;
            self->slots[self->currentUnit].flashG = 0.0f;
            self->slots[self->currentUnit].flashB = 0.0f;
            self->slots[self->currentUnit].pallet = 1;
            self->slots[self->currentUnit].pulseStep = 0.08f;
            self->slots[self->currentUnit].pulse = 0.0f;
            HitValueEntry(w.dunHitValues, AddressOf(self, work[self->currentUnit].pos[area]), hitDmgVol, 0, 0);
            SndSePlay(160, -1, 0);
        }
        else
        {
            HitValueEntry(w.dunHitValues, AddressOf(self, work[self->currentUnit].pos[area]), 0, -1, 0);
            self->slots[self->currentUnit].flashR = 255.0f;
            self->slots[self->currentUnit].flashG = 255.0f;
            self->slots[self->currentUnit].flashB = 255.0f;
            self->slots[self->currentUnit].pallet = 1;
            self->slots[self->currentUnit].pulseStep = 0.08f;
            self->slots[self->currentUnit].pulse = 0.0f;
            SndSePlay(159, -1, 0);
        }
        if (w.dunCollision->entries[entry].targetMask != 3)
            w.dunCollision->used[entry] = 0;
        if (result == 2)
            return 2;
        return result;
    }

    // int CRandomItem::CheckPosition(): whether a random item's place is free.
    DC_FUNCTION(0x1d6fa0, "CheckPosition__11CRandomItemFv", int, CRandomItem_CheckPosition, (Pointer<CRandomItem> self))
    {
        Frame<0xd0> frame;
        Pointer<FVector> position(frame + 0xc0);
        World &w = world();
        int hitDmgVol = 0;
        sceVu0CopyVector(position, AddressOf(CharaMain, position));
        for (int getError = 0; turn(getError < 32); getError++)
        {
            if (self->kinds[getError] != -1 && self->states[getError] == 1)
            {
                self->dists[getError] = DistVector2(AddressOf(self, places[getError]), position);
                if (self->getErrors[getError] > 0 && self->dists[getError] >= 8.5f)
                    self->getErrors[getError] = 0;
                if (!self->getErrors[getError] && self->dists[getError] <= 5.0f)
                {
                    if (self->amounts[getError] == -1)
                    {
                        if (self->itemNos[getError] != -1)
                        {
                            int itemGet = CDngStatusData_CheckItemGet(w.dunStatus, self->itemNos[getError]);
                            if (itemGet)
                            {
                                self->getErrors[getError] = itemGet;
                                continue;
                            }
                            self->pendingItems[getError] = self->itemNos[getError];
                            self->kinds[getError] = -1;
                            continue;
                        }
                    }
                    self->states[getError] = 2;
                    if (self->itemNos[getError] == 0xffffffff)
                        SndSePlay(223, -1, 0);
                    hitDmgVol += self->amounts[getError];
                    self->places[getError].y += 5.0f;
                    HitValueEntry(w.dunHitValues, AddressOf(self, places[getError]), hitDmgVol, 1, 0);
                    self->places[getError].y -= 5.0f;
                }
            }
        }
        return hitDmgVol;
    }

    // void CMonstorUnit::CheckViewLevel(): the monsters' view levels by their distance.
    DC_FUNCTION(0x1d99a0, "CheckViewLevel__12CMonstorUnitFv", void, CMonstorUnit_CheckViewLevel, (Pointer<CMonstorUnit> self))
    {
        Frame<0x100> frame;
        Pointer<CheckViewLevelFrame> checkViewLevelFrame(frame + 0x0);
        Pointer<FVector> position(frame + 0x60);
        Pointer<FVector> position2(frame + 0x70);
        World &w = world();
        sceVu0CopyVector(position, AddressOf(CharaMain, position));
        int count = 0;
        for (int i = 0; turn(i < 16); i++)
            checkViewLevelFrame->inView[i] = -1;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            checkViewLevelFrame->levels[slot] = -1;
            self->slots[slot].woken = 0;
            if (self->slots[slot].state != -1 && self->slots[slot].mimicState)
            {
                self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), position2);
                position2->w = 1.0f;
                position->w = 1.0f;
                Float distance = DistVector2(position, position2);
                self->slots[slot].viewDistance = distance;
                if (self->slots[slot].state == 1 && distance < self->slots[slot].clipLevel)
                    self->slots[slot].state = 2;
                if (self->slots[slot].state == 2 && distance > 10.0f + self->slots[slot].clipLevel)
                    self->slots[slot].state = 1;
                if (self->slots[slot].life <= 0)
                    self->slots[slot].state = 2;
                if (self->slots[slot].state == 2)
                {
                    checkViewLevelFrame->inView[count] = slot;
                    count++;
                }
            }
        }
        int level = 0;
        if (count < 5)
            return;
        if (w.dunStatus->floor + 1 == maxFloorTbl_2[w.dunNumber])
            return;
        for (int i = 0; turn(i < count); i++)
        {
            int farthest = -1;
            Float maxDistance = 3200.0f;
            for (int i2 = 0; turn(i2 < count); i2++)
            {
                if (checkViewLevelFrame->inView[i2] != -1)
                {
                    Float viewDistance = self->slots[checkViewLevelFrame->inView[i2]].viewDistance;
                    if (maxDistance > viewDistance)
                    {
                        maxDistance = viewDistance;
                        farthest = i2;
                    }
                }
            }
            if (farthest != -1)
            {
                checkViewLevelFrame->levels[level] = checkViewLevelFrame->inView[farthest];
                checkViewLevelFrame->inView[farthest] = -1;
                level++;
            }
        }
        for (int level2 = 4; turn(level2 < count); level2++)
        {
            int levels = checkViewLevelFrame->levels[level2];
            if (levels != -1 && self->slots[levels].state == 2 && self->slots[levels].life > 0 && self->slots[levels].rank != 2)
            {
                self->slots[levels].state = 1;
                self->slots[levels].woken = 1;
            }
        }
    }

    // void CMainItemModel::Step(): the floor's item models stepped (16).
    DC_FUNCTION(0x1d4e20, "Step__14CMainItemModelFv", void, CMainItemModel_Step, (Pointer<CMainItemModel> self))
    {
        Frame<0x80> frame;
        Pointer<FVector> pos(frame + 0x60);
        Pointer<FVector> out(frame + 0x70);
        World &w = world();
        *out = {0.0f, 1.0f, 0.0f, 0.0f};
        for (int cashe = 0; turn(cashe < 16); cashe++)
        {
            int states = self->states[cashe];
            if (states && states != -1 && states != 3 && states == 2)
            {
                Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[cashe]);
                sceVu0CopyVector(pos, AddressOf(itemModelFrame, position));
                int itemThrowStep = ItemThrowStep(pos, AddressOf(self, throwVecs[cashe]));
                CFrame_SetPosition(itemModelFrame, pos);
                if (itemThrowStep == 2)
                    self->throwTimers[cashe] = 45;
                self->throwTimers[cashe]++;
                if (self->throwTimers[cashe] >= 45)
                {
                    self->throwTimers[cashe] = 0;
                    int cashItems = self->cashItems[self->cashes[cashe]];
                    if (cashItems != 165 && cashItems != 164 && cashItems != 163 && cashItems != 162 && cashItems != 161)
                    {
                        if (cashItems != 152)
                        {
                            switch (cashItems)
                            {
                            case 160:
                                CCollisionData_Set(w.dunCollision, pos, 8, 5, 8.0f, 1.0f, 2, 2, 0, 0);
                                CMainItemModel_DeleteModel(self, cashe);
                                break;
                            case 166:
                                CCollisionData_Set(w.dunCollision, pos, 2, 5, 8.0f, 1.0f, 2, 2, 256, 0);
                                CMainItemModel_DeleteModel(self, cashe);
                                break;
                            case 167:
                                CCollisionData_Set(w.dunCollision, pos, 8, 5, 8.0f, 1.0f, 2, 2, 2048, 0);
                                CMainItemModel_DeleteModel(self, cashe);
                                break;
                            case 169:
                                CCollisionData_Set(w.dunCollision, pos, 2, 5, 8.0f, 1.0f, 2, 2, 512, 0);
                                CMainItemModel_DeleteModel(self, cashe);
                                break;
                            default:
                            {
                                int dunNumber = w.dunNumber + 1;
                                SetBombEffect(pos, 3, dunNumber * 30, 1.0f);
                                CMainItemModel_DeleteModel(self, cashe);
                                break;
                            }
                            }
                        }
                        else
                        {
                            SndSePlay(105, -1, 0);
                            SndSePlay(108, -1, 0);
                            CSHOT_EFFECT_Set(0x1e83900, pos, out, -1, -1, 0, 0, -1);
                            CSHOT_EFFECT_SetDmg(0x1e83900, fptosi(30.0f * Float(w.dunNumber + 1)));
                            CSHOT_EFFECT_SetEnemyAttr(0x1e83900, 1);
                            CSHOT_EFFECT_SetWait(0x1e83900, 2);
                            CMainItemModel_DeleteModel(self, cashe);
                        }
                    }
                    else
                    {
                        SndSePlay(cashItems - 60, -1, 0);
                        SndSePlay(108, -1, 0);
                        Pointer<CShotEffect> shotEffect = (MasekiEffect + (cashItems - 161) * 41312).as<CShotEffect>();
                        CSHOT_EFFECT_Set(shotEffect, pos, out, -1, -1, 0, 0, -1);
                        CSHOT_EFFECT_SetDmg(shotEffect, fptosi(30.0f * Float(w.dunNumber + 1)));
                        CSHOT_EFFECT_SetLifeTime(shotEffect, 10);
                        CSHOT_EFFECT_SetWait(shotEffect, 5);
                        CMainItemModel_DeleteModel(self, cashe);
                    }
                }
            }
        }
    }

    // int CMonstorUnit::SetupViewMonstor(int, float *, int): the monsters in view of a point set up (their distance and
    // angle, the active character's reach).
    DC_FUNCTION(0x1e02b0, "SetupViewMonstor__12CMonstorUnitFiPfi", void, CMonstorUnit_SetupViewMonstor, (Pointer<CMonstorUnit> self, int baseModel, Pointer<FVector> vector, int killEvent))
    {
        World &w = world();
        self->currentUnit = -1;
        for (int currentUnit = 0; turn(currentUnit < 16); currentUnit++)
        {
            if (self->slots[currentUnit].state == -1)
            {
                self->currentUnit = currentUnit;
                break;
            }
        }
        int currentUnit = self->currentUnit;
        if (currentUnit == -1)
            return;
        self->allocs[currentUnit]->used = 0;
        BtSetEventScript(AddressOf(self, scripts[self->currentUnit]), self->baseData[baseModel], self->allocs[self->currentUnit]);
        currentUnit = self->currentUnit;
        CObject_assign(AddressOf(self, units[currentUnit]), AddressOf(self, baseModels[baseModel]));
        self->units[currentUnit].charas[0].bodyRadius = self->baseModels[baseModel].charas[0].bodyRadius;
        self->units[currentUnit].charas[0].shopTalkScale = self->baseModels[baseModel].charas[0].shopTalkScale;
        self->units[currentUnit].charas[0].bodySizeC = self->baseModels[baseModel].charas[0].bodySizeC;
        self->units[currentUnit].charas[0].rootFrame = self->baseModels[baseModel].charas[0].rootFrame;
        self->units[currentUnit].charas[0].partFrame = self->baseModels[baseModel].charas[0].partFrame;
        uint32_t texName = self->baseModels[baseModel].charas[0].texNames[1];
        uint32_t texName2 = self->baseModels[baseModel].charas[0].texNames[2];
        uint32_t texName3 = self->baseModels[baseModel].charas[0].texNames[3];
        self->units[currentUnit].charas[0].texNames[0] = self->baseModels[baseModel].charas[0].texNames[0];
        self->units[currentUnit].charas[0].texNames[1] = texName;
        self->units[currentUnit].charas[0].texNames[2] = texName2;
        self->units[currentUnit].charas[0].texNames[3] = texName3;
        self->units[currentUnit].charas[0].infoCopy = self->baseModels[baseModel].charas[0].infoCopy;
        self->units[currentUnit].charas[0].infoSize = self->baseModels[baseModel].charas[0].infoSize;
        copyBlock(AddressOf(self, units[currentUnit].charas[0].texAnime), AddressOf(self, baseModels[baseModel].charas[0].texAnime), 496, 8);
        self->units[currentUnit].charas[0].frameData = self->baseModels[baseModel].charas[0].frameData;
        self->units[currentUnit].charas[0].shadowFrameData = self->baseModels[baseModel].charas[0].shadowFrameData;
        copyBlock(AddressOf(self, units[currentUnit].charas[0].motion), AddressOf(self, baseModels[baseModel].charas[0].motion), 128, 32);
        copyBlock(AddressOf(self, units[currentUnit].charas[0].shadowMotion), AddressOf(self, baseModels[baseModel].charas[0].shadowMotion), 128, 32);
        copyBlock(AddressOf(self, units[currentUnit].charas[0].motionKeyStart[0]), AddressOf(self, baseModels[baseModel].charas[0].motionKeyStart[0]), 32, 8);
        copyBlock(AddressOf(self, units[currentUnit].charas[0].motionKeyEnd[0]), AddressOf(self, baseModels[baseModel].charas[0].motionKeyEnd[0]), 32, 8);
        copyBlock(AddressOf(self, units[currentUnit].charas[0].motions), AddressOf(self, baseModels[baseModel].charas[0].motions), 1024, 8);
        copyBlock(AddressOf(self, units[currentUnit].charas[0].shadowMotions), AddressOf(self, baseModels[baseModel].charas[0].shadowMotions), 1024, 8);
        copyBlock(AddressOf(self, units[currentUnit].charas[0].motionTypes[0]), AddressOf(self, baseModels[baseModel].charas[0].motionTypes[0]), 32, 8);
        copyBlock(AddressOf(self, units[currentUnit].charas[0].shadowMotionTypes[0]), AddressOf(self, baseModels[baseModel].charas[0].shadowMotionTypes[0]), 32, 8);
        self->units[currentUnit].charas[0].motionOverride = self->baseModels[baseModel].charas[0].motionOverride;
        self->units[currentUnit].charas[0].motionFlags = self->baseModels[baseModel].charas[0].motionFlags;
        self->units[currentUnit].charas[0].motionNo = self->baseModels[baseModel].charas[0].motionNo;
        self->units[currentUnit].charas[0].wordC6C = self->baseModels[baseModel].charas[0].wordC6C;
        self->units[currentUnit].charas[0].motionState = self->baseModels[baseModel].charas[0].motionState;
        self->units[currentUnit].charas[0].cloths = self->baseModels[baseModel].charas[0].cloths;
        copyBlock(AddressOf(self, units[currentUnit].charas[0].clothSlots[0]), AddressOf(self, baseModels[baseModel].charas[0].clothSlots[0]), 32, 8);
        self->units[currentUnit].charas[0].clothWind = self->baseModels[baseModel].charas[0].clothWind;
        self->units[currentUnit].charas[0].lightDim = self->baseModels[baseModel].charas[0].lightDim;
        self->units[currentUnit].charas[0].tintTarget = self->baseModels[baseModel].charas[0].tintTarget;
        copyBlock(AddressOf(self, units[currentUnit].charas[0].tintColors[0]), AddressOf(self, baseModels[baseModel].charas[0].tintColors[0]), 32, 8);
        Float tint = self->baseModels[baseModel].charas[0].tint[1];
        Float tint2 = self->baseModels[baseModel].charas[0].tint[2];
        Float tint3 = self->baseModels[baseModel].charas[0].tint[3];
        self->units[currentUnit].charas[0].tint[0] = self->baseModels[baseModel].charas[0].tint[0];
        self->units[currentUnit].charas[0].tint[1] = tint;
        self->units[currentUnit].charas[0].tint[2] = tint2;
        self->units[currentUnit].charas[0].tint[3] = tint3;
        Float ambientAddG = self->baseModels[baseModel].charas[0].ambientAddG;
        Float ambientAddB = self->baseModels[baseModel].charas[0].ambientAddB;
        Float ambientAlpha = self->baseModels[baseModel].charas[0].ambientAlpha;
        self->units[currentUnit].charas[0].ambientAddR = self->baseModels[baseModel].charas[0].ambientAddR;
        self->units[currentUnit].charas[0].ambientAddG = ambientAddG;
        self->units[currentUnit].charas[0].ambientAddB = ambientAddB;
        self->units[currentUnit].charas[0].ambientAlpha = ambientAlpha;
        uint32_t wordCF = self->baseModels[baseModel].charas[0].wordCF4;
        uint32_t wordCF2 = self->baseModels[baseModel].charas[0].wordCF8;
        Float lightScaleMin = self->baseModels[baseModel].charas[0].lightScaleMin;
        self->units[currentUnit].charas[0].lightScale = self->baseModels[baseModel].charas[0].lightScale;
        self->units[currentUnit].charas[0].wordCF4 = wordCF;
        self->units[currentUnit].charas[0].wordCF8 = wordCF2;
        self->units[currentUnit].charas[0].lightScaleMin = lightScaleMin;
        copyBlock(AddressOf(self, units[currentUnit].charas[0].pointLights[0]), AddressOf(self, baseModels[baseModel].charas[0].pointLights[0]), 96, 8);
        copyBlock(AddressOf(self, units[currentUnit].charas[0].footSounds[0]), AddressOf(self, baseModels[baseModel].charas[0].footSounds[0]), 120, 8);
        self->units[currentUnit].charas[0].footSoundId = self->baseModels[baseModel].charas[0].footSoundId;
        self->units[currentUnit].charas[0].footSoundOn = self->baseModels[baseModel].charas[0].footSoundOn;
        self->units[currentUnit].charas[0].footSoundWait = self->baseModels[baseModel].charas[0].footSoundWait;
        self->units[currentUnit].charas[0].eventsOn = self->baseModels[baseModel].charas[0].eventsOn;
        copyBlock(AddressOf(self, units[currentUnit].charas[0].events[0]), AddressOf(self, baseModels[baseModel].charas[0].events[0]), 640, 8);
        copyBlock(AddressOf(self, units[currentUnit].charas[0].slots1068[0]), AddressOf(self, baseModels[baseModel].charas[0].slots1068[0]), 320, 8);
        self->units[self->currentUnit].charas[0].motionTypes[0] = AddressOf(self, units[self->currentUnit].charas[0].motion);
        currentUnit = self->currentUnit;
        self->units[currentUnit].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit]), vector);
        currentUnit = self->currentUnit;
        self->units[currentUnit].charas[0].vtable->setRotationXyz(AddressOf(self, units[currentUnit]), 0.0f, 0.0f, 0.0f);
        if (w.dunStatus->dungeon == 3 && w.dunStatus->floor == 17 && self->currentUnit == 1)
            InitBee(self->units[1].charas[0].rootFrame, 15);
        self->slots[self->currentUnit].partCount = 0;
        for (int partName = 0; turn(partName < 3); partName++)
        {
            if (self->params[baseModel].partNames[partName].name[0])
            {
                currentUnit = self->currentUnit;
                CObject_assign(AddressOf(self, units[currentUnit].charas[partName + 1]), AddressOf(self, baseModels[baseModel].charas[partName + 1]));
                self->units[currentUnit].charas[partName + 1].bodyRadius = self->baseModels[baseModel].charas[partName + 1].bodyRadius;
                self->units[currentUnit].charas[partName + 1].shopTalkScale = self->baseModels[baseModel].charas[partName + 1].shopTalkScale;
                self->units[currentUnit].charas[partName + 1].bodySizeC = self->baseModels[baseModel].charas[partName + 1].bodySizeC;
                self->units[currentUnit].charas[partName + 1].rootFrame = self->baseModels[baseModel].charas[partName + 1].rootFrame;
                self->units[currentUnit].charas[partName + 1].partFrame = self->baseModels[baseModel].charas[partName + 1].partFrame;
                self->units[currentUnit].charas[partName + 1].texNames[0] = self->baseModels[baseModel].charas[partName + 1].texNames[0];
                self->units[currentUnit].charas[partName + 1].texNames[1] = self->baseModels[baseModel].charas[partName + 1].texNames[1];
                self->units[currentUnit].charas[partName + 1].texNames[2] = self->baseModels[baseModel].charas[partName + 1].texNames[2];
                self->units[currentUnit].charas[partName + 1].texNames[3] = self->baseModels[baseModel].charas[partName + 1].texNames[3];
                self->units[currentUnit].charas[partName + 1].infoCopy = self->baseModels[baseModel].charas[partName + 1].infoCopy;
                self->units[currentUnit].charas[partName + 1].infoSize = self->baseModels[baseModel].charas[partName + 1].infoSize;
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].texAnime), AddressOf(self, baseModels[baseModel].charas[partName + 1].texAnime), 496, 8);
                self->units[currentUnit].charas[partName + 1].frameData = self->baseModels[baseModel].charas[partName + 1].frameData;
                self->units[currentUnit].charas[partName + 1].shadowFrameData = self->baseModels[baseModel].charas[partName + 1].shadowFrameData;
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].motion), AddressOf(self, baseModels[baseModel].charas[partName + 1].motion), 128, 32);
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].shadowMotion), AddressOf(self, baseModels[baseModel].charas[partName + 1].shadowMotion), 128, 32);
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].motionKeyStart[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].motionKeyStart[0]), 32, 8);
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].motionKeyEnd[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].motionKeyEnd[0]), 32, 8);
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].motions), AddressOf(self, baseModels[baseModel].charas[partName + 1].motions), 1024, 8);
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].shadowMotions), AddressOf(self, baseModels[baseModel].charas[partName + 1].shadowMotions), 1024, 8);
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].motionTypes[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].motionTypes[0]), 32, 8);
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].shadowMotionTypes[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].shadowMotionTypes[0]), 32, 8);
                self->units[currentUnit].charas[partName + 1].motionOverride = self->baseModels[baseModel].charas[partName + 1].motionOverride;
                self->units[currentUnit].charas[partName + 1].motionFlags = self->baseModels[baseModel].charas[partName + 1].motionFlags;
                self->units[currentUnit].charas[partName + 1].motionNo = self->baseModels[baseModel].charas[partName + 1].motionNo;
                self->units[currentUnit].charas[partName + 1].wordC6C = self->baseModels[baseModel].charas[partName + 1].wordC6C;
                self->units[currentUnit].charas[partName + 1].motionState = self->baseModels[baseModel].charas[partName + 1].motionState;
                self->units[currentUnit].charas[partName + 1].cloths = self->baseModels[baseModel].charas[partName + 1].cloths;
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].clothSlots[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].clothSlots[0]), 32, 8);
                self->units[currentUnit].charas[partName + 1].clothWind = self->baseModels[baseModel].charas[partName + 1].clothWind;
                self->units[currentUnit].charas[partName + 1].lightDim = self->baseModels[baseModel].charas[partName + 1].lightDim;
                self->units[currentUnit].charas[partName + 1].tintTarget = self->baseModels[baseModel].charas[partName + 1].tintTarget;
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].tintColors[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].tintColors[0]), 32, 8);
                tint = self->baseModels[baseModel].charas[partName + 1].tint[1];
                tint2 = self->baseModels[baseModel].charas[partName + 1].tint[2];
                tint3 = self->baseModels[baseModel].charas[partName + 1].tint[3];
                self->units[currentUnit].charas[partName + 1].tint[0] = self->baseModels[baseModel].charas[partName + 1].tint[0];
                self->units[currentUnit].charas[partName + 1].tint[1] = tint;
                self->units[currentUnit].charas[partName + 1].tint[2] = tint2;
                self->units[currentUnit].charas[partName + 1].tint[3] = tint3;
                self->units[currentUnit].charas[partName + 1].ambientAddR = self->baseModels[baseModel].charas[partName + 1].ambientAddR;
                self->units[currentUnit].charas[partName + 1].ambientAddG = self->baseModels[baseModel].charas[partName + 1].ambientAddG;
                self->units[currentUnit].charas[partName + 1].ambientAddB = self->baseModels[baseModel].charas[partName + 1].ambientAddB;
                self->units[currentUnit].charas[partName + 1].ambientAlpha = self->baseModels[baseModel].charas[partName + 1].ambientAlpha;
                self->units[currentUnit].charas[partName + 1].lightScale = self->baseModels[baseModel].charas[partName + 1].lightScale;
                self->units[currentUnit].charas[partName + 1].wordCF4 = self->baseModels[baseModel].charas[partName + 1].wordCF4;
                self->units[currentUnit].charas[partName + 1].wordCF8 = self->baseModels[baseModel].charas[partName + 1].wordCF8;
                self->units[currentUnit].charas[partName + 1].lightScaleMin = self->baseModels[baseModel].charas[partName + 1].lightScaleMin;
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].pointLights[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].pointLights[0]), 96, 8);
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].footSounds[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].footSounds[0]), 120, 8);
                self->units[currentUnit].charas[partName + 1].footSoundId = self->baseModels[baseModel].charas[partName + 1].footSoundId;
                self->units[currentUnit].charas[partName + 1].footSoundOn = self->baseModels[baseModel].charas[partName + 1].footSoundOn;
                self->units[currentUnit].charas[partName + 1].footSoundWait = self->baseModels[baseModel].charas[partName + 1].footSoundWait;
                self->units[currentUnit].charas[partName + 1].eventsOn = self->baseModels[baseModel].charas[partName + 1].eventsOn;
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].events[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].events[0]), 640, 8);
                copyBlock(AddressOf(self, units[currentUnit].charas[partName + 1].slots1068[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].slots1068[0]), 320, 8);
                self->units[self->currentUnit].charas[partName + 1].motionTypes[0] = AddressOf(self, units[self->currentUnit].charas[partName + 1].motion);
                CFrame_SetParent(self->units[self->currentUnit].charas[partName + 1].rootFrame, self->units[self->currentUnit].charas[0].rootFrame);
                self->slots[self->currentUnit].partCount++;
            }
        }
        self->slots[self->currentUnit].state = 1;
        self->slots[self->currentUnit].baseModel = baseModel;
        self->slots[self->currentUnit].maxLife = self->params[baseModel].life;
        self->slots[self->currentUnit].life = self->params[baseModel].life;
        self->slots[self->currentUnit].modelKind = uint16_t(self->params[baseModel].modelKind);
        for (int i = 0; turn(i < 5); i++)
            self->slots[self->currentUnit].halves02A[i] = uint16_t(self->params[baseModel].halves056[i]);
        self->slots[self->currentUnit].defence = uint16_t(self->params[baseModel].defence);
        self->slots[self->currentUnit].weaponWear = uint16_t(self->params[baseModel].weaponWear);
        self->slots[self->currentUnit].dropAmount = self->params[baseModel].dropAmount;
        self->slots[self->currentUnit].dropChance = self->params[baseModel].dropChance;
        self->slots[self->currentUnit].rank = uint16_t(self->params[baseModel].rank);
        self->slots[self->currentUnit].nameNo = uint16_t(self->params[baseModel].nameNo);
        self->slots[self->currentUnit].radius = self->params[baseModel].radius;
        self->slots[self->currentUnit].collisionWidth = self->params[baseModel].radius;
        self->slots[self->currentUnit].shot = uint16_t(self->params[baseModel].shot);
        self->slots[self->currentUnit].shot2 = uint16_t(self->params[baseModel].shot2);
        self->slots[self->currentUnit].points = self->params[baseModel].points;
        self->slots[self->currentUnit].stealItem = uint16_t(self->params[baseModel].stealItem);
        self->slots[self->currentUnit].mayDrop = uint16_t(self->params[baseModel].mayDrop);
        self->slots[self->currentUnit].otherDmgRate = uint16_t(self->params[baseModel].otherDmgRate);
        self->slots[self->currentUnit].statusChance = uint16_t(self->params[baseModel].half086);
        self->slots[self->currentUnit].item0E0 = uint16_t(self->params[baseModel].item088);
        self->slots[self->currentUnit].killEvent = killEvent;
        self->slots[self->currentUnit].pushScale = self->params[baseModel].pushScale;
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 6); i2++)
                self->work[self->currentUnit].charRate[i2 + i * 6] = self->params[baseModel].halves08A[i2];
        }
        if (self->params[baseModel].modelKind == 8)
        {
            self->slots[self->currentUnit].mimicState = 0;
            int rank = self->params[baseModel].rank;
            if (rank != 4)
            {
                if (rank == 3)
                    CDungeonMap_SetMimicEvent(w.nowDngMap, vector->x, vector->y, vector->z, self->currentUnit, 1);
            }
            else
                CDungeonMap_SetMimicEvent(w.nowDngMap, vector->x, vector->y, vector->z, self->currentUnit, 0);
        }
        else
            self->slots[self->currentUnit].mimicState = -1;
        for (int i = 0; turn(i < 3); i++)
            self->guards[self->currentUnit].used[i] = 0;
        currentUnit = self->currentUnit;
        if (CRunScript_check_program(AddressOf(self, scripts[currentUnit]), 1))
        {
            CRunScript_run(AddressOf(self, scripts[self->currentUnit]), 1);
        }
        self->word50[self->currentUnit] = 0;
        self->liveCount++;
    }

    // int CMonstorUnit::MoveCheck(float *, float *, int): a move checked against the monsters (the player's, by the
    // cheats' hook too).
    DC_FUNCTION(0x1dc820, "MoveCheck__12CMonstorUnitFPfPfi", void, CMonstorUnit_MoveCheck, (Pointer<CMonstorUnit> self, Pointer<Float> dataSlotPos, Pointer<FVector> vector, int dunTarget))
    {
        Frame<0x150> frame;
        Pointer<UnitMoveCheckFrame> unitMoveCheckFrame(frame + 0x0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> position(frame + 0xc0);
        Pointer<FVector> position2(frame + 0xd0);
        Pointer<FVector> vector3(frame + 0xe0);
        Pointer<FVector> direction(frame + 0xf0);
        Pointer<FVector> direction2(frame + 0x100);
        Pointer<FVector> vector4(frame + 0x110);
        Pointer<FVector> vector5(frame + 0x120);
        sceVu0CopyVector(vector2, dataSlotPos);
        vector3->x = vector2->x + vector->x;
        vector3->y = vector2->y + vector->y;
        vector3->z = vector2->z + vector->z;
        vector->w = 1.0f;
        sceVu0Normalize(direction2, vector);
        direction2->y = 1.0f;
        sceVu0CopyVector(vector4, vector3);
        sceVu0CopyVector(vector5, vector3);
        uint64_t heights = unitCharaHitHeights().heights45;
        copyBytes(AddressOf(unitMoveCheckFrame, heights[0]), 0x27eb70, 16);
        *AddressOf(unitMoveCheckFrame, heights[4]).as<uint64_t>() = heights;
        vector4->y += unitMoveCheckFrame->heights[world().dunStatus->chara];
        vector5->y = 1.0f;
        Float y = vector4->y;
        Float y2 = vector3->y;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            if (self->slots[slot].state == 2 && self->slots[slot].mimicState)
            {
                if (!self->movCols[slot].count)
                {
                    self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), position);
                    self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), position2);
                    position2->y = 1.0f;
                    if (dunTarget)
                    {
                        position->y = 1.0f;
                        y2 = 1.0f;
                    }
                    Float distance = DistVector2(position2, vector5);
                    Float radius = self->slots[slot].radius;
                    if (distance < 6.0f + radius)
                    {
                        int flag = 1;
                        Float y3 = position->y;
                        Float top = y3 + 2.0f * radius;
                        if (top >= y && y3 < y)
                            flag = 0;
                        if (top >= y2 && y3 < y2)
                            flag = 0;
                        if (top <= y && y3 > y2)
                            flag = 0;
                        if ((top >= y && y3 < y2) || !flag)
                        {
                            direction->x = position->x - vector2->x;
                            direction->z = position->z - vector2->z;
                            direction->y = 0.0f;
                            direction->w = 1.0f;
                            sceVu0Normalize(direction, direction);
                            if (sceVu0InnerProduct(direction2, direction) > 0.33333334f)
                            {
                                vector->x = 0.0f;
                                vector->y -= 2.0f;
                                vector->z = 0.0f;
                                return;
                            }
                        }
                    }
                }
                else
                {
                    for (int area = 0; turn(area < self->movCols[slot].count); area++)
                    {
                        vector3 = AddressOf(self, movCols[slot].pos[area]);
                        sceVu0CopyVector(position, vector3);
                        sceVu0CopyVector(position2, vector3);
                        position2->y = 1.0f;
                        Float distance = DistVector2(position2, vector5);
                        if (distance <= 6.0f + self->movCols[slot].radius[area])
                        {
                            if (dunTarget)
                            {
                                position->y = 1.0f;
                                y2 = 1.0f;
                            }
                            int flag = 1;
                            Float radius = self->movCols[slot].radius[area];
                            Float bottom = position->y - radius;
                            Float top = position->y + radius;
                            if (bottom > y && top < y)
                                flag = 0;
                            if (bottom > y2 && top < y2)
                                flag = 0;
                            if (bottom < y && top > y2)
                                flag = 0;
                            if ((bottom > y && top < y2) || !flag)
                            {
                                direction->x = position->x - vector2->x;
                                direction->z = position->z - vector2->z;
                                direction->y = 0.0f;
                                direction->w = 1.0f;
                                sceVu0Normalize(direction, direction);
                                if (sceVu0InnerProduct(direction2, direction) > 0.33333334f)
                                {
                                    vector->x = 0.0f;
                                    vector->y -= 2.0f;
                                    vector->z = 0.0f;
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
        Pointer<FVector> local(frame + 0x70);
        Pointer<FVector> color(frame + 0x80);
        *local = {0.0f, 0.0f, 0.0f, 0.0f};
        MGGetAmbient(color);
        CTextureManager_ReloadTexture(TexManager, 0, 42);
        for (int unit = 0; turn(unit < 16); unit++)
        {
            if (self->slots[unit].state == 2 && self->slots[unit].mimicState)
            {
                self->currentUnit = unit;
                CCharacter_TextureAnime(AddressOf(self, units[unit]), 42);
                CMonstorUnit_PalletSet(self);
                if (self->stepHeld || self->slots[unit].stopTimer > 0)
                {
                    self->units[unit].charas[0].motionNo = self->units[unit].charas[0].motionNo;
                    self->units[unit].charas[0].motionFlags = 1;
                    self->units[unit].charas[0].motionOverride = -1.0f;
                    for (int partCount = 0; turn(partCount < self->slots[unit].partCount); partCount++)
                    {
                        if (self->units[unit].charas[partCount + 1].rootFrame)
                        {
                            self->units[unit].charas[partCount + 1].motionNo = self->units[unit].charas[partCount + 1].motionNo;
                            self->units[unit].charas[partCount + 1].motionFlags = 1;
                            self->units[unit].charas[partCount + 1].motionOverride = -1.0f;
                        }
                    }
                }
                self->units[unit].charas[0].vtable->step(AddressOf(self, units[unit]));
                self->units[unit].charas[0].vtable->draw(AddressOf(self, units[unit]));
                for (int partCount = 0; turn(partCount < self->slots[unit].partCount); partCount++)
                {
                    if (self->units[unit].charas[partCount + 1].rootFrame)
                        self->units[unit].charas[partCount + 1].vtable->step(AddressOf(self, units[unit].charas[partCount + 1]));
                }
                Pointer<CDngStatusData> dunStatus = world().dunStatus;
                if (dunStatus->dungeon == 3 && dunStatus->floor == 17 && unit == 1)
                    DrawBee(self->units[unit].charas[0].rootFrame, 15);
                MGSetAmbient(color);
                for (int i = 0; turn(i < 16); i++)
                {
                    if (self->work[unit].used[i])
                        CFrame_GetWorldPosition(self->work[unit].frame[i], AddressOf(self, work[unit].pos[i]), local);
                }
                for (int i = 0; turn(i < 16); i++)
                {
                    if (self->dmgCols[unit].used[i])
                        CFrame_GetWorldPosition(self->dmgCols[unit].frame[i], AddressOf(self, dmgCols[unit].pos[i]), local);
                }
                if (self->shots[unit].state == 1)
                {
                    CFrame_GetWorldPosition(self->shots[unit].frame, AddressOf(self, shots[unit].vec10[0]), local);
                    self->shots[unit].state = 2;
                }
                if (self->shots2[unit].state == 1)
                {
                    CFrame_GetWorldPosition(self->shots2[unit].frame, AddressOf(self, shots2[unit].vec10[0]), local);
                    self->shots2[unit].state = 2;
                }
                if (self->slots[unit].lockOnTrg)
                    CFrame_GetWorldPosition(self->slots[unit].lockOnTrg, AddressOf(self, slots[unit].lockOnPos), local);
                for (int count = 0; turn(count < self->movCols[unit].count); count++)
                {
                    if (!self->movCols[unit].frame[count])
                        break;
                    CFrame_GetWorldPosition(self->movCols[unit].frame[count], AddressOf(self, movCols[unit].pos[count]), local);
                }
            }
        }
    }

    // void CMonstorUnit::DrawMapSymbol(float *): the dungeon's monsters drawn on the minimap.
    DC_FUNCTION(0x1d7aa0, "DrawMapSymbol__12CMonstorUnitFPf", void, CMonstorUnit_DrawMapSymbol, (Pointer<CMonstorUnit> self, Pointer<Float> unused))
    {
        Frame<0x80> frame;
        Pointer<FVector> position(frame + 0x50);
        World &w = world();
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "itempack", -1);
        int flag;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            if (self->slots[slot].state != -1 && self->slots[slot].mimicState)
            {
                if (!w.equipMasuisyou && !w.debugStatus.miniMapView)
                {
                    if (self->slots[slot].state == 2)
                        flag = 1;
                    else
                        flag = 0;
                }
                else
                    flag = 1;
                if (flag == 1)
                {
                    self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), position);
                    Float x = 0.1f * position->x;
                    fptosi(x);
                    Float z = 0.1f * position->z;
                    fptosi(z);
                    set2DSprite(0, texture, Rect(fptosi(x) + 384, fptosi(z) + 68, 8, 8), Rect(72, 96, 8, 8));
                }
            }
        }
    }

    // CMainItemModel::AllReleasItem(): it calls CMainItemModel::DeleteModel.
    DC_FUNCTION(0x1d4940, "AllReleasItem__14CMainItemModelFv", void, CMainItemModel_AllReleasItem, (Pointer<CMainItemModel> self))
    {
        for (int cashe = 0; turn(cashe < 16); cashe++)
        {
            if (self->states[cashe] == 1)
                CMainItemModel_DeleteModel(self, cashe);
        }
    }

    // CMainItemModel::SetThrowModel(int, float *, float *): it calls CMainItemModel::GetFreeModelNo, sceVu0CopyVector,
    // CFrame::SetPosition, CFrame::SetRotation.
    DC_FUNCTION(0x1d49c0, "SetThrowModel__14CMainItemModelFiPfPf", void, CMainItemModel_SetThrowModel, (Pointer<CMainItemModel> self, int cashe, Pointer<Float> position, Pointer<Float> velocity))
    {
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        self->states[freeModelNo] = 2;
        sceVu0CopyVector(AddressOf(self, throwVecs[freeModelNo]), velocity);
        Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[freeModelNo]);
        CFrame_SetPosition(itemModelFrame, position);
        CFrame_SetRotation(itemModelFrame, 1.5707964f, 0.0f, 0.0f);
        self->throwTimers[freeModelNo] = 0;
        self->cashes[freeModelNo] = self->cashes[cashe];
        self->cashRefs[self->cashes[cashe]]++;
    }

    // CMainItemModel::Draw(): it calls CFrame::SearchFrame, CTextureManager::ReloadTexture, sceVu0CopyVector,
    // CFrame::GetRotation, CFrame::SetPosition, CFrame::SetRotation, CFrame::SetReference, MGDraw and others.
    DC_FUNCTION(0x1d4ad0, "Draw__14CMainItemModelFv", void, CMainItemModel_Draw, (Pointer<CMainItemModel> self))
    {
        Frame<0x80> frame;
        Pointer<FVector> position(frame + 0x60);
        Pointer<FVector> rotation(frame + 0x70);
        Pointer<CFrame> frame2 = CFrame_SearchFrame(charaMain().rootFrame, "item");
        for (int cashe = 0; turn(cashe < 16); cashe++)
        {
            switch (self->states[cashe])
            {
            case 1:
            {
                CTextureManager_ReloadTexture(TexManager, 0, self->cashes[cashe] + 56);
                Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[cashe]);
                sceVu0CopyVector(position, AddressOf(itemModelFrame, position));
                CFrame_GetRotation(itemModelFrame, rotation);
                CFrame_SetPosition(self->cashFrames[self->cashes[cashe]], position);
                CFrame_SetRotation(self->cashFrames[self->cashes[cashe]], rotation->x, rotation->y, rotation->z);
                CFrame_SetReference(self->cashFrames[self->cashes[cashe]], frame2);
                MGDraw(self->cashFrames[self->cashes[cashe]]);
                break;
            }
            case 2:
            {
                CTextureManager_ReloadTexture(TexManager, 0, self->cashes[cashe] + 56);
                Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[cashe]);
                sceVu0CopyVector(position, AddressOf(itemModelFrame, position));
                CFrame_GetRotation(itemModelFrame, rotation);
                CFrame_SetPosition(itemModelFrame, position);
                CFrame_SetPosition(self->cashFrames[self->cashes[cashe]], position);
                CFrame_SetRotation(self->cashFrames[self->cashes[cashe]], rotation->x, rotation->y, rotation->z);
                CFrame_DeleteReference(self->cashFrames[self->cashes[cashe]]);
                MGDraw(self->cashFrames[self->cashes[cashe]]);
                break;
            }
            case 3:
            {
                CTextureManager_ReloadTexture(TexManager, 0, self->cashes[cashe] + 56);
                CFrame_DeleteReference(self->cashFrames[self->cashes[cashe]]);
                Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[cashe]);
                sceVu0CopyVector(position, AddressOf(itemModelFrame, position));
                CFrame_GetRotation(itemModelFrame, rotation);
                CFrame_SetPosition(self->cashFrames[self->cashes[cashe]], position);
                CFrame_SetRotation(self->cashFrames[self->cashes[cashe]], rotation->x, rotation->y, rotation->z);
                MGDraw(self->cashFrames[self->cashes[cashe]]);
                break;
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
            phase = phase + 1.5707964f / self->duration;
            self->phase = phase;
            Float sine = sinf(phase);
            self->alpha = 160.0f * sine;
            self->size = self->baseSize + self->sizeGrowth * sine;
        }
        if (self->phase < 1.5707964f)
            return;
        Float alpha = self->alpha - 5.0f;
        self->alpha = alpha;
        if (alpha > 0.0f)
            return;
        self->alpha = 0.0f;
        self->active = 0;
    }

    // CWeaponEffect::InitSet(CFrame *, char *, char *): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x1d65c0, "InitSet__13CWeaponEffectFP6CFramePcPc", void, CWeaponEffect_InitSet, (Pointer<CWeaponEffect> self, Pointer<CFrame> frame2, Pointer<char> rootFrameName, Pointer<char> tipFrameName))
    {
        self->frameB = nullptr;
        self->frameA = nullptr;
        if (!frame2)
            return;
        self->frameA = CFrame_SearchFrame(frame2, rootFrameName);
        self->frameB = CFrame_SearchFrame(frame2, tipFrameName);
    }

    // CWeaponEffect::Set(int, float, float): it calls CFrame::GetWorldPosition.
    DC_FUNCTION(0x1d6640, "Set__13CWeaponEffectFiff", void, CWeaponEffect_Set, (Pointer<CWeaponEffect> self, int holdFrames, Float pairFade, Float fadeFall))
    {
        Frame<0x30> frame;
        Pointer<FVector> local(frame + 0x20);
        *local = {0.0f, 0.0f, 0.0f, 1.0f};
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        self->holdFrames = holdFrames;
        self->pairFade = pairFade;
        self->fade = 255.0f;
        self->holdCount = 0;
        self->fadeFall = fadeFall;
        CFrame_GetWorldPosition(self->frameA, AddressOf(self, pairs[int(self->head)]), local);
        CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, local);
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
        Pointer<FVector> local(frame + 0x20);
        *local = {0.0f, 0.0f, 0.0f, 1.0f};
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        int holdCount = self->holdCount;
        if (holdCount < self->holdFrames)
            self->holdCount = holdCount + 1;
        else
        {
            Float fade = self->fade - self->fadeFall;
            self->fade = fade;
            if (fade <= 0.0f)
                self->fade = 0.0f;
        }
        if (self->fade > 0.0f)
        {
            self->head++;
            if (int(self->head) >= 32)
                self->head = 0;
            CFrame_GetWorldPosition(self->frameA, AddressOf(self, pairs[int(self->head)]), local);
            CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, local);
            self->pairs[int(self->head)].b.w = 1.0f;
            Member(CWeaponEffect, pairs[0].a.w, int(AddressOf(self, pairs[int(self->head)].a.w).address)) = 1.0f;
            self->pairFades[int(self->head)] = self->fade;
            self->pairLive[int(self->head)] = 1;
        }
        for (int pairFade = 0; turn(pairFade < 32); pairFade++)
        {
            if (self->pairLive[pairFade])
            {
                Float pairFades = self->pairFades[pairFade] - self->pairFade;
                self->pairFades[pairFade] = pairFades;
                if (pairFades <= 0.0f)
                    self->pairLive[pairFade] = 0;
            }
        }
    }

    // CWeaponEffect::Draw(): it calls MGSetGsALPHA, MGSetGsZBUF, MGRotTransPers, fptoui, set3DColSprite.
    DC_FUNCTION(0x1d6940, "Draw__13CWeaponEffectFv", void, CWeaponEffect_Draw, (Pointer<CWeaponEffect> self))
    {
        Frame<0xc0> frame;
        Pointer<int> intVector(frame + 0x70);
        Pointer<int> intVector2(frame + 0x80);
        Pointer<int> intVector3(frame + 0x90);
        Pointer<int> intVector4(frame + 0xa0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xb0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xb8);
        Pointer<uint8_t> gsZbufReg(frame + 0xb8);
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        int pairFade = 0;
        int pairFade2;
        for (; turn(pairFade < 32); pairFade++)
        {
            if (!pairFade)
                pairFade2 = 31;
            else
                pairFade2 = pairFade - 1;
            if (self->pairLive[pairFade] && self->pairLive[pairFade2] && MGRotTransPers(intVector, AddressOf(self, pairs[pairFade2]), 0) && MGRotTransPers(intVector2, self.address + (((pairFade2 << 1) + 1) << 4) + 16, 0) && MGRotTransPers(intVector3, AddressOf(self, pairs[pairFade]), 0) && MGRotTransPers(intVector4, self.address + (((pairFade << 1) + 1) << 4) + 16, 0))
            {
                self->color0[3] = fptoui(self->pairFades[pairFade2]);
                self->color1[3] = fptoui(self->pairFades[pairFade2]);
                self->color2[3] = fptoui(self->pairFades[pairFade]);
                self->color3[3] = fptoui(self->pairFades[pairFade]);
                set3DColSprite(0, intVector, intVector3, intVector2, intVector4, AddressOf(self, color0), AddressOf(self, color2), AddressOf(self, color1), AddressOf(self, color3));
            }
        }
        MGSetGsALPHA(0);
        MGSetGsZBUF(0);
    }

    // CRandomItem::Draw(): it calls sceVu0CopyVector, sinf, BtSet3DCellModel.
    DC_FUNCTION(0x1d6be0, "Draw__11CRandomItemFv", void, CRandomItem_Draw, (Pointer<CRandomItem> self))
    {
        Frame<0x50> frame;
        Pointer<FVector> places(frame + 0x40);
        int x;
        int y;
        for (int amount = 0; turn(amount < 32); amount++)
        {
            if (self->kinds[amount] != -1 && self->dists[amount] <= 200.0f)
            {
                sceVu0CopyVector(places, AddressOf(self, places[amount]));
                Float bob = 8.0f * sinf(self->phases[amount]);
                places->y += bob;
                if (self->amounts[amount] != -1)
                {
                    x = 64;
                    y = 0;
                }
                else
                {
                    x = 64;
                    y = 192;
                    int itemNos = self->itemNos[amount];
                    int attachKind = itemNos - 195;
                    if (uint32_t(attachKind) < 12)
                    {
                        jumpTable();
                        switch (attachKind)
                        {
                        case 1:
                            x = 64;
                            y = 64;
                            break;
                        case 2:
                        case 4:
                        case 5:
                            break;
                        case 3:
                            x = 0;
                            y = 64;
                            break;
                        default:
                            x = 0;
                            y = 0;
                            break;
                        }
                    }
                    if (itemNos >= 81 && itemNos < 86)
                    {
                        x = 0;
                        y = 128;
                    }
                    if (itemNos >= 111 && itemNos < 121)
                    {
                        x = 64;
                        y = 128;
                    }
                }
                BtSet3DCellModel(places, self->freeMapTexture, 3.5f, x, y, 64, 64, 128);
            }
        }
    }

    // CRandomItem::MapSymbolDraw(): it calls CTextureManager::GetTexture, fptosi, set2DSprite.
    DC_FUNCTION(0x1d6da0, "MapSymbolDraw__11CRandomItemFv", void, CRandomItem_MapSymbolDraw, (Pointer<CRandomItem> self))
    {
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29cef0 /* "itempack" */, -1);
        for (int place = 0; turn(place < 32); place++)
        {
            if (self->kinds[place] != -1 && self->amounts[place] == -1)
            {
                int x = fptosi(0.1f * (self->places[place].x - 80.0f));
                int z = fptosi(0.1f * (self->places[place].z - 80.0f));
                set2DSprite(0, texture, Rect(x + 388, z + 72, 8, 8), Rect(80, 104, 8, 8));
            }
        }
    }

    // CRandomItem::checkEvent(): a leaf (no calls).
    DC_FUNCTION(0x1d6ef0, "checkEvent__11CRandomItemFv", int, CRandomItem_checkEvent, (Pointer<CRandomItem> self))
    {
        for (int pendingItem = 0; turn(pendingItem < 32); pendingItem++)
        {
            int pendingItems = self->pendingItems[pendingItem];
            if (pendingItems != -1)
            {
                self->pendingItems[pendingItem] = -1;
                return pendingItems;
            }
        }
        return -1;
    }

    // CRandomItem::checkErr(): a leaf (no calls).
    DC_FUNCTION(0x1d6f40, "checkErr__11CRandomItemFv", int, CRandomItem_checkErr, (Pointer<CRandomItem> self))
    {
        for (int getError = 0; turn(getError < 32); getError++)
        {
            if (self->getErrors[getError] > 0 && self->getErrors[getError] < 3)
            {
                self->getErrors[getError] = 3;
                return 1;
            }
        }
        return 0;
    }

    // CRandomItem::Set(float *, int, int, int): it calls CRandomItem::CheckID, sceVu0CopyVector.
    DC_FUNCTION(0x1d71f0, "Set__11CRandomItemFPfiii", void, CRandomItem_Set, (Pointer<CRandomItem> self, Pointer<Float> pos, int kinds, int amounts, int itemNos))
    {
        int iD = CRandomItem_CheckID(self);
        if (iD == -1)
            return;
        sceVu0CopyVector(AddressOf(self, places[iD]), pos);
        self->places[iD].y += 1.75f;
        self->kinds[iD] = kinds;
        self->amounts[iD] = amounts;
        self->itemNos[iD] = itemNos;
        self->pendingItems[iD] = -1;
        self->states[iD] = 0;
        self->phases[iD] = 0.0f;
        self->getErrors[iD] = 0;
    }

    // CRandomItem::CheckID(): a leaf (no calls).
    DC_FUNCTION(0x1d72d0, "CheckID__11CRandomItemFv", int, CRandomItem_CheckID, (Pointer<CRandomItem> self))
    {
        for (int kind = 0; turn(kind < 32); kind++)
        {
            if (self->kinds[kind] == -1)
                return kind;
        }
        self->phase = 0.0f;
        return -1;
    }

    // CRandomItem::CheckItemNo(int): a leaf (no calls).
    DC_FUNCTION(0x1d7320, "CheckItemNo__11CRandomItemFi", int, CRandomItem_CheckItemNo, (Pointer<CRandomItem> self, int itemNos))
    {
        for (int kind = 0; turn(kind < 32); kind++)
        {
            if (self->kinds[kind] != -1 && self->itemNos[kind] == itemNos)
                return itemNos;
        }
        return 0;
    }

    // CRandomItem::Step(): it calls SndSePlay.
    DC_FUNCTION(0x1d7380, "Step__11CRandomItemFv", void, CRandomItem_Step, (Pointer<CRandomItem> self))
    {
        Float phase = self->phase + 0.05235988f;
        self->phase = phase;
        if (phase > 3.1415927f)
            self->phase -= 3.1415927f;
        for (int phase2 = 0; turn(phase2 < 32); phase2++)
        {
            if (self->kinds[phase2] != -1)
            {
                int states = self->states[phase2];
                if (states != 2)
                {
                    if (states != 1 && !states)
                    {
                        Float phases = self->phases[phase2] + 0.10471976f;
                        self->phases[phase2] = phases;
                        if (phases > 3.1415927f)
                        {
                            self->states[phase2] = 1;
                            self->phases[phase2] = 0.0f;
                            if (self->itemNos[phase2] == 0xffffffff)
                                SndSePlay(221, -1, 0);
                            else
                                SndSePlay(222, -1, 0);
                        }
                    }
                }
                else
                {
                    Float phases = self->phases[phase2] + 0.10471976f;
                    self->phases[phase2] = phases;
                    if (phases > 2.5132742f)
                        self->kinds[phase2] = -1;
                }
            }
        }
    }

    // CStealItem::Initialize(CFrameVu1 *): a leaf (no calls).
    DC_FUNCTION(0x1d74e0, "Initialize__10CStealItemFP9CFrameVu1", void, CStealItem_Initialize, (Pointer<CStealItem> self, Pointer<CFrameVu1> model))
    {
        self->model = model;
        for (int i = 0; turn(i < 8); i++)
        {
            self->state[i] = -1;
            self->wordF0[i] = -1;
        }
    }

    // CStealItem::Set(float *, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1d7520, "Set__10CStealItemFPfi", void, CStealItem_Set, (Pointer<CStealItem> self, Pointer<Float> dropPos, int item))
    {
        int freeItem = -1;
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->state[i] == -1)
            {
                freeItem = i;
                break;
            }
        }
        if (freeItem == -1)
            return;
        sceVu0CopyVector(AddressOf(self, pos[freeItem]), dropPos);
        self->baseY[freeItem] = dropPos[1];
        self->state[freeItem] = 0;
        self->speed[freeItem] = 0.5f;
        self->phase[freeItem] = 0.0f;
        self->item[freeItem] = item;
        self->spinAngle = 0.0f;
    }

    // CStealItem::Step(): it calls sceVu0CopyVector, sinf, sceVu0Normalize, sceVu0ScaleVectorXYZ, DistVector.
    DC_FUNCTION(0x1d7600, "Step__10CStealItemFv", void, CStealItem_Step, (Pointer<CStealItem> self))
    {
        Frame<0xc0> frame;
        Pointer<FVector> position(frame + 0xa0);
        Pointer<FVector> direction(frame + 0xb0);
        sceVu0CopyVector(position, AddressOf(CharaMain, position));
        position->y = 15.0f;
        Float spinAngle = self->spinAngle + 0.31415927f;
        self->spinAngle = spinAngle;
        if (spinAngle >= 6.2831855f)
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
                        Float bob = 12.0f * sinf(self->phase[i]);
                        self->pos[i].y = self->baseY[i] + bob;
                        self->phase[i] += 0.034906585f;
                        *direction = {position->x - self->pos[i].x, position->y - self->pos[i].y, position->z - self->pos[i].z, 1.0f};
                        sceVu0Normalize(direction, direction);
                        sceVu0ScaleVectorXYZ(direction, direction, self->speed[i]);
                        self->pos[i].x += direction->x;
                        self->pos[i].y += direction->y;
                        self->pos[i].z += direction->z;
                        if (self->phase[i] >= 1.5707964f)
                            self->state[i] = 1;
                    }
                }
                else if (DistVector2(position, AddressOf(self, pos[i])) <= 5.0f)
                    self->state[i] = 2;
                else
                {
                    self->speed[i] += 0.02f;
                    *direction = {position->x - self->pos[i].x, position->y - self->pos[i].y, position->z - self->pos[i].z, 1.0f};
                    sceVu0Normalize(direction, direction);
                    sceVu0ScaleVectorXYZ(direction, direction, self->speed[i]);
                    self->pos[i].x += direction->x;
                    self->pos[i].y += direction->y;
                    self->pos[i].z += direction->z;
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
            if (self->state[i] != -1 && self->state[i] == 2)
            {
                self->state[i] = -1;
                return self->item[i];
            }
        }
        return -1;
    }

    // CMonstorUnit::GetMonstorNum(): a leaf (no calls).
    DC_FUNCTION(0x1d7a40, "GetMonstorNum__12CMonstorUnitFv", int, CMonstorUnit_GetMonstorNum, (Pointer<CMonstorUnit> self))
    {
        int count = 0;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            if (self->slots[slot].state != -1)
                count++;
        }
        return count;
    }

    // CMonstorUnit::CheckEventFlag2(): a leaf (no calls).
    DC_FUNCTION(0x1d7f30, "CheckEventFlag2__12CMonstorUnitFv", int, CMonstorUnit_CheckEventFlag2, (Pointer<CMonstorUnit> self))
    {
        for (int slot = 0; turn(slot < 16); slot++)
        {
            if (self->slots[slot].state == 2 && self->slots[slot].killEventDone)
            {
                self->slots[slot].killEventDone = 0;
                return self->slots[slot].killEvent;
            }
        }
        return -1;
    }

    // CMonstorUnit::ArrangementPos(CDungeonMap *, int, int, int): it calls SearchiDoPutArea,
    // CDungeonMap::CheckTreasureBox, CDungeonMap::CheckAtra, CDungeonMap::CheckTrapCircle, DistVector, rand, fptosi,
    // CMonstorUnit::SetupViewMonstor and others.
    DC_FUNCTION(0x1d7fc0, "ArrangementPos__12CMonstorUnitFP11CDungeonMapiii", void, CMonstorUnit_ArrangementPos, (Pointer<CMonstorUnit> self, Pointer<DngMap> dngMap, int setting, int setting2, int unused))
    {
        Frame<0xf0> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> position(frame + 0xb0);
        Pointer<uint32_t> values(frame + 0xc0);
        for (int i = 0; turn(i < 10); i++)
            values[i] = 0;
        for (int i = 0; turn(i < setting); i++)
        {
            int flag = 0;
            int count = 0;
            while (turn(!flag))
            {
                count++;
                if (count >= 65000)
                    flag = 1;
                SearchiDoPutArea(AddressOf(dngMap, cells[0]), 0, 0, 20, 20, vector);
                if (CDungeonMap_CheckTreasureBox(dngMap, vector, 20.0f) && CDungeonMap_CheckAtra(dngMap, vector, 20.0f) && !CDungeonMap_CheckTrapCircle(dngMap, vector, 20.0f).address)
                {
                    int flag2 = 0;
                    for (int slot = 0; turn(slot < 16); slot++)
                    {
                        if (self->slots[slot].state != -1)
                        {
                            self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), position);
                            if (DistVector2(position, vector) <= 25.0f)
                                flag2 = 1;
                        }
                    }
                    if (!flag2)
                    {
                        int count2 = 0;
                        for (int slot = 0; turn(slot < 16); slot++)
                        {
                            if (self->slots[slot].state != -1)
                            {
                                self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), position);
                                if (DistVector2(position, vector) <= 480.0f)
                                    count2++;
                            }
                        }
                        if (count2 < 3)
                        {
                            int param = setting2;
                            if (setting2 == -1)
                            {
                                int roll = rand();
                                param = fptosi(Float(self->baseModelCount) * Float(roll) / 2.1474836e+09f);
                                int rank = self->params[param].rank;
                                if (rank && rank != 3)
                                {
                                    if (values[param])
                                        continue;
                                    values[param] = 1;
                                }
                            }
                            CMonstorUnit_SetupViewMonstor(self, param, vector, -1);
                            flag = 1;
                        }
                    }
                }
            }
        }
        CMonstorUnit_SetKey(self);
    }

    // CMonstorUnit::AllBin2(): a leaf (no calls).
    DC_FUNCTION(0x1d8360, "AllBin2__12CMonstorUnitFv", void, CMonstorUnit_AllBin2, (Pointer<CMonstorUnit> self))
    {
        for (int slot = 0; turn(slot < 16); slot++)
            self->slots[slot].bin2 = 300;
    }

    // CMonstorUnit::PalletSet(): it calls MGGetAmbient, MGSetAmbient.
    DC_FUNCTION(0x1d83b0, "PalletSet__12CMonstorUnitFv", void, CMonstorUnit_PalletSet, (Pointer<CMonstorUnit> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> color(frame + 0x20);
        MGGetAmbient(color);
        if (self->slots[self->currentUnit].pallet > 0)
        {
            color->x = self->slots[self->currentUnit].colorR;
            color->y = self->slots[self->currentUnit].colorG;
            color->z = self->slots[self->currentUnit].colorB;
        }
        color->w = self->slots[self->currentUnit].alphaNow;
        if (self->slots[self->currentUnit].tintOn)
        {
            color->x = self->slots[self->currentUnit].tintR;
            color->y = self->slots[self->currentUnit].tintG;
            color->z = self->slots[self->currentUnit].tintB;
            self->slots[self->currentUnit].tintOn = 0;
        }
        MGSetAmbient(color);
    }

    // CMonstorUnit::PalletStep(): it calls MGGetAmbient, sceVu0CopyVector.
    DC_FUNCTION(0x1d8570, "PalletStep__12CMonstorUnitFv", void, CMonstorUnit_PalletStep, (Pointer<CMonstorUnit> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> color(frame + 0x20);
        int currentUnit = self->currentUnit;
        int alphaWait = self->slots[currentUnit].alphaWait;
        if (!alphaWait)
        {
            self->slots[currentUnit].alphaNow -= self->slots[currentUnit].alpha;
            int currentUnit2 = self->currentUnit;
            if (self->slots[currentUnit2].alphaNow <= 0.0f)
                self->slots[currentUnit2].alphaNow = 0.0f;
            if (self->slots[self->currentUnit].alphaNow >= 128.0f)
                self->slots[self->currentUnit].alphaNow = 128.0f;
        }
        else
            self->slots[currentUnit].alphaWait = alphaWait - 1;
        self->slots[self->currentUnit].shadowOn = uint16_t(self->slots[self->currentUnit].shadowFlag);
        currentUnit = self->currentUnit;
        if (self->slots[currentUnit].alphaNow <= 32.0f)
            self->slots[currentUnit].shadowOn = 0;
        MGGetAmbient(color);
        sceVu0CopyVector(self.address + (self->currentUnit * 5) * 80 + 0x1e510, color);
        if (self->slots[self->currentUnit].pallet <= 0)
            return;
        self->slots[self->currentUnit].pulse += self->slots[self->currentUnit].pulseStep;
        currentUnit = self->currentUnit;
        if (self->slots[currentUnit].pulseStep <= 0.0f)
        {
            if (self->slots[currentUnit].pulse <= 0.0f)
            {
                self->slots[currentUnit].pulse = 0.0f;
                self->slots[self->currentUnit].pulseStep *= -1.0f;
                self->slots[self->currentUnit].pallet--;
            }
        }
        else if (self->slots[currentUnit].pulse >= 1.0f)
        {
            self->slots[currentUnit].pulse = 1.0f;
            self->slots[self->currentUnit].pulseStep *= -1.0f;
        }
        for (int i = 0; turn(i < 3); i++)
        {
            currentUnit = self->currentUnit;
            AddressOf(self, slots[currentUnit].colorR)[i] += self->slots[currentUnit].pulse * (AddressOf(self, slots[currentUnit].flashR)[i] - AddressOf(self, slots[currentUnit].colorR)[i]);
        }
    }

    // CMonstorUnit::SoundCheck(): it calls SndSeSeqPlayStop, SndGetVolPan, SndSetSeVolf, SndSetSePanf, SndSePlay.
    DC_FUNCTION(0x1d8990, "SoundCheck__12CMonstorUnitFv", void, CMonstorUnit_SoundCheck, (Pointer<CMonstorUnit> self))
    {
        Frame<0x70> frame;
        Pointer<MonstorSoundCheckFrame> monstorSoundCheckFrame(frame + 0x0);
        Pointer<FVector> position(frame + 0x50);
        int currentUnit = self->currentUnit;
        self->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit]), position);
        currentUnit = self->currentUnit;
        Float motionFrame = self->units[currentUnit].charas[0].motion.state.time;
        Float x = 50.0f;
        Float soundFar = 500.0f;
        if (self->slots[currentUnit].rank == 2)
        {
            x = 350.0f;
            soundFar = 1000.0f;
        }
        if (self->sounds[currentUnit].loopFrom <= motionFrame && self->sounds[currentUnit].loopTo > motionFrame)
        {
            SndSeSeqPlayStop(self->sounds[currentUnit].loopSe, self->sounds[currentUnit].loopLength, currentUnit << 1);
            SndGetVolPan(AddressOf(monstorSoundCheckFrame, volume), AddressOf(monstorSoundCheckFrame, pan), position, x, soundFar);
            SndSetSeVolf(self->sounds[self->currentUnit].loopSe, monstorSoundCheckFrame->volume, self->currentUnit << 1);
            SndSetSePanf(self->sounds[self->currentUnit].loopSe, monstorSoundCheckFrame->pan, self->currentUnit << 1);
        }
        for (int i = 0; turn(i < 16); i++)
        {
            currentUnit = self->currentUnit;
            int frameWait = self->sounds[currentUnit].frameWait[i];
            if (frameWait > 0)
                self->sounds[currentUnit].frameWait[i] = frameWait - 1;
            else
            {
                int frameSe = self->sounds[currentUnit].frameSe[i];
                if (frameSe != -1 && self->sounds[currentUnit].frameFrom[i] <= motionFrame && self->sounds[currentUnit].frameTo[i] > motionFrame)
                {
                    SndSePlay(frameSe, -1, 0);
                    SndGetVolPan(AddressOf(monstorSoundCheckFrame, volume2), AddressOf(monstorSoundCheckFrame, pan2), position, x, soundFar);
                    SndSetSeVolf(self->sounds[self->currentUnit].frameSe[i], monstorSoundCheckFrame->volume2, 0);
                    SndSetSePanf(self->sounds[self->currentUnit].frameSe[i], monstorSoundCheckFrame->pan2, 0);
                    self->sounds[self->currentUnit].frameWait[i] = 10;
                }
            }
        }
    }

    // set3DCellModel(float *, char *, float, int, int, int, int): it calls CTextureManager::GetTexture,
    // MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1d92f0, "set3DCellModel__FPfPcfiiii", void, set3DCellModel, (Pointer<Float> pos, Pointer<char> name, Float size, int x, int y, int w, int h))
    {
        Frame<0xd0> frame;
        Pointer<IntVector> intVector(frame + 0x80);
        Pointer<IntVector> intVector2(frame + 0x90);
        Pointer<IntVector> intVector3(frame + 0xa0);
        Pointer<IntVector> intVector4(frame + 0xb0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        pos[3] = 1.0f;
        if (MGRotTransPers3DSprite(intVector, intVector4, pos, size, size / 2.0f, 0) != 1)
            return;
        *intVector2 = {intVector4->x, intVector->y, intVector->z};
        *intVector3 = {intVector->x, intVector4->y, intVector4->z};
        set3DSprite2(0, texture, Rect(x, y, w, h), intVector, intVector2, intVector3, intVector4, 128);
    }

    // InitBee(CFrame *, int): it calls CFrame::GetFrameNum, printf, rand, fptosi.
    DC_FUNCTION(0x1d9420, "InitBee__FP6CFramei", void, InitBee, (Pointer<CFrameVu1> frames, int beeCount))
    {
        int frameNum = CFrame_GetFrameNum(frames);
        printf("bee num = %d\n", frameNum);
        for (int i = 0; turn(i < frameNum * beeCount); i++)
        {
            BeeTbl[i].frame = 6.0f * Float(rand()) / 2.1474836e+09f;
            BeeTbl[i].row = fptosi(2.0f * Float(rand()) / 2.1474836e+09f);
        }
        for (int i = 0; turn(i < frameNum); i++)
            frames[i].attr.drawFlags = 0;
        printf("INIT BEE END!!\n");
    }

    // DrawBee(CFrame *, int): it calls CFrame::GetFrameNum, MGSetGsZBUF, setAlphaFlag, CFrame::GetLWMatrix,
    // sceVu0InterVectorXYZ, fptosi, set3DCellModel, MGSetGsALPHA.
    DC_FUNCTION(0x1d9590, "DrawBee__FP6CFramei", void, DrawBee, (Pointer<CFrameVu1> frames, int beeCount))
    {
        Frame<0x130> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x90);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FMatrix> lWMatrix2(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0x100);
        Pointer<FVector> position(frame + 0x110);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x120);
        Pointer<uint8_t> gsZbufReg(frame + 0x120);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x128);
        int frameNum = CFrame_GetFrameNum(frames);
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
        gsAlphaFields->blend = (gsAlphaFields->blend & -4) | 2;
        gsAlphaFields->blend &= -13;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        setAlphaFlag(0, gsAlphaFields);
        int i = 0;
        for (int i2 = 2; turn(i2 < frameNum); i2++)
        {
            CFrame_GetLWMatrix(frames + i2, lWMatrix);
            CFrame_GetLWMatrix(frames[i2].parent, lWMatrix2);
            for (int i3 = 0; turn(i3 < beeCount); i3++)
            {
                sceVu0InterVectorXYZ(position, vector2, vector, 1.0f / Float(beeCount) * Float(i3));
                position->w = 1.0f;
                int wingFrame = fptosi(BeeTbl[i].frame);
                int y = BeeTbl[i].row << 6;
                int x = wingFrame << 6;
                set3DCellModel(position, "c15a03", 7.0f, x, y, x + 64, y + 64);
                Float frame2 = BeeTbl[i].frame + 0.2f;
                BeeTbl[i].frame = frame2;
                if (frame2 > 5.0f)
                    BeeTbl[i].frame = 0.0f;
                i++;
            }
        }
        MGSetGsALPHA(0);
        MGSetGsZBUF(0);
    }

    // CMonstorUnit::DrawShadowMonstor(): it calls CFrame::SetPosition, CFrame::SetRotation, MGDrawShadowFast.
    DC_FUNCTION(0x1d9800, "DrawShadowMonstor__12CMonstorUnitFv", void, CMonstorUnit_DrawShadowMonstor, (Pointer<CMonstorUnit> self))
    {
        Frame<0x90> frame;
        Pointer<FVector> position(frame + 0x60);
        Pointer<FVector> xyz(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        *vector = {0.0f, 1.0f, 0.0f, 0.0f};
        for (int unit = 0; turn(unit < 16); unit++)
        {
            if (self->slots[unit].state == 2 && self->slots[unit].shadowOn && self->slots[unit].mimicState && self->units[unit].charas[0].partFrame)
            {
                self->units[unit].charas[0].vtable->shadowStep(AddressOf(self, units[unit]));
                self->units[unit].charas[0].vtable->getPositionPtr(AddressOf(self, units[unit]), position);
                self->units[unit].charas[0].vtable->getRotationPtr(AddressOf(self, units[unit]), xyz);
                CFrame_SetPosition(self->units[unit].charas[0].partFrame, position);
                CFrame_SetRotation(self->units[unit].charas[0].partFrame, 0.0f, xyz->y, 0.0f);
                position->y -= self->slots[unit].shadowLen;
                MGDrawShadowFast(self->units[unit].charas[0].partFrame, position, vector);
            }
        }
    }

    // CMonstorUnit::SelectAttachi(): it calls rand, fptosi.
    DC_FUNCTION(0x1d9d60, "SelectAttachi__12CMonstorUnitFv", int, CMonstorUnit_SelectAttachi, (Pointer<CMonstorUnit> self))
    {
        if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 71)
            return -1;
        int result = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
        int flag = 0;
        int attachNo = 0;
        for (int i = 1; turn(i < 5); i++)
        {
            if (self->slots[self->currentUnit].halves02A[attachNo] < self->slots[self->currentUnit].halves02A[i])
            {
                attachNo = i;
                flag = 1;
            }
        }
        if (result < 30 && flag)
        {
            result = attachNo + 81;
            if (result >= 81 && result < 86)
                return result;
            return -1;
        }
        result = self->slots[self->currentUnit].modelKind + 111;
        if (result >= 111 && result < 121)
            return result;
        return -1;
    }

    // CMonstorUnit::MoveCheck2(): it calls sceVu0CopyVector, sceVu0Normalize, DistVector, sceVu0InnerProduct.
    DC_FUNCTION(0x1dcdd0, "MoveCheck2__12CMonstorUnitFv", void, CMonstorUnit_MoveCheck2, (Pointer<CMonstorUnit> self))
    {
        Frame<0xc0> frame;
        Pointer<FVector> position(frame + 0x40);
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> position2(frame + 0x60);
        Pointer<FVector> direction(frame + 0x70);
        Pointer<FVector> direction2(frame + 0x80);
        Pointer<FVector> direction3(frame + 0x90);
        Pointer<FVector> vector2(frame + 0xa0);
        Pointer<FVector> vector3(frame + 0xb0);
        sceVu0CopyVector(position, AddressOf(CharaMain, position));
        int currentUnit = self->currentUnit;
        self->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit]), position2);
        Float x = position2->x;
        vector->x = x + self->slots[self->currentUnit].dirX * self->slots[self->currentUnit].move;
        vector->y = position2->y + self->slots[self->currentUnit].dirY * self->slots[self->currentUnit].move;
        Float z = position2->z;
        vector->z = z + self->slots[self->currentUnit].dirZ * self->slots[self->currentUnit].move;
        *direction2 = {vector->x - x, 0.0f, vector->z - z, 1.0f};
        sceVu0Normalize(direction2, direction2);
        sceVu0Normalize(direction, self.address + (self->currentUnit * 5) * 80 + 0x1e430);
        sceVu0CopyVector(vector2, position);
        sceVu0CopyVector(vector3, vector);
        vector2->y = 1.0f;
        vector3->y = 1.0f;
        Float distance = DistVector2(vector2, vector3);
        if (distance > 6.0f + self->slots[self->currentUnit].radius)
            return;
        if (vector->y >= 18.0f + position->y)
            return;
        direction3->x = position->x - position2->x;
        direction3->z = position->z - position2->z;
        direction3->y = 0.0f;
        direction3->w = 1.0f;
        sceVu0Normalize(direction3, direction3);
        if (sceVu0InnerProduct(direction2, direction3) <= 0.0f)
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
        Pointer<FVector> position(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> position2(frame + 0x80);
        Pointer<FVector> direction(frame + 0x90);
        Pointer<FVector> direction2(frame + 0xa0);
        Pointer<FVector> direction3(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        int currentUnit = self->currentUnit;
        self->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit]), position2);
        Float x = position2->x;
        vector->x = x + self->slots[self->currentUnit].dirX * self->slots[self->currentUnit].move;
        vector->y = position2->y + self->slots[self->currentUnit].dirY * self->slots[self->currentUnit].move;
        Float z = position2->z;
        vector->z = z + self->slots[self->currentUnit].dirZ * self->slots[self->currentUnit].move;
        *direction2 = {vector->x - x, 0.0f, vector->z - z, 1.0f};
        sceVu0Normalize(direction2, direction2);
        sceVu0Normalize(direction, self.address + (self->currentUnit * 5) * 80 + 0x1e430);
        sceVu0CopyVector(vector3, vector);
        vector3->y = 1.0f;
        int slot = 0;
        for (;;)
        {
            if (slot >= 16)
                return;
            loopTurned();
            if (self->slots[slot].state == 2 && slot != self->currentUnit)
            {
                self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), position);
                sceVu0CopyVector(vector2, position);
                vector2->y = 1.0f;
                Float distance = DistVector2(vector2, vector3);
                Float collisionWidth = self->slots[slot].collisionWidth;
                if (distance <= collisionWidth + self->slots[self->currentUnit].collisionWidth && vector->y < position->y + 2.0f * collisionWidth)
                {
                    direction3->x = position->x - position2->x;
                    direction3->z = position->z - position2->z;
                    direction3->y = 0.0f;
                    direction3->w = 1.0f;
                    sceVu0Normalize(direction3, direction3);
                    if (sceVu0InnerProduct(direction2, direction3) > 0.0f)
                        break;
                }
            }
            slot++;
        }
        self->slots[self->currentUnit].dirX = 0.0f;
        self->slots[self->currentUnit].dirY = 0.0f;
        self->slots[self->currentUnit].dirZ = 0.0f;
        self->slots[self->currentUnit].move = 0.0f;
    }

    // CMonstorUnit::CleanViewMonstor(int): a leaf (no calls).
    DC_FUNCTION(0x1df9f0, "CleanViewMonstor__12CMonstorUnitFi", void, CMonstorUnit_CleanViewMonstor, (Pointer<CMonstorUnit> self, int uraDungeon))
    {
        for (int slot = 0; turn(slot < 16); slot++)
        {
            self->slots[slot].state = -1;
            self->slots[slot].stopTimer = 0;
            self->slots[slot].poisonTimer = 0;
            self->slots[slot].bin2 = 0;
            self->slots[slot].slowTimer = 0;
            self->slots[slot].polyCount = 0;
            self->slots[slot].dirZ = 0.0f;
            self->slots[slot].dirY = 0.0f;
            self->slots[slot].dirX = 0.0f;
            self->slots[slot].lookAtZ = 0.0f;
            self->slots[slot].lookAtY = 0.0f;
            self->slots[slot].lookAtX = 0.0f;
            self->slots[slot].move = 0.0f;
            self->slots[slot].rotation = 0.0f;
            self->slots[slot].fall = 1;
            self->slots[slot].radius = 13.0f;
            self->slots[slot].collisionWidth = 13.0f;
            self->slots[slot].half094 = 0;
            self->slots[slot].muteki = 0;
            self->slots[slot].dropItem2 = -1;
            self->slots[slot].clipLevel = 300.0f;
            self->slots[slot].colOff = 0;
            self->slots[slot].shot = -1;
            self->slots[slot].shot2 = -1;
            self->slots[slot].hitDmgVol = -1;
            self->slots[slot].shadowLen = 1.0f;
            self->slots[slot].lockOnTrg = nullptr;
            self->slots[slot].lockOnWidth = 1.0f;
            self->slots[slot].lockOnHeight = 1.0f;
            self->slots[slot].lockOnDist = 120.0f;
            self->slots[slot].lockOnSw = 1;
            self->slots[slot].mimicState = -1;
            self->slots[slot].stealItem = -1;
            self->slots[slot].dropItem = 0;
            self->slots[slot].killEvent = -1;
            self->slots[slot].killEventDone = 0;
            self->slots[slot].alphaNow = 128.0f;
            self->slots[slot].alpha = 0.0f;
            self->slots[slot].alphaWait = 0;
            self->slots[slot].pallet = 0;
            self->slots[slot].gravity = 0;
            self->slots[slot].tintOn = 0;
            self->slots[slot].stopEnded = 0;
            self->slots[slot].woken = 0;
            self->slots[slot].partCount = 0;
            self->slots[slot].shadowOn = 1;
            self->slots[slot].shadowFlag = 1;
            self->slots[slot].pushDirection.x = 0.0f;
            self->slots[slot].pushDirection.y = 0.0f;
            self->slots[slot].pushDirection.z = 0.0f;
            self->slots[slot].pushDirection.w = 1.0f;
            self->slots[slot].push = 0.0f;
            self->slots[slot].pushDecel = 0.0f;
            self->slots[slot].pushScale = 1.0f;
            self->word50[slot] = 0;
            if (self->allocs[slot])
                self->allocs[slot]->used = 0;
            for (int i = 0; turn(i < 16); i++)
            {
                self->work[slot].used[i] = 0;
                self->work[slot].frameFrom[i] = 0.0f;
            }
            for (int i = 0; turn(i < 16); i++)
                self->dmgCols[slot].used[i] = 0;
            for (int i = 0; turn(i < 12); i++)
            {
                self->movCols[slot].frame[i] = nullptr;
                self->movCols[slot].used[i] = 0;
                self->movCols[slot].count = 0;
            }
            for (int i = 0; turn(i < 16); i++)
            {
                self->sounds[slot].frameSe[i] = -1;
                self->sounds[slot].frameWait[i] = 0;
            }
            self->sounds[slot].loopSe = -1;
            self->shots[slot].frame = nullptr;
            self->shots[slot].state = 0;
            self->shots2[slot].frame = nullptr;
            self->shots2[slot].state = 0;
        }
        self->uraDungeon = uraDungeon;
        self->liveCount = 0;
    }
}
