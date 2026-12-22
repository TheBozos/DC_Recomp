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
        Pointer<FVector> vector(frame + 0x40);
        World &w = world();
        for (int i = 0; turn(i < 16); i++)
        {
            if (Member(MonsterSlot, woken, uint32_t(i * 400 + self + 0x1e4b8)))
            {
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i * 13584 + 0x1fd70))->getPositionPtr, self + i * 13584 + 0x1fcd0, vector);
                vector->y += Member(MonsterModel, charas[0].shopTalkScale, uint32_t(i * 13584 + self + 0x1fd84));
                CFrame_SetPosition(w.dunLockOnFrame, vector);
                MGDraw(w.dunLockOnFrame);
            }
        }
    }

    // void CMonstorUnit::SetKey(): the monsters' keys (their AI's moves) set.
    DC_FUNCTION(0x1d7c80, "SetKey__12CMonstorUnitFv", void, CMonstorUnit_SetKey, (Pointer<MonsterSlot> self))
    {
        Frame<0x90> frame;
        Pointer<uint32_t> values(frame + 0x80);
        World &w = world();
        int i = 0;
        Float choice2 = asFloat(keyChoices().choice2);
        copyBytes(values, 0x2917f0, 8);
        values[2] = choice2.bits;
        if (Pointer<CMonstorUnit>(self.address)->uraDungeon)
            return;
        int dunNumber = w.dunNumber;
        if (dunNumber == 2 && w.dunStatus->floor == 16)
            return;
        int i2 = 1;
        if (dunNumber == 1)
            i2 = 3;
        if (Pointer<CMonstorUnit>(self.address)->liveCount < 2)
            return;
        int i3 = 0;
        int n;
        for (;;)
        {
            int rand2 = rand();
            int liveCount = Pointer<CMonstorUnit>(self.address)->liveCount;
            int fptosi2 = fptosi(Float(liveCount) * Float(rand2) / 2.1474836e+09f);
            if (fptosi2 < 0 || fptosi2 >= liveCount)
                fptosi2 = 0;
            if (Pointer<MonsterSlot>(fptosi2 * 400 + self.address + 0x1e3d0)->state != -1)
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
                        n = values[i];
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
                if (Member(MonsterSlot, dropItem2, fptosi2 * 400 + self.address + 0x1e470) == -1 && Member(MonsterSlot, half0DA, fptosi2 * 400 + self.address + 0x1e4aa))
                {
                    printf(0x29cf10 /* "check ---> %d\n" */, CDngStatusData_SearchItemIndexNo(w.dunStatus, n));
                    if (CDngStatusData_SearchItemIndexNo(w.dunStatus, n) < 0 && !CRandomItem_CheckItemNo(w.dunRandomItem, n))
                        Member(MonsterSlot, dropItem2, fptosi2 * 400 + self.address + 0x1e470) = n;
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
                    Member(MonsterSlot, half0DA, fptosi2 * 400 + self.address + 0x1e4aa) = 1;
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
        Pointer<char> text(frame + 0xa0);
        Pointer<FrameAttributes> frameAttributes(frame + 0xe0);
        Pointer<FileSize> fileSize(frame + 0x14c);
        World &w = world();
        CFrameAttr_construct(frameAttributes);
        frameAttributes->renderByte = 1;
        sprintf(text, 0x29cfc0 /* "dun/monstor/%s.chr" */, MonstorTable + a2, a3, a4);
        LoadFile(text, w.readBuffer, 0);
        wait_now_loading_vsync();
        CCharacter_InitializeTexAnime(AddressOf(self, baseModels[a1]), MonsterTexAnim, 320);
        callAt<void>(self->baseModels[a1].charas[0].vtable->loadPackData3, AddressOf(self, baseModels[a1]), w.readBuffer, 0x29cfd8 /* "info.cfg" */, a4, 42, a4, 1, 0);
        CFrame_SetAttr(self->baseModels[a1].charas[0].rootFrame, frameAttributes, 1, 64);
        SetFrameAttr(self->baseModels[a1].charas[0].rootFrame, 1);
        for (int i = 0; turn(i < 3); i++)
        {
            if (MonstorTable[a2].partNames[i].name[0])
            {
                sprintf(text, 0x29cfc0 /* "dun/monstor/%s.chr" */, AddressOf(MonstorTable + a2, gap000[(i + 1) * 16]));
                LoadFile(text, w.readBuffer, 0);
                wait_now_loading_vsync();
                callAt<void>(self->baseModels[a1].charas[i + 1].vtable->loadPackData, AddressOf(self, baseModels[a1].charas[i + 1]), w.readBuffer, 0x29cfd8 /* "info.cfg" */, a4, a4);
                CFrame_SetAttr(self->baseModels[a1].charas[i + 1].rootFrame, frameAttributes, 1, 64);
                SetFrameAttr(self->baseModels[a1].charas[i + 1].rootFrame, 1);
            }
        }
        sprintf(text, 0x29cff0 /* "dun/monstor/%s.stb" */, AddressOf(MonstorTable + a2, gap040[0]));
        LoadFile(text, w.readBuffer, fileSize);
        wait_now_loading_vsync();
        self->baseData[a1] = a4->base + (a4->used << 4);
        CDataAlloc2_1_Alloc(a4, (((fileSize->size >> 6) + 1) << 6) >> 4);
        memcpy(self->baseData[a1], w.readBuffer, fileSize->size);
        memcpy(AddressOf(self, params[a1]), MonstorTable + a2, 156);
        int n = 2;
        if (MonstorTable[a2].half078 == 2)
            n = 6;
        int shot = MonstorTable[a2].shot;
        if (shot != -1)
        {
            int eFFECT_PACK_Entry = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, BtEntryEffectTbl->effects[shot], w.readBuffer, a3, a4, n);
            if (eFFECT_PACK_Entry == -1)
                printf(0x29d010 /* "******* ShotEntry Error !!***********\n" */);
            else
                self->params[a1].shot = eFFECT_PACK_Entry;
        }
        int shot2 = MonstorTable[a2].shot2;
        if (shot2 != -1)
        {
            int eFFECT_PACK_Entry = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, BtEntryEffectTbl->effects[shot2], w.readBuffer, a3, a4, n);
            if (eFFECT_PACK_Entry == -1)
                printf(0x29d010 /* "******* ShotEntry Error !!***********\n" */);
            else
                self->params[a1].shot2 = eFFECT_PACK_Entry;
        }
        self->baseModelCount++;
        return 1;
    }
    DC_WAITS(0x1dfe90);

    // void CMonstorUnit::Step(int): the monsters' frame: their moves, attacks, deaths and drops. The ABS gain's
    // instruction (0x1DF2A0) stays the port's cheats' hook.
    DC_FUNCTION(0x1dd540, "Step__12CMonstorUnitFi", void, CMonstorUnit_Step, (Pointer<MonsterSlot> self, int a1))
    {
        Frame<0x180> frame;
        Pointer<FVector> vector(frame + 0x90);
        Pointer<FVector> vector2(frame + 0xa0);
        Pointer<FVector> vector3(frame + 0xb0);
        Pointer<BoxCorners> boxCorners(frame + 0xc0);
        Pointer<FVector> vector4(frame + 0xe0);
        Pointer<FVector> vector5(frame + 0xf0);
        Pointer<FVector> vector6(frame + 0x100);
        Pointer<FVector> vector7(frame + 0x110);
        Pointer<FVector> vector8(frame + 0x120);
        Pointer<FVector> vector9(frame + 0x130);
        Pointer<FVector> vector10(frame + 0x140);
        Pointer<FVector> vector11(frame + 0x150);
        Pointer<FVector> vector12(frame + 0x160);
        Pointer<FVector> vector13(frame + 0x170);
        World &w = world();
        int currentUnit, currentUnit2;
        Pointer<MonsterModel> monsterModel;
        CMonstorUnit_CheckViewLevel(self);
        if (a1)
        {
            Pointer<CMonstorUnit>(self.address)->stepHeld = 1;
            return;
        }
        if (Pointer<CMonstorUnit>(self.address)->stepHeld)
        {
            for (int i = 0; turn(i < 16); i++)
            {
                if (Pointer<MonsterSlot>(i * 400 + self.address + 0x1e3d0)->state == 2)
                {
                    Member(MonsterSlot, nextMotionFlags, i * 400 + self.address + 0x1e4be) &= -5;
                    if (Member(MonsterSlot, nextMotionFlags, i * 400 + self.address + 0x1e4be) == 2)
                    {
                        Member(MonsterModel, charas[0].motionNo, i * 13584 + self.address + 0x20938) = Member(MonsterSlot, nextMotion, i * 400 + self.address + 0x1e4bc);
                        Member(MonsterModel, charas[0].motionFlags, i * 13584 + self.address + 0x20934) = 2;
                        Member(MonsterModel, charas[0].motionOverride, i * 13584 + self.address + 0x20930) = -1.0f;
                        Float nextMotionOverride = Member(MonsterSlot, nextMotionOverride, i * 400 + self.address + 0x1e4c0);
                        if (nextMotionOverride >= 0.0f)
                            Member(MonsterModel, charas[0].motionOverride, i * 13584 + self.address + 0x20930) = nextMotionOverride;
                        for (int i2 = 0; turn(i2 < Member(MonsterSlot, partCount, i * 400 + self.address + 0x1e484)); i2++)
                        {
                            Member(CCharacter, motionNo, i2 * 4528 + (i * 13584 + self.address) + 0x21ae8) = Member(MonsterSlot, nextMotion, i * 400 + self.address + 0x1e4bc);
                            Member(CCharacter, motionFlags, i2 * 4528 + (i * 13584 + self.address) + 0x21ae4) = 2;
                            Member(CCharacter, motionOverride, i2 * 4528 + (i * 13584 + self.address) + 0x21ae0) = -1.0f;
                            Float nextMotionOverride2 = Member(MonsterSlot, nextMotionOverride, i * 400 + self.address + 0x1e4c0);
                            if (nextMotionOverride2 >= 0.0f)
                                Member(CCharacter, motionOverride, i2 * 4528 + (i * 13584 + self.address) + 0x21ae0) = nextMotionOverride2;
                        }
                    }
                    else
                    {
                        Member(MonsterModel, charas[0].motionNo, i * 13584 + self.address + 0x20938) = Member(MonsterSlot, nextMotion, i * 400 + self.address + 0x1e4bc);
                        Member(MonsterModel, charas[0].motionFlags, i * 13584 + self.address + 0x20934) = 0;
                        Member(MonsterModel, charas[0].motionOverride, i * 13584 + self.address + 0x20930) = -1.0f;
                        Float nextMotionOverride = Member(MonsterSlot, nextMotionOverride, i * 400 + self.address + 0x1e4c0);
                        if (nextMotionOverride >= 0.0f)
                            Member(MonsterModel, charas[0].motionOverride, i * 13584 + self.address + 0x20930) = nextMotionOverride;
                        for (int i2 = 0; turn(i2 < Member(MonsterSlot, partCount, i * 400 + self.address + 0x1e484)); i2++)
                        {
                            Member(CCharacter, motionNo, i2 * 4528 + (i * 13584 + self.address) + 0x21ae8) = Member(MonsterSlot, nextMotion, i * 400 + self.address + 0x1e4bc);
                            Member(CCharacter, motionFlags, i2 * 4528 + (i * 13584 + self.address) + 0x21ae4) = 0;
                            Member(CCharacter, motionOverride, i2 * 4528 + (i * 13584 + self.address) + 0x21ae0) = -1.0f;
                            Float nextMotionOverride2 = Member(MonsterSlot, nextMotionOverride, i * 400 + self.address + 0x1e4c0);
                            if (nextMotionOverride2 >= 0.0f)
                                Member(CCharacter, motionOverride, i2 * 4528 + (i * 13584 + self.address) + 0x21ae0) = nextMotionOverride2;
                        }
                    }
                }
            }
            Pointer<CMonstorUnit>(self.address)->stepHeld = 0;
        }
        btActStatus().wordA8 = -1;
        for (int i = 0; turn(i < 16); i++)
        {
            if (Pointer<MonsterSlot>(i * 400 + self.address + 0x1e3d0)->state == 2)
            {
                Pointer<CMonstorUnit>(self.address)->currentUnit = i;
                int currentUnit3 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                if (Member(MonsterSlot, half0F4, currentUnit3 * 400 + self.address + 0x1e4c4))
                {
                    Member(MonsterSlot, nextMotionFlags, currentUnit3 * 400 + self.address + 0x1e4be) &= -5;
                    int currentUnit4 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                    if (Member(MonsterSlot, nextMotionFlags, currentUnit4 * 400 + self.address + 0x1e4be) == 2)
                    {
                        Member(MonsterModel, charas[0].motionNo, self.address + currentUnit4 * 13584 + 0x20938) = Member(MonsterSlot, nextMotion, currentUnit4 * 400 + self.address + 0x1e4bc);
                        Member(MonsterModel, charas[0].motionFlags, self.address + currentUnit4 * 13584 + 0x20934) = 2;
                        Member(MonsterModel, charas[0].motionOverride, self.address + currentUnit4 * 13584 + 0x20930) = -1.0f;
                        int currentUnit5 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        Float nextMotionOverride = Member(MonsterSlot, nextMotionOverride, currentUnit5 * 400 + self.address + 0x1e4c0);
                        if (nextMotionOverride >= 0.0f)
                            Member(MonsterModel, charas[0].motionOverride, self.address + currentUnit5 * 13584 + 0x20930) = nextMotionOverride;
                        int i2 = 0;
                        for (;;)
                        {
                            int currentUnit6 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (i2 >= Member(MonsterSlot, partCount, currentUnit6 * 400 + self.address + 0x1e484))
                                break;
                            loopTurned();
                            Member(CCharacter, motionNo, self.address + currentUnit6 * 13584 + (i2 + 1) * 4528 + 0x20938) = Pointer<CMonstorUnit>(self.address)->slots[currentUnit6].nextMotion;
                            Member(CCharacter, motionFlags, self.address + currentUnit6 * 13584 + (i2 + 1) * 4528 + 0x20934) = 2;
                            Member(CCharacter, motionOverride, self.address + currentUnit6 * 13584 + (i2 + 1) * 4528 + 0x20930) = -1.0f;
                            int currentUnit7 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            Float nextMotionOverride2 = Member(MonsterSlot, nextMotionOverride, currentUnit7 * 400 + self.address + 0x1e4c0);
                            if (nextMotionOverride2 >= 0.0f)
                                Member(CCharacter, motionOverride, self.address + currentUnit7 * 13584 + (i2 + 1) * 4528 + 0x20930) = nextMotionOverride2;
                            i2++;
                        }
                    }
                    else
                    {
                        Member(MonsterModel, charas[0].motionNo, self.address + currentUnit4 * 13584 + 0x20938) = Member(MonsterSlot, nextMotion, currentUnit4 * 400 + self.address + 0x1e4bc);
                        Member(MonsterModel, charas[0].motionFlags, self.address + currentUnit4 * 13584 + 0x20934) = 0;
                        Member(MonsterModel, charas[0].motionOverride, self.address + currentUnit4 * 13584 + 0x20930) = -1.0f;
                        int i2 = 0;
                        for (;;)
                        {
                            int currentUnit5 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (i2 >= Member(MonsterSlot, partCount, currentUnit5 * 400 + self.address + 0x1e484))
                                break;
                            loopTurned();
                            Member(CCharacter, motionNo, self.address + currentUnit5 * 13584 + (i2 + 1) * 4528 + 0x20938) = Pointer<CMonstorUnit>(self.address)->slots[currentUnit5].nextMotion;
                            Member(CCharacter, motionFlags, self.address + currentUnit5 * 13584 + (i2 + 1) * 4528 + 0x20934) = 0;
                            Member(CCharacter, motionOverride, self.address + currentUnit5 * 13584 + (i2 + 1) * 4528 + 0x20930) = -1.0f;
                            int currentUnit6 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            Float nextMotionOverride = Member(MonsterSlot, nextMotionOverride, currentUnit6 * 400 + self.address + 0x1e4c0);
                            if (nextMotionOverride >= 0.0f)
                                Member(CCharacter, motionOverride, self.address + currentUnit6 * 13584 + (i2 + 1) * 4528 + 0x20930) = nextMotionOverride;
                            i2++;
                        }
                    }
                    Member(MonsterSlot, half0F4, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e4c4) = 0;
                }
                int currentUnit4 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                if (Member(MonsterSlot, mimicState, currentUnit4 * 400 + self.address + 0x1e4a4))
                {
                    if (Pointer<CMonstorUnit>(self.address)->uraDungeon)
                        Member(MonsterSlot, bin2, currentUnit4 * 400 + self.address + 0x1e3e0) = 180;
                    w.workBuffer->used = 0;
                    int n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    Member(MonsterSlot, polys, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e41c) = n1_Alloc;
                    Pointer<MonsterModel> monsterModel2(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                    callAt<void>(monsterModel2->charas[0].vtable->getPositionPtr, monsterModel2, vector);
                    int setCollisionData2 = setCollisionData(w.nowDngMap, Member(MonsterSlot, polys, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e41c), vector, 30.0f, 5.0f);
                    Member(MonsterSlot, polyCount, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e420) = setCollisionData2;
                    int polyCount = Member(MonsterSlot, polyCount, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e420);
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
                        if (i2 != Pointer<CMonstorUnit>(self.address)->currentUnit && Pointer<MonsterSlot>(i2 * 400 + self.address + 0x1e3d0)->state == 2)
                        {
                            callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + i2 * 13584 + 0x1fd70)->getPositionPtr, self.address + i2 * 13584 + 0x1fcd0, vector4);
                            CFrame_SetPosition(Pointer<CMonstorUnit>(self.address)->frame, vector4);
                            Float f2 = 2.0f * (0.1f * Member(MonsterSlot, collisionWidth, i2 * 400 + self.address + 0x1e418));
                            CFrame_SetScale2(Pointer<CMonstorUnit>(self.address)->frame, f2, f2, f2);
                            int currentUnit5 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            int polyCount2 = Member(MonsterSlot, polyCount, currentUnit5 * 400 + self.address + 0x1e420);
                            int pickUpNearPoly = CFrame_PickUpNearPoly(Pointer<CMonstorUnit>(self.address)->frame, Member(MonsterSlot, polys, currentUnit5 * 400 + self.address + 0x1e41c) + polyCount2 * 80, boxCorners);
                            int currentUnit6 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            Member(MonsterSlot, polyCount, currentUnit6 * 400 + self.address + 0x1e420) += pickUpNearPoly;
                        }
                    }
                    int polyCount2 = Member(MonsterSlot, polyCount, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e420);
                    if (polyCount2 >= 400)
                        printf(0x29cf88 /* "err %d\n" */, polyCount2);
                    int dmg = CMonstorUnit_CheckDmg(self);
                    if (dmg != 2)
                    {
                        if (dmg == 1)
                        {
                            int currentUnit5 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            CRunScript_run(self.address + currentUnit5 * 72 + 0x54dd0, 110);
                            Pointer<CMonstorUnit>(self.address)->word50[Pointer<CMonstorUnit>(self.address)->currentUnit] = 1;
                        }
                    }
                    else
                    {
                        int currentUnit5 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        CRunScript_run(self.address + currentUnit5 * 72 + 0x54dd0, 120);
                        Pointer<CMonstorUnit>(self.address)->word50[Pointer<CMonstorUnit>(self.address)->currentUnit] = 1;
                    }
                    int currentUnit5 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                    if (Member(MonsterSlot, timer08, currentUnit5 * 400 + self.address + 0x1e3d8) > 0)
                    {
                        CMonstorUnit_PalletStep(self);
                        int currentUnit6 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        int muteki = Member(MonsterSlot, muteki, currentUnit6 * 400 + self.address + 0x1e468);
                        if (muteki > 0)
                            Member(MonsterSlot, muteki, currentUnit6 * 400 + self.address + 0x1e468) = muteki - 1;
                    }
                    else
                    {
                        if (!Pointer<CMonstorUnit>(self.address)->word50[currentUnit5])
                        {
                            if (Member(MonsterSlot, mimicState, currentUnit5 * 400 + self.address + 0x1e4a4) == 1)
                            {
                                CRunScript_run(self.address + currentUnit5 * 72 + 0x54dd0, 50);
                                Member(MonsterSlot, mimicState, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e4a4) = -1;
                            }
                            else
                                CRunScript_run(self.address + currentUnit5 * 72 + 0x54dd0, 100);
                            Pointer<CMonstorUnit>(self.address)->word50[Pointer<CMonstorUnit>(self.address)->currentUnit] = 1;
                        }
                        else
                        {
                            CRunScript_resume(self.address + currentUnit5 * 72 + 0x54dd0);
                            int currentUnit6 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (Member(CRunScript, finished, self.address + currentUnit6 * 72 + 0x54e04))
                                Pointer<CMonstorUnit>(self.address)->word50[currentUnit6] = 0;
                        }
                        Pointer<MonsterModel> monsterModel3(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                        callAt<void>(monsterModel3->charas[0].vtable->getPositionPtr, monsterModel3, vector);
                        int currentUnit6 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        if (Member(MonsterSlot, push, currentUnit6 * 400 + self.address + 0x1e550) > 0.0f)
                        {
                            sceVu0CopyVector(currentUnit6 * 400 + self.address + 0x1e430, currentUnit6 * 400 + self.address + 0x1e540);
                            int currentUnit7 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            Member(MonsterSlot, move, currentUnit7 * 400 + self.address + 0x1e450) = Member(MonsterSlot, push, currentUnit7 * 400 + self.address + 0x1e550);
                            int currentUnit8 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            Member(MonsterSlot, push, currentUnit8 * 400 + self.address + 0x1e550) -= Member(MonsterSlot, pushDecel, currentUnit8 * 400 + self.address + 0x1e554);
                            int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (Member(MonsterSlot, push, currentUnit9 * 400 + self.address + 0x1e550) <= 0.0f)
                            {
                                Member(MonsterSlot, push, currentUnit9 * 400 + self.address + 0x1e550) = 0.0f;
                                Member(MonsterSlot, move, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e450) = 0.0f;
                            }
                        }
                        if (Member(MonsterSlot, colOff, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e478) <= 0)
                            CMonstorUnit_MoveCheck2(self);
                        if (Member(MonsterSlot, colOff, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e478) <= 0)
                            CMonstorUnit_MoveChecMonster(self);
                        Member(MonsterSlot, polyCount, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e420) = polyCount;
                        int currentUnit7 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        Float move = Member(MonsterSlot, move, currentUnit7 * 400 + self.address + 0x1e450);
                        if (0.0f != move || (Member(MonsterSlot, fall, currentUnit7 * 400 + self.address + 0x1e458) && 0.0f == move))
                        {
                            vector2->x = vector->x + 10.0f * Member(MonsterSlot, dirX, currentUnit7 * 400 + self.address + 0x1e430);
                            vector2->y = vector->y + 10.0f * Member(MonsterSlot, dirY, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e434);
                            vector2->z = vector->z + 10.0f * Member(MonsterSlot, dirZ, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e438);
                            vector->y += 5.0f;
                            vector2->y += 5.0f;
                            int currentUnit8 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (CheckHit(Member(MonsterSlot, polys, currentUnit8 * 400 + self.address + 0x1e41c), Member(MonsterSlot, polyCount, currentUnit8 * 400 + self.address + 0x1e420), vector, vector2, vector3, 0, 0) >= 0 && Member(MonsterSlot, colOff, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e478) <= 0)
                            {
                                vector->y -= 5.0f;
                                Member(MonsterSlot, move, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e450) = 0.0f;
                                Pointer<MonsterModel> monsterModel4(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                                callAt<void>(monsterModel4->charas[0].vtable->setPositionPtr, monsterModel4, vector);
                                goto L1;
                            }
                            vector->y -= 5.0f;
                            currentUnit = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (Member(MonsterSlot, fall, currentUnit * 400 + self.address + 0x1e458) && Member(MonsterSlot, height, currentUnit * 400 + self.address + 0x1e488) > 0.0001f)
                            {
                                vector2->x = vector->x + Member(MonsterSlot, dirX, currentUnit * 400 + self.address + 0x1e430) * Member(MonsterSlot, move, currentUnit * 400 + self.address + 0x1e450);
                                int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                vector2->y = vector->y + (Member(MonsterSlot, dirY, currentUnit9 * 400 + self.address + 0x1e434) * Member(MonsterSlot, move, currentUnit9 * 400 + self.address + 0x1e450) - 0.2f);
                                int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                vector2->z = vector->z + Member(MonsterSlot, dirZ, currentUnit10 * 400 + self.address + 0x1e438) * Member(MonsterSlot, move, currentUnit10 * 400 + self.address + 0x1e450);
                            }
                            else
                            {
                                vector2->x = vector->x + Member(MonsterSlot, dirX, currentUnit * 400 + self.address + 0x1e430) * Member(MonsterSlot, move, currentUnit * 400 + self.address + 0x1e450);
                                int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                vector2->y = vector->y + Member(MonsterSlot, dirY, currentUnit9 * 400 + self.address + 0x1e434) * Member(MonsterSlot, move, currentUnit9 * 400 + self.address + 0x1e450);
                                int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                vector2->z = vector->z + Member(MonsterSlot, dirZ, currentUnit10 * 400 + self.address + 0x1e438) * Member(MonsterSlot, move, currentUnit10 * 400 + self.address + 0x1e450);
                            }
                            monsterModel = Pointer<MonsterModel>(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                            callAt<void>(monsterModel->charas[0].vtable->setPositionPtr, monsterModel, vector2);
                            currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (Member(MonsterSlot, fall, currentUnit2 * 400 + self.address + 0x1e458) && Member(MonsterSlot, height, currentUnit2 * 400 + self.address + 0x1e488) > 0.0001f)
                            {
                                Float distVector2 = DistVector2(vector2, vector);
                                Member(MonsterSlot, move, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e450) = distVector2;
                                vector2->x -= vector->x;
                                vector2->y -= vector->y;
                                vector2->z -= vector->z;
                                int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                int n = currentUnit9 * 5;
                                sceVu0Normalize(self.address + n * 80 + 0x1e430, vector2);
                            }
                        L1:
                            Pointer<MonsterModel> monsterModel4(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                            callAt<void>(monsterModel4->charas[0].vtable->getPositionPtr, monsterModel4, vector5);
                            vector5->y += 5.0f;
                            int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (CheckWidth(Member(MonsterSlot, polys, currentUnit9 * 400 + self.address + 0x1e41c), Member(MonsterSlot, polyCount, currentUnit9 * 400 + self.address + 0x1e420), vector5, Member(MonsterSlot, radius, currentUnit9 * 400 + self.address + 0x1e414), vector6, 0))
                            {
                                vector6->y -= 5.0f;
                                Pointer<MonsterModel> monsterModel5(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                                callAt<void>(monsterModel5->charas[0].vtable->setPositionPtr, monsterModel5, vector6);
                            }
                        }
                        Member(MonsterSlot, height, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e488) = 0.0f;
                        Pointer<MonsterModel> monsterModel4(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                        callAt<void>(monsterModel4->charas[0].vtable->getPositionPtr, monsterModel4, vector);
                        vector->y += 10.0f;
                        int currentUnit8 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        if (CheckHitVertical(Member(MonsterSlot, polys, currentUnit8 * 400 + self.address + 0x1e41c), Member(MonsterSlot, polyCount, currentUnit8 * 400 + self.address + 0x1e420), vector, -130.0f, vector3, 0) >= 0)
                        {
                            Float f2 = vector->y - 10.0f;
                            vector->y = f2;
                            Float y5 = vector3->y;
                            if (f2 < y5)
                            {
                                vector->y = y5;
                                int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                if (Member(MonsterSlot, fall, currentUnit9 * 400 + self.address + 0x1e458))
                                {
                                    Member(MonsterSlot, dirY, currentUnit9 * 400 + self.address + 0x1e434) *= -1.0f;
                                    int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                    Float dirY = Member(MonsterSlot, dirY, currentUnit10 * 400 + self.address + 0x1e434);
                                    if (dirY > 0.0f)
                                    {
                                        Member(MonsterSlot, move, currentUnit10 * 400 + self.address + 0x1e450) *= 0.5f * (2.0f - dirY);
                                        int currentUnit11 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                        if (Member(MonsterSlot, move, currentUnit11 * 400 + self.address + 0x1e450) < 0.2f)
                                            Member(MonsterSlot, move, currentUnit11 * 400 + self.address + 0x1e450) = 0.0f;
                                    }
                                }
                            }
                            Member(MonsterSlot, height, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e488) = vector->y - vector3->y;
                            Member(MonsterSlot, groundY, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e48c) = vector3->y;
                            int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (Member(MonsterSlot, fall, currentUnit9 * 400 + self.address + 0x1e458))
                            {
                                callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + currentUnit9 * 13584 + 0x1fd70)->setPositionPtr, self.address + currentUnit9 * 13584 + 0x1fcd0, vector);
                                int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                if (!Member(MonsterSlot, gravity, currentUnit10 * 400 + self.address + 0x1e4a6))
                                    callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + currentUnit10 * 13584 + 0x1fd70)->setPositionPtr, self.address + currentUnit10 * 13584 + 0x1fcd0, vector3);
                            }
                        }
                        int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        if (0.0f != Member(MonsterSlot, rotation, currentUnit9 * 400 + self.address + 0x1e454))
                        {
                            callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + currentUnit9 * 13584 + 0x1fd70)->getPositionPtr, self.address + currentUnit9 * 13584 + 0x1fcd0, vector7);
                            Pointer<MonsterModel> monsterModel5(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                            callAt<void>(monsterModel5->charas[0].vtable->getRotationPtr, monsterModel5, vector8);
                            int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            int n = currentUnit10 * 5;
                            sceVu0SubVector(vector9, self.address + n * 80 + 0x1e440, vector7);
                            Float atan2f2 = atan2f(vector9->x, vector9->z);
                            Float y5 = vector8->y;
                            Float rotation = Member(MonsterSlot, rotation, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e454);
                            vector8->y = AngleInterpolate(y5, atan2f2, rotation, 0);
                            Pointer<MonsterModel> monsterModel6(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                            callAt<void>(monsterModel6->charas[0].vtable->setRotationPtr, monsterModel6, vector8, Float(y5), Float(atan2f2), Float(rotation));
                            if (!AngleCmp(vector8->y, atan2f2, 0.05235988f))
                                Member(MonsterSlot, rotation, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e454) = 0.0f;
                        }
                        int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        int muteki = Member(MonsterSlot, muteki, currentUnit10 * 400 + self.address + 0x1e468);
                        if (muteki > 0)
                            Member(MonsterSlot, muteki, currentUnit10 * 400 + self.address + 0x1e468) = muteki - 1;
                        int currentUnit11 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        int colOff = Member(MonsterSlot, colOff, currentUnit11 * 400 + self.address + 0x1e478);
                        if (colOff > 0)
                            Member(MonsterSlot, colOff, currentUnit11 * 400 + self.address + 0x1e478) = colOff - 1;
                        int currentUnit12 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        if (Member(MonsterShot, state, currentUnit12 * 48 + self.address + 0x5ff74) == 2)
                        {
                            int shot = Member(MonsterSlot, shot, currentUnit12 * 400 + self.address + 0x1e47c);
                            Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                            CSHOT_EFFECT_Set(AddressOf(dunMonsterData, effects[shot]), currentUnit12 * 48 + self.address + 0x5ff60, currentUnit12 * 48 + self.address + 0x5ff50, -1, -1, 0, 0, -1);
                            dunMonsterData->lastEffect = shot;
                            CSHOT_EFFECT_PACK_SetUserID2(w.dunMonsterData, Pointer<CMonstorUnit>(self.address)->currentUnit);
                            int dmg2 = Member(MonsterShot, dmg, Pointer<CMonstorUnit>(self.address)->currentUnit * 48 + self.address + 0x5ff78);
                            if (dmg2 != -1)
                                CSHOT_EFFECT_PACK_SetDmg(w.dunMonsterData, dmg2);
                            Member(MonsterShot, state, Pointer<CMonstorUnit>(self.address)->currentUnit * 48 + self.address + 0x5ff74) = 0;
                        }
                        int currentUnit13 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        if (Member(MonsterShot, state, currentUnit13 * 48 + self.address + 0x60274) == 2)
                        {
                            int shot2 = Member(MonsterSlot, shot2, currentUnit13 * 400 + self.address + 0x1e47e);
                            Pointer<CShotEffectPack> dunMonsterData = w.dunMonsterData;
                            CSHOT_EFFECT_Set(AddressOf(dunMonsterData, effects[shot2]), currentUnit13 * 48 + self.address + 0x60260, currentUnit13 * 48 + self.address + 0x60250, -1, -1, 0, 0, -1);
                            dunMonsterData->lastEffect = shot2;
                            CSHOT_EFFECT_PACK_SetUserID2(w.dunMonsterData, Pointer<CMonstorUnit>(self.address)->currentUnit);
                            int dmg2 = Member(MonsterShot, dmg, Pointer<CMonstorUnit>(self.address)->currentUnit * 48 + self.address + 0x60278);
                            if (dmg2 != -1)
                                CSHOT_EFFECT_PACK_SetDmg(w.dunMonsterData, dmg2);
                            Member(MonsterShot, state, Pointer<CMonstorUnit>(self.address)->currentUnit * 48 + self.address + 0x60274) = 0;
                        }
                        CMonstorUnit_PalletStep(self);
                        CMonstorUnit_SoundCheck(self);
                        if (Pointer<MonsterSlot>(Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3d0)->state == -1)
                        {
                            Pointer<WeaponHave> dunStatus = w.dunStatus.as<WeaponHave>();
                            int chara2 = Pointer<CDngStatusData>(dunStatus.address)->chara;
                            int weaponSlots = Pointer<CDngStatusData>(chara2 + dunStatus.address)->weaponSlots[0];
                            int n = 0;
                            if (!CDngStatusData_CheckDefaultWeapon(dunStatus, chara2))
                                n = 1;
                            if (Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
                                n = 1;
                            if (Member(MonsterSlot, killedBy, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3d4) == chara2 && !n)
                            {
                                int weaponMaxExp = GetWeaponMaxExp(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676);
                                int currentUnit14 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                int points = Member(MonsterSlot, points, currentUnit14 * 400 + self.address + 0x1e480);
                                if (Pointer<CMonstorUnit>(self.address)->uraDungeon)
                                    points = points << 1;
                                if (Member(MonsterUnitWork, hitStatus, currentUnit14 * 1296 + self.address + 0x55754) & 8192)
                                    points = fptosi(Float(points) * 1.2f);
                                if (w.dunStatus->limitZone == 10)
                                {
                                    Member(WeaponHave, abs, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17696) -= points;
                                    if (Member(WeaponHave, abs, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17696) <= 0)
                                        Member(WeaponHave, abs, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17696) = 0;
                                }
                                else
                                {
                                    int n2 = portSite(0x1df2a0, {{7, points}, {19, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676}}, 7);
                                    int abs2 = Member(WeaponHave, abs, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17696);
                                    if (abs2 < weaponMaxExp)
                                    {
                                        int n3 = abs2 + n2;
                                        if (n3 >= weaponMaxExp)
                                        {
                                            Member(WeaponHave, abs, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17696) = weaponMaxExp;
                                            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId);
                                            dngMessMan().itemValue1 = Member(WeaponHave, level, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17678);
                                            dngMessMan().messageId = 150;
                                            dngMessMan().framesLeft = 480;
                                            dngMessMan().altWindow = 0;
                                            Member(WeaponHave, abs, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17696) = weaponMaxExp;
                                        }
                                        else
                                            Member(WeaponHave, abs, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17696) = n3;
                                    }
                                }
                            }
                            if (Member(MonsterUnitWork, hitStatus, Pointer<CMonstorUnit>(self.address)->currentUnit * 1296 + self.address + 0x55754) & 16)
                                CUserStatus_AddDrink(w.dunStatus, chara2, 10, 255.0f);
                            int currentUnit14 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (Member(MonsterSlot, dropItem, currentUnit14 * 400 + self.address + 0x1e40c) > 0)
                            {
                                callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + currentUnit14 * 13584 + 0x1fd70)->getPositionPtr, self.address + currentUnit14 * 13584 + 0x1fcd0, vector10);
                                vector10->x += 1.5f;
                                vector10->y -= Member(MonsterSlot, height, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e488);
                                vector10->x += 1.5f;
                                CRandomItem_Set(w.dunRandomItem, vector10, 1, Member(MonsterSlot, dropItem, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e40c), -1);
                                Member(MonsterSlot, dropChance, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e408) = 0;
                            }
                            int currentUnit15 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (Member(MonsterSlot, half040, currentUnit15 * 400 + self.address + 0x1e410) != 2 && Member(MonsterSlot, half0DA, currentUnit15 * 400 + self.address + 0x1e4aa))
                            {
                                printf(0x29cf90 /* "************ item = %d ************ \n" */, Member(MonsterSlot, dropItem2, currentUnit15 * 400 + self.address + 0x1e470));
                                int currentUnit16 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                if (Member(MonsterSlot, dropItem2, currentUnit16 * 400 + self.address + 0x1e470) == -1 && Member(MonsterSlot, item0E0, currentUnit16 * 400 + self.address + 0x1e4b0) != -1 && 100.0f * Float(rand()) / 2.1474836e+09f < 10.0f)
                                {
                                    int currentUnit17 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                    Member(MonsterSlot, dropItem2, currentUnit17 * 400 + self.address + 0x1e470) = uint16_t(Member(MonsterSlot, item0E0, currentUnit17 * 400 + self.address + 0x1e4b0));
                                }
                                int dropItem2 = Member(MonsterSlot, dropItem2, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e470);
                                if (dropItem2 != -1)
                                {
                                    if (SetGateKeyStack(dropItem2))
                                    {
                                        Pointer<MonsterModel> monsterModel5(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                                        callAt<void>(monsterModel5->charas[0].vtable->getPositionPtr, monsterModel5, vector11);
                                        vector11->y -= Member(MonsterSlot, height, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e488);
                                        CRandomItem_Set(w.dunRandomItem, vector11, 1, -1, Member(MonsterSlot, dropItem2, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e470));
                                    }
                                }
                                else
                                {
                                    int selectAttachi = CMonstorUnit_SelectAttachi(self);
                                    int currentUnit17 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                    if (Member(MonsterSlot, killedBy, currentUnit17 * 400 + self.address + 0x1e3d4) == 0xffffffff && selectAttachi != -1)
                                    {
                                        callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + currentUnit17 * 13584 + 0x1fd70)->getPositionPtr, self.address + currentUnit17 * 13584 + 0x1fcd0, vector12, currentUnit17 * 400);
                                        vector12->y -= Member(MonsterSlot, height, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e488);
                                        CRandomItem_Set(w.dunRandomItem, vector12, 1, -1, selectAttachi);
                                        Member(MonsterSlot, dropItem2, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e470) = selectAttachi;
                                    }
                                    else
                                        Member(MonsterSlot, dropItem2, currentUnit17 * 400 + self.address + 0x1e470) = -1;
                                }
                                if (Member(MonsterSlot, dropItem2, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e470) == -1)
                                {
                                    int fptosi2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                                    int currentUnit17 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                    if (fptosi2 < Member(MonsterSlot, dropChance, currentUnit17 * 400 + self.address + 0x1e408))
                                    {
                                        int dropAmount = Member(MonsterSlot, dropAmount, currentUnit17 * 400 + self.address + 0x1e404);
                                        Float f2 = Float(dropAmount) * Float(rand()) / 2.0f / 2.1474836e+09f;
                                        int dptoli2 = dropAmount + fptosi(f2);
                                        int hitStatus = Member(MonsterUnitWork, hitStatus, currentUnit17 * 1296 + self.address + 0x55754);
                                        if (hitStatus & 2)
                                            dptoli2 = dptoli2 << 1;
                                        if (hitStatus & 4 && dptoli2 >= 2)
                                            dptoli2 = dptoli(dpmul(litodp(dptoli2), 0x3fe0000000000000));
                                        callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + currentUnit17 * 13584 + 0x1fd70)->getPositionPtr, self.address + currentUnit17 * 13584 + 0x1fcd0, vector13, Float(f2));
                                        vector13->y -= Member(MonsterSlot, height, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e488);
                                        CRandomItem_Set(w.dunRandomItem, vector13, 1, dptoli2, -1);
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
    DC_FUNCTION(0x1d9f10, "CheckDmg__12CMonstorUnitFv", int, CMonstorUnit_CheckDmg, (Pointer<MonsterSlot> self))
    {
        Frame<0x270> frame;
        Pointer<FVector> vector(frame + 0x110);
        Pointer<FVector> vector2(frame + 0x120);
        Pointer<FVector> vector3(frame + 0x130);
        Pointer<FMatrix> matrix(frame + 0x140);
        Pointer<FMatrix> matrix2(frame + 0x180);
        Pointer<FVector> vector4(frame + 0x1c0);
        Pointer<FVector> vector5(frame + 0x1d0);
        Pointer<FVector> vector6(frame + 0x1e0);
        Pointer<FVector> vector7(frame + 0x1f0);
        Pointer<FVector> vector8(frame + 0x200);
        Pointer<FVector> vector9(frame + 0x210);
        Pointer<FVector> vector10(frame + 0x220);
        Pointer<FVector> vector11(frame + 0x230);
        Pointer<FVector> vector12(frame + 0x240);
        Pointer<FVector> vector13(frame + 0x250);
        Pointer<FVector> vector14(frame + 0x260);
        World &w = world();
        int n = 0;
        int n2 = 0;
        if (Member(MonsterSlot, timer08, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3d8) <= 0)
        {
            for (int i = 0; turn(i < 16); i++)
            {
                int currentUnit = Pointer<CMonstorUnit>(self.address)->currentUnit;
                if (Element(DamageCols, used, i * 4 + (currentUnit * 848 + self.address) + 0x5a650))
                {
                    Float motionFrame = Member(MonsterModel, charas[0].motionFrame, currentUnit * 13584 + self.address + 0x1ffc0);
                    if (Element(DamageCols, frameFrom, i * 4 + (currentUnit * 848 + self.address) + 0x5a5d0) < motionFrame && Element(DamageCols, frameTo, i * 4 + (currentUnit * 848 + self.address) + 0x5a610) > motionFrame)
                    {
                        int damage = Element(DamageCols, damage, i * 4 + (currentUnit * 848 + self.address) + 0x5a4d0);
                        if (Member(MonsterSlot, bin2, currentUnit * 400 + self.address + 0x1e3e0) > 0)
                            damage = damage << 1;
                        Float radius = Element(DamageCols, radius, i * 4 + (self.address + currentUnit * 848) + 0x5a490);
                        int set = CCollisionData_Set(w.dunCollision, self.address + currentUnit * 848 + (i << 4) + 0x5a350, damage, 2, radius, 0.0f, 1, Element(DamageCols, kind, i * 4 + (self.address + currentUnit * 848) + 0x5a510), Element(DamageCols, attribute, i * 4 + (self.address + currentUnit * 848) + 0x5a590), 0);
                        int currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        Pointer<CCollisionData> dunCollision = w.dunCollision;
                        dunCollision->entries[dunCollision->lastSet].tagKind = currentUnit2 * 5 + 200;
                        dunCollision->entries[dunCollision->lastSet].tagId = i;
                        int currentUnit3 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        if (Element(DamageCols, kind, i * 4 + (currentUnit3 * 848 + self.address) + 0x5a510) == 3)
                        {
                            Float knockAngle = Element(DamageCols, knockAngle, i * 4 + (currentUnit3 * 848 + self.address) + 370000);
                            if (0.0f == knockAngle)
                            {
                                sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
                                Pointer<MonsterModel> monsterModel(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                                callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector2, Float(radius), Float(0.0f));
                                vector->x -= vector2->x;
                                vector->y = 0.0f;
                                vector->z -= vector2->z;
                                vector->w = 1.0f;
                                sceVu0Normalize(vector, vector);
                                int dunCollision2 = w.dunCollision.address;
                                sceVu0Normalize(vector13, vector);
                                sceVu0ScaleVectorXYZ(dunCollision2 + set * 160 + 32, vector13, 1.0f);
                            }
                            else
                            {
                                if (knockAngle >= 180.0f)
                                    knockAngle -= 360.0f;
                                int n3 = callAt<int>(Member(MonsterModel, charas[0].vtable, self.address + currentUnit3 * 13584 + 0x1fd70)->getRotation, self.address + currentUnit3 * 13584 + 0x1fcd0, Float(radius), Float(0.0f));
                                Float f2 = 0.017453292f * knockAngle + asFloat(*Pointer<uint32_t>(n3 + 4));
                                if (f2 > 6.2831855f)
                                    f2 -= 6.2831855f;
                                if (f2 < -3.1415927f)
                                    f2 += 6.2831855f;
                                copyBytes(vector3, 0x291820, 16);
                                sceVu0UnitMatrix(matrix2);
                                sceVu0RotMatrixY(matrix, matrix2, f2);
                                sceVu0ApplyMatrix(vector3, matrix, vector3);
                                int dunCollision2 = w.dunCollision.address;
                                sceVu0Normalize(vector14, vector3);
                                sceVu0ScaleVectorXYZ(dunCollision2 + set * 160 + 32, vector14, 1.0f);
                            }
                        }
                    }
                }
            }
        }
        int currentUnit = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, life, currentUnit * 400 + self.address + 0x1e3f4) <= 0)
        {
            if (Member(MonsterSlot, timer08, currentUnit * 400 + self.address + 0x1e3d8) > 0)
            {
                Member(MonsterSlot, timer08, currentUnit * 400 + self.address + 0x1e3d8) = 0;
                Member(MonsterSlot, half0F4, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e4c4) = 1;
            }
            return 0;
        }
        Member(MonsterSlot, dmgId, currentUnit * 400 + self.address + 0x1e494) = -1;
        int currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, timer08, currentUnit2 * 400 + self.address + 0x1e3d8) > 0)
        {
            Member(MonsterSlot, tintR, currentUnit2 * 400 + self.address + 0x1e520) = 160.0f;
            Member(MonsterSlot, tintG, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e524) = 160.0f;
            Member(MonsterSlot, tintB, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e528) = 160.0f;
            Member(MonsterSlot, tintOn, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e530) = 1;
            int currentUnit3 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            Member(MonsterSlot, timer08, currentUnit3 * 400 + self.address + 0x1e3d8)--;
            int currentUnit4 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            if (!Member(MonsterSlot, timer08, currentUnit4 * 400 + self.address + 0x1e3d8))
                Member(MonsterSlot, half0F4, currentUnit4 * 400 + self.address + 0x1e4c4) = 1;
        }
        int currentUnit3 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, timer14, currentUnit3 * 400 + self.address + 0x1e3e4) > 0)
        {
            Member(MonsterSlot, tintR, currentUnit3 * 400 + self.address + 0x1e520) = 25.0f;
            Member(MonsterSlot, tintG, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e524) = 37.5f;
            Member(MonsterSlot, tintB, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e528) = 63.75f;
            Member(MonsterSlot, tintOn, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e530) = 1;
        }
        int currentUnit4 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, bin2, currentUnit4 * 400 + self.address + 0x1e3e0) > 0)
        {
            Member(MonsterSlot, tintR, currentUnit4 * 400 + self.address + 0x1e520) = 127.5f;
            Member(MonsterSlot, tintG, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e524) = 80.0f;
            Member(MonsterSlot, tintB, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e528) = 15.0f;
            Member(MonsterSlot, tintOn, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e530) = 1;
            int currentUnit5 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            Member(MonsterSlot, bin2, currentUnit5 * 400 + self.address + 0x1e3e0)--;
        }
        int currentUnit5 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, timer0C, currentUnit5 * 400 + self.address + 0x1e3dc) > 0)
        {
            Member(MonsterSlot, tintR, currentUnit5 * 400 + self.address + 0x1e520) = 47.0f;
            Member(MonsterSlot, tintG, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e524) = 0.5f;
            Member(MonsterSlot, tintB, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e528) = 63.75f;
            Member(MonsterSlot, tintOn, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e530) = 1;
            int currentUnit6 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            Member(MonsterSlot, timer0C, currentUnit6 * 400 + self.address + 0x1e3dc)--;
            int currentUnit7 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            if (!Member(MonsterSlot, timer0C, currentUnit7 * 400 + self.address + 0x1e3dc))
            {
                Member(MonsterSlot, timer0C, currentUnit7 * 400 + self.address + 0x1e3dc) = 180;
                int currentUnit8 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                Float f2 = 0.1f * Float(Member(MonsterSlot, maxLife, currentUnit8 * 400 + self.address + 0x1e3f0));
                Member(MonsterSlot, life, currentUnit8 * 400 + self.address + 0x1e3f4) -= fptosi(f2);
                n = 1;
                int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                if (Member(MonsterSlot, life, currentUnit9 * 400 + self.address + 0x1e3f4) <= 0)
                {
                    Member(MonsterSlot, life, currentUnit9 * 400 + self.address + 0x1e3f4) = 0;
                    Pointer<CMonstorUnit>(self.address)->liveCount--;
                    n = 2;
                    CDngStatusData_AddKills(w.dunStatus);
                }
                Pointer<MonsterModel> monsterModel(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector4, Float(f2));
                vector4->y += Member(MonsterModel, charas[0].shopTalkScale, Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + self.address + 0x1fd84);
                int fptosi2 = fptosi(f2);
                HitValueEntry(w.dunHitValues, vector4, fptosi2, 0, 0);
            }
        }
        int currentUnit6 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, muteki, currentUnit6 * 400 + self.address + 0x1e468) > 0)
            return n;
        Member(MonsterSlot, wordE4, currentUnit6 * 400 + self.address + 0x1e4b4) = 0;
        uint32_t n3 = 0;
        int n4;
        int i;
        int i2;
        for (;;)
        {
            if (int(n3) >= 16)
                return n;
            loopTurned();
            int currentUnit7 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            if (Pointer<CMonstorUnit>(self.address)->work[currentUnit7].used[int(n3)])
            {
                int n5 = 1;
                Float frameFrom = Pointer<CMonstorUnit>(self.address)->work[currentUnit7].frameFrom[int(n3)];
                if (0.0f != frameFrom)
                {
                    Float motionFrame = Member(MonsterModel, charas[0].motionFrame, currentUnit7 * 13584 + self.address + 0x1ffc0);
                    if (frameFrom >= motionFrame || Pointer<CMonstorUnit>(self.address)->work[currentUnit7].frameTo[int(n3)] < motionFrame)
                        n5 = 0;
                }
                if (n5)
                {
                    Float radius = Pointer<CMonstorUnit>(self.address)->work[currentUnit7].radius[int(n3)];
                    n4 = n3 << 4;
                    int n6 = currentUnit7 * 1296 + self.address + n4 + 0x55250;
                    Pointer<CollisionEntry> dunCollision = w.dunCollision.as<CollisionEntry>();
                    i = 0;
                    for (;;)
                    {
                        if (i >= 96)
                        {
                            i = -1;
                            break;
                        }
                        loopTurned();
                        if (Pointer<CCollisionData>(dunCollision.address)->used[i] && dunCollision[i].targetMask & 2 && dunCollision[i].hitTimer == dunCollision[i].hitInterval)
                        {
                            Float distVector2 = DistVector2(n6, i * 160 + dunCollision.address);
                            if (distVector2 <= radius + dunCollision[i].radius)
                                break;
                        }
                        i++;
                    }
                    int n7 = 0;
                    if (i != -1)
                    {
                        Pointer<CollisionEntry> dunCollision2 = w.dunCollision.as<CollisionEntry>();
                        int ownerUnit = dunCollision2[i].ownerUnit;
                        int currentUnit8 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                        if (ownerUnit == currentUnit8)
                            n7 = 1;
                        if (ownerUnit != -1 && ownerUnit != currentUnit8)
                        {
                            Float f2 = 100.0f * Float(rand()) / 2.1474836e+09f;
                            if (dunCollision2[i].attribute & 4096)
                            {
                                int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                if (f2 < Float(Member(MonsterSlot, statusChance, currentUnit9 * 400 + self.address + 0x1e4ae)) && !Member(MonsterSlot, bin2, currentUnit9 * 400 + self.address + 0x1e3e0))
                                {
                                    Member(MonsterSlot, bin2, currentUnit9 * 400 + self.address + 0x1e3e0) = 1800;
                                    Member(MonsterSlot, timer0C, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3dc) = 0;
                                    Member(MonsterSlot, timer14, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3e4) = 0;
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
                            int currentUnit8 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                            if (Element(MonsterGuard, used, i3 * 2 + (currentUnit8 * 32 + self.address) + 0x60550))
                            {
                                Float motionFrame = Member(MonsterModel, charas[0].motionFrame, currentUnit8 * 13584 + self.address + 0x1ffc0);
                                if (Element(MonsterGuard, frameFrom, i3 * 4 + (currentUnit8 * 32 + self.address) + 0x60558) <= motionFrame && Element(MonsterGuard, frameTo, i3 * 4 + (currentUnit8 * 32 + self.address) + 0x60564) >= motionFrame)
                                {
                                    int n8 = i * 160;
                                    Pointer<CollisionEntry> collisionEntry(w.dunCollision.address + n8);
                                    if (collisionEntry->kickBackKind == 2)
                                    {
                                        callAt<void>(Member(MonsterModel, charas[0].vtable, currentUnit8 * 13584 + self.address + 0x1fd70)->getPositionPtr, currentUnit8 * 13584 + self.address + 0x1fcd0, vector5, i3);
                                        sceVu0CopyVector(vector6, AddressOf(collisionEntry, kickBackX));
                                        vector5->y = 0.0f;
                                        vector6->y = 0.0f;
                                        int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                        int n9 = currentUnit9 * 5;
                                        sceVu0SubVector(self.address + n9 * 80 + 0x1e540, vector5, vector6);
                                        int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                        int n10 = currentUnit10 * 5;
                                        int n11 = self.address + n10 * 80 + 0x1e540;
                                        sceVu0Normalize(n11, n11);
                                        int currentUnit11 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                        Member(MonsterSlot, push, currentUnit11 * 400 + self.address + 0x1e550) = 1.5f * collisionEntry->word90 * Member(MonsterSlot, pushScale, currentUnit11 * 400 + self.address + 0x1e558);
                                        int currentUnit12 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                        Member(MonsterSlot, pushDecel, currentUnit12 * 400 + self.address + 0x1e554) = 1.5f * collisionEntry->word94 * Member(MonsterSlot, pushScale, currentUnit12 * 400 + self.address + 0x1e558);
                                    }
                                    Pointer<CollisionEntry> collisionEntry2(n8 + w.dunCollision.address);
                                    int tagKind = collisionEntry2->tagKind;
                                    if (!collisionEntry2->tagId && (!tagKind || tagKind == 2 || tagKind == 4))
                                        SwordDmgCheck1.from(0x1dae9c, n8)(0.1f, Member(MonsterSlot, half092, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e462));
                                    *vector7 = {0.0f, 2.5f, 0.0f, 1.0f};
                                    int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                    int monDmgKind = w.monDmgKind;
                                    int n9 = monDmgKind * 17;
                                    int n10 = currentUnit9 * 9;
                                    CHitMark_Set(HitMark + n9 * 96, self.address + n10 * 144 + n4 + 0x55250, vector7, 2, 0.8f, 0.005f, 0.02f, 1.3f, 32, Member(MonsterSlot, groundY, currentUnit9 * 400 + self.address + 0x1e48c));
                                    int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                                    int n11 = currentUnit10 * 9;
                                    Pointer<CHitPointMark> hitPointMark = (HitPointMark + w.monDmgKind * 32).as<CHitPointMark>();
                                    sceVu0CopyVector(hitPointMark, self.address + n11 * 144 + n4 + 0x55250);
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
        Member(MonsterUnitWork, word500, Pointer<CMonstorUnit>(self.address)->currentUnit * 1296 + self.address + 0x55750) = n3;
        Pointer<CollisionEntry> collisionEntry = AddressOf(w.dunCollision, entries[i]);
        int tagId = collisionEntry->tagId;
        int tagKind = collisionEntry->tagKind;
        if (tagKind != -1)
            i2 = tagKind * 10;
        if (tagId != -1)
            i2 += tagId;
        Member(MonsterSlot, dmgId, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e494) = i2;
        Member(MonsterUnitWork, hitStatus, Pointer<CMonstorUnit>(self.address)->currentUnit * 1296 + self.address + 0x55754) = w.dunCollision->entries[i].word6C;
        uint32_t attribute = w.dunCollision->entries[i].attribute;
        printf(0x29cf68 /* "element = %d\n" */, attribute);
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
        Member(MonsterSlot, wordC8, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e498) = weaponHave;
        int currentUnit7 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, stealItem, currentUnit7 * 400 + self.address + 0x1e4a8) != -1 && Member(MonsterUnitWork, hitStatus, currentUnit7 * 1296 + self.address + 0x55754) & 128)
        {
            Float f2 = 100.0f * Float(rand()) / 2.1474836e+09f;
            if (fptosi(f2) < 10 && !CDngStatusData_CheckItemGet(w.dunStatus, Member(MonsterSlot, stealItem, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e4a8)))
            {
                Pointer<MonsterModel> monsterModel(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
                callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector8, Float(f2));
                vector8->y += 12.0f;
                CStealItem_Set(StealItem, vector8, Member(MonsterSlot, stealItem, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e4a8));
                Member(MonsterSlot, stealItem, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e4a8) = -1;
            }
        }
        int tagKind2 = w.dunCollision->entries[i].tagKind;
        if (!tagKind2 || tagKind2 == 2 || tagKind2 == 4)
            SwordDmgCheck1.from(0x1db390, i * 160)(1.0f, Member(MonsterSlot, half092, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e462));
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
            Pointer<MonsterModel> monsterModel(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
            callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector9);
            sceVu0CopyVector(vector10, AddressOf(collisionEntry2, kickBackX));
            vector9->y = 0.0f;
            vector10->y = 0.0f;
            int currentUnit8 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            int n8 = currentUnit8 * 5;
            sceVu0SubVector(self.address + n8 * 80 + 0x1e540, vector9, vector10);
            int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            int n9 = currentUnit9 * 5;
            int n10 = self.address + n9 * 80 + 0x1e540;
            sceVu0Normalize(n10, n10);
            int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            Member(MonsterSlot, push, currentUnit10 * 400 + self.address + 0x1e550) = collisionEntry2->word90 * Member(MonsterSlot, pushScale, currentUnit10 * 400 + self.address + 0x1e558);
            int currentUnit11 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            Member(MonsterSlot, pushDecel, currentUnit11 * 400 + self.address + 0x1e554) = collisionEntry2->word94 * Member(MonsterSlot, pushScale, currentUnit11 * 400 + self.address + 0x1e558);
        }
        *vector11 = {0.0f, 1.1f, 0.0f, 1.0f};
        int currentUnit8 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        int monDmgKind = w.monDmgKind;
        int n8 = monDmgKind * 17;
        int n9 = currentUnit8 * 9;
        CHitMark_Set(HitMark + n8 * 96, self.address + n9 * 144 + n4 + 0x55250, vector11, 0, 0.5f, 0.01f, 0.02f, 1.0f, 32, Member(MonsterSlot, groundY, currentUnit8 * 400 + self.address + 0x1e48c));
        int currentUnit9 = Pointer<CMonstorUnit>(self.address)->currentUnit;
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
            int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            int n12 = currentUnit10 * 9;
            int n13 = self.address + n12 * 144 + n4 + 0x55250;
            int monDmgStatic = w.monDmgStatic;
            CWeaponElement_Set(CWeaponElFx + monDmgStatic * 1984, n13, n13, f2, weaponHave.address, Member(MonsterSlot, radius, currentUnit10 * 400 + self.address + 0x1e414));
            int monDmgStatic2 = w.monDmgStatic;
            if (monDmgStatic2 >= 3)
                w.monDmgStatic = 0;
            else
                w.monDmgStatic = monDmgStatic2 + 1;
        }
        Float f2 = 100.0f * Float(rand()) / 2.1474836e+09f;
        if (Member(MonsterUnitWork, hitStatus, Pointer<CMonstorUnit>(self.address)->currentUnit * 1296 + self.address + 0x55754) & 32)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 10.0f)
            {
                int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                if (f2 < Float(Member(MonsterSlot, statusChance, currentUnit10 * 400 + self.address + 0x1e4ae)))
                {
                    Member(MonsterSlot, timer0C, currentUnit10 * 400 + self.address + 0x1e3dc) = 180;
                    Member(MonsterSlot, timer14, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3e4) = 0;
                    goto L1;
                }
            }
            if (tagKind == -1)
                n2 = 1;
        }
    L1:
        if (Member(MonsterUnitWork, hitStatus, Pointer<CMonstorUnit>(self.address)->currentUnit * 1296 + self.address + 0x55754) & 64)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 4.0f)
            {
                int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                if (f2 < Float(Member(MonsterSlot, statusChance, currentUnit10 * 400 + self.address + 0x1e4ae)))
                {
                    if (Member(MonsterSlot, timer08, currentUnit10 * 400 + self.address + 0x1e3d8) > 0)
                    {
                        Member(MonsterSlot, timer08, currentUnit10 * 400 + self.address + 0x1e3d8) = 0;
                        goto L2;
                    }
                    Member(MonsterSlot, timer08, currentUnit10 * 400 + self.address + 0x1e3d8) = 300;
                    Member(MonsterSlot, timer0C, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3dc) = 0;
                    Member(MonsterSlot, timer14, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3e4) = 0;
                    Member(MonsterSlot, bin2, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3e0) = 0;
                    Member(MonsterSlot, move, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e450) = 0.0f;
                    goto L2;
                }
            }
            if (tagKind == -1)
                n2 = 1;
        }
    L2:
        int currentUnit10 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        int statusChance = Member(MonsterSlot, statusChance, currentUnit10 * 400 + self.address + 0x1e4ae);
        Float f3;
        if (!statusChance)
            f3 = 100.0f;
        else
            f3 = 0.0f;
        if (Pointer<CollisionEntry>(n5)->attribute & 512)
        {
            if (f3 < Float(statusChance))
            {
                if (!Member(MonsterSlot, timer08, currentUnit10 * 400 + self.address + 0x1e3d8) && !Member(MonsterSlot, bin2, currentUnit10 * 400 + self.address + 0x1e3e0))
                {
                    Member(MonsterSlot, timer0C, currentUnit10 * 400 + self.address + 0x1e3dc) = 180;
                    Member(MonsterSlot, timer14, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3e4) = 0;
                }
            }
            else if (tagKind == -1)
                n2 = 1;
        }
        if (Pointer<CollisionEntry>(n5)->attribute & 256)
        {
            int currentUnit11 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            if (f3 < Float(Member(MonsterSlot, statusChance, currentUnit11 * 400 + self.address + 0x1e4ae)))
            {
                if (Member(MonsterSlot, timer08, currentUnit11 * 400 + self.address + 0x1e3d8) <= 0)
                {
                    Member(MonsterSlot, timer08, currentUnit11 * 400 + self.address + 0x1e3d8) = 300;
                    Member(MonsterSlot, timer0C, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3dc) = 0;
                    Member(MonsterSlot, timer14, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3e4) = 0;
                    Member(MonsterSlot, bin2, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3e0) = 0;
                    Member(MonsterSlot, move, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e450) = 0.0f;
                }
                else
                    Member(MonsterSlot, timer08, currentUnit11 * 400 + self.address + 0x1e3d8) = 0;
            }
            else if (tagKind == -1)
                n2 = 1;
        }
        if (Pointer<CollisionEntry>(n5)->attribute & 2048)
        {
            int currentUnit11 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            if (f3 < Float(Member(MonsterSlot, statusChance, currentUnit11 * 400 + self.address + 0x1e4ae)))
            {
                if (!Member(MonsterSlot, timer08, currentUnit11 * 400 + self.address + 0x1e3d8) && !Member(MonsterSlot, timer0C, currentUnit11 * 400 + self.address + 0x1e3dc) && !Member(MonsterSlot, bin2, currentUnit11 * 400 + self.address + 0x1e3e0))
                    Member(MonsterSlot, timer14, currentUnit11 * 400 + self.address + 0x1e3e4) = 180;
            }
            else if (tagKind == -1)
                n2 = 1;
        }
        Float f4 = Float(collisionEntry2->word34);
        if (tagKind == 1 || tagKind == 3 || tagKind == 5)
        {
            sceVu0CopyVector(vector12, AddressOf(CharaMain, posX));
            Float distVector2 = DistVector2(vector12, collisionEntry2);
            if (distVector2 <= 20.0f)
            {
                f4 *= 1.5f;
                printf(0x29cf78 /* "c_dist = %.3f\n" */, 0);
            }
            if (distVector2 >= 50.0f)
            {
                Float f5 = (100.0f - (distVector2 - 50.0f)) / 100.0f;
                if (f5 < 0.5f)
                    f5 = 0.5f;
                f4 *= f5;
                printf(0x29cf78 /* "c_dist = %.3f\n" */, fptodp(f5));
            }
        }
        uint32_t currentUnit11 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        Float f5 = Float(Member(MonsterSlot, half090, currentUnit11 * 400 + self.address + 124000));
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
            f6 = (f6 + f8) * (0.01f * Float(Pointer<CMonstorUnit>(self.address)->slots[int(currentUnit11)].halves02A[weaponHave.address]));
            if (f6 <= 0.0f && f7 > 0.0f)
                n2 = 1;
        }
        int word64 = collisionEntry2->word64;
        if (word64)
            f6 += f6 * (0.015f * Float(int8_t(*Pointer<uint8_t>(word64 + Member(MonsterSlot, half028, currentUnit11 * 400 + self.address + 0x1e3f8)))));
        if (tagKind != -1)
        {
            Float f7 = f6;
            f6 = f6 / 100.0f * Float(Pointer<CMonstorUnit>(self.address)->work[int(currentUnit11)].charRate[n3 * 6 + tagKind]);
            if (f6 <= 0.0f)
                f6 = 0.0f;
            if (f6 <= 0.0f && f7 > 0.0f)
                n2 = 1;
        }
        int word68 = w.dunCollision->entries[i].word68;
        if (word68 != -1 && Member(MonsterSlot, half028, currentUnit11 * 400 + self.address + 0x1e3f8) != word68)
        {
            f6 = 0.0f;
            n2 = 1;
        }
        if (Member(MonsterSlot, bin2, currentUnit11 * 400 + self.address + 0x1e3e0) > 0)
            f6 /= 2.0f;
        if (tagKind == -1)
            f6 *= 0.01f * Float(Member(MonsterSlot, half0DC, currentUnit11 * 400 + self.address + 0x1e4ac));
        if (f6 <= 0.0f)
            f6 = 0.0f;
        int fptosi2 = fptosi(f6);
        int i3 = fptosi2;
        if (f6 - Float(fptosi2) > 0.0f)
            i3++;
        if (Member(MonsterUnitWork, hitStatus, currentUnit11 * 1296 + self.address + 0x55754) & 1024 && f6 >= 100.0f)
        {
            uint32_t dunStatus = w.dunStatus.address;
            if (int16_t(*Pointer<uint16_t>(tagKind * 2 + dunStatus + 18)) > 0)
            {
                Float f7 = 0.01f * f6;
                fptosi(f7);
                CUserStatus_AddNowLife(dunStatus, tagKind, int16_t(fptosi(f7)), 255.0f);
            }
        }
        int currentUnit12 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterUnitWork, hitStatus, currentUnit12 * 1296 + self.address + 0x55754) & 4096 && Member(MonsterSlot, half040, currentUnit12 * 400 + self.address + 0x1e410) != 2 && 100.0f * Float(rand()) / 2.1474836e+09f < 1.0f)
            i3 = Member(MonsterSlot, life, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3f4);
        if (i3 > 0 && (!tagKind || tagKind == 2 || tagKind == 4) && int(weaponHave.address) >= 0 && int(weaponHave.address) < 5)
            SndSePlay(int(AddressOf(weaponHave, attach[1].vsValues[8]).address), -1, 0);
        btActStatus().wordA8 = tagKind;
        int currentUnit13 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        int life = Member(MonsterSlot, life, currentUnit13 * 400 + self.address + 0x1e3f4);
        int n12 = portSite(0x1dc3f4, {{2, life}, {20, i3}}, 20);
        Member(MonsterSlot, life, currentUnit13 * 400 + self.address + 0x1e3f4) = life - n12;
        int currentUnit14 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, life, currentUnit14 * 400 + self.address + 0x1e3f4) <= 0)
        {
            Member(MonsterSlot, killedBy, currentUnit14 * 400 + self.address + 0x1e3d4) = tagKind;
            Member(MonsterSlot, life, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3f4) = 0;
            Pointer<CMonstorUnit>(self.address)->liveCount--;
            n = 2;
            CDngStatusData_AddKills.from(0x1dc484, self.address, tagKind)(w.dunStatus);
            int currentUnit15 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            if (Member(MonsterSlot, half0F6, currentUnit15 * 400 + self.address + 0x1e4c6) != -1)
                Member(MonsterSlot, half0F8, currentUnit15 * 400 + self.address + 0x1e4c8) = 1;
        }
        if (!n2)
        {
            Member(MonsterSlot, flashR, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e500) = 255.0f;
            Member(MonsterSlot, flashG, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e504) = 0.0f;
            Member(MonsterSlot, flashB, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e508) = 0.0f;
            Member(MonsterSlot, pallet, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e534) = 1;
            Member(MonsterSlot, pulseStep, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e538) = 0.08f;
            Member(MonsterSlot, pulse, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e53c) = 0.0f;
            int currentUnit15 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            int n13 = currentUnit15 * 9;
            HitValueEntry(w.dunHitValues, self.address + n13 * 144 + n4 + 0x55250, n12, 0, 0);
            SndSePlay(160, -1, 0);
        }
        else
        {
            int currentUnit15 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            int n13 = currentUnit15 * 9;
            HitValueEntry(w.dunHitValues, self.address + n13 * 144 + n4 + 0x55250, 0, -1, 0);
            Member(MonsterSlot, flashR, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e500) = 255.0f;
            Member(MonsterSlot, flashG, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e504) = 255.0f;
            Member(MonsterSlot, flashB, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e508) = 255.0f;
            Member(MonsterSlot, pallet, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e534) = 1;
            Member(MonsterSlot, pulseStep, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e538) = 0.08f;
            Member(MonsterSlot, pulse, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e53c) = 0.0f;
            SndSePlay(159, -1, 0);
        }
        Pointer<CollisionEntry> dunCollision = w.dunCollision.as<CollisionEntry>();
        if (dunCollision[i].targetMask != 3)
            Pointer<CCollisionData>(dunCollision.address)->used[i] = 0;
        if (n == 2)
            return 2;
        return n;
    }

    // int CRandomItem::CheckPosition(): whether a random item's place is free.
    DC_FUNCTION(0x1d6fa0, "CheckPosition__11CRandomItemFv", int, CRandomItem_CheckPosition, (Pointer<CRandomItem> self))
    {
        Frame<0xd0> frame;
        Pointer<FVector> vector(frame + 0xc0);
        World &w = world();
        int i = 0;
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        for (int i2 = 0; turn(i2 < 32); i2++)
        {
            if (self->kinds[i2] != -1 && self->states[i2] == 1)
            {
                int n = int(AddressOf(self, places[i2]).address);
                self->dists[i2] = DistVector2(n, vector);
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
        Pointer<FVector> vector2(frame + 0x70);
        World &w = world();
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        int i = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
            checkViewLevelFrame->inView[i2] = -1;
        for (int i2 = 0; turn(i2 < 16); i2++)
        {
            checkViewLevelFrame->levels[i2] = -1;
            Member(MonsterSlot, woken, uint32_t(i2 * 400 + self + 0x1e4b8)) = 0;
            if (Pointer<MonsterSlot>(i2 * 400 + self + 0x1e3d0)->state != -1 && Member(MonsterSlot, mimicState, uint32_t(i2 * 400 + self + 0x1e4a4)))
            {
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i2 * 13584 + 0x1fd70))->getPositionPtr, self + i2 * 13584 + 0x1fcd0, vector2);
                vector2->w = 1.0f;
                vector->w = 1.0f;
                Float distVector2 = DistVector2(vector, vector2);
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
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        World &w = world();
        copyBytes(vector2, 0x27eb00, 16);
        for (int i = 0; turn(i < 16); i++)
        {
            int states = self->states[i];
            if (states && states != -1 && states != 3 && states == 2)
            {
                int n = int(AddressOf(self, frames[i]).address);
                sceVu0CopyVector(vector, n + 544);
                int itemThrowStep = ItemThrowStep(vector, AddressOf(self, throwVecs[i]));
                CFrame_SetPosition(n, vector);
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
                                    CCollisionData_Set(w.dunCollision, vector, 2, 5, 8.0f, 1.0f, 2, 2, 512, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                                if (cashItems == 166)
                                {
                                    CCollisionData_Set(w.dunCollision, vector, 2, 5, 8.0f, 1.0f, 2, 2, 256, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                                if (cashItems == 167)
                                {
                                    CCollisionData_Set(w.dunCollision, vector, 8, 5, 8.0f, 1.0f, 2, 2, 2048, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                                if (cashItems == 160)
                                {
                                    CCollisionData_Set(w.dunCollision, vector, 8, 5, 8.0f, 1.0f, 2, 2, 0, 0);
                                    CMainItemModel_DeleteModel(self, i);
                                    goto L1;
                                }
                            }
                            int n2 = w.dunNumber + 1;
                            SetBombEffect(vector, 3, n2 * 30, 1.0f);
                            CMainItemModel_DeleteModel(self, i);
                        }
                        else
                        {
                            SndSePlay(105, -1, 0);
                            SndSePlay(108, -1, 0);
                            CSHOT_EFFECT_Set(0x1e83900, vector, vector2, -1, -1, 0, 0, -1);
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
                        CSHOT_EFFECT_Set(n2, vector, vector2, -1, -1, 0, 0, -1);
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
        copyBlock(AddressOf(monsterModel, charas[0].texAnime), AddressOf(self, baseModels[a1].charas[0].texAnime), 496, 8);
        monsterModel->charas[0].frameData = self->baseModels[a1].charas[0].frameData;
        monsterModel->charas[0].shadowFrameData = self->baseModels[a1].charas[0].shadowFrameData;
        copyBlock(AddressOf(monsterModel, charas[0].gap2D4[12]), AddressOf(self, baseModels[a1].charas[0].gap2D4[12]), 128, 32);
        copyBlock(AddressOf(monsterModel, charas[0].gap35C[4]), AddressOf(self, baseModels[a1].charas[0].gap35C[4]), 128, 32);
        copyBlock(AddressOf(monsterModel, charas[0].motionKeyStart[0]), AddressOf(self, baseModels[a1].charas[0].motionKeyStart[0]), 32, 8);
        copyBlock(AddressOf(monsterModel, charas[0].motionKeyEnd[0]), AddressOf(self, baseModels[a1].charas[0].motionKeyEnd[0]), 32, 8);
        copyBlock(AddressOf(monsterModel, charas[0].gap420[0]), AddressOf(self, baseModels[a1].charas[0].gap420[0]), 1024, 8);
        copyBlock(AddressOf(monsterModel, charas[0].gap420[1024]), AddressOf(self, baseModels[a1].charas[0].gap420[1024]), 1024, 8);
        copyBlock(AddressOf(monsterModel, charas[0].motionTypes[0]), AddressOf(self, baseModels[a1].charas[0].motionTypes[0]), 32, 8);
        copyBlock(AddressOf(monsterModel, charas[0].shadowMotionTypes[0]), AddressOf(self, baseModels[a1].charas[0].shadowMotionTypes[0]), 32, 8);
        monsterModel->charas[0].motionOverride = self->baseModels[a1].charas[0].motionOverride;
        monsterModel->charas[0].motionFlags = self->baseModels[a1].charas[0].motionFlags;
        monsterModel->charas[0].motionNo = self->baseModels[a1].charas[0].motionNo;
        monsterModel->charas[0].wordC6C = self->baseModels[a1].charas[0].wordC6C;
        monsterModel->charas[0].motionState = self->baseModels[a1].charas[0].motionState;
        monsterModel->charas[0].cloths = self->baseModels[a1].charas[0].cloths;
        copyBlock(AddressOf(monsterModel, charas[0].clothSlots[0]), AddressOf(self, baseModels[a1].charas[0].clothSlots[0]), 32, 8);
        monsterModel->charas[0].clothWind = self->baseModels[a1].charas[0].clothWind;
        monsterModel->charas[0].lightDim = self->baseModels[a1].charas[0].lightDim;
        monsterModel->charas[0].tintTarget = self->baseModels[a1].charas[0].tintTarget;
        copyBlock(AddressOf(monsterModel, charas[0].tintColors[0]), AddressOf(self, baseModels[a1].charas[0].tintColors[0]), 32, 8);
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
        copyBlock(AddressOf(monsterModel, charas[0].pointLights[0]), AddressOf(self, baseModels[a1].charas[0].pointLights[0]), 96, 8);
        copyBlock(AddressOf(monsterModel, charas[0].footSounds[0]), AddressOf(self, baseModels[a1].charas[0].footSounds[0]), 120, 8);
        monsterModel->charas[0].footSoundId = self->baseModels[a1].charas[0].footSoundId;
        monsterModel->charas[0].footSoundOn = self->baseModels[a1].charas[0].footSoundOn;
        monsterModel->charas[0].footSoundWait = self->baseModels[a1].charas[0].footSoundWait;
        monsterModel->charas[0].eventsOn = self->baseModels[a1].charas[0].eventsOn;
        copyBlock(AddressOf(monsterModel, charas[0].events[0]), AddressOf(self, baseModels[a1].charas[0].events[0]), 640, 8);
        int i = int(AddressOf(self, baseModels[a1].charas[0].slots1068[0]).address);
        int i2 = int(AddressOf(monsterModel, charas[0].slots1068[0]).address);
        int i3 = 40;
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
        int n = self.address + self->currentUnit * 13584;
        Member(MonsterModel, charas[0].motionTypes[0], uint32_t(n + 0x208f0)) = Pointer<MotionSlot>(n + 0x1ffb0);
        Pointer<MonsterModel> monsterModel2 = AddressOf(self, units[self->currentUnit]);
        callAt<void>(monsterModel2->charas[0].vtable->setPositionPtr, monsterModel2, a2, i);
        Pointer<MonsterModel> monsterModel3 = AddressOf(self, units[self->currentUnit]);
        callAt<void>(monsterModel3->charas[0].vtable->setRotationXyz, monsterModel3, Float(0.0f), Float(0.0f), Float(0.0f));
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        if (dunStatus->dungeon == 3 && dunStatus->floor == 17 && self->currentUnit == 1)
            InitBee(self->units[1].charas[0].rootFrame, 15);
        self->slots[self->currentUnit].partCount = 0;
        for (int i4 = 0; turn(i4 < 3); i4++)
        {
            if (self->params[a1].partNames[i4].name[0])
            {
                int n2 = (i4 + 1) * 4528;
                Pointer<CCharacter> character2(self.address + self->currentUnit * 13584 + n2 + 0x1fcd0);
                CObject_assign(character2, self.address + a1 * 13584 + n2 + 160);
                character2->bodyRadius = self->baseModels[a1].charas[i4 + 1].bodyRadius;
                character2->shopTalkScale = self->baseModels[a1].charas[i4 + 1].shopTalkScale;
                character2->bodySizeC = self->baseModels[a1].charas[i4 + 1].bodySizeC;
                character2->rootFrame = self->baseModels[a1].charas[i4 + 1].rootFrame;
                character2->partFrame = self->baseModels[a1].charas[i4 + 1].partFrame;
                character2->texName0 = self->baseModels[a1].charas[i4 + 1].texName0;
                character2->texName1 = self->baseModels[a1].charas[i4 + 1].texName1;
                character2->texName2 = self->baseModels[a1].charas[i4 + 1].texName2;
                character2->texName3 = self->baseModels[a1].charas[i4 + 1].texName3;
                character2->infoCopy = self->baseModels[a1].charas[i4 + 1].infoCopy;
                character2->infoSize = self->baseModels[a1].charas[i4 + 1].infoSize;
                copyBlock(AddressOf(character2, texAnime), AddressOf(self, baseModels[a1].charas[i4 + 1].texAnime), 496, 8);
                character2->frameData = self->baseModels[a1].charas[i4 + 1].frameData;
                character2->shadowFrameData = self->baseModels[a1].charas[i4 + 1].shadowFrameData;
                copyBlock(AddressOf(character2, gap2D4[12]), AddressOf(self, baseModels[a1].charas[i4 + 1].gap2D4[12]), 128, 32);
                copyBlock(AddressOf(character2, gap35C[4]), AddressOf(self, baseModels[a1].charas[i4 + 1].gap35C[4]), 128, 32);
                copyBlock(AddressOf(character2, motionKeyStart[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].motionKeyStart[0]), 32, 8);
                copyBlock(AddressOf(character2, motionKeyEnd[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].motionKeyEnd[0]), 32, 8);
                copyBlock(AddressOf(character2, gap420[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].gap420[0]), 1024, 8);
                copyBlock(AddressOf(character2, gap420[1024]), AddressOf(self, baseModels[a1].charas[i4 + 1].gap420[1024]), 1024, 8);
                copyBlock(AddressOf(character2, motionTypes[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].motionTypes[0]), 32, 8);
                copyBlock(AddressOf(character2, shadowMotionTypes[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].shadowMotionTypes[0]), 32, 8);
                character2->motionOverride = self->baseModels[a1].charas[i4 + 1].motionOverride;
                character2->motionFlags = self->baseModels[a1].charas[i4 + 1].motionFlags;
                character2->motionNo = self->baseModels[a1].charas[i4 + 1].motionNo;
                character2->wordC6C = self->baseModels[a1].charas[i4 + 1].wordC6C;
                character2->motionState = self->baseModels[a1].charas[i4 + 1].motionState;
                character2->cloths = self->baseModels[a1].charas[i4 + 1].cloths;
                copyBlock(AddressOf(character2, clothSlots[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].clothSlots[0]), 32, 8);
                character2->clothWind = self->baseModels[a1].charas[i4 + 1].clothWind;
                character2->lightDim = self->baseModels[a1].charas[i4 + 1].lightDim;
                character2->tintTarget = self->baseModels[a1].charas[i4 + 1].tintTarget;
                copyBlock(AddressOf(character2, tintColors[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].tintColors[0]), 32, 8);
                Float tint4 = self->baseModels[a1].charas[i4 + 1].tint[1];
                Float tint5 = self->baseModels[a1].charas[i4 + 1].tint[2];
                Float tint6 = self->baseModels[a1].charas[i4 + 1].tint[3];
                character2->tint[0] = self->baseModels[a1].charas[i4 + 1].tint[0];
                character2->tint[1] = tint4;
                character2->tint[2] = tint5;
                character2->tint[3] = tint6;
                character2->ambientAddR = self->baseModels[a1].charas[i4 + 1].ambientAddR;
                character2->ambientAddG = self->baseModels[a1].charas[i4 + 1].ambientAddG;
                character2->ambientAddB = self->baseModels[a1].charas[i4 + 1].ambientAddB;
                character2->ambientAlpha = self->baseModels[a1].charas[i4 + 1].ambientAlpha;
                character2->lightScale = self->baseModels[a1].charas[i4 + 1].lightScale;
                character2->wordCF4 = self->baseModels[a1].charas[i4 + 1].wordCF4;
                character2->wordCF8 = self->baseModels[a1].charas[i4 + 1].wordCF8;
                character2->lightScaleMin = self->baseModels[a1].charas[i4 + 1].lightScaleMin;
                copyBlock(AddressOf(character2, pointLights[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].pointLights[0]), 96, 8);
                copyBlock(AddressOf(character2, footSounds[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].footSounds[0]), 120, 8);
                character2->footSoundId = self->baseModels[a1].charas[i4 + 1].footSoundId;
                character2->footSoundOn = self->baseModels[a1].charas[i4 + 1].footSoundOn;
                character2->footSoundWait = self->baseModels[a1].charas[i4 + 1].footSoundWait;
                character2->eventsOn = self->baseModels[a1].charas[i4 + 1].eventsOn;
                copyBlock(AddressOf(character2, events[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].events[0]), 640, 8);
                copyBlock(AddressOf(character2, slots1068[0]), AddressOf(self, baseModels[a1].charas[i4 + 1].slots1068[0]), 320, 8);
                int n3 = self.address + self->currentUnit * 13584;
                Element(CCharacter, motionTypes, uint32_t(i4 * 4528 + n3 + 0x21aa0)) = Pointer<MotionSlot>(n3 + n2 + 0x1ffb0);
                int n4 = self->currentUnit * 13584 + self.address;
                CFrame_SetParent(Member(CCharacter, rootFrame, uint32_t(i4 * 4528 + n4 + 0x20f3c)), Member(MonsterModel, charas[0].rootFrame, uint32_t(n4 + 0x1fd8c)));
                int currentUnit3 = self->currentUnit;
                self->slots[currentUnit3].partCount++;
            }
        }
        self->slots[self->currentUnit].state = 1;
        self->slots[self->currentUnit].baseModel = a1;
        self->slots[self->currentUnit].maxLife = self->params[a1].life;
        self->slots[self->currentUnit].life = self->params[a1].life;
        self->slots[self->currentUnit].half028 = uint16_t(self->params[a1].half054);
        for (int i4 = 0; turn(i4 < 5); i4++)
            self->slots[self->currentUnit].halves02A[i4] = uint16_t(self->params[a1].halves056[i4]);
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
        for (int i4 = 0; turn(i4 < 16); i4++)
        {
            for (int i5 = 0; turn(i5 < 6); i5++)
                self->work[self->currentUnit].charRate[i5 + i4 * 6] = self->params[a1].halves08A[i5];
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
        for (int i4 = 0; turn(i4 < 3); i4++)
            self->guards[self->currentUnit].used[i4] = 0;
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
        sceVu0CopyVector(vector, a1);
        vector4->x = vector->x + a2->x;
        vector4->y = vector->y + a2->y;
        vector4->z = vector->z + a2->z;
        a2->w = 1.0f;
        sceVu0Normalize(vector6, a2);
        vector6->y = 1.0f;
        sceVu0CopyVector(vector7, vector4);
        sceVu0CopyVector(vector8, vector4);
        uint64_t heights45 = unitCharaHitHeights().heights45;
        copyBytes(AddressOf(unitMoveCheckFrame, heights[0]), 0x27eb70, 16);
        *Pointer<uint64_t>(int(AddressOf(unitMoveCheckFrame, heights[4]).address)) = heights45;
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
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i * 13584 + 0x1fd70))->getPositionPtr, self + i * 13584 + 0x1fcd0, vector2, i * 5);
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i * 13584 + 0x1fd70))->getPositionPtr, self + i * 13584 + 0x1fcd0, vector3);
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
                            sceVu0Normalize(vector5, vector5);
                            if (sceVu0InnerProduct(vector6, vector5) > 0.33333334f)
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
                        sceVu0CopyVector(vector2, n);
                        sceVu0CopyVector(vector3, n);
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
                                sceVu0Normalize(vector5, vector5);
                                if (sceVu0InnerProduct(vector6, vector5) > 0.33333334f)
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
    DC_FUNCTION(0x1d8cd0, "DrawMonstor__12CMonstorUnitFv", void, CMonstorUnit_DrawMonstor, (Pointer<MonsterModel> self))
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        copyBytes(vector, 0x291800, 16);
        MGGetAmbient(vector2);
        CTextureManager_ReloadTexture(TexManager, 0, 42);
        for (int i = 0; turn(i < 16); i++)
        {
            if (Pointer<MonsterSlot>(i * 400 + self.address + 0x1e3d0)->state == 2 && Member(MonsterSlot, mimicState, i * 400 + self.address + 0x1e4a4))
            {
                Pointer<CMonstorUnit>(self.address)->currentUnit = i;
                CCharacter_TextureAnime(self.address + i * 13584 + 0x1fcd0, 42);
                CMonstorUnit_PalletSet(self);
                if (Pointer<CMonstorUnit>(self.address)->stepHeld || Member(MonsterSlot, timer08, i * 400 + self.address + 0x1e3d8) > 0)
                {
                    Member(MonsterModel, charas[0].motionNo, i * 13584 + self.address + 0x20938) = Member(MonsterModel, charas[0].motionNo, i * 13584 + self.address + 0x20938);
                    Member(MonsterModel, charas[0].motionFlags, i * 13584 + self.address + 0x20934) = 1;
                    Member(MonsterModel, charas[0].motionOverride, i * 13584 + self.address + 0x20930) = -1.0f;
                    for (int i2 = 0; turn(i2 < Member(MonsterSlot, partCount, i * 400 + self.address + 0x1e484)); i2++)
                    {
                        if (Member(CCharacter, rootFrame, i2 * 4528 + (i * 13584 + self.address) + 0x20f3c))
                        {
                            Member(CCharacter, motionNo, i2 * 4528 + (i * 13584 + self.address) + 0x21ae8) = Member(CCharacter, motionNo, i2 * 4528 + (i * 13584 + self.address) + 0x21ae8);
                            Member(CCharacter, motionFlags, i2 * 4528 + (i * 13584 + self.address) + 0x21ae4) = 1;
                            Member(CCharacter, motionOverride, i2 * 4528 + (i * 13584 + self.address) + 0x21ae0) = -1.0f;
                        }
                    }
                }
                callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + i * 13584 + 0x1fd70)->step, self.address + i * 13584 + 0x1fcd0);
                callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + i * 13584 + 0x1fd70)->draw, self.address + i * 13584 + 0x1fcd0);
                for (int i2 = 0; turn(i2 < Member(MonsterSlot, partCount, i * 400 + self.address + 0x1e484)); i2++)
                {
                    if (Member(CCharacter, rootFrame, i2 * 4528 + (i * 13584 + self.address) + 0x20f3c))
                        callAt<void>(Member(CCharacter, vtable, self.address + i * 13584 + (i2 + 1) * 4528 + 0x1fd70)->step, self.address + i * 13584 + (i2 + 1) * 4528 + 0x1fcd0);
                }
                Pointer<CDngStatusData> dunStatus = world().dunStatus;
                if (dunStatus->dungeon == 3 && dunStatus->floor == 17 && i == 1)
                    DrawBee(Member(MonsterModel, charas[0].rootFrame, i * 13584 + self.address + 0x1fd8c), 15);
                MGSetAmbient(vector2);
                for (int i2 = 0; turn(i2 < 16); i2++)
                {
                    if (Element(MonsterUnitWork, used, i2 * 4 + (i * 1296 + self.address) + 0x55450))
                        CFrame_GetWorldPosition(Element(MonsterUnitWork, frame, i2 * 4 + (i * 1296 + self.address) + 0x55350), i * 1296 + self.address + (i2 << 4) + 0x55250, vector);
                }
                for (int i2 = 0; turn(i2 < 16); i2++)
                {
                    if (Element(DamageCols, used, i2 * 4 + (i * 848 + self.address) + 0x5a650))
                        CFrame_GetWorldPosition(Element(DamageCols, frame, i2 * 4 + (i * 848 + self.address) + 0x5a450), i * 848 + self.address + (i2 << 4) + 0x5a350, vector);
                }
                if (Member(MonsterShot, state, i * 48 + self.address + 0x5ff74) == 1)
                {
                    CFrame_GetWorldPosition(Member(MonsterShot, frame, i * 48 + self.address + 0x5ff70), i * 48 + self.address + 0x5ff60, vector);
                    Member(MonsterShot, state, i * 48 + self.address + 0x5ff74) = 2;
                }
                if (Member(MonsterShot, state, i * 48 + self.address + 0x60274) == 1)
                {
                    CFrame_GetWorldPosition(Member(MonsterShot, frame, i * 48 + self.address + 0x60270), i * 48 + self.address + 0x60260, vector);
                    Member(MonsterShot, state, i * 48 + self.address + 0x60274) = 2;
                }
                int lockOnTrg = Member(MonsterSlot, lockOnTrg, i * 400 + self.address + 0x1e4cc);
                if (lockOnTrg)
                    CFrame_GetWorldPosition(lockOnTrg, i * 400 + self.address + 0x1e4d0, vector);
                for (int i2 = 0; turn(i2 < Member(MoveCols, count, i * 352 + self.address + 0x5d9a0)); i2++)
                {
                    int frame2 = Element(MoveCols, frame, i2 * 4 + (i * 352 + self.address) + 0x5d910).address;
                    if (!frame2)
                        break;
                    CFrame_GetWorldPosition(frame2, i * 352 + self.address + (i2 << 4) + 0x5d850, vector);
                }
            }
        }
    }

    // void CMonstorUnit::DrawMapSymbol(float *): the dungeon's monsters drawn on the minimap.
    DC_FUNCTION(0x1d7aa0, "DrawMapSymbol__12CMonstorUnitFPf", void, CMonstorUnit_DrawMapSymbol, (int self, int a1))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x50);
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
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(self + i * 13584 + 0x1fd70))->getPositionPtr, self + i * 13584 + 0x1fcd0, vector);
                    Float f2 = 0.1f * vector->x;
                    fptosi(f2);
                    Float f3 = 0.1f * vector->z;
                    fptosi(f3);
                    set2DSprite(0, texture2, Rect(fptosi(f2) + 384, fptosi(f3) + 68, 8, 8), Rect(72, 96, 8, 8));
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
        sceVu0CopyVector(AddressOf(self, throwVecs[freeModelNo]), a3);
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
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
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
                            sceVu0CopyVector(vector, n + 544);
                            CFrame_GetRotation(n, vector2);
                            CFrame_SetPosition(self->cashFrames[int(self->cashes[i])], vector);
                            CFrame_SetRotation(self->cashFrames[int(self->cashes[i])], vector2->x, vector2->y, vector2->z);
                            CFrame_SetReference(self->cashFrames[int(self->cashes[i])], frame2);
                            MGDraw(self->cashFrames[int(self->cashes[i])]);
                        }
                    }
                    else
                    {
                        CTextureManager_ReloadTexture(TexManager, 0, self->cashes[i] + 56);
                        int n = int(AddressOf(self, frames[i]).address);
                        sceVu0CopyVector(vector, n + 544);
                        CFrame_GetRotation(n, vector2);
                        CFrame_SetPosition(n, vector);
                        CFrame_SetPosition(self->cashFrames[int(self->cashes[i])], vector);
                        CFrame_SetRotation(self->cashFrames[int(self->cashes[i])], vector2->x, vector2->y, vector2->z);
                        CFrame_DeleteReference(self->cashFrames[int(self->cashes[i])]);
                        MGDraw(self->cashFrames[int(self->cashes[i])]);
                    }
                }
                else
                {
                    CTextureManager_ReloadTexture(TexManager, 0, self->cashes[i] + 56);
                    CFrame_DeleteReference(self->cashFrames[int(self->cashes[i])]);
                    int n = int(AddressOf(self, frames[i]).address);
                    sceVu0CopyVector(vector, n + 544);
                    CFrame_GetRotation(n, vector2);
                    CFrame_SetPosition(self->cashFrames[int(self->cashes[i])], vector);
                    CFrame_SetRotation(self->cashFrames[int(self->cashes[i])], vector2->x, vector2->y, vector2->z);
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
        Pointer<FVector> vector(frame + 0x20);
        copyBytes(vector, 0x27eb30, 16);
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        self->holdFrames = a1;
        self->pairFade = a2;
        self->fade = 255.0f;
        self->holdCount = 0;
        self->fadeFall = a3;
        CFrame_GetWorldPosition(self->frameA, AddressOf(self, pairs[int(self->head)]), vector);
        CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, vector);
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
        Pointer<FVector> vector(frame + 0x20);
        copyBytes(vector, 0x27eb40, 16);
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
            CFrame_GetWorldPosition(self->frameA, AddressOf(self, pairs[int(self->head)]), vector);
            CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, vector);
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
        Pointer<int> value(frame + 0x70);
        Pointer<int> value2(frame + 0x80);
        Pointer<int> value3(frame + 0x90);
        Pointer<int> value4(frame + 0xa0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xb0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xb8);
        Pointer<uint8_t> bytes(frame + 0xb8);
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
        MGSetGsZBUF(bytes);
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
            if (self->pairLive[i] && self->pairLive[n] && MGRotTransPers(value, AddressOf(self, pairs[n]), 0) && MGRotTransPers(value2, self.address + (((n << 1) + 1) << 4) + 16, 0) && MGRotTransPers(value3, AddressOf(self, pairs[i]), 0) && MGRotTransPers(value4, self.address + (((i << 1) + 1) << 4) + 16, 0))
            {
                self->color0Alpha = fptoui(self->pairFades[n]);
                self->color1Alpha = fptoui(self->pairFades[n]);
                self->color2Alpha = fptoui(self->pairFades[i]);
                self->color3Alpha = fptoui(self->pairFades[i]);
                set3DColSprite(0, value, value3, value2, value4, AddressOf(self, gap510[0]), AddressOf(self, gap518[0]), AddressOf(self, gap514[0]), AddressOf(self, gap51C[0]));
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
                sceVu0CopyVector(vector, AddressOf(self, places[i]));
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
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29cef0 /* "itempack" */, -1);
        for (int i = 0; turn(i < 32); i++)
        {
            if (self->kinds[i] != -1 && self->amounts[i] == -1)
            {
                int fptosi2 = fptosi(0.1f * (self->places[i].x - 80.0f));
                int fptosi3 = fptosi(0.1f * (self->places[i].z - 80.0f));
                set2DSprite(0, texture2, Rect(fptosi2 + 388, fptosi3 + 72, 8, 8), Rect(80, 104, 8, 8));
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
        sceVu0CopyVector(AddressOf(self, places[iD]), a1);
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
        sceVu0CopyVector(AddressOf(self, pos[n]), a1);
        self->baseY[n].bits = *Pointer<uint32_t>(a1 + 4);
        self->state[n] = 0;
        self->speed[n] = 0.5f;
        self->phase[n] = 0.0f;
        self->item[n] = a2;
        self->spinAngle = 0.0f;
    }

    // CStealItem::Step(): it calls sceVu0CopyVector, sinf, sceVu0Normalize, sceVu0ScaleVectorXYZ, DistVector.
    DC_FUNCTION(0x1d7600, "Step__10CStealItemFv", void, CStealItem_Step, (Pointer<FVector> self))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        vector->y = 15.0f;
        Float f2 = Pointer<CStealItem>(self.address)->spinAngle + 0.31415927f;
        Pointer<CStealItem>(self.address)->spinAngle = f2;
        if (f2 >= 6.2831855f)
            Pointer<CStealItem>(self.address)->spinAngle -= 6.2831855f;
        for (int i = 0; turn(i < 8); i++)
        {
            int state = Pointer<CStealItem>(self.address)->state[i];
            if (state != -1 && state != 2)
            {
                if (state != 1)
                {
                    if (!state)
                    {
                        Pointer<CStealItem>(self.address)->speed[i] += 0.05f;
                        Float f3 = 12.0f * sinf(Pointer<CStealItem>(self.address)->phase[i]);
                        Member(FVector, y, i * 16 + self.address + 20) = Pointer<CStealItem>(self.address)->baseY[i] + f3;
                        Pointer<CStealItem>(self.address)->phase[i] += 0.034906585f;
                        vector2->x = vector->x - Pointer<FVector>(i * 16 + self.address + 16)->x;
                        vector2->y = vector->y - Member(FVector, y, i * 16 + self.address + 20);
                        vector2->z = vector->z - Member(FVector, z, i * 16 + self.address + 24);
                        vector2->w = 1.0f;
                        sceVu0Normalize(vector2, vector2);
                        sceVu0ScaleVectorXYZ(vector2, vector2, Pointer<CStealItem>(self.address)->speed[i]);
                        Pointer<FVector>(i * 16 + self.address + 16)->x += vector2->x;
                        Member(FVector, y, i * 16 + self.address + 20) += vector2->y;
                        Member(FVector, z, i * 16 + self.address + 24) += vector2->z;
                        if (Pointer<CStealItem>(self.address)->phase[i] >= 1.5707964f)
                            Pointer<CStealItem>(self.address)->state[i] = 1;
                    }
                }
                else if (DistVector2(vector, self.address + i * 16 + 16) <= 5.0f)
                    Pointer<CStealItem>(self.address)->state[i] = 2;
                else
                {
                    Pointer<CStealItem>(self.address)->speed[i] += 0.02f;
                    vector2->x = vector->x - Pointer<FVector>(i * 16 + self.address + 16)->x;
                    vector2->y = vector->y - Member(FVector, y, i * 16 + self.address + 20);
                    vector2->z = vector->z - Member(FVector, z, i * 16 + self.address + 24);
                    vector2->w = 1.0f;
                    sceVu0Normalize(vector2, vector2);
                    sceVu0ScaleVectorXYZ(vector2, vector2, Pointer<CStealItem>(self.address)->speed[i]);
                    Pointer<FVector>(i * 16 + self.address + 16)->x += vector2->x;
                    Member(FVector, y, i * 16 + self.address + 20) += vector2->y;
                    Member(FVector, z, i * 16 + self.address + 24) += vector2->z;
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
    DC_FUNCTION(0x1d7fc0, "ArrangementPos__12CMonstorUnitFP11CDungeonMapiii", void, CMonstorUnit_ArrangementPos, (Pointer<MonsterSlot> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<uint32_t> values(frame + 0xc0);
        for (int i = 0; turn(i < 10); i++)
            values[i] = 0;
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
                SearchiDoPutArea(a1 + 40016, 0, 0, 20, 20, vector);
                if (CDungeonMap_CheckTreasureBox(a1, vector, 20.0f) && CDungeonMap_CheckAtra(a1, vector, 20.0f) && !CDungeonMap_CheckTrapCircle(a1, vector, 20.0f))
                {
                    int n2 = 0;
                    for (int i3 = 0; turn(i3 < 16); i3++)
                    {
                        if (Pointer<MonsterSlot>(i3 * 400 + self.address + 0x1e3d0)->state != -1)
                        {
                            callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + i3 * 13584 + 0x1fd70)->getPositionPtr, self.address + i3 * 13584 + 0x1fcd0, vector2);
                            if (DistVector2(vector2, vector) <= 25.0f)
                                n2 = 1;
                        }
                    }
                    if (!n2)
                    {
                        int i3 = 0;
                        for (int i4 = 0; turn(i4 < 16); i4++)
                        {
                            if (Pointer<MonsterSlot>(i4 * 400 + self.address + 0x1e3d0)->state != -1)
                            {
                                callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + i4 * 13584 + 0x1fd70)->getPositionPtr, self.address + i4 * 13584 + 0x1fcd0, vector2);
                                if (DistVector2(vector2, vector) <= 480.0f)
                                    i3++;
                            }
                        }
                        if (i3 < 3)
                        {
                            int fptosi2 = a3;
                            if (a3 == -1)
                            {
                                int rand2 = rand();
                                fptosi2 = fptosi(Float(Pointer<CMonstorUnit>(self.address)->baseModelCount) * Float(rand2) / 2.1474836e+09f);
                                int half078 = Member(MonsterParams, half078, fptosi2 * 156 + self.address + 0x1dea8);
                                if (half078 && half078 != 3)
                                {
                                    if (values[fptosi2])
                                        continue;
                                    values[fptosi2] = 1;
                                }
                            }
                            CMonstorUnit_SetupViewMonstor(self, fptosi2, vector, -1);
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
    DC_FUNCTION(0x1d83b0, "PalletSet__12CMonstorUnitFv", void, CMonstorUnit_PalletSet, (Pointer<MonsterSlot> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        MGGetAmbient(vector);
        int currentUnit = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, pallet, currentUnit * 400 + self.address + 0x1e534) > 0)
        {
            vector->x = Member(MonsterSlot, colorR, currentUnit * 400 + self.address + 0x1e510);
            vector->y = Member(MonsterSlot, colorG, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e514);
            vector->z = Member(MonsterSlot, colorB, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e518);
        }
        vector->w = Member(MonsterSlot, alphaNow, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e4f0);
        int currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, tintOn, currentUnit2 * 400 + self.address + 0x1e530))
        {
            vector->x = Member(MonsterSlot, tintR, currentUnit2 * 400 + self.address + 0x1e520);
            vector->y = Member(MonsterSlot, tintG, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e524);
            vector->z = Member(MonsterSlot, tintB, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e528);
            Member(MonsterSlot, tintOn, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e530) = 0;
        }
        MGSetAmbient(vector);
    }

    // CMonstorUnit::PalletStep(): it calls MGGetAmbient, sceVu0CopyVector.
    DC_FUNCTION(0x1d8570, "PalletStep__12CMonstorUnitFv", void, CMonstorUnit_PalletStep, (Pointer<MonsterSlot> self))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        int currentUnit = Pointer<CMonstorUnit>(self.address)->currentUnit;
        int alphaWait = Member(MonsterSlot, alphaWait, currentUnit * 400 + self.address + 0x1e4f8);
        if (!alphaWait)
        {
            Member(MonsterSlot, alphaNow, currentUnit * 400 + self.address + 0x1e4f0) -= Member(MonsterSlot, alpha, currentUnit * 400 + self.address + 0x1e4f4);
            int currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            if (Member(MonsterSlot, alphaNow, currentUnit2 * 400 + self.address + 0x1e4f0) <= 0.0f)
                Member(MonsterSlot, alphaNow, currentUnit2 * 400 + self.address + 0x1e4f0) = 0.0f;
            int currentUnit3 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            if (Member(MonsterSlot, alphaNow, currentUnit3 * 400 + self.address + 0x1e4f0) >= 128.0f)
                Member(MonsterSlot, alphaNow, currentUnit3 * 400 + self.address + 0x1e4f0) = 128.0f;
        }
        else
            Member(MonsterSlot, alphaWait, currentUnit * 400 + self.address + 0x1e4f8) = alphaWait - 1;
        int currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        Member(MonsterSlot, shadowOn, currentUnit2 * 400 + self.address + 0x1e4a0) = uint16_t(Member(MonsterSlot, shadowFlag, currentUnit2 * 400 + self.address + 0x1e4a2));
        int currentUnit3 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, alphaNow, currentUnit3 * 400 + self.address + 0x1e4f0) <= 32.0f)
            Member(MonsterSlot, shadowOn, currentUnit3 * 400 + self.address + 0x1e4a0) = 0;
        MGGetAmbient(vector);
        int currentUnit4 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        int n = currentUnit4 * 5;
        sceVu0CopyVector(self.address + n * 80 + 0x1e510, vector);
        int currentUnit5 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, pallet, currentUnit5 * 400 + self.address + 0x1e534) <= 0)
            return;
        Member(MonsterSlot, pulse, currentUnit5 * 400 + self.address + 0x1e53c) += Member(MonsterSlot, pulseStep, currentUnit5 * 400 + self.address + 0x1e538);
        int currentUnit6 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        if (Member(MonsterSlot, pulseStep, currentUnit6 * 400 + self.address + 0x1e538) <= 0.0f)
        {
            if (Member(MonsterSlot, pulse, currentUnit6 * 400 + self.address + 0x1e53c) <= 0.0f)
            {
                Member(MonsterSlot, pulse, currentUnit6 * 400 + self.address + 0x1e53c) = 0.0f;
                int currentUnit7 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                Member(MonsterSlot, pulseStep, currentUnit7 * 400 + self.address + 0x1e538) *= -1.0f;
                int currentUnit8 = Pointer<CMonstorUnit>(self.address)->currentUnit;
                Member(MonsterSlot, pallet, currentUnit8 * 400 + self.address + 0x1e534)--;
            }
        }
        else if (Member(MonsterSlot, pulse, currentUnit6 * 400 + self.address + 0x1e53c) >= 1.0f)
        {
            Member(MonsterSlot, pulse, currentUnit6 * 400 + self.address + 0x1e53c) = 1.0f;
            int currentUnit7 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            Member(MonsterSlot, pulseStep, currentUnit7 * 400 + self.address + 0x1e538) *= -1.0f;
        }
        for (int i = 0; turn(i < 3); i++)
        {
            int currentUnit7 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            *Pointer<uint32_t>(i * 4 + (currentUnit7 * 400 + self.address) + 0x1e510) = (asFloat(*Pointer<uint32_t>(i * 4 + (currentUnit7 * 400 + self.address) + 0x1e510)) + Member(MonsterSlot, pulse, currentUnit7 * 400 + self.address + 0x1e53c) * (asFloat(*Pointer<uint32_t>(i * 4 + (currentUnit7 * 400 + self.address) + 0x1e500)) - asFloat(*Pointer<uint32_t>(i * 4 + (frame + 0) + 32)))).bits;
        }
    }

    // CMonstorUnit::SoundCheck(): it calls SndSeSeqPlayStop, SndGetVolPan, SndSetSeVolf, SndSetSePanf, SndSePlay.
    DC_FUNCTION(0x1d8990, "SoundCheck__12CMonstorUnitFv", void, CMonstorUnit_SoundCheck, (Pointer<MonsterSounds> self))
    {
        Frame<0x70> frame;
        Pointer<MonstorSoundCheckFrame> monstorSoundCheckFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x50);
        Pointer<MonsterModel> monsterModel(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector);
        int currentUnit = Pointer<CMonstorUnit>(self.address)->currentUnit;
        Float motionFrame = Member(MonsterModel, charas[0].motionFrame, currentUnit * 13584 + self.address + 0x1ffc0);
        Float f2 = 50.0f;
        Float f3 = 500.0f;
        if (Member(MonsterSlot, half040, currentUnit * 400 + self.address + 0x1e410) == 2)
        {
            f2 = 350.0f;
            f3 = 1000.0f;
        }
        if (Member(MonsterSounds, loopFrom, currentUnit * 272 + self.address + 0x5ef50) <= motionFrame && Member(MonsterSounds, loopTo, currentUnit * 272 + self.address + 0x5ef54) > motionFrame)
        {
            SndSeSeqPlayStop(Member(MonsterSounds, loopSe, currentUnit * 272 + self.address + 0x5ef5c), Member(MonsterSounds, loopLength, currentUnit * 272 + self.address + 0x5ef58), currentUnit << 1);
            SndGetVolPan(AddressOf(monstorSoundCheckFrame, volume), AddressOf(monstorSoundCheckFrame, pan), vector, f2, f3);
            int currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            SndSetSeVolf(Member(MonsterSounds, loopSe, currentUnit2 * 272 + self.address + 0x5ef5c), monstorSoundCheckFrame->volume, currentUnit2 << 1);
            int currentUnit3 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            SndSetSePanf(Member(MonsterSounds, loopSe, currentUnit3 * 272 + self.address + 0x5ef5c), monstorSoundCheckFrame->pan, currentUnit3 << 1);
        }
        for (int i = 0; turn(i < 16); i++)
        {
            int currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
            int frameWait2 = Element(MonsterSounds, frameWait, i * 4 + (currentUnit2 * 272 + self.address) + 0x5ef10);
            if (frameWait2 > 0)
                Element(MonsterSounds, frameWait, i * 4 + (currentUnit2 * 272 + self.address) + 0x5ef10) = frameWait2 - 1;
            else
            {
                int frameSe = Element(MonsterSounds, frameSe, i * 4 + (currentUnit2 * 272 + self.address) + 0x5eed0);
                if (frameSe != -1 && Element(MonsterSounds, frameFrom, i * 4 + (currentUnit2 * 272 + self.address) + 0x5ee50) <= motionFrame && Element(MonsterSounds, frameTo, i * 4 + (currentUnit2 * 272 + self.address) + 0x5ee90) > motionFrame)
                {
                    SndSePlay(frameSe, -1, 0);
                    SndGetVolPan(AddressOf(monstorSoundCheckFrame, volume2), AddressOf(monstorSoundCheckFrame, pan2), vector, f2, f3);
                    SndSetSeVolf(Element(MonsterSounds, frameSe, i * 4 + (Pointer<CMonstorUnit>(self.address)->currentUnit * 272 + self.address) + 0x5eed0), monstorSoundCheckFrame->volume2, 0);
                    SndSetSePanf(Element(MonsterSounds, frameSe, i * 4 + (Pointer<CMonstorUnit>(self.address)->currentUnit * 272 + self.address) + 0x5eed0), monstorSoundCheckFrame->pan2, 0);
                    Element(MonsterSounds, frameWait, i * 4 + (Pointer<CMonstorUnit>(self.address)->currentUnit * 272 + self.address) + 0x5ef10) = 10;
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
        int texture2 = CTextureManager_GetTexture2(TexManager, a1, -1);
        *Pointer<uint32_t>(a0 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(intVector, intVector4, a0, a2, a2 / 2.0f, 0) != 1)
            return;
        *intVector2 = {intVector4->x, intVector->y, intVector->z};
        *intVector3 = {intVector->x, intVector4->y, intVector4->z};
        set3DSprite2(0, texture2, Rect(a3, a4, a5, a6), intVector, intVector2, intVector3, intVector4, 128);
    }

    // InitBee(CFrame *, int): it calls CFrame::GetFrameNum, printf, rand, fptosi.
    DC_FUNCTION(0x1d9420, "InitBee__FP6CFramei", void, InitBee, (int a0, int a1))
    {
        int frameNum = CFrame_GetFrameNum(a0);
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
            *Pointer<uint16_t>(a0 + i * 624 + 176) = 0;
            i++;
        }
    }

    // DrawBee(CFrame *, int): it calls CFrame::GetFrameNum, MGSetGsZBUF, setAlphaFlag, CFrame::GetLWMatrix,
    // sceVu0InterVectorXYZ, fptosi, set3DCellModel, MGSetGsALPHA.
    DC_FUNCTION(0x1d9590, "DrawBee__FP6CFramei", void, DrawBee, (int a0, int a1))
    {
        Frame<0x130> frame;
        Pointer<FMatrix> matrix(frame + 0x90);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FMatrix> matrix2(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0x100);
        Pointer<FVector> vector3(frame + 0x110);
        Pointer<GsZbufFields> gsZbufFields(frame + 0x120);
        Pointer<uint8_t> bytes(frame + 0x120);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x128);
        int frameNum = CFrame_GetFrameNum(a0);
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(bytes);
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
            CFrame_GetLWMatrix(a0 + i2 * 624, matrix);
            CFrame_GetLWMatrix(Pointer<CFrame>(a0 + i2 * 624)->parent, matrix2);
            for (int i3 = 0; turn(i3 < a1); i3++)
            {
                sceVu0InterVectorXYZ(vector3, vector2, vector, 1.0f / Float(a1) * Float(i3));
                vector3->w = 1.0f;
                int fptosi2 = fptosi(BeeTbl[i].frame);
                int n = BeeTbl[i].row << 6;
                int n2 = fptosi2 << 6;
                set3DCellModel(vector3, 0x29cf60 /* "c15a03" */, 7.0f, n2, n, n2 + 64, n + 64);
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
        Pointer<FVector> vector(frame + 0x60);
        Pointer<uint32_t> values(frame + 0x70);
        Pointer<FVector> vector2(frame + 0x80);
        copyBytes(vector2, 0x291810, 16);
        for (int i = 0; turn(i < 16); i++)
        {
            if (Pointer<MonsterSlot>(i * 400 + self + 0x1e3d0)->state == 2 && Member(MonsterSlot, shadowOn, uint32_t(i * 400 + self + 0x1e4a0)) && Member(MonsterSlot, mimicState, uint32_t(i * 400 + self + 0x1e4a4)) && Member(MonsterModel, charas[0].partFrame, uint32_t(i * 13584 + self + 0x1fd90)))
            {
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(i * 13584 + self + 0x1fd70))->shadowStep, i * 13584 + self + 0x1fcd0, i * 400 + self);
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(i * 13584 + self + 0x1fd70))->getPositionPtr, i * 13584 + self + 0x1fcd0, vector);
                callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(i * 13584 + self + 0x1fd70))->getRotationPtr, i * 13584 + self + 0x1fcd0, values);
                CFrame_SetPosition(Member(MonsterModel, charas[0].partFrame, uint32_t(i * 13584 + self + 0x1fd90)), vector);
                CFrame_SetRotation(Member(MonsterModel, charas[0].partFrame, uint32_t(i * 13584 + self + 0x1fd90)), 0.0f, asFloat(values[1]), 0.0f);
                vector->y -= Member(MonsterSlot, shadowLen, uint32_t(i * 400 + self + 0x1e49c));
                MGDrawShadowFast(Member(MonsterModel, charas[0].partFrame, uint32_t(i * 13584 + self + 0x1fd90)), vector, vector2);
            }
        }
    }

    // CMonstorUnit::SelectAttachi(): it calls rand, fptosi.
    DC_FUNCTION(0x1d9d60, "SelectAttachi__12CMonstorUnitFv", int, CMonstorUnit_SelectAttachi, (Pointer<MonsterSlot> self))
    {
        if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 71)
            return -1;
        int fptosi2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
        int n = 0;
        int n2 = 0;
        for (int i = 1; turn(i < 5); i++)
        {
            int currentUnit = Pointer<CMonstorUnit>(self.address)->currentUnit;
            if (Element(MonsterSlot, halves02A, currentUnit * 400 + self.address + 0x1e3fa + n2 * 2) < Element(MonsterSlot, halves02A, currentUnit * 400 + self.address + 0x1e3fa + i * 2))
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
        int n3 = Member(MonsterSlot, half028, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e3f8) + 111;
        if (n3 >= 111 && n3 < 121)
            return n3;
        return -1;
    }

    // CMonstorUnit::MoveCheck2(): it calls sceVu0CopyVector, sceVu0Normalize, DistVector, sceVu0InnerProduct.
    DC_FUNCTION(0x1dcdd0, "MoveCheck2__12CMonstorUnitFv", void, CMonstorUnit_MoveCheck2, (Pointer<MonsterSlot> self))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<FVector> vector3(frame + 0x60);
        Pointer<FVector> vector4(frame + 0x70);
        Pointer<FVector> vector5(frame + 0x80);
        Pointer<FVector> vector6(frame + 0x90);
        Pointer<FVector> vector7(frame + 0xa0);
        Pointer<FVector> vector8(frame + 0xb0);
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        Pointer<MonsterModel> monsterModel(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector3);
        int currentUnit = Pointer<CMonstorUnit>(self.address)->currentUnit;
        Float x4 = vector3->x;
        vector2->x = x4 + Member(MonsterSlot, dirX, currentUnit * 400 + self.address + 0x1e430) * Member(MonsterSlot, move, currentUnit * 400 + self.address + 0x1e450);
        int currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        vector2->y = vector3->y + Member(MonsterSlot, dirY, currentUnit2 * 400 + self.address + 0x1e434) * Member(MonsterSlot, move, currentUnit2 * 400 + self.address + 0x1e450);
        int currentUnit3 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        Float z = vector3->z;
        vector2->z = z + Member(MonsterSlot, dirZ, currentUnit3 * 400 + self.address + 0x1e438) * Member(MonsterSlot, move, currentUnit3 * 400 + self.address + 0x1e450);
        *vector5 = {vector2->x - x4, 0.0f, vector2->z - z, 1.0f};
        sceVu0Normalize(vector5, vector5);
        int currentUnit4 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        int n = currentUnit4 * 5;
        sceVu0Normalize(vector4, self.address + n * 80 + 0x1e430);
        sceVu0CopyVector(vector7, vector);
        sceVu0CopyVector(vector8, vector2);
        vector7->y = 1.0f;
        vector8->y = 1.0f;
        Float distVector2 = DistVector2(vector7, vector8);
        if (distVector2 > 6.0f + Member(MonsterSlot, radius, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e414))
            return;
        if (vector2->y >= 18.0f + vector->y)
            return;
        vector6->x = vector->x - vector3->x;
        vector6->z = vector->z - vector3->z;
        vector6->y = 0.0f;
        vector6->w = 1.0f;
        sceVu0Normalize(vector6, vector6);
        if (sceVu0InnerProduct(vector5, vector6) <= 0.0f)
            return;
        Member(MonsterSlot, dirX, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e430) = 0.0f;
        Member(MonsterSlot, dirY, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e434) = 0.0f;
        Member(MonsterSlot, dirZ, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e438) = 0.0f;
        Member(MonsterSlot, move, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e450) = 0.0f;
    }

    // CMonstorUnit::MoveChecMonster(): it calls sceVu0Normalize, sceVu0CopyVector, DistVector, sceVu0InnerProduct.
    DC_FUNCTION(0x1dd140, "MoveChecMonster__12CMonstorUnitFv", void, CMonstorUnit_MoveChecMonster, (Pointer<MonsterSlot> self))
    {
        Frame<0xe0> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0x90);
        Pointer<FVector> vector5(frame + 0xa0);
        Pointer<FVector> vector6(frame + 0xb0);
        Pointer<FVector> vector7(frame + 0xc0);
        Pointer<FVector> vector8(frame + 0xd0);
        Pointer<MonsterModel> monsterModel(self.address + Pointer<CMonstorUnit>(self.address)->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector3);
        int currentUnit = Pointer<CMonstorUnit>(self.address)->currentUnit;
        Float x4 = vector3->x;
        vector2->x = x4 + Member(MonsterSlot, dirX, currentUnit * 400 + self.address + 0x1e430) * Member(MonsterSlot, move, currentUnit * 400 + self.address + 0x1e450);
        int currentUnit2 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        vector2->y = vector3->y + Member(MonsterSlot, dirY, currentUnit2 * 400 + self.address + 0x1e434) * Member(MonsterSlot, move, currentUnit2 * 400 + self.address + 0x1e450);
        int currentUnit3 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        Float z = vector3->z;
        vector2->z = z + Member(MonsterSlot, dirZ, currentUnit3 * 400 + self.address + 0x1e438) * Member(MonsterSlot, move, currentUnit3 * 400 + self.address + 0x1e450);
        *vector5 = {vector2->x - x4, 0.0f, vector2->z - z, 1.0f};
        sceVu0Normalize(vector5, vector5);
        int currentUnit4 = Pointer<CMonstorUnit>(self.address)->currentUnit;
        int n = currentUnit4 * 5;
        sceVu0Normalize(vector4, self.address + n * 80 + 0x1e430);
        sceVu0CopyVector(vector8, vector2);
        vector8->y = 1.0f;
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            if (Pointer<MonsterSlot>(i * 400 + self.address + 0x1e3d0)->state == 2 && i != Pointer<CMonstorUnit>(self.address)->currentUnit)
            {
                callAt<void>(Member(MonsterModel, charas[0].vtable, self.address + i * 13584 + 0x1fd70)->getPositionPtr, self.address + i * 13584 + 0x1fcd0, vector);
                sceVu0CopyVector(vector7, vector);
                vector7->y = 1.0f;
                Float distVector2 = DistVector2(vector7, vector8);
                Float collisionWidth = Member(MonsterSlot, collisionWidth, i * 400 + self.address + 0x1e418);
                if (distVector2 <= collisionWidth + Member(MonsterSlot, collisionWidth, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e418) && vector2->y < vector->y + 2.0f * collisionWidth)
                {
                    vector6->x = vector->x - vector3->x;
                    vector6->z = vector->z - vector3->z;
                    vector6->y = 0.0f;
                    vector6->w = 1.0f;
                    sceVu0Normalize(vector6, vector6);
                    if (sceVu0InnerProduct(vector5, vector6) > 0.0f)
                        break;
                }
            }
            i++;
        }
        Member(MonsterSlot, dirX, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e430) = 0.0f;
        Member(MonsterSlot, dirY, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e434) = 0.0f;
        Member(MonsterSlot, dirZ, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e438) = 0.0f;
        Member(MonsterSlot, move, Pointer<CMonstorUnit>(self.address)->currentUnit * 400 + self.address + 0x1e450) = 0.0f;
    }

    // CMonstorUnit::CleanViewMonstor(int): a leaf (no calls).
    DC_FUNCTION(0x1df9f0, "CleanViewMonstor__12CMonstorUnitFi", void, CMonstorUnit_CleanViewMonstor, (Pointer<MonsterSlot> self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
            {
                Pointer<CMonstorUnit>(self.address)->uraDungeon = a1;
                Pointer<CMonstorUnit>(self.address)->liveCount = 0;
                return;
            }
            loopTurned();
            Pointer<MonsterSlot>(i * 400 + self.address + 0x1e3d0)->state = -1;
            Member(MonsterSlot, timer08, i * 400 + self.address + 0x1e3d8) = 0;
            Member(MonsterSlot, timer0C, i * 400 + self.address + 0x1e3dc) = 0;
            Member(MonsterSlot, bin2, i * 400 + self.address + 0x1e3e0) = 0;
            Member(MonsterSlot, timer14, i * 400 + self.address + 0x1e3e4) = 0;
            Member(MonsterSlot, polyCount, i * 400 + self.address + 0x1e420) = 0;
            Member(MonsterSlot, dirZ, i * 400 + self.address + 0x1e438) = 0.0f;
            Member(MonsterSlot, dirY, i * 400 + self.address + 0x1e434) = 0.0f;
            Member(MonsterSlot, dirX, i * 400 + self.address + 0x1e430) = 0.0f;
            Member(MonsterSlot, lookAtZ, i * 400 + self.address + 0x1e448) = 0.0f;
            Member(MonsterSlot, lookAtY, i * 400 + self.address + 0x1e444) = 0.0f;
            Member(MonsterSlot, lookAtX, i * 400 + self.address + 0x1e440) = 0.0f;
            Member(MonsterSlot, move, i * 400 + self.address + 0x1e450) = 0.0f;
            Member(MonsterSlot, rotation, i * 400 + self.address + 0x1e454) = 0.0f;
            Member(MonsterSlot, fall, i * 400 + self.address + 0x1e458) = 1;
            Member(MonsterSlot, radius, i * 400 + self.address + 0x1e414) = 13.0f;
            Member(MonsterSlot, collisionWidth, i * 400 + self.address + 0x1e418) = 13.0f;
            Member(MonsterSlot, half094, i * 400 + self.address + 0x1e464) = 0;
            Member(MonsterSlot, muteki, i * 400 + self.address + 0x1e468) = 0;
            Member(MonsterSlot, dropItem2, i * 400 + self.address + 0x1e470) = -1;
            Member(MonsterSlot, clipLevel, i * 400 + self.address + 0x1e474) = 300.0f;
            Member(MonsterSlot, colOff, i * 400 + self.address + 0x1e478) = 0;
            Member(MonsterSlot, shot, i * 400 + self.address + 0x1e47c) = -1;
            Member(MonsterSlot, shot2, i * 400 + self.address + 0x1e47e) = -1;
            Member(MonsterSlot, hitDmgVol, i * 400 + self.address + 0x1e490) = -1;
            Member(MonsterSlot, shadowLen, i * 400 + self.address + 0x1e49c) = 1.0f;
            Member(MonsterSlot, lockOnTrg, i * 400 + self.address + 0x1e4cc) = 0;
            Member(MonsterSlot, lockOnWidth, i * 400 + self.address + 0x1e4e0) = 1.0f;
            Member(MonsterSlot, lockOnHeight, i * 400 + self.address + 0x1e4e4) = 1.0f;
            Member(MonsterSlot, lockOnDist, i * 400 + self.address + 0x1e4e8) = 120.0f;
            Member(MonsterSlot, lockOnSw, i * 400 + self.address + 0x1e4ec) = 1;
            Member(MonsterSlot, mimicState, i * 400 + self.address + 0x1e4a4) = -1;
            Member(MonsterSlot, stealItem, i * 400 + self.address + 0x1e4a8) = -1;
            Member(MonsterSlot, dropItem, i * 400 + self.address + 0x1e40c) = 0;
            Member(MonsterSlot, half0F6, i * 400 + self.address + 0x1e4c6) = -1;
            Member(MonsterSlot, half0F8, i * 400 + self.address + 0x1e4c8) = 0;
            Member(MonsterSlot, alphaNow, i * 400 + self.address + 0x1e4f0) = 128.0f;
            Member(MonsterSlot, alpha, i * 400 + self.address + 0x1e4f4) = 0.0f;
            Member(MonsterSlot, alphaWait, i * 400 + self.address + 0x1e4f8) = 0;
            Member(MonsterSlot, pallet, i * 400 + self.address + 0x1e534) = 0;
            Member(MonsterSlot, gravity, i * 400 + self.address + 0x1e4a6) = 0;
            Member(MonsterSlot, tintOn, i * 400 + self.address + 0x1e530) = 0;
            Member(MonsterSlot, half0F4, i * 400 + self.address + 0x1e4c4) = 0;
            Member(MonsterSlot, woken, i * 400 + self.address + 0x1e4b8) = 0;
            Member(MonsterSlot, partCount, i * 400 + self.address + 0x1e484) = 0;
            Member(MonsterSlot, shadowOn, i * 400 + self.address + 0x1e4a0) = 1;
            Member(MonsterSlot, shadowFlag, i * 400 + self.address + 0x1e4a2) = 1;
            Member(MonsterSlot, vec170.x, i * 400 + self.address + 0x1e540) = 0.0f;
            Member(MonsterSlot, vec170.y, i * 400 + self.address + 0x1e544) = 0.0f;
            Member(MonsterSlot, vec170.z, i * 400 + self.address + 0x1e548) = 0.0f;
            Member(MonsterSlot, vec170.w, i * 400 + self.address + 0x1e54c) = 1.0f;
            Member(MonsterSlot, push, i * 400 + self.address + 0x1e550) = 0.0f;
            Member(MonsterSlot, pushDecel, i * 400 + self.address + 0x1e554) = 0.0f;
            Member(MonsterSlot, pushScale, i * 400 + self.address + 0x1e558) = 1.0f;
            Pointer<CMonstorUnit>(self.address)->word50[i] = 0;
            Pointer<CDataAlloc2> allocs = Pointer<CMonstorUnit>(self.address)->allocs[i];
            if (allocs)
                allocs->used = 0;
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                Element(MonsterUnitWork, used, i2 * 4 + (i * 1296 + self.address) + 0x55450) = 0;
                Element(MonsterUnitWork, frameFrom, i2 * 4 + (i * 1296 + self.address) + 0x553d0) = 0.0f;
            }
            for (int i2 = 0; turn(i2 < 16); i2++)
                Element(DamageCols, used, i2 * 4 + (i * 848 + self.address) + 0x5a650) = 0;
            for (int i2 = 0; turn(i2 < 12); i2++)
            {
                Element(MoveCols, frame, i2 * 4 + (i * 352 + self.address) + 0x5d910) = nullptr;
                Element(MoveCols, used, i2 * 4 + (i * 352 + self.address) + 0x5d970) = 0;
                Member(MoveCols, count, i * 352 + self.address + 0x5d9a0) = 0;
            }
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                Element(MonsterSounds, frameSe, i2 * 4 + (i * 272 + self.address) + 0x5eed0) = -1;
                Element(MonsterSounds, frameWait, i2 * 4 + (i * 272 + self.address) + 0x5ef10) = 0;
            }
            Member(MonsterSounds, loopSe, i * 272 + self.address + 0x5ef5c) = -1;
            Member(MonsterShot, frame, i * 48 + self.address + 0x5ff70) = 0;
            Member(MonsterShot, state, i * 48 + self.address + 0x5ff74) = 0;
            Member(MonsterShot, frame, i * 48 + self.address + 0x60270) = 0;
            Member(MonsterShot, state, i * 48 + self.address + 0x60274) = 0;
            i++;
        }
    }
}
