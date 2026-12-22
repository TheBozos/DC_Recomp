// CDngStatusData, the save data's dungeon status (save_data + 0x540C): the party, its items, weapons and Atlas,
// the floor, the kills; and two of CUserStatus's event flags. Its accessors and small setters.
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

    // void CDngStatusData::SetNowFloor(int): the floor set.
    DC_FUNCTION(0x1bd900, "SetNowFloor__14CDngStatusDataFi", void, CDngStatusData_SetNowFloor, (Pointer<CDngStatusData> self, int a1))
    {
        self->lastFloor = uint8_t(self->floor);
        self->floor = a1;
        Pointer<CDngStatusData> dngStatusData(self->dungeon + self.address);
        if (dngStatusData->deepestFloors[0] >= a1)
            return;
        dngStatusData->deepestFloors[0] = a1;
    }

    // void CDngStatusData::SetDead(): the party marked dead.
    DC_FUNCTION(0x1beef0, "SetDead__14CDngStatusDataFv", void, CDngStatusData_SetDead, (Pointer<CDngStatusData> self))
    {
        self->money = uint32_t(self->money) >> 1;
    }

    // void CDngStatusData::ClearDeamonShaft(): the Demon Shaft's state cleared.
    DC_FUNCTION(0x1be050, "ClearDeamonShaft__14CDngStatusDataFv", void, CDngStatusData_ClearDeamonShaft, (Pointer<CDngStatusData> self))
    {
        self->deepestFloors[6] = -1;
    }

    // void CDngStatusData::SetResLimmitZone(): the restriction zone set.
    DC_FUNCTION(0x1bef10, "SetResLimmitZone__14CDngStatusDataFv", void, CDngStatusData_SetResLimmitZone, (Pointer<CDngStatusData> self))
    {
        int limitZones = Pointer<CDngStatusData>(self->floor + self->dungeon * 25 + self.address)->limitZones[0];
        if (limitZones == -1)
            return;
        self->limitZone = limitZones;
    }

    // void CDngStatusData::AddKills(): a kill counted.
    DC_FUNCTION(0x1bf700, "AddKills__14CDngStatusDataFv", void, CDngStatusData_AddKills, (Pointer<CDngStatusData> self))
    {
        int dungeon = self->dungeon;
        int n = dungeon * 5;
        Pointer<CDngStatusData> dngStatusData((self->floor << 1) + (n * 40 + self.address));
        dngStatusData->floorKills[0]++;
    }

    // int CDngStatusData::ChkKills(int, int): a kill count.
    DC_FUNCTION(0x1bf740, "ChkKills__14CDngStatusDataFii", int, CDngStatusData_ChkKills, (int self, int a1, int a2))
    {
        return int16_t(*Pointer<uint16_t>(a2 * 2 + (a1 * 200 + self) + 15512));
    }

    // int CDngStatusData::GetLiveUnit(): the characters alive.
    DC_FUNCTION(0x1bdcf0, "GetLiveUnit__14CDngStatusDataFv", int, CDngStatusData_GetLiveUnit, (Pointer<CDngStatusData> self))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < self->partySize); i2++)
        {
            if (self->hp[i2] > 0)
                i++;
        }
        return i;
    }

    // int CDngStatusData::LostItem(int): an item taken away.
    DC_FUNCTION(0x1bdb60, "LostItem__14CDngStatusDataFi", void, CDngStatusData_LostItem, (Pointer<CDngStatusData> self, int a1))
    {
        for (int i = 0; turn(i < 103); i++)
        {
            if (self->items[i] == a1)
            {
                self->items[i] = -1;
                self->itemCounts[i] = 0;
                return;
            }
        }
    }

    // int CDngStatusData::CheckActItemSlot(int): an item's active slot, -1 if none.
    DC_FUNCTION(0x1be460, "CheckActItemSlot__14CDngStatusDataFi", int, CDngStatusData_CheckActItemSlot, (Pointer<CDngStatusData> self, int a1))
    {
        for (int i = 0; turn(i < 3); i++)
        {
            if (self->slotItems[i] == a1)
                return i;
        }
        return -1;
    }

    // int CDngStatusData::CheckDefaultWeapon(int): whether a weapon is a default one.
    DC_FUNCTION(0x1be4b0, "CheckDefaultWeapon__14CDngStatusDataFi", int, CDngStatusData_CheckDefaultWeapon, (int self, int a1))
    {
        if (defWeapon_3[a1] == Pointer<WeaponHave>(Pointer<CDngStatusData>(a1 + self)->weaponSlots[0] * 248 + (a1 * 2728 + self) + 17676)->weaponId)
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
        for (int i2 = 0; turn(i2 < 10); i2++)
        {
            if (Pointer<WeaponHave>(i2 * 248 + (weaponUser * 2728 + self) + 17676)->weaponId >= 257)
                i++;
        }
        return i;
    }

    // int CDngStatusData::GetAtraNum(int, int): the Atlas got on a floor.
    DC_FUNCTION(0x1bf770, "GetAtraNum__14CDngStatusDataFii", int, CDngStatusData_GetAtraNum, (Pointer<CDngStatusData> self, int a1, int a2))
    {
        if (a1 == 6)
            return 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < 8); i2++)
        {
            if (self->atlaSlots[a1 * 320 + (a2 * 8 + i2)] == -3)
                i++;
        }
        return i;
    }

    // int CDngStatusData::GetMaxAtraNum(int, int): the Atlas on a floor.
    DC_FUNCTION(0x1bf7f0, "GetMaxAtraNum__14CDngStatusDataFii", int, CDngStatusData_GetMaxAtraNum, (Pointer<CDngStatusData> self, int a1, int a2))
    {
        if (a1 == 6)
            return 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < 8); i2++)
        {
            if (self->atlaSlots[a1 * 320 + (a2 * 8 + i2)] != -1)
                i++;
        }
        return i;
    }

    // int CDngStatusData::SetGetAtra(int, int, int): an Atla marked got.
    DC_FUNCTION(0x1bf870, "SetGetAtra__14CDngStatusDataFiii", void, CDngStatusData_SetGetAtra, (Pointer<CDngStatusData> self, int a1, int a2, int a3))
    {
        if (a1 == 6)
            return;
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->atlaSlots[a1 * 320 + (a2 * 8 + i)] == -1)
            {
                self->atlaSlots[a1 * 320 + (a2 * 8 + i)] = a3;
                return;
            }
        }
    }

    // void CDngStatusData::SetCopyAtraList(int, int, int *): a floor's Atla list copied.
    DC_FUNCTION(0x1bf8f0, "SetCopyAtraList__14CDngStatusDataFiiPi", void, CDngStatusData_SetCopyAtraList, (Pointer<CDngStatusData> self, int a1, int a2, int a3))
    {
        if (a1 == 6)
            return;
        for (int i = 0; turn(i < 8); i++)
            *Pointer<uint32_t>(a3 + i * 4) = self->atlaSlots[a1 * 320 + (a2 * 8 + i)];
    }

    // int CUserStatus::ChkEventFlag(int): a character's event flag (printed when out of range).
    DC_FUNCTION(0x1bdac0, "ChkEventFlag__11CUserStatusFi", int, CUserStatus_ChkEventFlag, (int self, int a1))
    {
        if (a1 >= 0 || a1 < 51)
            return Pointer<CDngStatusData>(a1 + self)->eventFlags[0];
        printf(0x29bd90 /* "err flag\n" */, a1);
        return 0;
    }

    // void CUserStatus::ClearEventFlag(): a character's event flags cleared.
    DC_FUNCTION(0x1bdb20, "ClearEventFlag__11CUserStatusFv", void, CUserStatus_ClearEventFlag, (int self))
    {
        for (int i = 0; turn(i < 50); i++)
            Pointer<CDngStatusData>(i + self)->eventFlags[0] = 0;
    }

    // void CDngStatusData::Initialize(): the dungeon status set up: the party, the first items, the restriction zones.
    DC_FUNCTION(0x1bf340, "Initialize__14CDngStatusDataFv", void, CDngStatusData_Initialize, (Pointer<CDngStatusData> self))
    {
        Frame<0x80> frame;
        Pointer<DngStatusInitFrame> dngStatusInitFrame(frame + 0x0);
        self->dungeon = -1;
        self->byte01 = 0;
        self->floor = -1;
        self->lastFloor = -1;
        self->chara = 0;
        self->partySize = 1;
        uint64_t chara45 = charaFirstWeapon().chara45;
        copyBytes(AddressOf(dngStatusInitFrame, firstWeapons[0]), 0x26b550, 16);
        *Pointer<uint64_t>(int(AddressOf(dngStatusInitFrame, firstWeapons[4]).address)) = chara45;
        uint64_t chara452 = charaStatusInit6().chara45;
        copyBytes(AddressOf(dngStatusInitFrame, startHp[0]), 0x26b570 /* "F" */, 16);
        *Pointer<uint64_t>(int(AddressOf(dngStatusInitFrame, startHp[4]).address)) = chara452;
        uint64_t chara453 = charaStatusInit4348().chara45;
        copyBytes(AddressOf(dngStatusInitFrame, startDefense[0]), 0x26b590, 16);
        *Pointer<uint64_t>(int(AddressOf(dngStatusInitFrame, startDefense[4]).address)) = chara453;
        for (int i = 0; turn(i < 6); i++)
        {
            int startHp = int16_t(dngStatusInitFrame->startHp[i]);
            self->hpMax[i] = startHp;
            self->hp[i] = startHp;
            self->defense[i] = dngStatusInitFrame->startDefense[i];
            self->statusErrors[i] = 0;
            self->statusTimers[i] = 0;
            Pointer<CDngStatusData>(i + self.address)->weaponSlots[0] = -1;
            for (int i2 = 0; turn(i2 < 11); i2++)
                self->charaWeapons[i].weapons[i2].weaponId = -1;
            self->waterMax[i] = 30.0f;
            self->water[i] = 30.0f;
            self->specialSkills[i] = 0;
        }
        self->weaponSlots[0] = 0;
        CDngStatusData_GetItem(self, 258, 0);
        self->gotItemEE = 0;
        self->minimapMode = 1;
        self->stockFull = 0;
        for (int i = 0; turn(i < 7); i++)
            Pointer<CDngStatusData>(i + self.address)->deepestFloors[0] = -1;
        for (int i = 0; turn(i < 6); i++)
        {
            for (int i2 = 0; turn(i2 < 100); i2++)
                self->floorKills[i * 100 + i2] = 0;
        }
        for (int i = 0; turn(i < 6); i++)
        {
            for (int i2 = 0; turn(i2 < 25); i2++)
                Pointer<CDngStatusData>(i2 + i * 25 + self.address)->limitZones[0] = -1;
        }
        CDngStatusData_InitResLimmitZone(self);
        for (int i = 0; turn(i < 6); i++)
        {
            for (int i2 = 0; turn(i2 < 40); i2++)
            {
                for (int i3 = 0; turn(i3 < 8); i3++)
                    self->atlaSlots[i * 320 + (i2 * 8 + i3)] = -1;
            }
        }
        for (int i = 0; turn(i < 6); i++)
        {
            for (int i2 = 0; turn(i2 < 100); i2++)
                self->atlaKinds[i2 + i * 100].id = -1;
        }
        self->money = 0;
        self->packSize = 50;
        self->slotItems[0] = -1;
        self->slotItems[1] = -1;
        self->slotItems[2] = -1;
        for (int i = 0; turn(i < 103); i++)
        {
            self->items[i] = -1;
            self->itemCounts[i] = 0;
        }
        for (int i = 0; turn(i < 43); i++)
            self->attachStock[i].itemId = -1;
    }

    // void CDngStatusData::InitResLimmitZone(): the restriction zones drawn (rand).
    DC_FUNCTION(0x1bef60, "InitResLimmitZone__14CDngStatusDataFv", void, CDngStatusData_InitResLimmitZone, (int self))
    {
        int n;
        for (int i = 0; turn(i < 3); i++)
        {
            int fptosi2 = fptosi(15.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                n = 10;
            else
                n = 11;
            Pointer<CDngStatusData>(fptosi2 + self)->limitZones[25] = n;
        }
        int n2;
        for (int i = 0; turn(i < 3); i++)
        {
            int fptosi2 = fptosi(16.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                n2 = 10;
            else
                n2 = 11;
            Pointer<CDngStatusData>(fptosi2 + self)->limitZones[50] = n2;
        }
        int n3;
        for (int i = 0; turn(i < 3); i++)
        {
            int fptosi2 = fptosi(16.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                n3 = 10;
            else
                n3 = 11;
            Pointer<CDngStatusData>(fptosi2 + self)->limitZones[75] = n3;
        }
        int n4;
        for (int i = 0; turn(i < 4); i++)
        {
            int fptosi2 = fptosi(14.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                n4 = 10;
            else
                n4 = 11;
            Pointer<CDngStatusData>(fptosi2 + self)->limitZones[100] = n4;
        }
        int n5;
        for (int i = 0; turn(i < 4); i++)
        {
            int fptosi2 = fptosi(23.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                n5 = 10;
            else
                n5 = 11;
            Pointer<CDngStatusData>(fptosi2 + self)->limitZones[125] = n5;
        }
    }

    // int CDngStatusData::SearchItemIndexNo(int): an item's index in the bag, -1 if none.
    DC_FUNCTION(0x1bd940, "SearchItemIndexNo__14CDngStatusDataFi", int, CDngStatusData_SearchItemIndexNo, (Pointer<CDngStatusData> self, int a1))
    {
        if (a1 >= 132 && a1 < 257)
        {
            for (int i = 0; turn(i < 3); i++)
            {
                if (self->slotItems[i] == a1)
                    return i;
            }
        }
        if (a1 >= 132 && a1 < 257)
        {
            for (int i = 0; turn(i < self->packSize); i++)
            {
                if (self->items[i] == a1)
                    return i;
            }
        }
        if (a1 >= 81 && a1 < 132)
        {
            for (int i = 0; turn(i < 40); i++)
            {
                if (self->attachStock[i].itemId == a1)
                    return i;
            }
        }
        if (a1 >= 257)
        {
            for (int i = 0; turn(i < self->partySize); i++)
            {
                for (int i2 = 0; turn(i2 < 10); i2++)
                {
                    if (self->charaWeapons[i].weapons[i2].weaponId == a1)
                        return i2;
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
                int items = self->items[i2];
                if (items >= 132 && items < 257)
                    i++;
            }
            for (int i2 = 0; turn(i2 < 3); i2++)
            {
                if (self->slotItems[i2] != -1)
                    i += self->slotCounts[i2];
            }
            if (i >= self->packSize)
                return 1;
        }
        if (a1 < 81)
            return 0;
        if (a1 >= 132)
            return 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < 40); i2++)
        {
            int itemId = self->attachStock[i2].itemId;
            if (itemId >= 81 && itemId < 132)
                i++;
        }
        if (i < 40)
            return 0;
        return 2;
    }

    // int CDngStatusData::GetItem(int, int): an item got: an item, weapon or attachment copied in (printed if none
    // fits).
    DC_FUNCTION(0x1be060, "GetItem__14CDngStatusDataFii", int, CDngStatusData_GetItem, (Pointer<CDngStatusData> self, int a1, int a2))
    {
        printf(0x29bda0 /* "GetITEM No === %d\n" */, a1, a2);
        if (a1 >= 132 && a1 < 257)
        {
            int i = 0;
            for (;;)
            {
                if (i >= 103)
                    goto L1;
                loopTurned();
                if (self->items[i] < 132)
                    break;
                i++;
            }
            if (a1 == 238)
            {
                self->gotItemEE = 1;
                return 0;
            }
            int i2 = 0;
            for (int i3 = 0; turn(i3 < 103); i3++)
            {
                if (self->items[i3] >= 132)
                    i2++;
            }
            for (int i3 = 0; turn(i3 < 3); i3++)
            {
                if (self->slotItems[i3] != -1)
                    i2 += self->slotCounts[i3];
            }
            if (self->packSize < i2 + 1)
                self->stockFull = 1;
            int itemDataToHaveCopy = ItemDataToHaveCopy(a1);
            if (self->stockFull)
            {
                for (int i3 = 0; turn(i3 < 3); i3++)
                {
                    Pointer<CDngStatusData> dngStatusData(((self->packSize + i3) << 1) + self.address);
                    if (dngStatusData->items[0] == -1)
                    {
                        dngStatusData->items[0] = a1;
                        self->itemCounts[self->packSize + i3] = itemDataToHaveCopy;
                        return i;
                    }
                }
            }
            else
            {
                self->items[i] = a1;
                self->itemCounts[i] = itemDataToHaveCopy;
            }
            return i;
        }
    L1:
        if (a1 >= 81 && a1 < 132)
        {
            for (int i = 0; turn(i < 43); i++)
            {
                if (self->attachStock[i].itemId < 81)
                {
                    self->attachStock[i].itemId = a1;
                    SetAttachMentValue(a1, i, int16_t(a2), 0);
                    int i2 = 0;
                    for (int i3 = 0; turn(i3 < 43); i3++)
                    {
                        int itemId = self->attachStock[i3].itemId;
                        if (itemId >= 81 && itemId < 132)
                            i2++;
                    }
                    if (i2 >= 41)
                        self->stockFull++;
                    return i;
                }
            }
        }
        if (a1 >= 257)
        {
            printf(0x29bdc0 /* "get weapon!! %d\n" */, a1);
            int n = int8_t(ItemPutListTbl12[a1 * 76 + 750]);
            int i = 0;
            for (;;)
            {
                if (i >= 11)
                    return -1;
                loopTurned();
                if (self->charaWeapons[n].weapons[i].weaponId < 257)
                    break;
                i++;
            }
            WepDataListToHaveCopy(a1, AddressOf(self, charaWeapons[n].weapons[i]));
            int i2 = 0;
            for (int i3 = 0; turn(i3 < 10); i3++)
            {
                if (self->charaWeapons[n].weapons[i3].weaponId >= 257)
                    i2++;
            }
            if (i2 >= 10)
                self->stockFull = 1;
            return i;
        }
        return -1;
    }

    // void CDngStatusData::LostGateKey(): the gate key taken away.
    DC_FUNCTION(0x1bdbc0, "LostGateKey__14CDngStatusDataFv", void, CDngStatusData_LostGateKey, (Pointer<CDngStatusData> self))
    {
        for (int i = 0; turn(i < 103); i++)
        {
            if (self->items[i] == 195)
                self->items[i] = -1;
            if (self->items[i] == 196)
                self->items[i] = -1;
            if (self->items[i] == 198)
                self->items[i] = -1;
            if (self->items[i] == 201)
                self->items[i] = -1;
            if (self->items[i] == 202)
                self->items[i] = -1;
            if (self->items[i] == 203)
                self->items[i] = -1;
            if (self->items[i] == 204)
                self->items[i] = -1;
            if (self->items[i] == 205)
                self->items[i] = -1;
            if (self->items[i] == 206)
                self->items[i] = -1;
            int items = self->items[i];
            if (items >= 216 && items < 223)
                self->items[i] = -1;
        }
    }

    // void CDngStatusData::GetAtraData(int, int, int): a floor's Atla data.
    DC_FUNCTION(0x1bf950, "GetAtraData__14CDngStatusDataFiii", void, CDngStatusData_GetAtraData, (Pointer<AtlaKind> self, int a1, int a2, int a3))
    {
        if (a1 >= 6)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                int i2 = 0;
                for (;;)
                {
                    if (i2 >= 8)
                        return;
                    loopTurned();
                    if (Pointer<CDngStatusData>(self.address)->atlaSlots[a1 * 320 + (a2 * 8 + i2)] == -2)
                        break;
                    i2++;
                }
                Pointer<CDngStatusData>(self.address)->atlaSlots[a1 * 320 + (a2 * 8 + i2)] = -3;
                Member(AtlaKind, left, a3 * 12 + (a1 * 1200 + self.address) + 8320)--;
                if (Member(AtlaKind, left, a3 * 12 + (a1 * 1200 + self.address) + 8320))
                    return;
                Pointer<AtlaKind>(a3 * 12 + (a1 * 1200 + self.address) + 8312)->id = -1;
                return;
            }
            loopTurned();
            if (Pointer<CDngStatusData>(self.address)->atlaSlots[a1 * 320 + (a2 * 8 + i)] == a3)
                break;
            i++;
        }
        Pointer<CDngStatusData>(self.address)->atlaSlots[a1 * 320 + (a2 * 8 + i)] = -3;
        Member(AtlaKind, left, a3 * 12 + (a1 * 1200 + self.address) + 8320)--;
        if (Member(AtlaKind, left, a3 * 12 + (a1 * 1200 + self.address) + 8320))
            return;
        Pointer<AtlaKind>(a3 * 12 + (a1 * 1200 + self.address) + 8312)->id = -1;
    }

    // void CUserStatus::Init(): a character's status set up, its event flags cleared.
    DC_FUNCTION(0x1bede0, "Init__11CUserStatusFv", void, CUserStatus_Init, (Pointer<CDngStatusData> self))
    {
        for (int i = 0; turn(i < 6); i++)
            self->thirst[i] = 0.0f;
        self->word8B08 = 0;
        self->pickUpShown = 0;
        self->limitZone = -1;
        CUserStatus_ClearEventFlag(self);
        for (int i = 0; turn(i < 6); i++)
            self->lifeSteps[i] = 0;
        for (int i = 0; turn(i < 6); i++)
        {
            self->userWords8A8C[i] = 0;
            self->userWords8A74[i] = 0;
            self->waterSteps[i] = 0;
        }
    }

    // void CUserStatus::Step(int): a character's frame: its life and thirst over time (AddNowLife).
    DC_FUNCTION(0x1bea50, "Step__11CUserStatusFi", void, CUserStatus_Step, (Pointer<CDngStatusData> self, int a1))
    {
        if (self->pickUpShown)
            return;
        Float f2 = 0.003f * (1.0f + 0.2f * Float(self->dungeon));
        if (!self->word8B08 && !a1)
        {
            Pointer<CDngStatusData> dngStatusData((self->chara << 2) + self.address);
            if (dngStatusData->water[0] <= 0.0f)
                dngStatusData->water[0] = 0.0f;
            else
            {
                if (self->limitZone == 11)
                    f2 = 5.0f * f2;
                int statusFlags = world().nowWeaponHave->statusFlags;
                if (statusFlags & 8)
                    f2 *= 0.8f;
                if (statusFlags & 16)
                    f2 *= 2.0f;
                if (!a1)
                    dngStatusData->water[0] -= f2;
                Pointer<CDngStatusData> dngStatusData2((self->chara << 2) + self.address);
                if (dngStatusData2->water[0] <= 0.0f)
                    dngStatusData2->water[0] = 0.0f;
            }
            Pointer<CDngStatusData> dngStatusData2((self->chara << 2) + self.address);
            if (dngStatusData2->water[0] <= 0.0f)
                dngStatusData2->thirst[0] += 0.008333334f;
            int n = int(AddressOf(self, thirst[self->chara]).address);
            if (Element(CDngStatusData, thirst, uint32_t(n)) >= 1.0f)
            {
                Element(CDngStatusData, thirst, uint32_t(n)) = 0.0f;
                CUserStatus_AddNowLife(self, self->chara, -1, 10.0f);
            }
        }
        for (int i = 0; turn(i < 6); i++)
        {
            int waterSteps = self->waterSteps[i];
            if (waterSteps)
            {
                self->water[i] += Float(waterSteps);
                if (self->waterSteps[i] < 0)
                {
                    Float f3 = Float(self->nextWater[i]);
                    if (self->water[i] <= f3)
                    {
                        self->water[i] = f3;
                        self->waterSteps[i] = 0;
                    }
                }
                if (self->waterSteps[i] > 0)
                {
                    Float f3 = Float(self->nextWater[i]);
                    if (self->water[i] >= f3)
                    {
                        self->water[i] = f3;
                        self->waterSteps[i] = 0;
                    }
                }
            }
        }
        for (int i = 0; turn(i < 6); i++)
        {
            int lifeSteps = self->lifeSteps[i];
            if (lifeSteps)
            {
                self->hp[i] += lifeSteps;
                if (self->lifeSteps[i] < 0)
                {
                    int nextLife = self->nextLife[i];
                    if (nextLife >= self->hp[i])
                    {
                        self->hp[i] = nextLife;
                        self->lifeSteps[i] = 0;
                    }
                }
                if (self->lifeSteps[i] > 0)
                {
                    int nextLife = self->nextLife[i];
                    if (self->hp[i] >= nextLife)
                    {
                        self->hp[i] = nextLife;
                        self->lifeSteps[i] = 0;
                    }
                }
            }
        }
    }

    // void CUserStatus::AddNowLife(int, short, float): life added or taken.
    DC_FUNCTION(0x1be710, "AddNowLife__11CUserStatusFisf", void, CUserStatus_AddNowLife, (Pointer<CDngStatusData> self, int a1, int a2, Float a3))
    {
        if (self->lifeSteps[a1])
        {
            self->hp[a1] = uint16_t(self->nextLife[a1]);
            self->lifeSteps[a1] = 0;
        }
        if (0.0f == a3)
        {
            self->hp[a1] += a2;
            if (self->hp[a1] <= 0)
                self->hp[a1] = 0;
            int hpMax = self->hpMax[a1];
            if (self->hp[a1] < hpMax)
                return;
            self->hp[a1] = hpMax;
            return;
        }
        self->nextLife[a1] = self->hp[a1] + a2;
        if (self->nextLife[a1] <= 0)
            self->nextLife[a1] = 0;
        int hpMax = self->hpMax[a1];
        if (self->nextLife[a1] >= hpMax)
            self->nextLife[a1] = hpMax;
        self->lifeSteps[a1] = fptosi(a3 * (Float(self->nextLife[a1] - self->hp[a1]) / 100.0f));
        if (self->lifeSteps[a1])
            return;
        if (self->nextLife[a1] - self->hp[a1] < 0)
        {
            self->lifeSteps[a1] = -1;
            return;
        }
        self->lifeSteps[a1] = 1;
    }

    // void CUserStatus::SetNextLife(int, short, float): the life to reach set.
    DC_FUNCTION(0x1be900, "SetNextLife__11CUserStatusFisf", void, CUserStatus_SetNextLife, (Pointer<CDngStatusData> self, int a1, int a2, Float a3))
    {
        if (self->lifeSteps[a1])
        {
            self->hp[a1] = uint16_t(self->nextLife[a1]);
            self->lifeSteps[a1] = 0;
        }
        if (int16_t(a2) <= 0)
            a2 = 0;
        int hpMax = self->hpMax[a1];
        if (int16_t(a2) >= hpMax)
            a2 = int16_t(hpMax);
        if (0.0f == a3)
        {
            self->hp[a1] = a2;
            return;
        }
        self->nextLife[a1] = a2;
        self->lifeSteps[a1] = fptosi(a3 * (Float(self->nextLife[a1] - self->hp[a1]) / 100.0f));
        if (self->lifeSteps[a1])
            return;
        if (self->nextLife[a1] - self->hp[a1] < 0)
        {
            self->lifeSteps[a1] = -1;
            return;
        }
        self->lifeSteps[a1] = 1;
    }

    // void CUserStatus::AddDrink(int, short, float): water drunk.
    DC_FUNCTION(0x1be510, "AddDrink__11CUserStatusFisf", void, CUserStatus_AddDrink, (Pointer<CDngStatusData> self, int a1, int a2, Float a3))
    {
        if (self->waterSteps[a1])
        {
            self->water[a1] = Float(self->nextWater[a1]);
            self->waterSteps[a1] = 0;
        }
        if (0.0f == a3)
        {
            self->water[a1] += Float(a2);
            Float waterMax = self->waterMax[a1];
            if (self->water[a1] < waterMax)
                return;
            self->water[a1] = waterMax;
            return;
        }
        self->nextWater[a1] = fptosi(self->water[a1] + Float(a2));
        if (self->nextWater[a1] <= 0)
            self->nextWater[a1] = 0;
        Float waterMax = self->waterMax[a1];
        if (Float(self->nextWater[a1]) >= waterMax)
            self->nextWater[a1] = fptosi(waterMax);
        self->waterSteps[a1] = fptosi(a3 * ((Float(self->nextWater[a1]) - self->water[a1]) / 100.0f));
        if (self->waterSteps[a1])
            return;
        if (Float(self->nextWater[a1]) - self->water[a1] < 0.0f)
        {
            self->waterSteps[a1] = -1;
            return;
        }
        self->waterSteps[a1] = 1;
    }

    // void CDngMessageMan::LimmitZone(): the restriction zone's message by the dungeon's status (UserStatus, gp -
    // 0x6388: the CDngStatusData in the save data).
    DC_FUNCTION(0x1b5b90, "LimmitZone__14CDngMessageManFv", void, CDngMessageMan_LimmitZone, (Pointer<CDngMessageMan> self))
    {
        World &w = world();
        int limitZone = w.dunStatus->limitZone;
        if (limitZone >= 0 && limitZone < 6)
        {
            self->messageId = 11;
            self->itemName1 = w.dunStatus->chara + 50;
        }
        if (w.dunStatus->limitZone == 10)
            self->messageId = 13;
        if (w.dunStatus->limitZone == 11)
            self->messageId = 14;
        self->framesLeft = 240;
        self->altWindow = 0;
    }

    // void getAtraToSaveData(int, int, CSaveData *, int, int): a floor's Atlas given to the save data (AtraPartsGet,
    // AtraChipGet).
    DC_FUNCTION(0x1b7470, "getAtraToSaveData__FiiP9CSaveDataii", void, getAtraToSaveData, (int a0, int a1, int a2, int a3, int a4))
    {
        printf(0x29bc70 /* "GET ATRA [%d] !!\n" */, a0, a2, a3, a4);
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
        Pointer<AtlaKind> lists = Element(AtlaKindLists, lists, (AtraAppearData + a0 * 4).address);
        int splitFloors = Element(AtlaFloorRanges, splitFloors, (CenterFloorTbl + a0 * 4).address);
        uint32_t endFloors = Element(AtlaFloorRanges, endFloors, (MaxFloorTbl + a0 * 4).address);
        int i = 0;
        int i2 = 0;
        int i3 = 0;
        while (turn(lists[i].id != -1))
        {
            int floorSpec = lists[i].floorSpec;
            if (floorSpec == -1)
                i2 += lists[i].left;
            if (floorSpec == -2)
                i3 += lists[i].left;
            if (floorSpec != -1 && floorSpec != -2)
                CDngStatusData_SetGetAtra(w.dunStatus, a0, floorSpec - 1, i);
            i++;
        }
        for (int i4 = 0; turn(i4 < i2); i4++)
        {
            int n = 0;
            while (turn(!n))
            {
                int fptosi2 = fptosi(Float(splitFloors - 1) * Float(rand()) / 2.1474836e+09f);
                if (CDngStatusData_GetMaxAtraNum(w.dunStatus, a0, fptosi2) < 8 && chkAtraFloor(a0, fptosi2 + 1))
                {
                    CDngStatusData_SetGetAtra(w.dunStatus, a0, fptosi2, -2);
                    n = 1;
                }
            }
        }
        for (int i4 = 0; turn(i4 < i3); i4++)
        {
            int n = 0;
            while (turn(!n))
            {
                int n2 = fptosi(Float(int(endFloors - splitFloors - 1)) * Float(rand()) / 2.1474836e+09f) + splitFloors;
                if (CDngStatusData_GetMaxAtraNum(w.dunStatus, a0, n2) < 8 && chkAtraFloor(a0, n2 + 1))
                {
                    CDngStatusData_SetGetAtra(w.dunStatus, a0, n2, -2);
                    n = 1;
                }
            }
        }
        for (int i4 = 0; turn(i4 < i); i4++)
        {
            w.dunStatus->atlaKinds[i4 + a0 * 100].id = lists[i4].id;
            w.dunStatus->atlaKinds[i4 + a0 * 100].floorSpec = lists[i4].floorSpec;
            w.dunStatus->atlaKinds[i4 + a0 * 100].left = lists[i4].left;
        }
    }

    // int BtAtraFloorCyoice(int, int, int *): the floors an Atla goes to picked (rand).
    DC_FUNCTION(0x1c0d20, "BtAtraFloorCyoice__FiiPi", int, BtAtraFloorCyoice, (int a0, int a1, int a2))
    {
        Frame<0x690> frame;
        Pointer<BtAtraFloorCyoiceFrame> btAtraFloorCyoiceFrame(frame + 0x0);
        World &w = world();
        if (a0 >= 6)
            return 0;
        CDngStatusData_GetMaxAtraNum(w.dunStatus, a0, a1);
        int splitFloors = Element(AtlaFloorRanges, splitFloors, (CenterFloorTbl + a0 * 4).address);
        CDngStatusData_SetCopyAtraList(w.dunStatus, a0, a1, a2);
        for (int i = 0; turn(i < 100); i++)
        {
            int n = a0 * 15;
            int n2 = i * 12 + (n * 80 + w.dunStatus.address);
            btAtraFloorCyoiceFrame->kinds[i].id = Pointer<AtlaKind>(n2 + 8312)->id;
            btAtraFloorCyoiceFrame->kinds[i].floorSpec = Member(AtlaKind, floorSpec, uint32_t(n2 + 8316));
            btAtraFloorCyoiceFrame->kinds[i].left = Member(AtlaKind, left, uint32_t(n2 + 8320));
        }
        int n = -1;
        if (splitFloors - 1 < a1)
            n = -2;
        int i = 0;
        for (int i2 = 0; turn(i2 < 8); i2++)
        {
            int n2 = *Pointer<uint32_t>(a2 + i2 * 4);
            if (n2 >= 0)
                i++;
            else if (n2 == -2)
            {
                int n3 = 0;
                while (turn(!n3))
                {
                    int fptosi2 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                    if (btAtraFloorCyoiceFrame->kinds[fptosi2].id != -1 && btAtraFloorCyoiceFrame->kinds[fptosi2].left > 0 && n == btAtraFloorCyoiceFrame->kinds[fptosi2].floorSpec)
                    {
                        *Pointer<uint32_t>(a2 + i2 * 4) = fptosi2;
                        btAtraFloorCyoiceFrame->kinds[fptosi2].left--;
                        n3 = 1;
                    }
                }
                i++;
            }
        }
        for (int i2 = 0; turn(i2 < 8); i2++)
            btAtraFloorCyoiceFrame->picks[i2] = -1;
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 8)
            {
                memcpy(a2, AddressOf(btAtraFloorCyoiceFrame, picks[0]), 32);
                return i;
            }
            loopTurned();
            int n2 = *Pointer<uint32_t>(a2 + i3 * 4);
            if (n2 >= 0)
            {
                btAtraFloorCyoiceFrame->picks[i2] = n2;
                i2++;
            }
            i3++;
        }
    }

    // chkAtraFloor(int, int): a leaf (no calls).
    DC_FUNCTION(0x1c0940, "chkAtraFloor__Fii", int, chkAtraFloor, (int a0, int a1))
    {
        if (a0 >= 6)
            return 0;
        int n = noEntryTbl[a0];
        int i = 0;
        for (;;)
        {
            int n2 = *Pointer<uint32_t>(n + i * 4);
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
    DC_FUNCTION(0x1c0fc0, "setCollisionData__FP11CDungeonMapP6CCPolyPfff", int, setCollisionData, (Pointer<CDungeonParts> a0, int a1, Pointer<FVector> a2, Float a3, Float a4))
    {
        Frame<0x110> frame;
        Pointer<SetCollisionDataFrame> setCollisionDataFrame(frame + 0x0);
        Pointer<BoxCorners> boxCorners(frame + 0x90);
        Pointer<FVector> vector(frame + 0x100);
        int i = 0;
        boxCorners->maxX = a2->x + a3;
        Float f2 = a3 * a4;
        boxCorners->maxY = a2->y + f2;
        boxCorners->maxZ = a2->z + a3;
        boxCorners->minX = a2->x - a3;
        boxCorners->minY = a2->y - f2;
        boxCorners->minZ = a2->z - a3;
        copyBlock(AddressOf(setCollisionDataFrame, steps[0]), 0x279e60, 72, 16);
        if (Pointer<DngMap>(a0.address)->mapNumber != 1)
        {
            int mainFrame;
            int mainTurns;
            for (int i2 = 0; turn(a0->subFrames[i2 * 116 + 292]); i2++)
            {
                if (i2 == -1)
                    mainFrame = 0;
                else
                    mainFrame = Member(CDungeonParts, mainFrame, i2 * 464 + a0.address + 1180).address;
                if (mainFrame)
                {
                    sceVu0CopyVector(vector, a0.address + i2 * 464 + 1440);
                    int fptosi2 = fptosi(a0->subTurns[i2 * 116 + 292]);
                    if (i2 == -1)
                        mainTurns = 0;
                    else
                        mainTurns = Member(CDungeonParts, mainTurns, i2 * 464 + a0.address + 1184);
                    int i3 = fptosi2 + mainTurns;
                    if (i3 >= 4)
                        i3 -= 3;
                    if (i3 == 3)
                        i3 = -1;
                    CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i3)) / 180.0f, 0.0f);
                    CFrame_SetPosition(mainFrame, vector);
                    i += CFrame_PickUpNearPoly(mainFrame, a1 + i * 80, boxCorners);
                }
            }
            int i2 = 0;
            for (;;)
            {
                if (i2 >= 24)
                {
                    int createCollision = CDungeonMap_CreateCollision(a0, a1, boxCorners, i);
                    return CDranMapField_AddCollision(world().nowDranMapField, a1, createCollision, boxCorners);
                }
                loopTurned();
                if (Pointer<DngTreasureBox>(i2 * 64 + a0.address + 46688)->used)
                {
                    int treasureBoxCollision = Pointer<DngMap>(a0.address)->treasureBoxCollision;
                    CFrame_SetPosition(treasureBoxCollision, i2 * 64 + a0.address + 46704);
                    i += CFrame_PickUpNearPoly(treasureBoxCollision, a1 + i * 80, boxCorners);
                }
                i2++;
            }
        }
        int mainFrame;
        int mainTurns;
        for (int i2 = 0; turn(i2 < 9); i2++)
        {
            int fptosi2 = fptosi(a2->x / 160.0f);
            int fptosi3 = fptosi(a2->z / 160.0f);
            int n = fptosi2 + setCollisionDataFrame->steps[i2].dx;
            int n2 = fptosi3 + setCollisionDataFrame->steps[i2].dz;
            if (n >= 0 && n < 20 && n2 >= 0 && n2 < 20)
            {
                int part = Pointer<DngCell>(((n + n2 * 20) << 4) + a0.address + 40016)->part;
                if (part == -1)
                    mainFrame = 0;
                else
                    mainFrame = Member(CDungeonParts, mainFrame, part * 464 + a0.address + 1180).address;
                if (mainFrame)
                {
                    Float f3 = Float(Member(DngCell, word04, ((n + n2 * 20) << 4) + a0.address + 40020));
                    if (part == -1)
                        mainTurns = 0;
                    else
                        mainTurns = Member(CDungeonParts, mainTurns, part * 464 + a0.address + 1184);
                    Float f4 = f3 + Float(mainTurns);
                    if (f4 > 3.0f)
                        f4 -= 3.0f;
                    if (3.0f == f4)
                        f4 = -1.0f;
                    CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * f4) / 180.0f, 0.0f);
                    CFrame_SetPosition2(mainFrame, 160.0f * Float(n), 0.0f, 160.0f * Float(n2));
                    i += CFrame_PickUpNearPoly(mainFrame, a1 + i * 80, boxCorners);
                }
            }
        }
        for (int i2 = 0; turn(i2 < 24); i2++)
        {
            if (Pointer<DngTreasureBox>(i2 * 64 + a0.address + 46688)->used)
            {
                int treasureBoxCollision = Pointer<DngMap>(a0.address)->treasureBoxCollision;
                CFrame_SetPosition(treasureBoxCollision, i2 * 64 + a0.address + 46704);
                i += CFrame_PickUpNearPoly(treasureBoxCollision, a1 + i * 80, boxCorners);
            }
        }
        return CDungeonMap_CreateCollision(a0, a1, boxCorners, i);
    }

    // ClearGateKeyStack(): a leaf (no calls).
    DC_FUNCTION(0x1b5640, "ClearGateKeyStack__Fv", void, ClearGateKeyStack, ())
    {
        for (int i = 0; turn(i < 32); i++)
            gateKeyStack->keys[i] = -1;
    }

    // SetGateKeyStack(int): a leaf (no calls).
    DC_FUNCTION(0x1b5680, "SetGateKeyStack__Fi", int, SetGateKeyStack, (int a0))
    {
        if (a0 == -1)
            return 0;
        for (int i = 0; turn(i < 32); i++)
        {
            if (a0 == gateKeyStack->keys[i])
                return 0;
        }
        for (int i = 0; turn(i < 32); i++)
        {
            if (gateKeyStack->keys[i] == -1)
            {
                gateKeyStack->keys[i] = a0;
                return 1;
            }
        }
        return 0;
    }

    // NameExchg(char *, int): it calls strcpy, strcat.
    DC_FUNCTION(0x1b5740, "NameExchg__FPci", int, NameExchg, (int a0, int a1))
    {
        strcpy(nameblock, *Pointer<uint32_t>(a1 * 8 + 0x2a1fbc));
        strcat(nameblock, a0);
        return nameblock.address;
    }

    // CCollisionData::Set(float *, int, int, float, float, int, int, int, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1b57a0, "Set__14CCollisionDataFPfiiffiiii", int, CCollisionData_Set, (Pointer<CollisionEntry> self, int a1, int a2, int a3, Float a4, Float a5, int a6, int a7, int a8, int a9))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 96)
                return 0;
            loopTurned();
            if (!Pointer<CCollisionData>(self.address)->used[i])
                break;
            i++;
        }
        Pointer<CCollisionData>(self.address)->used[i] = 1;
        sceVu0CopyVector(self.address + i * 160, a1);
        self->vec10[i * 40 + 2] = 0.0f;
        self->vec10[i * 40 + 1] = 0.0f;
        self->vec10[i * 40] = 0.0f;
        self->vec10[i * 40 + 3] = 1.0f;
        self->vec20[i * 40 + 2] = 0.0f;
        self->vec20[i * 40 + 1] = 0.0f;
        self->vec20[i * 40] = 0.0f;
        self->vec20[i * 40] = 1.0f;
        self[i].word34 = a2;
        self[i].vecScale = a5;
        self[i].life = a3;
        self[i].radius = a4;
        self[i].targetMask = a6;
        self[i].word4C = a7;
        self[i].attribute = a8;
        self[i].word54 = a9;
        self[i].tagKind = -1;
        self[i].ownerUnit = -1;
        self[i].tagId = -1;
        self[i].word64 = 0;
        self[i].word6C = 1;
        self[i].word68 = -1;
        self[i].kickBackZ = 0.0f;
        self[i].kickBackY = 0.0f;
        self[i].kickBackX = 0.0f;
        self[i].word8C = 1.0f;
        self[i].word90 = 0.0f;
        self[i].word94 = 0.0f;
        self[i].kickBackKind = 0;
        self[i].hitInterval = 0;
        self[i].hitTimer = 0;
        Pointer<CCollisionData>(self.address)->lastSet = i;
        return i;
    }

    // CCollisionData::SetKickBack(float *, float, float, int): a leaf (no calls).
    DC_FUNCTION(0x1b5ae0, "SetKickBack__14CCollisionDataFPfffi", void, CCollisionData_SetKickBack, (Pointer<CCollisionData> self, Pointer<FVector> a1, Float a2, Float a3, int a4))
    {
        self->entries[self->lastSet].kickBackX = a1->x;
        self->entries[self->lastSet].kickBackY = a1->y;
        self->entries[self->lastSet].kickBackZ = a1->z;
        self->entries[self->lastSet].word90 = a2;
        self->entries[self->lastSet].word94 = a3;
        self->entries[self->lastSet].kickBackKind = a4;
    }

    // CDngMessageMan::SetStatus_Dry(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b5c30, "SetStatus_Dry__14CDngMessageManFfff", void, CDngMessageMan_SetStatus_Dry, (Pointer<CDngMessageMan> self, Float a1, Float a2, Float a3))
    {
        Float f2 = 0.1f * a1;
        if (f2 < a3 && self->messageId == 170)
            self->messageId = -1;
        if (0.0f < a3 && self->messageId == 171)
            self->messageId = -1;
        if (f2 <= 0.5f + a2 && f2 > a3 - 0.5f && self->messageId == -1)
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
        Pointer<FMatrix> matrix(frame + 0x50);
        Pointer<FVector> vector(frame + 0x80);
        CFrame_GetLWMatrix(CFrame_SearchFrame(a0, a3), matrix);
        CCamera_SetRef(a1, vector);
        CFrame_GetLWMatrix(CFrame_SearchFrame(a0, a2), matrix);
        CCamera_SetPos(a1, vector);
    }

    // getFramePos(CFrameVu1 *, char *, float *): it calls CFrame::SearchFrame, CFrame::GetWorldPosition.
    DC_FUNCTION(0x1b6f30, "getFramePos__FP9CFrameVu1PcPf", void, getFramePos, (int a0, int a1, int a2))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        int frame2 = CFrame_SearchFrame(a0, a1);
        vector->z = 0.0f;
        vector->y = 0.0f;
        vector->x = 0.0f;
        vector->w = 0.0f;
        CFrame_GetWorldPosition(frame2, a2, vector);
    }

    // makeWeaponName(char *, int): it calls strcpy, strcat, sprintf.
    DC_FUNCTION(0x1b6f80, "makeWeaponName__FPci", void, makeWeaponName, (int a0, int a1))
    {
        Frame<0x90> frame;
        Pointer<MakeWeaponNameFrame> makeWeaponNameFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x80);
        uint64_t chara45 = weaponNamePrefix().chara45;
        copyBytes(AddressOf(makeWeaponNameFrame, namePrefixes[0]), 0x26b1f0, 16);
        *Pointer<uint64_t>(int(AddressOf(makeWeaponNameFrame, namePrefixes[4]).address)) = chara45;
        uint64_t chara452 = weaponNameFirst().chara45;
        copyBytes(AddressOf(makeWeaponNameFrame, firstWeapons[0]), 0x26b210, 16);
        *Pointer<uint64_t>(int(AddressOf(makeWeaponNameFrame, firstWeapons[4]).address)) = chara452;
        int n = 0;
        if (a1 >= 257)
        {
            if (a1 >= 299 && a1 < 314)
                n = 1;
            if (a1 >= 314 && a1 < 331)
                n = 2;
            if (a1 >= 331 && a1 < 347)
                n = 3;
            if (a1 >= 347 && a1 < 363)
                n = 4;
            if (a1 >= 363)
                n = 5;
        }
        strcpy(a0, 0x29bbe0 /* "dun/item/main_wep/" */);
        strcat(a0, makeWeaponNameFrame->namePrefixes[n]);
        int n2 = a1 - makeWeaponNameFrame->firstWeapons[n];
        if (n2 < 10)
            sprintf(bytes, 0x29bbf8 /* "0%d" */, n2);
        else
            sprintf(bytes, 0x29bc00 /* "%2d" */, n2);
        strcat(a0, bytes);
    }

    // BtGetItemNamePath(char *, char *, int): it calls TransWepNo, makeWeaponName, strcpy, strcat, printf.
    DC_FUNCTION(0x1b7120, "BtGetItemNamePath__FPcPci", void, BtGetItemNamePath, (int a0, int a1, int a2))
    {
        int transWepNo = TransWepNo(a2);
        if (transWepNo >= 257)
            makeWeaponName(a0, transWepNo);
        else
        {
            if (!*(ComItemInfo + (transWepNo * 4 + 2172)).as<uint32_t>())
                transWepNo = 145;
            strcpy(a0, 0x29bc10 /* "dun/item/main_data/" */);
            strcat(a0, *(ComItemInfo + (transWepNo * 4 + 2172)).as<uint32_t>());
        }
        strcpy(a1, a0);
        strcat(a0, 0x29bb38 /* ".mds" */);
        strcat(a1, 0x29bc28 /* ".img" */);
        printf(0x29bc30 /* "mds = %s\n" */, a0);
        printf(0x29bc40 /* "img = %s\n" */, a1);
    }

    // BtGetWeaponNamePath2(char *, char *, int, int): it calls strcpy, sprintf, strcat.
    DC_FUNCTION(0x1b7250, "BtGetWeaponNamePath2__FPcPcii", int, BtGetWeaponNamePath2, (int a0, int a1, int a2, int a3))
    {
        Frame<0x90> frame;
        Pointer<BtGetWeaponNamePath2Frame> btGetWeaponNamePath2Frame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x70);
        uint64_t chara45 = weaponPathPrefix().chara45;
        copyBytes(AddressOf(btGetWeaponNamePath2Frame, pathPrefixes[0]), 0x26b230, 16);
        *Pointer<uint64_t>(int(AddressOf(btGetWeaponNamePath2Frame, pathPrefixes[4]).address)) = chara45;
        int pathPrefixes = btGetWeaponNamePath2Frame->pathPrefixes[a2];
        strcpy(nameWepBuff_mds, pathPrefixes);
        strcpy(nameWepBuff_img, pathPrefixes);
        if (a3 < 10)
            sprintf(bytes, 0x29bbf8 /* "0%d" */, a3);
        else
            sprintf(bytes, 0x29bc00 /* "%2d" */, a3);
        strcat(nameWepBuff_mds, bytes);
        strcat(nameWepBuff_mds, 0x29bc50 /* ".chr" */);
        strcat(nameWepBuff_img, bytes);
        strcat(nameWepBuff_img, 0x29bc58 /* ".cfg" */);
        strcpy(a0, nameWepBuff_mds);
        return strcpy(a1, nameWepBuff_img);
    }

    // BtGetWeaponNamePath3(char *, char *, int): it calls GetWeaponData, printf, BtGetWeaponNamePath2.
    DC_FUNCTION(0x1b73b0, "BtGetWeaponNamePath3__FPcPci", void, BtGetWeaponNamePath3, (int a0, int a1, int a2))
    {
        if (a2 < 257)
            return;
        Pointer<WeaponData> weaponData(GetWeaponData(a2));
        if (!weaponData)
            return;
        int owner = weaponData->owner;
        int n = a2 - defWeapon_2[owner];
        printf(0x29bc60 /* "offset %d\n" */, n, a2);
        BtGetWeaponNamePath2(a0, a1, owner, n);
    }

    // createAttachVolume(int, int): it calls rand, fptosi.
    DC_FUNCTION(0x1b7530, "createAttachVolume__Fii", int, createAttachVolume, (int a0, int a1))
    {
        if (a0 < 91 || a0 >= 95)
            return 0;
        int fptosi2 = fptosi(50.0f * Float(rand()) / 2.1474836e+09f);
        int n = fptosi2 + fptosi(50.0f * Float(rand()) / 2.1474836e+09f);
        int n2 = 1;
        if (n < 31)
            n2 = 2;
        if (n < 16)
            return 3;
        return n2;
    }

    // CCollisionData::CheckHitUser(float *, int, float): it calls sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x1b5920, "CheckHitUser__14CCollisionDataFPfif", int, CCollisionData_CheckHitUser, (Pointer<CollisionEntry> self, int a1, int a2, Float a3))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        sceVu0CopyVector(vector, a1);
        vector->y = 0.0f;
        Float f2 = asFloat(*Pointer<uint32_t>(a1 + 4));
        Float f3 = f2 + a3;
        for (int i = 0; turn(i < 96); i++)
        {
            if (Pointer<CCollisionData>(self.address)->used[i] && a2 & self[i].targetMask && self[i].hitTimer == self[i].hitInterval)
            {
                sceVu0CopyVector(vector2, i * 160 + self.address);
                vector2->y = 0.0f;
                Float distVector2 = DistVector2(vector, vector2);
                Float radius = self[i].radius;
                if (distVector2 <= radius)
                {
                    int n = 1;
                    Float posY = self[i].posY;
                    Float f4 = posY + radius;
                    Float f5 = posY - radius;
                    if (f4 >= f3 && f5 < f3)
                        n = 0;
                    if (f4 >= f2 && f5 < f2)
                        n = 0;
                    if (f4 <= f3 && f5 > f2)
                        n = 0;
                    if (f4 >= f3 && f5 < f2)
                        n = 0;
                    if (!n)
                        return i;
                }
            }
        }
        return -1;
    }

    // LoadCollisionFilePack(unsigned int *, char *, CDataAlloc2<1> *): it calls GetPackFile, printf, exit,
    // LoadCollisionFile.
    DC_FUNCTION(0x1b6e00, "LoadCollisionFilePack__FPUiPcP14CDataAlloc2<1>", int, LoadCollisionFilePack, (int a0, int a1, int a2))
    {
        Frame<0x50> frame;
        Pointer<int> value(frame + 0x4c);
        int packFile2 = GetPackFile2(a0, a1, value);
        if (!packFile2)
        {
            printf(0x29bb90 /* "Model NotFound!!%s\n" */, a1);
            game_exit2(-1);
        }
        return LoadCollisionFile2(packFile2, a2);
    }
}
