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
        Pointer<FVector> out(frame + 0x40);
        World &w = world();
        for (int unit = 0; turn(unit < 16); unit++)
        {
            if (self->slots[unit].woken)
            {
                self->units[unit].charas[0].vtable->getPositionPtr(AddressOf(self, units[unit]), out);
                out->y += self->units[unit].charas[0].shopTalkScale;
                CFrame_SetPosition(w.dunLockOnFrame, out);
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
        Float choice2 = asFloat(keyChoices().choice2);
        copyBytes(values, 0x2917f0, 8);
        values[2] = choice2.bits;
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
        int dropItem2;
        for (;;)
        {
            int n = rand();
            int liveCount = self->liveCount;
            int slot = fptosi(Float(liveCount) * Float(n) / 2.1474836e+09f);
            if (slot < 0 || slot >= liveCount)
                slot = 0;
            if (self->slots[slot].state != -1)
            {
                int dunNumber2 = w.dunNumber;
                if (uint32_t(dunNumber2) < 7)
                {
                    jumpTable();
                    switch (dunNumber2)
                    {
                    case 0:
                        dropItem2 = 195;
                        break;
                    case 1:
                        dropItem2 = values[i];
                        break;
                    case 2:
                        dropItem2 = 201;
                        break;
                    case 3:
                        dropItem2 = 202;
                        break;
                    case 4:
                        dropItem2 = 203;
                        break;
                    case 5:
                        dropItem2 = 204;
                        break;
                    default:
                        dropItem2 = 206;
                        break;
                    }
                }
                else
                    dropItem2 = -1;
                if (self->slots[slot].dropItem2 == -1 && self->slots[slot].half0DA)
                {
                    printf(0x29cf10 /* "check ---> %d\n" */, CDngStatusData_SearchItemIndexNo(w.dunStatus, dropItem2));
                    if (CDngStatusData_SearchItemIndexNo(w.dunStatus, dropItem2) < 0 && !CRandomItem_CheckItemNo(w.dunRandomItem, dropItem2))
                        self->slots[slot].dropItem2 = dropItem2;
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
                    self->slots[slot].half0DA = 1;
                    loopTurned();
                }
            }
            else
                loopTurned();
        }
    }

    // void CMonstorUnit::SetupBaseModel(int, int, int, CDataAlloc2<1> *): a monster's base model set up.
    DC_FUNCTION(0x1dfe90, "SetupBaseModel__12CMonstorUnitFiiiP14CDataAlloc2<1>", int, CMonstorUnit_SetupBaseModel, (Pointer<CMonstorUnit> self, int baseModel, int a2, int textureGroup, Pointer<CDataAlloc2> dataAlloc))
    {
        Frame<0x150> frame;
        Pointer<char> file(frame + 0xa0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xe0);
        Pointer<FileSize> fileSize(frame + 0x14c);
        World &w = world();
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        sprintf(file, 0x29cfc0 /* "dun/monstor/%s.chr" */, MonstorTable + a2, textureGroup, dataAlloc);
        LoadFile(file, w.readBuffer, 0);
        wait_now_loading_vsync();
        CCharacter_InitializeTexAnime(AddressOf(self, baseModels[baseModel]), MonsterTexAnim, 320);
        self->baseModels[baseModel].charas[0].vtable->loadPackData3(AddressOf(self, baseModels[baseModel]), w.readBuffer, 0x29cfd8 /* "info.cfg" */, dataAlloc, 42, dataAlloc, 1, 0);
        CFrame_SetAttr(self->baseModels[baseModel].charas[0].rootFrame, frameAttributes, 1, 64);
        SetFrameAttr(self->baseModels[baseModel].charas[0].rootFrame, 1);
        for (int partName = 0; turn(partName < 3); partName++)
        {
            if (MonstorTable[a2].partNames[partName].name[0])
            {
                sprintf(file, 0x29cfc0 /* "dun/monstor/%s.chr" */, AddressOf(MonstorTable + a2, gap000[(partName + 1) * 16]));
                LoadFile(file, w.readBuffer, 0);
                wait_now_loading_vsync();
                self->baseModels[baseModel].charas[partName + 1].vtable->loadPackData(AddressOf(self, baseModels[baseModel].charas[partName + 1]), w.readBuffer, 0x29cfd8 /* "info.cfg" */, dataAlloc, dataAlloc);
                CFrame_SetAttr(self->baseModels[baseModel].charas[partName + 1].rootFrame, frameAttributes, 1, 64);
                SetFrameAttr(self->baseModels[baseModel].charas[partName + 1].rootFrame, 1);
            }
        }
        sprintf(file, 0x29cff0 /* "dun/monstor/%s.stb" */, AddressOf(MonstorTable + a2, gap040[0]));
        LoadFile(file, w.readBuffer, fileSize);
        wait_now_loading_vsync();
        self->baseData[baseModel] = dataAlloc->base + (dataAlloc->used << 4);
        CDataAlloc2_1_Alloc(dataAlloc, (((fileSize->size >> 6) + 1) << 6) >> 4);
        memcpy(self->baseData[baseModel], w.readBuffer, fileSize->size);
        memcpy(AddressOf(self, params[baseModel]), MonstorTable + a2, 156);
        int partCount = 2;
        if (MonstorTable[a2].half078 == 2)
            partCount = 6;
        int shot = MonstorTable[a2].shot;
        if (shot != -1)
        {
            int eFFECT_PACK_Entry = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, BtEntryEffectTbl->effects[shot], w.readBuffer, textureGroup, dataAlloc, partCount);
            if (eFFECT_PACK_Entry == -1)
                printf(0x29d010 /* "******* ShotEntry Error !!***********\n" */);
            else
                self->params[baseModel].shot = eFFECT_PACK_Entry;
        }
        int shot2 = MonstorTable[a2].shot2;
        if (shot2 != -1)
        {
            int eFFECT_PACK_Entry = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, BtEntryEffectTbl->effects[shot2], w.readBuffer, textureGroup, dataAlloc, partCount);
            if (eFFECT_PACK_Entry == -1)
                printf(0x29d010 /* "******* ShotEntry Error !!***********\n" */);
            else
                self->params[baseModel].shot2 = eFFECT_PACK_Entry;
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
        Pointer<FVector> out(frame + 0x90);
        Pointer<FVector> q(frame + 0xa0);
        Pointer<FVector> out2(frame + 0xb0);
        Pointer<BoxCorners> boxCorners(frame + 0xc0);
        Pointer<FVector> out3(frame + 0xe0);
        Pointer<FVector> out4(frame + 0xf0);
        Pointer<FVector> vector(frame + 0x100);
        Pointer<FVector> out5(frame + 0x110);
        Pointer<FVector> xyz(frame + 0x120);
        Pointer<FVector> delta(frame + 0x130);
        Pointer<FVector> out6(frame + 0x140);
        Pointer<FVector> out7(frame + 0x150);
        Pointer<FVector> out8(frame + 0x160);
        Pointer<FVector> out9(frame + 0x170);
        World &w = world();
        CMonstorUnit_CheckViewLevel(self);
        if (a1)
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
        btActStatus().wordA8 = -1;
        for (int currentUnit = 0; turn(currentUnit < 16); currentUnit++)
        {
            if (self->slots[currentUnit].state == 2)
            {
                self->currentUnit = currentUnit;
                int currentUnit2 = self->currentUnit;
                if (self->slots[currentUnit2].half0F4)
                {
                    self->slots[currentUnit2].nextMotionFlags &= -5;
                    int currentUnit3 = self->currentUnit;
                    if (self->slots[currentUnit3].nextMotionFlags == 2)
                    {
                        self->units[currentUnit3].charas[0].motionNo = self->slots[currentUnit3].nextMotion;
                        self->units[currentUnit3].charas[0].motionFlags = 2;
                        self->units[currentUnit3].charas[0].motionOverride = -1.0f;
                        int currentUnit4 = self->currentUnit;
                        Float nextMotionOverride = self->slots[currentUnit4].nextMotionOverride;
                        if (nextMotionOverride >= 0.0f)
                            self->units[currentUnit4].charas[0].motionOverride = nextMotionOverride;
                        int partCount = 0;
                        for (;;)
                        {
                            int currentUnit5 = self->currentUnit;
                            if (partCount >= self->slots[currentUnit5].partCount)
                                break;
                            loopTurned();
                            self->units[currentUnit5].charas[partCount + 1].motionNo = self->slots[currentUnit5].nextMotion;
                            self->units[currentUnit5].charas[partCount + 1].motionFlags = 2;
                            self->units[currentUnit5].charas[partCount + 1].motionOverride = -1.0f;
                            int currentUnit6 = self->currentUnit;
                            Float nextMotionOverride2 = self->slots[currentUnit6].nextMotionOverride;
                            if (nextMotionOverride2 >= 0.0f)
                                self->units[currentUnit6].charas[partCount + 1].motionOverride = nextMotionOverride2;
                            partCount++;
                        }
                    }
                    else
                    {
                        self->units[currentUnit3].charas[0].motionNo = self->slots[currentUnit3].nextMotion;
                        self->units[currentUnit3].charas[0].motionFlags = 0;
                        self->units[currentUnit3].charas[0].motionOverride = -1.0f;
                        int partCount = 0;
                        for (;;)
                        {
                            int currentUnit4 = self->currentUnit;
                            if (partCount >= self->slots[currentUnit4].partCount)
                                break;
                            loopTurned();
                            self->units[currentUnit4].charas[partCount + 1].motionNo = self->slots[currentUnit4].nextMotion;
                            self->units[currentUnit4].charas[partCount + 1].motionFlags = 0;
                            self->units[currentUnit4].charas[partCount + 1].motionOverride = -1.0f;
                            int currentUnit5 = self->currentUnit;
                            Float nextMotionOverride = self->slots[currentUnit5].nextMotionOverride;
                            if (nextMotionOverride >= 0.0f)
                                self->units[currentUnit5].charas[partCount + 1].motionOverride = nextMotionOverride;
                            partCount++;
                        }
                    }
                    self->slots[self->currentUnit].half0F4 = 0;
                }
                int currentUnit3 = self->currentUnit;
                if (self->slots[currentUnit3].mimicState)
                {
                    if (self->uraDungeon)
                        self->slots[currentUnit3].bin2 = 180;
                    w.workBuffer->used = 0;
                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    self->slots[self->currentUnit].polys = n1_Alloc;
                    int currentUnit4 = self->currentUnit;
                    self->units[currentUnit4].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit4]), out);
                    int setCollisionData2 = setCollisionData(w.nowDngMap, self->slots[self->currentUnit].polys, out, 30.0f, 5.0f);
                    self->slots[self->currentUnit].polyCount = setCollisionData2;
                    int polyCount = self->slots[self->currentUnit].polyCount;
                    Float x = out->x;
                    boxCorners->maxX = 30.0f + x;
                    Float y = out->y;
                    boxCorners->maxY = 80.0f + y;
                    Float z = out->z;
                    boxCorners->maxZ = 30.0f + z;
                    boxCorners->minX = x - 30.0f;
                    boxCorners->minY = y - 80.0f;
                    boxCorners->minZ = z - 30.0f;
                    for (int slot = 0; turn(slot < 16); slot++)
                    {
                        if (slot != self->currentUnit && self->slots[slot].state == 2)
                        {
                            self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), out3);
                            CFrame_SetPosition(self->frame, out3);
                            Float x2 = 2.0f * (0.1f * self->slots[slot].collisionWidth);
                            CFrame_SetScale2(self->frame, x2, x2, x2);
                            int currentUnit5 = self->currentUnit;
                            int polyCount2 = self->slots[currentUnit5].polyCount;
                            int pickUpNearPoly = CFrame_PickUpNearPoly(self->frame, self->slots[currentUnit5].polys + polyCount2 * 80, boxCorners);
                            int currentUnit6 = self->currentUnit;
                            self->slots[currentUnit6].polyCount += pickUpNearPoly;
                        }
                    }
                    int polyCount2 = self->slots[self->currentUnit].polyCount;
                    if (polyCount2 >= 400)
                        printf(0x29cf88 /* "err %d\n" */, polyCount2);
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
                        int currentUnit6 = self->currentUnit;
                        self->units[currentUnit6].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit6]), out);
                        int currentUnit7 = self->currentUnit;
                        if (self->slots[currentUnit7].push > 0.0f)
                        {
                            sceVu0CopyVector(AddressOf(self, slots[currentUnit7].dirX), AddressOf(self, slots[currentUnit7].vec170));
                            int currentUnit8 = self->currentUnit;
                            self->slots[currentUnit8].move = self->slots[currentUnit8].push;
                            int currentUnit9 = self->currentUnit;
                            self->slots[currentUnit9].push -= self->slots[currentUnit9].pushDecel;
                            int currentUnit10 = self->currentUnit;
                            if (self->slots[currentUnit10].push <= 0.0f)
                            {
                                self->slots[currentUnit10].push = 0.0f;
                                self->slots[self->currentUnit].move = 0.0f;
                            }
                        }
                        if (self->slots[self->currentUnit].colOff <= 0)
                            CMonstorUnit_MoveCheck2(self);
                        if (self->slots[self->currentUnit].colOff <= 0)
                            CMonstorUnit_MoveChecMonster(self);
                        self->slots[self->currentUnit].polyCount = polyCount;
                        int currentUnit8 = self->currentUnit;
                        Float move = self->slots[currentUnit8].move;
                        if (0.0f != move || (self->slots[currentUnit8].fall && 0.0f == move))
                        {
                            q->x = out->x + 10.0f * self->slots[currentUnit8].dirX;
                            q->y = out->y + 10.0f * self->slots[self->currentUnit].dirY;
                            q->z = out->z + 10.0f * self->slots[self->currentUnit].dirZ;
                            out->y += 5.0f;
                            q->y += 5.0f;
                            int currentUnit9 = self->currentUnit;
                            if (CheckHit(self->slots[currentUnit9].polys, self->slots[currentUnit9].polyCount, out, q, out2, 0, 0) >= 0 && self->slots[self->currentUnit].colOff <= 0)
                            {
                                out->y -= 5.0f;
                                self->slots[self->currentUnit].move = 0.0f;
                                int currentUnit10 = self->currentUnit;
                                self->units[currentUnit10].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit10]), out);
                            }
                            else
                            {
                                out->y -= 5.0f;
                                int currentUnit10 = self->currentUnit;
                                if (self->slots[currentUnit10].fall && self->slots[currentUnit10].height > 0.0001f)
                                {
                                    q->x = out->x + self->slots[currentUnit10].dirX * self->slots[currentUnit10].move;
                                    int currentUnit11 = self->currentUnit;
                                    q->y = out->y + (self->slots[currentUnit11].dirY * self->slots[currentUnit11].move - 0.2f);
                                    int currentUnit12 = self->currentUnit;
                                    q->z = out->z + self->slots[currentUnit12].dirZ * self->slots[currentUnit12].move;
                                }
                                else
                                {
                                    q->x = out->x + self->slots[currentUnit10].dirX * self->slots[currentUnit10].move;
                                    int currentUnit11 = self->currentUnit;
                                    q->y = out->y + self->slots[currentUnit11].dirY * self->slots[currentUnit11].move;
                                    int currentUnit12 = self->currentUnit;
                                    q->z = out->z + self->slots[currentUnit12].dirZ * self->slots[currentUnit12].move;
                                }
                                int currentUnit11 = self->currentUnit;
                                self->units[currentUnit11].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit11]), q);
                                int currentUnit12 = self->currentUnit;
                                if (self->slots[currentUnit12].fall && self->slots[currentUnit12].height > 0.0001f)
                                {
                                    Float distVector = DistVector2(q, out);
                                    self->slots[self->currentUnit].move = distVector;
                                    q->x -= out->x;
                                    q->y -= out->y;
                                    q->z -= out->z;
                                    int currentUnit13 = self->currentUnit;
                                    int n = currentUnit13 * 5;
                                    sceVu0Normalize(self.address + n * 80 + 0x1e430, q);
                                }
                            }
                            int currentUnit10 = self->currentUnit;
                            self->units[currentUnit10].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit10]), out4);
                            out4->y += 5.0f;
                            int currentUnit11 = self->currentUnit;
                            if (CheckWidth(self->slots[currentUnit11].polys, self->slots[currentUnit11].polyCount, out4, self->slots[currentUnit11].radius, vector, 0))
                            {
                                vector->y -= 5.0f;
                                int currentUnit12 = self->currentUnit;
                                self->units[currentUnit12].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit12]), vector);
                            }
                        }
                        self->slots[self->currentUnit].height = 0.0f;
                        int currentUnit9 = self->currentUnit;
                        self->units[currentUnit9].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit9]), out);
                        out->y += 10.0f;
                        int currentUnit10 = self->currentUnit;
                        if (CheckHitVertical(self->slots[currentUnit10].polys, self->slots[currentUnit10].polyCount, out, -130.0f, out2, 0) >= 0)
                        {
                            Float y2 = out->y - 10.0f;
                            out->y = y2;
                            Float y3 = out2->y;
                            if (y2 < y3)
                            {
                                out->y = y3;
                                int currentUnit11 = self->currentUnit;
                                if (self->slots[currentUnit11].fall)
                                {
                                    self->slots[currentUnit11].dirY *= -1.0f;
                                    int currentUnit12 = self->currentUnit;
                                    Float dirY = self->slots[currentUnit12].dirY;
                                    if (dirY > 0.0f)
                                    {
                                        self->slots[currentUnit12].move *= 0.5f * (2.0f - dirY);
                                        int currentUnit13 = self->currentUnit;
                                        if (self->slots[currentUnit13].move < 0.2f)
                                            self->slots[currentUnit13].move = 0.0f;
                                    }
                                }
                            }
                            self->slots[self->currentUnit].height = out->y - out2->y;
                            self->slots[self->currentUnit].groundY = out2->y;
                            int currentUnit11 = self->currentUnit;
                            if (self->slots[currentUnit11].fall)
                            {
                                self->units[currentUnit11].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit11]), out);
                                int currentUnit12 = self->currentUnit;
                                if (!self->slots[currentUnit12].gravity)
                                    self->units[currentUnit12].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit12]), out2);
                            }
                        }
                        int currentUnit11 = self->currentUnit;
                        if (0.0f != self->slots[currentUnit11].rotation)
                        {
                            self->units[currentUnit11].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit11]), out5);
                            int currentUnit12 = self->currentUnit;
                            self->units[currentUnit12].charas[0].vtable->getRotationPtr(AddressOf(self, units[currentUnit12]), xyz);
                            int currentUnit13 = self->currentUnit;
                            int n = currentUnit13 * 5;
                            sceVu0SubVector(delta, self.address + n * 80 + 0x1e440, out5);
                            Float atan2f2 = atan2f(delta->x, delta->z);
                            xyz->y = AngleInterpolate(xyz->y, atan2f2, self->slots[self->currentUnit].rotation, 0);
                            int currentUnit14 = self->currentUnit;
                            self->units[currentUnit14].charas[0].vtable->setRotationPtr(AddressOf(self, units[currentUnit14]), xyz);
                            if (!AngleCmp(xyz->y, atan2f2, 0.05235988f))
                                self->slots[self->currentUnit].rotation = 0.0f;
                        }
                        int currentUnit12 = self->currentUnit;
                        int muteki = self->slots[currentUnit12].muteki;
                        if (muteki > 0)
                            self->slots[currentUnit12].muteki = muteki - 1;
                        int currentUnit13 = self->currentUnit;
                        int colOff = self->slots[currentUnit13].colOff;
                        if (colOff > 0)
                            self->slots[currentUnit13].colOff = colOff - 1;
                        int currentUnit14 = self->currentUnit;
                        if (self->shots[currentUnit14].state == 2)
                        {
                            int shot = self->slots[currentUnit14].shot;
                            Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                            CSHOT_EFFECT_Set(AddressOf(dunMonsterData, effects[shot]), AddressOf(self, shots[currentUnit14].vec10[0]), AddressOf(self, shots[currentUnit14]), -1, -1, 0, 0, -1);
                            dunMonsterData->lastEffect = shot;
                            CSHOT_EFFECT_PACK_SetUserID2(w.dunMonsterData, self->currentUnit);
                            int dmg2 = self->shots[self->currentUnit].dmg;
                            if (dmg2 != -1)
                                CSHOT_EFFECT_PACK_SetDmg(w.dunMonsterData, dmg2);
                            self->shots[self->currentUnit].state = 0;
                        }
                        int currentUnit15 = self->currentUnit;
                        if (self->shots2[currentUnit15].state == 2)
                        {
                            int shot2 = self->slots[currentUnit15].shot2;
                            Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                            CSHOT_EFFECT_Set(AddressOf(dunMonsterData, effects[shot2]), AddressOf(self, shots2[currentUnit15].vec10[0]), AddressOf(self, shots2[currentUnit15]), -1, -1, 0, 0, -1);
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
                            int weaponSlots = dunStatus->weaponSlots[chara2];
                            int flag = 0;
                            if (!CDngStatusData_CheckDefaultWeapon(dunStatus, chara2))
                                flag = 1;
                            if (dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
                                flag = 1;
                            if (self->slots[self->currentUnit].killedBy == chara2 && !flag)
                            {
                                int weaponMaxExp = GetWeaponMaxExp(AddressOf(dunStatus, charaWeapons[chara2].weapons[weaponSlots]));
                                int currentUnit16 = self->currentUnit;
                                int points = self->slots[currentUnit16].points;
                                if (self->uraDungeon)
                                    points = points << 1;
                                if (self->work[currentUnit16].hitStatus & 8192)
                                    points = fptosi(Float(points) * 1.2f);
                                if (w.dunStatus->limitZone == 10)
                                {
                                    dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs -= points;
                                    if (dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs <= 0)
                                        dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs = 0;
                                }
                                else
                                {
                                    int n = portSite(0x1df2a0, {{7, points}, {19, AddressOf(dunStatus, charaWeapons[chara2].weapons[weaponSlots])}}, 7);
                                    int abs2 = dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs;
                                    if (abs2 < weaponMaxExp)
                                    {
                                        int abs3 = abs2 + n;
                                        if (abs3 >= weaponMaxExp)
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
                                            dunStatus->charaWeapons[chara2].weapons[weaponSlots].abs = abs3;
                                    }
                                }
                            }
                            if (self->work[self->currentUnit].hitStatus & 16)
                                CUserStatus_AddDrink(w.dunStatus, chara2, 10, 255.0f);
                            int currentUnit16 = self->currentUnit;
                            if (self->slots[currentUnit16].dropItem > 0)
                            {
                                self->units[currentUnit16].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit16]), out6);
                                out6->x += 1.5f;
                                out6->y -= self->slots[self->currentUnit].height;
                                out6->x += 1.5f;
                                CRandomItem_Set(w.dunRandomItem, out6, 1, self->slots[self->currentUnit].dropItem, -1);
                                self->slots[self->currentUnit].dropChance = 0;
                            }
                            int currentUnit17 = self->currentUnit;
                            if (self->slots[currentUnit17].half040 != 2 && self->slots[currentUnit17].half0DA)
                            {
                                printf(0x29cf90 /* "************ item = %d ************ \n" */, self->slots[currentUnit17].dropItem2);
                                int currentUnit18 = self->currentUnit;
                                if (self->slots[currentUnit18].dropItem2 == -1 && self->slots[currentUnit18].item0E0 != -1 && 100.0f * Float(rand()) / 2.1474836e+09f < 10.0f)
                                {
                                    int currentUnit19 = self->currentUnit;
                                    self->slots[currentUnit19].dropItem2 = uint16_t(self->slots[currentUnit19].item0E0);
                                }
                                int dropItem2 = self->slots[self->currentUnit].dropItem2;
                                if (dropItem2 != -1)
                                {
                                    if (SetGateKeyStack(dropItem2))
                                    {
                                        int currentUnit19 = self->currentUnit;
                                        self->units[currentUnit19].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit19]), out7);
                                        out7->y -= self->slots[self->currentUnit].height;
                                        CRandomItem_Set(w.dunRandomItem, out7, 1, -1, self->slots[self->currentUnit].dropItem2);
                                    }
                                }
                                else
                                {
                                    int selectAttachi = CMonstorUnit_SelectAttachi(self);
                                    int currentUnit19 = self->currentUnit;
                                    if (self->slots[currentUnit19].killedBy == 0xffffffff && selectAttachi != -1)
                                    {
                                        self->units[currentUnit19].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit19]), out8);
                                        out8->y -= self->slots[self->currentUnit].height;
                                        CRandomItem_Set(w.dunRandomItem, out8, 1, -1, selectAttachi);
                                        self->slots[self->currentUnit].dropItem2 = selectAttachi;
                                    }
                                    else
                                        self->slots[currentUnit19].dropItem2 = -1;
                                }
                                if (self->slots[self->currentUnit].dropItem2 == -1)
                                {
                                    int dropChance = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                                    int currentUnit19 = self->currentUnit;
                                    if (dropChance < self->slots[currentUnit19].dropChance)
                                    {
                                        int dropAmount = self->slots[currentUnit19].dropAmount;
                                        Float f = Float(dropAmount) * Float(rand()) / 2.0f / 2.1474836e+09f;
                                        int amounts = dropAmount + fptosi(f);
                                        int hitStatus = self->work[currentUnit19].hitStatus;
                                        if (hitStatus & 2)
                                            amounts = amounts << 1;
                                        if (hitStatus & 4 && amounts >= 2)
                                            amounts = dptoli(dpmul(litodp(amounts), 0x3fe0000000000000));
                                        self->units[currentUnit19].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit19]), out9);
                                        out9->y -= self->slots[self->currentUnit].height;
                                        CRandomItem_Set(w.dunRandomItem, out9, 1, amounts, -1);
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
        Pointer<FVector> direction2(frame + 0x110);
        Pointer<FVector> out(frame + 0x120);
        Pointer<FVector> vector(frame + 0x130);
        Pointer<FMatrix> matrix(frame + 0x140);
        Pointer<FMatrix> matrix2(frame + 0x180);
        Pointer<FVector> out2(frame + 0x1c0);
        Pointer<FVector> out3(frame + 0x1d0);
        Pointer<FVector> vector2(frame + 0x1e0);
        Pointer<FVector> direction3(frame + 0x1f0);
        Pointer<FVector> out4(frame + 0x200);
        Pointer<FVector> out5(frame + 0x210);
        Pointer<FVector> vector3(frame + 0x220);
        Pointer<FVector> direction4(frame + 0x230);
        Pointer<FVector> vector4(frame + 0x240);
        Pointer<FVector> direction5(frame + 0x250);
        Pointer<FVector> direction6(frame + 0x260);
        World &w = world();
        int n = 0;
        int flag = 0;
        if (self->slots[self->currentUnit].timer08 <= 0)
        {
            for (int tagId = 0; turn(tagId < 16); tagId++)
            {
                int currentUnit = self->currentUnit;
                if (self->dmgCols[currentUnit].used[tagId])
                {
                    Float motionFrame = self->units[currentUnit].charas[0].motionFrame;
                    if (self->dmgCols[currentUnit].frameFrom[tagId] < motionFrame && self->dmgCols[currentUnit].frameTo[tagId] > motionFrame)
                    {
                        int damage = self->dmgCols[currentUnit].damage[tagId];
                        if (self->slots[currentUnit].bin2 > 0)
                            damage = damage << 1;
                        int set = CCollisionData_Set(w.dunCollision, AddressOf(self, dmgCols[currentUnit].pos[tagId]), damage, 2, self->dmgCols[currentUnit].radius[tagId], 0.0f, 1, self->dmgCols[currentUnit].kind[tagId], self->dmgCols[currentUnit].attribute[tagId], 0);
                        int currentUnit2 = self->currentUnit;
                        Pointer<CCollisionData> dunCollision = w.dunCollision;
                        dunCollision->entries[dunCollision->lastSet].tagKind = currentUnit2 * 5 + 200;
                        dunCollision->entries[dunCollision->lastSet].tagId = tagId;
                        int currentUnit3 = self->currentUnit;
                        if (self->dmgCols[currentUnit3].kind[tagId] == 3)
                        {
                            Float knockAngle = self->dmgCols[currentUnit3].knockAngle[tagId];
                            if (0.0f == knockAngle)
                            {
                                sceVu0CopyVector(direction2, AddressOf(CharaMain, posX));
                                int currentUnit4 = self->currentUnit;
                                self->units[currentUnit4].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit4]), out);
                                direction2->x -= out->x;
                                direction2->y = 0.0f;
                                direction2->z -= out->z;
                                direction2->w = 1.0f;
                                sceVu0Normalize(direction2, direction2);
                                Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                                sceVu0Normalize(direction5, direction2);
                                sceVu0ScaleVectorXYZ(AddressOf(dunCollision2, entries[set].vec20[0]), direction5, 1.0f);
                            }
                            else
                            {
                                if (knockAngle >= 180.0f)
                                    knockAngle -= 360.0f;
                                Pointer<Float> rotation(self->units[currentUnit3].charas[0].vtable->getRotation(AddressOf(self, units[currentUnit3])));
                                Float f = 0.017453292f * knockAngle + rotation[1];
                                if (f > 6.2831855f)
                                    f -= 6.2831855f;
                                if (f < -3.1415927f)
                                    f += 6.2831855f;
                                copyBytes(vector, 0x291820, 16);
                                sceVu0UnitMatrix(matrix2);
                                sceVu0RotMatrixY(matrix, matrix2, f);
                                sceVu0ApplyMatrix(vector, matrix, vector);
                                Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                                sceVu0Normalize(direction6, vector);
                                sceVu0ScaleVectorXYZ(AddressOf(dunCollision2, entries[set].vec20[0]), direction6, 1.0f);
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
                Float maxLife = 0.1f * Float(self->slots[currentUnit8].maxLife);
                self->slots[currentUnit8].life -= fptosi(maxLife);
                n = 1;
                int currentUnit9 = self->currentUnit;
                if (self->slots[currentUnit9].life <= 0)
                {
                    self->slots[currentUnit9].life = 0;
                    self->liveCount--;
                    n = 2;
                    CDngStatusData_AddKills(w.dunStatus);
                }
                int currentUnit10 = self->currentUnit;
                self->units[currentUnit10].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit10]), out2);
                out2->y += self->units[self->currentUnit].charas[0].shopTalkScale;
                int hitDmgVol = fptosi(maxLife);
                HitValueEntry(w.dunHitValues, out2, hitDmgVol, 0, 0);
            }
        }
        int currentUnit6 = self->currentUnit;
        if (self->slots[currentUnit6].muteki > 0)
            return n;
        self->slots[currentUnit6].wordE4 = 0;
        uint32_t radiu = 0;
        int n2;
        int entry;
        int dmgId;
        for (;;)
        {
            if (int(radiu) >= 16)
                return n;
            loopTurned();
            int currentUnit7 = self->currentUnit;
            if (self->work[currentUnit7].used[int(radiu)])
            {
                Float frameFrom = self->work[currentUnit7].frameFrom[int(radiu)];
                if (0.0f != frameFrom)
                {
                    Float motionFrame = self->units[currentUnit7].charas[0].motionFrame;
                    if (frameFrom >= motionFrame || self->work[currentUnit7].frameTo[int(radiu)] < motionFrame)
                        goto L1;
                }
                Float radius = self->work[currentUnit7].radius[int(radiu)];
                n2 = radiu << 4;
                int n3 = currentUnit7 * 1296 + self.address + n2 + 0x55250;
                Pointer<CCollisionData> dunCollision = w.dunCollision;
                entry = 0;
                for (;;)
                {
                    if (entry >= 96)
                    {
                        entry = -1;
                        break;
                    }
                    loopTurned();
                    if (dunCollision->used[entry] && dunCollision->entries[entry].targetMask & 2 && dunCollision->entries[entry].hitTimer == dunCollision->entries[entry].hitInterval)
                    {
                        Float distVector = DistVector2(n3, AddressOf(dunCollision, entries[entry]));
                        if (distVector <= radius + dunCollision->entries[entry].radius)
                            break;
                    }
                    entry++;
                }
                int flag2 = 0;
                if (entry != -1)
                {
                    Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                    int ownerUnit = dunCollision2->entries[entry].ownerUnit;
                    int currentUnit8 = self->currentUnit;
                    if (ownerUnit == currentUnit8)
                        flag2 = 1;
                    if (ownerUnit != -1 && ownerUnit != currentUnit8)
                    {
                        Float f = 100.0f * Float(rand()) / 2.1474836e+09f;
                        if (dunCollision2->entries[entry].attribute & 4096)
                        {
                            int currentUnit9 = self->currentUnit;
                            if (f < Float(self->slots[currentUnit9].statusChance) && !self->slots[currentUnit9].bin2)
                            {
                                self->slots[currentUnit9].bin2 = 1800;
                                self->slots[self->currentUnit].timer0C = 0;
                                self->slots[self->currentUnit].timer14 = 0;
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
                        int currentUnit8 = self->currentUnit;
                        if (self->guards[currentUnit8].used[i])
                        {
                            Float motionFrame = self->units[currentUnit8].charas[0].motionFrame;
                            if (self->guards[currentUnit8].frameFrom[i] <= motionFrame && self->guards[currentUnit8].frameTo[i] >= motionFrame)
                            {
                                Pointer<CCollisionData> dunCollision2 = w.dunCollision;
                                if (dunCollision2->entries[entry].kickBackKind == 2)
                                {
                                    self->units[currentUnit8].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit8]), out3);
                                    sceVu0CopyVector(vector2, AddressOf(dunCollision2, entries[entry].kickBackX));
                                    out3->y = 0.0f;
                                    vector2->y = 0.0f;
                                    int currentUnit9 = self->currentUnit;
                                    int n4 = currentUnit9 * 5;
                                    sceVu0SubVector(self.address + n4 * 80 + 0x1e540, out3, vector2);
                                    int currentUnit10 = self->currentUnit;
                                    int n5 = currentUnit10 * 5;
                                    int direction = self.address + n5 * 80 + 0x1e540;
                                    sceVu0Normalize(direction, direction);
                                    int currentUnit11 = self->currentUnit;
                                    self->slots[currentUnit11].push = 1.5f * dunCollision2->entries[entry].word90 * self->slots[currentUnit11].pushScale;
                                    int currentUnit12 = self->currentUnit;
                                    self->slots[currentUnit12].pushDecel = 1.5f * dunCollision2->entries[entry].word94 * self->slots[currentUnit12].pushScale;
                                }
                                Pointer<CCollisionData> dunCollision3 = w.dunCollision;
                                int tagKind = dunCollision3->entries[entry].tagKind;
                                if (!dunCollision3->entries[entry].tagId && (!tagKind || tagKind == 2 || tagKind == 4))
                                    SwordDmgCheck1.from(0x1dae9c, entry * 160)(0.1f, self->slots[self->currentUnit].half092);
                                *direction3 = {0.0f, 2.5f, 0.0f, 1.0f};
                                int currentUnit9 = self->currentUnit;
                                int monDmgKind = w.monDmgKind;
                                int n4 = monDmgKind * 17;
                                int n5 = currentUnit9 * 9;
                                CHitMark_Set(HitMark + n4 * 96, self.address + n5 * 144 + n2 + 0x55250, direction3, 2, 0.8f, 0.005f, 0.02f, 1.3f, 32, self->slots[currentUnit9].groundY);
                                int currentUnit10 = self->currentUnit;
                                int n6 = currentUnit10 * 9;
                                int monDmgKind2 = w.monDmgKind;
                                sceVu0CopyVector(AddressOf(HitPointMark, gap000[monDmgKind2 * 32]), self.address + n6 * 144 + n2 + 0x55250);
                                AddressOf(HitPointMark, gap000[monDmgKind2 * 32]).as<CHitPointMark>()->shown = 1;
                                AddressOf(HitPointMark, gap000[monDmgKind2 * 32]).as<CHitPointMark>()->blink = 0;
                                AddressOf(HitPointMark, gap000[monDmgKind2 * 32]).as<CHitPointMark>()->timer = 16;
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
        L1:
            radiu++;
        }
        Pointer<CCollisionData> dunCollision = w.dunCollision;
        self->work[self->currentUnit].word500 = radiu;
        Pointer<CCollisionData> dunCollision2 = w.dunCollision;
        int tagId = dunCollision2->entries[entry].tagId;
        int tagKind = dunCollision2->entries[entry].tagKind;
        if (tagKind != -1)
            dmgId = tagKind * 10;
        if (tagId != -1)
            dmgId += tagId;
        self->slots[self->currentUnit].dmgId = dmgId;
        self->work[self->currentUnit].hitStatus = w.dunCollision->entries[entry].word6C;
        uint32_t attribute = w.dunCollision->entries[entry].attribute;
        printf(0x29cf68 /* "element = %d\n" */, attribute);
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
        self->slots[self->currentUnit].wordC8 = kind;
        int currentUnit7 = self->currentUnit;
        if (self->slots[currentUnit7].stealItem != -1 && self->work[currentUnit7].hitStatus & 128)
        {
            Float f = 100.0f * Float(rand()) / 2.1474836e+09f;
            if (fptosi(f) < 10 && !CDngStatusData_CheckItemGet(w.dunStatus, self->slots[self->currentUnit].stealItem))
            {
                int currentUnit8 = self->currentUnit;
                self->units[currentUnit8].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit8]), out4);
                out4->y += 12.0f;
                CStealItem_Set(StealItem, out4, self->slots[self->currentUnit].stealItem);
                self->slots[self->currentUnit].stealItem = -1;
            }
        }
        int tagKind2 = w.dunCollision->entries[entry].tagKind;
        if (!tagKind2 || tagKind2 == 2 || tagKind2 == 4)
            SwordDmgCheck1.from(0x1db390, entry * 160)(1.0f, self->slots[self->currentUnit].half092);
        n = 1;
        int flag2 = 0;
        int dunNumber = w.dunNumber;
        if (!dunNumber && w.dunStatus->floor == 14)
            flag2 = 1;
        if ((dunNumber != 5 || w.dunStatus->floor != 24) && !flag2)
        {
            if (tagKind == 5 && w.dunCollision->entries[entry].tagId == 6)
                n = 0;
            if (tagKind == 1)
                n = 0;
        }
        Pointer<CCollisionData> dunCollision3 = w.dunCollision;
        if (dunCollision3->entries[entry].kickBackKind == 2)
        {
            int currentUnit8 = self->currentUnit;
            self->units[currentUnit8].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit8]), out5);
            sceVu0CopyVector(vector3, AddressOf(dunCollision3, entries[entry].kickBackX));
            out5->y = 0.0f;
            vector3->y = 0.0f;
            int currentUnit9 = self->currentUnit;
            int n3 = currentUnit9 * 5;
            sceVu0SubVector(self.address + n3 * 80 + 0x1e540, out5, vector3);
            int currentUnit10 = self->currentUnit;
            int n4 = currentUnit10 * 5;
            int direction = self.address + n4 * 80 + 0x1e540;
            sceVu0Normalize(direction, direction);
            int currentUnit11 = self->currentUnit;
            self->slots[currentUnit11].push = dunCollision3->entries[entry].word90 * self->slots[currentUnit11].pushScale;
            int currentUnit12 = self->currentUnit;
            self->slots[currentUnit12].pushDecel = dunCollision3->entries[entry].word94 * self->slots[currentUnit12].pushScale;
        }
        *direction4 = {0.0f, 1.1f, 0.0f, 1.0f};
        int currentUnit8 = self->currentUnit;
        int monDmgKind = w.monDmgKind;
        int n3 = monDmgKind * 17;
        int n4 = currentUnit8 * 9;
        CHitMark_Set(HitMark + n3 * 96, self.address + n4 * 144 + n2 + 0x55250, direction4, 0, 0.5f, 0.01f, 0.02f, 1.0f, 32, self->slots[currentUnit8].groundY);
        int currentUnit9 = self->currentUnit;
        int n5 = currentUnit9 * 9;
        int monDmgKind2 = w.monDmgKind;
        sceVu0CopyVector(AddressOf(HitPointMark, gap000[monDmgKind2 * 32]), self.address + n5 * 144 + n2 + 0x55250);
        AddressOf(HitPointMark, gap000[monDmgKind2 * 32]).as<CHitPointMark>()->shown = 1;
        AddressOf(HitPointMark, gap000[monDmgKind2 * 32]).as<CHitPointMark>()->blink = 0;
        AddressOf(HitPointMark, gap000[monDmgKind2 * 32]).as<CHitPointMark>()->timer = 16;
        int monDmgKind3 = w.monDmgKind;
        if (monDmgKind3 == 15)
            w.monDmgKind = 0;
        else
            w.monDmgKind = monDmgKind3 + 1;
        if (int(kind.address) < 5)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            int weaponSlots = dunStatus->weaponSlots[tagKind];
            Float f = Float(Pointer<WeaponHave>(dunStatus->charaWeapons[tagKind].weapons[weaponSlots].element)->elementValues[int(AddressOf(dunStatus, charaWeapons[tagKind].weapons[weaponSlots]).address)]);
            if (!w.monDmgStaticSet)
            {
                w.monDmgStatic = 0;
                w.monDmgStaticSet = 1;
            }
            int currentUnit10 = self->currentUnit;
            int n6 = currentUnit10 * 9;
            Pointer<FMatrix> anchor(self.address + n6 * 144 + n2 + 0x55250);
            int monDmgStatic = w.monDmgStatic;
            CWeaponElement_Set(CWeaponElFx + monDmgStatic * 1984, anchor, anchor, f, kind.address, self->slots[currentUnit10].radius);
            int monDmgStatic2 = w.monDmgStatic;
            if (monDmgStatic2 >= 3)
                w.monDmgStatic = 0;
            else
                w.monDmgStatic = monDmgStatic2 + 1;
        }
        Float f = 100.0f * Float(rand()) / 2.1474836e+09f;
        if (self->work[self->currentUnit].hitStatus & 32)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 10.0f)
            {
                int currentUnit10 = self->currentUnit;
                if (f < Float(self->slots[currentUnit10].statusChance))
                {
                    self->slots[currentUnit10].timer0C = 180;
                    self->slots[self->currentUnit].timer14 = 0;
                    goto L2;
                }
            }
            if (tagKind == -1)
                flag = 1;
        }
    L2:
        if (self->work[self->currentUnit].hitStatus & 64)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 4.0f)
            {
                int currentUnit10 = self->currentUnit;
                if (f < Float(self->slots[currentUnit10].statusChance))
                {
                    if (self->slots[currentUnit10].timer08 > 0)
                    {
                        self->slots[currentUnit10].timer08 = 0;
                        goto L3;
                    }
                    self->slots[currentUnit10].timer08 = 300;
                    self->slots[self->currentUnit].timer0C = 0;
                    self->slots[self->currentUnit].timer14 = 0;
                    self->slots[self->currentUnit].bin2 = 0;
                    self->slots[self->currentUnit].move = 0.0f;
                    goto L3;
                }
            }
            if (tagKind == -1)
                flag = 1;
        }
    L3:
        int currentUnit10 = self->currentUnit;
        int statusChance = self->slots[currentUnit10].statusChance;
        Float f2;
        if (!statusChance)
            f2 = 100.0f;
        else
            f2 = 0.0f;
        if (dunCollision->entries[entry].attribute & 512)
        {
            if (f2 < Float(statusChance))
            {
                if (!self->slots[currentUnit10].timer08 && !self->slots[currentUnit10].bin2)
                {
                    self->slots[currentUnit10].timer0C = 180;
                    self->slots[self->currentUnit].timer14 = 0;
                }
            }
            else if (tagKind == -1)
                flag = 1;
        }
        if (dunCollision->entries[entry].attribute & 256)
        {
            int currentUnit11 = self->currentUnit;
            if (f2 < Float(self->slots[currentUnit11].statusChance))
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
                flag = 1;
        }
        if (dunCollision->entries[entry].attribute & 2048)
        {
            int currentUnit11 = self->currentUnit;
            if (f2 < Float(self->slots[currentUnit11].statusChance))
            {
                if (!self->slots[currentUnit11].timer08 && !self->slots[currentUnit11].timer0C && !self->slots[currentUnit11].bin2)
                    self->slots[currentUnit11].timer14 = 180;
            }
            else if (tagKind == -1)
                flag = 1;
        }
        Float f3 = Float(dunCollision3->entries[entry].word34);
        if (tagKind == 1 || tagKind == 3 || tagKind == 5)
        {
            sceVu0CopyVector(vector4, AddressOf(CharaMain, posX));
            Float distVector = DistVector2(vector4, AddressOf(dunCollision3, entries[entry]));
            if (distVector <= 20.0f)
            {
                f3 *= 1.5f;
                printf(0x29cf78 /* "c_dist = %.3f\n" */, 0);
            }
            if (distVector >= 50.0f)
            {
                Float f4 = (100.0f - (distVector - 50.0f)) / 100.0f;
                if (f4 < 0.5f)
                    f4 = 0.5f;
                f3 *= f4;
                printf(0x29cf78 /* "c_dist = %.3f\n" */, fptodp(f4));
            }
        }
        uint32_t currentUnit11 = self->currentUnit;
        Float half = Float(self->slots[int(currentUnit11)].half090);
        if (tagKind == 3)
            half /= 2.0f;
        Float f4 = f3 - half;
        if (f4 <= 0.0f)
            f4 = 1.0f;
        if (attribute)
        {
            Float f5 = f4;
            Float f6 = 0.0f;
            if (tagKind != -1)
            {
                Pointer<CDngStatusData> dunStatus = w.dunStatus;
                int weaponSlots = dunStatus->weaponSlots[tagKind];
                f6 = f4 * (0.005f * Float(dunStatus->charaWeapons[tagKind].weapons[weaponSlots].magic) + 0.004f * Float(kind->elementValues[int(AddressOf(dunStatus, charaWeapons[tagKind].weapons[weaponSlots]).address)]));
            }
            f4 = (f4 + f6) * (0.01f * Float(self->slots[int(currentUnit11)].halves02A[kind.address]));
            if (f4 <= 0.0f && f5 > 0.0f)
                flag = 1;
        }
        int word64 = dunCollision3->entries[entry].word64;
        if (word64)
            f4 += f4 * (0.015f * Float(int8_t(*Pointer<uint8_t>(word64 + self->slots[int(currentUnit11)].half028))));
        if (tagKind != -1)
        {
            Float f5 = f4;
            f4 = f4 / 100.0f * Float(self->work[int(currentUnit11)].charRate[radiu * 6 + tagKind]);
            if (f4 <= 0.0f)
                f4 = 0.0f;
            if (f4 <= 0.0f && f5 > 0.0f)
                flag = 1;
        }
        int word68 = w.dunCollision->entries[entry].word68;
        if (word68 != -1 && self->slots[int(currentUnit11)].half028 != word68)
        {
            f4 = 0.0f;
            flag = 1;
        }
        if (self->slots[int(currentUnit11)].bin2 > 0)
            f4 /= 2.0f;
        if (tagKind == -1)
            f4 *= 0.01f * Float(self->slots[int(currentUnit11)].half0DC);
        if (f4 <= 0.0f)
            f4 = 0.0f;
        int n6 = fptosi(f4);
        int i = n6;
        if (f4 - Float(n6) > 0.0f)
            i++;
        if (self->work[int(currentUnit11)].hitStatus & 1024 && f4 >= 100.0f)
        {
            uint32_t dunStatus = w.dunStatus.address;
            if (int16_t(*Pointer<uint16_t>(tagKind * 2 + dunStatus + 18)) > 0)
            {
                Float f5 = 0.01f * f4;
                fptosi(f5);
                CUserStatus_AddNowLife(dunStatus, tagKind, int16_t(fptosi(f5)), 255.0f);
            }
        }
        int currentUnit12 = self->currentUnit;
        if (self->work[currentUnit12].hitStatus & 4096 && self->slots[currentUnit12].half040 != 2 && 100.0f * Float(rand()) / 2.1474836e+09f < 1.0f)
            i = self->slots[self->currentUnit].life;
        if (i > 0 && (!tagKind || tagKind == 2 || tagKind == 4) && int(kind.address) >= 0 && int(kind.address) < 5)
            SndSePlay(int(AddressOf(kind, attach[1].vsValues[8]).address), -1, 0);
        btActStatus().wordA8 = tagKind;
        int currentUnit13 = self->currentUnit;
        int life = self->slots[currentUnit13].life;
        int hitDmgVol = portSite(0x1dc3f4, {{2, life}, {20, i}}, 20);
        self->slots[currentUnit13].life = life - hitDmgVol;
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
        if (!flag)
        {
            self->slots[self->currentUnit].flashR = 255.0f;
            self->slots[self->currentUnit].flashG = 0.0f;
            self->slots[self->currentUnit].flashB = 0.0f;
            self->slots[self->currentUnit].pallet = 1;
            self->slots[self->currentUnit].pulseStep = 0.08f;
            self->slots[self->currentUnit].pulse = 0.0f;
            int currentUnit15 = self->currentUnit;
            int n7 = currentUnit15 * 9;
            HitValueEntry(w.dunHitValues, self.address + n7 * 144 + n2 + 0x55250, hitDmgVol, 0, 0);
            SndSePlay(160, -1, 0);
        }
        else
        {
            int currentUnit15 = self->currentUnit;
            int n7 = currentUnit15 * 9;
            HitValueEntry(w.dunHitValues, self.address + n7 * 144 + n2 + 0x55250, 0, -1, 0);
            self->slots[self->currentUnit].flashR = 255.0f;
            self->slots[self->currentUnit].flashG = 255.0f;
            self->slots[self->currentUnit].flashB = 255.0f;
            self->slots[self->currentUnit].pallet = 1;
            self->slots[self->currentUnit].pulseStep = 0.08f;
            self->slots[self->currentUnit].pulse = 0.0f;
            SndSePlay(159, -1, 0);
        }
        Pointer<CCollisionData> dunCollision4 = w.dunCollision;
        if (dunCollision4->entries[entry].targetMask != 3)
            dunCollision4->used[entry] = 0;
        if (n == 2)
            return 2;
        return n;
    }

    // int CRandomItem::CheckPosition(): whether a random item's place is free.
    DC_FUNCTION(0x1d6fa0, "CheckPosition__11CRandomItemFv", int, CRandomItem_CheckPosition, (Pointer<CRandomItem> self))
    {
        Frame<0xd0> frame;
        Pointer<FVector> vector2(frame + 0xc0);
        World &w = world();
        int hitDmgVol = 0;
        sceVu0CopyVector(vector2, AddressOf(CharaMain, posX));
        for (int getError = 0; turn(getError < 32); getError++)
        {
            if (self->kinds[getError] != -1 && self->states[getError] == 1)
            {
                Pointer<FVector> vector = AddressOf(self, places[getError]);
                self->dists[getError] = DistVector2(vector, vector2);
                if (self->getErrors[getError] > 0 && self->dists[getError] >= 8.5f)
                    self->getErrors[getError] = 0;
                if (!self->getErrors[getError] && self->dists[getError] <= 5.0f)
                {
                    if (self->amounts[getError] == -1)
                    {
                        int itemNos = self->itemNos[getError];
                        if (itemNos != -1)
                        {
                            int itemGet = CDngStatusData_CheckItemGet(w.dunStatus, itemNos);
                            if (itemGet)
                            {
                                self->getErrors[getError] = itemGet;
                                goto L1;
                            }
                            self->pendingItems[getError] = self->itemNos[getError];
                            self->kinds[getError] = -1;
                            goto L1;
                        }
                    }
                    self->states[getError] = 2;
                    if (self->itemNos[getError] == 0xffffffff)
                        SndSePlay(223, -1, 0);
                    hitDmgVol += self->amounts[getError];
                    self->places[getError].y += 5.0f;
                    HitValueEntry(w.dunHitValues, vector, hitDmgVol, 1, 0);
                    self->places[getError].y -= 5.0f;
                }
            }
        L1:
            ;
        }
        return hitDmgVol;
    }

    // void CMonstorUnit::CheckViewLevel(): the monsters' view levels by their distance.
    DC_FUNCTION(0x1d99a0, "CheckViewLevel__12CMonstorUnitFv", void, CMonstorUnit_CheckViewLevel, (Pointer<CMonstorUnit> self))
    {
        Frame<0x100> frame;
        Pointer<CheckViewLevelFrame> checkViewLevelFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> out(frame + 0x70);
        World &w = world();
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        int i = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
            checkViewLevelFrame->inView[i2] = -1;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            checkViewLevelFrame->levels[slot] = -1;
            self->slots[slot].woken = 0;
            if (self->slots[slot].state != -1 && self->slots[slot].mimicState)
            {
                self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), out);
                out->w = 1.0f;
                vector->w = 1.0f;
                Float distVector = DistVector2(vector, out);
                self->slots[slot].viewDistance = distVector;
                if (self->slots[slot].state == 1 && distVector < self->slots[slot].clipLevel)
                    self->slots[slot].state = 2;
                if (self->slots[slot].state == 2 && distVector > 10.0f + self->slots[slot].clipLevel)
                    self->slots[slot].state = 1;
                if (self->slots[slot].life <= 0)
                    self->slots[slot].state = 2;
                if (self->slots[slot].state == 2)
                {
                    checkViewLevelFrame->inView[i] = slot;
                    i++;
                }
            }
        }
        int level = 0;
        if (i < 5)
            return;
        if (w.dunStatus->floor + 1 == maxFloorTbl_2[w.dunNumber])
            return;
        for (int i2 = 0; turn(i2 < i); i2++)
        {
            int n = -1;
            Float f = 3200.0f;
            for (int i3 = 0; turn(i3 < i); i3++)
            {
                int inView = checkViewLevelFrame->inView[i3];
                if (inView != -1)
                {
                    Float viewDistance = self->slots[inView].viewDistance;
                    if (f > viewDistance)
                    {
                        f = viewDistance;
                        n = i3;
                    }
                }
            }
            if (n != -1)
            {
                checkViewLevelFrame->levels[level] = checkViewLevelFrame->inView[n];
                checkViewLevelFrame->inView[n] = -1;
                level++;
            }
        }
        for (int level2 = 4; turn(level2 < i); level2++)
        {
            int levels = checkViewLevelFrame->levels[level2];
            if (levels != -1 && self->slots[levels].state == 2 && self->slots[levels].life > 0 && self->slots[levels].half040 != 2)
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
        copyBytes(out, 0x27eb00, 16);
        for (int cashe = 0; turn(cashe < 16); cashe++)
        {
            int states = self->states[cashe];
            if (states && states != -1 && states != 3 && states == 2)
            {
                Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[cashe]);
                sceVu0CopyVector(pos, AddressOf(itemModelFrame, frame.posX));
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
    DC_FUNCTION(0x1e02b0, "SetupViewMonstor__12CMonstorUnitFiPfi", void, CMonstorUnit_SetupViewMonstor, (Pointer<CMonstorUnit> self, int baseModel, Pointer<FVector> vector, int half0F6))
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
        int currentUnit2 = self->currentUnit;
        BtSetEventScript(AddressOf(self, scripts[currentUnit2]), self->baseData[baseModel], self->allocs[currentUnit2]);
        int currentUnit3 = self->currentUnit;
        CObject_assign(AddressOf(self, units[currentUnit3]), AddressOf(self, baseModels[baseModel]));
        self->units[currentUnit3].charas[0].bodyRadius = self->baseModels[baseModel].charas[0].bodyRadius;
        self->units[currentUnit3].charas[0].shopTalkScale = self->baseModels[baseModel].charas[0].shopTalkScale;
        self->units[currentUnit3].charas[0].bodySizeC = self->baseModels[baseModel].charas[0].bodySizeC;
        self->units[currentUnit3].charas[0].rootFrame = self->baseModels[baseModel].charas[0].rootFrame;
        self->units[currentUnit3].charas[0].partFrame = self->baseModels[baseModel].charas[0].partFrame;
        Float texName1 = asFloat(self->baseModels[baseModel].charas[0].texName1);
        Float texName2 = asFloat(self->baseModels[baseModel].charas[0].texName2);
        Float texName3 = asFloat(self->baseModels[baseModel].charas[0].texName3);
        self->units[currentUnit3].charas[0].texName0 = self->baseModels[baseModel].charas[0].texName0;
        self->units[currentUnit3].charas[0].texName1 = texName1.bits;
        self->units[currentUnit3].charas[0].texName2 = texName2.bits;
        self->units[currentUnit3].charas[0].texName3 = texName3.bits;
        self->units[currentUnit3].charas[0].infoCopy = self->baseModels[baseModel].charas[0].infoCopy;
        self->units[currentUnit3].charas[0].infoSize = self->baseModels[baseModel].charas[0].infoSize;
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].texAnime), AddressOf(self, baseModels[baseModel].charas[0].texAnime), 496, 8);
        self->units[currentUnit3].charas[0].frameData = self->baseModels[baseModel].charas[0].frameData;
        self->units[currentUnit3].charas[0].shadowFrameData = self->baseModels[baseModel].charas[0].shadowFrameData;
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].gap2D4[12]), AddressOf(self, baseModels[baseModel].charas[0].gap2D4[12]), 128, 32);
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].gap35C[4]), AddressOf(self, baseModels[baseModel].charas[0].gap35C[4]), 128, 32);
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].motionKeyStart[0]), AddressOf(self, baseModels[baseModel].charas[0].motionKeyStart[0]), 32, 8);
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].motionKeyEnd[0]), AddressOf(self, baseModels[baseModel].charas[0].motionKeyEnd[0]), 32, 8);
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].gap420[0]), AddressOf(self, baseModels[baseModel].charas[0].gap420[0]), 1024, 8);
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].gap420[1024]), AddressOf(self, baseModels[baseModel].charas[0].gap420[1024]), 1024, 8);
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].motionTypes[0]), AddressOf(self, baseModels[baseModel].charas[0].motionTypes[0]), 32, 8);
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].shadowMotionTypes[0]), AddressOf(self, baseModels[baseModel].charas[0].shadowMotionTypes[0]), 32, 8);
        self->units[currentUnit3].charas[0].motionOverride = self->baseModels[baseModel].charas[0].motionOverride;
        self->units[currentUnit3].charas[0].motionFlags = self->baseModels[baseModel].charas[0].motionFlags;
        self->units[currentUnit3].charas[0].motionNo = self->baseModels[baseModel].charas[0].motionNo;
        self->units[currentUnit3].charas[0].wordC6C = self->baseModels[baseModel].charas[0].wordC6C;
        self->units[currentUnit3].charas[0].motionState = self->baseModels[baseModel].charas[0].motionState;
        self->units[currentUnit3].charas[0].cloths = self->baseModels[baseModel].charas[0].cloths;
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].clothSlots[0]), AddressOf(self, baseModels[baseModel].charas[0].clothSlots[0]), 32, 8);
        self->units[currentUnit3].charas[0].clothWind = self->baseModels[baseModel].charas[0].clothWind;
        self->units[currentUnit3].charas[0].lightDim = self->baseModels[baseModel].charas[0].lightDim;
        self->units[currentUnit3].charas[0].tintTarget = self->baseModels[baseModel].charas[0].tintTarget;
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].tintColors[0]), AddressOf(self, baseModels[baseModel].charas[0].tintColors[0]), 32, 8);
        Float tint = self->baseModels[baseModel].charas[0].tint[1];
        Float tint2 = self->baseModels[baseModel].charas[0].tint[2];
        Float tint3 = self->baseModels[baseModel].charas[0].tint[3];
        self->units[currentUnit3].charas[0].tint[0] = self->baseModels[baseModel].charas[0].tint[0];
        self->units[currentUnit3].charas[0].tint[1] = tint;
        self->units[currentUnit3].charas[0].tint[2] = tint2;
        self->units[currentUnit3].charas[0].tint[3] = tint3;
        Float ambientAddG = self->baseModels[baseModel].charas[0].ambientAddG;
        Float ambientAddB = self->baseModels[baseModel].charas[0].ambientAddB;
        Float ambientAlpha = self->baseModels[baseModel].charas[0].ambientAlpha;
        self->units[currentUnit3].charas[0].ambientAddR = self->baseModels[baseModel].charas[0].ambientAddR;
        self->units[currentUnit3].charas[0].ambientAddG = ambientAddG;
        self->units[currentUnit3].charas[0].ambientAddB = ambientAddB;
        self->units[currentUnit3].charas[0].ambientAlpha = ambientAlpha;
        Float wordCF4 = asFloat(self->baseModels[baseModel].charas[0].wordCF4);
        Float wordCF8 = asFloat(self->baseModels[baseModel].charas[0].wordCF8);
        Float lightScaleMin = self->baseModels[baseModel].charas[0].lightScaleMin;
        self->units[currentUnit3].charas[0].lightScale = self->baseModels[baseModel].charas[0].lightScale;
        self->units[currentUnit3].charas[0].wordCF4 = wordCF4.bits;
        self->units[currentUnit3].charas[0].wordCF8 = wordCF8.bits;
        self->units[currentUnit3].charas[0].lightScaleMin = lightScaleMin;
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].pointLights[0]), AddressOf(self, baseModels[baseModel].charas[0].pointLights[0]), 96, 8);
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].footSounds[0]), AddressOf(self, baseModels[baseModel].charas[0].footSounds[0]), 120, 8);
        self->units[currentUnit3].charas[0].footSoundId = self->baseModels[baseModel].charas[0].footSoundId;
        self->units[currentUnit3].charas[0].footSoundOn = self->baseModels[baseModel].charas[0].footSoundOn;
        self->units[currentUnit3].charas[0].footSoundWait = self->baseModels[baseModel].charas[0].footSoundWait;
        self->units[currentUnit3].charas[0].eventsOn = self->baseModels[baseModel].charas[0].eventsOn;
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].events[0]), AddressOf(self, baseModels[baseModel].charas[0].events[0]), 640, 8);
        copyBlock(AddressOf(self, units[currentUnit3].charas[0].slots1068[0]), AddressOf(self, baseModels[baseModel].charas[0].slots1068[0]), 320, 8);
        int currentUnit4 = self->currentUnit;
        self->units[currentUnit4].charas[0].motionTypes[0] = AddressOf(self, units[currentUnit4].charas[0].gap2D4[12]).as<MotionSlot>();
        int currentUnit5 = self->currentUnit;
        self->units[currentUnit5].charas[0].vtable->setPositionPtr(AddressOf(self, units[currentUnit5]), vector);
        int currentUnit6 = self->currentUnit;
        self->units[currentUnit6].charas[0].vtable->setRotationXyz(AddressOf(self, units[currentUnit6]), 0.0f, 0.0f, 0.0f);
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        if (dunStatus->dungeon == 3 && dunStatus->floor == 17 && self->currentUnit == 1)
            InitBee(self->units[1].charas[0].rootFrame, 15);
        self->slots[self->currentUnit].partCount = 0;
        for (int partName = 0; turn(partName < 3); partName++)
        {
            if (self->params[baseModel].partNames[partName].name[0])
            {
                int currentUnit7 = self->currentUnit;
                CObject_assign(AddressOf(self, units[currentUnit7].charas[partName + 1]), AddressOf(self, baseModels[baseModel].charas[partName + 1]));
                self->units[currentUnit7].charas[partName + 1].bodyRadius = self->baseModels[baseModel].charas[partName + 1].bodyRadius;
                self->units[currentUnit7].charas[partName + 1].shopTalkScale = self->baseModels[baseModel].charas[partName + 1].shopTalkScale;
                self->units[currentUnit7].charas[partName + 1].bodySizeC = self->baseModels[baseModel].charas[partName + 1].bodySizeC;
                self->units[currentUnit7].charas[partName + 1].rootFrame = self->baseModels[baseModel].charas[partName + 1].rootFrame;
                self->units[currentUnit7].charas[partName + 1].partFrame = self->baseModels[baseModel].charas[partName + 1].partFrame;
                self->units[currentUnit7].charas[partName + 1].texName0 = self->baseModels[baseModel].charas[partName + 1].texName0;
                self->units[currentUnit7].charas[partName + 1].texName1 = self->baseModels[baseModel].charas[partName + 1].texName1;
                self->units[currentUnit7].charas[partName + 1].texName2 = self->baseModels[baseModel].charas[partName + 1].texName2;
                self->units[currentUnit7].charas[partName + 1].texName3 = self->baseModels[baseModel].charas[partName + 1].texName3;
                self->units[currentUnit7].charas[partName + 1].infoCopy = self->baseModels[baseModel].charas[partName + 1].infoCopy;
                self->units[currentUnit7].charas[partName + 1].infoSize = self->baseModels[baseModel].charas[partName + 1].infoSize;
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].texAnime), AddressOf(self, baseModels[baseModel].charas[partName + 1].texAnime), 496, 8);
                self->units[currentUnit7].charas[partName + 1].frameData = self->baseModels[baseModel].charas[partName + 1].frameData;
                self->units[currentUnit7].charas[partName + 1].shadowFrameData = self->baseModels[baseModel].charas[partName + 1].shadowFrameData;
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].gap2D4[12]), AddressOf(self, baseModels[baseModel].charas[partName + 1].gap2D4[12]), 128, 32);
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].gap35C[4]), AddressOf(self, baseModels[baseModel].charas[partName + 1].gap35C[4]), 128, 32);
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].motionKeyStart[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].motionKeyStart[0]), 32, 8);
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].motionKeyEnd[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].motionKeyEnd[0]), 32, 8);
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].gap420[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].gap420[0]), 1024, 8);
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].gap420[1024]), AddressOf(self, baseModels[baseModel].charas[partName + 1].gap420[1024]), 1024, 8);
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].motionTypes[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].motionTypes[0]), 32, 8);
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].shadowMotionTypes[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].shadowMotionTypes[0]), 32, 8);
                self->units[currentUnit7].charas[partName + 1].motionOverride = self->baseModels[baseModel].charas[partName + 1].motionOverride;
                self->units[currentUnit7].charas[partName + 1].motionFlags = self->baseModels[baseModel].charas[partName + 1].motionFlags;
                self->units[currentUnit7].charas[partName + 1].motionNo = self->baseModels[baseModel].charas[partName + 1].motionNo;
                self->units[currentUnit7].charas[partName + 1].wordC6C = self->baseModels[baseModel].charas[partName + 1].wordC6C;
                self->units[currentUnit7].charas[partName + 1].motionState = self->baseModels[baseModel].charas[partName + 1].motionState;
                self->units[currentUnit7].charas[partName + 1].cloths = self->baseModels[baseModel].charas[partName + 1].cloths;
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].clothSlots[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].clothSlots[0]), 32, 8);
                self->units[currentUnit7].charas[partName + 1].clothWind = self->baseModels[baseModel].charas[partName + 1].clothWind;
                self->units[currentUnit7].charas[partName + 1].lightDim = self->baseModels[baseModel].charas[partName + 1].lightDim;
                self->units[currentUnit7].charas[partName + 1].tintTarget = self->baseModels[baseModel].charas[partName + 1].tintTarget;
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].tintColors[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].tintColors[0]), 32, 8);
                Float tint4 = self->baseModels[baseModel].charas[partName + 1].tint[1];
                Float tint5 = self->baseModels[baseModel].charas[partName + 1].tint[2];
                Float tint6 = self->baseModels[baseModel].charas[partName + 1].tint[3];
                self->units[currentUnit7].charas[partName + 1].tint[0] = self->baseModels[baseModel].charas[partName + 1].tint[0];
                self->units[currentUnit7].charas[partName + 1].tint[1] = tint4;
                self->units[currentUnit7].charas[partName + 1].tint[2] = tint5;
                self->units[currentUnit7].charas[partName + 1].tint[3] = tint6;
                self->units[currentUnit7].charas[partName + 1].ambientAddR = self->baseModels[baseModel].charas[partName + 1].ambientAddR;
                self->units[currentUnit7].charas[partName + 1].ambientAddG = self->baseModels[baseModel].charas[partName + 1].ambientAddG;
                self->units[currentUnit7].charas[partName + 1].ambientAddB = self->baseModels[baseModel].charas[partName + 1].ambientAddB;
                self->units[currentUnit7].charas[partName + 1].ambientAlpha = self->baseModels[baseModel].charas[partName + 1].ambientAlpha;
                self->units[currentUnit7].charas[partName + 1].lightScale = self->baseModels[baseModel].charas[partName + 1].lightScale;
                self->units[currentUnit7].charas[partName + 1].wordCF4 = self->baseModels[baseModel].charas[partName + 1].wordCF4;
                self->units[currentUnit7].charas[partName + 1].wordCF8 = self->baseModels[baseModel].charas[partName + 1].wordCF8;
                self->units[currentUnit7].charas[partName + 1].lightScaleMin = self->baseModels[baseModel].charas[partName + 1].lightScaleMin;
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].pointLights[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].pointLights[0]), 96, 8);
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].footSounds[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].footSounds[0]), 120, 8);
                self->units[currentUnit7].charas[partName + 1].footSoundId = self->baseModels[baseModel].charas[partName + 1].footSoundId;
                self->units[currentUnit7].charas[partName + 1].footSoundOn = self->baseModels[baseModel].charas[partName + 1].footSoundOn;
                self->units[currentUnit7].charas[partName + 1].footSoundWait = self->baseModels[baseModel].charas[partName + 1].footSoundWait;
                self->units[currentUnit7].charas[partName + 1].eventsOn = self->baseModels[baseModel].charas[partName + 1].eventsOn;
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].events[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].events[0]), 640, 8);
                copyBlock(AddressOf(self, units[currentUnit7].charas[partName + 1].slots1068[0]), AddressOf(self, baseModels[baseModel].charas[partName + 1].slots1068[0]), 320, 8);
                int currentUnit8 = self->currentUnit;
                self->units[currentUnit8].charas[partName + 1].motionTypes[0] = AddressOf(self, units[currentUnit8].charas[partName + 1].gap2D4[12]).as<MotionSlot>();
                int currentUnit9 = self->currentUnit;
                CFrame_SetParent(self->units[currentUnit9].charas[partName + 1].rootFrame, self->units[currentUnit9].charas[0].rootFrame);
                int currentUnit10 = self->currentUnit;
                self->slots[currentUnit10].partCount++;
            }
        }
        self->slots[self->currentUnit].state = 1;
        self->slots[self->currentUnit].baseModel = baseModel;
        self->slots[self->currentUnit].maxLife = self->params[baseModel].life;
        self->slots[self->currentUnit].life = self->params[baseModel].life;
        self->slots[self->currentUnit].half028 = uint16_t(self->params[baseModel].half054);
        for (int i = 0; turn(i < 5); i++)
            self->slots[self->currentUnit].halves02A[i] = uint16_t(self->params[baseModel].halves056[i]);
        self->slots[self->currentUnit].half090 = uint16_t(self->params[baseModel].half064);
        self->slots[self->currentUnit].half092 = uint16_t(self->params[baseModel].half066);
        self->slots[self->currentUnit].dropAmount = self->params[baseModel].dropAmount;
        self->slots[self->currentUnit].dropChance = self->params[baseModel].dropChance;
        self->slots[self->currentUnit].half040 = uint16_t(self->params[baseModel].half078);
        self->slots[self->currentUnit].half042 = uint16_t(self->params[baseModel].half07C);
        self->slots[self->currentUnit].radius = self->params[baseModel].radius;
        self->slots[self->currentUnit].collisionWidth = self->params[baseModel].radius;
        self->slots[self->currentUnit].shot = uint16_t(self->params[baseModel].shot);
        self->slots[self->currentUnit].shot2 = uint16_t(self->params[baseModel].shot2);
        self->slots[self->currentUnit].points = self->params[baseModel].points;
        self->slots[self->currentUnit].stealItem = uint16_t(self->params[baseModel].stealItem);
        self->slots[self->currentUnit].half0DA = uint16_t(self->params[baseModel].half082);
        self->slots[self->currentUnit].half0DC = uint16_t(self->params[baseModel].half084);
        self->slots[self->currentUnit].statusChance = uint16_t(self->params[baseModel].half086);
        self->slots[self->currentUnit].item0E0 = uint16_t(self->params[baseModel].item088);
        self->slots[self->currentUnit].half0F6 = half0F6;
        self->slots[self->currentUnit].pushScale = self->params[baseModel].pushScale;
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 6); i2++)
                self->work[self->currentUnit].charRate[i2 + i * 6] = self->params[baseModel].halves08A[i2];
        }
        if (self->params[baseModel].half054 == 8)
        {
            self->slots[self->currentUnit].mimicState = 0;
            int half078 = self->params[baseModel].half078;
            if (half078 != 4)
            {
                if (half078 == 3)
                    CDungeonMap_SetMimicEvent(w.nowDngMap, vector->x, vector->y, vector->z, self->currentUnit, 1);
            }
            else
                CDungeonMap_SetMimicEvent(w.nowDngMap, vector->x, vector->y, vector->z, self->currentUnit, 0);
        }
        else
            self->slots[self->currentUnit].mimicState = -1;
        for (int i = 0; turn(i < 3); i++)
            self->guards[self->currentUnit].used[i] = 0;
        int currentUnit7 = self->currentUnit;
        if (CRunScript_check_program(AddressOf(self, scripts[currentUnit7]), 1))
        {
            int currentUnit8 = self->currentUnit;
            CRunScript_run(AddressOf(self, scripts[currentUnit8]), 1);
        }
        self->word50[self->currentUnit] = 0;
        self->liveCount++;
    }

    // int CMonstorUnit::MoveCheck(float *, float *, int): a move checked against the monsters (the player's, by the
    // cheats' hook too).
    DC_FUNCTION(0x1dc820, "MoveCheck__12CMonstorUnitFPfPfi", void, CMonstorUnit_MoveCheck, (Pointer<CMonstorUnit> self, Pointer<Float> a1, Pointer<FVector> vector, int dunTarget))
    {
        Frame<0x150> frame;
        Pointer<UnitMoveCheckFrame> unitMoveCheckFrame(frame + 0x0);
        Pointer<FVector> vector3(frame + 0xb0);
        Pointer<FVector> out(frame + 0xc0);
        Pointer<FVector> out2(frame + 0xd0);
        Pointer<FVector> vector4(frame + 0xe0);
        Pointer<FVector> direction(frame + 0xf0);
        Pointer<FVector> direction2(frame + 0x100);
        Pointer<FVector> vector5(frame + 0x110);
        Pointer<FVector> vector6(frame + 0x120);
        sceVu0CopyVector(vector3, a1);
        vector4->x = vector3->x + vector->x;
        vector4->y = vector3->y + vector->y;
        vector4->z = vector3->z + vector->z;
        vector->w = 1.0f;
        sceVu0Normalize(direction2, vector);
        direction2->y = 1.0f;
        sceVu0CopyVector(vector5, vector4);
        sceVu0CopyVector(vector6, vector4);
        uint64_t heights45 = unitCharaHitHeights().heights45;
        copyBytes(AddressOf(unitMoveCheckFrame, heights[0]), 0x27eb70, 16);
        *AddressOf(unitMoveCheckFrame, heights[4]).as<uint64_t>() = heights45;
        vector5->y += unitMoveCheckFrame->heights[world().dunStatus->chara];
        vector6->y = 1.0f;
        Float y = vector5->y;
        Float y2 = vector4->y;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            if (self->slots[slot].state == 2 && self->slots[slot].mimicState)
            {
                if (!self->movCols[slot].count)
                {
                    self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), out);
                    self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), out2);
                    out2->y = 1.0f;
                    if (dunTarget)
                    {
                        out->y = 1.0f;
                        y2 = 1.0f;
                    }
                    Float distVector = DistVector2(out2, vector6);
                    Float radius = self->slots[slot].radius;
                    if (distVector < 6.0f + radius)
                    {
                        int flag = 1;
                        Float y3 = out->y;
                        Float f = y3 + 2.0f * radius;
                        if (f >= y && y3 < y)
                            flag = 0;
                        if (f >= y2 && y3 < y2)
                            flag = 0;
                        if (f <= y && y3 > y2)
                            flag = 0;
                        if ((f >= y && y3 < y2) || !flag)
                        {
                            direction->x = out->x - vector3->x;
                            direction->z = out->z - vector3->z;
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
                    for (int radiu = 0; turn(radiu < self->movCols[slot].count); radiu++)
                    {
                        Pointer<FVector> vector2 = AddressOf(self, movCols[slot].pos[radiu]);
                        sceVu0CopyVector(out, vector2);
                        sceVu0CopyVector(out2, vector2);
                        out2->y = 1.0f;
                        Float distVector = DistVector2(out2, vector6);
                        if (distVector <= 6.0f + self->movCols[slot].radius[radiu])
                        {
                            if (dunTarget)
                            {
                                out->y = 1.0f;
                                y2 = 1.0f;
                            }
                            int flag = 1;
                            Float y3 = out->y;
                            Float radius = self->movCols[slot].radius[radiu];
                            Float f = y3 - radius;
                            Float f2 = y3 + radius;
                            if (f > y && f2 < y)
                                flag = 0;
                            if (f > y2 && f2 < y2)
                                flag = 0;
                            if (f < y && f2 > y2)
                                flag = 0;
                            if ((f > y && f2 < y2) || !flag)
                            {
                                direction->x = out->x - vector3->x;
                                direction->z = out->z - vector3->z;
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
        Pointer<FVector> color2(frame + 0x80);
        copyBytes(local, 0x291800, 16);
        MGGetAmbient(color2);
        CTextureManager_ReloadTexture(TexManager, 0, 42);
        for (int unit = 0; turn(unit < 16); unit++)
        {
            if (self->slots[unit].state == 2 && self->slots[unit].mimicState)
            {
                self->currentUnit = unit;
                CCharacter_TextureAnime(AddressOf(self, units[unit]), 42);
                CMonstorUnit_PalletSet(self);
                if (self->stepHeld || self->slots[unit].timer08 > 0)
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
                MGSetAmbient(color2);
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
                Pointer<CFrame> lockOnTrg = self->slots[unit].lockOnTrg;
                if (lockOnTrg)
                    CFrame_GetWorldPosition(lockOnTrg, AddressOf(self, slots[unit].gap100[0]), local);
                for (int count2 = 0; turn(count2 < self->movCols[unit].count); count2++)
                {
                    Pointer<CFrame> frame2 = self->movCols[unit].frame[count2];
                    if (!frame2)
                        break;
                    CFrame_GetWorldPosition(frame2, AddressOf(self, movCols[unit].pos[count2]), local);
                }
            }
        }
    }

    // void CMonstorUnit::DrawMapSymbol(float *): the dungeon's monsters drawn on the minimap.
    DC_FUNCTION(0x1d7aa0, "DrawMapSymbol__12CMonstorUnitFPf", void, CMonstorUnit_DrawMapSymbol, (Pointer<CMonstorUnit> self, Pointer<Float> a1))
    {
        Frame<0x80> frame;
        Pointer<FVector> out(frame + 0x50);
        World &w = world();
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29cf00 /* "itempack" */, -1);
        int flag;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            int state = self->slots[slot].state;
            if (state != -1 && self->slots[slot].mimicState)
            {
                if (!w.equipMasuisyou && !w.debugStatus.setting0C)
                {
                    if (state == 2)
                        flag = 1;
                    else
                        flag = 0;
                }
                else
                    flag = 1;
                if (flag == 1)
                {
                    self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), out);
                    Float x = 0.1f * out->x;
                    fptosi(x);
                    Float z = 0.1f * out->z;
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
    DC_FUNCTION(0x1d49c0, "SetThrowModel__14CMainItemModelFiPfPf", void, CMainItemModel_SetThrowModel, (Pointer<CMainItemModel> self, int cashe, Pointer<Float> a2, Pointer<Float> a3))
    {
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        self->states[freeModelNo] = 2;
        sceVu0CopyVector(AddressOf(self, throwVecs[freeModelNo]), a3);
        Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[freeModelNo]);
        CFrame_SetPosition(itemModelFrame, a2);
        CFrame_SetRotation(itemModelFrame, 1.5707964f, 0.0f, 0.0f);
        self->throwTimers[freeModelNo] = 0;
        self->cashes[freeModelNo] = self->cashes[cashe];
        int cashes = self->cashes[cashe];
        self->cashRefs[cashes]++;
    }

    // CMainItemModel::Draw(): it calls CFrame::SearchFrame, CTextureManager::ReloadTexture, sceVu0CopyVector,
    // CFrame::GetRotation, CFrame::SetPosition, CFrame::SetRotation, CFrame::SetReference, MGDraw and others.
    DC_FUNCTION(0x1d4ad0, "Draw__14CMainItemModelFv", void, CMainItemModel_Draw, (Pointer<CMainItemModel> self))
    {
        Frame<0x80> frame;
        Pointer<FVector> position(frame + 0x60);
        Pointer<FVector> out(frame + 0x70);
        Pointer<CFrame> frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x29ce80 /* "item" */);
        for (int cashe = 0; turn(cashe < 16); cashe++)
        {
            switch (self->states[cashe])
            {
            case 1:
            {
                CTextureManager_ReloadTexture(TexManager, 0, self->cashes[cashe] + 56);
                Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[cashe]);
                sceVu0CopyVector(position, AddressOf(itemModelFrame, frame.posX));
                CFrame_GetRotation(itemModelFrame, out);
                CFrame_SetPosition(self->cashFrames[self->cashes[cashe]], position);
                CFrame_SetRotation(self->cashFrames[self->cashes[cashe]], out->x, out->y, out->z);
                CFrame_SetReference(self->cashFrames[self->cashes[cashe]], frame2);
                MGDraw(self->cashFrames[self->cashes[cashe]]);
                break;
            }
            case 2:
            {
                CTextureManager_ReloadTexture(TexManager, 0, self->cashes[cashe] + 56);
                Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[cashe]);
                sceVu0CopyVector(position, AddressOf(itemModelFrame, frame.posX));
                CFrame_GetRotation(itemModelFrame, out);
                CFrame_SetPosition(itemModelFrame, position);
                CFrame_SetPosition(self->cashFrames[self->cashes[cashe]], position);
                CFrame_SetRotation(self->cashFrames[self->cashes[cashe]], out->x, out->y, out->z);
                CFrame_DeleteReference(self->cashFrames[self->cashes[cashe]]);
                MGDraw(self->cashFrames[self->cashes[cashe]]);
                break;
            }
            case 3:
            {
                CTextureManager_ReloadTexture(TexManager, 0, self->cashes[cashe] + 56);
                CFrame_DeleteReference(self->cashFrames[self->cashes[cashe]]);
                Pointer<ItemModelFrame> itemModelFrame = AddressOf(self, frames[cashe]);
                sceVu0CopyVector(position, AddressOf(itemModelFrame, frame.posX));
                CFrame_GetRotation(itemModelFrame, out);
                CFrame_SetPosition(self->cashFrames[self->cashes[cashe]], position);
                CFrame_SetRotation(self->cashFrames[self->cashes[cashe]], out->x, out->y, out->z);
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
            Float phase2 = phase + 1.5707964f / self->duration;
            self->phase = phase2;
            Float sinf2 = sinf(phase2);
            self->alpha = 160.0f * sinf2;
            self->size = self->baseSize + self->sizeGrowth * sinf2;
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
    DC_FUNCTION(0x1d65c0, "InitSet__13CWeaponEffectFP6CFramePcPc", void, CWeaponEffect_InitSet, (Pointer<CWeaponEffect> self, Pointer<CFrame> frame2, Pointer<char> a2, Pointer<char> a3))
    {
        self->frameB = nullptr;
        self->frameA = nullptr;
        if (!frame2)
            return;
        self->frameA = CFrame_SearchFrame(frame2, a2);
        self->frameB = CFrame_SearchFrame(frame2, a3);
    }

    // CWeaponEffect::Set(int, float, float): it calls CFrame::GetWorldPosition.
    DC_FUNCTION(0x1d6640, "Set__13CWeaponEffectFiff", void, CWeaponEffect_Set, (Pointer<CWeaponEffect> self, int holdFrames, Float pairFade, Float fadeFall))
    {
        Frame<0x30> frame;
        Pointer<FVector> local(frame + 0x20);
        copyBytes(local, 0x27eb30, 16);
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
        copyBytes(local, 0x27eb40, 16);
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
        for (;;)
        {
            if (pairFade >= 32)
            {
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
                return;
            }
            loopTurned();
            if (!pairFade)
                pairFade2 = 31;
            else
                pairFade2 = pairFade - 1;
            if (self->pairLive[pairFade] && self->pairLive[pairFade2] && MGRotTransPers(intVector, AddressOf(self, pairs[pairFade2]), 0) && MGRotTransPers(intVector2, self.address + (((pairFade2 << 1) + 1) << 4) + 16, 0) && MGRotTransPers(intVector3, AddressOf(self, pairs[pairFade]), 0) && MGRotTransPers(intVector4, self.address + (((pairFade << 1) + 1) << 4) + 16, 0))
            {
                self->color0Alpha = fptoui(self->pairFades[pairFade2]);
                self->color1Alpha = fptoui(self->pairFades[pairFade2]);
                self->color2Alpha = fptoui(self->pairFades[pairFade]);
                self->color3Alpha = fptoui(self->pairFades[pairFade]);
                set3DColSprite(0, intVector, intVector3, intVector2, intVector4, AddressOf(self, gap510[0]), AddressOf(self, gap518[0]), AddressOf(self, gap514[0]), AddressOf(self, gap51C[0]));
            }
            pairFade++;
        }
    }

    // CRandomItem::Draw(): it calls sceVu0CopyVector, sinf, BtSet3DCellModel.
    DC_FUNCTION(0x1d6be0, "Draw__11CRandomItemFv", void, CRandomItem_Draw, (Pointer<CRandomItem> self))
    {
        Frame<0x50> frame;
        Pointer<FVector> out(frame + 0x40);
        int x;
        int y;
        for (int amount = 0; turn(amount < 32); amount++)
        {
            if (self->kinds[amount] != -1 && self->dists[amount] <= 200.0f)
            {
                sceVu0CopyVector(out, AddressOf(self, places[amount]));
                Float f = 8.0f * sinf(self->phases[amount]);
                out->y += f;
                if (self->amounts[amount] != -1)
                {
                    x = 64;
                    y = 0;
                }
                else
                {
                    int itemNos = self->itemNos[amount];
                    int n = itemNos - 195;
                    if (uint32_t(n) < 12)
                    {
                        jumpTable();
                        switch (n)
                        {
                        case 1:
                            x = 64;
                            y = 64;
                            goto L1;
                        case 2:
                        case 4:
                        case 5:
                            break;
                        case 3:
                            x = 0;
                            y = 64;
                            goto L1;
                        default:
                            x = 0;
                            y = 0;
                            goto L1;
                        }
                    }
                    x = 64;
                    y = 192;
                L1:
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
                BtSet3DCellModel(out, self->freeMapTexture, 3.5f, x, y, 64, 64, 128);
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
            int getErrors = self->getErrors[getError];
            if (getErrors > 0 && getErrors < 3)
            {
                self->getErrors[getError] = 3;
                return 1;
            }
        }
        return 0;
    }

    // CRandomItem::Set(float *, int, int, int): it calls CRandomItem::CheckID, sceVu0CopyVector.
    DC_FUNCTION(0x1d71f0, "Set__11CRandomItemFPfiii", void, CRandomItem_Set, (Pointer<CRandomItem> self, Pointer<Float> a1, int kinds, int amounts, int itemNos))
    {
        int iD = CRandomItem_CheckID(self);
        if (iD == -1)
            return;
        sceVu0CopyVector(AddressOf(self, places[iD]), a1);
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
        int kind = 0;
        for (;;)
        {
            if (kind >= 32)
            {
                self->phase = 0.0f;
                return -1;
            }
            loopTurned();
            if (self->kinds[kind] == -1)
                return kind;
            kind++;
        }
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
    DC_FUNCTION(0x1d7520, "Set__10CStealItemFPfi", void, CStealItem_Set, (Pointer<CStealItem> self, Pointer<Float> a1, int item))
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
        sceVu0CopyVector(AddressOf(self, pos[n]), a1);
        self->baseY[n] = a1[1];
        self->state[n] = 0;
        self->speed[n] = 0.5f;
        self->phase[n] = 0.0f;
        self->item[n] = item;
        self->spinAngle = 0.0f;
    }

    // CStealItem::Step(): it calls sceVu0CopyVector, sinf, sceVu0Normalize, sceVu0ScaleVectorXYZ, DistVector.
    DC_FUNCTION(0x1d7600, "Step__10CStealItemFv", void, CStealItem_Step, (Pointer<CStealItem> self))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> direction(frame + 0xb0);
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        vector->y = 15.0f;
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
                        Float f = 12.0f * sinf(self->phase[i]);
                        self->pos[i].y = self->baseY[i] + f;
                        self->phase[i] += 0.034906585f;
                        *direction = {vector->x - self->pos[i].x, vector->y - self->pos[i].y, vector->z - self->pos[i].z, 1.0f};
                        sceVu0Normalize(direction, direction);
                        sceVu0ScaleVectorXYZ(direction, direction, self->speed[i]);
                        self->pos[i].x += direction->x;
                        self->pos[i].y += direction->y;
                        self->pos[i].z += direction->z;
                        if (self->phase[i] >= 1.5707964f)
                            self->state[i] = 1;
                    }
                }
                else if (DistVector2(vector, AddressOf(self, pos[i])) <= 5.0f)
                    self->state[i] = 2;
                else
                {
                    self->speed[i] += 0.02f;
                    *direction = {vector->x - self->pos[i].x, vector->y - self->pos[i].y, vector->z - self->pos[i].z, 1.0f};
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
    DC_FUNCTION(0x1d7a40, "GetMonstorNum__12CMonstorUnitFv", int, CMonstorUnit_GetMonstorNum, (Pointer<CMonstorUnit> self))
    {
        int i = 0;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            if (self->slots[slot].state != -1)
                i++;
        }
        return i;
    }

    // CMonstorUnit::CheckEventFlag2(): a leaf (no calls).
    DC_FUNCTION(0x1d7f30, "CheckEventFlag2__12CMonstorUnitFv", int, CMonstorUnit_CheckEventFlag2, (Pointer<CMonstorUnit> self))
    {
        for (int slot = 0; turn(slot < 16); slot++)
        {
            if (self->slots[slot].state == 2 && self->slots[slot].half0F8)
            {
                self->slots[slot].half0F8 = 0;
                return self->slots[slot].half0F6;
            }
        }
        return -1;
    }

    // CMonstorUnit::ArrangementPos(CDungeonMap *, int, int, int): it calls SearchiDoPutArea,
    // CDungeonMap::CheckTreasureBox, CDungeonMap::CheckAtra, CDungeonMap::CheckTrapCircle, DistVector, rand, fptosi,
    // CMonstorUnit::SetupViewMonstor and others.
    DC_FUNCTION(0x1d7fc0, "ArrangementPos__12CMonstorUnitFP11CDungeonMapiii", void, CMonstorUnit_ArrangementPos, (Pointer<CMonstorUnit> self, Pointer<DngMap> dngMap, int setting, int setting2, int a4))
    {
        Frame<0xf0> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> out(frame + 0xb0);
        Pointer<uint32_t> values(frame + 0xc0);
        for (int i = 0; turn(i < 10); i++)
            values[i] = 0;
        int i = 0;
        for (;;)
        {
            if (i >= setting)
            {
                CMonstorUnit_SetKey(self);
                return;
            }
            loopTurned();
            int flag = 0;
            int i2 = 0;
            while (turn(!flag))
            {
                i2++;
                if (i2 >= 65000)
                    flag = 1;
                SearchiDoPutArea(AddressOf(dngMap, cells[0]), 0, 0, 20, 20, vector);
                if (CDungeonMap_CheckTreasureBox(dngMap, vector, 20.0f) && CDungeonMap_CheckAtra(dngMap, vector, 20.0f) && !CDungeonMap_CheckTrapCircle(dngMap, vector, 20.0f).address)
                {
                    int flag2 = 0;
                    for (int slot = 0; turn(slot < 16); slot++)
                    {
                        if (self->slots[slot].state != -1)
                        {
                            self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), out);
                            if (DistVector2(out, vector) <= 25.0f)
                                flag2 = 1;
                        }
                    }
                    if (!flag2)
                    {
                        int i3 = 0;
                        for (int slot = 0; turn(slot < 16); slot++)
                        {
                            if (self->slots[slot].state != -1)
                            {
                                self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), out);
                                if (DistVector2(out, vector) <= 480.0f)
                                    i3++;
                            }
                        }
                        if (i3 < 3)
                        {
                            int param = setting2;
                            if (setting2 == -1)
                            {
                                int n = rand();
                                param = fptosi(Float(self->baseModelCount) * Float(n) / 2.1474836e+09f);
                                int half078 = self->params[param].half078;
                                if (half078 && half078 != 3)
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
            i++;
        }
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
        Pointer<FVector> color2(frame + 0x20);
        MGGetAmbient(color2);
        int currentUnit = self->currentUnit;
        if (self->slots[currentUnit].pallet > 0)
        {
            color2->x = self->slots[currentUnit].colorR;
            color2->y = self->slots[self->currentUnit].colorG;
            color2->z = self->slots[self->currentUnit].colorB;
        }
        color2->w = self->slots[self->currentUnit].alphaNow;
        int currentUnit2 = self->currentUnit;
        if (self->slots[currentUnit2].tintOn)
        {
            color2->x = self->slots[currentUnit2].tintR;
            color2->y = self->slots[self->currentUnit].tintG;
            color2->z = self->slots[self->currentUnit].tintB;
            self->slots[self->currentUnit].tintOn = 0;
        }
        MGSetAmbient(color2);
    }

    // CMonstorUnit::PalletStep(): it calls MGGetAmbient, sceVu0CopyVector.
    DC_FUNCTION(0x1d8570, "PalletStep__12CMonstorUnitFv", void, CMonstorUnit_PalletStep, (Pointer<CMonstorUnit> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> color2(frame + 0x20);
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
        MGGetAmbient(color2);
        int currentUnit4 = self->currentUnit;
        int n = currentUnit4 * 5;
        sceVu0CopyVector(self.address + n * 80 + 0x1e510, color2);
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
        Pointer<FVector> out(frame + 0x50);
        int currentUnit = self->currentUnit;
        self->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit]), out);
        int currentUnit2 = self->currentUnit;
        Float motionFrame = self->units[currentUnit2].charas[0].motionFrame;
        Float x = 50.0f;
        Float soundFar = 500.0f;
        if (self->slots[currentUnit2].half040 == 2)
        {
            x = 350.0f;
            soundFar = 1000.0f;
        }
        if (self->sounds[currentUnit2].loopFrom <= motionFrame && self->sounds[currentUnit2].loopTo > motionFrame)
        {
            SndSeSeqPlayStop(self->sounds[currentUnit2].loopSe, self->sounds[currentUnit2].loopLength, currentUnit2 << 1);
            SndGetVolPan(AddressOf(monstorSoundCheckFrame, volume), AddressOf(monstorSoundCheckFrame, pan), out, x, soundFar);
            int currentUnit3 = self->currentUnit;
            SndSetSeVolf(self->sounds[currentUnit3].loopSe, monstorSoundCheckFrame->volume, currentUnit3 << 1);
            int currentUnit4 = self->currentUnit;
            SndSetSePanf(self->sounds[currentUnit4].loopSe, monstorSoundCheckFrame->pan, currentUnit4 << 1);
        }
        for (int i = 0; turn(i < 16); i++)
        {
            int currentUnit3 = self->currentUnit;
            int frameWait2 = self->sounds[currentUnit3].frameWait[i];
            if (frameWait2 > 0)
                self->sounds[currentUnit3].frameWait[i] = frameWait2 - 1;
            else
            {
                int frameSe = self->sounds[currentUnit3].frameSe[i];
                if (frameSe != -1 && self->sounds[currentUnit3].frameFrom[i] <= motionFrame && self->sounds[currentUnit3].frameTo[i] > motionFrame)
                {
                    SndSePlay(frameSe, -1, 0);
                    SndGetVolPan(AddressOf(monstorSoundCheckFrame, volume2), AddressOf(monstorSoundCheckFrame, pan2), out, x, soundFar);
                    SndSetSeVolf(self->sounds[self->currentUnit].frameSe[i], monstorSoundCheckFrame->volume2, 0);
                    SndSetSePanf(self->sounds[self->currentUnit].frameSe[i], monstorSoundCheckFrame->pan2, 0);
                    self->sounds[self->currentUnit].frameWait[i] = 10;
                }
            }
        }
    }

    // set3DCellModel(float *, char *, float, int, int, int, int): it calls CTextureManager::GetTexture,
    // MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1d92f0, "set3DCellModel__FPfPcfiiii", void, set3DCellModel, (Pointer<Float> pos, Pointer<char> name, Float a2, int x, int y, int w, int h))
    {
        Frame<0xd0> frame;
        Pointer<IntVector> intVector(frame + 0x80);
        Pointer<IntVector> intVector2(frame + 0x90);
        Pointer<IntVector> intVector3(frame + 0xa0);
        Pointer<IntVector> intVector4(frame + 0xb0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        pos[3] = 1.0f;
        if (MGRotTransPers3DSprite(intVector, intVector4, pos, a2, a2 / 2.0f, 0) != 1)
            return;
        *intVector2 = {intVector4->x, intVector->y, intVector->z};
        *intVector3 = {intVector->x, intVector4->y, intVector4->z};
        set3DSprite2(0, texture, Rect(x, y, w, h), intVector, intVector2, intVector3, intVector4, 128);
    }

    // InitBee(CFrame *, int): it calls CFrame::GetFrameNum, printf, rand, fptosi.
    DC_FUNCTION(0x1d9420, "InitBee__FP6CFramei", void, InitBee, (Pointer<CFrame> frame2, int a1))
    {
        int frameNum = CFrame_GetFrameNum(frame2);
        printf(0x29cf40 /* "bee num = %d\n" */, frameNum);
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
                printf(0x29cf50 /* "INIT BEE END!!\n" */);
                return;
            }
            loopTurned();
            *Pointer<uint16_t>(frame2.address + i * 624 + 176) = 0;
            i++;
        }
    }

    // DrawBee(CFrame *, int): it calls CFrame::GetFrameNum, MGSetGsZBUF, setAlphaFlag, CFrame::GetLWMatrix,
    // sceVu0InterVectorXYZ, fptosi, set3DCellModel, MGSetGsALPHA.
    DC_FUNCTION(0x1d9590, "DrawBee__FP6CFramei", void, DrawBee, (Pointer<CFrame> frame2, int a1))
    {
        Frame<0x130> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x90);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FMatrix> lWMatrix2(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0x100);
        Pointer<FVector> out(frame + 0x110);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x120);
        Pointer<uint8_t> gsZbufReg(frame + 0x120);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x128);
        int frameNum = CFrame_GetFrameNum(frame2);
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
            CFrame_GetLWMatrix(frame2.address + i2 * 624, lWMatrix);
            CFrame_GetLWMatrix(Pointer<CFrame>(frame2.address + i2 * 624)->parent, lWMatrix2);
            for (int i3 = 0; turn(i3 < a1); i3++)
            {
                sceVu0InterVectorXYZ(out, vector2, vector, 1.0f / Float(a1) * Float(i3));
                out->w = 1.0f;
                int n = fptosi(BeeTbl[i].frame);
                int y = BeeTbl[i].row << 6;
                int x = n << 6;
                set3DCellModel(out, 0x29cf60 /* "c15a03" */, 7.0f, x, y, x + 64, y + 64);
                Float frame3 = BeeTbl[i].frame + 0.2f;
                BeeTbl[i].frame = frame3;
                if (frame3 > 5.0f)
                    BeeTbl[i].frame = 0.0f;
                i++;
            }
            i2++;
        }
    }

    // CMonstorUnit::DrawShadowMonstor(): it calls CFrame::SetPosition, CFrame::SetRotation, MGDrawShadowFast.
    DC_FUNCTION(0x1d9800, "DrawShadowMonstor__12CMonstorUnitFv", void, CMonstorUnit_DrawShadowMonstor, (Pointer<CMonstorUnit> self))
    {
        Frame<0x90> frame;
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> xyz(frame + 0x70);
        Pointer<FVector> vector(frame + 0x80);
        copyBytes(vector, 0x291810, 16);
        for (int unit = 0; turn(unit < 16); unit++)
        {
            if (self->slots[unit].state == 2 && self->slots[unit].shadowOn && self->slots[unit].mimicState && self->units[unit].charas[0].partFrame)
            {
                self->units[unit].charas[0].vtable->shadowStep(AddressOf(self, units[unit]));
                self->units[unit].charas[0].vtable->getPositionPtr(AddressOf(self, units[unit]), out);
                self->units[unit].charas[0].vtable->getRotationPtr(AddressOf(self, units[unit]), xyz);
                CFrame_SetPosition(self->units[unit].charas[0].partFrame, out);
                CFrame_SetRotation(self->units[unit].charas[0].partFrame, 0.0f, xyz->y, 0.0f);
                out->y -= self->slots[unit].shadowLen;
                MGDrawShadowFast(self->units[unit].charas[0].partFrame, out, vector);
            }
        }
    }

    // CMonstorUnit::SelectAttachi(): it calls rand, fptosi.
    DC_FUNCTION(0x1d9d60, "SelectAttachi__12CMonstorUnitFv", int, CMonstorUnit_SelectAttachi, (Pointer<CMonstorUnit> self))
    {
        if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 71)
            return -1;
        int n = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
        int flag = 0;
        int n2 = 0;
        for (int i = 1; turn(i < 5); i++)
        {
            int currentUnit = self->currentUnit;
            if (self->slots[currentUnit].halves02A[n2] < self->slots[currentUnit].halves02A[i])
            {
                n2 = i;
                flag = 1;
            }
        }
        if (n < 30 && flag)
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
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> direction(frame + 0x70);
        Pointer<FVector> direction2(frame + 0x80);
        Pointer<FVector> direction3(frame + 0x90);
        Pointer<FVector> vector3(frame + 0xa0);
        Pointer<FVector> vector4(frame + 0xb0);
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        int currentUnit = self->currentUnit;
        self->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit]), out);
        int currentUnit2 = self->currentUnit;
        Float x = out->x;
        vector2->x = x + self->slots[currentUnit2].dirX * self->slots[currentUnit2].move;
        int currentUnit3 = self->currentUnit;
        vector2->y = out->y + self->slots[currentUnit3].dirY * self->slots[currentUnit3].move;
        int currentUnit4 = self->currentUnit;
        Float z = out->z;
        vector2->z = z + self->slots[currentUnit4].dirZ * self->slots[currentUnit4].move;
        *direction2 = {vector2->x - x, 0.0f, vector2->z - z, 1.0f};
        sceVu0Normalize(direction2, direction2);
        int currentUnit5 = self->currentUnit;
        int n = currentUnit5 * 5;
        sceVu0Normalize(direction, self.address + n * 80 + 0x1e430);
        sceVu0CopyVector(vector3, vector);
        sceVu0CopyVector(vector4, vector2);
        vector3->y = 1.0f;
        vector4->y = 1.0f;
        Float distVector = DistVector2(vector3, vector4);
        if (distVector > 6.0f + self->slots[self->currentUnit].radius)
            return;
        if (vector2->y >= 18.0f + vector->y)
            return;
        direction3->x = vector->x - out->x;
        direction3->z = vector->z - out->z;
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
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> out2(frame + 0x80);
        Pointer<FVector> direction(frame + 0x90);
        Pointer<FVector> direction2(frame + 0xa0);
        Pointer<FVector> direction3(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        int currentUnit = self->currentUnit;
        self->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(self, units[currentUnit]), out2);
        int currentUnit2 = self->currentUnit;
        Float x = out2->x;
        vector->x = x + self->slots[currentUnit2].dirX * self->slots[currentUnit2].move;
        int currentUnit3 = self->currentUnit;
        vector->y = out2->y + self->slots[currentUnit3].dirY * self->slots[currentUnit3].move;
        int currentUnit4 = self->currentUnit;
        Float z = out2->z;
        vector->z = z + self->slots[currentUnit4].dirZ * self->slots[currentUnit4].move;
        *direction2 = {vector->x - x, 0.0f, vector->z - z, 1.0f};
        sceVu0Normalize(direction2, direction2);
        int currentUnit5 = self->currentUnit;
        int n = currentUnit5 * 5;
        sceVu0Normalize(direction, self.address + n * 80 + 0x1e430);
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
                self->units[slot].charas[0].vtable->getPositionPtr(AddressOf(self, units[slot]), out);
                sceVu0CopyVector(vector2, out);
                vector2->y = 1.0f;
                Float distVector = DistVector2(vector2, vector3);
                Float collisionWidth = self->slots[slot].collisionWidth;
                if (distVector <= collisionWidth + self->slots[self->currentUnit].collisionWidth && vector->y < out->y + 2.0f * collisionWidth)
                {
                    direction3->x = out->x - out2->x;
                    direction3->z = out->z - out2->z;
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
        int slot = 0;
        for (;;)
        {
            if (slot >= 16)
            {
                self->uraDungeon = uraDungeon;
                self->liveCount = 0;
                return;
            }
            loopTurned();
            self->slots[slot].state = -1;
            self->slots[slot].timer08 = 0;
            self->slots[slot].timer0C = 0;
            self->slots[slot].bin2 = 0;
            self->slots[slot].timer14 = 0;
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
            self->slots[slot].half0F6 = -1;
            self->slots[slot].half0F8 = 0;
            self->slots[slot].alphaNow = 128.0f;
            self->slots[slot].alpha = 0.0f;
            self->slots[slot].alphaWait = 0;
            self->slots[slot].pallet = 0;
            self->slots[slot].gravity = 0;
            self->slots[slot].tintOn = 0;
            self->slots[slot].half0F4 = 0;
            self->slots[slot].woken = 0;
            self->slots[slot].partCount = 0;
            self->slots[slot].shadowOn = 1;
            self->slots[slot].shadowFlag = 1;
            self->slots[slot].vec170.x = 0.0f;
            self->slots[slot].vec170.y = 0.0f;
            self->slots[slot].vec170.z = 0.0f;
            self->slots[slot].vec170.w = 1.0f;
            self->slots[slot].push = 0.0f;
            self->slots[slot].pushDecel = 0.0f;
            self->slots[slot].pushScale = 1.0f;
            self->word50[slot] = 0;
            Pointer<CDataAlloc2> allocs = self->allocs[slot];
            if (allocs)
                allocs->used = 0;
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
            slot++;
        }
    }
}
