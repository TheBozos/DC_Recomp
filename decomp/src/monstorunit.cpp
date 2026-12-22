// The monsters' units (CMonstorUnit): the lock-on cursor drawn over the monster locked on (world.h: dunLockOnFrame).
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CMonstorUnit::DrawMonstorCursor(): the lock-on cursor over this monster when it is the one locked.
    DC_FUNCTION(0x1d9210, "DrawMonstorCursor__12CMonstorUnitFv", void, CMonstorUnit_DrawMonstorCursor, (int self))
    {
        Frame<0x50> frame;
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = i * 5;
            if (Member(MonsterSlot, woken, uint32_t(n * 80 + self + 0x1e4b8)))
            {
                int n2 = i * 13584;
                Pointer<MonsterModel> monsterModel(self + n2 + 0x1fcd0);
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x40));
                *Pointer<uint32_t>(frame + 0x44) = (asFloat(*Pointer<uint32_t>(frame + 0x44)) + asFloat(Member(MonsterModel, charas[0].shopTalkScale, uint32_t(n2 + self + 0x1fd84)))).bits;
                CFrame_SetPosition(w.dunLockOnFrame, frame + 0x40);
                MGDraw(w.dunLockOnFrame);
            }
            i++;
        }
    }

    // void CMonstorUnit::SetKey(): the monsters' keys (their AI's moves) set.
    DC_FUNCTION(0x1d7c80, "SetKey__12CMonstorUnitFv", void, CMonstorUnit_SetKey, (Pointer<CMonstorUnit> self))
    {
        Frame<0x90> frame;
        World &w = world();
        int i = 0;
        int n = frame + 0x80;
        Float choice2 = asFloat(keyChoices().choice2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2917f0);
        *Pointer<uint32_t>(n + 8) = choice2.bits;
        if (self->uraDungeon)
            return;
        int dunNumber = w.dunNumber;
        if (dunNumber == 2 && int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) == 16)
            return;
        int i2 = 1;
        if (dunNumber == 1)
            i2 = 3;
        if (int(self->liveCount) < 2)
            return;
        int i3 = 0;
        int n4;
        for (;;)
        {
            int rand2 = rand();
            int liveCount = self->liveCount;
            int fptosi2 = fptosi(Float(liveCount) * Float(rand2) / 2.1474836e+09f);
            if (fptosi2 < 0 || fptosi2 >= liveCount)
                fptosi2 = 0;
            int n2 = fptosi2 * 5;
            int n3 = n2 * 80;
            if (Pointer<MonsterSlot>(n3 + self.address + 0x1e3d0)->state != 0xffffffff)
            {
                int dunNumber2 = w.dunNumber;
                if (uint32_t(dunNumber2) < 7)
                {
                    jumpTable();
                    switch (dunNumber2)
                    {
                    case 0:
                        n4 = 195;
                        break;
                    case 1:
                        n4 = *Pointer<uint32_t>((i << 2) + (frame + 0) + 128);
                        break;
                    case 2:
                        n4 = 201;
                        break;
                    case 3:
                        n4 = 202;
                        break;
                    case 4:
                        n4 = 203;
                        break;
                    case 5:
                        n4 = 204;
                        break;
                    default:
                        n4 = 206;
                        break;
                    }
                }
                else
                    n4 = -1;
                int n5 = n3 + self.address;
                int n6 = n5 + 0x1e470;
                if (int16_t(Member(MonsterSlot, dropItem2, uint32_t(n6))) == -1 && Member(MonsterSlot, half0DA, uint32_t(n5 + 0x1e4aa)))
                {
                    printf(int(0x29cf10), int(CDngStatusData_SearchItemIndexNo(w.dunStatus, n4)));
                    if (CDngStatusData_SearchItemIndexNo(w.dunStatus, n4) < 0 && !CRandomItem_CheckItemNo(w.dunRandomItem, n4))
                        Member(MonsterSlot, dropItem2, uint32_t(n6)) = n4;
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
                    Member(MonsterSlot, half0DA, uint32_t(n3 + self.address + 0x1e4aa)) = 1;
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
        World &w = world();
        Pointer<MonsterParams> monsterParams(a2 * 156 + 0x27fb00);
        CFrameAttr_construct(frame + 0xe0);
        Member(FrameAttributes, renderByte, frame + 0xec) = 1;
        sprintf(int(frame + 0xa0), int(0x29cfc0), int(monsterParams.address), a3, int(a4.address));
        LoadFile(frame + 0xa0, w.readBuffer, 0);
        wait_now_loading_vsync();
        int n = a1 * 13584;
        int n2 = self.address + n;
        Pointer<CCharacter> character(n2 + 160);
        CCharacter_InitializeTexAnime(character, 0x1d88c80, 320);
        callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->loadPackData3, int(character.address), int(w.readBuffer), int(0x29cfd8), int(a4.address), 42, int(a4.address), 1, 0);
        CFrame_SetAttr(Member(MonsterModel, charas[0].rootFrame, uint32_t(n2 + 348)), frame + 0xe0, 1, 64);
        SetFrameAttr(Member(MonsterModel, charas[0].rootFrame, uint32_t(n2 + 348)), 1);
        for (int i = 0; turn(i < 3); i++)
        {
            if (*Pointer<uint8_t>((i << 4) + monsterParams.address + 16))
            {
                sprintf(int(frame + 0xa0), int(0x29cfc0), int(monsterParams.address + ((i + 1) << 4)));
                LoadFile(frame + 0xa0, w.readBuffer, 0);
                wait_now_loading_vsync();
                int n3 = n2 + (i + 1) * 4528;
                callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, uint32_t(n3 + 320)))->loadPackData, int(n3 + 160), int(w.readBuffer), int(0x29cfd8), int(a4.address), int(a4.address));
                int n4 = i * 4528 + (n + self.address);
                CFrame_SetAttr(Member(CCharacter, rootFrame, uint32_t(n4 + 4876)), frame + 0xe0, 1, 64);
                SetFrameAttr(Member(CCharacter, rootFrame, uint32_t(n4 + 4876)), 1);
            }
        }
        sprintf(int(frame + 0xa0), int(0x29cff0), int(monsterParams.address + 64));
        LoadFile(frame + 0xa0, w.readBuffer, frame + 0x14c);
        wait_now_loading_vsync();
        int n5 = (a1 << 2) + self.address + 0x1e3ac;
        Element(CMonstorUnit, baseData, uint32_t(n5)) = a4->base + (a4->used << 4);
        CDataAlloc2_1_Alloc(a4, (((int(Pointer<FileSize>(frame + 0x14c)->size) >> 6) + 1) << 6) >> 4);
        memcpy(Element(CMonstorUnit, baseData, uint32_t(n5)), w.readBuffer, Pointer<FileSize>(frame + 0x14c)->size);
        int n6 = a1 * 156;
        memcpy(self.address + n6 + 0x1de30, monsterParams.address, 156);
        int n7 = 2;
        if (int16_t(monsterParams->half078) == 2)
            n7 = 6;
        int shot = int16_t(monsterParams->shot);
        if (shot != -1)
        {
            int eFFECT_PACK_Entry = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, Element(MonsterShotEffects, effects, uint32_t((shot << 2) + 0x27fa70)), w.readBuffer, a3, a4, n7);
            if (eFFECT_PACK_Entry == -1)
                printf(int(0x29d010));
            else
                Member(MonsterParams, shot, uint32_t(n6 + self.address + 0x1de98)) = eFFECT_PACK_Entry;
        }
        int shot2 = int16_t(monsterParams->shot2);
        if (shot2 != -1)
        {
            int eFFECT_PACK_Entry2 = CSHOT_EFFECT_PACK_Entry(w.dunMonsterData, Element(MonsterShotEffects, effects, uint32_t((shot2 << 2) + 0x27fa70)), w.readBuffer, a3, a4, n7);
            if (eFFECT_PACK_Entry2 == -1)
                printf(int(0x29d010));
            else
                Member(MonsterParams, shot2, uint32_t(n6 + self.address + 0x1de9a)) = eFFECT_PACK_Entry2;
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
        World &w = world();
        int i, n, n2, n3, n4, n5, n6, n7, n8, n9;
        int i2, n10, n11, n12, n13, n14, n15, n16, i3, n17;
        int n18, i4, n19, currentUnit, n20, n21, currentUnit2, n22, n23, currentUnit3;
        int n24, i5, currentUnit4, n25, n26, n27, currentUnit5, n28, i6, currentUnit6;
        int n29, n30, n31, currentUnit7, n32, currentUnit8, n33, currentUnit9, n34, n35;
        int n1_Alloc, currentUnit10, n36, currentUnit11, n37, setCollisionData2, currentUnit12, n38, currentUnit13, n39;
        int polyCount, n40, n41, i7, n42, n43, currentUnit14, n44, n45, polyCount2;
        int pickUpNearPoly, currentUnit15, n46, n47, currentUnit16, n48, polyCount3, dmg, currentUnit17, currentUnit18;
        int currentUnit19, n49, n50, n51, currentUnit20, n52, n53, muteki, currentUnit21, n54;
        int currentUnit22, currentUnit23, n55, n56, currentUnit24, n57, n58, currentUnit25, n59, n60;
        int currentUnit26, n61, n62, currentUnit27, n63, currentUnit28, n64, currentUnit29, n65, currentUnit30;
        int n66, currentUnit31, n67, n68, n69, currentUnit32, n70, n71, currentUnit33, n72;
        int n73, currentUnit34, n74, n75, currentUnit35, n76, currentUnit36, n77, currentUnit37, n78;
        int n79, n80, currentUnit38, n81, n82, currentUnit39, n83, n84, n85, currentUnit40;
        int n86, n87, currentUnit41, n88, n89, currentUnit42, n90, n91, currentUnit43, n92;
        int currentUnit44, n93, currentUnit45, n94, n95, currentUnit46, n96, currentUnit47, n97, n98;
        int n99, currentUnit48, n100, n101, currentUnit49, n102, n103, currentUnit50, n104, n105;
        int currentUnit51, n106, currentUnit52, n107, currentUnit53, n108, currentUnit54, n109, currentUnit55, n110;
        int currentUnit56, n111, n112, currentUnit57, n113, currentUnit58, n114, currentUnit59, n115, n116;
        int muteki2, currentUnit60, n117, n118, colOff, currentUnit61, n119, n120, shot, currentUnit62;
        int dmg2, currentUnit63, currentUnit64, n121, n122, shot2, currentUnit65, dmg3, currentUnit66, currentUnit67;
        int n123, chara, weaponSlots, n124, currentUnit68, n125, weaponMaxExp, currentUnit69, n126, points;
        int n127, n128, abs2, n129, currentUnit70, n130, currentUnit71, n131, currentUnit72, n132;
        int currentUnit73, n133, currentUnit74, n134, currentUnit75, n135, n136, currentUnit76, n137, n138;
        int currentUnit77, n139, n140, currentUnit78, n141, dropItem2, currentUnit79, n142, currentUnit80, n143;
        int selectAttachi, currentUnit81, n144, n145, currentUnit82, n146, currentUnit83, n147, currentUnit84, n148;
        int fptosi2, currentUnit85, n149, n150, dropAmount, dptoli2, n151, hitStatus, currentUnit86, n152;
        Float nextMotionOverride, nextMotionOverride2, nextMotionOverride3, nextMotionOverride4, nextMotionOverride5, nextMotionOverride6, nextMotionOverride7, x, y, z;
        Float f, move, distVector2, f2, f3, dirY, atan2f2, y2, rotation, f4;
        Pointer<MonsterModel> monsterModel, monsterModel2, monsterModel3, monsterModel4, monsterModel5, monsterModel6, monsterModel7, monsterModel8, monsterModel9, monsterModel10;
        Pointer<MonsterModel> monsterModel11, monsterModel12, monsterModel13, monsterModel14, monsterModel15, monsterModel16, monsterModel17, monsterModel18, monsterModel19;
        Pointer<CCharacter> character, character2;
        Pointer<CShotEffectPack> dunMonsterData, dunMonsterData2;
        Pointer<CDngStatusData> dunStatus;
        Pointer<WeaponHave> weaponHave;
        CMonstorUnit_CheckViewLevel(self);
        if (a1)
        {
            self->stepHeld = 1;
            return;
        }
        if (self->stepHeld)
        {
            for (i = 0; turn(i < 16); i++)
            {
                n = i * 5;
                n2 = n * 80;
                n3 = n2 + self.address;
                if (Pointer<MonsterSlot>(n3 + 0x1e3d0)->state == 2)
                {
                    n4 = n3 + 0x1e4be;
                    Member(MonsterSlot, nextMotionFlags, uint32_t(n4)) &= -5;
                    if (int16_t(Member(MonsterSlot, nextMotionFlags, uint32_t(n4))) == 2)
                    {
                        n5 = n3 + 0x1e4bc;
                        n6 = i * 13584;
                        n7 = n6 + self.address;
                        Member(MonsterModel, charas[0].motionNo, uint32_t(n7 + 0x20938)) = int16_t(Member(MonsterSlot, nextMotion, uint32_t(n5)));
                        Member(MonsterModel, charas[0].motionFlags, uint32_t(n7 + 0x20934)) = 2;
                        n8 = n7 + 0x20930;
                        Member(MonsterModel, charas[0].motionOverride, uint32_t(n8)) = Float(-1.0f).bits;
                        n9 = n3 + 0x1e4c0;
                        nextMotionOverride = asFloat(Member(MonsterSlot, nextMotionOverride, uint32_t(n9)));
                        if (nextMotionOverride >= 0.0f)
                            Member(MonsterModel, charas[0].motionOverride, uint32_t(n8)) = nextMotionOverride.bits;
                        for (i2 = 0; turn(i2 < int16_t(Member(MonsterSlot, partCount, uint32_t(n2 + self.address + 0x1e484)))); i2++)
                        {
                            n10 = i2 * 4528 + (n6 + self.address);
                            Member(CCharacter, motionNo, uint32_t(n10 + 0x21ae8)) = int16_t(Member(MonsterSlot, nextMotion, uint32_t(n5)));
                            Member(CCharacter, motionFlags, uint32_t(n10 + 0x21ae4)) = 2;
                            n11 = n10 + 0x21ae0;
                            Member(CCharacter, motionOverride, uint32_t(n11)) = Float(-1.0f).bits;
                            nextMotionOverride2 = asFloat(Member(MonsterSlot, nextMotionOverride, uint32_t(n9)));
                            if (nextMotionOverride2 >= 0.0f)
                                Member(CCharacter, motionOverride, uint32_t(n11)) = nextMotionOverride2.bits;
                        }
                    }
                    else
                    {
                        n12 = n3 + 0x1e4bc;
                        n13 = i * 13584;
                        n14 = n13 + self.address;
                        Member(MonsterModel, charas[0].motionNo, uint32_t(n14 + 0x20938)) = int16_t(Member(MonsterSlot, nextMotion, uint32_t(n12)));
                        Member(MonsterModel, charas[0].motionFlags, uint32_t(n14 + 0x20934)) = 0;
                        n15 = n14 + 0x20930;
                        Member(MonsterModel, charas[0].motionOverride, uint32_t(n15)) = Float(-1.0f).bits;
                        n16 = n3 + 0x1e4c0;
                        nextMotionOverride3 = asFloat(Member(MonsterSlot, nextMotionOverride, uint32_t(n16)));
                        if (nextMotionOverride3 >= 0.0f)
                            Member(MonsterModel, charas[0].motionOverride, uint32_t(n15)) = nextMotionOverride3.bits;
                        for (i3 = 0; turn(i3 < int16_t(Member(MonsterSlot, partCount, uint32_t(n2 + self.address + 0x1e484)))); i3++)
                        {
                            n17 = i3 * 4528 + (n13 + self.address);
                            Member(CCharacter, motionNo, uint32_t(n17 + 0x21ae8)) = int16_t(Member(MonsterSlot, nextMotion, uint32_t(n12)));
                            Member(CCharacter, motionFlags, uint32_t(n17 + 0x21ae4)) = 0;
                            n18 = n17 + 0x21ae0;
                            Member(CCharacter, motionOverride, uint32_t(n18)) = Float(-1.0f).bits;
                            nextMotionOverride4 = asFloat(Member(MonsterSlot, nextMotionOverride, uint32_t(n16)));
                            if (nextMotionOverride4 >= 0.0f)
                                Member(CCharacter, motionOverride, uint32_t(n18)) = nextMotionOverride4.bits;
                        }
                    }
                }
            }
            self->stepHeld = 0;
        }
        btActStatus().wordA8 = -1;
        i4 = 0;
        for (;;)
        {
            if (i4 >= 16)
                return;
            loopTurned();
            n19 = i4 * 5;
            if (Pointer<MonsterSlot>(n19 * 80 + self.address + 0x1e3d0)->state == 2)
            {
                self->currentUnit = i4;
                currentUnit = self->currentUnit;
                n20 = currentUnit * 5;
                n21 = n20 * 80 + self.address;
                if (Member(MonsterSlot, half0F4, uint32_t(n21 + 0x1e4c4)))
                {
                    Member(MonsterSlot, nextMotionFlags, uint32_t(n21 + 0x1e4be)) &= -5;
                    currentUnit2 = self->currentUnit;
                    n22 = currentUnit2 * 5;
                    n23 = n22 * 80 + self.address;
                    if (int16_t(Member(MonsterSlot, nextMotionFlags, uint32_t(n23 + 0x1e4be))) == 2)
                    {
                        monsterModel = Pointer<MonsterModel>(self.address + currentUnit2 * 13584 + 0x1fcd0);
                        monsterModel->charas[0].motionNo = int16_t(Member(MonsterSlot, nextMotion, uint32_t(n23 + 0x1e4bc)));
                        monsterModel->charas[0].motionFlags = 2;
                        monsterModel->charas[0].motionOverride = Float(-1.0f).bits;
                        currentUnit3 = self->currentUnit;
                        n24 = currentUnit3 * 5;
                        nextMotionOverride5 = asFloat(Member(MonsterSlot, nextMotionOverride, uint32_t(n24 * 80 + self.address + 0x1e4c0)));
                        if (nextMotionOverride5 >= 0.0f)
                            Member(MonsterModel, charas[0].motionOverride, uint32_t(self.address + currentUnit3 * 13584 + 0x20930)) = nextMotionOverride5.bits;
                        i5 = 0;
                        for (;;)
                        {
                            currentUnit4 = self->currentUnit;
                            n25 = currentUnit4 * 5;
                            n26 = n25 * 80;
                            if (i5 >= int16_t(Member(MonsterSlot, partCount, uint32_t(n26 + self.address + 0x1e484))))
                                break;
                            loopTurned();
                            n27 = (i5 + 1) * 4528;
                            character = Pointer<CCharacter>(self.address + currentUnit4 * 13584 + n27 + 0x1fcd0);
                            character->motionNo = int16_t(Pointer<CMonstorUnit>(n26 + self.address)->slots[0].nextMotion);
                            character->motionFlags = 2;
                            character->motionOverride = Float(-1.0f).bits;
                            currentUnit5 = self->currentUnit;
                            n28 = currentUnit5 * 5;
                            nextMotionOverride6 = asFloat(Member(MonsterSlot, nextMotionOverride, uint32_t(n28 * 80 + self.address + 0x1e4c0)));
                            if (nextMotionOverride6 >= 0.0f)
                                Member(CCharacter, motionOverride, uint32_t(self.address + currentUnit5 * 13584 + n27 + 0x20930)) = nextMotionOverride6.bits;
                            i5++;
                        }
                    }
                    else
                    {
                        monsterModel2 = Pointer<MonsterModel>(self.address + currentUnit2 * 13584 + 0x1fcd0);
                        monsterModel2->charas[0].motionNo = int16_t(Member(MonsterSlot, nextMotion, uint32_t(n23 + 0x1e4bc)));
                        monsterModel2->charas[0].motionFlags = 0;
                        monsterModel2->charas[0].motionOverride = Float(-1.0f).bits;
                        i6 = 0;
                        for (;;)
                        {
                            currentUnit6 = self->currentUnit;
                            n29 = currentUnit6 * 5;
                            n30 = n29 * 80;
                            if (i6 >= int16_t(Member(MonsterSlot, partCount, uint32_t(n30 + self.address + 0x1e484))))
                                break;
                            loopTurned();
                            n31 = (i6 + 1) * 4528;
                            character2 = Pointer<CCharacter>(self.address + currentUnit6 * 13584 + n31 + 0x1fcd0);
                            character2->motionNo = int16_t(Pointer<CMonstorUnit>(n30 + self.address)->slots[0].nextMotion);
                            character2->motionFlags = 0;
                            character2->motionOverride = Float(-1.0f).bits;
                            currentUnit7 = self->currentUnit;
                            n32 = currentUnit7 * 5;
                            nextMotionOverride7 = asFloat(Member(MonsterSlot, nextMotionOverride, uint32_t(n32 * 80 + self.address + 0x1e4c0)));
                            if (nextMotionOverride7 >= 0.0f)
                                Member(CCharacter, motionOverride, uint32_t(self.address + currentUnit7 * 13584 + n31 + 0x20930)) = nextMotionOverride7.bits;
                            i6++;
                        }
                    }
                    currentUnit8 = self->currentUnit;
                    n33 = currentUnit8 * 5;
                    Member(MonsterSlot, half0F4, uint32_t(n33 * 80 + self.address + 0x1e4c4)) = 0;
                }
                currentUnit9 = self->currentUnit;
                n34 = currentUnit9 * 5;
                n35 = n34 * 80 + self.address;
                if (Member(MonsterSlot, mimicState, uint32_t(n35 + 0x1e4a4)))
                {
                    if (self->uraDungeon)
                        Member(MonsterSlot, bin2, uint32_t(n35 + 0x1e3e0)) = 180;
                    Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
                    n1_Alloc = CDataAlloc2_1_Alloc(w.workBuffer, 2000);
                    currentUnit10 = self->currentUnit;
                    n36 = currentUnit10 * 5;
                    Member(MonsterSlot, polys, uint32_t(n36 * 80 + self.address + 0x1e41c)) = n1_Alloc;
                    monsterModel3 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel3->charas[0].vtable)->getPositionPtr, int(monsterModel3.address), int(frame + 0x90));
                    currentUnit11 = self->currentUnit;
                    n37 = currentUnit11 * 5;
                    setCollisionData2 = setCollisionData(w.nowDngMap, Member(MonsterSlot, polys, uint32_t(n37 * 80 + self.address + 0x1e41c)), frame + 0x90, 30.0f, 5.0f);
                    currentUnit12 = self->currentUnit;
                    n38 = currentUnit12 * 5;
                    Member(MonsterSlot, polyCount, uint32_t(n38 * 80 + self.address + 0x1e420)) = setCollisionData2;
                    currentUnit13 = self->currentUnit;
                    n39 = currentUnit13 * 5;
                    polyCount = Member(MonsterSlot, polyCount, uint32_t(n39 * 80 + self.address + 0x1e420));
                    x = asFloat(Pointer<FVector>(frame + 0x90)->x);
                    Pointer<BoxCorners>(frame + 0xc0)->maxX = (30.0f + x).bits;
                    n40 = frame + 0x94;
                    y = asFloat(Member(FVector, y, uint32_t(n40)));
                    Member(BoxCorners, maxY, frame + 0xc4) = (80.0f + y).bits;
                    n41 = frame + 0x98;
                    z = asFloat(Member(FVector, z, uint32_t(n41)));
                    Member(BoxCorners, maxZ, frame + 0xc8) = (30.0f + z).bits;
                    Member(BoxCorners, minX, frame + 0xd0) = (x - 30.0f).bits;
                    Member(BoxCorners, minY, frame + 0xd4) = (y - 80.0f).bits;
                    Member(BoxCorners, minZ, frame + 0xd8) = (z - 30.0f).bits;
                    for (i7 = 0; turn(i7 < 16); i7++)
                    {
                        if (i7 != self->currentUnit)
                        {
                            n42 = i7 * 5;
                            n43 = n42 * 80;
                            if (Pointer<MonsterSlot>(n43 + self.address + 0x1e3d0)->state == 2)
                            {
                                monsterModel4 = Pointer<MonsterModel>(self.address + i7 * 13584 + 0x1fcd0);
                                callAt<void>(Pointer<CCharacterVtbl>(monsterModel4->charas[0].vtable)->getPositionPtr, int(monsterModel4.address), int(frame + 0xe0));
                                CFrame_SetPosition(self->frame, frame + 0xe0);
                                f = 2.0f * (asFloat(*Pointer<uint32_t>(0x2a1870)) * asFloat(Member(MonsterSlot, collisionWidth, uint32_t(n43 + self.address + 0x1e418))));
                                CFrame_SetScale2(self->frame, f, f, f);
                                currentUnit14 = self->currentUnit;
                                n44 = currentUnit14 * 5;
                                n45 = n44 * 80 + self.address;
                                polyCount2 = Member(MonsterSlot, polyCount, uint32_t(n45 + 0x1e420));
                                pickUpNearPoly = CFrame_PickUpNearPoly(self->frame, Member(MonsterSlot, polys, uint32_t(n45 + 0x1e41c)) + polyCount2 * 80, frame + 0xc0);
                                currentUnit15 = self->currentUnit;
                                n46 = currentUnit15 * 5;
                                n47 = n46 * 80 + self.address;
                                Member(MonsterSlot, polyCount, uint32_t(n47 + 0x1e420)) += pickUpNearPoly;
                            }
                        }
                    }
                    currentUnit16 = self->currentUnit;
                    n48 = currentUnit16 * 5;
                    polyCount3 = Member(MonsterSlot, polyCount, uint32_t(n48 * 80 + self.address + 0x1e420));
                    if (polyCount3 >= 400)
                        printf(int(0x29cf88), polyCount3);
                    dmg = CMonstorUnit_CheckDmg(self);
                    if (dmg != 2)
                    {
                        if (dmg == 1)
                        {
                            currentUnit17 = self->currentUnit;
                            CRunScript_run(self.address + currentUnit17 * 72 + 0x54dd0, 110);
                            self->word50[int(self->currentUnit)] = 1;
                        }
                    }
                    else
                    {
                        currentUnit18 = self->currentUnit;
                        CRunScript_run(self.address + currentUnit18 * 72 + 0x54dd0, 120);
                        self->word50[int(self->currentUnit)] = 1;
                    }
                    currentUnit19 = self->currentUnit;
                    n49 = currentUnit19 << 2;
                    n50 = n49 + currentUnit19;
                    n51 = n50 * 80 + self.address;
                    if (int(Member(MonsterSlot, timer08, uint32_t(n51 + 0x1e3d8))) > 0)
                    {
                        CMonstorUnit_PalletStep(self);
                        currentUnit20 = self->currentUnit;
                        n52 = currentUnit20 * 5;
                        n53 = n52 * 80 + self.address + 0x1e468;
                        muteki = Member(MonsterSlot, muteki, uint32_t(n53));
                        if (muteki > 0)
                            Member(MonsterSlot, muteki, uint32_t(n53)) = muteki - 1;
                    }
                    else
                    {
                        if (!Pointer<CMonstorUnit>(n49 + self.address)->word50[0])
                        {
                            if (int16_t(Member(MonsterSlot, mimicState, uint32_t(n51 + 0x1e4a4))) == 1)
                            {
                                CRunScript_run(self.address + currentUnit19 * 72 + 0x54dd0, 50);
                                currentUnit21 = self->currentUnit;
                                n54 = currentUnit21 * 5;
                                Member(MonsterSlot, mimicState, uint32_t(n54 * 80 + self.address + 0x1e4a4)) = 65535;
                            }
                            else
                                CRunScript_run(self.address + currentUnit19 * 72 + 0x54dd0, 100);
                            self->word50[int(self->currentUnit)] = 1;
                        }
                        else
                        {
                            CRunScript_resume(self.address + currentUnit19 * 72 + 0x54dd0);
                            currentUnit22 = self->currentUnit;
                            if (Member(CRunScript, finished, uint32_t(self.address + currentUnit22 * 72 + 0x54e04)))
                                self->word50[currentUnit22] = 0;
                        }
                        monsterModel5 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                        callAt<void>(Pointer<CCharacterVtbl>(monsterModel5->charas[0].vtable)->getPositionPtr, int(monsterModel5.address), int(frame + 0x90));
                        currentUnit23 = self->currentUnit;
                        n55 = currentUnit23 * 5;
                        n56 = n55 * 80 + self.address;
                        if (asFloat(Member(MonsterSlot, push, uint32_t(n56 + 0x1e550))) > 0.0f)
                        {
                            sceVu0CopyVector(n56 + 0x1e430, n56 + 0x1e540);
                            currentUnit24 = self->currentUnit;
                            n57 = currentUnit24 * 5;
                            n58 = n57 * 80 + self.address;
                            Member(MonsterSlot, move, uint32_t(n58 + 0x1e450)) = Member(MonsterSlot, push, uint32_t(n58 + 0x1e550));
                            currentUnit25 = self->currentUnit;
                            n59 = currentUnit25 * 5;
                            n60 = n59 * 80 + self.address;
                            Member(MonsterSlot, push, uint32_t(n60 + 0x1e550)) = (asFloat(Member(MonsterSlot, push, uint32_t(n60 + 0x1e550))) - asFloat(Member(MonsterSlot, pushDecel, uint32_t(n60 + 0x1e554)))).bits;
                            currentUnit26 = self->currentUnit;
                            n61 = currentUnit26 * 5;
                            n62 = n61 * 80 + self.address + 0x1e550;
                            if (asFloat(Member(MonsterSlot, push, uint32_t(n62))) <= 0.0f)
                            {
                                Member(MonsterSlot, push, uint32_t(n62)) = 0;
                                currentUnit27 = self->currentUnit;
                                n63 = currentUnit27 * 5;
                                Member(MonsterSlot, move, uint32_t(n63 * 80 + self.address + 0x1e450)) = 0;
                            }
                        }
                        currentUnit28 = self->currentUnit;
                        n64 = currentUnit28 * 5;
                        if (int(Member(MonsterSlot, colOff, uint32_t(n64 * 80 + self.address + 0x1e478))) <= 0)
                            CMonstorUnit_MoveCheck2(self);
                        currentUnit29 = self->currentUnit;
                        n65 = currentUnit29 * 5;
                        if (int(Member(MonsterSlot, colOff, uint32_t(n65 * 80 + self.address + 0x1e478))) <= 0)
                            CMonstorUnit_MoveChecMonster(self);
                        currentUnit30 = self->currentUnit;
                        n66 = currentUnit30 * 5;
                        Member(MonsterSlot, polyCount, uint32_t(n66 * 80 + self.address + 0x1e420)) = polyCount;
                        currentUnit31 = self->currentUnit;
                        n67 = currentUnit31 * 5;
                        n68 = n67 * 80;
                        n69 = n68 + self.address;
                        move = asFloat(Member(MonsterSlot, move, uint32_t(n69 + 0x1e450)));
                        if (0.0f != move || (Member(MonsterSlot, fall, uint32_t(n69 + 0x1e458)) && 0.0f == move))
                        {
                            Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0x90)->x) + 10.0f * asFloat(Member(MonsterSlot, dirX, uint32_t(n68 + self.address + 0x1e430)))).bits;
                            currentUnit32 = self->currentUnit;
                            n70 = currentUnit32 * 5;
                            n71 = frame + 0xa4;
                            Member(FVector, y, uint32_t(n71)) = (asFloat(Member(FVector, y, uint32_t(n40))) + 10.0f * asFloat(Member(MonsterSlot, dirY, uint32_t(n70 * 80 + self.address + 0x1e434)))).bits;
                            currentUnit33 = self->currentUnit;
                            n72 = currentUnit33 * 5;
                            n73 = frame + 0xa8;
                            Member(FVector, z, uint32_t(n73)) = (asFloat(Member(FVector, z, uint32_t(n41))) + 10.0f * asFloat(Member(MonsterSlot, dirZ, uint32_t(n72 * 80 + self.address + 0x1e438)))).bits;
                            Member(FVector, y, uint32_t(n40)) = (asFloat(Member(FVector, y, uint32_t(n40))) + 5.0f).bits;
                            Member(FVector, y, uint32_t(n71)) = (asFloat(Member(FVector, y, uint32_t(n71))) + 5.0f).bits;
                            currentUnit34 = self->currentUnit;
                            n74 = currentUnit34 * 5;
                            n75 = n74 * 80 + self.address;
                            if (CheckHit(Member(MonsterSlot, polys, uint32_t(n75 + 0x1e41c)), Member(MonsterSlot, polyCount, uint32_t(n75 + 0x1e420)), frame + 0x90, frame + 0xa0, frame + 0xb0, 0, 0) >= 0)
                            {
                                currentUnit35 = self->currentUnit;
                                n76 = currentUnit35 * 5;
                                if (int(Member(MonsterSlot, colOff, uint32_t(n76 * 80 + self.address + 0x1e478))) <= 0)
                                {
                                    Member(FVector, y, uint32_t(n40)) = (asFloat(Member(FVector, y, uint32_t(n40))) - 5.0f).bits;
                                    currentUnit36 = self->currentUnit;
                                    n77 = currentUnit36 * 5;
                                    Member(MonsterSlot, move, uint32_t(n77 * 80 + self.address + 0x1e450)) = 0;
                                    monsterModel6 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel6->charas[0].vtable)->setPositionPtr, int(monsterModel6.address), int(frame + 0x90));
                                    goto L1;
                                }
                            }
                            Member(FVector, y, uint32_t(n40)) = (asFloat(Member(FVector, y, uint32_t(n40))) - 5.0f).bits;
                            currentUnit37 = self->currentUnit;
                            n78 = currentUnit37 * 5;
                            n79 = n78 * 80;
                            n80 = n79 + self.address;
                            if (Member(MonsterSlot, fall, uint32_t(n80 + 0x1e458)) && asFloat(Member(MonsterSlot, height, uint32_t(n80 + 0x1e488))) > asFloat(*Pointer<uint32_t>(0x2a1898)))
                            {
                                Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0x90)->x) + asFloat(Member(MonsterSlot, dirX, uint32_t(n80 + 0x1e430))) * asFloat(Member(MonsterSlot, move, uint32_t(n80 + 0x1e450)))).bits;
                                currentUnit38 = self->currentUnit;
                                n81 = currentUnit38 * 5;
                                n82 = n81 * 80 + self.address;
                                Member(FVector, y, uint32_t(n71)) = (asFloat(Member(FVector, y, uint32_t(n40))) + (asFloat(Member(MonsterSlot, dirY, uint32_t(n82 + 0x1e434))) * asFloat(Member(MonsterSlot, move, uint32_t(n82 + 0x1e450))) - asFloat(*Pointer<uint32_t>(0x2a1d0c)))).bits;
                                currentUnit39 = self->currentUnit;
                                n83 = currentUnit39 * 5;
                                n84 = n83 * 80 + self.address;
                                Member(FVector, z, uint32_t(n73)) = (asFloat(Member(FVector, z, uint32_t(n41))) + asFloat(Member(MonsterSlot, dirZ, uint32_t(n84 + 0x1e438))) * asFloat(Member(MonsterSlot, move, uint32_t(n84 + 0x1e450)))).bits;
                            }
                            else
                            {
                                n85 = n79 + self.address;
                                Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0x90)->x) + asFloat(Member(MonsterSlot, dirX, uint32_t(n85 + 0x1e430))) * asFloat(Member(MonsterSlot, move, uint32_t(n85 + 0x1e450)))).bits;
                                currentUnit40 = self->currentUnit;
                                n86 = currentUnit40 * 5;
                                n87 = n86 * 80 + self.address;
                                Member(FVector, y, uint32_t(n71)) = (asFloat(Member(FVector, y, uint32_t(n40))) + asFloat(Member(MonsterSlot, dirY, uint32_t(n87 + 0x1e434))) * asFloat(Member(MonsterSlot, move, uint32_t(n87 + 0x1e450)))).bits;
                                currentUnit41 = self->currentUnit;
                                n88 = currentUnit41 * 5;
                                n89 = n88 * 80 + self.address;
                                Member(FVector, z, uint32_t(n73)) = (asFloat(Member(FVector, z, uint32_t(n41))) + asFloat(Member(MonsterSlot, dirZ, uint32_t(n89 + 0x1e438))) * asFloat(Member(MonsterSlot, move, uint32_t(n89 + 0x1e450)))).bits;
                            }
                            monsterModel7 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                            callAt<void>(Pointer<CCharacterVtbl>(monsterModel7->charas[0].vtable)->setPositionPtr, int(monsterModel7.address), int(frame + 0xa0));
                            currentUnit42 = self->currentUnit;
                            n90 = currentUnit42 * 5;
                            n91 = n90 * 80 + self.address;
                            if (Member(MonsterSlot, fall, uint32_t(n91 + 0x1e458)) && asFloat(Member(MonsterSlot, height, uint32_t(n91 + 0x1e488))) > asFloat(*Pointer<uint32_t>(0x2a1898)))
                            {
                                distVector2 = DistVector2(frame + 0xa0, frame + 0x90);
                                currentUnit43 = self->currentUnit;
                                n92 = currentUnit43 * 5;
                                Member(MonsterSlot, move, uint32_t(n92 * 80 + self.address + 0x1e450)) = distVector2.bits;
                                Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) - asFloat(Pointer<FVector>(frame + 0x90)->x)).bits;
                                Member(FVector, y, uint32_t(n71)) = (asFloat(Member(FVector, y, uint32_t(n71))) - asFloat(Member(FVector, y, uint32_t(n40)))).bits;
                                Member(FVector, z, uint32_t(n73)) = (asFloat(Member(FVector, z, uint32_t(n73))) - asFloat(Member(FVector, z, uint32_t(n41)))).bits;
                                currentUnit44 = self->currentUnit;
                                n93 = currentUnit44 * 5;
                                sceVu0Normalize(self.address + n93 * 80 + 0x1e430, frame + 0xa0);
                            }
                        L1:
                            monsterModel8 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                            callAt<void>(Pointer<CCharacterVtbl>(monsterModel8->charas[0].vtable)->getPositionPtr, int(monsterModel8.address), int(frame + 0xf0));
                            Member(FVector, y, frame + 0xf4) = (asFloat(Member(FVector, y, frame + 0xf4)) + 5.0f).bits;
                            currentUnit45 = self->currentUnit;
                            n94 = currentUnit45 * 5;
                            n95 = n94 * 80 + self.address;
                            if (CheckWidth(Member(MonsterSlot, polys, uint32_t(n95 + 0x1e41c)), Member(MonsterSlot, polyCount, uint32_t(n95 + 0x1e420)), frame + 0xf0, asFloat(Member(MonsterSlot, radius, uint32_t(n95 + 0x1e414))), frame + 0x100, 0))
                            {
                                Member(FVector, y, frame + 0x104) = (asFloat(Member(FVector, y, frame + 0x104)) - 5.0f).bits;
                                monsterModel9 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                                callAt<void>(Pointer<CCharacterVtbl>(monsterModel9->charas[0].vtable)->setPositionPtr, int(monsterModel9.address), int(frame + 0x100));
                            }
                        }
                        currentUnit46 = self->currentUnit;
                        n96 = currentUnit46 * 5;
                        Member(MonsterSlot, height, uint32_t(n96 * 80 + self.address + 0x1e488)) = 0;
                        monsterModel10 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                        callAt<void>(Pointer<CCharacterVtbl>(monsterModel10->charas[0].vtable)->getPositionPtr, int(monsterModel10.address), int(frame + 0x90));
                        Member(FVector, y, uint32_t(n40)) = (asFloat(Member(FVector, y, uint32_t(n40))) + 10.0f).bits;
                        currentUnit47 = self->currentUnit;
                        n97 = currentUnit47 * 5;
                        n98 = n97 * 80 + self.address;
                        if (CheckHitVertical(Member(MonsterSlot, polys, uint32_t(n98 + 0x1e41c)), Member(MonsterSlot, polyCount, uint32_t(n98 + 0x1e420)), frame + 0x90, -130.0f, frame + 0xb0, 0) >= 0)
                        {
                            f2 = asFloat(Member(FVector, y, uint32_t(n40))) - 10.0f;
                            Member(FVector, y, uint32_t(n40)) = f2.bits;
                            n99 = frame + 0xb4;
                            f3 = asFloat(*Pointer<uint32_t>(n99));
                            if (f2 < f3)
                            {
                                Member(FVector, y, uint32_t(n40)) = f3.bits;
                                currentUnit48 = self->currentUnit;
                                n100 = currentUnit48 * 5;
                                n101 = n100 * 80 + self.address;
                                if (Member(MonsterSlot, fall, uint32_t(n101 + 0x1e458)))
                                {
                                    Member(MonsterSlot, dirY, uint32_t(n101 + 0x1e434)) = (asFloat(Member(MonsterSlot, dirY, uint32_t(n101 + 0x1e434))) * -1.0f).bits;
                                    currentUnit49 = self->currentUnit;
                                    n102 = currentUnit49 * 5;
                                    n103 = n102 * 80 + self.address;
                                    dirY = asFloat(Member(MonsterSlot, dirY, uint32_t(n103 + 0x1e434)));
                                    if (dirY > 0.0f)
                                    {
                                        Member(MonsterSlot, move, uint32_t(n103 + 0x1e450)) = (asFloat(Member(MonsterSlot, move, uint32_t(n103 + 0x1e450))) * (0.5f * (2.0f - dirY))).bits;
                                        currentUnit50 = self->currentUnit;
                                        n104 = currentUnit50 * 5;
                                        n105 = n104 * 80 + self.address + 0x1e450;
                                        if (asFloat(Member(MonsterSlot, move, uint32_t(n105))) < asFloat(*Pointer<uint32_t>(0x2a1d0c)))
                                            Member(MonsterSlot, move, uint32_t(n105)) = 0;
                                    }
                                }
                            }
                            currentUnit51 = self->currentUnit;
                            n106 = currentUnit51 * 5;
                            Member(MonsterSlot, height, uint32_t(n106 * 80 + self.address + 0x1e488)) = (asFloat(Member(FVector, y, uint32_t(n40))) - asFloat(*Pointer<uint32_t>(n99))).bits;
                            currentUnit52 = self->currentUnit;
                            n107 = currentUnit52 * 5;
                            Member(MonsterSlot, groundY, uint32_t(n107 * 80 + self.address + 0x1e48c)) = *Pointer<uint32_t>(n99);
                            currentUnit53 = self->currentUnit;
                            n108 = currentUnit53 * 5;
                            if (Member(MonsterSlot, fall, uint32_t(n108 * 80 + self.address + 0x1e458)))
                            {
                                monsterModel11 = Pointer<MonsterModel>(self.address + currentUnit53 * 13584 + 0x1fcd0);
                                callAt<void>(Pointer<CCharacterVtbl>(monsterModel11->charas[0].vtable)->setPositionPtr, int(monsterModel11.address), int(frame + 0x90));
                                currentUnit54 = self->currentUnit;
                                n109 = currentUnit54 * 5;
                                if (!Member(MonsterSlot, gravity, uint32_t(n109 * 80 + self.address + 0x1e4a6)))
                                {
                                    monsterModel12 = Pointer<MonsterModel>(self.address + currentUnit54 * 13584 + 0x1fcd0);
                                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel12->charas[0].vtable)->setPositionPtr, int(monsterModel12.address), int(frame + 0xb0));
                                }
                            }
                        }
                        currentUnit55 = self->currentUnit;
                        n110 = currentUnit55 * 5;
                        if (0.0f != asFloat(Member(MonsterSlot, rotation, uint32_t(n110 * 80 + self.address + 0x1e454))))
                        {
                            monsterModel13 = Pointer<MonsterModel>(self.address + currentUnit55 * 13584 + 0x1fcd0);
                            callAt<void>(Pointer<CCharacterVtbl>(monsterModel13->charas[0].vtable)->getPositionPtr, int(monsterModel13.address), int(frame + 0x110));
                            monsterModel14 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                            callAt<void>(Pointer<CCharacterVtbl>(monsterModel14->charas[0].vtable)->getRotationPtr, int(monsterModel14.address), int(frame + 0x120));
                            currentUnit56 = self->currentUnit;
                            n111 = currentUnit56 * 5;
                            sceVu0SubVector(frame + 0x130, self.address + n111 * 80 + 0x1e440, frame + 0x110);
                            atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0x130)->x), asFloat(Member(FVector, z, frame + 0x138)));
                            n112 = frame + 0x124;
                            currentUnit57 = self->currentUnit;
                            n113 = currentUnit57 * 5;
                            y2 = asFloat(Member(FVector, y, uint32_t(n112)));
                            rotation = asFloat(Member(MonsterSlot, rotation, uint32_t(n113 * 80 + self.address + 0x1e454)));
                            Member(FVector, y, uint32_t(n112)) = AngleInterpolate(y2, atan2f2, rotation, 0).bits;
                            monsterModel15 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                            callAt<void>(Pointer<CCharacterVtbl>(monsterModel15->charas[0].vtable)->setRotationPtr, int(monsterModel15.address), int(frame + 0x120), Float(y2), Float(atan2f2), Float(rotation));
                            if (!AngleCmp(asFloat(Member(FVector, y, uint32_t(n112))), atan2f2, asFloat(*Pointer<uint32_t>(0x2a1d8c))))
                            {
                                currentUnit58 = self->currentUnit;
                                n114 = currentUnit58 * 5;
                                Member(MonsterSlot, rotation, uint32_t(n114 * 80 + self.address + 0x1e454)) = 0;
                            }
                        }
                        currentUnit59 = self->currentUnit;
                        n115 = currentUnit59 * 5;
                        n116 = n115 * 80 + self.address + 0x1e468;
                        muteki2 = Member(MonsterSlot, muteki, uint32_t(n116));
                        if (muteki2 > 0)
                            Member(MonsterSlot, muteki, uint32_t(n116)) = muteki2 - 1;
                        currentUnit60 = self->currentUnit;
                        n117 = currentUnit60 * 5;
                        n118 = n117 * 80 + self.address + 0x1e478;
                        colOff = Member(MonsterSlot, colOff, uint32_t(n118));
                        if (colOff > 0)
                            Member(MonsterSlot, colOff, uint32_t(n118)) = colOff - 1;
                        currentUnit61 = self->currentUnit;
                        n119 = currentUnit61 * 48 + self.address;
                        if (Member(MonsterShot, state, uint32_t(n119 + 0x5ff74)) == 2)
                        {
                            n120 = currentUnit61 * 5;
                            shot = int16_t(Member(MonsterSlot, shot, uint32_t(n120 * 80 + self.address + 0x1e47c)));
                            dunMonsterData = Pointer<CShotEffectPack>(w.dunMonsterData);
                            CSHOT_EFFECT_Set(dunMonsterData.address + shot * 41312, n119 + 0x5ff60, n119 + 0x5ff50, -1, -1, 0, 0, -1);
                            dunMonsterData->lastEffect = shot;
                            CSHOT_EFFECT_PACK_SetUserID2(w.dunMonsterData, self->currentUnit);
                            currentUnit62 = self->currentUnit;
                            dmg2 = Member(MonsterShot, dmg, uint32_t(currentUnit62 * 48 + self.address + 0x5ff78));
                            if (dmg2 != -1)
                                CSHOT_EFFECT_PACK_SetDmg(w.dunMonsterData, dmg2);
                            currentUnit63 = self->currentUnit;
                            Member(MonsterShot, state, uint32_t(currentUnit63 * 48 + self.address + 0x5ff74)) = 0;
                        }
                        currentUnit64 = self->currentUnit;
                        n121 = currentUnit64 * 48 + self.address;
                        if (Member(MonsterShot, state, uint32_t(n121 + 0x60274)) == 2)
                        {
                            n122 = currentUnit64 * 5;
                            shot2 = int16_t(Member(MonsterSlot, shot2, uint32_t(n122 * 80 + self.address + 0x1e47e)));
                            dunMonsterData2 = Pointer<CShotEffectPack>(w.dunMonsterData);
                            CSHOT_EFFECT_Set(dunMonsterData2.address + shot2 * 41312, n121 + 0x60260, n121 + 0x60250, -1, -1, 0, 0, -1);
                            dunMonsterData2->lastEffect = shot2;
                            CSHOT_EFFECT_PACK_SetUserID2(w.dunMonsterData, self->currentUnit);
                            currentUnit65 = self->currentUnit;
                            dmg3 = Member(MonsterShot, dmg, uint32_t(currentUnit65 * 48 + self.address + 0x60278));
                            if (dmg3 != -1)
                                CSHOT_EFFECT_PACK_SetDmg(w.dunMonsterData, dmg3);
                            currentUnit66 = self->currentUnit;
                            Member(MonsterShot, state, uint32_t(currentUnit66 * 48 + self.address + 0x60274)) = 0;
                        }
                        CMonstorUnit_PalletStep(self);
                        CMonstorUnit_SoundCheck(self);
                        currentUnit67 = self->currentUnit;
                        n123 = currentUnit67 * 5;
                        if (Pointer<MonsterSlot>(n123 * 80 + self.address + 0x1e3d0)->state == 0xffffffff)
                        {
                            dunStatus = Pointer<CDngStatusData>(w.dunStatus);
                            chara = int8_t(dunStatus->chara);
                            weaponSlots = int8_t(Pointer<CDngStatusData>(chara + dunStatus.address)->weaponSlots[0]);
                            weaponHave = Pointer<WeaponHave>(dunStatus.address + chara * 2728 + weaponSlots * 248 + 17676);
                            n124 = 0;
                            if (!CDngStatusData_CheckDefaultWeapon(dunStatus, chara))
                                n124 = 1;
                            if (int16_t(weaponHave->weaponId) == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
                                n124 = 1;
                            currentUnit68 = self->currentUnit;
                            n125 = currentUnit68 * 5;
                            if (Member(MonsterSlot, killedBy, uint32_t(n125 * 80 + self.address + 0x1e3d4)) == chara && !n124)
                            {
                                weaponMaxExp = GetWeaponMaxExp(weaponHave);
                                currentUnit69 = self->currentUnit;
                                n126 = currentUnit69 * 5;
                                points = Member(MonsterSlot, points, uint32_t(n126 * 80 + self.address + 0x1e480));
                                if (self->uraDungeon)
                                    points = points << 1;
                                n127 = currentUnit69 * 9;
                                if (Member(MonsterUnitWork, hitStatus, uint32_t(n127 * 144 + self.address + 0x55754)) & 8192)
                                    points = fptosi(Float(points) * asFloat(*Pointer<uint32_t>(0x2a1af8)));
                                if (Pointer<CDngStatusData>(w.dunStatus)->limitZone == 10)
                                {
                                    weaponHave->abs -= points;
                                    if (int16_t(weaponHave->abs) <= 0)
                                        weaponHave->abs = 0;
                                }
                                else
                                {
                                    n128 = portSite(0x1df2a0, {{7, uint32_t(points)}, {19, uint32_t(weaponHave.address)}}, 7);
                                    abs2 = int16_t(weaponHave->abs);
                                    if (abs2 < weaponMaxExp)
                                    {
                                        n129 = abs2 + n128;
                                        if (n129 >= weaponMaxExp)
                                        {
                                            weaponHave->abs = weaponMaxExp;
                                            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
                                            dngMessMan().itemValue1 = int16_t(weaponHave->level);
                                            dngMessMan().messageId = 150;
                                            dngMessMan().framesLeft = 480;
                                            dngMessMan().altWindow = 0;
                                            weaponHave->abs = weaponMaxExp;
                                        }
                                        else
                                            weaponHave->abs = n129;
                                    }
                                }
                            }
                            currentUnit70 = self->currentUnit;
                            n130 = currentUnit70 * 9;
                            if (Member(MonsterUnitWork, hitStatus, uint32_t(n130 * 144 + self.address + 0x55754)) & 16)
                                CUserStatus_AddDrink(w.dunStatus, chara, 10, 255.0f);
                            currentUnit71 = self->currentUnit;
                            n131 = currentUnit71 * 5;
                            if (int(Member(MonsterSlot, dropItem, uint32_t(n131 * 80 + self.address + 0x1e40c))) > 0)
                            {
                                monsterModel16 = Pointer<MonsterModel>(self.address + currentUnit71 * 13584 + 0x1fcd0);
                                callAt<void>(Pointer<CCharacterVtbl>(monsterModel16->charas[0].vtable)->getPositionPtr, int(monsterModel16.address), int(frame + 0x140));
                                Pointer<FVector>(frame + 0x140)->x = (asFloat(Pointer<FVector>(frame + 0x140)->x) + 1.5f).bits;
                                currentUnit72 = self->currentUnit;
                                n132 = currentUnit72 * 5;
                                Member(FVector, y, frame + 0x144) = (asFloat(Member(FVector, y, frame + 0x144)) - asFloat(Member(MonsterSlot, height, uint32_t(n132 * 80 + self.address + 0x1e488)))).bits;
                                Pointer<FVector>(frame + 0x140)->x = (asFloat(Pointer<FVector>(frame + 0x140)->x) + 1.5f).bits;
                                currentUnit73 = self->currentUnit;
                                n133 = currentUnit73 * 5;
                                CRandomItem_Set(w.dunRandomItem, frame + 0x140, 1, Member(MonsterSlot, dropItem, uint32_t(n133 * 80 + self.address + 0x1e40c)), -1);
                                currentUnit74 = self->currentUnit;
                                n134 = currentUnit74 * 5;
                                Member(MonsterSlot, dropChance, uint32_t(n134 * 80 + self.address + 0x1e408)) = 0;
                            }
                            currentUnit75 = self->currentUnit;
                            n135 = currentUnit75 * 5;
                            n136 = n135 * 80 + self.address;
                            if (int16_t(Member(MonsterSlot, half040, uint32_t(n136 + 0x1e410))) != 2 && Member(MonsterSlot, half0DA, uint32_t(n136 + 0x1e4aa)))
                            {
                                printf(int(0x29cf90), int(int16_t(Member(MonsterSlot, dropItem2, uint32_t(n136 + 0x1e470)))));
                                currentUnit76 = self->currentUnit;
                                n137 = currentUnit76 * 5;
                                n138 = n137 * 80 + self.address;
                                if (int16_t(Member(MonsterSlot, dropItem2, uint32_t(n138 + 0x1e470))) == -1 && int16_t(Member(MonsterSlot, item0E0, uint32_t(n138 + 0x1e4b0))) != -1 && 100.0f * Float(rand()) / 2.1474836e+09f < 10.0f)
                                {
                                    currentUnit77 = self->currentUnit;
                                    n139 = currentUnit77 * 5;
                                    n140 = n139 * 80 + self.address;
                                    Member(MonsterSlot, dropItem2, uint32_t(n140 + 0x1e470)) = Member(MonsterSlot, item0E0, uint32_t(n140 + 0x1e4b0));
                                }
                                currentUnit78 = self->currentUnit;
                                n141 = currentUnit78 * 5;
                                dropItem2 = int16_t(Member(MonsterSlot, dropItem2, uint32_t(n141 * 80 + self.address + 0x1e470)));
                                if (dropItem2 != -1)
                                {
                                    if (SetGateKeyStack(dropItem2))
                                    {
                                        monsterModel17 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                                        callAt<void>(Pointer<CCharacterVtbl>(monsterModel17->charas[0].vtable)->getPositionPtr, int(monsterModel17.address), int(frame + 0x150));
                                        currentUnit79 = self->currentUnit;
                                        n142 = currentUnit79 * 5;
                                        Member(FVector, y, frame + 0x154) = (asFloat(Member(FVector, y, frame + 0x154)) - asFloat(Member(MonsterSlot, height, uint32_t(n142 * 80 + self.address + 0x1e488)))).bits;
                                        currentUnit80 = self->currentUnit;
                                        n143 = currentUnit80 * 5;
                                        CRandomItem_Set(w.dunRandomItem, frame + 0x150, 1, -1, int16_t(Member(MonsterSlot, dropItem2, uint32_t(n143 * 80 + self.address + 0x1e470))));
                                    }
                                }
                                else
                                {
                                    selectAttachi = CMonstorUnit_SelectAttachi(self);
                                    currentUnit81 = self->currentUnit;
                                    n144 = currentUnit81 * 5;
                                    n145 = n144 * 80;
                                    if (Member(MonsterSlot, killedBy, uint32_t(n145 + self.address + 0x1e3d4)) == 0xffffffff && selectAttachi != -1)
                                    {
                                        monsterModel18 = Pointer<MonsterModel>(self.address + currentUnit81 * 13584 + 0x1fcd0);
                                        callAt<void>(Pointer<CCharacterVtbl>(monsterModel18->charas[0].vtable)->getPositionPtr, int(monsterModel18.address), int(frame + 0x160), n145);
                                        currentUnit82 = self->currentUnit;
                                        n146 = currentUnit82 * 5;
                                        Member(FVector, y, frame + 0x164) = (asFloat(Member(FVector, y, frame + 0x164)) - asFloat(Member(MonsterSlot, height, uint32_t(n146 * 80 + self.address + 0x1e488)))).bits;
                                        CRandomItem_Set(w.dunRandomItem, frame + 0x160, 1, -1, selectAttachi);
                                        currentUnit83 = self->currentUnit;
                                        n147 = currentUnit83 * 5;
                                        Member(MonsterSlot, dropItem2, uint32_t(n147 * 80 + self.address + 0x1e470)) = selectAttachi;
                                    }
                                    else
                                        Member(MonsterSlot, dropItem2, uint32_t(n145 + self.address + 0x1e470)) = 65535;
                                }
                                currentUnit84 = self->currentUnit;
                                n148 = currentUnit84 * 5;
                                if (int16_t(Member(MonsterSlot, dropItem2, uint32_t(n148 * 80 + self.address + 0x1e470))) == -1)
                                {
                                    fptosi2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                                    currentUnit85 = self->currentUnit;
                                    n149 = currentUnit85 * 5;
                                    n150 = n149 * 80 + self.address;
                                    if (fptosi2 < int(Member(MonsterSlot, dropChance, uint32_t(n150 + 0x1e408))))
                                    {
                                        dropAmount = Member(MonsterSlot, dropAmount, uint32_t(n150 + 0x1e404));
                                        f4 = Float(dropAmount) * Float(rand()) / 2.0f / 2.1474836e+09f;
                                        dptoli2 = dropAmount + fptosi(f4);
                                        n151 = currentUnit85 * 9;
                                        hitStatus = Member(MonsterUnitWork, hitStatus, uint32_t(n151 * 144 + self.address + 0x55754));
                                        if (hitStatus & 2)
                                            dptoli2 = dptoli2 << 1;
                                        if (hitStatus & 4 && dptoli2 >= 2)
                                            dptoli2 = dptoli(dpmul(litodp(dptoli2), 0x3fe0000000000000));
                                        monsterModel19 = Pointer<MonsterModel>(self.address + currentUnit85 * 13584 + 0x1fcd0);
                                        callAt<void>(Pointer<CCharacterVtbl>(monsterModel19->charas[0].vtable)->getPositionPtr, int(monsterModel19.address), int(frame + 0x170), Float(f4));
                                        currentUnit86 = self->currentUnit;
                                        n152 = currentUnit86 * 5;
                                        Member(FVector, y, frame + 0x174) = (asFloat(Member(FVector, y, frame + 0x174)) - asFloat(Member(MonsterSlot, height, uint32_t(n152 * 80 + self.address + 0x1e488)))).bits;
                                        CRandomItem_Set(w.dunRandomItem, frame + 0x170, 1, dptoli2, -1);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            i4++;
        }
    }

    // void CMonstorUnit::CheckDmg(): the monsters hit: the damage, its elements, the hit values shown. The HP's
    // subtraction (0x1DC3F4) stays the port's cheats' hook.
    DC_FUNCTION(0x1d9f10, "CheckDmg__12CMonstorUnitFv", int, CMonstorUnit_CheckDmg, (Pointer<CMonstorUnit> self))
    {
        Frame<0x270> frame;
        World &w = world();
        int n, n2, currentUnit, n3, i, currentUnit2, n4, n5, n6, damage;
        int n7, n8, n9, set, currentUnit3, lastSet, lastSet2, currentUnit4, n10, n11;
        int dunCollision2, n12, n13, dunCollision3, currentUnit5, n14, n15, n16, currentUnit6, n17;
        int currentUnit7, n18, n19, currentUnit8, n20, currentUnit9, n21, currentUnit10, n22, currentUnit11;
        int n23, n24, currentUnit12, n25, n26, currentUnit13, n27, n28, currentUnit14, n29;
        int currentUnit15, n30, currentUnit16, n31, currentUnit17, n32, n33, currentUnit18, n34, currentUnit19;
        int n35, currentUnit20, n36, currentUnit21, n37, n38, currentUnit22, n39, n40, currentUnit23;
        int n41, currentUnit24, n42, currentUnit25, n43, currentUnit26, n44, n45, currentUnit27, n46;
        int n47, currentUnit28, n48, n49, currentUnit29, n50, n51, fptosi2, currentUnit30, n52;
        int n53, currentUnit31, n55, n56, n57, n58, n59, n60, n61, dunCollision4;
        int i2, n62, n63, n64, dunCollision5, n65, ownerUnit, currentUnit32, currentUnit33, n66;
        int n67, n68, currentUnit34, n69, currentUnit35, n70, i3, currentUnit36, n71, n72;
        int n73, n74, currentUnit37, n75, currentUnit38, n76, n77, currentUnit39, n78, n79;
        int currentUnit40, n80, n81, tagKind, currentUnit41, n82, currentUnit42, monDmgKind, n83, n84;
        int n85, currentUnit43, n86, i4, n87, currentUnit44, n89, tagId, tagKind2, currentUnit45;
        int n90, currentUnit46, n91, n92, currentUnit47, n93, currentUnit48, n94, n95, currentUnit49;
        int n96, currentUnit50, n97, currentUnit51, n98, tagKind3, currentUnit52, n99, n100, dunNumber;
        int currentUnit53, n101, currentUnit54, n102, n103, currentUnit55, n104, n105, currentUnit56, n106;
        int n107, currentUnit57, monDmgKind2, n108, n109, n110, currentUnit58, n111, monDmgKind3, dunStatus;
        int weaponSlots, n113, currentUnit59, n114, n115, monDmgStatic, n116, monDmgStatic2, currentUnit60, n117;
        int currentUnit61, n118, n119, currentUnit62, n120, currentUnit63, n121, currentUnit64, n122, n123;
        int n124, currentUnit65, n125, currentUnit66, n126, currentUnit67, n127, currentUnit68, n128, currentUnit69;
        int n129, n130, statusChance, n131, currentUnit70, n132, currentUnit71, n133, n134, n135;
        int currentUnit72, n136, currentUnit73, n137, currentUnit74, n138, currentUnit75, n139, currentUnit76, n140;
        int n141, n142, n143, n144, dunStatus2, weaponSlots2, n145, word64, n146, n147;
        int n148, word68, fptosi3, i5, n149, n150, currentUnit78, n151, n152, currentUnit79;
        int n153, currentUnit80, n154, n155, life, n156, currentUnit81, n157, n158, currentUnit82;
        int n159, currentUnit83, n160, n161, currentUnit84, n162, currentUnit85, n163, currentUnit86, n164;
        int currentUnit87, n165, currentUnit88, n166, currentUnit89, n167, currentUnit90, n168, currentUnit91, n169;
        int currentUnit92, n170, currentUnit93, n171, currentUnit94, n172, currentUnit95, n173, currentUnit96, n174;
        int currentUnit97, n175;
        Float motionFrame, radius, knockAngle, f, f2, f3, f4, frameFrom, motionFrame2, radius2;
        Float distVector2, f5, motionFrame3, f6, f7, f8, f9, f10, distVector22, f11;
        Float f12, f13, f14, f15, f16, f17;
        Pointer<CCollisionData> dunCollision, dunCollision6;
        Pointer<MonsterModel> monsterModel, monsterModel2, monsterModel3, monsterModel4, monsterModel5, monsterModel6;
        uint32_t n54, n88, attribute, n112, currentUnit77, dunStatus3;
        Pointer<CMonstorUnit> monstorUnit;
        Pointer<CollisionEntry> collisionEntry, collisionEntry2, collisionEntry3, collisionEntry4, collisionEntry5;
        Pointer<CHitPointMark> hitPointMark, hitPointMark2;
        Pointer<WeaponHave> weaponHave;
        n = 0;
        n2 = 0;
        currentUnit = self->currentUnit;
        n3 = currentUnit * 5;
        if (int(Member(MonsterSlot, timer08, uint32_t(n3 * 80 + self.address + 0x1e3d8))) <= 0)
        {
            for (i = 0; turn(i < 16); i++)
            {
                currentUnit2 = self->currentUnit;
                n4 = currentUnit2 * 848;
                n5 = i << 2;
                n6 = n5 + (n4 + self.address);
                if (Element(DamageCols, used, uint32_t(n6 + 0x5a650)))
                {
                    motionFrame = asFloat(Member(MonsterModel, charas[0].motionFrame, uint32_t(currentUnit2 * 13584 + self.address + 0x1ffc0)));
                    if (asFloat(Element(DamageCols, frameFrom, uint32_t(n6 + 0x5a5d0))) < motionFrame && asFloat(Element(DamageCols, frameTo, uint32_t(n6 + 0x5a610))) > motionFrame)
                    {
                        damage = Element(DamageCols, damage, uint32_t(n6 + 0x5a4d0));
                        n7 = currentUnit2 * 5;
                        if (int(Member(MonsterSlot, bin2, uint32_t(n7 * 80 + self.address + 0x1e3e0))) > 0)
                            damage = damage << 1;
                        n8 = self.address + n4;
                        n9 = n5 + n8;
                        radius = asFloat(Element(DamageCols, radius, uint32_t(n9 + 0x5a490)));
                        set = CCollisionData_Set(w.dunCollision, n8 + (i << 4) + 0x5a350, damage, 2, radius, 0.0f, 1, Element(DamageCols, kind, uint32_t(n9 + 0x5a510)), Element(DamageCols, attribute, uint32_t(n9 + 0x5a590)), 0);
                        currentUnit3 = self->currentUnit;
                        dunCollision = Pointer<CCollisionData>(w.dunCollision);
                        lastSet = dunCollision->lastSet;
                        Pointer<CollisionEntry>(lastSet * 160 + dunCollision.address)->tagKind = currentUnit3 * 5 + 200;
                        lastSet2 = dunCollision->lastSet;
                        Pointer<CollisionEntry>(lastSet2 * 160 + dunCollision.address)->tagId = i;
                        currentUnit4 = self->currentUnit;
                        n10 = n5 + (currentUnit4 * 848 + self.address);
                        if (Element(DamageCols, kind, uint32_t(n10 + 0x5a510)) == 3)
                        {
                            knockAngle = asFloat(Element(DamageCols, knockAngle, uint32_t(n10 + 370000)));
                            if (0.0f == knockAngle)
                            {
                                sceVu0CopyVector(frame + 0x110, 0x1ea1d30);
                                monsterModel = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x120), Float(radius), Float(0.0f));
                                Pointer<FVector>(frame + 0x110)->x = (asFloat(Pointer<FVector>(frame + 0x110)->x) - asFloat(Pointer<FVector>(frame + 0x120)->x)).bits;
                                Member(FVector, y, frame + 0x114) = 0;
                                Member(FVector, z, frame + 0x118) = (asFloat(Member(FVector, z, frame + 0x118)) - asFloat(Member(FVector, z, frame + 0x128))).bits;
                                Member(FVector, w, frame + 0x11c) = Float(1.0f).bits;
                                n11 = frame + 0x110;
                                sceVu0Normalize(n11, n11);
                                dunCollision2 = w.dunCollision;
                                sceVu0Normalize(frame + 0x250, frame + 0x110);
                                sceVu0ScaleVectorXYZ(dunCollision2 + set * 160 + 32, frame + 0x250, 1.0f);
                            }
                            else
                            {
                                if (knockAngle >= 180.0f)
                                    knockAngle -= 360.0f;
                                f = asFloat(*Pointer<uint32_t>(0x2a1968)) * knockAngle;
                                monsterModel2 = Pointer<MonsterModel>(self.address + currentUnit4 * 13584 + 0x1fcd0);
                                n12 = callAt<int>(Pointer<CCharacterVtbl>(monsterModel2->charas[0].vtable)->getRotation, int(monsterModel2.address), Float(radius), Float(0.0f));
                                f2 = f + asFloat(*Pointer<uint32_t>(n12 + 4));
                                f3 = asFloat(*Pointer<uint32_t>(0x2a1d68));
                                if (f2 > f3)
                                    f2 -= f3;
                                if (f2 < asFloat(*Pointer<uint32_t>(0x2a1d6c)))
                                    f2 += asFloat(*Pointer<uint32_t>(0x2a1d70));
                                *Pointer<Quad>(frame + 0x130) = *Pointer<Quad>(0x291820);
                                sceVu0UnitMatrix(frame + 0x180);
                                sceVu0RotMatrixY(frame + 0x140, frame + 0x180, f2);
                                n13 = frame + 0x130;
                                sceVu0ApplyMatrix(n13, frame + 0x140, n13);
                                dunCollision3 = w.dunCollision;
                                sceVu0Normalize(frame + 0x260, frame + 0x130);
                                sceVu0ScaleVectorXYZ(dunCollision3 + set * 160 + 32, frame + 0x260, 1.0f);
                            }
                        }
                    }
                }
            }
        }
        currentUnit5 = self->currentUnit;
        n14 = currentUnit5 * 5;
        n15 = n14 * 80 + self.address;
        if (int(Member(MonsterSlot, life, uint32_t(n15 + 0x1e3f4))) <= 0)
        {
            n16 = n15 + 0x1e3d8;
            if (int(Member(MonsterSlot, timer08, uint32_t(n16))) > 0)
            {
                Member(MonsterSlot, timer08, uint32_t(n16)) = 0;
                currentUnit6 = self->currentUnit;
                n17 = currentUnit6 * 5;
                Member(MonsterSlot, half0F4, uint32_t(n17 * 80 + self.address + 0x1e4c4)) = 1;
            }
            return 0;
        }
        Member(MonsterSlot, dmgId, uint32_t(n15 + 0x1e494)) = -1;
        currentUnit7 = self->currentUnit;
        n18 = currentUnit7 * 5;
        n19 = n18 * 80 + self.address;
        if (int(Member(MonsterSlot, timer08, uint32_t(n19 + 0x1e3d8))) > 0)
        {
            Member(MonsterSlot, tintR, uint32_t(n19 + 0x1e520)) = 0x43200000;
            currentUnit8 = self->currentUnit;
            n20 = currentUnit8 * 5;
            Member(MonsterSlot, tintG, uint32_t(n20 * 80 + self.address + 0x1e524)) = 0x43200000;
            currentUnit9 = self->currentUnit;
            n21 = currentUnit9 * 5;
            Member(MonsterSlot, tintB, uint32_t(n21 * 80 + self.address + 0x1e528)) = Float(160.0f).bits;
            currentUnit10 = self->currentUnit;
            n22 = currentUnit10 * 5;
            Member(MonsterSlot, tintOn, uint32_t(n22 * 80 + self.address + 0x1e530)) = 1;
            currentUnit11 = self->currentUnit;
            n23 = currentUnit11 * 5;
            n24 = n23 * 80 + self.address;
            Member(MonsterSlot, timer08, uint32_t(n24 + 0x1e3d8))--;
            currentUnit12 = self->currentUnit;
            n25 = currentUnit12 * 5;
            n26 = n25 * 80 + self.address;
            if (!Member(MonsterSlot, timer08, uint32_t(n26 + 0x1e3d8)))
                Member(MonsterSlot, half0F4, uint32_t(n26 + 0x1e4c4)) = 1;
        }
        currentUnit13 = self->currentUnit;
        n27 = currentUnit13 * 5;
        n28 = n27 * 80 + self.address;
        if (int(Member(MonsterSlot, timer14, uint32_t(n28 + 0x1e3e4))) > 0)
        {
            Member(MonsterSlot, tintR, uint32_t(n28 + 0x1e520)) = 0x41c80000;
            currentUnit14 = self->currentUnit;
            n29 = currentUnit14 * 5;
            Member(MonsterSlot, tintG, uint32_t(n29 * 80 + self.address + 0x1e524)) = 0x42160000;
            currentUnit15 = self->currentUnit;
            n30 = currentUnit15 * 5;
            Member(MonsterSlot, tintB, uint32_t(n30 * 80 + self.address + 0x1e528)) = Float(63.75f).bits;
            currentUnit16 = self->currentUnit;
            n31 = currentUnit16 * 5;
            Member(MonsterSlot, tintOn, uint32_t(n31 * 80 + self.address + 0x1e530)) = 1;
        }
        currentUnit17 = self->currentUnit;
        n32 = currentUnit17 * 5;
        n33 = n32 * 80 + self.address;
        if (int(Member(MonsterSlot, bin2, uint32_t(n33 + 0x1e3e0))) > 0)
        {
            Member(MonsterSlot, tintR, uint32_t(n33 + 0x1e520)) = 0x42ff0000;
            currentUnit18 = self->currentUnit;
            n34 = currentUnit18 * 5;
            Member(MonsterSlot, tintG, uint32_t(n34 * 80 + self.address + 0x1e524)) = 0x42a00000;
            currentUnit19 = self->currentUnit;
            n35 = currentUnit19 * 5;
            Member(MonsterSlot, tintB, uint32_t(n35 * 80 + self.address + 0x1e528)) = Float(15.0f).bits;
            currentUnit20 = self->currentUnit;
            n36 = currentUnit20 * 5;
            Member(MonsterSlot, tintOn, uint32_t(n36 * 80 + self.address + 0x1e530)) = 1;
            currentUnit21 = self->currentUnit;
            n37 = currentUnit21 * 5;
            n38 = n37 * 80 + self.address;
            Member(MonsterSlot, bin2, uint32_t(n38 + 0x1e3e0))--;
        }
        currentUnit22 = self->currentUnit;
        n39 = currentUnit22 * 5;
        n40 = n39 * 80 + self.address;
        if (int(Member(MonsterSlot, timer0C, uint32_t(n40 + 0x1e3dc))) > 0)
        {
            Member(MonsterSlot, tintR, uint32_t(n40 + 0x1e520)) = 0x423c0000;
            currentUnit23 = self->currentUnit;
            n41 = currentUnit23 * 5;
            Member(MonsterSlot, tintG, uint32_t(n41 * 80 + self.address + 0x1e524)) = 0x3f000000;
            currentUnit24 = self->currentUnit;
            n42 = currentUnit24 * 5;
            Member(MonsterSlot, tintB, uint32_t(n42 * 80 + self.address + 0x1e528)) = Float(63.75f).bits;
            currentUnit25 = self->currentUnit;
            n43 = currentUnit25 * 5;
            Member(MonsterSlot, tintOn, uint32_t(n43 * 80 + self.address + 0x1e530)) = 1;
            currentUnit26 = self->currentUnit;
            n44 = currentUnit26 * 5;
            n45 = n44 * 80 + self.address;
            Member(MonsterSlot, timer0C, uint32_t(n45 + 0x1e3dc))--;
            currentUnit27 = self->currentUnit;
            n46 = currentUnit27 * 5;
            n47 = n46 * 80 + self.address + 0x1e3dc;
            if (!Member(MonsterSlot, timer0C, uint32_t(n47)))
            {
                Member(MonsterSlot, timer0C, uint32_t(n47)) = 180;
                currentUnit28 = self->currentUnit;
                n48 = currentUnit28 * 5;
                n49 = n48 * 80 + self.address;
                f4 = asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(int(Member(MonsterSlot, maxLife, uint32_t(n49 + 0x1e3f0))));
                Member(MonsterSlot, life, uint32_t(n49 + 0x1e3f4)) -= fptosi(f4);
                n = 1;
                currentUnit29 = self->currentUnit;
                n50 = currentUnit29 * 5;
                n51 = n50 * 80 + self.address + 0x1e3f4;
                if (int(Member(MonsterSlot, life, uint32_t(n51))) <= 0)
                {
                    Member(MonsterSlot, life, uint32_t(n51)) = 0;
                    self->liveCount--;
                    n = 2;
                    CDngStatusData_AddKills(w.dunStatus);
                }
                monsterModel3 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel3->charas[0].vtable)->getPositionPtr, int(monsterModel3.address), int(frame + 0x1c0), Float(f4));
                *Pointer<uint32_t>(frame + 0x1c4) = (asFloat(*Pointer<uint32_t>(frame + 0x1c4)) + asFloat(Member(MonsterModel, charas[0].shopTalkScale, uint32_t(self->currentUnit * 13584 + self.address + 0x1fd84)))).bits;
                fptosi2 = fptosi(f4);
                HitValueEntry(w.dunHitValues, frame + 0x1c0, fptosi2, 0, 0);
            }
        }
        currentUnit30 = self->currentUnit;
        n52 = currentUnit30 * 5;
        n53 = n52 * 80 + self.address;
        if (int(Member(MonsterSlot, muteki, uint32_t(n53 + 0x1e468))) > 0)
            return n;
        Member(MonsterSlot, wordE4, uint32_t(n53 + 0x1e4b4)) = 0;
        n54 = 0;
        for (;;)
        {
            if (int(n54) >= 16)
                goto L1;
            loopTurned();
            currentUnit31 = self->currentUnit;
            n55 = currentUnit31 * 9;
            n56 = n55 * 144;
            n57 = n54 << 2;
            monstorUnit = Pointer<CMonstorUnit>(n57 + (n56 + self.address));
            if (monstorUnit->work[0].used[0])
            {
                n58 = 1;
                frameFrom = asFloat(monstorUnit->work[0].frameFrom[0]);
                if (0.0f != frameFrom)
                {
                    motionFrame2 = asFloat(Member(MonsterModel, charas[0].motionFrame, uint32_t(currentUnit31 * 13584 + self.address + 0x1ffc0)));
                    if (frameFrom >= motionFrame2 || asFloat(monstorUnit->work[0].frameTo[0]) < motionFrame2)
                        n58 = 0;
                }
                if (n58)
                {
                    n59 = n56 + self.address;
                    radius2 = asFloat(Pointer<CMonstorUnit>(n57 + n59)->work[0].radius[0]);
                    n60 = n54 << 4;
                    n61 = n59 + n60 + 0x55250;
                    dunCollision4 = w.dunCollision;
                    for (i2 = 0; turn(i2 < 96); i2++)
                    {
                        n62 = i2 << 2;
                        if (Pointer<CCollisionData>(n62 + dunCollision4)->used[0])
                        {
                            n63 = (n62 + i2) << 5;
                            collisionEntry = Pointer<CollisionEntry>(n63 + dunCollision4);
                            if (collisionEntry->targetMask & 2 && collisionEntry->hitTimer == collisionEntry->hitInterval)
                            {
                                distVector2 = DistVector2(n61, collisionEntry);
                                if (distVector2 <= radius2 + asFloat(Pointer<CollisionEntry>(n63 + dunCollision4)->radius))
                                    goto L2;
                            }
                        }
                    }
                    i2 = -1;
                L2:
                    n64 = 0;
                    if (i2 != -1)
                    {
                        dunCollision5 = w.dunCollision;
                        n65 = i2 * 160;
                        ownerUnit = Pointer<CollisionEntry>(n65 + dunCollision5)->ownerUnit;
                        currentUnit32 = self->currentUnit;
                        if (ownerUnit == currentUnit32)
                            n64 = 1;
                        if (ownerUnit != -1 && ownerUnit != currentUnit32)
                        {
                            f5 = 100.0f * Float(rand()) / 2.1474836e+09f;
                            if (Pointer<CollisionEntry>(dunCollision5 + n65)->attribute & 4096)
                            {
                                currentUnit33 = self->currentUnit;
                                n66 = currentUnit33 * 5;
                                n67 = n66 * 80 + self.address;
                                if (f5 < Float(int16_t(Member(MonsterSlot, statusChance, uint32_t(n67 + 0x1e4ae)))))
                                {
                                    n68 = n67 + 0x1e3e0;
                                    if (!Member(MonsterSlot, bin2, uint32_t(n68)))
                                    {
                                        Member(MonsterSlot, bin2, uint32_t(n68)) = 1800;
                                        currentUnit34 = self->currentUnit;
                                        n69 = currentUnit34 * 5;
                                        Member(MonsterSlot, timer0C, uint32_t(n69 * 80 + self.address + 0x1e3dc)) = 0;
                                        currentUnit35 = self->currentUnit;
                                        n70 = currentUnit35 * 5;
                                        Member(MonsterSlot, timer14, uint32_t(n70 * 80 + self.address + 0x1e3e4)) = 0;
                                        SndSePlay(111, -1, 0);
                                    }
                                }
                            }
                            n64 = 1;
                        }
                    }
                    if (i2 != -1 && !n64)
                    {
                        for (i3 = 0; turn(i3 < 3); i3++)
                        {
                            currentUnit36 = self->currentUnit;
                            n71 = (currentUnit36 << 5) + self.address;
                            if (Element(MonsterGuard, used, uint32_t((i3 << 1) + n71 + 0x60550)))
                            {
                                n72 = currentUnit36 * 13584 + self.address;
                                motionFrame3 = asFloat(Member(MonsterModel, charas[0].motionFrame, uint32_t(n72 + 0x1ffc0)));
                                n73 = (i3 << 2) + n71;
                                if (asFloat(Element(MonsterGuard, frameFrom, uint32_t(n73 + 0x60558))) <= motionFrame3 && asFloat(Element(MonsterGuard, frameTo, uint32_t(n73 + 0x60564))) >= motionFrame3)
                                {
                                    n74 = i2 * 160;
                                    collisionEntry2 = Pointer<CollisionEntry>(w.dunCollision + n74);
                                    if (collisionEntry2->kickBackKind == 2)
                                    {
                                        monsterModel4 = Pointer<MonsterModel>(n72 + 0x1fcd0);
                                        callAt<void>(Pointer<CCharacterVtbl>(monsterModel4->charas[0].vtable)->getPositionPtr, int(monsterModel4.address), int(frame + 0x1d0), i3);
                                        sceVu0CopyVector(frame + 0x1e0, collisionEntry2.address + 128);
                                        Member(FVector, y, frame + 0x1d4) = 0;
                                        Member(FVector, y, frame + 0x1e4) = 0;
                                        currentUnit37 = self->currentUnit;
                                        n75 = currentUnit37 * 5;
                                        sceVu0SubVector(self.address + n75 * 80 + 0x1e540, frame + 0x1d0, frame + 0x1e0);
                                        currentUnit38 = self->currentUnit;
                                        n76 = currentUnit38 * 5;
                                        n77 = self.address + n76 * 80 + 0x1e540;
                                        sceVu0Normalize(n77, n77);
                                        currentUnit39 = self->currentUnit;
                                        n78 = currentUnit39 * 5;
                                        n79 = n78 * 80 + self.address;
                                        Member(MonsterSlot, push, uint32_t(n79 + 0x1e550)) = (1.5f * asFloat(collisionEntry2->word90) * asFloat(Member(MonsterSlot, pushScale, uint32_t(n79 + 0x1e558)))).bits;
                                        currentUnit40 = self->currentUnit;
                                        n80 = currentUnit40 * 5;
                                        n81 = n80 * 80 + self.address;
                                        Member(MonsterSlot, pushDecel, uint32_t(n81 + 0x1e554)) = (1.5f * asFloat(collisionEntry2->word94) * asFloat(Member(MonsterSlot, pushScale, uint32_t(n81 + 0x1e558)))).bits;
                                    }
                                    collisionEntry3 = Pointer<CollisionEntry>(n74 + w.dunCollision);
                                    tagKind = collisionEntry3->tagKind;
                                    if (!collisionEntry3->tagId && (!tagKind || tagKind == 2 || tagKind == 4))
                                    {
                                        currentUnit41 = self->currentUnit;
                                        n82 = currentUnit41 * 5;
                                        SwordDmgCheck1.from(0x1dae9c, n74)(asFloat(*Pointer<uint32_t>(0x2a1870)), int16_t(Member(MonsterSlot, half092, uint32_t(n82 * 80 + self.address + 0x1e462))));
                                    }
                                    Pointer<FVector>(frame + 0x1f0)->x = 0;
                                    Member(FVector, y, frame + 0x1f4) = Float(2.5f).bits;
                                    Member(FVector, z, frame + 0x1f8) = 0;
                                    Member(FVector, w, frame + 0x1fc) = Float(1.0f).bits;
                                    currentUnit42 = self->currentUnit;
                                    monDmgKind = w.monDmgKind;
                                    n83 = monDmgKind * 17;
                                    n84 = currentUnit42 * 9;
                                    n85 = currentUnit42 * 5;
                                    CHitMark_Set(n83 * 96 + 0x1ebe140, self.address + n84 * 144 + n60 + 0x55250, frame + 0x1f0, 2, asFloat(*Pointer<uint32_t>(0x2a1bcc)), asFloat(*Pointer<uint32_t>(0x2a1d74)), asFloat(*Pointer<uint32_t>(0x2a1d3c)), asFloat(*Pointer<uint32_t>(0x2a1d78)), 32, asFloat(Member(MonsterSlot, groundY, uint32_t(n85 * 80 + self.address + 0x1e48c))));
                                    currentUnit43 = self->currentUnit;
                                    n86 = currentUnit43 * 9;
                                    hitPointMark = Pointer<CHitPointMark>((w.monDmgKind << 5) + 0x1ec4740);
                                    sceVu0CopyVector(hitPointMark.address, self.address + n86 * 144 + n60 + 0x55250);
                                    hitPointMark->shown = 1;
                                    hitPointMark->blink = 0;
                                    hitPointMark->timer = 16;
                                    SndSePlay(162, -1, 0);
                                    n64 = 1;
                                    i3 = 3;
                                }
                            }
                        }
                    }
                    i4 = -1;
                    if (i2 != -1 && !n64)
                        break;
                }
            }
            n54++;
        }
        n87 = i2 * 160;
        n88 = w.dunCollision + n87;
        currentUnit44 = self->currentUnit;
        n89 = currentUnit44 * 9;
        Member(MonsterUnitWork, word500, uint32_t(n89 * 144 + self.address + 0x55750)) = n54;
        collisionEntry4 = Pointer<CollisionEntry>(n87 + w.dunCollision);
        tagId = collisionEntry4->tagId;
        tagKind2 = collisionEntry4->tagKind;
        if (tagKind2 != -1)
            i4 = tagKind2 * 10;
        if (tagId != -1)
            i4 += tagId;
        currentUnit45 = self->currentUnit;
        n90 = currentUnit45 * 5;
        Member(MonsterSlot, dmgId, uint32_t(n90 * 80 + self.address + 0x1e494)) = i4;
        currentUnit46 = self->currentUnit;
        n91 = currentUnit46 * 9;
        Member(MonsterUnitWork, hitStatus, uint32_t(n91 * 144 + self.address + 0x55754)) = Pointer<CollisionEntry>(n87 + w.dunCollision)->word6C;
        attribute = Pointer<CollisionEntry>(n87 + w.dunCollision)->attribute;
        printf(int(0x29cf68), attribute);
        n92 = attribute;
        if (n92 != 16)
        {
            if (n92 != 8)
            {
                if (n92 != 4)
                {
                    if (n92 != 2)
                    {
                        if (n92 != 1)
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
        currentUnit47 = self->currentUnit;
        n93 = currentUnit47 * 5;
        Member(MonsterSlot, wordC8, uint32_t(n93 * 80 + self.address + 0x1e498)) = weaponHave.address;
        currentUnit48 = self->currentUnit;
        n94 = currentUnit48 * 5;
        if (int16_t(Member(MonsterSlot, stealItem, uint32_t(n94 * 80 + self.address + 0x1e4a8))) != -1)
        {
            n95 = currentUnit48 * 9;
            if (Member(MonsterUnitWork, hitStatus, uint32_t(n95 * 144 + self.address + 0x55754)) & 128)
            {
                f6 = 100.0f * Float(rand()) / 2.1474836e+09f;
                if (fptosi(f6) < 10)
                {
                    currentUnit49 = self->currentUnit;
                    n96 = currentUnit49 * 5;
                    if (!CDngStatusData_CheckItemGet(w.dunStatus, int16_t(Member(MonsterSlot, stealItem, uint32_t(n96 * 80 + self.address + 0x1e4a8)))))
                    {
                        monsterModel5 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
                        callAt<void>(Pointer<CCharacterVtbl>(monsterModel5->charas[0].vtable)->getPositionPtr, int(monsterModel5.address), int(frame + 0x200), Float(f6));
                        *Pointer<uint32_t>(frame + 0x204) = (asFloat(*Pointer<uint32_t>(frame + 0x204)) + 12.0f).bits;
                        currentUnit50 = self->currentUnit;
                        n97 = currentUnit50 * 5;
                        CStealItem_Set(0x1ea8300, frame + 0x200, int16_t(Member(MonsterSlot, stealItem, uint32_t(n97 * 80 + self.address + 0x1e4a8))));
                        currentUnit51 = self->currentUnit;
                        n98 = currentUnit51 * 5;
                        Member(MonsterSlot, stealItem, uint32_t(n98 * 80 + self.address + 0x1e4a8)) = 65535;
                    }
                }
            }
        }
        tagKind3 = Pointer<CollisionEntry>(n87 + w.dunCollision)->tagKind;
        if (!tagKind3 || tagKind3 == 2 || tagKind3 == 4)
        {
            currentUnit52 = self->currentUnit;
            n99 = currentUnit52 * 5;
            SwordDmgCheck1.from(0x1db390, n87)(1.0f, int16_t(Member(MonsterSlot, half092, uint32_t(n99 * 80 + self.address + 0x1e462))));
        }
        n = 1;
        n100 = 0;
        dunNumber = w.dunNumber;
        if (!dunNumber && int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) == 14)
            n100 = 1;
        if (dunNumber == 5 && int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) == 24)
            n100 = 1;
        if (!n100)
        {
            if (tagKind2 == 5 && Pointer<CollisionEntry>(n87 + w.dunCollision)->tagId == 6)
                n = 0;
            if (tagKind2 == 1)
                n = 0;
        }
        collisionEntry5 = Pointer<CollisionEntry>(w.dunCollision + n87);
        if (collisionEntry5->kickBackKind == 2)
        {
            monsterModel6 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
            callAt<void>(Pointer<CCharacterVtbl>(monsterModel6->charas[0].vtable)->getPositionPtr, int(monsterModel6.address), int(frame + 0x210));
            sceVu0CopyVector(frame + 0x220, collisionEntry5.address + 128);
            Member(FVector, y, frame + 0x214) = 0;
            Member(FVector, y, frame + 0x224) = 0;
            currentUnit53 = self->currentUnit;
            n101 = currentUnit53 * 5;
            sceVu0SubVector(self.address + n101 * 80 + 0x1e540, frame + 0x210, frame + 0x220);
            currentUnit54 = self->currentUnit;
            n102 = currentUnit54 * 5;
            n103 = self.address + n102 * 80 + 0x1e540;
            sceVu0Normalize(n103, n103);
            currentUnit55 = self->currentUnit;
            n104 = currentUnit55 * 5;
            n105 = n104 * 80 + self.address;
            Member(MonsterSlot, push, uint32_t(n105 + 0x1e550)) = (asFloat(collisionEntry5->word90) * asFloat(Member(MonsterSlot, pushScale, uint32_t(n105 + 0x1e558)))).bits;
            currentUnit56 = self->currentUnit;
            n106 = currentUnit56 * 5;
            n107 = n106 * 80 + self.address;
            Member(MonsterSlot, pushDecel, uint32_t(n107 + 0x1e554)) = (asFloat(collisionEntry5->word94) * asFloat(Member(MonsterSlot, pushScale, uint32_t(n107 + 0x1e558)))).bits;
        }
        Pointer<FVector>(frame + 0x230)->x = 0;
        Member(FVector, y, frame + 0x234) = *Pointer<uint32_t>(0x2a18e4);
        Member(FVector, z, frame + 0x238) = 0;
        Member(FVector, w, frame + 0x23c) = Float(1.0f).bits;
        currentUnit57 = self->currentUnit;
        monDmgKind2 = w.monDmgKind;
        n108 = monDmgKind2 * 17;
        n109 = currentUnit57 * 9;
        n110 = currentUnit57 * 5;
        CHitMark_Set(n108 * 96 + 0x1ebe140, self.address + n109 * 144 + n60 + 0x55250, frame + 0x230, 0, 0.5f, asFloat(*Pointer<uint32_t>(0x2a1c04)), asFloat(*Pointer<uint32_t>(0x2a1d3c)), 1.0f, 32, asFloat(Member(MonsterSlot, groundY, uint32_t(n110 * 80 + self.address + 0x1e48c))));
        currentUnit58 = self->currentUnit;
        n111 = currentUnit58 * 9;
        n112 = (w.monDmgKind << 5) + 0x1ec4740;
        sceVu0CopyVector(n112, self.address + n111 * 144 + n60 + 0x55250);
        hitPointMark2 = Pointer<CHitPointMark>(n112);
        hitPointMark2->shown = 1;
        hitPointMark2->blink = 0;
        hitPointMark2->timer = 16;
        monDmgKind3 = w.monDmgKind;
        if (monDmgKind3 == 15)
            w.monDmgKind = 0;
        else
            w.monDmgKind = monDmgKind3 + 1;
        if (int(weaponHave.address) < 5)
        {
            dunStatus = w.dunStatus;
            weaponSlots = int8_t(Pointer<CDngStatusData>(tagKind2 + dunStatus)->weaponSlots[0]);
            n113 = dunStatus + tagKind2 * 2728 + weaponSlots * 248;
            f7 = Float(int8_t(Pointer<WeaponHave>(int8_t(Member(WeaponHave, element, uint32_t(n113 + 17698))))->elementValues[n113 + 17676]));
            if (!w.monDmgStaticSet)
            {
                w.monDmgStatic = 0;
                w.monDmgStaticSet = 1;
            }
            currentUnit59 = self->currentUnit;
            n114 = currentUnit59 * 9;
            n115 = self.address + n114 * 144 + n60 + 0x55250;
            monDmgStatic = w.monDmgStatic;
            n116 = currentUnit59 * 5;
            CWeaponElement_Set(monDmgStatic * 1984 + 0x1e59480, n115, n115, f7, weaponHave.address, asFloat(Member(MonsterSlot, radius, uint32_t(n116 * 80 + self.address + 0x1e414))));
            monDmgStatic2 = w.monDmgStatic;
            if (monDmgStatic2 >= 3)
                w.monDmgStatic = 0;
            else
                w.monDmgStatic = monDmgStatic2 + 1;
        }
        f8 = 100.0f * Float(rand()) / 2.1474836e+09f;
        currentUnit60 = self->currentUnit;
        n117 = currentUnit60 * 9;
        if (Member(MonsterUnitWork, hitStatus, uint32_t(n117 * 144 + self.address + 0x55754)) & 32)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 10.0f)
            {
                currentUnit61 = self->currentUnit;
                n118 = currentUnit61 * 5;
                n119 = n118 * 80 + self.address;
                if (f8 < Float(int16_t(Member(MonsterSlot, statusChance, uint32_t(n119 + 0x1e4ae)))))
                {
                    Member(MonsterSlot, timer0C, uint32_t(n119 + 0x1e3dc)) = 180;
                    currentUnit62 = self->currentUnit;
                    n120 = currentUnit62 * 5;
                    Member(MonsterSlot, timer14, uint32_t(n120 * 80 + self.address + 0x1e3e4)) = 0;
                    goto L3;
                }
            }
            if (tagKind2 == -1)
                n2 = 1;
        }
    L3:
        currentUnit63 = self->currentUnit;
        n121 = currentUnit63 * 9;
        if (Member(MonsterUnitWork, hitStatus, uint32_t(n121 * 144 + self.address + 0x55754)) & 64)
        {
            if (100.0f * Float(rand()) / 2.1474836e+09f <= 4.0f)
            {
                currentUnit64 = self->currentUnit;
                n122 = currentUnit64 * 5;
                n123 = n122 * 80 + self.address;
                if (f8 < Float(int16_t(Member(MonsterSlot, statusChance, uint32_t(n123 + 0x1e4ae)))))
                {
                    n124 = n123 + 0x1e3d8;
                    if (int(Member(MonsterSlot, timer08, uint32_t(n124))) > 0)
                    {
                        Member(MonsterSlot, timer08, uint32_t(n124)) = 0;
                        goto L4;
                    }
                    Member(MonsterSlot, timer08, uint32_t(n124)) = 300;
                    currentUnit65 = self->currentUnit;
                    n125 = currentUnit65 * 5;
                    Member(MonsterSlot, timer0C, uint32_t(n125 * 80 + self.address + 0x1e3dc)) = 0;
                    currentUnit66 = self->currentUnit;
                    n126 = currentUnit66 * 5;
                    Member(MonsterSlot, timer14, uint32_t(n126 * 80 + self.address + 0x1e3e4)) = 0;
                    currentUnit67 = self->currentUnit;
                    n127 = currentUnit67 * 5;
                    Member(MonsterSlot, bin2, uint32_t(n127 * 80 + self.address + 0x1e3e0)) = 0;
                    currentUnit68 = self->currentUnit;
                    n128 = currentUnit68 * 5;
                    Member(MonsterSlot, move, uint32_t(n128 * 80 + self.address + 0x1e450)) = 0;
                    goto L4;
                }
            }
            if (tagKind2 == -1)
                n2 = 1;
        }
    L4:
        currentUnit69 = self->currentUnit;
        n129 = currentUnit69 * 5;
        n130 = n129 * 80;
        statusChance = int16_t(Member(MonsterSlot, statusChance, uint32_t(n130 + self.address + 0x1e4ae)));
        if (!statusChance)
            f9 = 100.0f;
        else
            f9 = 0.0f;
        if (Pointer<CollisionEntry>(n88)->attribute & 512)
        {
            if (f9 < Float(statusChance))
            {
                n131 = n130 + self.address;
                if (!Member(MonsterSlot, timer08, uint32_t(n131 + 0x1e3d8)) && !Member(MonsterSlot, bin2, uint32_t(n131 + 0x1e3e0)))
                {
                    Member(MonsterSlot, timer0C, uint32_t(n131 + 0x1e3dc)) = 180;
                    currentUnit70 = self->currentUnit;
                    n132 = currentUnit70 * 5;
                    Member(MonsterSlot, timer14, uint32_t(n132 * 80 + self.address + 0x1e3e4)) = 0;
                }
            }
            else if (tagKind2 == -1)
                n2 = 1;
        }
        if (Pointer<CollisionEntry>(n88)->attribute & 256)
        {
            currentUnit71 = self->currentUnit;
            n133 = currentUnit71 * 5;
            n134 = n133 * 80 + self.address;
            if (f9 < Float(int16_t(Member(MonsterSlot, statusChance, uint32_t(n134 + 0x1e4ae)))))
            {
                n135 = n134 + 0x1e3d8;
                if (int(Member(MonsterSlot, timer08, uint32_t(n135))) <= 0)
                {
                    Member(MonsterSlot, timer08, uint32_t(n135)) = 300;
                    currentUnit72 = self->currentUnit;
                    n136 = currentUnit72 * 5;
                    Member(MonsterSlot, timer0C, uint32_t(n136 * 80 + self.address + 0x1e3dc)) = 0;
                    currentUnit73 = self->currentUnit;
                    n137 = currentUnit73 * 5;
                    Member(MonsterSlot, timer14, uint32_t(n137 * 80 + self.address + 0x1e3e4)) = 0;
                    currentUnit74 = self->currentUnit;
                    n138 = currentUnit74 * 5;
                    Member(MonsterSlot, bin2, uint32_t(n138 * 80 + self.address + 0x1e3e0)) = 0;
                    currentUnit75 = self->currentUnit;
                    n139 = currentUnit75 * 5;
                    Member(MonsterSlot, move, uint32_t(n139 * 80 + self.address + 0x1e450)) = 0;
                }
                else
                    Member(MonsterSlot, timer08, uint32_t(n135)) = 0;
            }
            else if (tagKind2 == -1)
                n2 = 1;
        }
        if (Pointer<CollisionEntry>(n88)->attribute & 2048)
        {
            currentUnit76 = self->currentUnit;
            n140 = currentUnit76 * 5;
            n141 = n140 * 80 + self.address;
            if (f9 < Float(int16_t(Member(MonsterSlot, statusChance, uint32_t(n141 + 0x1e4ae)))))
            {
                if (!Member(MonsterSlot, timer08, uint32_t(n141 + 0x1e3d8)) && !Member(MonsterSlot, timer0C, uint32_t(n141 + 0x1e3dc)) && !Member(MonsterSlot, bin2, uint32_t(n141 + 0x1e3e0)))
                    Member(MonsterSlot, timer14, uint32_t(n141 + 0x1e3e4)) = 180;
            }
            else if (tagKind2 == -1)
                n2 = 1;
        }
        f10 = Float(int(collisionEntry5->word34));
        if (tagKind2 == 1 || tagKind2 == 3 || tagKind2 == 5)
        {
            sceVu0CopyVector(frame + 0x240, 0x1ea1d30);
            distVector22 = DistVector2(frame + 0x240, collisionEntry5);
            if (distVector22 <= 20.0f)
            {
                f10 *= 1.5f;
                printf(int(0x29cf78), 0);
            }
            if (distVector22 >= 50.0f)
            {
                f11 = (100.0f - (distVector22 - 50.0f)) / 100.0f;
                if (f11 < 0.5f)
                    f11 = 0.5f;
                f10 *= f11;
                printf(int(0x29cf78), int(fptodp(f11)));
            }
        }
        currentUnit77 = self->currentUnit;
        n142 = currentUnit77;
        n143 = n142 * 5;
        n144 = n143 * 80;
        f12 = Float(int16_t(Member(MonsterSlot, half090, uint32_t(n144 + self.address + 124000))));
        if (tagKind2 == 3)
            f12 /= 2.0f;
        f13 = f10 - f12;
        if (f13 <= 0.0f)
            f13 = 1.0f;
        if (attribute)
        {
            f14 = f13;
            f15 = 0.0f;
            if (tagKind2 != -1)
            {
                dunStatus2 = w.dunStatus;
                weaponSlots2 = int8_t(Pointer<CDngStatusData>(tagKind2 + dunStatus2)->weaponSlots[0]);
                n145 = dunStatus2 + tagKind2 * 2728 + weaponSlots2 * 248;
                f15 = f13 * (asFloat(*Pointer<uint32_t>(0x2a1d74)) * Float(int16_t(Member(WeaponHave, magic, uint32_t(n145 + 17686)))) + asFloat(*Pointer<uint32_t>(0x2a1d84)) * Float(int8_t(weaponHave->elementValues[n145 + 17676])));
            }
            f13 = (f13 + f15) * (asFloat(*Pointer<uint32_t>(0x2a1c04)) * Float(int16_t(Pointer<CMonstorUnit>(n144 + self.address)->slots[0].halves02A[weaponHave.address])));
            if (f13 <= 0.0f && f14 > 0.0f)
                n2 = 1;
        }
        word64 = collisionEntry5->word64;
        if (word64)
            f13 += f13 * (asFloat(*Pointer<uint32_t>(0x2a1b78)) * Float(int8_t(*Pointer<uint8_t>(word64 + int16_t(Member(MonsterSlot, half028, uint32_t(n144 + self.address + 0x1e3f8)))))));
        if (tagKind2 != -1)
        {
            f16 = f13;
            n146 = currentUnit77;
            n147 = n146 * 9;
            n148 = n54;
            f13 = f13 / 100.0f * Float(int(self->work[0].charRate[n147 * 36 + (n148 * 6 + tagKind2)]));
            if (f13 <= 0.0f)
                f13 = 0.0f;
            if (f13 <= 0.0f && f16 > 0.0f)
                n2 = 1;
        }
        word68 = Pointer<CollisionEntry>(n87 + w.dunCollision)->word68;
        if (word68 != -1 && int16_t(Member(MonsterSlot, half028, uint32_t(n144 + self.address + 0x1e3f8))) != word68)
        {
            f13 = 0.0f;
            n2 = 1;
        }
        if (int(Member(MonsterSlot, bin2, uint32_t(n144 + self.address + 0x1e3e0))) > 0)
            f13 /= 2.0f;
        if (tagKind2 == -1)
            f13 *= asFloat(*Pointer<uint32_t>(0x2a1c04)) * Float(int16_t(Member(MonsterSlot, half0DC, uint32_t(n144 + self.address + 0x1e4ac))));
        if (f13 <= 0.0f)
            f13 = 0.0f;
        fptosi3 = fptosi(f13);
        i5 = fptosi3;
        if (f13 - Float(fptosi3) > 0.0f)
            i5++;
        n149 = currentUnit77;
        n150 = n149 * 9;
        if (Member(MonsterUnitWork, hitStatus, uint32_t(n150 * 144 + self.address + 0x55754)) & 1024 && f13 >= 100.0f)
        {
            dunStatus3 = w.dunStatus;
            if (int16_t(*Pointer<uint16_t>((tagKind2 << 1) + dunStatus3 + 18)) > 0)
            {
                f17 = asFloat(*Pointer<uint32_t>(0x2a1c04)) * f13;
                fptosi(f17);
                CUserStatus_AddNowLife(dunStatus3, tagKind2, int16_t(fptosi(f17)), 255.0f);
            }
        }
        currentUnit78 = self->currentUnit;
        n151 = currentUnit78 * 9;
        if (Member(MonsterUnitWork, hitStatus, uint32_t(n151 * 144 + self.address + 0x55754)) & 4096)
        {
            n152 = currentUnit78 * 5;
            if (int16_t(Member(MonsterSlot, half040, uint32_t(n152 * 80 + self.address + 0x1e410))) != 2 && 100.0f * Float(rand()) / 2.1474836e+09f < 1.0f)
            {
                currentUnit79 = self->currentUnit;
                n153 = currentUnit79 * 5;
                i5 = Member(MonsterSlot, life, uint32_t(n153 * 80 + self.address + 0x1e3f4));
            }
        }
        if (i5 > 0 && (!tagKind2 || tagKind2 == 2 || tagKind2 == 4) && int(weaponHave.address) >= 0 && int(weaponHave.address) < 5)
            SndSePlay(weaponHave.address + 101, -1, 0);
        btActStatus().wordA8 = tagKind2;
        currentUnit80 = self->currentUnit;
        n154 = currentUnit80 * 5;
        n155 = n154 * 80 + self.address;
        life = Member(MonsterSlot, life, uint32_t(n155 + 0x1e3f4));
        n156 = portSite(0x1dc3f4, {{2, uint32_t(life)}, {20, uint32_t(i5)}}, 20);
        Member(MonsterSlot, life, uint32_t(n155 + 0x1e3f4)) = life - n156;
        currentUnit81 = self->currentUnit;
        n157 = currentUnit81 * 5;
        n158 = n157 * 80 + self.address;
        if (int(Member(MonsterSlot, life, uint32_t(n158 + 0x1e3f4))) <= 0)
        {
            Member(MonsterSlot, killedBy, uint32_t(n158 + 0x1e3d4)) = tagKind2;
            currentUnit82 = self->currentUnit;
            n159 = currentUnit82 * 5;
            Member(MonsterSlot, life, uint32_t(n159 * 80 + self.address + 0x1e3f4)) = 0;
            self->liveCount--;
            n = 2;
            CDngStatusData_AddKills.from(0x1dc484, self.address, tagKind2)(w.dunStatus);
            currentUnit83 = self->currentUnit;
            n160 = currentUnit83 * 5;
            n161 = n160 * 80 + self.address;
            if (int16_t(Member(MonsterSlot, half0F6, uint32_t(n161 + 0x1e4c6))) != -1)
                Member(MonsterSlot, half0F8, uint32_t(n161 + 0x1e4c8)) = 1;
        }
        if (!n2)
        {
            currentUnit84 = self->currentUnit;
            n162 = currentUnit84 * 5;
            Member(MonsterSlot, flashR, uint32_t(n162 * 80 + self.address + 0x1e500)) = Float(255.0f).bits;
            currentUnit85 = self->currentUnit;
            n163 = currentUnit85 * 5;
            Member(MonsterSlot, flashG, uint32_t(n163 * 80 + self.address + 0x1e504)) = 0;
            currentUnit86 = self->currentUnit;
            n164 = currentUnit86 * 5;
            Member(MonsterSlot, flashB, uint32_t(n164 * 80 + self.address + 0x1e508)) = 0;
            currentUnit87 = self->currentUnit;
            n165 = currentUnit87 * 5;
            Member(MonsterSlot, pallet, uint32_t(n165 * 80 + self.address + 0x1e534)) = 1;
            currentUnit88 = self->currentUnit;
            n166 = currentUnit88 * 5;
            Member(MonsterSlot, pulseStep, uint32_t(n166 * 80 + self.address + 0x1e538)) = *Pointer<uint32_t>(0x2a1d88);
            currentUnit89 = self->currentUnit;
            n167 = currentUnit89 * 5;
            Member(MonsterSlot, pulse, uint32_t(n167 * 80 + self.address + 0x1e53c)) = 0;
            currentUnit90 = self->currentUnit;
            n168 = currentUnit90 * 9;
            HitValueEntry(w.dunHitValues, self.address + n168 * 144 + n60 + 0x55250, n156, 0, 0);
            SndSePlay(160, -1, 0);
        }
        else
        {
            currentUnit91 = self->currentUnit;
            n169 = currentUnit91 * 9;
            HitValueEntry(w.dunHitValues, self.address + n169 * 144 + n60 + 0x55250, 0, -1, 0);
            currentUnit92 = self->currentUnit;
            n170 = currentUnit92 * 5;
            Member(MonsterSlot, flashR, uint32_t(n170 * 80 + self.address + 0x1e500)) = Float(255.0f).bits;
            currentUnit93 = self->currentUnit;
            n171 = currentUnit93 * 5;
            Member(MonsterSlot, flashG, uint32_t(n171 * 80 + self.address + 0x1e504)) = Float(255.0f).bits;
            currentUnit94 = self->currentUnit;
            n172 = currentUnit94 * 5;
            Member(MonsterSlot, flashB, uint32_t(n172 * 80 + self.address + 0x1e508)) = Float(255.0f).bits;
            currentUnit95 = self->currentUnit;
            n173 = currentUnit95 * 5;
            Member(MonsterSlot, pallet, uint32_t(n173 * 80 + self.address + 0x1e534)) = 1;
            currentUnit96 = self->currentUnit;
            n174 = currentUnit96 * 5;
            Member(MonsterSlot, pulseStep, uint32_t(n174 * 80 + self.address + 0x1e538)) = *Pointer<uint32_t>(0x2a1d88);
            currentUnit97 = self->currentUnit;
            n175 = currentUnit97 * 5;
            Member(MonsterSlot, pulse, uint32_t(n175 * 80 + self.address + 0x1e53c)) = 0;
            SndSePlay(159, -1, 0);
        }
        dunCollision6 = Pointer<CCollisionData>(w.dunCollision);
        if (Pointer<CollisionEntry>(n87 + dunCollision6.address)->targetMask != 3)
            dunCollision6->used[i2] = 0;
        if (n == 2)
            return 2;
    L1:
        return n;
    }

    // int CRandomItem::CheckPosition(): whether a random item's place is free.
    DC_FUNCTION(0x1d6fa0, "CheckPosition__11CRandomItemFv", int, CRandomItem_CheckPosition, (int self))
    {
        Frame<0xd0> frame;
        World &w = world();
        int i, i2, n, n3, n4, n5, n6, n7, n8, itemNos;
        int itemGet, n10, n11;
        Pointer<CRandomItem> randomItem, randomItem2, randomItem3;
        uint32_t n2, n9;
        Float distVector2;
        i = 0;
        sceVu0CopyVector(frame + 0xc0, 0x1ea1d30);
        i2 = 0;
        for (;;)
        {
            if (i2 >= 32)
                return i;
            loopTurned();
            n = i2 << 2;
            randomItem = Pointer<CRandomItem>(n + self);
            n2 = randomItem.address + 656;
            if (randomItem->kinds[0] != 0xffffffff)
            {
                n3 = randomItem.address + 912;
                if (randomItem->states[0] == 1)
                {
                    n4 = i2 << 4;
                    n5 = self + n4 + 16;
                    distVector2 = DistVector2(n5, frame + 0xc0);
                    randomItem2 = Pointer<CRandomItem>(n + self);
                    n6 = randomItem2.address + 528;
                    randomItem2->dists[0] = distVector2.bits;
                    n7 = randomItem2.address + 1300;
                    if (int(randomItem2->getErrors[0]) > 0 && asFloat(Element(CRandomItem, dists, uint32_t(n6))) >= 8.5f)
                        Element(CRandomItem, getErrors, uint32_t(n7)) = 0;
                    if (!Element(CRandomItem, getErrors, uint32_t(n7)) && asFloat(Element(CRandomItem, dists, uint32_t(n6))) <= 5.0f)
                    {
                        randomItem3 = Pointer<CRandomItem>(n + self);
                        n8 = randomItem3.address + 784;
                        if (randomItem3->amounts[0] == 0xffffffff)
                        {
                            n9 = randomItem3.address + 1428;
                            itemNos = randomItem3->itemNos[0];
                            if (itemNos != -1)
                            {
                                itemGet = CDngStatusData_CheckItemGet(w.dunStatus, itemNos);
                                if (itemGet)
                                {
                                    Element(CRandomItem, getErrors, uint32_t(n7)) = itemGet;
                                    goto L1;
                                }
                                Pointer<CRandomItem>(n + self)->pendingItems[0] = *Pointer<uint32_t>(n9);
                                *Pointer<uint32_t>(n2) = -1;
                                goto L1;
                            }
                        }
                        Element(CRandomItem, states, uint32_t(n3)) = 2;
                        if (Pointer<CRandomItem>(n + self)->itemNos[0] == 0xffffffff)
                            SndSePlay(223, -1, 0);
                        i += int(Element(CRandomItem, amounts, uint32_t(n8)));
                        n10 = n4 + self;
                        n11 = n10 + 20;
                        Member(FVector, y, uint32_t(n10 + 20)) = (asFloat(Member(FVector, y, uint32_t(n10 + 20))) + 5.0f).bits;
                        HitValueEntry(w.dunHitValues, n5, i, 1, 0);
                        Member(FVector, y, uint32_t(n11)) = (asFloat(Member(FVector, y, uint32_t(n11))) - 5.0f).bits;
                    }
                }
            }
        L1:
            i2++;
        }
    }

    // void CMonstorUnit::CheckViewLevel(): the monsters' view levels by their distance.
    DC_FUNCTION(0x1d99a0, "CheckViewLevel__12CMonstorUnitFv", void, CMonstorUnit_CheckViewLevel, (int self))
    {
        Frame<0x100> frame;
        World &w = world();
        sceVu0CopyVector(frame + 0x60, 0x1ea1d30);
        int i = 0;
        for (int i2 = 0; turn(i2 < 16); i2++)
            Pointer<CheckViewLevelFrame>(frame + 0)->inView[i2] = -1;
        for (int i3 = 0; turn(i3 < 16); i3++)
        {
            int n = i3 << 2;
            Pointer<CheckViewLevelFrame>(n + (frame + 0))->levels[0] = -1;
            int n2 = n + i3;
            int n3 = n2 * 80;
            int n4 = n3 + self;
            Member(MonsterSlot, woken, uint32_t(n4 + 0x1e4b8)) = 0;
            Pointer<MonsterSlot> monsterSlot(n4 + 0x1e3d0);
            if (monsterSlot->state != 0xffffffff && Member(MonsterSlot, mimicState, uint32_t(n4 + 0x1e4a4)))
            {
                Pointer<MonsterModel> monsterModel(self + i3 * 13584 + 0x1fcd0);
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x70));
                *Pointer<uint32_t>(frame + 0x7c) = 0x3f800000;
                Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
                Float distVector2 = DistVector2(frame + 0x60, frame + 0x70);
                int n5 = n3 + self;
                Member(MonsterSlot, viewDistance, uint32_t(n5 + 0x1e3e8)) = distVector2.bits;
                if (monsterSlot->state == 1 && distVector2 < asFloat(Member(MonsterSlot, clipLevel, uint32_t(n5 + 0x1e474))))
                    monsterSlot->state = 2;
                if (monsterSlot->state == 2 && distVector2 > 10.0f + asFloat(Member(MonsterSlot, clipLevel, uint32_t(n3 + self + 0x1e474))))
                    monsterSlot->state = 1;
                if (int(Member(MonsterSlot, life, uint32_t(n3 + self + 0x1e3f4))) <= 0)
                    monsterSlot->state = 2;
                if (monsterSlot->state == 2)
                {
                    Pointer<CheckViewLevelFrame>(frame + 0)->inView[i] = i3;
                    i++;
                }
            }
        }
        int i4 = 0;
        if (i < 5)
            return;
        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) + 1 == *Pointer<uint32_t>((w.dunNumber << 2) + 0x27eb50))
            return;
        int inView;
        int n7;
        Float viewDistance;
        for (int i5 = 0; turn(i5 < i); i5++)
        {
            int n6 = -1;
            Float f = 3200.0f;
            for (int i6 = 0; turn(i6 < i); i6++)
            {
                inView = Pointer<CheckViewLevelFrame>(frame + 0)->inView[i6];
                if (inView != -1)
                {
                    n7 = inView * 5;
                    viewDistance = asFloat(Member(MonsterSlot, viewDistance, uint32_t(n7 * 80 + self + 0x1e3e8)));
                    if (f > viewDistance)
                    {
                        f = viewDistance;
                        n6 = i6;
                    }
                }
            }
            if (n6 != -1)
            {
                int n8 = (n6 << 2) + (frame + 0) + 192;
                Pointer<CheckViewLevelFrame>(frame + 0)->levels[i4] = Element(CheckViewLevelFrame, inView, uint32_t(n8));
                Element(CheckViewLevelFrame, inView, uint32_t(n8)) = -1;
                i4++;
            }
        }
        int i7 = 4;
        for (;;)
        {
            if (i7 >= i)
                return;
            loopTurned();
            int levels = Pointer<CheckViewLevelFrame>(frame + 0)->levels[i7];
            if (levels != -1)
            {
                int n9 = levels * 5;
                int n10 = n9 * 80 + self;
                Pointer<MonsterSlot> monsterSlot2(n10 + 0x1e3d0);
                if (monsterSlot2->state == 2 && int(Member(MonsterSlot, life, uint32_t(n10 + 0x1e3f4))) > 0 && int16_t(Member(MonsterSlot, half040, uint32_t(n10 + 0x1e410))) != 2)
                {
                    monsterSlot2->state = 1;
                    Member(MonsterSlot, woken, uint32_t(n10 + 0x1e4b8)) = 1;
                }
            }
            i7++;
        }
    }

    // void CMainItemModel::Step(): the floor's item models stepped (16).
    DC_FUNCTION(0x1d4e20, "Step__14CMainItemModelFv", void, CMainItemModel_Step, (Pointer<CMainItemModel> self))
    {
        Frame<0x80> frame;
        World &w = world();
        int i, n, states, n2, itemThrowStep, n3, cashItems, n4, n5;
        Pointer<CMainItemModel> mainItemModel2;
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x27eb00);
        i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            n = i << 2;
            states = Pointer<CMainItemModel>(n + self.address)->states[0];
            if (states && states != -1 && states != 3 && states == 2)
            {
                n2 = self.address + i * 608 + 208;
                sceVu0CopyVector(frame + 0x60, n2 + 544);
                itemThrowStep = ItemThrowStep(frame + 0x60, self.address + (i << 4) + 9936);
                CFrame_SetPosition(n2, frame + 0x60);
                if (itemThrowStep == 2)
                    Pointer<CMainItemModel>(n + self.address)->throwTimers[0] = 45;
                mainItemModel2 = Pointer<CMainItemModel>(n + self.address);
                n3 = mainItemModel2.address + 10192;
                mainItemModel2->throwTimers[0]++;
                if (int(mainItemModel2->throwTimers[0]) >= 45)
                {
                    Element(CMainItemModel, throwTimers, uint32_t(n3)) = 0;
                    cashItems = self->cashItems[int(mainItemModel2->cashes[0])];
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
                            n4 = w.dunNumber + 1;
                            SetBombEffect(frame + 0x60, 3, n4 * 30, 1.0f);
                            CMainItemModel_DeleteModel(self, i);
                        }
                        else
                        {
                            SndSePlay(105, -1, 0);
                            SndSePlay(108, -1, 0);
                            CSHOT_EFFECT_Set(0x1e83900, frame + 0x60, frame + 0x70, -1, -1, 0, 0, -1);
                            CSHOT_EFFECT_SetDmg(0x1e83900, fptosi(30.0f * Float(int(w.dunNumber + 1))));
                            CSHOT_EFFECT_SetEnemyAttr(0x1e83900, 1);
                            CSHOT_EFFECT_SetWait(0x1e83900, 2);
                            CMainItemModel_DeleteModel(self, i);
                        }
                    }
                    else
                    {
                        SndSePlay(cashItems - 60, -1, 0);
                        SndSePlay(108, -1, 0);
                        n5 = (cashItems - 161) * 41312 + 0x1e5b380;
                        CSHOT_EFFECT_Set(n5, frame + 0x60, frame + 0x70, -1, -1, 0, 0, -1);
                        CSHOT_EFFECT_SetDmg(n5, fptosi(30.0f * Float(int(w.dunNumber + 1))));
                        CSHOT_EFFECT_SetLifeTime(n5, 10);
                        CSHOT_EFFECT_SetWait(n5, 5);
                        CMainItemModel_DeleteModel(self, i);
                    }
                }
            }
        L1:
            i++;
        }
    }

    // int CMonstorUnit::SetupViewMonstor(int, float *, int): the monsters in view of a point set up (their distance and
    // angle, the active character's reach).
    DC_FUNCTION(0x1e02b0, "SetupViewMonstor__12CMonstorUnitFiPfi", void, CMonstorUnit_SetupViewMonstor, (Pointer<CMonstorUnit> self, int a1, Pointer<FVector> a2, int a3))
    {
        World &w = world();
        int i, n, currentUnit, currentUnit2, n2, n3, i2, i3, i4, n4;
        int n5, n6, i5, i6, i7, i8, i9, i10, i11, i12;
        int i13, n7, n8, i14, i15, i16, n9, n10, i17, i18;
        int i19, n11, n12, i20, i21, i22, n13, n14, i23, i24;
        int i25, n15, n16, i26, i27, i28, n17, n18, n19, i29;
        int i30, i31, n20, n21, n22, i32, i33, i34, n23, n24;
        int i35, i36, i37, n25, n26, i38, i39, i40, n27, n28;
        int n29, i41, i42, i43, n30, n31, i44, i45, i46, n32;
        int n33, n34, currentUnit3, n35, i47, n36, n37, n38, i48, i49;
        int i50, n39, n40, n41, i51, i52, i53, i54, i55, i56;
        int i57, i58, i59, n42, n43, i60, i61, i62, n44, n45;
        int i63, i64, i65, n46, n47, i66, i67, i68, n48, n49;
        int i69, i70, i71, n50, n51, i72, i73, i74, n52, n53;
        int n54, i75, i76, i77, n55, n56, n57, i78, i79, i80;
        int n58, n59, i81, i82, i83, n60, n61, i84, i85, i86;
        int n62, n63, n64, i87, i88, i89, n65, n66, i90, i91;
        int i92, n67, n68, n69, n70, currentUnit4, n71, n72, currentUnit5, n73;
        int currentUnit6, n74, n75, n76, n77, currentUnit7, n78, currentUnit8, n79, n80;
        int currentUnit9, n81, i93, n82, currentUnit10, n83, n84, currentUnit11, n85, currentUnit12;
        int n86, currentUnit13, n87, currentUnit14, n88, n89, currentUnit15, n90, currentUnit16, n91;
        int n92, currentUnit17, n93, currentUnit18, n94, currentUnit19, n95, currentUnit20, n96, currentUnit21;
        int n97, currentUnit22, n98, currentUnit23, n99, currentUnit24, n100, currentUnit25, n101, currentUnit26;
        int n102, currentUnit27, n103, currentUnit28, n104, i94, i95, currentUnit29, n105, currentUnit30;
        int n106, half078, currentUnit31, n107, i96, currentUnit32, currentUnit33;
        Pointer<MonsterModel> monsterModel, monsterModel2, monsterModel3, monsterModel4;
        Float texName1, texName2, texName3, tint, tint2, tint3, ambientAddG, ambientAddB, ambientAlpha, wordCF4;
        Float wordCF8, lightScaleMin, tint4, tint5, tint6;
        Quad quad, quad2, quad3, quad4, quad5, quad6, quad7, quad8;
        Pointer<CDngStatusData> dunStatus;
        Pointer<CCharacter> character, character2;
        self->currentUnit = -1;
        i = 0;
        for (;;)
        {
            if (i >= 16)
                goto L1;
            loopTurned();
            n = i * 5;
            if (Pointer<MonsterSlot>(n * 80 + self.address + 0x1e3d0)->state == 0xffffffff)
                break;
            i++;
        }
        self->currentUnit = i;
    L1:
        currentUnit = self->currentUnit;
        if (currentUnit == -1)
            return;
        *Pointer<uint32_t>(self->allocs[currentUnit] + 8) = 0;
        currentUnit2 = self->currentUnit;
        BtSetEventScript(self.address + currentUnit2 * 72 + 0x54dd0, self->baseData[a1], self->allocs[currentUnit2]);
        monsterModel = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
        n2 = a1 * 13584;
        n3 = self.address + n2;
        CObject_assign(monsterModel, n3 + 160);
        monsterModel->charas[0].bodyRadius = Member(MonsterModel, charas[0].bodyRadius, uint32_t(n3 + 336));
        monsterModel->charas[0].shopTalkScale = Member(MonsterModel, charas[0].shopTalkScale, uint32_t(n3 + 340));
        monsterModel->charas[0].bodySizeC = Member(MonsterModel, charas[0].bodySizeC, uint32_t(n3 + 344));
        monsterModel->charas[0].rootFrame = Member(MonsterModel, charas[0].rootFrame, uint32_t(n3 + 348));
        monsterModel->charas[0].partFrame = Member(MonsterModel, charas[0].partFrame, uint32_t(n3 + 352));
        texName1 = asFloat(Member(MonsterModel, charas[0].texName1, uint32_t(n3 + 360)));
        texName2 = asFloat(Member(MonsterModel, charas[0].texName2, uint32_t(n3 + 364)));
        texName3 = asFloat(Member(MonsterModel, charas[0].texName3, uint32_t(n3 + 368)));
        monsterModel->charas[0].texName0 = Member(MonsterModel, charas[0].texName0, uint32_t(n3 + 356));
        monsterModel->charas[0].texName1 = texName1.bits;
        monsterModel->charas[0].texName2 = texName2.bits;
        monsterModel->charas[0].texName3 = texName3.bits;
        monsterModel->charas[0].infoCopy = Member(MonsterModel, charas[0].infoCopy, uint32_t(n3 + 372));
        monsterModel->charas[0].infoSize = Member(MonsterModel, charas[0].infoSize, uint32_t(n3 + 376));
        i2 = n3 + 380;
        i3 = monsterModel.address + 220;
        i4 = 62;
        do
        {
            n4 = *Pointer<uint32_t>(i2);
            n5 = *Pointer<uint32_t>(i2 + 4);
            i2 += 8;
            i4--;
            *Pointer<uint32_t>(i3) = n4;
            *Pointer<uint32_t>(i3 + 4) = n5;
            i3 += 8;
        } while (turn(i4 > 0));
        n6 = n2 + self.address;
        monsterModel->charas[0].frameData = Member(MonsterModel, charas[0].frameData, uint32_t(n6 + 876));
        monsterModel->charas[0].shadowFrameData = Member(MonsterModel, charas[0].shadowFrameData, uint32_t(n6 + 880));
        i5 = n6 + 896;
        i6 = monsterModel.address + 736;
        i7 = 4;
        do
        {
            quad = *Pointer<Quad>(i5);
            quad2 = *Pointer<Quad>(i5 + 16);
            i5 += 32;
            i7--;
            *Pointer<Quad>(i6) = quad;
            *Pointer<Quad>(i6 + 16) = quad2;
            i6 += 32;
        } while (turn(i7 > 0));
        i8 = n2 + self.address + 1024;
        i9 = monsterModel.address + 864;
        i10 = 4;
        do
        {
            quad3 = *Pointer<Quad>(i8);
            quad4 = *Pointer<Quad>(i8 + 16);
            i8 += 32;
            i10--;
            *Pointer<Quad>(i9) = quad3;
            *Pointer<Quad>(i9 + 16) = quad4;
            i9 += 32;
        } while (turn(i10 > 0));
        i11 = n2 + self.address + 1152;
        i12 = monsterModel.address + 992;
        i13 = 4;
        do
        {
            n7 = *Pointer<uint32_t>(i11);
            n8 = *Pointer<uint32_t>(i11 + 4);
            i11 += 8;
            i13--;
            *Pointer<uint32_t>(i12) = n7;
            *Pointer<uint32_t>(i12 + 4) = n8;
            i12 += 8;
        } while (turn(i13 > 0));
        i14 = n2 + self.address + 1184;
        i15 = monsterModel.address + 1024;
        i16 = 4;
        do
        {
            n9 = *Pointer<uint32_t>(i14);
            n10 = *Pointer<uint32_t>(i14 + 4);
            i14 += 8;
            i16--;
            *Pointer<uint32_t>(i15) = n9;
            *Pointer<uint32_t>(i15 + 4) = n10;
            i15 += 8;
        } while (turn(i16 > 0));
        i17 = n2 + self.address + 1216;
        i18 = monsterModel.address + 1056;
        i19 = 128;
        do
        {
            n11 = *Pointer<uint32_t>(i17);
            n12 = *Pointer<uint32_t>(i17 + 4);
            i17 += 8;
            i19--;
            *Pointer<uint32_t>(i18) = n11;
            *Pointer<uint32_t>(i18 + 4) = n12;
            i18 += 8;
        } while (turn(i19 > 0));
        i20 = n2 + self.address + 2240;
        i21 = monsterModel.address + 2080;
        i22 = 128;
        do
        {
            n13 = *Pointer<uint32_t>(i20);
            n14 = *Pointer<uint32_t>(i20 + 4);
            i20 += 8;
            i22--;
            *Pointer<uint32_t>(i21) = n13;
            *Pointer<uint32_t>(i21 + 4) = n14;
            i21 += 8;
        } while (turn(i22 > 0));
        i23 = n2 + self.address + 3264;
        i24 = monsterModel.address + 3104;
        i25 = 4;
        do
        {
            n15 = *Pointer<uint32_t>(i23);
            n16 = *Pointer<uint32_t>(i23 + 4);
            i23 += 8;
            i25--;
            *Pointer<uint32_t>(i24) = n15;
            *Pointer<uint32_t>(i24 + 4) = n16;
            i24 += 8;
        } while (turn(i25 > 0));
        i26 = n2 + self.address + 3296;
        i27 = monsterModel.address + 3136;
        i28 = 4;
        do
        {
            n17 = *Pointer<uint32_t>(i26);
            n18 = *Pointer<uint32_t>(i26 + 4);
            i26 += 8;
            i28--;
            *Pointer<uint32_t>(i27) = n17;
            *Pointer<uint32_t>(i27 + 4) = n18;
            i27 += 8;
        } while (turn(i28 > 0));
        n19 = n2 + self.address;
        monsterModel->charas[0].motionOverride = Member(MonsterModel, charas[0].motionOverride, uint32_t(n19 + 3328));
        monsterModel->charas[0].motionFlags = Member(MonsterModel, charas[0].motionFlags, uint32_t(n19 + 3332));
        monsterModel->charas[0].motionNo = Member(MonsterModel, charas[0].motionNo, uint32_t(n19 + 3336));
        monsterModel->charas[0].wordC6C = Member(MonsterModel, charas[0].wordC6C, uint32_t(n19 + 3340));
        monsterModel->charas[0].motionState = Member(MonsterModel, charas[0].motionState, uint32_t(n19 + 3344));
        monsterModel->charas[0].cloths = Member(MonsterModel, charas[0].cloths, uint32_t(n19 + 3348));
        i29 = n19 + 3352;
        i30 = monsterModel.address + 3192;
        i31 = 4;
        do
        {
            n20 = *Pointer<uint32_t>(i29);
            n21 = *Pointer<uint32_t>(i29 + 4);
            i29 += 8;
            i31--;
            *Pointer<uint32_t>(i30) = n20;
            *Pointer<uint32_t>(i30 + 4) = n21;
            i30 += 8;
        } while (turn(i31 > 0));
        n22 = n2 + self.address;
        monsterModel->charas[0].clothWind = Member(MonsterModel, charas[0].clothWind, uint32_t(n22 + 3384));
        monsterModel->charas[0].lightDim = Member(MonsterModel, charas[0].lightDim, uint32_t(n22 + 3388));
        monsterModel->charas[0].tintTarget = Member(MonsterModel, charas[0].tintTarget, uint32_t(n22 + 3392));
        i32 = n22 + 3408;
        i33 = monsterModel.address + 3248;
        i34 = 4;
        do
        {
            n23 = *Pointer<uint32_t>(i32);
            n24 = *Pointer<uint32_t>(i32 + 4);
            i32 += 8;
            i34--;
            *Pointer<uint32_t>(i33) = n23;
            *Pointer<uint32_t>(i33 + 4) = n24;
            i33 += 8;
        } while (turn(i34 > 0));
        monsterModel2 = Pointer<MonsterModel>(n2 + self.address);
        tint = asFloat(monsterModel2->charas[0].tint[41]);
        tint2 = asFloat(monsterModel2->charas[0].tint[42]);
        tint3 = asFloat(monsterModel2->charas[0].tint[43]);
        monsterModel->charas[0].tint[0] = monsterModel2->charas[0].tint[40];
        monsterModel->charas[0].tint[1] = tint.bits;
        monsterModel->charas[0].tint[2] = tint2.bits;
        monsterModel->charas[0].tint[3] = tint3.bits;
        ambientAddG = asFloat(Member(MonsterModel, charas[0].ambientAddG, uint32_t(monsterModel2.address + 3460)));
        ambientAddB = asFloat(Member(MonsterModel, charas[0].ambientAddB, uint32_t(monsterModel2.address + 3464)));
        ambientAlpha = asFloat(Member(MonsterModel, charas[0].ambientAlpha, uint32_t(monsterModel2.address + 3468)));
        monsterModel->charas[0].ambientAddR = Member(MonsterModel, charas[0].ambientAddR, uint32_t(monsterModel2.address + 3456));
        monsterModel->charas[0].ambientAddG = ambientAddG.bits;
        monsterModel->charas[0].ambientAddB = ambientAddB.bits;
        monsterModel->charas[0].ambientAlpha = ambientAlpha.bits;
        wordCF4 = asFloat(Member(MonsterModel, charas[0].wordCF4, uint32_t(monsterModel2.address + 3476)));
        wordCF8 = asFloat(Member(MonsterModel, charas[0].wordCF8, uint32_t(monsterModel2.address + 3480)));
        lightScaleMin = asFloat(Member(MonsterModel, charas[0].lightScaleMin, uint32_t(monsterModel2.address + 3484)));
        monsterModel->charas[0].lightScale = Member(MonsterModel, charas[0].lightScale, uint32_t(monsterModel2.address + 3472));
        monsterModel->charas[0].wordCF4 = wordCF4.bits;
        monsterModel->charas[0].wordCF8 = wordCF8.bits;
        monsterModel->charas[0].lightScaleMin = lightScaleMin.bits;
        i35 = monsterModel2.address + 3488;
        i36 = monsterModel.address + 3328;
        i37 = 12;
        do
        {
            n25 = *Pointer<uint32_t>(i35);
            n26 = *Pointer<uint32_t>(i35 + 4);
            i35 += 8;
            i37--;
            *Pointer<uint32_t>(i36) = n25;
            *Pointer<uint32_t>(i36 + 4) = n26;
            i36 += 8;
        } while (turn(i37 > 0));
        i38 = n2 + self.address + 3584;
        i39 = monsterModel.address + 3424;
        i40 = 15;
        do
        {
            n27 = *Pointer<uint32_t>(i38);
            n28 = *Pointer<uint32_t>(i38 + 4);
            i38 += 8;
            i40--;
            *Pointer<uint32_t>(i39) = n27;
            *Pointer<uint32_t>(i39 + 4) = n28;
            i39 += 8;
        } while (turn(i40 > 0));
        n29 = n2 + self.address;
        monsterModel->charas[0].footSoundId = Member(MonsterModel, charas[0].footSoundId, uint32_t(n29 + 3704));
        monsterModel->charas[0].footSoundOn = Member(MonsterModel, charas[0].footSoundOn, uint32_t(n29 + 3708));
        monsterModel->charas[0].footSoundWait = Member(MonsterModel, charas[0].footSoundWait, uint32_t(n29 + 3712));
        monsterModel->charas[0].eventsOn = Member(MonsterModel, charas[0].eventsOn, uint32_t(n29 + 3716));
        i41 = n29 + 3720;
        i42 = monsterModel.address + 3560;
        i43 = 80;
        do
        {
            n30 = *Pointer<uint32_t>(i41);
            n31 = *Pointer<uint32_t>(i41 + 4);
            i41 += 8;
            i43--;
            *Pointer<uint32_t>(i42) = n30;
            *Pointer<uint32_t>(i42 + 4) = n31;
            i42 += 8;
        } while (turn(i43 > 0));
        i44 = n2 + self.address + 4360;
        i45 = monsterModel.address + 4200;
        i46 = 40;
        do
        {
            n32 = *Pointer<uint32_t>(i44);
            n33 = *Pointer<uint32_t>(i44 + 4);
            i44 += 8;
            i46--;
            *Pointer<uint32_t>(i45) = n32;
            *Pointer<uint32_t>(i45 + 4) = n33;
            i45 += 8;
        } while (turn(i46 > 0));
        n34 = self.address + self->currentUnit * 13584;
        Member(MonsterModel, charas[0].motionTypes[0], uint32_t(n34 + 0x208f0)) = n34 + 0x1ffb0;
        monsterModel3 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel3->charas[0].vtable)->setPositionPtr, int(monsterModel3.address), int(a2.address), i44);
        monsterModel4 = Pointer<MonsterModel>(self.address + self->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel4->charas[0].vtable)->setRotationXyz, int(monsterModel4.address), Float(0.0f), Float(0.0f), Float(0.0f));
        dunStatus = Pointer<CDngStatusData>(w.dunStatus);
        if (int8_t(dunStatus->dungeon) == 3 && int8_t(dunStatus->floor) == 17 && self->currentUnit == 1)
            InitBee(self->units[1].charas[0].rootFrame, 15);
        currentUnit3 = self->currentUnit;
        n35 = currentUnit3 * 5;
        Member(MonsterSlot, partCount, uint32_t(n35 * 80 + self.address + 0x1e484)) = 0;
        for (i47 = 0; turn(i47 < 3); i47++)
        {
            if (self->params[a1].partNames[i47].name[0])
            {
                n36 = (i47 + 1) * 4528;
                character = Pointer<CCharacter>(self.address + self->currentUnit * 13584 + n36 + 0x1fcd0);
                CObject_assign(character, n3 + n36 + 160);
                n37 = i47 * 4528;
                n38 = n37 + (n2 + self.address);
                character->bodyRadius = Member(CCharacter, bodyRadius, uint32_t(n38 + 4864));
                character->shopTalkScale = Member(CCharacter, shopTalkScale, uint32_t(n38 + 4868));
                character->bodySizeC = Member(CCharacter, bodySizeC, uint32_t(n38 + 4872));
                character->rootFrame = Member(CCharacter, rootFrame, uint32_t(n38 + 4876));
                character->partFrame = Member(CCharacter, partFrame, uint32_t(n38 + 4880));
                character->texName0 = Member(CCharacter, texName0, uint32_t(n38 + 4884));
                character->texName1 = Member(CCharacter, texName1, uint32_t(n38 + 4888));
                character->texName2 = Member(CCharacter, texName2, uint32_t(n38 + 4892));
                character->texName3 = Member(CCharacter, texName3, uint32_t(n38 + 4896));
                character->infoCopy = Member(CCharacter, infoCopy, uint32_t(n38 + 4900));
                character->infoSize = Member(CCharacter, infoSize, uint32_t(n38 + 4904));
                i48 = n38 + 4908;
                i49 = character.address + 220;
                i50 = 62;
                do
                {
                    n39 = *Pointer<uint32_t>(i48);
                    n40 = *Pointer<uint32_t>(i48 + 4);
                    i48 += 8;
                    i50--;
                    *Pointer<uint32_t>(i49) = n39;
                    *Pointer<uint32_t>(i49 + 4) = n40;
                    i49 += 8;
                } while (turn(i50 > 0));
                n41 = n37 + (n2 + self.address);
                character->frameData = Member(CCharacter, frameData, uint32_t(n41 + 5404));
                character->shadowFrameData = Member(CCharacter, shadowFrameData, uint32_t(n41 + 5408));
                i51 = n41 + 5424;
                i52 = character.address + 736;
                i53 = 4;
                do
                {
                    quad5 = *Pointer<Quad>(i51);
                    quad6 = *Pointer<Quad>(i51 + 16);
                    i51 += 32;
                    i53--;
                    *Pointer<Quad>(i52) = quad5;
                    *Pointer<Quad>(i52 + 16) = quad6;
                    i52 += 32;
                } while (turn(i53 > 0));
                i54 = n37 + (n2 + self.address) + 5552;
                i55 = character.address + 864;
                i56 = 4;
                do
                {
                    quad7 = *Pointer<Quad>(i54);
                    quad8 = *Pointer<Quad>(i54 + 16);
                    i54 += 32;
                    i56--;
                    *Pointer<Quad>(i55) = quad7;
                    *Pointer<Quad>(i55 + 16) = quad8;
                    i55 += 32;
                } while (turn(i56 > 0));
                i57 = n37 + (n2 + self.address) + 5680;
                i58 = character.address + 992;
                i59 = 4;
                do
                {
                    n42 = *Pointer<uint32_t>(i57);
                    n43 = *Pointer<uint32_t>(i57 + 4);
                    i57 += 8;
                    i59--;
                    *Pointer<uint32_t>(i58) = n42;
                    *Pointer<uint32_t>(i58 + 4) = n43;
                    i58 += 8;
                } while (turn(i59 > 0));
                i60 = n37 + (n2 + self.address) + 5712;
                i61 = character.address + 1024;
                i62 = 4;
                do
                {
                    n44 = *Pointer<uint32_t>(i60);
                    n45 = *Pointer<uint32_t>(i60 + 4);
                    i60 += 8;
                    i62--;
                    *Pointer<uint32_t>(i61) = n44;
                    *Pointer<uint32_t>(i61 + 4) = n45;
                    i61 += 8;
                } while (turn(i62 > 0));
                i63 = n37 + (n2 + self.address) + 5744;
                i64 = character.address + 1056;
                i65 = 128;
                do
                {
                    n46 = *Pointer<uint32_t>(i63);
                    n47 = *Pointer<uint32_t>(i63 + 4);
                    i63 += 8;
                    i65--;
                    *Pointer<uint32_t>(i64) = n46;
                    *Pointer<uint32_t>(i64 + 4) = n47;
                    i64 += 8;
                } while (turn(i65 > 0));
                i66 = n37 + (n2 + self.address) + 6768;
                i67 = character.address + 2080;
                i68 = 128;
                do
                {
                    n48 = *Pointer<uint32_t>(i66);
                    n49 = *Pointer<uint32_t>(i66 + 4);
                    i66 += 8;
                    i68--;
                    *Pointer<uint32_t>(i67) = n48;
                    *Pointer<uint32_t>(i67 + 4) = n49;
                    i67 += 8;
                } while (turn(i68 > 0));
                i69 = n37 + (n2 + self.address) + 7792;
                i70 = character.address + 3104;
                i71 = 4;
                do
                {
                    n50 = *Pointer<uint32_t>(i69);
                    n51 = *Pointer<uint32_t>(i69 + 4);
                    i69 += 8;
                    i71--;
                    *Pointer<uint32_t>(i70) = n50;
                    *Pointer<uint32_t>(i70 + 4) = n51;
                    i70 += 8;
                } while (turn(i71 > 0));
                i72 = n37 + (n2 + self.address) + 7824;
                i73 = character.address + 3136;
                i74 = 4;
                do
                {
                    n52 = *Pointer<uint32_t>(i72);
                    n53 = *Pointer<uint32_t>(i72 + 4);
                    i72 += 8;
                    i74--;
                    *Pointer<uint32_t>(i73) = n52;
                    *Pointer<uint32_t>(i73 + 4) = n53;
                    i73 += 8;
                } while (turn(i74 > 0));
                n54 = n37 + (n2 + self.address);
                character->motionOverride = Member(CCharacter, motionOverride, uint32_t(n54 + 7856));
                character->motionFlags = Member(CCharacter, motionFlags, uint32_t(n54 + 7860));
                character->motionNo = Member(CCharacter, motionNo, uint32_t(n54 + 7864));
                character->wordC6C = Member(CCharacter, wordC6C, uint32_t(n54 + 7868));
                character->motionState = Member(CCharacter, motionState, uint32_t(n54 + 7872));
                character->cloths = Member(CCharacter, cloths, uint32_t(n54 + 7876));
                i75 = n54 + 7880;
                i76 = character.address + 3192;
                i77 = 4;
                do
                {
                    n55 = *Pointer<uint32_t>(i75);
                    n56 = *Pointer<uint32_t>(i75 + 4);
                    i75 += 8;
                    i77--;
                    *Pointer<uint32_t>(i76) = n55;
                    *Pointer<uint32_t>(i76 + 4) = n56;
                    i76 += 8;
                } while (turn(i77 > 0));
                n57 = n37 + (n2 + self.address);
                character->clothWind = Member(CCharacter, clothWind, uint32_t(n57 + 7912));
                character->lightDim = Member(CCharacter, lightDim, uint32_t(n57 + 7916));
                character->tintTarget = Member(CCharacter, tintTarget, uint32_t(n57 + 7920));
                i78 = n57 + 7936;
                i79 = character.address + 3248;
                i80 = 4;
                do
                {
                    n58 = *Pointer<uint32_t>(i78);
                    n59 = *Pointer<uint32_t>(i78 + 4);
                    i78 += 8;
                    i80--;
                    *Pointer<uint32_t>(i79) = n58;
                    *Pointer<uint32_t>(i79 + 4) = n59;
                    i79 += 8;
                } while (turn(i80 > 0));
                character2 = Pointer<CCharacter>(n37 + (n2 + self.address));
                tint4 = asFloat(character2->tint[1173]);
                tint5 = asFloat(character2->tint[1174]);
                tint6 = asFloat(character2->tint[1175]);
                character->tint[0] = character2->tint[1172];
                character->tint[1] = tint4.bits;
                character->tint[2] = tint5.bits;
                character->tint[3] = tint6.bits;
                character->ambientAddR = Member(CCharacter, ambientAddR, uint32_t(character2.address + 7984));
                character->ambientAddG = Member(CCharacter, ambientAddG, uint32_t(character2.address + 7988));
                character->ambientAddB = Member(CCharacter, ambientAddB, uint32_t(character2.address + 7992));
                character->ambientAlpha = Member(CCharacter, ambientAlpha, uint32_t(character2.address + 7996));
                character->lightScale = Member(CCharacter, lightScale, uint32_t(character2.address + 8000));
                character->wordCF4 = Member(CCharacter, wordCF4, uint32_t(character2.address + 8004));
                character->wordCF8 = Member(CCharacter, wordCF8, uint32_t(character2.address + 8008));
                character->lightScaleMin = Member(CCharacter, lightScaleMin, uint32_t(character2.address + 8012));
                i81 = character2.address + 8016;
                i82 = character.address + 3328;
                i83 = 12;
                do
                {
                    n60 = *Pointer<uint32_t>(i81);
                    n61 = *Pointer<uint32_t>(i81 + 4);
                    i81 += 8;
                    i83--;
                    *Pointer<uint32_t>(i82) = n60;
                    *Pointer<uint32_t>(i82 + 4) = n61;
                    i82 += 8;
                } while (turn(i83 > 0));
                i84 = n37 + (n2 + self.address) + 8112;
                i85 = character.address + 3424;
                i86 = 15;
                do
                {
                    n62 = *Pointer<uint32_t>(i84);
                    n63 = *Pointer<uint32_t>(i84 + 4);
                    i84 += 8;
                    i86--;
                    *Pointer<uint32_t>(i85) = n62;
                    *Pointer<uint32_t>(i85 + 4) = n63;
                    i85 += 8;
                } while (turn(i86 > 0));
                n64 = n37 + (n2 + self.address);
                character->footSoundId = Member(CCharacter, footSoundId, uint32_t(n64 + 8232));
                character->footSoundOn = Member(CCharacter, footSoundOn, uint32_t(n64 + 8236));
                character->footSoundWait = Member(CCharacter, footSoundWait, uint32_t(n64 + 8240));
                character->eventsOn = Member(CCharacter, eventsOn, uint32_t(n64 + 8244));
                i87 = n64 + 8248;
                i88 = character.address + 3560;
                i89 = 80;
                do
                {
                    n65 = *Pointer<uint32_t>(i87);
                    n66 = *Pointer<uint32_t>(i87 + 4);
                    i87 += 8;
                    i89--;
                    *Pointer<uint32_t>(i88) = n65;
                    *Pointer<uint32_t>(i88 + 4) = n66;
                    i88 += 8;
                } while (turn(i89 > 0));
                i90 = n37 + (n2 + self.address) + 8888;
                i91 = character.address + 4200;
                i92 = 40;
                do
                {
                    n67 = *Pointer<uint32_t>(i90);
                    n68 = *Pointer<uint32_t>(i90 + 4);
                    i90 += 8;
                    i92--;
                    *Pointer<uint32_t>(i91) = n67;
                    *Pointer<uint32_t>(i91 + 4) = n68;
                    i91 += 8;
                } while (turn(i92 > 0));
                n69 = self.address + self->currentUnit * 13584;
                Element(CCharacter, motionTypes, uint32_t(n37 + n69 + 0x21aa0)) = n69 + n36 + 0x1ffb0;
                n70 = self->currentUnit * 13584 + self.address;
                CFrame_SetParent(Member(CCharacter, rootFrame, uint32_t(n37 + n70 + 0x20f3c)), Member(MonsterModel, charas[0].rootFrame, uint32_t(n70 + 0x1fd8c)));
                currentUnit4 = self->currentUnit;
                n71 = currentUnit4 * 5;
                n72 = n71 * 80 + self.address;
                Member(MonsterSlot, partCount, uint32_t(n72 + 0x1e484))++;
            }
        }
        currentUnit5 = self->currentUnit;
        n73 = currentUnit5 * 5;
        Pointer<MonsterSlot>(n73 * 80 + self.address + 0x1e3d0)->state = 1;
        currentUnit6 = self->currentUnit;
        n74 = currentUnit6 * 5;
        Member(MonsterSlot, baseModel, uint32_t(n74 * 80 + self.address + 0x1e3ec)) = a1;
        n75 = a1 * 156;
        n76 = n75 + self.address;
        n77 = n76 + 0x1de80;
        currentUnit7 = self->currentUnit;
        n78 = currentUnit7 * 5;
        Member(MonsterSlot, maxLife, uint32_t(n78 * 80 + self.address + 0x1e3f0)) = Member(MonsterParams, life, uint32_t(n77));
        currentUnit8 = self->currentUnit;
        n79 = currentUnit8 * 5;
        Member(MonsterSlot, life, uint32_t(n79 * 80 + self.address + 0x1e3f4)) = Member(MonsterParams, life, uint32_t(n77));
        n80 = n76 + 0x1de84;
        currentUnit9 = self->currentUnit;
        n81 = currentUnit9 * 5;
        Member(MonsterSlot, half028, uint32_t(n81 * 80 + self.address + 0x1e3f8)) = Member(MonsterParams, half054, uint32_t(n80));
        for (i93 = 0; turn(i93 < 5); i93++)
        {
            n82 = i93 << 1;
            currentUnit10 = self->currentUnit;
            n83 = currentUnit10 * 5;
            Pointer<CMonstorUnit>(n82 + self.address)->slots[0].halves02A[n83 * 40] = Pointer<CMonstorUnit>(n82 + n75 + self.address)->params[0].halves056[0];
        }
        n84 = n75 + self.address;
        currentUnit11 = self->currentUnit;
        n85 = currentUnit11 * 5;
        Member(MonsterSlot, half090, uint32_t(n85 * 80 + self.address + 124000)) = Member(MonsterParams, half064, uint32_t(n84 + 0x1de94));
        currentUnit12 = self->currentUnit;
        n86 = currentUnit12 * 5;
        Member(MonsterSlot, half092, uint32_t(n86 * 80 + self.address + 0x1e462)) = Member(MonsterParams, half066, uint32_t(n84 + 0x1de96));
        currentUnit13 = self->currentUnit;
        n87 = currentUnit13 * 5;
        Member(MonsterSlot, dropAmount, uint32_t(n87 * 80 + self.address + 0x1e404)) = Member(MonsterParams, dropAmount, uint32_t(n84 + 0x1dea0));
        currentUnit14 = self->currentUnit;
        n88 = currentUnit14 * 5;
        Member(MonsterSlot, dropChance, uint32_t(n88 * 80 + self.address + 0x1e408)) = Member(MonsterParams, dropChance, uint32_t(n84 + 0x1dea4));
        n89 = n84 + 0x1dea8;
        currentUnit15 = self->currentUnit;
        n90 = currentUnit15 * 5;
        Member(MonsterSlot, half040, uint32_t(n90 * 80 + self.address + 0x1e410)) = Member(MonsterParams, half078, uint32_t(n89));
        currentUnit16 = self->currentUnit;
        n91 = currentUnit16 * 5;
        Member(MonsterSlot, half042, uint32_t(n91 * 80 + self.address + 0x1e412)) = Member(MonsterParams, half07C, uint32_t(n84 + 0x1deac));
        n92 = n84 + 0x1de90;
        currentUnit17 = self->currentUnit;
        n93 = currentUnit17 * 5;
        Member(MonsterSlot, radius, uint32_t(n93 * 80 + self.address + 0x1e414)) = Member(MonsterParams, radius, uint32_t(n92));
        currentUnit18 = self->currentUnit;
        n94 = currentUnit18 * 5;
        Member(MonsterSlot, collisionWidth, uint32_t(n94 * 80 + self.address + 0x1e418)) = Member(MonsterParams, radius, uint32_t(n92));
        currentUnit19 = self->currentUnit;
        n95 = currentUnit19 * 5;
        Member(MonsterSlot, shot, uint32_t(n95 * 80 + self.address + 0x1e47c)) = Member(MonsterParams, shot, uint32_t(n84 + 0x1de98));
        currentUnit20 = self->currentUnit;
        n96 = currentUnit20 * 5;
        Member(MonsterSlot, shot2, uint32_t(n96 * 80 + self.address + 0x1e47e)) = Member(MonsterParams, shot2, uint32_t(n84 + 0x1de9a));
        currentUnit21 = self->currentUnit;
        n97 = currentUnit21 * 5;
        Member(MonsterSlot, points, uint32_t(n97 * 80 + self.address + 0x1e480)) = int16_t(Member(MonsterParams, points, uint32_t(n84 + 0x1de9c)));
        currentUnit22 = self->currentUnit;
        n98 = currentUnit22 * 5;
        Member(MonsterSlot, stealItem, uint32_t(n98 * 80 + self.address + 0x1e4a8)) = Member(MonsterParams, stealItem, uint32_t(n84 + 0x1deb0));
        currentUnit23 = self->currentUnit;
        n99 = currentUnit23 * 5;
        Member(MonsterSlot, half0DA, uint32_t(n99 * 80 + self.address + 0x1e4aa)) = Member(MonsterParams, half082, uint32_t(n84 + 0x1deb2));
        currentUnit24 = self->currentUnit;
        n100 = currentUnit24 * 5;
        Member(MonsterSlot, half0DC, uint32_t(n100 * 80 + self.address + 0x1e4ac)) = Member(MonsterParams, half084, uint32_t(n84 + 0x1deb4));
        currentUnit25 = self->currentUnit;
        n101 = currentUnit25 * 5;
        Member(MonsterSlot, statusChance, uint32_t(n101 * 80 + self.address + 0x1e4ae)) = Member(MonsterParams, half086, uint32_t(n84 + 0x1deb6));
        currentUnit26 = self->currentUnit;
        n102 = currentUnit26 * 5;
        Member(MonsterSlot, item0E0, uint32_t(n102 * 80 + self.address + 0x1e4b0)) = Member(MonsterParams, item088, uint32_t(n84 + 0x1deb8));
        currentUnit27 = self->currentUnit;
        n103 = currentUnit27 * 5;
        Member(MonsterSlot, half0F6, uint32_t(n103 * 80 + self.address + 0x1e4c6)) = a3;
        currentUnit28 = self->currentUnit;
        n104 = currentUnit28 * 5;
        Member(MonsterSlot, pushScale, uint32_t(n104 * 80 + self.address + 0x1e558)) = Member(MonsterParams, pushScale, uint32_t(n84 + 0x1dec8));
        for (i94 = 0; turn(i94 < 16); i94++)
        {
            for (i95 = 0; turn(i95 < 6); i95++)
            {
                currentUnit29 = self->currentUnit;
                n105 = currentUnit29 * 9;
                Element(MonsterUnitWork, charRate, uint32_t((i95 << 2) + (i94 * 24 + (n105 * 144 + self.address)) + 0x555d0)) = int16_t(Pointer<CMonstorUnit>(n75 + self.address)->params[0].halves08A[i95]);
            }
        }
        if (int16_t(Member(MonsterParams, half054, uint32_t(n80))) == 8)
        {
            currentUnit30 = self->currentUnit;
            n106 = currentUnit30 * 5;
            Member(MonsterSlot, mimicState, uint32_t(n106 * 80 + self.address + 0x1e4a4)) = 0;
            half078 = int16_t(Member(MonsterParams, half078, uint32_t(n89)));
            if (half078 != 4)
            {
                if (half078 == 3)
                    CDungeonMap_SetMimicEvent(w.nowDngMap, asFloat(a2->x), asFloat(a2->y), asFloat(a2->z), self->currentUnit, 1);
            }
            else
                CDungeonMap_SetMimicEvent(w.nowDngMap, asFloat(a2->x), asFloat(a2->y), asFloat(a2->z), self->currentUnit, 0);
        }
        else
        {
            currentUnit31 = self->currentUnit;
            n107 = currentUnit31 * 5;
            Member(MonsterSlot, mimicState, uint32_t(n107 * 80 + self.address + 0x1e4a4)) = 65535;
        }
        for (i96 = 0; turn(i96 < 3); i96++)
            self->guards[int(self->currentUnit)].used[i96] = 0;
        currentUnit32 = self->currentUnit;
        if (CRunScript_check_program(self.address + currentUnit32 * 72 + 0x54dd0, 1))
        {
            currentUnit33 = self->currentUnit;
            CRunScript_run(self.address + currentUnit33 * 72 + 0x54dd0, 1);
        }
        self->word50[int(self->currentUnit)] = 0;
        self->liveCount++;
    }

    // int CMonstorUnit::MoveCheck(float *, float *, int): a move checked against the monsters (the player's, by the
    // cheats' hook too).
    DC_FUNCTION(0x1dc820, "MoveCheck__12CMonstorUnitFPfPfi", void, CMonstorUnit_MoveCheck, (int self, int a1, Pointer<FVector> a2, int a3))
    {
        Frame<0x150> frame;
        sceVu0CopyVector(frame + 0xb0, a1);
        Pointer<FVector>(frame + 0xe0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) + asFloat(a2->x)).bits;
        int n = frame + 0xe4;
        Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, frame + 0xb4)) + asFloat(a2->y)).bits;
        int n2 = frame + 0xb8;
        Member(FVector, z, frame + 0xe8) = (asFloat(Member(FVector, z, uint32_t(n2))) + asFloat(a2->z)).bits;
        a2->w = Float(1.0f).bits;
        sceVu0Normalize(frame + 0x100, a2.address);
        Member(FVector, y, frame + 0x104) = Float(1.0f).bits;
        sceVu0CopyVector(frame + 0x110, frame + 0xe0);
        sceVu0CopyVector(frame + 0x120, frame + 0xe0);
        int n3 = frame + 0x130;
        uint64_t heights45 = unitCharaHitHeights().heights45;
        *Pointer<Quad>(n3) = *Pointer<Quad>(0x27eb70);
        *Pointer<uint64_t>(n3 + 16) = heights45;
        int n4 = frame + 0x114;
        Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) + asFloat(Pointer<UnitMoveCheckFrame>(frame + 0)->heights[int8_t(Pointer<CDngStatusData>(world().dunStatus)->chara)])).bits;
        Member(FVector, y, frame + 0x124) = Float(1.0f).bits;
        Float y = asFloat(Member(FVector, y, uint32_t(n4)));
        Float y2 = asFloat(Member(FVector, y, uint32_t(n)));
        int i = 0;
        int n12;
        Float distVector22;
        int n13;
        int n14;
        Float y4;
        Float radius2;
        Float f2;
        Float f3;
        int n15;
        Float sceVu0InnerProduct3;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n5 = i * 5;
            int n6 = n5 * 80;
            int n7 = n6 + self;
            if (Pointer<MonsterSlot>(n7 + 0x1e3d0)->state == 2 && Member(MonsterSlot, mimicState, uint32_t(n7 + 0x1e4a4)))
            {
                int n8 = ((n5 << 1) + i) << 5;
                int n9 = n8 + self + 0x5d9a0;
                if (!Member(MoveCols, count, uint32_t(n9)))
                {
                    Pointer<MonsterModel> monsterModel(self + i * 13584 + 0x1fcd0);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0xc0), n5);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0xd0));
                    Member(FVector, y, frame + 0xd4) = Float(1.0f).bits;
                    if (a3)
                    {
                        Member(FVector, y, frame + 0xc4) = Float(1.0f).bits;
                        y2 = 1.0f;
                    }
                    Float distVector2 = DistVector2(frame + 0xd0, frame + 0x120);
                    Float radius = asFloat(Member(MonsterSlot, radius, uint32_t(n6 + self + 0x1e414)));
                    if (distVector2 < 6.0f + radius)
                    {
                        int n10 = 1;
                        Float y3 = asFloat(Member(FVector, y, frame + 0xc4));
                        Float f = y3 + 2.0f * radius;
                        if (f >= y && y3 < y)
                            n10 = 0;
                        if (f >= y2 && y3 < y2)
                            n10 = 0;
                        if (f <= y && y3 > y2)
                            n10 = 0;
                        if (f >= y && y3 < y2)
                            n10 = 0;
                        if (!n10)
                        {
                            Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - asFloat(Pointer<FVector>(frame + 0xb0)->x)).bits;
                            Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xc8)) - asFloat(Member(FVector, z, uint32_t(n2)))).bits;
                            Member(FVector, y, frame + 0xf4) = 0;
                            Member(FVector, w, frame + 0xfc) = Float(1.0f).bits;
                            int n11 = frame + 0xf0;
                            sceVu0Normalize(n11, n11);
                            Float sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x100, frame + 0xf0);
                            if (sceVu0InnerProduct2 > asFloat(*Pointer<uint32_t>(0x2a1d2c)))
                            {
                                a2->x = 0;
                                a2->y = (asFloat(a2->y) - 2.0f).bits;
                                a2->z = 0;
                                return;
                            }
                        }
                    }
                }
                else
                {
                    for (int i2 = 0; turn(i2 < int(Member(MoveCols, count, uint32_t(n9)))); i2++)
                    {
                        n12 = self + n8 + (i2 << 4) + 0x5d850;
                        sceVu0CopyVector(frame + 0xc0, n12);
                        sceVu0CopyVector(frame + 0xd0, n12);
                        Member(FVector, y, frame + 0xd4) = Float(1.0f).bits;
                        distVector22 = DistVector2(frame + 0xd0, frame + 0x120);
                        n13 = (i2 << 2) + (n8 + self) + 0x5d940;
                        if (distVector22 <= 6.0f + asFloat(Element(MoveCols, radius, uint32_t(n13))))
                        {
                            if (a3)
                            {
                                Member(FVector, y, frame + 0xc4) = Float(1.0f).bits;
                                y2 = 1.0f;
                            }
                            n14 = 1;
                            y4 = asFloat(Member(FVector, y, frame + 0xc4));
                            radius2 = asFloat(Element(MoveCols, radius, uint32_t(n13)));
                            f2 = y4 - radius2;
                            f3 = y4 + radius2;
                            if (f2 > y && f3 < y)
                                n14 = 0;
                            if (f2 > y2 && f3 < y2)
                                n14 = 0;
                            if (f2 < y && f3 > y2)
                                n14 = 0;
                            if (f2 > y && f3 < y2)
                                n14 = 0;
                            if (!n14)
                            {
                                Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - asFloat(Pointer<FVector>(frame + 0xb0)->x)).bits;
                                Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xc8)) - asFloat(Member(FVector, z, uint32_t(n2)))).bits;
                                Member(FVector, y, frame + 0xf4) = 0;
                                Member(FVector, w, frame + 0xfc) = Float(1.0f).bits;
                                n15 = frame + 0xf0;
                                sceVu0Normalize(n15, n15);
                                sceVu0InnerProduct3 = sceVu0InnerProduct(frame + 0x100, frame + 0xf0);
                                if (sceVu0InnerProduct3 > asFloat(*Pointer<uint32_t>(0x2a1d2c)))
                                {
                                    a2->x = 0;
                                    a2->y = (asFloat(a2->y) - 2.0f).bits;
                                    a2->z = 0;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
            i++;
        }
    }

    // void CMonstorUnit::DrawMonstor(): the monsters drawn.
    DC_FUNCTION(0x1d8cd0, "DrawMonstor__12CMonstorUnitFv", void, CMonstorUnit_DrawMonstor, (Pointer<CMonstorUnit> self))
    {
        Frame<0x90> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x291800);
        MGGetAmbient(frame + 0x80);
        CTextureManager_ReloadTexture(0x1c75870, 0, 42);
        int i = 0;
        int n8;
        int n9;
        Pointer<CCharacter> character;
        int n10;
        int n11;
        int n12;
        int n13;
        int n14;
        int n21;
        int n22;
        int frame2;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = i * 5;
            int n2 = n * 80;
            int n3 = n2 + self.address;
            if (Pointer<MonsterSlot>(n3 + 0x1e3d0)->state == 2 && Member(MonsterSlot, mimicState, uint32_t(n3 + 0x1e4a4)))
            {
                self->currentUnit = i;
                int n4 = i * 13584;
                int n5 = self.address + n4;
                Pointer<MonsterModel> monsterModel(n5 + 0x1fcd0);
                CCharacter_TextureAnime(monsterModel, 42);
                CMonstorUnit_PalletSet(self);
                if (self->stepHeld || int(Member(MonsterSlot, timer08, uint32_t(n2 + self.address + 0x1e3d8))) > 0)
                {
                    int n6 = n4 + self.address;
                    int n7 = n6 + 0x20938;
                    Member(MonsterModel, charas[0].motionNo, uint32_t(n7)) = Member(MonsterModel, charas[0].motionNo, uint32_t(n7));
                    Member(MonsterModel, charas[0].motionFlags, uint32_t(n6 + 0x20934)) = 1;
                    Member(MonsterModel, charas[0].motionOverride, uint32_t(n6 + 0x20930)) = Float(-1.0f).bits;
                    for (int i2 = 0; turn(i2 < int16_t(Member(MonsterSlot, partCount, uint32_t(n2 + self.address + 0x1e484)))); i2++)
                    {
                        n8 = i2 * 4528 + (n4 + self.address);
                        if (Member(CCharacter, rootFrame, uint32_t(n8 + 0x20f3c)))
                        {
                            n9 = n8 + 0x21ae8;
                            Member(CCharacter, motionNo, uint32_t(n9)) = Member(CCharacter, motionNo, uint32_t(n9));
                            Member(CCharacter, motionFlags, uint32_t(n8 + 0x21ae4)) = 1;
                            Member(CCharacter, motionOverride, uint32_t(n8 + 0x21ae0)) = Float(-1.0f).bits;
                        }
                    }
                }
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->step, int(monsterModel.address));
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->draw, int(monsterModel.address));
                for (int i3 = 0; turn(i3 < int16_t(Member(MonsterSlot, partCount, uint32_t(n2 + self.address + 0x1e484)))); i3++)
                {
                    if (Member(CCharacter, rootFrame, uint32_t(i3 * 4528 + (n4 + self.address) + 0x20f3c)))
                    {
                        character = Pointer<CCharacter>(n5 + (i3 + 1) * 4528 + 0x1fcd0);
                        callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->step, int(character.address));
                    }
                }
                Pointer<CDngStatusData> dunStatus(w.dunStatus);
                if (int8_t(dunStatus->dungeon) == 3 && int8_t(dunStatus->floor) == 17 && i == 1)
                    DrawBee(Member(MonsterModel, charas[0].rootFrame, uint32_t(n4 + self.address + 0x1fd8c)), 15);
                MGSetAmbient(frame + 0x80);
                for (int i4 = 0; turn(i4 < 16); i4++)
                {
                    n10 = i * 9;
                    n11 = n10 * 144 + self.address;
                    n12 = (i4 << 2) + n11;
                    if (Element(MonsterUnitWork, used, uint32_t(n12 + 0x55450)))
                        CFrame_GetWorldPosition(Element(MonsterUnitWork, frame, uint32_t(n12 + 0x55350)), n11 + (i4 << 4) + 0x55250, frame + 0x70);
                }
                for (int i5 = 0; turn(i5 < 16); i5++)
                {
                    n13 = i * 848 + self.address;
                    n14 = (i5 << 2) + n13;
                    if (Element(DamageCols, used, uint32_t(n14 + 0x5a650)))
                        CFrame_GetWorldPosition(Element(DamageCols, frame, uint32_t(n14 + 0x5a450)), n13 + (i5 << 4) + 0x5a350, frame + 0x70);
                }
                int n15 = i * 48;
                int n16 = n15 + self.address;
                int n17 = n16 + 0x5ff74;
                if (Member(MonsterShot, state, uint32_t(n17)) == 1)
                {
                    CFrame_GetWorldPosition(Member(MonsterShot, frame, uint32_t(n16 + 0x5ff70)), n16 + 0x5ff60, frame + 0x70);
                    Member(MonsterShot, state, uint32_t(n17)) = 2;
                }
                int n18 = n15 + self.address;
                int n19 = n18 + 0x60274;
                if (Member(MonsterShot, state, uint32_t(n19)) == 1)
                {
                    CFrame_GetWorldPosition(Member(MonsterShot, frame, uint32_t(n18 + 0x60270)), n18 + 0x60260, frame + 0x70);
                    Member(MonsterShot, state, uint32_t(n19)) = 2;
                }
                int n20 = n2 + self.address;
                int lockOnTrg = Member(MonsterSlot, lockOnTrg, uint32_t(n20 + 0x1e4cc));
                if (lockOnTrg)
                    CFrame_GetWorldPosition(lockOnTrg, n20 + 0x1e4d0, frame + 0x70);
                int i6 = 0;
                for (;;)
                {
                    n21 = i * 352;
                    if (i6 >= int(Member(MoveCols, count, uint32_t(n21 + self.address + 0x5d9a0))))
                        break;
                    loopTurned();
                    n22 = n21 + self.address;
                    frame2 = Element(MoveCols, frame, uint32_t((i6 << 2) + n22 + 0x5d910));
                    if (!frame2)
                        break;
                    CFrame_GetWorldPosition(frame2, n22 + (i6 << 4) + 0x5d850, frame + 0x70);
                    i6++;
                }
            }
            i++;
        }
    }

    // void CMonstorUnit::DrawMapSymbol(float *): the dungeon's monsters drawn on the minimap.
    DC_FUNCTION(0x1d7aa0, "DrawMapSymbol__12CMonstorUnitFPf", void, CMonstorUnit_DrawMapSymbol, (int self, int a1))
    {
        Frame<0x80> frame;
        World &w = world();
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29cf00, -1);
        int i = 0;
        int n3;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = i * 5;
            int n2 = n * 80 + self;
            int state = Pointer<MonsterSlot>(n2 + 0x1e3d0)->state;
            if (state != -1 && Member(MonsterSlot, mimicState, uint32_t(n2 + 0x1e4a4)))
            {
                if (!w.equipMasuisyou && !w.debugStatus.setting0C)
                {
                    if (state == 2)
                        n3 = 1;
                    else
                        n3 = 0;
                }
                else
                    n3 = 1;
                if (n3 == 1)
                {
                    Pointer<MonsterModel> monsterModel(self + i * 13584 + 0x1fcd0);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x50));
                    Float f = asFloat(*Pointer<uint32_t>(0x2a1870)) * asFloat(Pointer<FVector>(frame + 0x50)->x);
                    fptosi(f);
                    Float f2 = asFloat(*Pointer<uint32_t>(0x2a1870)) * asFloat(Member(FVector, z, frame + 0x58));
                    fptosi(f2);
                    Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0x48)).bits;
                    Member(IntRect, y, frame + 0x74) = Float(Float::raw(0x60)).bits;
                    Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x8)).bits;
                    Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x8)).bits;
                    Pointer<IntRect>(frame + 0x60)->x = fptosi(f) + 384;
                    Member(IntRect, y, frame + 0x64) = fptosi(f2) + 68;
                    Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x8)).bits;
                    Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x8)).bits;
                    set2DSprite(0, texture2, frame + 0x60, frame + 0x70);
                }
            }
            i++;
        }
    }

    // CMainItemModel::AllReleasItem(): it calls CMainItemModel::DeleteModel.
    DC_FUNCTION(0x1d4940, "AllReleasItem__14CMainItemModelFv", void, CMainItemModel_AllReleasItem, (Pointer<CMainItemModel> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            if (self->states[i] == 1)
                CMainItemModel_DeleteModel(self, i);
            i++;
        }
    }

    // CMainItemModel::SetThrowModel(int, float *, float *): it calls CMainItemModel::GetFreeModelNo, sceVu0CopyVector,
    // CFrame::SetPosition, CFrame::SetRotation.
    DC_FUNCTION(0x1d49c0, "SetThrowModel__14CMainItemModelFiPfPf", void, CMainItemModel_SetThrowModel, (int self, int a1, int a2, int a3))
    {
        int freeModelNo = CMainItemModel_GetFreeModelNo(self);
        int n = freeModelNo << 2;
        Pointer<CMainItemModel>(n + self)->states[0] = 2;
        sceVu0CopyVector(self + (freeModelNo << 4) + 9936, a3);
        int n2 = self + freeModelNo * 608 + 208;
        CFrame_SetPosition(n2, a2);
        CFrame_SetRotation(n2, asFloat(*Pointer<uint32_t>(0x2a18b8)), 0.0f, 0.0f);
        Pointer<CMainItemModel> mainItemModel2(n + self);
        mainItemModel2->throwTimers[0] = 0;
        Pointer<CMainItemModel> mainItemModel3((a1 << 2) + self);
        mainItemModel2->cashes[0] = mainItemModel3->cashes[0];
        Pointer<CMainItemModel> mainItemModel4((mainItemModel3->cashes[0] << 2) + self);
        mainItemModel4->cashRefs[0]++;
    }

    // CMainItemModel::Draw(): it calls CFrame::SearchFrame, CTextureManager::ReloadTexture, sceVu0CopyVector,
    // CFrame::GetRotation, CFrame::SetPosition, CFrame::SetRotation, CFrame::SetReference, MGDraw and others.
    DC_FUNCTION(0x1d4ad0, "Draw__14CMainItemModelFv", void, CMainItemModel_Draw, (Pointer<CMainItemModel> self))
    {
        Frame<0x80> frame;
        int frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x29ce80);
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            Pointer<CMainItemModel> mainItemModel2((i << 2) + self.address);
            int states = mainItemModel2->states[0];
            if (states && states != -1)
            {
                if (states != 3)
                {
                    if (states != 2)
                    {
                        if (states == 1)
                        {
                            int n = mainItemModel2.address + 136;
                            CTextureManager_ReloadTexture(0x1c75870, 0, mainItemModel2->cashes[0] + 56);
                            int n2 = self.address + i * 608 + 208;
                            sceVu0CopyVector(frame + 0x60, n2 + 544);
                            CFrame_GetRotation(n2, frame + 0x70);
                            CFrame_SetPosition(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n)))], frame + 0x60);
                            CFrame_SetRotation(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n)))], asFloat(Pointer<FVector>(frame + 0x70)->x), asFloat(Member(FVector, y, frame + 0x74)), asFloat(Member(FVector, z, frame + 0x78)));
                            CFrame_SetReference(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n)))], frame2);
                            MGDraw(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n)))]);
                        }
                    }
                    else
                    {
                        int n3 = mainItemModel2.address + 136;
                        CTextureManager_ReloadTexture(0x1c75870, 0, mainItemModel2->cashes[0] + 56);
                        int n4 = self.address + i * 608 + 208;
                        sceVu0CopyVector(frame + 0x60, n4 + 544);
                        CFrame_GetRotation(n4, frame + 0x70);
                        CFrame_SetPosition(n4, frame + 0x60);
                        CFrame_SetPosition(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n3)))], frame + 0x60);
                        CFrame_SetRotation(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n3)))], asFloat(Pointer<FVector>(frame + 0x70)->x), asFloat(Member(FVector, y, frame + 0x74)), asFloat(Member(FVector, z, frame + 0x78)));
                        CFrame_DeleteReference(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n3)))]);
                        MGDraw(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n3)))]);
                    }
                }
                else
                {
                    int n5 = mainItemModel2.address + 136;
                    CTextureManager_ReloadTexture(0x1c75870, 0, mainItemModel2->cashes[0] + 56);
                    CFrame_DeleteReference(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n5)))]);
                    int n6 = self.address + i * 608 + 208;
                    sceVu0CopyVector(frame + 0x60, n6 + 544);
                    CFrame_GetRotation(n6, frame + 0x70);
                    CFrame_SetPosition(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n5)))], frame + 0x60);
                    CFrame_SetRotation(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n5)))], asFloat(Pointer<FVector>(frame + 0x70)->x), asFloat(Member(FVector, y, frame + 0x74)), asFloat(Member(FVector, z, frame + 0x78)));
                    MGDraw(self->cashFrames[int(Element(CMainItemModel, cashes, uint32_t(n5)))]);
                }
            }
            i++;
        }
    }

    // CShockWave::Step(): it calls sinf.
    DC_FUNCTION(0x1d64e0, "Step__10CShockWaveFv", void, CShockWave_Step, (Pointer<CShockWave> self))
    {
        if (!self->active)
            return;
        Float phase = asFloat(self->phase);
        Float f = asFloat(*Pointer<uint32_t>(0x2a18b8));
        if (phase < f)
        {
            Float f2 = phase + f / asFloat(self->duration);
            self->phase = f2.bits;
            Float sinf2 = sinf(f2);
            self->alpha = (160.0f * sinf2).bits;
            self->size = (asFloat(self->baseSize) + asFloat(self->sizeGrowth) * sinf2).bits;
        }
        if (asFloat(self->phase) < asFloat(*Pointer<uint32_t>(0x2a18b8)))
            return;
        Float f3 = asFloat(self->alpha) - 5.0f;
        self->alpha = f3.bits;
        if (f3 > 0.0f)
            return;
        self->alpha = 0;
        self->active = 0;
    }

    // CWeaponEffect::InitSet(CFrame *, char *, char *): it calls CFrame::SearchFrame.
    DC_FUNCTION(0x1d65c0, "InitSet__13CWeaponEffectFP6CFramePcPc", void, CWeaponEffect_InitSet, (Pointer<CWeaponEffect> self, int a1, int a2, int a3))
    {
        self->frameB = 0;
        self->frameA = 0;
        if (!a1)
            return;
        self->frameA = CFrame_SearchFrame(a1, a2);
        self->frameB = CFrame_SearchFrame(a1, a3);
    }

    // CWeaponEffect::Set(int, float, float): it calls CFrame::GetWorldPosition.
    DC_FUNCTION(0x1d6640, "Set__13CWeaponEffectFiff", void, CWeaponEffect_Set, (Pointer<CWeaponEffect> self, int a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        int n = frame + 0x20;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x27eb30);
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        self->holdFrames = a1;
        self->pairFade = a2.bits;
        self->fade = Float(255.0f).bits;
        self->holdCount = 0;
        self->fadeFall = a3.bits;
        CFrame_GetWorldPosition(self->frameA, self.address + (self->head << 5) + 16, n);
        CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, frame + 0x20);
        self->pairs[int(self->head)].b.w = Float(1.0f).bits;
        Member(CWeaponEffect, pairs[0].a.w, uint32_t((self->head << 5) + self.address + 28)) = Float(1.0f).bits;
        self->pairFades[int(self->head)] = Float(128.0f).bits;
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
        if (holdCount < int(self->holdFrames))
            self->holdCount = holdCount + 1;
        else
        {
            Float f = asFloat(self->fade) - asFloat(self->fadeFall);
            self->fade = f.bits;
            if (f <= 0.0f)
                self->fade = 0;
        }
        if (asFloat(self->fade) > 0.0f)
        {
            self->head++;
            if (int(self->head) >= 32)
                self->head = 0;
            CFrame_GetWorldPosition(self->frameA, self.address + (self->head << 5) + 16, frame + 0x20);
            CFrame_GetWorldPosition(self->frameB, self.address + (((self->head << 1) + 1) << 4) + 16, frame + 0x20);
            self->pairs[int(self->head)].b.w = Float(1.0f).bits;
            Member(CWeaponEffect, pairs[0].a.w, uint32_t((self->head << 5) + self.address + 28)) = Float(1.0f).bits;
            self->pairFades[int(self->head)] = self->fade;
            self->pairLive[int(self->head)] = 1;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Pointer<CWeaponEffect> weaponEffect((i << 2) + self.address);
            int n = weaponEffect.address + 1168;
            if (weaponEffect->pairLive[0])
            {
                Float f2 = asFloat(weaponEffect->pairFades[0]) - asFloat(self->pairFade);
                weaponEffect->pairFades[0] = f2.bits;
                if (f2 <= 0.0f)
                    Element(CWeaponEffect, pairLive, uint32_t(n)) = 0;
            }
            i++;
        }
    }

    // CWeaponEffect::Draw(): it calls MGSetGsALPHA, MGSetGsZBUF, MGRotTransPers, fptoui, set3DColSprite.
    DC_FUNCTION(0x1d6940, "Draw__13CWeaponEffectFv", void, CWeaponEffect_Draw, (Pointer<CWeaponEffect> self))
    {
        Frame<0xc0> frame;
        if (!self->frameA)
            return;
        if (!self->frameB)
            return;
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0xb0);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0xb0)->blend &= -4;
        Pointer<GsAlphaFields>(frame + 0xb0)->blend = (Pointer<GsAlphaFields>(frame + 0xb0)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0xb0)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0xb0)->blend = (Pointer<GsAlphaFields>(frame + 0xb0)->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaReg);
        Pointer<GsZbufReg> gsZbufReg(frame + 0xb8);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0xbc) = (Member(GsZbufFields, mask, frame + 0xbc) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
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
            int n2 = i << 2;
            if (Pointer<CWeaponEffect>(n2 + self.address)->pairLive[0])
            {
                int n3 = n << 2;
                if (Pointer<CWeaponEffect>(n3 + self.address)->pairLive[0] && MGRotTransPers(frame + 0x70, self.address + (n << 5) + 16, 0) && MGRotTransPers(frame + 0x80, self.address + (((n << 1) + 1) << 4) + 16, 0) && MGRotTransPers(frame + 0x90, self.address + (i << 5) + 16, 0) && MGRotTransPers(frame + 0xa0, self.address + (((i << 1) + 1) << 4) + 16, 0))
                {
                    Pointer<CWeaponEffect> weaponEffect(n3 + self.address);
                    self->color0Alpha = fptoui(asFloat(weaponEffect->pairFades[0]));
                    self->color1Alpha = fptoui(asFloat(weaponEffect->pairFades[0]));
                    Pointer<CWeaponEffect> weaponEffect2(n2 + self.address);
                    self->color2Alpha = fptoui(asFloat(weaponEffect2->pairFades[0]));
                    self->color3Alpha = fptoui(asFloat(weaponEffect2->pairFades[0]));
                    set3DColSprite(0, frame + 0x70, frame + 0x90, frame + 0x80, frame + 0xa0, self.address + 1296, self.address + 1304, self.address + 1300, self.address + 1308);
                }
            }
            i++;
        }
    }

    // CRandomItem::Draw(): it calls sceVu0CopyVector, sinf, BtSet3DCellModel.
    DC_FUNCTION(0x1d6be0, "Draw__11CRandomItemFv", void, CRandomItem_Draw, (Pointer<CRandomItem> self))
    {
        Frame<0x50> frame;
        int i, n, n2, n3, itemNos, n4;
        Pointer<CRandomItem> randomItem, randomItem2;
        Float f;
        i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            n = i << 2;
            randomItem = Pointer<CRandomItem>(n + self.address);
            if (randomItem->kinds[0] != 0xffffffff && asFloat(randomItem->dists[0]) <= 200.0f)
            {
                sceVu0CopyVector(frame + 0x40, self.address + (i << 4) + 16);
                f = 8.0f * sinf(asFloat(Pointer<CRandomItem>(n + self.address)->phases[0]));
                Member(FVector, y, frame + 0x44) = (asFloat(Member(FVector, y, frame + 0x44)) + f).bits;
                randomItem2 = Pointer<CRandomItem>(n + self.address);
                if (randomItem2->amounts[0] != 0xffffffff)
                {
                    n2 = 64;
                    n3 = 0;
                }
                else
                {
                    itemNos = randomItem2->itemNos[0];
                    n4 = itemNos - 195;
                    if (uint32_t(n4) < 12)
                    {
                        jumpTable();
                        switch (n4)
                        {
                        case 1:
                            n2 = 64;
                            n3 = 64;
                            goto L1;
                        case 2:
                        case 4:
                        case 5:
                            break;
                        case 3:
                            n2 = 0;
                            n3 = 64;
                            goto L1;
                        default:
                            n2 = 0;
                            n3 = 0;
                            goto L1;
                        }
                    }
                    n2 = 64;
                    n3 = 192;
                L1:
                    if (itemNos >= 81 && itemNos < 86)
                    {
                        n2 = 0;
                        n3 = 128;
                    }
                    if (itemNos >= 111 && itemNos < 121)
                    {
                        n2 = 64;
                        n3 = 128;
                    }
                }
                BtSet3DCellModel(frame + 0x40, self->freeMapTexture, 3.5f, n2, n3, 64, 64, 128);
            }
            i++;
        }
    }

    // CRandomItem::MapSymbolDraw(): it calls CTextureManager::GetTexture, fptosi, set2DSprite.
    DC_FUNCTION(0x1d6da0, "MapSymbolDraw__11CRandomItemFv", void, CRandomItem_MapSymbolDraw, (int self))
    {
        Frame<0x80> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29cef0, -1);
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self);
            if (randomItem->kinds[0] != 0xffffffff && randomItem->amounts[0] == 0xffffffff)
            {
                int n = i << 4;
                int fptosi2 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * (asFloat(Pointer<FVector>(n + self + 16)->x) - 80.0f));
                int fptosi3 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1870)) * (asFloat(Member(FVector, z, uint32_t(n + self + 24))) - 80.0f));
                Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0x50)).bits;
                Member(IntRect, y, frame + 0x74) = Float(Float::raw(0x68)).bits;
                Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x8)).bits;
                Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x8)).bits;
                Pointer<IntRect>(frame + 0x60)->x = fptosi2 + 388;
                Member(IntRect, y, frame + 0x64) = fptosi3 + 72;
                Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x8)).bits;
                Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x8)).bits;
                set2DSprite(0, texture2, frame + 0x60, frame + 0x70);
            }
            i++;
        }
    }

    // CRandomItem::checkEvent(): a leaf (no calls).
    DC_FUNCTION(0x1d6ef0, "checkEvent__11CRandomItemFv", int, CRandomItem_checkEvent, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return -1;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self);
            int n = randomItem.address + 1172;
            int pendingItems = randomItem->pendingItems[0];
            if (pendingItems != -1)
            {
                Element(CRandomItem, pendingItems, uint32_t(n)) = -1;
                return pendingItems;
            }
            i++;
        }
    }

    // CRandomItem::checkErr(): a leaf (no calls).
    DC_FUNCTION(0x1d6f40, "checkErr__11CRandomItemFv", int, CRandomItem_checkErr, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return 0;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self);
            int n = randomItem.address + 1300;
            int getErrors = randomItem->getErrors[0];
            if (getErrors > 0 && getErrors < 3)
            {
                Element(CRandomItem, getErrors, uint32_t(n)) = 3;
                return 1;
            }
            i++;
        }
    }

    // CRandomItem::Set(float *, int, int, int): it calls CRandomItem::CheckID, sceVu0CopyVector.
    DC_FUNCTION(0x1d71f0, "Set__11CRandomItemFPfiii", void, CRandomItem_Set, (int self, int a1, int a2, int a3, int a4))
    {
        int iD = CRandomItem_CheckID(self);
        if (iD == -1)
            return;
        int n = iD << 4;
        sceVu0CopyVector(self + n + 16, a1);
        int n2 = n + self;
        Member(FVector, y, uint32_t(n2 + 20)) = (asFloat(Member(FVector, y, uint32_t(n2 + 20))) + 1.75f).bits;
        Pointer<CRandomItem> randomItem((iD << 2) + self);
        randomItem->kinds[0] = a2;
        randomItem->amounts[0] = a3;
        randomItem->itemNos[0] = a4;
        randomItem->pendingItems[0] = -1;
        randomItem->states[0] = 0;
        randomItem->phases[0] = 0;
        randomItem->getErrors[0] = 0;
    }

    // CRandomItem::CheckID(): a leaf (no calls).
    DC_FUNCTION(0x1d72d0, "CheckID__11CRandomItemFv", int, CRandomItem_CheckID, (Pointer<CRandomItem> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
            {
                self->phase = 0;
                return -1;
            }
            loopTurned();
            if (self->kinds[i] == 0xffffffff)
                return i;
            i++;
        }
    }

    // CRandomItem::CheckItemNo(int): a leaf (no calls).
    DC_FUNCTION(0x1d7320, "CheckItemNo__11CRandomItemFi", int, CRandomItem_CheckItemNo, (int self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return 0;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self);
            if (randomItem->kinds[0] != 0xffffffff && randomItem->itemNos[0] == a1)
                return a1;
            i++;
        }
    }

    // CRandomItem::Step(): it calls SndSePlay.
    DC_FUNCTION(0x1d7380, "Step__11CRandomItemFv", void, CRandomItem_Step, (Pointer<CRandomItem> self))
    {
        Float f = asFloat(self->phase) + asFloat(*Pointer<uint32_t>(0x2a1d8c));
        self->phase = f.bits;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a18a0));
        if (f > f2)
            self->phase = (asFloat(self->phase) - f2).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Pointer<CRandomItem> randomItem((i << 2) + self.address);
            int n = randomItem.address + 656;
            if (randomItem->kinds[0] != 0xffffffff)
            {
                int n2 = randomItem.address + 912;
                int states = randomItem->states[0];
                if (states != 2)
                {
                    if (states != 1 && !states)
                    {
                        int n3 = randomItem.address + 1040;
                        Float f3 = asFloat(randomItem->phases[0]) + asFloat(*Pointer<uint32_t>(0x2a1d98));
                        randomItem->phases[0] = f3.bits;
                        if (f3 > asFloat(*Pointer<uint32_t>(0x2a18a0)))
                        {
                            Element(CRandomItem, states, uint32_t(n2)) = 1;
                            Element(CRandomItem, phases, uint32_t(n3)) = 0;
                            if (randomItem->itemNos[0] == 0xffffffff)
                                SndSePlay(221, -1, 0);
                            else
                                SndSePlay(222, -1, 0);
                        }
                    }
                }
                else
                {
                    Float f4 = asFloat(randomItem->phases[0]) + asFloat(*Pointer<uint32_t>(0x2a1d98));
                    randomItem->phases[0] = f4.bits;
                    if (f4 > asFloat(*Pointer<uint32_t>(0x2a1dac)))
                        Element(CRandomItem, kinds, uint32_t(n)) = -1;
                }
            }
            i++;
        }
    }

    // CStealItem::Initialize(CFrameVu1 *): a leaf (no calls).
    DC_FUNCTION(0x1d74e0, "Initialize__10CStealItemFP9CFrameVu1", void, CStealItem_Initialize, (Pointer<CStealItem> self, int a1))
    {
        self->model = a1;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            Pointer<CStealItem> stealItem((i << 2) + self.address);
            stealItem->state[0] = -1;
            stealItem->wordF0[0] = -1;
            i++;
        }
    }

    // CStealItem::Set(float *, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1d7520, "Set__10CStealItemFPfi", void, CStealItem_Set, (Pointer<CStealItem> self, int a1, int a2))
    {
        int n, i;
        Pointer<CStealItem> stealItem;
        n = -1;
        i = 0;
        for (;;)
        {
            if (i >= 8)
                goto L1;
            loopTurned();
            if (self->state[i] == 0xffffffff)
                break;
            i++;
        }
        n = i;
    L1:
        if (n == -1)
            return;
        sceVu0CopyVector(self.address + (n << 4) + 16, a1);
        stealItem = Pointer<CStealItem>((n << 2) + self.address);
        stealItem->baseY[0] = *Pointer<uint32_t>(a1 + 4);
        stealItem->state[0] = 0;
        stealItem->speed[0] = Float(0.5f).bits;
        stealItem->phase[0] = 0;
        stealItem->item[0] = a2;
        self->spinAngle = 0;
    }

    // CStealItem::Step(): it calls sceVu0CopyVector, sinf, sceVu0Normalize, sceVu0ScaleVectorXYZ, DistVector.
    DC_FUNCTION(0x1d7600, "Step__10CStealItemFv", void, CStealItem_Step, (Pointer<CStealItem> self))
    {
        Frame<0xc0> frame;
        sceVu0CopyVector(frame + 0xa0, 0x1ea1d30);
        int n = frame + 0xa4;
        Member(FVector, y, uint32_t(n)) = Float(15.0f).bits;
        Float f = asFloat(self->spinAngle) + asFloat(*Pointer<uint32_t>(0x2a1db0));
        self->spinAngle = f.bits;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a1d70));
        if (f >= f2)
            self->spinAngle = (asFloat(self->spinAngle) - f2).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            int n2 = i << 2;
            Pointer<CStealItem> stealItem(n2 + self.address);
            int n3 = stealItem.address + 208;
            int state = stealItem->state[0];
            if (state != -1 && state != 2)
            {
                if (state != 1)
                {
                    if (!state)
                    {
                        stealItem->speed[0] = (asFloat(stealItem->speed[0]) + asFloat(*Pointer<uint32_t>(0x2a1cb0))).bits;
                        int n4 = stealItem.address + 276;
                        Float f3 = 12.0f * sinf(asFloat(stealItem->phase[0]));
                        int n5 = (i << 4) + self.address;
                        int n6 = n5 + 20;
                        Member(FVector, y, uint32_t(n5 + 20)) = (asFloat(Pointer<CStealItem>(n2 + self.address)->baseY[0]) + f3).bits;
                        Element(CStealItem, phase, uint32_t(n4)) = (asFloat(Element(CStealItem, phase, uint32_t(n4))) + asFloat(*Pointer<uint32_t>(0x2a1d30))).bits;
                        Pointer<FVector> fVector(n5 + 16);
                        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) - asFloat(Pointer<FVector>(n5 + 16)->x)).bits;
                        Member(FVector, y, frame + 0xb4) = (asFloat(Member(FVector, y, uint32_t(n))) - asFloat(Member(FVector, y, uint32_t(n5 + 20)))).bits;
                        int n7 = n5 + 24;
                        Member(FVector, z, frame + 0xb8) = (asFloat(Member(FVector, z, frame + 0xa8)) - asFloat(Member(FVector, z, uint32_t(n5 + 24)))).bits;
                        Member(FVector, w, frame + 0xbc) = Float(1.0f).bits;
                        int n8 = frame + 0xb0;
                        sceVu0Normalize(n8, n8);
                        int n9 = frame + 0xb0;
                        sceVu0ScaleVectorXYZ(n9, n9, asFloat(stealItem->speed[0]));
                        fVector->x = (asFloat(fVector->x) + asFloat(Pointer<FVector>(frame + 0xb0)->x)).bits;
                        Member(FVector, y, uint32_t(n6)) = (asFloat(Member(FVector, y, uint32_t(n6))) + asFloat(Member(FVector, y, frame + 0xb4))).bits;
                        Member(FVector, z, uint32_t(n7)) = (asFloat(Member(FVector, z, uint32_t(n7))) + asFloat(Member(FVector, z, frame + 0xb8))).bits;
                        if (asFloat(Element(CStealItem, phase, uint32_t(n4))) >= asFloat(*Pointer<uint32_t>(0x2a18b8)))
                            Element(CStealItem, state, uint32_t(n3)) = 1;
                    }
                }
                else
                {
                    int n10 = i << 4;
                    if (DistVector2(frame + 0xa0, self.address + n10 + 16) <= 5.0f)
                        Element(CStealItem, state, uint32_t(n3)) = 2;
                    else
                    {
                        Pointer<CStealItem> stealItem2(n2 + self.address);
                        stealItem2->speed[0] = (asFloat(stealItem2->speed[0]) + asFloat(*Pointer<uint32_t>(0x2a1d3c))).bits;
                        int n11 = n10 + self.address;
                        Pointer<FVector> fVector2(n11 + 16);
                        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) - asFloat(Pointer<FVector>(n11 + 16)->x)).bits;
                        int n12 = n11 + 20;
                        int n13 = frame + 0xb4;
                        Member(FVector, y, uint32_t(n13)) = (asFloat(Member(FVector, y, uint32_t(n))) - asFloat(Member(FVector, y, uint32_t(n11 + 20)))).bits;
                        int n14 = n11 + 24;
                        int n15 = frame + 0xb8;
                        Member(FVector, z, uint32_t(n15)) = (asFloat(Member(FVector, z, frame + 0xa8)) - asFloat(Member(FVector, z, uint32_t(n11 + 24)))).bits;
                        Member(FVector, w, frame + 0xbc) = Float(1.0f).bits;
                        int n16 = frame + 0xb0;
                        sceVu0Normalize(n16, n16);
                        int n17 = frame + 0xb0;
                        sceVu0ScaleVectorXYZ(n17, n17, asFloat(stealItem2->speed[0]));
                        fVector2->x = (asFloat(fVector2->x) + asFloat(Pointer<FVector>(frame + 0xb0)->x)).bits;
                        Member(FVector, y, uint32_t(n12)) = (asFloat(Member(FVector, y, uint32_t(n12))) + asFloat(Member(FVector, y, uint32_t(n13)))).bits;
                        Member(FVector, z, uint32_t(n14)) = (asFloat(Member(FVector, z, uint32_t(n14))) + asFloat(Member(FVector, z, uint32_t(n15)))).bits;
                    }
                }
            }
            i++;
        }
    }

    // CStealItem::Draw(): it calls CFrame::SetPosition, CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1d7940, "Draw__10CStealItemFv", void, CStealItem_Draw, (Pointer<CStealItem> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            if (self->state[i] != 0xffffffff)
            {
                CFrame_SetPosition(self->model, self.address + (i << 4) + 16);
                CFrame_SetRotation(self->model, asFloat(self->spinAngle), 0.0f, 0.0f);
                MGDraw(self->model);
            }
            i++;
        }
    }

    // CStealItem::checkEvent(): a leaf (no calls).
    DC_FUNCTION(0x1d79e0, "checkEvent__10CStealItemFv", int, CStealItem_checkEvent, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return -1;
            loopTurned();
            Pointer<CStealItem> stealItem((i << 2) + self);
            int n = stealItem.address + 208;
            int state = stealItem->state[0];
            if (state != -1 && state == 2)
            {
                Element(CStealItem, state, uint32_t(n)) = -1;
                return stealItem->item[0];
            }
            i++;
        }
    }

    // CMonstorUnit::GetMonstorNum(): a leaf (no calls).
    DC_FUNCTION(0x1d7a40, "GetMonstorNum__12CMonstorUnitFv", int, CMonstorUnit_GetMonstorNum, (int self))
    {
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 16)
                return i;
            loopTurned();
            int n = i2 * 5;
            if (Pointer<MonsterSlot>(n * 80 + self + 0x1e3d0)->state != 0xffffffff)
                i++;
            i2++;
        }
    }

    // CMonstorUnit::CheckEventFlag2(): a leaf (no calls).
    DC_FUNCTION(0x1d7f30, "CheckEventFlag2__12CMonstorUnitFv", int, CMonstorUnit_CheckEventFlag2, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return -1;
            loopTurned();
            int n = i * 5;
            int n2 = n * 80 + self;
            if (Pointer<MonsterSlot>(n2 + 0x1e3d0)->state == 2)
            {
                int n3 = n2 + 0x1e4c8;
                if (Member(MonsterSlot, half0F8, uint32_t(n3)))
                {
                    Member(MonsterSlot, half0F8, uint32_t(n3)) = 0;
                    return int16_t(Member(MonsterSlot, half0F6, uint32_t(n2 + 0x1e4c6)));
                }
            }
            i++;
        }
    }

    // CMonstorUnit::ArrangementPos(CDungeonMap *, int, int, int): it calls SearchiDoPutArea,
    // CDungeonMap::CheckTreasureBox, CDungeonMap::CheckAtra, CDungeonMap::CheckTrapCircle, DistVector, rand, fptosi,
    // CMonstorUnit::SetupViewMonstor and others.
    DC_FUNCTION(0x1d7fc0, "ArrangementPos__12CMonstorUnitFP11CDungeonMapiii", void, CMonstorUnit_ArrangementPos, (Pointer<CMonstorUnit> self, int a1, int a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        for (int i = 0; turn(i < 10); i++)
            *Pointer<uint32_t>((i << 2) + (frame + 0) + 192) = 0;
        int i2 = 0;
        int n2;
        int i4;
        int n3;
        Pointer<MonsterModel> monsterModel;
        int i5;
        int i6;
        int n4;
        Pointer<MonsterModel> monsterModel2;
        int fptosi2;
        int rand2;
        int n5;
        int half078;
        int n6;
        for (;;)
        {
            if (i2 >= a2)
            {
                CMonstorUnit_SetKey(self);
                return;
            }
            loopTurned();
            int n = 0;
            int i3 = 0;
            while (turn(!n))
            {
                i3++;
                if (i3 >= 65000)
                    n = 1;
                SearchiDoPutArea(a1 + 40016, 0, 0, 20, 20, frame + 0xa0);
                if (CDungeonMap_CheckTreasureBox(a1, frame + 0xa0, 20.0f) && CDungeonMap_CheckAtra(a1, frame + 0xa0, 20.0f) && !CDungeonMap_CheckTrapCircle(a1, frame + 0xa0, 20.0f))
                {
                    n2 = 0;
                    for (i4 = 0; turn(i4 < 16); i4++)
                    {
                        n3 = i4 * 5;
                        if (Pointer<MonsterSlot>(n3 * 80 + self.address + 0x1e3d0)->state != 0xffffffff)
                        {
                            monsterModel = Pointer<MonsterModel>(self.address + i4 * 13584 + 0x1fcd0);
                            callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0xb0));
                            if (DistVector2(frame + 0xb0, frame + 0xa0) <= 25.0f)
                                n2 = 1;
                        }
                    }
                    if (!n2)
                    {
                        i5 = 0;
                        for (i6 = 0; turn(i6 < 16); i6++)
                        {
                            n4 = i6 * 5;
                            if (Pointer<MonsterSlot>(n4 * 80 + self.address + 0x1e3d0)->state != 0xffffffff)
                            {
                                monsterModel2 = Pointer<MonsterModel>(self.address + i6 * 13584 + 0x1fcd0);
                                callAt<void>(Pointer<CCharacterVtbl>(monsterModel2->charas[0].vtable)->getPositionPtr, int(monsterModel2.address), int(frame + 0xb0));
                                if (DistVector2(frame + 0xb0, frame + 0xa0) <= 480.0f)
                                    i5++;
                            }
                        }
                        if (i5 < 3)
                        {
                            fptosi2 = a3;
                            if (a3 == -1)
                            {
                                rand2 = rand();
                                fptosi2 = fptosi(Float(int(self->baseModelCount)) * Float(rand2) / 2.1474836e+09f);
                                n5 = fptosi2 << 2;
                                half078 = int16_t(Member(MonsterParams, half078, uint32_t(((((n5 + fptosi2) << 3) - fptosi2) << 2) + self.address + 0x1dea8)));
                                if (half078 && half078 != 3)
                                {
                                    n6 = n5 + (frame + 0) + 192;
                                    if (*Pointer<uint32_t>(n6))
                                        continue;
                                    *Pointer<uint32_t>(n6) = 1;
                                }
                            }
                            CMonstorUnit_SetupViewMonstor(self, fptosi2, frame + 0xa0, -1);
                            n = 1;
                        }
                    }
                }
            }
            i2++;
        }
    }

    // CMonstorUnit::AllBin2(): a leaf (no calls).
    DC_FUNCTION(0x1d8360, "AllBin2__12CMonstorUnitFv", void, CMonstorUnit_AllBin2, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = i * 5;
            Member(MonsterSlot, bin2, uint32_t(n * 80 + self + 0x1e3e0)) = 300;
            i++;
        }
    }

    // CMonstorUnit::PalletSet(): it calls MGGetAmbient, MGSetAmbient.
    DC_FUNCTION(0x1d83b0, "PalletSet__12CMonstorUnitFv", void, CMonstorUnit_PalletSet, (Pointer<CMonstorUnit> self))
    {
        Frame<0x30> frame;
        MGGetAmbient(frame + 0x20);
        int currentUnit = self->currentUnit;
        int n = currentUnit * 5;
        int n2 = n * 80 + self.address;
        if (int(Member(MonsterSlot, pallet, uint32_t(n2 + 0x1e534))) > 0)
        {
            Pointer<FVector>(frame + 0x20)->x = Member(MonsterSlot, colorR, uint32_t(n2 + 0x1e510));
            int currentUnit2 = self->currentUnit;
            int n3 = currentUnit2 * 5;
            Member(FVector, y, frame + 0x24) = Member(MonsterSlot, colorG, uint32_t(n3 * 80 + self.address + 0x1e514));
            int currentUnit3 = self->currentUnit;
            int n4 = currentUnit3 * 5;
            Member(FVector, z, frame + 0x28) = Member(MonsterSlot, colorB, uint32_t(n4 * 80 + self.address + 0x1e518));
        }
        int currentUnit4 = self->currentUnit;
        int n5 = currentUnit4 * 5;
        Member(FVector, w, frame + 0x2c) = Member(MonsterSlot, alphaNow, uint32_t(n5 * 80 + self.address + 0x1e4f0));
        int currentUnit5 = self->currentUnit;
        int n6 = currentUnit5 * 5;
        int n7 = n6 * 80 + self.address;
        if (Member(MonsterSlot, tintOn, uint32_t(n7 + 0x1e530)))
        {
            Pointer<FVector>(frame + 0x20)->x = Member(MonsterSlot, tintR, uint32_t(n7 + 0x1e520));
            int currentUnit6 = self->currentUnit;
            int n8 = currentUnit6 * 5;
            Member(FVector, y, frame + 0x24) = Member(MonsterSlot, tintG, uint32_t(n8 * 80 + self.address + 0x1e524));
            int currentUnit7 = self->currentUnit;
            int n9 = currentUnit7 * 5;
            Member(FVector, z, frame + 0x28) = Member(MonsterSlot, tintB, uint32_t(n9 * 80 + self.address + 0x1e528));
            int currentUnit8 = self->currentUnit;
            int n10 = currentUnit8 * 5;
            Member(MonsterSlot, tintOn, uint32_t(n10 * 80 + self.address + 0x1e530)) = 0;
        }
        MGSetAmbient(frame + 0x20);
    }

    // CMonstorUnit::PalletStep(): it calls MGGetAmbient, sceVu0CopyVector.
    DC_FUNCTION(0x1d8570, "PalletStep__12CMonstorUnitFv", void, CMonstorUnit_PalletStep, (Pointer<CMonstorUnit> self))
    {
        Frame<0x30> frame;
        int currentUnit = self->currentUnit;
        int n = currentUnit * 5;
        int n2 = n * 80 + self.address;
        int n3 = n2 + 0x1e4f8;
        int alphaWait = Member(MonsterSlot, alphaWait, uint32_t(n3));
        if (!alphaWait)
        {
            Member(MonsterSlot, alphaNow, uint32_t(n2 + 0x1e4f0)) = (asFloat(Member(MonsterSlot, alphaNow, uint32_t(n2 + 0x1e4f0))) - asFloat(Member(MonsterSlot, alpha, uint32_t(n2 + 0x1e4f4)))).bits;
            int currentUnit2 = self->currentUnit;
            int n4 = currentUnit2 * 5;
            int n5 = n4 * 80 + self.address + 0x1e4f0;
            if (asFloat(Member(MonsterSlot, alphaNow, uint32_t(n5))) <= 0.0f)
                Member(MonsterSlot, alphaNow, uint32_t(n5)) = 0;
            int currentUnit3 = self->currentUnit;
            int n6 = currentUnit3 * 5;
            int n7 = n6 * 80 + self.address + 0x1e4f0;
            if (asFloat(Member(MonsterSlot, alphaNow, uint32_t(n7))) >= 128.0f)
                Member(MonsterSlot, alphaNow, uint32_t(n7)) = Float(128.0f).bits;
        }
        else
            Member(MonsterSlot, alphaWait, uint32_t(n3)) = alphaWait - 1;
        int currentUnit4 = self->currentUnit;
        int n8 = currentUnit4 * 5;
        int n9 = n8 * 80 + self.address;
        Member(MonsterSlot, shadowOn, uint32_t(n9 + 0x1e4a0)) = Member(MonsterSlot, shadowFlag, uint32_t(n9 + 0x1e4a2));
        int currentUnit5 = self->currentUnit;
        int n10 = currentUnit5 * 5;
        int n11 = n10 * 80 + self.address;
        if (asFloat(Member(MonsterSlot, alphaNow, uint32_t(n11 + 0x1e4f0))) <= 32.0f)
            Member(MonsterSlot, shadowOn, uint32_t(n11 + 0x1e4a0)) = 0;
        MGGetAmbient(frame + 0x20);
        int currentUnit6 = self->currentUnit;
        int n12 = currentUnit6 * 5;
        sceVu0CopyVector(self.address + n12 * 80 + 0x1e510, frame + 0x20);
        int currentUnit7 = self->currentUnit;
        int n13 = currentUnit7 * 5;
        int n14 = n13 * 80 + self.address;
        if (int(Member(MonsterSlot, pallet, uint32_t(n14 + 0x1e534))) <= 0)
            return;
        Member(MonsterSlot, pulse, uint32_t(n14 + 0x1e53c)) = (asFloat(Member(MonsterSlot, pulse, uint32_t(n14 + 0x1e53c))) + asFloat(Member(MonsterSlot, pulseStep, uint32_t(n14 + 0x1e538)))).bits;
        int currentUnit8 = self->currentUnit;
        int n15 = currentUnit8 * 5;
        int n16 = n15 * 80 + self.address;
        if (asFloat(Member(MonsterSlot, pulseStep, uint32_t(n16 + 0x1e538))) <= 0.0f)
        {
            int n17 = n16 + 0x1e53c;
            if (asFloat(Member(MonsterSlot, pulse, uint32_t(n17))) <= 0.0f)
            {
                Member(MonsterSlot, pulse, uint32_t(n17)) = 0;
                int currentUnit9 = self->currentUnit;
                int n18 = currentUnit9 * 5;
                int n19 = n18 * 80 + self.address;
                Member(MonsterSlot, pulseStep, uint32_t(n19 + 0x1e538)) = (asFloat(Member(MonsterSlot, pulseStep, uint32_t(n19 + 0x1e538))) * -1.0f).bits;
                int currentUnit10 = self->currentUnit;
                int n20 = currentUnit10 * 5;
                int n21 = n20 * 80 + self.address;
                Member(MonsterSlot, pallet, uint32_t(n21 + 0x1e534))--;
            }
        }
        else
        {
            int n22 = n16 + 0x1e53c;
            if (asFloat(Member(MonsterSlot, pulse, uint32_t(n22))) >= 1.0f)
            {
                Member(MonsterSlot, pulse, uint32_t(n22)) = Float(1.0f).bits;
                int currentUnit11 = self->currentUnit;
                int n23 = currentUnit11 * 5;
                int n24 = n23 * 80 + self.address;
                Member(MonsterSlot, pulseStep, uint32_t(n24 + 0x1e538)) = (asFloat(Member(MonsterSlot, pulseStep, uint32_t(n24 + 0x1e538))) * -1.0f).bits;
            }
        }
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            int n25 = i << 2;
            int currentUnit12 = self->currentUnit;
            int n26 = currentUnit12 * 5;
            int n27 = n26 * 80 + self.address;
            int n28 = n25 + n27;
            *Pointer<uint32_t>(n28 + 0x1e510) = (asFloat(*Pointer<uint32_t>(n28 + 0x1e510)) + asFloat(Member(MonsterSlot, pulse, uint32_t(n27 + 0x1e53c))) * (asFloat(*Pointer<uint32_t>(n28 + 0x1e500)) - asFloat(*Pointer<uint32_t>(n25 + (frame + 0) + 32)))).bits;
            i++;
        }
    }

    // CMonstorUnit::SoundCheck(): it calls SndSeSeqPlayStop, SndGetVolPan, SndSetSeVolf, SndSetSePanf, SndSePlay.
    DC_FUNCTION(0x1d8990, "SoundCheck__12CMonstorUnitFv", void, CMonstorUnit_SoundCheck, (Pointer<CMonstorUnit> self))
    {
        Frame<0x70> frame;
        Pointer<MonsterModel> monsterModel(self.address + self->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x50));
        int currentUnit = self->currentUnit;
        Float motionFrame = asFloat(Member(MonsterModel, charas[0].motionFrame, uint32_t(currentUnit * 13584 + self.address + 0x1ffc0)));
        Float f = 50.0f;
        Float f2 = 500.0f;
        int n = currentUnit * 5;
        if (int16_t(Member(MonsterSlot, half040, uint32_t(n * 80 + self.address + 0x1e410))) == 2)
        {
            f = 350.0f;
            f2 = 1000.0f;
        }
        int n2 = currentUnit * 272 + self.address;
        if (asFloat(Member(MonsterSounds, loopFrom, uint32_t(n2 + 0x5ef50))) <= motionFrame && asFloat(Member(MonsterSounds, loopTo, uint32_t(n2 + 0x5ef54))) > motionFrame)
        {
            SndSeSeqPlayStop(Member(MonsterSounds, loopSe, uint32_t(n2 + 0x5ef5c)), Member(MonsterSounds, loopLength, uint32_t(n2 + 0x5ef58)), currentUnit << 1);
            SndGetVolPan(frame + 0x60, frame + 0x64, frame + 0x50, f, f2);
            int currentUnit2 = self->currentUnit;
            SndSetSeVolf(Member(MonsterSounds, loopSe, uint32_t(currentUnit2 * 272 + self.address + 0x5ef5c)), asFloat(Member(MonstorSoundCheckFrame, volume, frame + 0x60)), currentUnit2 << 1);
            int currentUnit3 = self->currentUnit;
            SndSetSePanf(Member(MonsterSounds, loopSe, uint32_t(currentUnit3 * 272 + self.address + 0x5ef5c)), asFloat(Member(MonstorSoundCheckFrame, pan, frame + 0x64)), currentUnit3 << 1);
        }
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int currentUnit4 = self->currentUnit;
            int n3 = i << 2;
            int n4 = n3 + (currentUnit4 * 272 + self.address);
            int n5 = n4 + 0x5ef10;
            int frameWait = Element(MonsterSounds, frameWait, uint32_t(n5));
            if (frameWait > 0)
                Element(MonsterSounds, frameWait, uint32_t(n5)) = frameWait - 1;
            else
            {
                int frameSe = Element(MonsterSounds, frameSe, uint32_t(n4 + 0x5eed0));
                if (frameSe != -1 && asFloat(Element(MonsterSounds, frameFrom, uint32_t(n4 + 0x5ee50))) <= motionFrame && asFloat(Element(MonsterSounds, frameTo, uint32_t(n4 + 0x5ee90))) > motionFrame)
                {
                    SndSePlay(frameSe, -1, 0);
                    SndGetVolPan(frame + 0x68, frame + 0x6c, frame + 0x50, f, f2);
                    int currentUnit5 = self->currentUnit;
                    SndSetSeVolf(Element(MonsterSounds, frameSe, uint32_t(n3 + (currentUnit5 * 272 + self.address) + 0x5eed0)), asFloat(Member(MonstorSoundCheckFrame, volume2, frame + 0x68)), 0);
                    int currentUnit6 = self->currentUnit;
                    SndSetSePanf(Element(MonsterSounds, frameSe, uint32_t(n3 + (currentUnit6 * 272 + self.address) + 0x5eed0)), asFloat(Member(MonstorSoundCheckFrame, pan2, frame + 0x6c)), 0);
                    int currentUnit7 = self->currentUnit;
                    Element(MonsterSounds, frameWait, uint32_t(n3 + (currentUnit7 * 272 + self.address) + 0x5ef10)) = 10;
                }
            }
            i++;
        }
    }

    // set3DCellModel(float *, char *, float, int, int, int, int): it calls CTextureManager::GetTexture,
    // MGRotTransPers3DSprite, set3DSprite.
    DC_FUNCTION(0x1d92f0, "set3DCellModel__FPfPcfiiii", void, set3DCellModel, (int a0, int a1, Float a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, a1, -1);
        *Pointer<uint32_t>(a0 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(frame + 0x80, frame + 0xb0, a0, a2, a2 / 2.0f, 0) != 1)
            return;
        Pointer<IntVector>(frame + 0x90)->x = Pointer<IntVector>(frame + 0xb0)->x;
        Member(IntVector, y, frame + 0x94) = Member(IntVector, y, frame + 0x84);
        Member(IntVector, z, frame + 0x98) = Member(IntVector, z, frame + 0x88);
        Pointer<IntVector>(frame + 0xa0)->x = Pointer<IntVector>(frame + 0x80)->x;
        Member(IntVector, y, frame + 0xa4) = Member(IntVector, y, frame + 0xb4);
        Member(IntVector, z, frame + 0xa8) = Member(IntVector, z, frame + 0xb8);
        Pointer<IntRect>(frame + 0xc0)->x = a3;
        Member(IntRect, y, frame + 0xc4) = a4;
        Member(IntRect, w, frame + 0xc8) = a5;
        Member(IntRect, h, frame + 0xcc) = a6;
        set3DSprite2(0, texture2, frame + 0xc0, frame + 0x80, frame + 0x90, frame + 0xa0, frame + 0xb0, 128);
    }

    // InitBee(CFrame *, int): it calls CFrame::GetFrameNum, printf, rand, fptosi.
    DC_FUNCTION(0x1d9420, "InitBee__FP6CFramei", void, InitBee, (int a0, int a1))
    {
        int frameNum = CFrame_GetFrameNum(a0);
        printf(int(0x29cf40), frameNum);
        for (int i = 0; turn(i < frameNum * a1); i++)
        {
            Float f = 6.0f * Float(rand()) / 2.1474836e+09f;
            int n = i << 3;
            Member(BeeCell, frame, uint32_t(n + 0x1d87384)) = f.bits;
            Pointer<BeeCell>(n + 0x1d87380)->row = fptosi(2.0f * Float(rand()) / 2.1474836e+09f);
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= frameNum)
            {
                printf(int(0x29cf50));
                return;
            }
            loopTurned();
            *Pointer<uint16_t>(a0 + i2 * 624 + 176) = 0;
            i2++;
        }
    }

    // DrawBee(CFrame *, int): it calls CFrame::GetFrameNum, MGSetGsZBUF, setAlphaFlag, CFrame::GetLWMatrix,
    // sceVu0InterVectorXYZ, fptosi, set3DCellModel, MGSetGsALPHA.
    DC_FUNCTION(0x1d9590, "DrawBee__FP6CFramei", void, DrawBee, (int a0, int a1))
    {
        Frame<0x130> frame;
        int frameNum = CFrame_GetFrameNum(a0);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x120);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x124) = (Member(GsZbufFields, mask, frame + 0x124) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0x128);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x128)->blend = (Pointer<GsAlphaFields>(frame + 0x128)->blend & -4) | 2;
        Pointer<GsAlphaFields>(frame + 0x128)->blend &= -13;
        Pointer<GsAlphaFields>(frame + 0x128)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0x128)->blend = (Pointer<GsAlphaFields>(frame + 0x128)->blend & -193) | 64;
        setAlphaFlag(0, gsAlphaReg);
        int i = 0;
        int i2 = 2;
        int n;
        int n2;
        int fptosi2;
        int n3;
        int n4;
        Float f;
        for (;;)
        {
            if (i2 >= frameNum)
            {
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
                return;
            }
            loopTurned();
            Pointer<CFrame> frame2(a0 + i2 * 624);
            CFrame_GetLWMatrix(frame2, frame + 0x90);
            CFrame_GetLWMatrix(frame2->parent, frame + 0xd0);
            for (int i3 = 0; turn(i3 < a1); i3++)
            {
                sceVu0InterVectorXYZ(frame + 0x110, frame + 0x100, frame + 0xc0, 1.0f / Float(a1) * Float(i3));
                Member(FVector, w, frame + 0x11c) = Float(1.0f).bits;
                n = i << 3;
                n2 = n + 0x1d87384;
                fptosi2 = fptosi(asFloat(Member(BeeCell, frame, uint32_t(n2))));
                n3 = Pointer<BeeCell>(n + 0x1d87380)->row << 6;
                n4 = fptosi2 << 6;
                set3DCellModel(frame + 0x110, 0x29cf60, 7.0f, n4, n3, n4 + 64, n3 + 64);
                f = asFloat(Member(BeeCell, frame, uint32_t(n2))) + asFloat(*Pointer<uint32_t>(0x2a1d0c));
                Member(BeeCell, frame, uint32_t(n2)) = f.bits;
                if (f > 5.0f)
                    Member(BeeCell, frame, uint32_t(n2)) = 0;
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
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n = i * 5;
            int n2 = n * 80;
            int n3 = n2 + self;
            if (Pointer<MonsterSlot>(n3 + 0x1e3d0)->state == 2 && Member(MonsterSlot, shadowOn, uint32_t(n3 + 0x1e4a0)) && Member(MonsterSlot, mimicState, uint32_t(n3 + 0x1e4a4)))
            {
                int n4 = i * 13584 + self;
                int n5 = n4 + 0x1fd90;
                if (Member(MonsterModel, charas[0].partFrame, uint32_t(n5)))
                {
                    Pointer<MonsterModel> monsterModel(n4 + 0x1fcd0);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->shadowStep, int(monsterModel.address), n3);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x60));
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getRotationPtr, int(monsterModel.address), int(frame + 0x70));
                    CFrame_SetPosition(Member(MonsterModel, charas[0].partFrame, uint32_t(n5)), frame + 0x60);
                    CFrame_SetRotation(Member(MonsterModel, charas[0].partFrame, uint32_t(n5)), 0.0f, asFloat(*Pointer<uint32_t>(frame + 0x74)), 0.0f);
                    *Pointer<uint32_t>(frame + 0x64) = (asFloat(*Pointer<uint32_t>(frame + 0x64)) - asFloat(Member(MonsterSlot, shadowLen, uint32_t(n2 + self + 0x1e49c)))).bits;
                    MGDrawShadowFast(Member(MonsterModel, charas[0].partFrame, uint32_t(n5)), frame + 0x60, frame + 0x80);
                }
            }
            i++;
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
            int n3 = currentUnit * 5;
            Pointer<MonsterSlot> monsterSlot(n3 * 80 + self.address + 0x1e3fa);
            if (int16_t(monsterSlot->halves02A[n2 - 21]) < int16_t(monsterSlot->halves02A[i - 21]))
            {
                n2 = i;
                n = 1;
            }
        }
        if (fptosi2 < 30 && n)
        {
            int n4 = n2 + 81;
            if (n4 >= 81 && n4 < 86)
                return n4;
            return -1;
        }
        int currentUnit2 = self->currentUnit;
        int n5 = currentUnit2 * 5;
        int n6 = int16_t(Member(MonsterSlot, half028, uint32_t(n5 * 80 + self.address + 0x1e3f8))) + 111;
        if (n6 >= 111 && n6 < 121)
            return n6;
        return -1;
    }

    // CMonstorUnit::MoveCheck2(): it calls sceVu0CopyVector, sceVu0Normalize, DistVector, sceVu0InnerProduct.
    DC_FUNCTION(0x1dcdd0, "MoveCheck2__12CMonstorUnitFv", void, CMonstorUnit_MoveCheck2, (Pointer<CMonstorUnit> self))
    {
        Frame<0xc0> frame;
        sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
        Pointer<MonsterModel> monsterModel(self.address + self->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x60));
        int currentUnit = self->currentUnit;
        int n = currentUnit * 5;
        int n2 = n * 80 + self.address;
        Float x = asFloat(Pointer<FVector>(frame + 0x60)->x);
        Pointer<FVector>(frame + 0x50)->x = (x + asFloat(Member(MonsterSlot, dirX, uint32_t(n2 + 0x1e430))) * asFloat(Member(MonsterSlot, move, uint32_t(n2 + 0x1e450)))).bits;
        int currentUnit2 = self->currentUnit;
        int n3 = currentUnit2 * 5;
        int n4 = n3 * 80 + self.address;
        int n5 = frame + 0x54;
        Member(FVector, y, uint32_t(n5)) = (asFloat(Member(FVector, y, frame + 0x64)) + asFloat(Member(MonsterSlot, dirY, uint32_t(n4 + 0x1e434))) * asFloat(Member(MonsterSlot, move, uint32_t(n4 + 0x1e450)))).bits;
        int currentUnit3 = self->currentUnit;
        int n6 = currentUnit3 * 5;
        int n7 = n6 * 80 + self.address;
        int n8 = frame + 0x68;
        Float z = asFloat(Member(FVector, z, uint32_t(n8)));
        int n9 = frame + 0x58;
        Member(FVector, z, uint32_t(n9)) = (z + asFloat(Member(MonsterSlot, dirZ, uint32_t(n7 + 0x1e438))) * asFloat(Member(MonsterSlot, move, uint32_t(n7 + 0x1e450)))).bits;
        Pointer<FVector>(frame + 0x80)->x = (asFloat(Pointer<FVector>(frame + 0x50)->x) - x).bits;
        Member(FVector, y, frame + 0x84) = 0;
        Member(FVector, z, frame + 0x88) = (asFloat(Member(FVector, z, uint32_t(n9))) - z).bits;
        Member(FVector, w, frame + 0x8c) = Float(1.0f).bits;
        int n10 = frame + 0x80;
        sceVu0Normalize(n10, n10);
        int currentUnit4 = self->currentUnit;
        int n11 = currentUnit4 * 5;
        sceVu0Normalize(frame + 0x70, self.address + n11 * 80 + 0x1e430);
        sceVu0CopyVector(frame + 0xa0, frame + 0x40);
        sceVu0CopyVector(frame + 0xb0, frame + 0x50);
        Member(FVector, y, frame + 0xa4) = Float(1.0f).bits;
        Member(FVector, y, frame + 0xb4) = Float(1.0f).bits;
        Float distVector2 = DistVector2(frame + 0xa0, frame + 0xb0);
        int currentUnit5 = self->currentUnit;
        int n12 = currentUnit5 * 5;
        if (distVector2 > 6.0f + asFloat(Member(MonsterSlot, radius, uint32_t(n12 * 80 + self.address + 0x1e414))))
            return;
        if (asFloat(Member(FVector, y, uint32_t(n5))) >= 18.0f + asFloat(Member(FVector, y, frame + 0x44)))
            return;
        Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x40)->x) - asFloat(Pointer<FVector>(frame + 0x60)->x)).bits;
        Member(FVector, z, frame + 0x98) = (asFloat(Member(FVector, z, frame + 0x48)) - asFloat(Member(FVector, z, uint32_t(n8)))).bits;
        Member(FVector, y, frame + 0x94) = 0;
        Member(FVector, w, frame + 0x9c) = Float(1.0f).bits;
        int n13 = frame + 0x90;
        sceVu0Normalize(n13, n13);
        if (sceVu0InnerProduct(frame + 0x80, frame + 0x90) <= 0.0f)
            return;
        int currentUnit6 = self->currentUnit;
        int n14 = currentUnit6 * 5;
        Member(MonsterSlot, dirX, uint32_t(n14 * 80 + self.address + 0x1e430)) = 0;
        int currentUnit7 = self->currentUnit;
        int n15 = currentUnit7 * 5;
        Member(MonsterSlot, dirY, uint32_t(n15 * 80 + self.address + 0x1e434)) = 0;
        int currentUnit8 = self->currentUnit;
        int n16 = currentUnit8 * 5;
        Member(MonsterSlot, dirZ, uint32_t(n16 * 80 + self.address + 0x1e438)) = 0;
        int currentUnit9 = self->currentUnit;
        int n17 = currentUnit9 * 5;
        Member(MonsterSlot, move, uint32_t(n17 * 80 + self.address + 0x1e450)) = 0;
    }

    // CMonstorUnit::MoveChecMonster(): it calls sceVu0Normalize, sceVu0CopyVector, DistVector, sceVu0InnerProduct.
    DC_FUNCTION(0x1dd140, "MoveChecMonster__12CMonstorUnitFv", void, CMonstorUnit_MoveChecMonster, (Pointer<CMonstorUnit> self))
    {
        Frame<0xe0> frame;
        Pointer<MonsterModel> monsterModel(self.address + self->currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x80));
        int currentUnit = self->currentUnit;
        int n = currentUnit * 5;
        int n2 = n * 80 + self.address;
        Float x = asFloat(Pointer<FVector>(frame + 0x80)->x);
        Pointer<FVector>(frame + 0x70)->x = (x + asFloat(Member(MonsterSlot, dirX, uint32_t(n2 + 0x1e430))) * asFloat(Member(MonsterSlot, move, uint32_t(n2 + 0x1e450)))).bits;
        int currentUnit2 = self->currentUnit;
        int n3 = currentUnit2 * 5;
        int n4 = n3 * 80 + self.address;
        int n5 = frame + 0x74;
        Member(FVector, y, uint32_t(n5)) = (asFloat(Member(FVector, y, frame + 0x84)) + asFloat(Member(MonsterSlot, dirY, uint32_t(n4 + 0x1e434))) * asFloat(Member(MonsterSlot, move, uint32_t(n4 + 0x1e450)))).bits;
        int currentUnit3 = self->currentUnit;
        int n6 = currentUnit3 * 5;
        int n7 = n6 * 80 + self.address;
        int n8 = frame + 0x88;
        Float z = asFloat(Member(FVector, z, uint32_t(n8)));
        int n9 = frame + 0x78;
        Member(FVector, z, uint32_t(n9)) = (z + asFloat(Member(MonsterSlot, dirZ, uint32_t(n7 + 0x1e438))) * asFloat(Member(MonsterSlot, move, uint32_t(n7 + 0x1e450)))).bits;
        Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) - x).bits;
        Member(FVector, y, frame + 0xa4) = 0;
        Member(FVector, z, frame + 0xa8) = (asFloat(Member(FVector, z, uint32_t(n9))) - z).bits;
        Member(FVector, w, frame + 0xac) = Float(1.0f).bits;
        int n10 = frame + 0xa0;
        sceVu0Normalize(n10, n10);
        int currentUnit4 = self->currentUnit;
        int n11 = currentUnit4 * 5;
        sceVu0Normalize(frame + 0x90, self.address + n11 * 80 + 0x1e430);
        sceVu0CopyVector(frame + 0xd0, frame + 0x70);
        Member(FVector, y, frame + 0xd4) = Float(1.0f).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            int n12 = i * 5;
            int n13 = n12 * 80;
            if (Pointer<MonsterSlot>(n13 + self.address + 0x1e3d0)->state == 2 && i != self->currentUnit)
            {
                Pointer<MonsterModel> monsterModel2(self.address + i * 13584 + 0x1fcd0);
                callAt<void>(Pointer<CCharacterVtbl>(monsterModel2->charas[0].vtable)->getPositionPtr, int(monsterModel2.address), int(frame + 0x60));
                sceVu0CopyVector(frame + 0xc0, frame + 0x60);
                Member(FVector, y, frame + 0xc4) = Float(1.0f).bits;
                Float distVector2 = DistVector2(frame + 0xc0, frame + 0xd0);
                int currentUnit5 = self->currentUnit;
                int n14 = currentUnit5 * 5;
                Float collisionWidth = asFloat(Member(MonsterSlot, collisionWidth, uint32_t(n13 + self.address + 0x1e418)));
                if (distVector2 <= collisionWidth + asFloat(Member(MonsterSlot, collisionWidth, uint32_t(n14 * 80 + self.address + 0x1e418))) && asFloat(Member(FVector, y, uint32_t(n5))) < asFloat(Member(FVector, y, frame + 0x64)) + 2.0f * collisionWidth)
                {
                    Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) - asFloat(Pointer<FVector>(frame + 0x80)->x)).bits;
                    Member(FVector, z, frame + 0xb8) = (asFloat(Member(FVector, z, frame + 0x68)) - asFloat(Member(FVector, z, uint32_t(n8)))).bits;
                    Member(FVector, y, frame + 0xb4) = 0;
                    Member(FVector, w, frame + 0xbc) = Float(1.0f).bits;
                    int n15 = frame + 0xb0;
                    sceVu0Normalize(n15, n15);
                    if (sceVu0InnerProduct(frame + 0xa0, frame + 0xb0) > 0.0f)
                        break;
                }
            }
            i++;
        }
        int currentUnit6 = self->currentUnit;
        int n16 = currentUnit6 * 5;
        Member(MonsterSlot, dirX, uint32_t(n16 * 80 + self.address + 0x1e430)) = 0;
        int currentUnit7 = self->currentUnit;
        int n17 = currentUnit7 * 5;
        Member(MonsterSlot, dirY, uint32_t(n17 * 80 + self.address + 0x1e434)) = 0;
        int currentUnit8 = self->currentUnit;
        int n18 = currentUnit8 * 5;
        Member(MonsterSlot, dirZ, uint32_t(n18 * 80 + self.address + 0x1e438)) = 0;
        int currentUnit9 = self->currentUnit;
        int n19 = currentUnit9 * 5;
        Member(MonsterSlot, move, uint32_t(n19 * 80 + self.address + 0x1e450)) = 0;
    }

    // CMonstorUnit::CleanViewMonstor(int): a leaf (no calls).
    DC_FUNCTION(0x1df9f0, "CleanViewMonstor__12CMonstorUnitFi", void, CMonstorUnit_CleanViewMonstor, (Pointer<CMonstorUnit> self, int a1))
    {
        int i = 0;
        int n4;
        int n5;
        int n6;
        int n7;
        int n8;
        for (;;)
        {
            if (i >= 16)
            {
                self->uraDungeon = a1;
                self->liveCount = 0;
                return;
            }
            loopTurned();
            int n = i << 2;
            int n2 = n + i;
            int n3 = n2 * 80 + self.address;
            Pointer<MonsterSlot>(n3 + 0x1e3d0)->state = -1;
            Member(MonsterSlot, timer08, uint32_t(n3 + 0x1e3d8)) = 0;
            Member(MonsterSlot, timer0C, uint32_t(n3 + 0x1e3dc)) = 0;
            Member(MonsterSlot, bin2, uint32_t(n3 + 0x1e3e0)) = 0;
            Member(MonsterSlot, timer14, uint32_t(n3 + 0x1e3e4)) = 0;
            Member(MonsterSlot, polyCount, uint32_t(n3 + 0x1e420)) = 0;
            Member(MonsterSlot, dirZ, uint32_t(n3 + 0x1e438)) = 0;
            Member(MonsterSlot, dirY, uint32_t(n3 + 0x1e434)) = 0;
            Member(MonsterSlot, dirX, uint32_t(n3 + 0x1e430)) = 0;
            Member(MonsterSlot, lookAtZ, uint32_t(n3 + 0x1e448)) = 0;
            Member(MonsterSlot, lookAtY, uint32_t(n3 + 0x1e444)) = 0;
            Member(MonsterSlot, lookAtX, uint32_t(n3 + 0x1e440)) = 0;
            Member(MonsterSlot, move, uint32_t(n3 + 0x1e450)) = 0;
            Member(MonsterSlot, rotation, uint32_t(n3 + 0x1e454)) = 0;
            Member(MonsterSlot, fall, uint32_t(n3 + 0x1e458)) = 1;
            Member(MonsterSlot, radius, uint32_t(n3 + 0x1e414)) = Float(13.0f).bits;
            Member(MonsterSlot, collisionWidth, uint32_t(n3 + 0x1e418)) = Float(13.0f).bits;
            Member(MonsterSlot, half094, uint32_t(n3 + 0x1e464)) = 0;
            Member(MonsterSlot, muteki, uint32_t(n3 + 0x1e468)) = 0;
            Member(MonsterSlot, dropItem2, uint32_t(n3 + 0x1e470)) = 65535;
            Member(MonsterSlot, clipLevel, uint32_t(n3 + 0x1e474)) = Float(300.0f).bits;
            Member(MonsterSlot, colOff, uint32_t(n3 + 0x1e478)) = 0;
            Member(MonsterSlot, shot, uint32_t(n3 + 0x1e47c)) = 65535;
            Member(MonsterSlot, shot2, uint32_t(n3 + 0x1e47e)) = 65535;
            Member(MonsterSlot, hitDmgVol, uint32_t(n3 + 0x1e490)) = -1;
            Member(MonsterSlot, shadowLen, uint32_t(n3 + 0x1e49c)) = Float(1.0f).bits;
            Member(MonsterSlot, lockOnTrg, uint32_t(n3 + 0x1e4cc)) = 0;
            Member(MonsterSlot, lockOnWidth, uint32_t(n3 + 0x1e4e0)) = Float(1.0f).bits;
            Member(MonsterSlot, lockOnHeight, uint32_t(n3 + 0x1e4e4)) = Float(1.0f).bits;
            Member(MonsterSlot, lockOnDist, uint32_t(n3 + 0x1e4e8)) = Float(120.0f).bits;
            Member(MonsterSlot, lockOnSw, uint32_t(n3 + 0x1e4ec)) = 1;
            Member(MonsterSlot, mimicState, uint32_t(n3 + 0x1e4a4)) = 65535;
            Member(MonsterSlot, stealItem, uint32_t(n3 + 0x1e4a8)) = 65535;
            Member(MonsterSlot, dropItem, uint32_t(n3 + 0x1e40c)) = 0;
            Member(MonsterSlot, half0F6, uint32_t(n3 + 0x1e4c6)) = 65535;
            Member(MonsterSlot, half0F8, uint32_t(n3 + 0x1e4c8)) = 0;
            Member(MonsterSlot, alphaNow, uint32_t(n3 + 0x1e4f0)) = Float(128.0f).bits;
            Member(MonsterSlot, alpha, uint32_t(n3 + 0x1e4f4)) = 0;
            Member(MonsterSlot, alphaWait, uint32_t(n3 + 0x1e4f8)) = 0;
            Member(MonsterSlot, pallet, uint32_t(n3 + 0x1e534)) = 0;
            Member(MonsterSlot, gravity, uint32_t(n3 + 0x1e4a6)) = 0;
            Member(MonsterSlot, tintOn, uint32_t(n3 + 0x1e530)) = 0;
            Member(MonsterSlot, half0F4, uint32_t(n3 + 0x1e4c4)) = 0;
            Member(MonsterSlot, woken, uint32_t(n3 + 0x1e4b8)) = 0;
            Member(MonsterSlot, partCount, uint32_t(n3 + 0x1e484)) = 0;
            Member(MonsterSlot, shadowOn, uint32_t(n3 + 0x1e4a0)) = 1;
            Member(MonsterSlot, shadowFlag, uint32_t(n3 + 0x1e4a2)) = 1;
            Member(MonsterSlot, vec170.x, uint32_t(n3 + 0x1e540)) = 0;
            Member(MonsterSlot, vec170.y, uint32_t(n3 + 0x1e544)) = 0;
            Member(MonsterSlot, vec170.z, uint32_t(n3 + 0x1e548)) = 0;
            Member(MonsterSlot, vec170.w, uint32_t(n3 + 0x1e54c)) = Float(1.0f).bits;
            Member(MonsterSlot, push, uint32_t(n3 + 0x1e550)) = 0;
            Member(MonsterSlot, pushDecel, uint32_t(n3 + 0x1e554)) = 0;
            Member(MonsterSlot, pushScale, uint32_t(n3 + 0x1e558)) = Float(1.0f).bits;
            Pointer<CMonstorUnit> monstorUnit(n + self.address);
            monstorUnit->word50[0] = 0;
            Pointer<CDataAlloc2> allocs(monstorUnit->allocs[0]);
            if (allocs)
                allocs->used = 0;
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                n4 = i * 9;
                n5 = (i2 << 2) + (n4 * 144 + self.address);
                Element(MonsterUnitWork, used, uint32_t(n5 + 0x55450)) = 0;
                Element(MonsterUnitWork, frameFrom, uint32_t(n5 + 0x553d0)) = 0;
            }
            for (int i3 = 0; turn(i3 < 16); i3++)
                Element(DamageCols, used, uint32_t((i3 << 2) + (i * 848 + self.address) + 0x5a650)) = 0;
            for (int i4 = 0; turn(i4 < 12); i4++)
            {
                n6 = i * 352 + self.address;
                n7 = (i4 << 2) + n6;
                Element(MoveCols, frame, uint32_t(n7 + 0x5d910)) = 0;
                Element(MoveCols, used, uint32_t(n7 + 0x5d970)) = 0;
                Member(MoveCols, count, uint32_t(n6 + 0x5d9a0)) = 0;
            }
            for (int i5 = 0; turn(i5 < 16); i5++)
            {
                n8 = (i5 << 2) + (i * 272 + self.address);
                Element(MonsterSounds, frameSe, uint32_t(n8 + 0x5eed0)) = -1;
                Element(MonsterSounds, frameWait, uint32_t(n8 + 0x5ef10)) = 0;
            }
            Member(MonsterSounds, loopSe, uint32_t(i * 272 + self.address + 0x5ef5c)) = -1;
            int n9 = i * 48 + self.address;
            Member(MonsterShot, frame, uint32_t(n9 + 0x5ff70)) = 0;
            Member(MonsterShot, state, uint32_t(n9 + 0x5ff74)) = 0;
            Member(MonsterShot, frame, uint32_t(n9 + 0x60270)) = 0;
            Member(MonsterShot, state, uint32_t(n9 + 0x60274)) = 0;
            i++;
        }
    }
}
