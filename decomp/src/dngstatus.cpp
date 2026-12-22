// CDngStatusData, the save data's dungeon status (save_data + 0x540C): the party, its items, weapons and Atlas,
// the floor, the kills; and two of CUserStatus's event flags. Its accessors and small setters.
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CDngStatusData::SetNowFloor(int): the floor set.
    DC_FUNCTION(0x1bd900, "SetNowFloor__14CDngStatusDataFi", void, CDngStatusData_SetNowFloor, (Pointer<CDngStatusData> self, int a1))
    {
        self->lastFloor = self->floor;
        self->floor = a1;
        Pointer<CDngStatusData> dngStatusData(int8_t(self->dungeon) + self.address);
        int n = dngStatusData.address + 17087;
        if (int8_t(dngStatusData->deepestFloors[0]) >= a1)
            return;
        Element(CDngStatusData, deepestFloors, uint32_t(n)) = a1;
    }

    // void CDngStatusData::SetDead(): the party marked dead.
    DC_FUNCTION(0x1beef0, "SetDead__14CDngStatusDataFv", void, CDngStatusData_SetDead, (Pointer<CDngStatusData> self))
    {
        self->money = uint32_t(self->money) >> 1;
    }

    // void CDngStatusData::ClearDeamonShaft(): the Demon Shaft's state cleared.
    DC_FUNCTION(0x1be050, "ClearDeamonShaft__14CDngStatusDataFv", void, CDngStatusData_ClearDeamonShaft, (Pointer<CDngStatusData> self))
    {
        self->deepestFloors[6] = 255;
    }

    // void CDngStatusData::SetResLimmitZone(): the restriction zone set.
    DC_FUNCTION(0x1bef10, "SetResLimmitZone__14CDngStatusDataFv", void, CDngStatusData_SetResLimmitZone, (Pointer<CDngStatusData> self))
    {
        int dungeon = int8_t(self->dungeon);
        int n = (dungeon << 2) + dungeon;
        int limitZones = int8_t(Pointer<CDngStatusData>(int8_t(self->floor) + n + (n << 2) + self.address)->limitZones[0]);
        if (limitZones == -1)
            return;
        self->limitZone = limitZones;
    }

    // void CDngStatusData::AddKills(): a kill counted.
    DC_FUNCTION(0x1bf700, "AddKills__14CDngStatusDataFv", void, CDngStatusData_AddKills, (Pointer<CDngStatusData> self))
    {
        int dungeon = int8_t(self->dungeon);
        int n = (dungeon << 2) + dungeon;
        Pointer<CDngStatusData> dngStatusData((int8_t(self->floor) << 1) + (((n + (n << 2)) << 3) + self.address));
        dngStatusData->floorKills[0]++;
    }

    // int CDngStatusData::ChkKills(int, int): a kill count.
    DC_FUNCTION(0x1bf740, "ChkKills__14CDngStatusDataFii", int, CDngStatusData_ChkKills, (int self, int a1, int a2))
    {
        int n = (a1 << 2) + a1;
        return int16_t(*Pointer<uint16_t>((a2 << 1) + (((n + (n << 2)) << 3) + self) + 15512));
    }

    // int CDngStatusData::GetLiveUnit(): the characters alive.
    DC_FUNCTION(0x1bdcf0, "GetLiveUnit__14CDngStatusDataFv", int, CDngStatusData_GetLiveUnit, (Pointer<CDngStatusData> self))
    {
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int8_t(self->partySize))
                return i;
            loopTurned();
            if (int16_t(self->hp[i2]) > 0)
                i++;
            i2++;
        }
    }

    // int CDngStatusData::LostItem(int): an item taken away.
    DC_FUNCTION(0x1bdb60, "LostItem__14CDngStatusDataFi", int, CDngStatusData_LostItem, (int self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 103)
                return -1;
            loopTurned();
            Pointer<CDngStatusData> dngStatusData((i << 1) + self);
            int n = dngStatusData.address + 17262;
            if (int16_t(dngStatusData->items[0]) == a1)
            {
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
                dngStatusData->itemCounts[0] = 0;
                return i;
            }
            i++;
        }
    }

    // int CDngStatusData::CheckActItemSlot(int): an item's active slot, -1 if none.
    DC_FUNCTION(0x1be460, "CheckActItemSlot__14CDngStatusDataFi", int, CDngStatusData_CheckActItemSlot, (Pointer<CDngStatusData> self, int a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return -1;
            loopTurned();
            if (int16_t(self->slotItems[i]) == a1)
                return i;
            i++;
        }
    }

    // int CDngStatusData::CheckDefaultWeapon(int): whether a weapon is a default one.
    DC_FUNCTION(0x1be4b0, "CheckDefaultWeapon__14CDngStatusDataFi", int, CDngStatusData_CheckDefaultWeapon, (int self, int a1))
    {
        int weaponSlots = int8_t(Pointer<CDngStatusData>(a1 + self)->weaponSlots[0]);
        if (*Pointer<uint32_t>((a1 << 2) + 0x26b530) == int16_t(Pointer<WeaponHave>((((weaponSlots << 5) - weaponSlots) << 3) + (a1 * 2728 + self) + 17676)->weaponId))
            return 0;
        return 1;
    }

    // int CDngStatusData::CheckWeaponUser(int): a weapon's user.
    DC_FUNCTION(0x1bded0, "CheckWeaponUser__14CDngStatusDataFi", int, CDngStatusData_CheckWeaponUser, (int self, int a1))
    {
        int n = -1;
        if (a1 >= 257 && a1 < 299)
            n = 0;
        if (a1 >= 299 && a1 < 314)
            n = 1;
        if (a1 >= 314 && a1 < 331)
            n = 2;
        if (a1 >= 331 && a1 < 347)
            n = 3;
        if (a1 >= 347 && a1 < 363)
            n = 4;
        if (a1 < 363)
            return n;
        if (a1 < 377)
            return 5;
        return n;
    }

    // int CDngStatusData::CheckWeaponRot(int): a weapon's user's turn (CheckWeaponUser).
    DC_FUNCTION(0x1bdf90, "CheckWeaponRot__14CDngStatusDataFi", int, CDngStatusData_CheckWeaponRot, (int self, int a1))
    {
        int weaponUser = CDngStatusData_CheckWeaponUser(self, a1);
        if (weaponUser == -1)
            return -1;
        if (a1 < 257)
            return -1;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 10)
                return i;
            loopTurned();
            if (int16_t(Pointer<WeaponHave>((((i2 << 5) - i2) << 3) + (weaponUser * 2728 + self) + 17676)->weaponId) >= 257)
                i++;
            i2++;
        }
    }

    // int CDngStatusData::GetAtraNum(int, int): the Atlas got on a floor.
    DC_FUNCTION(0x1bf770, "GetAtraNum__14CDngStatusDataFii", int, CDngStatusData_GetAtraNum, (Pointer<CDngStatusData> self, int a1, int a2))
    {
        if (a1 == 6)
            return 0;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 8)
                return i;
            loopTurned();
            if (self->atlaSlots[a1 * 320 + (a2 * 8 + i2)] == 0xfffffffd)
                i++;
            i2++;
        }
    }

    // int CDngStatusData::GetMaxAtraNum(int, int): the Atlas on a floor.
    DC_FUNCTION(0x1bf7f0, "GetMaxAtraNum__14CDngStatusDataFii", int, CDngStatusData_GetMaxAtraNum, (Pointer<CDngStatusData> self, int a1, int a2))
    {
        if (a1 == 6)
            return 0;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 8)
                return i;
            loopTurned();
            if (self->atlaSlots[a1 * 320 + (a2 * 8 + i2)] != 0xffffffff)
                i++;
            i2++;
        }
    }

    // int CDngStatusData::SetGetAtra(int, int, int): an Atla marked got.
    DC_FUNCTION(0x1bf870, "SetGetAtra__14CDngStatusDataFiii", int, CDngStatusData_SetGetAtra, (int self, int a1, int a2, int a3))
    {
        if (a1 == 6)
            return 0;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return -1;
            loopTurned();
            Pointer<CDngStatusData> dngStatusData((i << 2) + ((a2 << 5) + ((((a1 << 2) + a1) << 8) + self)));
            int n = dngStatusData.address + 632;
            if (dngStatusData->atlaSlots[0] == 0xffffffff)
            {
                Element(CDngStatusData, atlaSlots, uint32_t(n)) = a3;
                return i;
            }
            i++;
        }
    }

    // void CDngStatusData::SetCopyAtraList(int, int, int *): a floor's Atla list copied.
    DC_FUNCTION(0x1bf8f0, "SetCopyAtraList__14CDngStatusDataFiiPi", void, CDngStatusData_SetCopyAtraList, (int self, int a1, int a2, int a3))
    {
        if (a1 == 6)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            int n = i << 2;
            *Pointer<uint32_t>(a3 + n) = Pointer<CDngStatusData>(n + self)->atlaSlots[a1 * 320 + a2 * 8];
            i++;
        }
    }

    // int CUserStatus::ChkEventFlag(int): a character's event flag (printed when out of range).
    DC_FUNCTION(0x1bdac0, "ChkEventFlag__11CUserStatusFi", int, CUserStatus_ChkEventFlag, (int self, int a1))
    {
        if (a1 >= 0 || a1 < 51)
            return int8_t(Pointer<CDngStatusData>(a1 + self)->eventFlags[0]);
        at_104698(0x29bd90);
        return 0;
    }

    // void CUserStatus::ClearEventFlag(): a character's event flags cleared.
    DC_FUNCTION(0x1bdb20, "ClearEventFlag__11CUserStatusFv", void, CUserStatus_ClearEventFlag, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 50)
                return;
            loopTurned();
            Pointer<CDngStatusData>(i + self)->eventFlags[0] = 0;
            i++;
        }
    }

    // void CDngStatusData::Initialize(): the dungeon status set up: the party, the first items, the restriction zones.
    DC_FUNCTION(0x1bf340, "Initialize__14CDngStatusDataFv", void, CDngStatusData_Initialize, (Pointer<CDngStatusData> self))
    {
        Frame<0x80> frame;
        self->dungeon = 255;
        self->byte01 = 0;
        self->floor = 255;
        self->lastFloor = 255;
        self->chara = 0;
        self->partySize = 1;
        int n = frame + 0x20;
        uint64_t chara45 = charaFirstWeapon().chara45;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26b550);
        *Pointer<uint64_t>(n + 16) = chara45;
        int n2 = frame + 0x40;
        uint64_t chara452 = charaStatusInit6().chara45;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x26b570);
        *Pointer<uint64_t>(n2 + 16) = chara452;
        int n3 = frame + 0x60;
        uint64_t chara453 = charaStatusInit4348().chara45;
        *Pointer<Quad>(n3) = *Pointer<Quad>(0x26b590);
        *Pointer<uint64_t>(n3 + 16) = chara453;
        for (int i = 0; turn(i < 6); i++)
        {
            int n4 = i << 2;
            Pointer<DngStatusInitFrame> dngStatusInitFrame(n4 + (frame + 0));
            int startHp = int16_t(dngStatusInitFrame->startHp[0]);
            Pointer<CDngStatusData> dngStatusData((i << 1) + self.address);
            dngStatusData->hpMax[0] = startHp;
            dngStatusData->hp[0] = startHp;
            Pointer<CDngStatusData> dngStatusData2(n4 + self.address);
            dngStatusData2->defense[0] = dngStatusInitFrame->startDefense[0];
            dngStatusData2->statusErrors[0] = 0;
            dngStatusData->statusTimers[0] = 0;
            Pointer<CDngStatusData>(i + self.address)->weaponSlots[0] = 255;
            for (int i2 = 0; turn(i2 < 11); i2++)
                Pointer<WeaponHave>((((i2 << 5) - i2) << 3) + (i * 2728 + self.address) + 17676)->weaponId = 65535;
            Pointer<CDngStatusData> dngStatusData3(n4 + self.address);
            dngStatusData3->waterMax[0] = Float(30.0f).bits;
            dngStatusData3->water[0] = Float(30.0f).bits;
            dngStatusData3->specialSkills[0] = 0;
        }
        self->weaponSlots[0] = 0;
        CDngStatusData_GetItem(self, 258, 0);
        self->gotItemEE = 0;
        self->minimapMode = 1;
        self->stockFull = 0;
        for (int i3 = 0; turn(i3 < 7); i3++)
            Pointer<CDngStatusData>(i3 + self.address)->deepestFloors[0] = 255;
        int n5;
        for (int i4 = 0; turn(i4 < 6); i4++)
        {
            for (int i5 = 0; turn(i5 < 100); i5++)
            {
                n5 = (i4 << 2) + i4;
                self->floorKills[n5 * 20 + i5] = 0;
            }
        }
        int n6;
        for (int i6 = 0; turn(i6 < 6); i6++)
        {
            for (int i7 = 0; turn(i7 < 25); i7++)
            {
                n6 = (i6 << 2) + i6;
                Pointer<CDngStatusData>(i7 + n6 + (n6 << 2) + self.address)->limitZones[0] = 255;
            }
        }
        CDngStatusData_InitResLimmitZone(self);
        int i10;
        for (int i8 = 0; turn(i8 < 6); i8++)
        {
            for (int i9 = 0; turn(i9 < 40); i9++)
            {
                for (i10 = 0; turn(i10 < 8); i10++)
                    self->atlaSlots[i8 * 320 + (i9 * 8 + i10)] = -1;
            }
        }
        int n7;
        for (int i11 = 0; turn(i11 < 6); i11++)
        {
            for (int i12 = 0; turn(i12 < 100); i12++)
            {
                n7 = (i11 << 4) - i11;
                Pointer<AtlaKind>((((i12 << 1) + i12) << 2) + (((n7 + (n7 << 2)) << 4) + self.address) + 8312)->id = -1;
            }
        }
        self->money = 0;
        int n8 = self.address + 17248;
        self->packSize = 50;
        self->slotItems[0] = 65535;
        self->slotItems[1] = 65535;
        self->slotItems[2] = 65535;
        for (int i13 = 0; turn(i13 < 103); i13++)
        {
            int n9 = (i13 << 1) + n8;
            Element(CDngStatusData, items, uint32_t(n9 + 14)) = 65535;
            Element(CDngStatusData, itemCounts, uint32_t(n9 + 220)) = 0;
        }
        int i14 = 0;
        for (;;)
        {
            if (i14 >= 43)
                return;
            loopTurned();
            Pointer<AttachList>((i14 << 5) + self.address + 34044)->itemId = 65535;
            i14++;
        }
    }

    // void CDngStatusData::InitResLimmitZone(): the restriction zones drawn (rand).
    DC_FUNCTION(0x1bef60, "InitResLimmitZone__14CDngStatusDataFv", void, CDngStatusData_InitResLimmitZone, (int self))
    {
        int n;
        for (int i = 0; turn(i < 3); i++)
        {
            int fptosi2 = fptosi(15.0f * Float(at_1046f8()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f) >= 50)
                n = 10;
            else
                n = 11;
            Pointer<CDngStatusData>(fptosi2 + self)->limitZones[25] = n;
        }
        int n2;
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            int fptosi3 = fptosi(16.0f * Float(at_1046f8()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f) >= 50)
                n2 = 10;
            else
                n2 = 11;
            Pointer<CDngStatusData>(fptosi3 + self)->limitZones[50] = n2;
        }
        int n3;
        for (int i3 = 0; turn(i3 < 3); i3++)
        {
            int fptosi4 = fptosi(16.0f * Float(at_1046f8()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f) >= 50)
                n3 = 10;
            else
                n3 = 11;
            Pointer<CDngStatusData>(fptosi4 + self)->limitZones[75] = n3;
        }
        int n4;
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            int fptosi5 = fptosi(14.0f * Float(at_1046f8()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f) >= 50)
                n4 = 10;
            else
                n4 = 11;
            Pointer<CDngStatusData>(fptosi5 + self)->limitZones[100] = n4;
        }
        int i5 = 0;
        int n5;
        for (;;)
        {
            if (i5 >= 4)
                return;
            loopTurned();
            int fptosi6 = fptosi(23.0f * Float(at_1046f8()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f) >= 50)
                n5 = 10;
            else
                n5 = 11;
            Pointer<CDngStatusData>(fptosi6 + self)->limitZones[125] = n5;
            i5++;
        }
    }

    // int CDngStatusData::SearchItemIndexNo(int): an item's index in the bag, -1 if none.
    DC_FUNCTION(0x1bd940, "SearchItemIndexNo__14CDngStatusDataFi", int, CDngStatusData_SearchItemIndexNo, (Pointer<CDngStatusData> self, int a1))
    {
        if (a1 >= 132 && a1 < 257)
        {
            for (int i = 0; turn(i < 3); i++)
            {
                if (int16_t(self->slotItems[i]) == a1)
                    return i;
            }
        }
        if (a1 >= 132 && a1 < 257)
        {
            for (int i2 = 0; turn(i2 < int8_t(self->packSize)); i2++)
            {
                if (int16_t(self->items[i2]) == a1)
                    return i2;
            }
        }
        if (a1 >= 81 && a1 < 132)
        {
            for (int i3 = 0; turn(i3 < 40); i3++)
            {
                if (int16_t(Pointer<AttachList>((i3 << 5) + self.address + 34044)->itemId) == a1)
                    return i3;
            }
        }
        if (a1 >= 257)
        {
            for (int i4 = 0; turn(i4 < int8_t(self->partySize)); i4++)
            {
                for (int i5 = 0; turn(i5 < 10); i5++)
                {
                    if (int16_t(Pointer<WeaponHave>((((i5 << 5) - i5) << 3) + (i4 * 2728 + self.address) + 17676)->weaponId) == a1)
                        return i5;
                }
            }
        }
        return -1;
    }

    // int CDngStatusData::CheckItemGet(int): whether an item fits in the bag.
    DC_FUNCTION(0x1bdd40, "CheckItemGet__14CDngStatusDataFi", int, CDngStatusData_CheckItemGet, (Pointer<CDngStatusData> self, int a1))
    {
        if (uint32_t(a1 - 233) < 2 || a1 == 238)
            return 0;
        if (a1 >= 132 && a1 < 257)
        {
            int i = 0;
            for (int i2 = 0; turn(i2 < 100); i2++)
            {
                int items = int16_t(self->items[i2]);
                if (items >= 132 && items < 257)
                    i++;
            }
            for (int i3 = 0; turn(i3 < 3); i3++)
            {
                Pointer<CDngStatusData> dngStatusData((i3 << 1) + self.address);
                if (int16_t(dngStatusData->slotItems[0]) != -1)
                    i += int16_t(dngStatusData->slotCounts[0]);
            }
            if (i >= int8_t(self->packSize))
                return 1;
        }
        if (a1 < 81)
            return 0;
        if (a1 >= 132)
            return 0;
        int i4 = 0;
        for (int i5 = 0; turn(i5 < 40); i5++)
        {
            int itemId = int16_t(Pointer<AttachList>((i5 << 5) + self.address + 34044)->itemId);
            if (itemId >= 81 && itemId < 132)
                i4++;
        }
        if (i4 < 40)
            return 0;
        return 2;
    }

    // int CDngStatusData::GetItem(int, int): an item got: an item, weapon or attachment copied in (printed if none
    // fits).
    DC_FUNCTION(0x1be060, "GetItem__14CDngStatusDataFii", int, CDngStatusData_GetItem, (Pointer<CDngStatusData> self, int a1, int a2))
    {
        int i, n, n2, i2, i3, i4, itemDataToHaveCopy, i5, n3, i6;
        int i7, i8, itemId, n4, i9, n5, n6, i10, i11;
        Pointer<CDngStatusData> dngStatusData, dngStatusData2, dngStatusData3;
        Pointer<AttachList> attachList;
        Pointer<WeaponHave> weaponHave;
        at_104698(0x29bda0);
        if (a1 >= 132 && a1 < 257)
        {
            i = 0;
            for (;;)
            {
                if (i >= 103)
                    goto L1;
                loopTurned();
                n = i << 1;
                dngStatusData = Pointer<CDngStatusData>(n + self.address);
                n2 = dngStatusData.address + 17262;
                if (int16_t(dngStatusData->items[0]) < 132)
                    break;
                i++;
            }
            if (a1 == 238)
            {
                self->gotItemEE = 1;
                return 0;
            }
            i2 = 0;
            for (i3 = 0; turn(i3 < 103); i3++)
            {
                if (int16_t(self->items[i3]) >= 132)
                    i2++;
            }
            for (i4 = 0; turn(i4 < 3); i4++)
            {
                dngStatusData2 = Pointer<CDngStatusData>((i4 << 1) + self.address);
                if (int16_t(dngStatusData2->slotItems[0]) != -1)
                    i2 += int16_t(dngStatusData2->slotCounts[0]);
            }
            if (int8_t(self->packSize) < i2 + 1)
                self->stockFull = 1;
            itemDataToHaveCopy = ItemDataToHaveCopy(a1);
            if (self->stockFull)
            {
                for (i5 = 0; turn(i5 < 3); i5++)
                {
                    dngStatusData3 = Pointer<CDngStatusData>(((int8_t(self->packSize) + i5) << 1) + self.address);
                    n3 = dngStatusData3.address + 17262;
                    if (int16_t(dngStatusData3->items[0]) == -1)
                    {
                        Element(CDngStatusData, items, uint32_t(n3)) = a1;
                        self->itemCounts[int8_t(self->packSize) + i5] = itemDataToHaveCopy;
                        return i;
                    }
                }
            }
            else
            {
                Element(CDngStatusData, items, uint32_t(n2)) = a1;
                Pointer<CDngStatusData>(n + self.address)->itemCounts[0] = itemDataToHaveCopy;
            }
            return i;
        }
    L1:
        if (a1 >= 81 && a1 < 132)
        {
            i6 = 0;
            for (;;)
            {
                if (i6 >= 43)
                    goto L2;
                loopTurned();
                attachList = Pointer<AttachList>((i6 << 5) + self.address + 34044);
                if (int16_t(attachList->itemId) < 81)
                    break;
                i6++;
            }
            attachList->itemId = a1;
            SetAttachMentValue(a1, i6, int16_t(a2), 0);
            i7 = 0;
            for (i8 = 0; turn(i8 < 43); i8++)
            {
                itemId = int16_t(Pointer<AttachList>((i8 << 5) + self.address + 34044)->itemId);
                if (itemId >= 81 && itemId < 132)
                    i7++;
            }
            if (i7 >= 41)
                self->stockFull++;
            return i6;
        }
    L2:
        if (a1 >= 257)
        {
            at_104698(0x29bdc0);
            n4 = int8_t(*Pointer<uint8_t>((((((a1 << 3) + a1) << 1) + a1) << 2) + 0x275a7e));
            i9 = 0;
            for (;;)
            {
                if (i9 >= 11)
                    goto L3;
                loopTurned();
                n5 = n4 * 2728 + self.address;
                weaponHave = Pointer<WeaponHave>(n5 + 17676);
                n6 = ((i9 << 5) - i9) << 3;
                if (int16_t(Pointer<WeaponHave>(weaponHave.address + n6)->weaponId) < 257)
                    break;
                i9++;
            }
            WepDataListToHaveCopy(a1, n5 + n6 + 17676);
            i10 = 0;
            for (i11 = 0; turn(i11 < 10); i11++)
            {
                if (int16_t(weaponHave[i11].weaponId) >= 257)
                    i10++;
            }
            if (i10 >= 10)
                self->stockFull = 1;
            return i9;
        }
    L3:
        return -1;
    }

    // void CDngStatusData::LostGateKey(): the gate key taken away.
    DC_FUNCTION(0x1bdbc0, "LostGateKey__14CDngStatusDataFv", void, CDngStatusData_LostGateKey, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 103)
                return;
            loopTurned();
            Pointer<CDngStatusData> dngStatusData((i << 1) + self);
            int n = dngStatusData.address + 17262;
            if (int16_t(dngStatusData->items[0]) == 195)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            if (int16_t(Element(CDngStatusData, items, uint32_t(n))) == 196)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            if (int16_t(Element(CDngStatusData, items, uint32_t(n))) == 198)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            if (int16_t(Element(CDngStatusData, items, uint32_t(n))) == 201)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            if (int16_t(Element(CDngStatusData, items, uint32_t(n))) == 202)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            if (int16_t(Element(CDngStatusData, items, uint32_t(n))) == 203)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            if (int16_t(Element(CDngStatusData, items, uint32_t(n))) == 204)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            if (int16_t(Element(CDngStatusData, items, uint32_t(n))) == 205)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            if (int16_t(Element(CDngStatusData, items, uint32_t(n))) == 206)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            int items = int16_t(Element(CDngStatusData, items, uint32_t(n)));
            if (items >= 216 && items < 223)
                Element(CDngStatusData, items, uint32_t(n)) = 65535;
            i++;
        }
    }

    // void CDngStatusData::GetAtraData(int, int, int): a floor's Atla data.
    DC_FUNCTION(0x1bf950, "GetAtraData__14CDngStatusDataFiii", void, CDngStatusData_GetAtraData, (int self, int a1, int a2, int a3))
    {
        int i, n, n2, n3, i2, n4, n5, n6;
        Pointer<CDngStatusData> dngStatusData, dngStatusData2;
        if (a1 >= 6)
            return;
        i = 0;
        for (;;)
        {
            if (i >= 8)
                goto L1;
            loopTurned();
            dngStatusData = Pointer<CDngStatusData>((i << 2) + ((a2 << 5) + ((((a1 << 2) + a1) << 8) + self)));
            n = dngStatusData.address + 632;
            if (dngStatusData->atlaSlots[0] == a3)
                break;
            i++;
        }
        Element(CDngStatusData, atlaSlots, uint32_t(n)) = -3;
        n2 = (a1 << 4) - a1;
        n3 = (((a3 << 1) + a3) << 2) + (((n2 + (n2 << 2)) << 4) + self);
        Member(AtlaKind, left, uint32_t(n3 + 8320))--;
        if (Member(AtlaKind, left, uint32_t(n3 + 8320)))
            return;
        Pointer<AtlaKind>(n3 + 8312)->id = -1;
        return;
    L1:
        i2 = 0;
        for (;;)
        {
            if (i2 >= 8)
                return;
            loopTurned();
            dngStatusData2 = Pointer<CDngStatusData>((i2 << 2) + ((a2 << 5) + ((((a1 << 2) + a1) << 8) + self)));
            n4 = dngStatusData2.address + 632;
            if (dngStatusData2->atlaSlots[0] == 0xfffffffe)
                break;
            i2++;
        }
        Element(CDngStatusData, atlaSlots, uint32_t(n4)) = -3;
        n5 = (a1 << 4) - a1;
        n6 = (((a3 << 1) + a3) << 2) + (((n5 + (n5 << 2)) << 4) + self);
        Member(AtlaKind, left, uint32_t(n6 + 8320))--;
        if (Member(AtlaKind, left, uint32_t(n6 + 8320)))
            return;
        Pointer<AtlaKind>(n6 + 8312)->id = -1;
    }

    // void CUserStatus::Init(): a character's status set up, its event flags cleared.
    DC_FUNCTION(0x1bede0, "Init__11CUserStatusFv", void, CUserStatus_Init, (Pointer<CDngStatusData> self))
    {
        for (int i = 0; turn(i < 6); i++)
            self->thirst[i] = 0;
        self->word8B08 = 0;
        self->pickUpShown = 0;
        self->limitZone = -1;
        CUserStatus_ClearEventFlag(self);
        for (int i2 = 0; turn(i2 < 6); i2++)
            self->lifeSteps[i2] = 0;
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 6)
                return;
            loopTurned();
            Pointer<CDngStatusData> dngStatusData((i3 << 2) + self.address);
            dngStatusData->userWords8A8C[0] = 0;
            dngStatusData->userWords8A74[0] = 0;
            self->waterSteps[i3] = 0;
            i3++;
        }
    }

    // void CUserStatus::Step(int): a character's frame: its life and thirst over time (AddNowLife).
    DC_FUNCTION(0x1bea50, "Step__11CUserStatusFi", void, CUserStatus_Step, (Pointer<CDngStatusData> self, int a1))
    {
        if (self->pickUpShown)
            return;
        Float f = asFloat(*Pointer<uint32_t>(0x2a1aa4)) * (1.0f + asFloat(*Pointer<uint32_t>(0x2a1a8c)) * Float(int8_t(self->dungeon)));
        if (!self->word8B08 && !a1)
        {
            Pointer<CDngStatusData> dngStatusData((int8_t(self->chara) << 2) + self.address);
            int n = dngStatusData.address + 17156;
            if (asFloat(dngStatusData->water[0]) <= 0.0f)
                Element(CDngStatusData, water, uint32_t(n)) = 0;
            else
            {
                if (self->limitZone == 11)
                    f = 5.0f * f;
                int statusFlags = int16_t(Pointer<WeaponHave>(world().nowWeaponHave)->statusFlags);
                if (statusFlags & 8)
                    f *= asFloat(*Pointer<uint32_t>(0x2a19f0));
                if (statusFlags & 16)
                    f *= 2.0f;
                if (!a1)
                    Element(CDngStatusData, water, uint32_t(n)) = (asFloat(Element(CDngStatusData, water, uint32_t(n))) - f).bits;
                Pointer<CDngStatusData> dngStatusData2((int8_t(self->chara) << 2) + self.address);
                int n2 = dngStatusData2.address + 17156;
                if (asFloat(dngStatusData2->water[0]) <= 0.0f)
                    Element(CDngStatusData, water, uint32_t(n2)) = 0;
            }
            Pointer<CDngStatusData> dngStatusData3((int8_t(self->chara) << 2) + self.address);
            if (asFloat(dngStatusData3->water[0]) <= 0.0f)
                dngStatusData3->thirst[0] = (asFloat(dngStatusData3->thirst[0]) + asFloat(*Pointer<uint32_t>(0x2a1aa8))).bits;
            int n3 = (int8_t(self->chara) << 2) + self.address + 35568;
            if (asFloat(Element(CDngStatusData, thirst, uint32_t(n3))) >= 1.0f)
            {
                Element(CDngStatusData, thirst, uint32_t(n3)) = 0;
                CUserStatus_AddNowLife(self, int8_t(self->chara), -1, 10.0f);
            }
        }
        for (int i = 0; turn(i < 6); i++)
        {
            int n4 = i << 1;
            Pointer<CDngStatusData> dngStatusData4(n4 + self.address);
            int n5 = dngStatusData4.address + 35554;
            int waterSteps = int16_t(Element(CDngStatusData, waterSteps, uint32_t(n5)));
            if (waterSteps)
            {
                Pointer<CDngStatusData> dngStatusData5((i << 2) + self.address);
                int n6 = dngStatusData5.address + 17156;
                dngStatusData5->water[0] = (asFloat(dngStatusData5->water[0]) + Float(waterSteps)).bits;
                if (int16_t(Element(CDngStatusData, waterSteps, uint32_t(n5))) < 0)
                {
                    Float f2 = Float(int16_t(dngStatusData4->nextWater[0]));
                    if (asFloat(Element(CDngStatusData, water, uint32_t(n6))) <= f2)
                    {
                        Element(CDngStatusData, water, uint32_t(n6)) = f2.bits;
                        Element(CDngStatusData, waterSteps, uint32_t(n5)) = 0;
                    }
                }
                if (int16_t(Element(CDngStatusData, waterSteps, uint32_t(n5))) > 0)
                {
                    Float f3 = Float(int16_t(Pointer<CDngStatusData>(n4 + self.address)->nextWater[0]));
                    if (asFloat(Element(CDngStatusData, water, uint32_t(n6))) >= f3)
                    {
                        Element(CDngStatusData, water, uint32_t(n6)) = f3.bits;
                        Element(CDngStatusData, waterSteps, uint32_t(n5)) = 0;
                    }
                }
            }
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return;
            loopTurned();
            int n7 = i2 << 1;
            Pointer<CDngStatusData> dngStatusData6(n7 + self.address);
            int n8 = dngStatusData6.address + 35432;
            int lifeSteps = int16_t(Element(CDngStatusData, lifeSteps, uint32_t(n8)));
            if (lifeSteps)
            {
                int n9 = dngStatusData6.address + 18;
                dngStatusData6->hp[0] += lifeSteps;
                if (int16_t(Element(CDngStatusData, lifeSteps, uint32_t(n8))) < 0)
                {
                    int nextLife = int16_t(dngStatusData6->nextLife[0]);
                    if (nextLife >= int16_t(Element(CDngStatusData, hp, uint32_t(n9))))
                    {
                        Element(CDngStatusData, hp, uint32_t(n9)) = nextLife;
                        Element(CDngStatusData, lifeSteps, uint32_t(n8)) = 0;
                    }
                }
                if (int16_t(Element(CDngStatusData, lifeSteps, uint32_t(n8))) > 0)
                {
                    int nextLife2 = int16_t(Pointer<CDngStatusData>(n7 + self.address)->nextLife[0]);
                    if (int16_t(Element(CDngStatusData, hp, uint32_t(n9))) >= nextLife2)
                    {
                        Element(CDngStatusData, hp, uint32_t(n9)) = nextLife2;
                        Element(CDngStatusData, lifeSteps, uint32_t(n8)) = 0;
                    }
                }
            }
            i2++;
        }
    }

    // void CUserStatus::AddNowLife(int, short, float): life added or taken.
    DC_FUNCTION(0x1be710, "AddNowLife__11CUserStatusFisf", void, CUserStatus_AddNowLife, (int self, int a1, int a2, Float a3))
    {
        int n = a1 << 1;
        Pointer<CDngStatusData> dngStatusData(n + self);
        int n2 = dngStatusData.address + 35432;
        if (Element(CDngStatusData, lifeSteps, uint32_t(n2)))
        {
            dngStatusData->hp[0] = dngStatusData->nextLife[0];
            Element(CDngStatusData, lifeSteps, uint32_t(n2)) = 0;
        }
        if (0.0f == a3)
        {
            Pointer<CDngStatusData> dngStatusData2(n + self);
            int n3 = dngStatusData2.address + 18;
            dngStatusData2->hp[0] += a2;
            if (int16_t(dngStatusData2->hp[0]) <= 0)
                Element(CDngStatusData, hp, uint32_t(n3)) = 0;
            int hpMax = int16_t(Pointer<CDngStatusData>(n + self)->hpMax[0]);
            if (int16_t(Element(CDngStatusData, hp, uint32_t(n3))) < hpMax)
                return;
            Element(CDngStatusData, hp, uint32_t(n3)) = hpMax;
            return;
        }
        Pointer<CDngStatusData> dngStatusData3(n + self);
        int n4 = dngStatusData3.address + 18;
        int n5 = dngStatusData3.address + 35420;
        Element(CDngStatusData, nextLife, uint32_t(n5)) = int16_t(dngStatusData3->hp[0]) + a2;
        if (int16_t(Element(CDngStatusData, nextLife, uint32_t(n5))) <= 0)
            Element(CDngStatusData, nextLife, uint32_t(n5)) = 0;
        int hpMax2 = int16_t(Pointer<CDngStatusData>(n + self)->hpMax[0]);
        if (int16_t(Element(CDngStatusData, nextLife, uint32_t(n5))) >= hpMax2)
            Element(CDngStatusData, nextLife, uint32_t(n5)) = hpMax2;
        Element(CDngStatusData, lifeSteps, uint32_t(n2)) = fptosi(a3 * (Float(int16_t(Element(CDngStatusData, nextLife, uint32_t(n5))) - int16_t(Element(CDngStatusData, hp, uint32_t(n4)))) / 100.0f));
        if (Element(CDngStatusData, lifeSteps, uint32_t(n2)))
            return;
        if (int16_t(Element(CDngStatusData, nextLife, uint32_t(n5))) - int16_t(Element(CDngStatusData, hp, uint32_t(n4))) < 0)
        {
            Element(CDngStatusData, lifeSteps, uint32_t(n2)) = 65535;
            return;
        }
        Element(CDngStatusData, lifeSteps, uint32_t(n2)) = 1;
    }

    // void CUserStatus::SetNextLife(int, short, float): the life to reach set.
    DC_FUNCTION(0x1be900, "SetNextLife__11CUserStatusFisf", void, CUserStatus_SetNextLife, (int self, int a1, int a2, Float a3))
    {
        int n = a1 << 1;
        Pointer<CDngStatusData> dngStatusData(n + self);
        int n2 = dngStatusData.address + 35432;
        if (Element(CDngStatusData, lifeSteps, uint32_t(n2)))
        {
            dngStatusData->hp[0] = dngStatusData->nextLife[0];
            Element(CDngStatusData, lifeSteps, uint32_t(n2)) = 0;
        }
        if (int16_t(a2) <= 0)
            a2 = 0;
        int hpMax = int16_t(Pointer<CDngStatusData>(n + self)->hpMax[0]);
        if (int16_t(a2) >= hpMax)
            a2 = int16_t(hpMax);
        if (0.0f == a3)
        {
            Pointer<CDngStatusData>(n + self)->hp[0] = a2;
            return;
        }
        Pointer<CDngStatusData> dngStatusData2(n + self);
        int n3 = dngStatusData2.address + 35420;
        Element(CDngStatusData, nextLife, uint32_t(n3)) = a2;
        int n4 = dngStatusData2.address + 18;
        Element(CDngStatusData, lifeSteps, uint32_t(n2)) = fptosi(a3 * (Float(int16_t(Element(CDngStatusData, nextLife, uint32_t(n3))) - int16_t(dngStatusData2->hp[0])) / 100.0f));
        if (Element(CDngStatusData, lifeSteps, uint32_t(n2)))
            return;
        if (int16_t(Element(CDngStatusData, nextLife, uint32_t(n3))) - int16_t(Element(CDngStatusData, hp, uint32_t(n4))) < 0)
        {
            Element(CDngStatusData, lifeSteps, uint32_t(n2)) = 65535;
            return;
        }
        Element(CDngStatusData, lifeSteps, uint32_t(n2)) = 1;
    }

    // void CUserStatus::AddDrink(int, short, float): water drunk.
    DC_FUNCTION(0x1be510, "AddDrink__11CUserStatusFisf", void, CUserStatus_AddDrink, (Pointer<CDngStatusData> self, int a1, int a2, Float a3))
    {
        int n = a1 << 1;
        Pointer<CDngStatusData> dngStatusData(n + self.address);
        int n2 = dngStatusData.address + 35554;
        if (Element(CDngStatusData, waterSteps, uint32_t(n2)))
        {
            self->water[a1] = Float(int16_t(dngStatusData->nextWater[0])).bits;
            Element(CDngStatusData, waterSteps, uint32_t(n2)) = 0;
        }
        if (0.0f == a3)
        {
            Pointer<CDngStatusData> dngStatusData2((a1 << 2) + self.address);
            int n3 = dngStatusData2.address + 17156;
            dngStatusData2->water[0] = (asFloat(dngStatusData2->water[0]) + Float(a2)).bits;
            Float waterMax = asFloat(dngStatusData2->waterMax[0]);
            if (asFloat(dngStatusData2->water[0]) < waterMax)
                return;
            Element(CDngStatusData, water, uint32_t(n3)) = waterMax.bits;
            return;
        }
        int n4 = a1 << 2;
        Pointer<CDngStatusData> dngStatusData3(n4 + self.address);
        int n5 = dngStatusData3.address + 17156;
        int fptosi2 = fptosi(asFloat(dngStatusData3->water[0]) + Float(a2));
        int n6 = n + self.address + 35542;
        Element(CDngStatusData, nextWater, uint32_t(n6)) = fptosi2;
        if (int16_t(Element(CDngStatusData, nextWater, uint32_t(n6))) <= 0)
            Element(CDngStatusData, nextWater, uint32_t(n6)) = 0;
        Float waterMax2 = asFloat(Pointer<CDngStatusData>(n4 + self.address)->waterMax[0]);
        if (Float(int16_t(Element(CDngStatusData, nextWater, uint32_t(n6)))) >= waterMax2)
            Element(CDngStatusData, nextWater, uint32_t(n6)) = fptosi(waterMax2);
        Element(CDngStatusData, waterSteps, uint32_t(n2)) = fptosi(a3 * ((Float(int16_t(Element(CDngStatusData, nextWater, uint32_t(n6)))) - asFloat(Element(CDngStatusData, water, uint32_t(n5)))) / 100.0f));
        if (Element(CDngStatusData, waterSteps, uint32_t(n2)))
            return;
        if (Float(int16_t(Element(CDngStatusData, nextWater, uint32_t(n6)))) - asFloat(Element(CDngStatusData, water, uint32_t(n5))) < 0.0f)
        {
            Element(CDngStatusData, waterSteps, uint32_t(n2)) = 65535;
            return;
        }
        Element(CDngStatusData, waterSteps, uint32_t(n2)) = 1;
    }

    // void CDngMessageMan::LimmitZone(): the restriction zone's message by the dungeon's status (UserStatus, gp -
    // 0x6388: the CDngStatusData in the save data).
    DC_FUNCTION(0x1b5b90, "LimmitZone__14CDngMessageManFv", void, CDngMessageMan_LimmitZone, (Pointer<CDngMessageMan> self))
    {
        World &w = world();
        int limitZone = Pointer<CDngStatusData>(w.dunStatus)->limitZone;
        if (limitZone >= 0 && limitZone < 6)
        {
            self->messageId = 11;
            self->itemName1 = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) + 50;
        }
        if (Pointer<CDngStatusData>(w.dunStatus)->limitZone == 10)
            self->messageId = 13;
        if (Pointer<CDngStatusData>(w.dunStatus)->limitZone == 11)
            self->messageId = 14;
        self->framesLeft = 240;
        self->altWindow = 0;
    }

    // void getAtraToSaveData(int, int, CSaveData *, int, int): a floor's Atlas given to the save data (AtraPartsGet,
    // AtraChipGet).
    DC_FUNCTION(0x1b7470, "getAtraToSaveData__FiiP9CSaveDataii", void, getAtraToSaveData, (int a0, int a1, int a2, int a3, int a4))
    {
        at_104698(0x29bc70);
        if (a0 < 40)
            CSaveData_AtraPartsGet(a2, a3, a0);
        else
            CSaveData_AtraChipGet(a2, a3, a0 - 40);
        CDngStatusData_GetAtraData(world().dunStatus, a3, a4, a1);
    }

    // void BtAtraListMake(int): the floors' Atla list drawn (rand).
    DC_FUNCTION(0x1c09c0, "BtAtraListMake__Fi", void, BtAtraListMake, (int a0))
    {
        World &w = world();
        if (a0 >= 6)
            return;
        int n = a0 << 2;
        int lists = Element(AtlaKindLists, lists, uint32_t(n + 0x25df30));
        int splitFloors = Element(AtlaFloorRanges, splitFloors, uint32_t(n + 0x279e20));
        uint32_t endFloors = Element(AtlaFloorRanges, endFloors, uint32_t(n + 0x279e40));
        int i = 0;
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            int n2 = ((i << 1) + i) << 2;
            if (Pointer<AtlaKind>(lists + n2)->id == 0xffffffff)
                break;
            loopTurned();
            Pointer<AtlaKind> atlaKind(n2 + lists);
            int floorSpec = atlaKind->floorSpec;
            if (floorSpec == -1)
                i2 += int(atlaKind->left);
            if (floorSpec == -2)
                i3 += int(Pointer<AtlaKind>(n2 + lists)->left);
            if (floorSpec != -1 && floorSpec != -2)
                CDngStatusData_SetGetAtra(w.dunStatus, a0, floorSpec - 1, i);
            i++;
        }
        int fptosi2;
        for (int i4 = 0; turn(i4 < i2); i4++)
        {
            int n3 = 0;
            while (turn(!n3))
            {
                fptosi2 = fptosi(Float(splitFloors - 1) * Float(at_1046f8()) / 2.1474836e+09f);
                if (CDngStatusData_GetMaxAtraNum(w.dunStatus, a0, fptosi2) < 8 && chkAtraFloor(a0, fptosi2 + 1))
                {
                    CDngStatusData_SetGetAtra(w.dunStatus, a0, fptosi2, -2);
                    n3 = 1;
                }
            }
        }
        int n5;
        for (int i5 = 0; turn(i5 < i3); i5++)
        {
            int n4 = 0;
            while (turn(!n4))
            {
                n5 = fptosi(Float(int(endFloors - splitFloors - 1)) * Float(at_1046f8()) / 2.1474836e+09f) + splitFloors;
                if (CDngStatusData_GetMaxAtraNum(w.dunStatus, a0, n5) < 8 && chkAtraFloor(a0, n5 + 1))
                {
                    CDngStatusData_SetGetAtra(w.dunStatus, a0, n5, -2);
                    n4 = 1;
                }
            }
        }
        int i6 = 0;
        for (;;)
        {
            if (i6 >= i)
                return;
            loopTurned();
            int n6 = ((i6 << 1) + i6) << 2;
            Pointer<AtlaKind> atlaKind2(lists + n6);
            int n7 = (a0 << 4) - a0;
            int n8 = (n7 + (n7 << 2)) << 4;
            Pointer<AtlaKind>(n6 + (n8 + w.dunStatus) + 8312)->id = atlaKind2->id;
            Member(AtlaKind, floorSpec, uint32_t(n6 + (n8 + w.dunStatus) + 8316)) = atlaKind2->floorSpec;
            Member(AtlaKind, left, uint32_t(n6 + (n8 + w.dunStatus) + 8320)) = atlaKind2->left;
            i6++;
        }
    }

    // int BtAtraFloorCyoice(int, int, int *): the floors an Atla goes to picked (rand).
    DC_FUNCTION(0x1c0d20, "BtAtraFloorCyoice__FiiPi", int, BtAtraFloorCyoice, (int a0, int a1, int a2))
    {
        Frame<0x690> frame;
        World &w = world();
        if (a0 >= 6)
            return 0;
        CDngStatusData_GetMaxAtraNum(w.dunStatus, a0, a1);
        int splitFloors = Element(AtlaFloorRanges, splitFloors, uint32_t((a0 << 2) + 0x279e20));
        CDngStatusData_SetCopyAtraList(w.dunStatus, a0, a1, a2);
        for (int i = 0; turn(i < 100); i++)
        {
            int n = ((i << 1) + i) << 2;
            int n2 = (a0 << 4) - a0;
            int n3 = n + (((n2 + (n2 << 2)) << 4) + w.dunStatus);
            Pointer<BtAtraFloorCyoiceFrame> btAtraFloorCyoiceFrame(n + (frame + 0));
            btAtraFloorCyoiceFrame->kinds[0].id = Pointer<AtlaKind>(n3 + 8312)->id;
            btAtraFloorCyoiceFrame->kinds[0].floorSpec = Member(AtlaKind, floorSpec, uint32_t(n3 + 8316));
            btAtraFloorCyoiceFrame->kinds[0].left = Member(AtlaKind, left, uint32_t(n3 + 8320));
        }
        int n4 = -1;
        if (splitFloors - 1 < a1)
            n4 = -2;
        int i2 = 0;
        int fptosi2;
        Pointer<BtAtraFloorCyoiceFrame> btAtraFloorCyoiceFrame2;
        int n8;
        for (int i3 = 0; turn(i3 < 8); i3++)
        {
            int n5 = a2 + (i3 << 2);
            int n6 = *Pointer<uint32_t>(n5);
            if (n6 >= 0)
                i2++;
            else if (n6 == -2)
            {
                int n7 = 0;
                while (turn(!n7))
                {
                    fptosi2 = fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f);
                    btAtraFloorCyoiceFrame2 = Pointer<BtAtraFloorCyoiceFrame>((((fptosi2 << 1) + fptosi2) << 2) + (frame + 0));
                    if (btAtraFloorCyoiceFrame2->kinds[0].id != 0xffffffff)
                    {
                        n8 = btAtraFloorCyoiceFrame2.address + 120;
                        if (int(Member(BtAtraFloorCyoiceFrame, kinds[0].left, uint32_t(n8))) > 0 && n4 == btAtraFloorCyoiceFrame2->kinds[0].floorSpec)
                        {
                            *Pointer<uint32_t>(n5) = fptosi2;
                            Member(BtAtraFloorCyoiceFrame, kinds[0].left, uint32_t(n8))--;
                            n7 = 1;
                        }
                    }
                }
                i2++;
            }
        }
        for (int i4 = 0; turn(i4 < 8); i4++)
            Pointer<BtAtraFloorCyoiceFrame>(frame + 0)->picks[i4] = -1;
        int i5 = 0;
        int i6 = 0;
        for (;;)
        {
            if (i6 >= 8)
            {
                at_1033b0(a2, frame + 0x670, 32);
                return i2;
            }
            loopTurned();
            int n9 = *Pointer<uint32_t>(a2 + (i6 << 2));
            if (n9 >= 0)
            {
                Pointer<BtAtraFloorCyoiceFrame>(frame + 0)->picks[i5] = n9;
                i5++;
            }
            i6++;
        }
    }

    // chkAtraFloor(int, int): a leaf (no calls).
    DC_FUNCTION(0x1c0940, "chkAtraFloor__Fii", int, chkAtraFloor, (int a0, int a1))
    {
        if (a0 >= 6)
            return 0;
        int n = *Pointer<uint32_t>((a0 << 2) + 0x279e00);
        int i = 0;
        for (;;)
        {
            int n2 = *Pointer<uint32_t>(n + (i << 2));
            if (n2 == -1)
                return 1;
            loopTurned();
            if (a1 == n2)
                return 0;
            i++;
        }
    }

    // setCollisionData(CDungeonMap *, CCPoly *, float *, float, float): it calls sceVu0CopyVector, fptosi,
    // CFrame::SetRotation, CFrame::SetPosition, CFrame::PickUpNearPoly, CDungeonMap::CreateCollision,
    // CDranMapField::AddCollision.
    DC_FUNCTION(0x1c0fc0, "setCollisionData__FP11CDungeonMapP6CCPolyPfff", int, setCollisionData, (Pointer<DngMap> a0, int a1, Pointer<FVector> a2, Float a3, Float a4))
    {
        Frame<0x110> frame;
        int i = 0;
        Pointer<BoxCorners>(frame + 0x90)->maxX = (asFloat(a2->x) + a3).bits;
        Float f = a3 * a4;
        Member(BoxCorners, maxY, frame + 0x94) = (asFloat(a2->y) + f).bits;
        Member(BoxCorners, maxZ, frame + 0x98) = (asFloat(a2->z) + a3).bits;
        Member(BoxCorners, minX, frame + 0xa0) = (asFloat(a2->x) - a3).bits;
        Member(BoxCorners, minY, frame + 0xa4) = (asFloat(a2->y) - f).bits;
        Member(BoxCorners, minZ, frame + 0xa8) = (asFloat(a2->z) - a3).bits;
        int i2 = 0x279e60;
        int i3 = frame + 0xb0;
        int i4 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        *Pointer<uint64_t>(i3) = *Pointer<uint64_t>(i2);
        if (a0->mapNumber != 1)
        {
            int i5 = 0;
            int mainFrame;
            int mainTurns;
            for (;;)
            {
                int n = ((((i5 << 3) - i5) << 2) + i5) << 4;
                if (!Pointer<CDungeonParts>(n + a0.address)->subFrames[292])
                    break;
                loopTurned();
                if (i5 == -1)
                    mainFrame = 0;
                else
                    mainFrame = Member(CDungeonParts, mainFrame, uint32_t(n + a0.address + 1180));
                if (mainFrame)
                {
                    sceVu0CopyVector(frame + 0x100, a0.address + n + 1440);
                    int fptosi2 = fptosi(asFloat(Pointer<CDungeonParts>(n + a0.address)->subTurns[292]));
                    if (i5 == -1)
                        mainTurns = 0;
                    else
                        mainTurns = int16_t(Member(CDungeonParts, mainTurns, uint32_t(n + a0.address + 1184)));
                    int i6 = fptosi2 + mainTurns;
                    if (i6 >= 4)
                        i6 -= 3;
                    if (i6 == 3)
                        i6 = -1;
                    CFrame_SetRotation(mainFrame, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * Float(i6)) / 180.0f, 0.0f);
                    CFrame_SetPosition(mainFrame, frame + 0x100);
                    i += CFrame_PickUpNearPoly(mainFrame, a1 + (((i << 2) + i) << 4), frame + 0x90);
                }
                i5++;
            }
            int i7 = 0;
            for (;;)
            {
                if (i7 >= 24)
                {
                    int createCollision = CDungeonMap_CreateCollision(a0, a1, frame + 0x90, i);
                    return CDranMapField_AddCollision(world().nowDranMapField, a1, createCollision, frame + 0x90);
                }
                loopTurned();
                int n2 = (i7 << 6) + a0.address;
                if (Pointer<DngTreasureBox>(n2 + 46688)->used)
                {
                    int treasureBoxCollision = a0->treasureBoxCollision;
                    CFrame_SetPosition(treasureBoxCollision, n2 + 46704);
                    i += CFrame_PickUpNearPoly(treasureBoxCollision, a1 + (((i << 2) + i) << 4), frame + 0x90);
                }
                i7++;
            }
        }
        int mainFrame2;
        int mainTurns2;
        for (int i8 = 0; turn(i8 < 9); i8++)
        {
            int fptosi3 = fptosi(asFloat(a2->x) / 160.0f);
            int fptosi4 = fptosi(asFloat(a2->z) / 160.0f);
            Pointer<SetCollisionDataFrame> setCollisionDataFrame((i8 << 3) + (frame + 0));
            int n3 = fptosi3 + setCollisionDataFrame->steps[0].dx;
            int n4 = fptosi4 + setCollisionDataFrame->steps[0].dz;
            if (n3 >= 0 && n3 < 20 && n4 >= 0 && n4 < 20)
            {
                int n5 = (n3 + (((n4 << 2) + n4) << 2)) << 4;
                int part = Pointer<DngCell>(n5 + a0.address + 40016)->part;
                if (part == -1)
                    mainFrame2 = 0;
                else
                    mainFrame2 = Member(CDungeonParts, mainFrame, uint32_t((((((part << 3) - part) << 2) + part) << 4) + a0.address + 1180));
                if (mainFrame2)
                {
                    Float f2 = Float(int(Member(DngCell, word04, uint32_t(n5 + a0.address + 40020))));
                    if (part == -1)
                        mainTurns2 = 0;
                    else
                        mainTurns2 = int16_t(Member(CDungeonParts, mainTurns, uint32_t((((((part << 3) - part) << 2) + part) << 4) + a0.address + 1184)));
                    Float f3 = f2 + Float(mainTurns2);
                    if (f3 > 3.0f)
                        f3 -= 3.0f;
                    if (3.0f == f3)
                        f3 = -1.0f;
                    CFrame_SetRotation(mainFrame2, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)) * (-90.0f * f3) / 180.0f, 0.0f);
                    CFrame_SetPosition2(mainFrame2, 160.0f * Float(n3), 0.0f, 160.0f * Float(n4));
                    i += CFrame_PickUpNearPoly(mainFrame2, a1 + (((i << 2) + i) << 4), frame + 0x90);
                }
            }
        }
        int i9 = 0;
        for (;;)
        {
            if (i9 >= 24)
                return CDungeonMap_CreateCollision(a0, a1, frame + 0x90, i);
            loopTurned();
            int n6 = (i9 << 6) + a0.address;
            if (Pointer<DngTreasureBox>(n6 + 46688)->used)
            {
                int treasureBoxCollision2 = a0->treasureBoxCollision;
                CFrame_SetPosition(treasureBoxCollision2, n6 + 46704);
                i += CFrame_PickUpNearPoly(treasureBoxCollision2, a1 + (((i << 2) + i) << 4), frame + 0x90);
            }
            i9++;
        }
    }

    // ClearGateKeyStack(): a leaf (no calls).
    DC_FUNCTION(0x1b5640, "ClearGateKeyStack__Fv", void, ClearGateKeyStack, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Element(GateKeyStack, keys, uint32_t((i << 2) + 0x1d56600)) = -1;
            i++;
        }
    }

    // SetGateKeyStack(int): a leaf (no calls).
    DC_FUNCTION(0x1b5680, "SetGateKeyStack__Fi", int, SetGateKeyStack, (int a0))
    {
        if (a0 == -1)
            return 0;
        for (int i = 0; turn(i < 32); i++)
        {
            if (a0 == Element(GateKeyStack, keys, uint32_t((i << 2) + 0x1d56600)))
                return 0;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 32)
                return 0;
            loopTurned();
            Pointer<GateKeyStack> gateKeyStack((i2 << 2) + 0x1d56600);
            if (gateKeyStack->keys[0] == 0xffffffff)
            {
                gateKeyStack->keys[0] = a0;
                return 1;
            }
            i2++;
        }
    }

    // NameExchg(char *, int): it calls strcpy, strcat.
    DC_FUNCTION(0x1b5740, "NameExchg__FPci", int, NameExchg, (int a0, int a1))
    {
        at_105568(0x1d56680);
        strcat(0x1d56680, a0);
        return 0x1d56680;
    }

    // CCollisionData::Set(float *, int, int, float, float, int, int, int, int): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1b57a0, "Set__14CCollisionDataFPfiiffiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1b5838: goto L1b5838;
        case 0x1b5804: goto L1b5804;
        default: break;
        }
        call.open(0xb0, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[23] = r[4];
        r[22] = r[6];
        r[21] = r[7];
        f[21] = f[12];
        f[20] = f[13];
        r[20] = r[8];
        r[19] = r[9];
        r[18] = r[10];
        r[30] = r[11];
        r[16] = {};
        goto L1b58d8;
    L1b5804:
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[23].uw[0]);
        r[6].ud[0] = sx(r[3].uw[0] + 0x3c00);
        r[3].ud[0] = sx(DC_ELEMENT(CCollisionData, used, call.ram, r[3].uw[0] + 0x3c00));
        if (r[3].ud[0] == 0)
        {
            DC_ELEMENT(CCollisionData, used, call.ram, r[6].uw[0]) = 1;
            r[2].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
            r[17].ud[0] = sx(r[2].uw[0] << 5);
            r[4].ud[0] = sx(r[23].uw[0] + r[17].uw[0]);
            if (call.callGuest(8, 0x121830, 0x1b5838)) // sceVu0CopyVector
                return;
        L1b5838:
            r[5].ud[0] = sx(r[17].uw[0] + r[23].uw[0]);
            DC_MEMBER(CollisionEntry, vec10[2], call.ram, r[5].uw[0] + 0x18) = 0;
            DC_MEMBER(CollisionEntry, vec10[1], call.ram, r[5].uw[0] + 0x14) = 0;
            DC_MEMBER(CollisionEntry, vec10[0], call.ram, r[5].uw[0] + 0x10) = 0;
            r[4].ud[0] = 0x3f800000;
            DC_MEMBER(CollisionEntry, vec10[3], call.ram, r[5].uw[0] + 0x1c) = r[4].uw[0];
            DC_MEMBER(CollisionEntry, vec20[2], call.ram, r[5].uw[0] + 0x28) = 0;
            DC_MEMBER(CollisionEntry, vec20[1], call.ram, r[5].uw[0] + 0x24) = 0;
            DC_MEMBER(CollisionEntry, vec20[0], call.ram, r[5].uw[0] + 0x20) = 0;
            DC_MEMBER(CollisionEntry, vec20[0], call.ram, r[5].uw[0] + 0x20) = r[4].uw[0];
            DC_MEMBER(CollisionEntry, word34, call.ram, r[5].uw[0] + 0x34) = r[22].uw[0];
            DC_MEMBER(CollisionEntry, vecScale, call.ram, r[5].uw[0] + 0x38) = f[20];
            DC_MEMBER(CollisionEntry, life, call.ram, r[5].uw[0] + 0x44) = r[21].uw[0];
            DC_MEMBER(CollisionEntry, radius, call.ram, r[5].uw[0] + 0x3c) = f[21];
            DC_MEMBER(CollisionEntry, targetMask, call.ram, r[5].uw[0] + 0x48) = r[20].uw[0];
            DC_MEMBER(CollisionEntry, word4C, call.ram, r[5].uw[0] + 0x4c) = r[19].uw[0];
            DC_MEMBER(CollisionEntry, attribute, call.ram, r[5].uw[0] + 0x50) = r[18].uw[0];
            DC_MEMBER(CollisionEntry, word54, call.ram, r[5].uw[0] + 0x54) = r[30].uw[0];
            r[3].ud[0] = sx(0xffffffff);
            DC_MEMBER(CollisionEntry, tagKind, call.ram, r[5].uw[0] + 0x58) = r[3].uw[0];
            DC_MEMBER(CollisionEntry, ownerUnit, call.ram, r[5].uw[0] + 0x5c) = r[3].uw[0];
            DC_MEMBER(CollisionEntry, tagId, call.ram, r[5].uw[0] + 0x60) = r[3].uw[0];
            DC_MEMBER(CollisionEntry, word64, call.ram, r[5].uw[0] + 0x64) = 0;
            DC_MEMBER(CollisionEntry, word6C, call.ram, r[5].uw[0] + 0x6c) = 1;
            DC_MEMBER(CollisionEntry, word68, call.ram, r[5].uw[0] + 0x68) = r[3].uw[0];
            DC_MEMBER(CollisionEntry, kickBackZ, call.ram, r[5].uw[0] + 0x88) = 0;
            DC_MEMBER(CollisionEntry, kickBackY, call.ram, r[5].uw[0] + 0x84) = 0;
            DC_MEMBER(CollisionEntry, kickBackX, call.ram, r[5].uw[0] + 0x80) = 0;
            DC_MEMBER(CollisionEntry, word8C, call.ram, r[5].uw[0] + 0x8c) = r[4].uw[0];
            DC_MEMBER(CollisionEntry, word90, call.ram, r[5].uw[0] + 0x90) = 0;
            DC_MEMBER(CollisionEntry, word94, call.ram, r[5].uw[0] + 0x94) = 0;
            DC_MEMBER(CollisionEntry, kickBackKind, call.ram, r[5].uw[0] + 0x98) = 0;
            DC_MEMBER(CollisionEntry, hitInterval, call.ram, r[5].uw[0] + 0x74) = 0;
            DC_MEMBER(CollisionEntry, hitTimer, call.ram, r[5].uw[0] + 0x70) = 0;
            DC_FIELD(CCollisionData, lastSet, call.ram, r[23].uw[0]) = r[16].uw[0];
            r[2] = r[16];
        }
        else
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1b58d8:
            r[3].ud[0] = sd(r[16].ud[0]) < 96 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1b5804))
                    return;
                goto L1b5804;
            }
        }
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1b57a0, 0x1b5838, 0x1b5804);

    // CCollisionData::SetKickBack(float *, float, float, int): a leaf (no calls).
    DC_FUNCTION(0x1b5ae0, "SetKickBack__14CCollisionDataFPfffi", void, CCollisionData_SetKickBack, (Pointer<CCollisionData> self, Pointer<FVector> a1, Float a2, Float a3, int a4))
    {
        int lastSet = self->lastSet;
        Pointer<CollisionEntry>((((lastSet << 2) + lastSet) << 5) + self.address)->kickBackX = a1->x;
        int lastSet2 = self->lastSet;
        Pointer<CollisionEntry>((((lastSet2 << 2) + lastSet2) << 5) + self.address)->kickBackY = a1->y;
        int lastSet3 = self->lastSet;
        Pointer<CollisionEntry>((((lastSet3 << 2) + lastSet3) << 5) + self.address)->kickBackZ = a1->z;
        int lastSet4 = self->lastSet;
        Pointer<CollisionEntry>((((lastSet4 << 2) + lastSet4) << 5) + self.address)->word90 = a2.bits;
        int lastSet5 = self->lastSet;
        Pointer<CollisionEntry>((((lastSet5 << 2) + lastSet5) << 5) + self.address)->word94 = a3.bits;
        int lastSet6 = self->lastSet;
        Pointer<CollisionEntry>((((lastSet6 << 2) + lastSet6) << 5) + self.address)->kickBackKind = a4;
    }

    // CDngMessageMan::SetStatus_Dry(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b5c30, "SetStatus_Dry__14CDngMessageManFfff", void, CDngMessageMan_SetStatus_Dry, (Pointer<CDngMessageMan> self, Float a1, Float a2, Float a3))
    {
        Float f = asFloat(*Pointer<uint32_t>(0x2a1870)) * a1;
        if (f < a3 && self->messageId == 170)
            self->messageId = -1;
        if (0.0f < a3 && self->messageId == 171)
            self->messageId = -1;
        if (f <= 0.5f + a2 && f > a3 - 0.5f && self->messageId == 0xffffffff)
        {
            self->messageId = 170;
            self->framesLeft = 240;
            self->altWindow = 0;
        }
        if (a3 > 0.0f)
            return;
        int messageId = self->messageId;
        if (messageId != -1 && messageId != 171)
            return;
        self->messageId = 171;
        self->framesLeft = 0x9fff6;
        self->altWindow = 0;
    }

    // setCameraPassData(CFrameVu1 *, CCamera *, char *, char *): it calls CFrame::SearchFrame, CFrame::GetLWMatrix,
    // CCamera::SetRef, CCamera::SetPos.
    DC_FUNCTION(0x1b6e80, "setCameraPassData__FP9CFrameVu1P7CCameraPcPc", void, setCameraPassData, (int a0, int a1, int a2, int a3))
    {
        Frame<0x90> frame;
        CFrame_GetLWMatrix(CFrame_SearchFrame(a0, a3), frame + 0x50);
        int n = frame + 0x80;
        CCamera_SetRef(a1, n);
        CFrame_GetLWMatrix(CFrame_SearchFrame(a0, a2), frame + 0x50);
        CCamera_SetPos(a1, n);
    }

    // getFramePos(CFrameVu1 *, char *, float *): it calls CFrame::SearchFrame, CFrame::GetWorldPosition.
    DC_FUNCTION(0x1b6f30, "getFramePos__FP9CFrameVu1PcPf", void, getFramePos, (int a0, int a1, int a2))
    {
        Frame<0x30> frame;
        int frame2 = CFrame_SearchFrame(a0, a1);
        Member(FVector, z, frame + 0x28) = 0;
        Member(FVector, y, frame + 0x24) = 0;
        Pointer<FVector>(frame + 0x20)->x = 0;
        Member(FVector, w, frame + 0x2c) = 0;
        CFrame_GetWorldPosition(frame2, a2, frame + 0x20);
    }

    // makeWeaponName(char *, int): it calls strcpy, strcat, sprintf.
    DC_FUNCTION(0x1b6f80, "makeWeaponName__FPci", int, makeWeaponName, (int a0, int a1))
    {
        Frame<0x90> frame;
        int n = frame + 0x40;
        uint64_t chara45 = weaponNamePrefix().chara45;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26b1f0);
        *Pointer<uint64_t>(n + 16) = chara45;
        int n2 = frame + 0x60;
        uint64_t chara452 = weaponNameFirst().chara45;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x26b210);
        *Pointer<uint64_t>(n2 + 16) = chara452;
        int n3 = 0;
        if (a1 >= 257)
        {
            if (a1 >= 299 && a1 < 314)
                n3 = 1;
            if (a1 >= 314 && a1 < 331)
                n3 = 2;
            if (a1 >= 331 && a1 < 347)
                n3 = 3;
            if (a1 >= 347 && a1 < 363)
                n3 = 4;
            if (a1 >= 363)
                n3 = 5;
        }
        at_105568(a0);
        int n4 = n3 << 2;
        strcat(a0, Pointer<MakeWeaponNameFrame>(n4 + (frame + 0))->namePrefixes[0]);
        if (int(a1 - Pointer<MakeWeaponNameFrame>(n4 + (frame + 0))->firstWeapons[0]) < 10)
            at_105058(frame + 0x80, 0x29bbf8);
        else
            at_105058(frame + 0x80, 0x29bc00);
        return strcat(a0, frame + 0x80);
    }

    // BtGetItemNamePath(char *, char *, int): it calls TransWepNo, makeWeaponName, strcpy, strcat, printf.
    DC_FUNCTION(0x1b7120, "BtGetItemNamePath__FPcPci", int, BtGetItemNamePath, (int a0, int a1, int a2))
    {
        int transWepNo = TransWepNo(a2);
        if (transWepNo >= 257)
            makeWeaponName(a0, transWepNo);
        else
        {
            if (!*Pointer<uint32_t>((transWepNo << 2) + 0x27e6cc))
                transWepNo = 145;
            at_105568(a0);
            strcat(a0, *Pointer<uint32_t>((transWepNo << 2) + 0x27e6cc));
        }
        at_105568(a1);
        strcat(a0, 0x29bb38);
        strcat(a1, 0x29bc28);
        at_104698(0x29bc30);
        return at_104698(0x29bc40);
    }

    // BtGetWeaponNamePath2(char *, char *, int, int): it calls strcpy, sprintf, strcat.
    DC_FUNCTION(0x1b7250, "BtGetWeaponNamePath2__FPcPcii", int, BtGetWeaponNamePath2, (int a0, int a1, int a2, int a3))
    {
        Frame<0x90> frame;
        int n = frame + 0x50;
        uint64_t chara45 = weaponPathPrefix().chara45;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26b230);
        *Pointer<uint64_t>(n + 16) = chara45;
        at_105568(0x1d566c0);
        at_105568(0x1d56700);
        if (a3 < 10)
            at_105058(frame + 0x70, 0x29bbf8);
        else
            at_105058(frame + 0x70, 0x29bc00);
        strcat(0x1d566c0, frame + 0x70);
        strcat(0x1d566c0, 0x29bc50);
        strcat(0x1d56700, frame + 0x70);
        strcat(0x1d56700, 0x29bc58);
        at_105568(a0);
        return at_105568(a1);
    }

    // BtGetWeaponNamePath3(char *, char *, int): it calls GetWeaponData, printf, BtGetWeaponNamePath2.
    DC_FUNCTION(0x1b73b0, "BtGetWeaponNamePath3__FPcPci", void, BtGetWeaponNamePath3, (int a0, int a1, int a2))
    {
        if (a2 < 257)
            return;
        Pointer<WeaponData> weaponData(GetWeaponData(a2));
        if (!weaponData)
            return;
        int owner = int8_t(weaponData->owner);
        int n = a2 - *Pointer<uint32_t>((owner << 2) + 0x26b190);
        at_104698(0x29bc60);
        BtGetWeaponNamePath2(a0, a1, owner, n);
    }

    // createAttachVolume(int, int): it calls rand, fptosi.
    DC_FUNCTION(0x1b7530, "createAttachVolume__Fii", int, createAttachVolume, (int a0, int a1))
    {
        if (a0 < 91 || a0 >= 95)
            return 0;
        int fptosi2 = fptosi(50.0f * Float(at_1046f8()) / 2.1474836e+09f);
        int n = fptosi2 + fptosi(50.0f * Float(at_1046f8()) / 2.1474836e+09f);
        int n2 = 1;
        if (n < 31)
            n2 = 2;
        if (n < 16)
            return 3;
        return n2;
    }

    // CCollisionData::CheckHitUser(float *, int, float): it calls sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x1b5920, "CheckHitUser__14CCollisionDataFPfif", int, CCollisionData_CheckHitUser, (int self, int a1, int a2, Float a3))
    {
        Frame<0x80> frame;
        sceVu0CopyVector(frame + 0x60, a1);
        Member(FVector, y, frame + 0x64) = 0;
        Float f = asFloat(*Pointer<uint32_t>(a1 + 4));
        Float f2 = f + a3;
        int i = 0;
        for (;;)
        {
            if (i >= 96)
                return -1;
            loopTurned();
            int n = i << 2;
            if (Pointer<CCollisionData>(n + self)->used[0])
            {
                int n2 = (n + i) << 5;
                Pointer<CollisionEntry> collisionEntry(n2 + self);
                if (a2 & collisionEntry->targetMask && collisionEntry->hitTimer == collisionEntry->hitInterval)
                {
                    sceVu0CopyVector(frame + 0x70, collisionEntry.address);
                    Member(FVector, y, frame + 0x74) = 0;
                    Float distVector2 = DistVector2(frame + 0x60, frame + 0x70);
                    Pointer<CollisionEntry> collisionEntry2(n2 + self);
                    Float radius = asFloat(collisionEntry2->radius);
                    if (distVector2 <= radius)
                    {
                        int n3 = 1;
                        Float posY = asFloat(collisionEntry2->posY);
                        Float f3 = posY + radius;
                        Float f4 = posY - radius;
                        if (f3 >= f2 && f4 < f2)
                            n3 = 0;
                        if (f3 >= f && f4 < f)
                            n3 = 0;
                        if (f3 <= f2 && f4 > f)
                            n3 = 0;
                        if (f3 >= f2 && f4 < f)
                            n3 = 0;
                        if (!n3)
                            return i;
                    }
                }
            }
            i++;
        }
    }

    // LoadCollisionFilePack(unsigned int *, char *, CDataAlloc2<1> *): it calls GetPackFile, printf, exit,
    // LoadCollisionFile.
    DC_FUNCTION(0x1b6e00, "LoadCollisionFilePack__FPUiPcP14CDataAlloc2<1>", int, LoadCollisionFilePack, (int a0, int a1, int a2))
    {
        Frame<0x50> frame;
        int packFile2 = GetPackFile2(a0, a1, frame + 0x4c);
        if (!packFile2)
        {
            at_104698(0x29bb90);
            game_exit2(-1);
        }
        return LoadCollisionFile2(packFile2, a2);
    }
}
