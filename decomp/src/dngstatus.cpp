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
    DC_FUNCTION(0x1bd900, "SetNowFloor__14CDngStatusDataFi", void, CDngStatusData_SetNowFloor, (Pointer<CDngStatusData> self, int deepestFloors))
    {
        self->lastFloor = uint8_t(self->floor);
        self->floor = deepestFloors;
        int dungeon = self->dungeon;
        if (self->deepestFloors[dungeon] >= deepestFloors)
            return;
        self->deepestFloors[dungeon] = deepestFloors;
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
        int limitZones = self->limitZones[self->floor + self->dungeon * 25];
        if (limitZones == -1)
            return;
        self->limitZone = limitZones;
    }

    // void CDngStatusData::AddKills(): a kill counted.
    DC_FUNCTION(0x1bf700, "AddKills__14CDngStatusDataFv", void, CDngStatusData_AddKills, (Pointer<CDngStatusData> self))
    {
        int dungeon = self->dungeon;
        int floor2 = self->floor;
        self->floorKills[floor2 + dungeon * 100]++;
    }

    // int CDngStatusData::ChkKills(int, int): a kill count.
    DC_FUNCTION(0x1bf740, "ChkKills__14CDngStatusDataFii", int, CDngStatusData_ChkKills, (Pointer<CDngStatusData> self, int dungeon, int counts))
    {
        return self->floorKills[counts + dungeon * 100];
    }

    // int CDngStatusData::GetLiveUnit(): the characters alive.
    DC_FUNCTION(0x1bdcf0, "GetLiveUnit__14CDngStatusDataFv", int, CDngStatusData_GetLiveUnit, (Pointer<CDngStatusData> self))
    {
        int i = 0;
        for (int partySize = 0; turn(partySize < self->partySize); partySize++)
        {
            if (self->hp[partySize] > 0)
                i++;
        }
        return i;
    }

    // int CDngStatusData::LostItem(int): an item taken away.
    DC_FUNCTION(0x1bdb60, "LostItem__14CDngStatusDataFi", void, CDngStatusData_LostItem, (Pointer<CDngStatusData> self, int items))
    {
        for (int item = 0; turn(item < 103); item++)
        {
            if (self->items[item] == items)
            {
                self->items[item] = -1;
                self->itemCounts[item] = 0;
                return;
            }
        }
    }

    // int CDngStatusData::CheckActItemSlot(int): an item's active slot, -1 if none.
    DC_FUNCTION(0x1be460, "CheckActItemSlot__14CDngStatusDataFi", int, CDngStatusData_CheckActItemSlot, (Pointer<CDngStatusData> self, int slotItems))
    {
        for (int slotItem = 0; turn(slotItem < 3); slotItem++)
        {
            if (self->slotItems[slotItem] == slotItems)
                return slotItem;
        }
        return -1;
    }

    // int CDngStatusData::CheckDefaultWeapon(int): whether a weapon is a default one.
    DC_FUNCTION(0x1be4b0, "CheckDefaultWeapon__14CDngStatusDataFi", int, CDngStatusData_CheckDefaultWeapon, (Pointer<CDngStatusData> self, int weaponSlot))
    {
        if (defWeapon_3[weaponSlot] == self->charaWeapons[weaponSlot].weapons[self->weaponSlots[weaponSlot]].weaponId)
            return 0;
        return 1;
    }

    // int CDngStatusData::CheckWeaponUser(int): a weapon's user.
    DC_FUNCTION(0x1bded0, "CheckWeaponUser__14CDngStatusDataFi", int, CDngStatusData_CheckWeaponUser, (Pointer<CDngStatusData> self, int unit))
    {
        int n = -1;
        if (unit >= 257 && unit < 299)
            n = 0;
        if (unit >= 299 && unit < 314)
            n = 1;
        if (unit >= 314 && unit < 331)
            n = 2;
        if (unit >= 331 && unit < 347)
            n = 3;
        if (unit >= 347 && unit < 363)
            n = 4;
        if (unit < 363)
            return n;
        if (unit < 377)
            return 5;
        return n;
    }

    // int CDngStatusData::CheckWeaponRot(int): a weapon's user's turn (CheckWeaponUser).
    DC_FUNCTION(0x1bdf90, "CheckWeaponRot__14CDngStatusDataFi", int, CDngStatusData_CheckWeaponRot, (Pointer<CDngStatusData> self, int unit))
    {
        int weaponUser = CDngStatusData_CheckWeaponUser(self, unit);
        if (weaponUser == -1)
            return -1;
        if (unit < 257)
            return -1;
        int i = 0;
        for (int weapon = 0; turn(weapon < 10); weapon++)
        {
            if (self->charaWeapons[weaponUser].weapons[weapon].weaponId >= 257)
                i++;
        }
        return i;
    }

    // int CDngStatusData::GetAtraNum(int, int): the Atlas got on a floor.
    DC_FUNCTION(0x1bf770, "GetAtraNum__14CDngStatusDataFii", int, CDngStatusData_GetAtraNum, (Pointer<CDngStatusData> self, int dungeon, int counts))
    {
        if (dungeon == 6)
            return 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < 8); i2++)
        {
            if (self->atlaSlots[i2 + counts * 8 + dungeon * 320] == -3)
                i++;
        }
        return i;
    }

    // int CDngStatusData::GetMaxAtraNum(int, int): the Atlas on a floor.
    DC_FUNCTION(0x1bf7f0, "GetMaxAtraNum__14CDngStatusDataFii", int, CDngStatusData_GetMaxAtraNum, (Pointer<CDngStatusData> self, int dunNumber, int counts))
    {
        if (dunNumber == 6)
            return 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < 8); i2++)
        {
            if (self->atlaSlots[i2 + counts * 8 + dunNumber * 320] != -1)
                i++;
        }
        return i;
    }

    // int CDngStatusData::SetGetAtra(int, int, int): an Atla marked got.
    DC_FUNCTION(0x1bf870, "SetGetAtra__14CDngStatusDataFiii", void, CDngStatusData_SetGetAtra, (Pointer<CDngStatusData> self, int dunNumber, int a2, int atlaSlots))
    {
        if (dunNumber == 6)
            return;
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->atlaSlots[i + a2 * 8 + dunNumber * 320] == -1)
            {
                self->atlaSlots[i + a2 * 8 + dunNumber * 320] = atlaSlots;
                return;
            }
        }
    }

    // void CDngStatusData::SetCopyAtraList(int, int, int *): a floor's Atla list copied.
    DC_FUNCTION(0x1bf8f0, "SetCopyAtraList__14CDngStatusDataFiiPi", void, CDngStatusData_SetCopyAtraList, (Pointer<CDngStatusData> self, int dunNumber, int a2, Pointer<int> out))
    {
        if (dunNumber == 6)
            return;
        for (int i = 0; turn(i < 8); i++)
            out[i] = self->atlaSlots[i + a2 * 8 + dunNumber * 320];
    }

    // int CUserStatus::ChkEventFlag(int): a character's event flag (printed when out of range).
    DC_FUNCTION(0x1bdac0, "ChkEventFlag__11CUserStatusFi", int, CUserStatus_ChkEventFlag, (Pointer<CDngStatusData> self, int eventFlag))
    {
        if (eventFlag >= 0 || eventFlag < 51)
            return self->eventFlags[eventFlag];
        printf(0x29bd90 /* "err flag\n" */, eventFlag);
        return 0;
    }

    // void CUserStatus::ClearEventFlag(): a character's event flags cleared.
    DC_FUNCTION(0x1bdb20, "ClearEventFlag__11CUserStatusFv", void, CUserStatus_ClearEventFlag, (Pointer<CDngStatusData> self))
    {
        for (int eventFlag = 0; turn(eventFlag < 50); eventFlag++)
            self->eventFlags[eventFlag] = 0;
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
        *AddressOf(dngStatusInitFrame, firstWeapons[4]).as<uint64_t>() = chara45;
        uint64_t chara452 = charaStatusInit6().chara45;
        copyBytes(AddressOf(dngStatusInitFrame, startHp[0]), 0x26b570 /* "F" */, 16);
        *AddressOf(dngStatusInitFrame, startHp[4]).as<uint64_t>() = chara452;
        uint64_t chara453 = charaStatusInit4348().chara45;
        copyBytes(AddressOf(dngStatusInitFrame, startDefense[0]), 0x26b590, 16);
        *AddressOf(dngStatusInitFrame, startDefense[4]).as<uint64_t>() = chara453;
        for (int charaWeapon = 0; turn(charaWeapon < 6); charaWeapon++)
        {
            int startHp = int16_t(dngStatusInitFrame->startHp[charaWeapon]);
            self->hpMax[charaWeapon] = startHp;
            self->hp[charaWeapon] = startHp;
            self->defense[charaWeapon] = dngStatusInitFrame->startDefense[charaWeapon];
            self->statusErrors[charaWeapon] = 0;
            self->statusTimers[charaWeapon] = 0;
            self->weaponSlots[charaWeapon] = -1;
            for (int weapon = 0; turn(weapon < 11); weapon++)
                self->charaWeapons[charaWeapon].weapons[weapon].weaponId = -1;
            self->waterMax[charaWeapon] = 30.0f;
            self->water[charaWeapon] = 30.0f;
            self->specialSkills[charaWeapon] = 0;
        }
        self->weaponSlots[0] = 0;
        CDngStatusData_GetItem(self, 258, 0);
        self->gotItemEE = 0;
        self->minimapMode = 1;
        self->stockFull = 0;
        for (int deepestFloor = 0; turn(deepestFloor < 7); deepestFloor++)
            self->deepestFloors[deepestFloor] = -1;
        for (int i = 0; turn(i < 6); i++)
        {
            for (int i2 = 0; turn(i2 < 100); i2++)
                self->floorKills[i2 + i * 100] = 0;
        }
        for (int i = 0; turn(i < 6); i++)
        {
            for (int i2 = 0; turn(i2 < 25); i2++)
                self->limitZones[i2 + i * 25] = -1;
        }
        CDngStatusData_InitResLimmitZone(self);
        for (int i = 0; turn(i < 6); i++)
        {
            for (int i2 = 0; turn(i2 < 40); i2++)
            {
                for (int i3 = 0; turn(i3 < 8); i3++)
                    self->atlaSlots[i3 + i2 * 8 + i * 320] = -1;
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
        for (int item = 0; turn(item < 103); item++)
        {
            self->items[item] = -1;
            self->itemCounts[item] = 0;
        }
        for (int i = 0; turn(i < 43); i++)
            self->attachStock[i].itemId = -1;
    }

    // void CDngStatusData::InitResLimmitZone(): the restriction zones drawn (rand).
    DC_FUNCTION(0x1bef60, "InitResLimmitZone__14CDngStatusDataFv", void, CDngStatusData_InitResLimmitZone, (Pointer<CDngStatusData> self))
    {
        int limitZones;
        for (int i = 0; turn(i < 3); i++)
        {
            int n = fptosi(15.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones = 10;
            else
                limitZones = 11;
            self->limitZones[n + 25] = limitZones;
        }
        int limitZones2;
        for (int i = 0; turn(i < 3); i++)
        {
            int n = fptosi(16.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones2 = 10;
            else
                limitZones2 = 11;
            self->limitZones[n + 50] = limitZones2;
        }
        int limitZones3;
        for (int i = 0; turn(i < 3); i++)
        {
            int n = fptosi(16.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones3 = 10;
            else
                limitZones3 = 11;
            self->limitZones[n + 75] = limitZones3;
        }
        int limitZones4;
        for (int i = 0; turn(i < 4); i++)
        {
            int n = fptosi(14.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones4 = 10;
            else
                limitZones4 = 11;
            self->limitZones[n + 100] = limitZones4;
        }
        int limitZones5;
        for (int i = 0; turn(i < 4); i++)
        {
            int n = fptosi(23.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones5 = 10;
            else
                limitZones5 = 11;
            self->limitZones[n + 125] = limitZones5;
        }
    }

    // int CDngStatusData::SearchItemIndexNo(int): an item's index in the bag, -1 if none.
    DC_FUNCTION(0x1bd940, "SearchItemIndexNo__14CDngStatusDataFi", int, CDngStatusData_SearchItemIndexNo, (Pointer<CDngStatusData> self, int itemId))
    {
        if (itemId >= 132 && itemId < 257)
        {
            for (int slotItem = 0; turn(slotItem < 3); slotItem++)
            {
                if (self->slotItems[slotItem] == itemId)
                    return slotItem;
            }
        }
        if (itemId >= 132 && itemId < 257)
        {
            for (int item = 0; turn(item < self->packSize); item++)
            {
                if (self->items[item] == itemId)
                    return item;
            }
        }
        if (itemId >= 81 && itemId < 132)
        {
            for (int i = 0; turn(i < 40); i++)
            {
                if (self->attachStock[i].itemId == itemId)
                    return i;
            }
        }
        if (itemId >= 257)
        {
            for (int charaWeapon = 0; turn(charaWeapon < self->partySize); charaWeapon++)
            {
                for (int weapon = 0; turn(weapon < 10); weapon++)
                {
                    if (self->charaWeapons[charaWeapon].weapons[weapon].weaponId == itemId)
                        return weapon;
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
            int packSize = 0;
            for (int item = 0; turn(item < 100); item++)
            {
                int items = self->items[item];
                if (items >= 132 && items < 257)
                    packSize++;
            }
            for (int slotCount = 0; turn(slotCount < 3); slotCount++)
            {
                if (self->slotItems[slotCount] != -1)
                    packSize += self->slotCounts[slotCount];
            }
            if (packSize >= self->packSize)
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
    DC_FUNCTION(0x1be060, "GetItem__14CDngStatusDataFii", int, CDngStatusData_GetItem, (Pointer<CDngStatusData> self, int items, int btItemCount))
    {
        printf(0x29bda0 /* "GetITEM No === %d\n" */, items, btItemCount);
        if (items >= 132 && items < 257)
        {
            int item;
            for (item = 0; turn(item < 103); item++)
            {
                if (self->items[item] < 132)
                    break;
            }
            if (item < 103)
            {
                if (items == 238)
                {
                    self->gotItemEE = 1;
                    return 0;
                }
                int i = 0;
                for (int item2 = 0; turn(item2 < 103); item2++)
                {
                    if (self->items[item2] >= 132)
                        i++;
                }
                for (int slotCount = 0; turn(slotCount < 3); slotCount++)
                {
                    if (self->slotItems[slotCount] != -1)
                        i += self->slotCounts[slotCount];
                }
                if (self->packSize < i + 1)
                    self->stockFull = 1;
                int itemDataToHaveCopy = ItemDataToHaveCopy(items);
                if (self->stockFull)
                {
                    for (int i2 = 0; turn(i2 < 3); i2++)
                    {
                        int packSize = self->packSize;
                        if (self->items[packSize + i2] == -1)
                        {
                            self->items[packSize + i2] = items;
                            self->itemCounts[self->packSize + i2] = itemDataToHaveCopy;
                            return item;
                        }
                    }
                }
                else
                {
                    self->items[item] = items;
                    self->itemCounts[item] = itemDataToHaveCopy;
                }
                return item;
            }
        }
        if (items >= 81 && items < 132)
        {
            for (int i = 0; turn(i < 43); i++)
            {
                if (self->attachStock[i].itemId < 81)
                {
                    self->attachStock[i].itemId = items;
                    SetAttachMentValue(items, i, int16_t(btItemCount), 0);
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
        if (items >= 257)
        {
            printf(0x29bdc0 /* "get weapon!! %d\n" */, items);
            int charaWeapon = int8_t(ItemPutListTbl12[items * 76 + 750]);
            int weapon = 0;
            for (;;)
            {
                if (weapon >= 11)
                    return -1;
                loopTurned();
                if (self->charaWeapons[charaWeapon].weapons[weapon].weaponId < 257)
                    break;
                weapon++;
            }
            WepDataListToHaveCopy(items, AddressOf(self, charaWeapons[charaWeapon].weapons[weapon]));
            int i = 0;
            for (int weapon2 = 0; turn(weapon2 < 10); weapon2++)
            {
                if (self->charaWeapons[charaWeapon].weapons[weapon2].weaponId >= 257)
                    i++;
            }
            if (i >= 10)
                self->stockFull = 1;
            return weapon;
        }
        return -1;
    }

    // void CDngStatusData::LostGateKey(): the gate key taken away.
    DC_FUNCTION(0x1bdbc0, "LostGateKey__14CDngStatusDataFv", void, CDngStatusData_LostGateKey, (Pointer<CDngStatusData> self))
    {
        for (int item = 0; turn(item < 103); item++)
        {
            if (self->items[item] == 195)
                self->items[item] = -1;
            if (self->items[item] == 196)
                self->items[item] = -1;
            if (self->items[item] == 198)
                self->items[item] = -1;
            if (self->items[item] == 201)
                self->items[item] = -1;
            if (self->items[item] == 202)
                self->items[item] = -1;
            if (self->items[item] == 203)
                self->items[item] = -1;
            if (self->items[item] == 204)
                self->items[item] = -1;
            if (self->items[item] == 205)
                self->items[item] = -1;
            if (self->items[item] == 206)
                self->items[item] = -1;
            int items = self->items[item];
            if (items >= 216 && items < 223)
                self->items[item] = -1;
        }
    }

    // void CDngStatusData::GetAtraData(int, int, int): a floor's Atla data.
    DC_FUNCTION(0x1bf950, "GetAtraData__14CDngStatusDataFiii", void, CDngStatusData_GetAtraData, (Pointer<CDngStatusData> self, int chara2, int floor2, int atlaSlots))
    {
        if (chara2 >= 6)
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
                    if (self->atlaSlots[i2 + floor2 * 8 + chara2 * 320] == -2)
                        break;
                    i2++;
                }
                self->atlaSlots[i2 + floor2 * 8 + chara2 * 320] = -3;
                self->atlaKinds[atlaSlots + chara2 * 100].left--;
                if (self->atlaKinds[atlaSlots + chara2 * 100].left)
                    return;
                self->atlaKinds[atlaSlots + chara2 * 100].id = -1;
                return;
            }
            loopTurned();
            if (self->atlaSlots[i + floor2 * 8 + chara2 * 320] == atlaSlots)
                break;
            i++;
        }
        self->atlaSlots[i + floor2 * 8 + chara2 * 320] = -3;
        self->atlaKinds[atlaSlots + chara2 * 100].left--;
        if (self->atlaKinds[atlaSlots + chara2 * 100].left)
            return;
        self->atlaKinds[atlaSlots + chara2 * 100].id = -1;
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
        for (int lifeStep = 0; turn(lifeStep < 6); lifeStep++)
            self->lifeSteps[lifeStep] = 0;
        for (int waterStep = 0; turn(waterStep < 6); waterStep++)
        {
            self->userWords8A8C[waterStep] = 0;
            self->userWords8A74[waterStep] = 0;
            self->waterSteps[waterStep] = 0;
        }
    }

    // void CUserStatus::Step(int): a character's frame: its life and thirst over time (AddNowLife).
    DC_FUNCTION(0x1bea50, "Step__11CUserStatusFi", void, CUserStatus_Step, (Pointer<CDngStatusData> self, int a1))
    {
        if (self->pickUpShown)
            return;
        Float dungeon = 0.003f * (1.0f + 0.2f * Float(self->dungeon));
        if (!self->word8B08 && !a1)
        {
            int chara2 = self->chara;
            if (self->water[chara2] <= 0.0f)
                self->water[chara2] = 0.0f;
            else
            {
                if (self->limitZone == 11)
                    dungeon = 5.0f * dungeon;
                int statusFlags = world().nowWeaponHave->statusFlags;
                if (statusFlags & 8)
                    dungeon *= 0.8f;
                if (statusFlags & 16)
                    dungeon *= 2.0f;
                if (!a1)
                    self->water[chara2] -= dungeon;
                int chara3 = self->chara;
                if (self->water[chara3] <= 0.0f)
                    self->water[chara3] = 0.0f;
            }
            int chara3 = self->chara;
            if (self->water[chara3] <= 0.0f)
                self->thirst[chara3] += 0.008333334f;
            int chara4 = self->chara;
            if (self->thirst[chara4] >= 1.0f)
            {
                self->thirst[chara4] = 0.0f;
                CUserStatus_AddNowLife(self, self->chara, -1, 10.0f);
            }
        }
        for (int waterStep = 0; turn(waterStep < 6); waterStep++)
        {
            int waterSteps = self->waterSteps[waterStep];
            if (waterSteps)
            {
                self->water[waterStep] += Float(waterSteps);
                if (self->waterSteps[waterStep] < 0)
                {
                    Float water = Float(self->nextWater[waterStep]);
                    if (self->water[waterStep] <= water)
                    {
                        self->water[waterStep] = water;
                        self->waterSteps[waterStep] = 0;
                    }
                }
                if (self->waterSteps[waterStep] > 0)
                {
                    Float water = Float(self->nextWater[waterStep]);
                    if (self->water[waterStep] >= water)
                    {
                        self->water[waterStep] = water;
                        self->waterSteps[waterStep] = 0;
                    }
                }
            }
        }
        for (int lifeStep = 0; turn(lifeStep < 6); lifeStep++)
        {
            int lifeSteps = self->lifeSteps[lifeStep];
            if (lifeSteps)
            {
                self->hp[lifeStep] += lifeSteps;
                if (self->lifeSteps[lifeStep] < 0)
                {
                    int nextLife = self->nextLife[lifeStep];
                    if (nextLife >= self->hp[lifeStep])
                    {
                        self->hp[lifeStep] = nextLife;
                        self->lifeSteps[lifeStep] = 0;
                    }
                }
                if (self->lifeSteps[lifeStep] > 0)
                {
                    int nextLife = self->nextLife[lifeStep];
                    if (self->hp[lifeStep] >= nextLife)
                    {
                        self->hp[lifeStep] = nextLife;
                        self->lifeSteps[lifeStep] = 0;
                    }
                }
            }
        }
    }

    // void CUserStatus::AddNowLife(int, short, float): life added or taken.
    DC_FUNCTION(0x1be710, "AddNowLife__11CUserStatusFisf", void, CUserStatus_AddNowLife, (Pointer<CDngStatusData> self, int lifeStep, int amounts, Float a3))
    {
        if (self->lifeSteps[lifeStep])
        {
            self->hp[lifeStep] = uint16_t(self->nextLife[lifeStep]);
            self->lifeSteps[lifeStep] = 0;
        }
        if (0.0f == a3)
        {
            self->hp[lifeStep] += amounts;
            if (self->hp[lifeStep] <= 0)
                self->hp[lifeStep] = 0;
            int hpMax = self->hpMax[lifeStep];
            if (self->hp[lifeStep] < hpMax)
                return;
            self->hp[lifeStep] = hpMax;
            return;
        }
        self->nextLife[lifeStep] = self->hp[lifeStep] + amounts;
        if (self->nextLife[lifeStep] <= 0)
            self->nextLife[lifeStep] = 0;
        int hpMax = self->hpMax[lifeStep];
        if (self->nextLife[lifeStep] >= hpMax)
            self->nextLife[lifeStep] = hpMax;
        self->lifeSteps[lifeStep] = fptosi(a3 * (Float(self->nextLife[lifeStep] - self->hp[lifeStep]) / 100.0f));
        if (self->lifeSteps[lifeStep])
            return;
        if (self->nextLife[lifeStep] - self->hp[lifeStep] < 0)
        {
            self->lifeSteps[lifeStep] = -1;
            return;
        }
        self->lifeSteps[lifeStep] = 1;
    }

    // void CUserStatus::SetNextLife(int, short, float): the life to reach set.
    DC_FUNCTION(0x1be900, "SetNextLife__11CUserStatusFisf", void, CUserStatus_SetNextLife, (Pointer<CDngStatusData> self, int lifeStep, int hp, Float a3))
    {
        if (self->lifeSteps[lifeStep])
        {
            self->hp[lifeStep] = uint16_t(self->nextLife[lifeStep]);
            self->lifeSteps[lifeStep] = 0;
        }
        if (int16_t(hp) <= 0)
            hp = 0;
        int hpMax = self->hpMax[lifeStep];
        if (int16_t(hp) >= hpMax)
            hp = int16_t(hpMax);
        if (0.0f == a3)
        {
            self->hp[lifeStep] = hp;
            return;
        }
        self->nextLife[lifeStep] = hp;
        self->lifeSteps[lifeStep] = fptosi(a3 * (Float(self->nextLife[lifeStep] - self->hp[lifeStep]) / 100.0f));
        if (self->lifeSteps[lifeStep])
            return;
        if (self->nextLife[lifeStep] - self->hp[lifeStep] < 0)
        {
            self->lifeSteps[lifeStep] = -1;
            return;
        }
        self->lifeSteps[lifeStep] = 1;
    }

    // void CUserStatus::AddDrink(int, short, float): water drunk.
    DC_FUNCTION(0x1be510, "AddDrink__11CUserStatusFisf", void, CUserStatus_AddDrink, (Pointer<CDngStatusData> self, int waterStep, int amounts, Float a3))
    {
        if (self->waterSteps[waterStep])
        {
            self->water[waterStep] = Float(self->nextWater[waterStep]);
            self->waterSteps[waterStep] = 0;
        }
        if (0.0f == a3)
        {
            self->water[waterStep] += Float(amounts);
            Float waterMax = self->waterMax[waterStep];
            if (self->water[waterStep] < waterMax)
                return;
            self->water[waterStep] = waterMax;
            return;
        }
        self->nextWater[waterStep] = fptosi(self->water[waterStep] + Float(amounts));
        if (self->nextWater[waterStep] <= 0)
            self->nextWater[waterStep] = 0;
        Float waterMax = self->waterMax[waterStep];
        if (Float(self->nextWater[waterStep]) >= waterMax)
            self->nextWater[waterStep] = fptosi(waterMax);
        self->waterSteps[waterStep] = fptosi(a3 * ((Float(self->nextWater[waterStep]) - self->water[waterStep]) / 100.0f));
        if (self->waterSteps[waterStep])
            return;
        if (Float(self->nextWater[waterStep]) - self->water[waterStep] < 0.0f)
        {
            self->waterSteps[waterStep] = -1;
            return;
        }
        self->waterSteps[waterStep] = 1;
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
    DC_FUNCTION(0x1b7470, "getAtraToSaveData__FiiP9CSaveDataii", void, getAtraToSaveData, (int btAtraShortMes, int atlaNo, Pointer<CSaveData> saveData, int chara2, int floor2))
    {
        printf(0x29bc70 /* "GET ATRA [%d] !!\n" */, btAtraShortMes, saveData, chara2, floor2);
        if (btAtraShortMes < 40)
            CSaveData_AtraPartsGet(saveData, chara2, btAtraShortMes);
        else
            CSaveData_AtraChipGet(saveData, chara2, btAtraShortMes - 40);
        CDngStatusData_GetAtraData(world().dunStatus, chara2, floor2, atlaNo);
    }

    // void BtAtraListMake(int): the floors' Atla list drawn (rand).
    DC_FUNCTION(0x1c09c0, "BtAtraListMake__Fi", void, BtAtraListMake, (int dunNumber))
    {
        World &w = world();
        if (dunNumber >= 6)
            return;
        Pointer<AtlaKind> lists = Element(AtlaKindLists, lists, (AtraAppearData + dunNumber).address);
        int splitFloors = CenterFloorTbl[dunNumber];
        uint32_t endFloors = MaxFloorTbl[dunNumber];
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
                CDngStatusData_SetGetAtra(w.dunStatus, dunNumber, floorSpec - 1, i);
            i++;
        }
        for (int i4 = 0; turn(i4 < i2); i4++)
        {
            int flag = 0;
            while (turn(!flag))
            {
                int n = fptosi(Float(splitFloors - 1) * Float(rand()) / 2.1474836e+09f);
                if (CDngStatusData_GetMaxAtraNum(w.dunStatus, dunNumber, n) < 8 && chkAtraFloor(dunNumber, n + 1))
                {
                    CDngStatusData_SetGetAtra(w.dunStatus, dunNumber, n, -2);
                    flag = 1;
                }
            }
        }
        for (int i4 = 0; turn(i4 < i3); i4++)
        {
            int flag = 0;
            while (turn(!flag))
            {
                int n = fptosi(Float(int(endFloors - splitFloors - 1)) * Float(rand()) / 2.1474836e+09f) + splitFloors;
                if (CDngStatusData_GetMaxAtraNum(w.dunStatus, dunNumber, n) < 8 && chkAtraFloor(dunNumber, n + 1))
                {
                    CDngStatusData_SetGetAtra(w.dunStatus, dunNumber, n, -2);
                    flag = 1;
                }
            }
        }
        for (int i4 = 0; turn(i4 < i); i4++)
        {
            w.dunStatus->atlaKinds[i4 + dunNumber * 100].id = lists[i4].id;
            w.dunStatus->atlaKinds[i4 + dunNumber * 100].floorSpec = lists[i4].floorSpec;
            w.dunStatus->atlaKinds[i4 + dunNumber * 100].left = lists[i4].left;
        }
    }

    // int BtAtraFloorCyoice(int, int, int *): the floors an Atla goes to picked (rand).
    DC_FUNCTION(0x1c0d20, "BtAtraFloorCyoice__FiiPi", int, BtAtraFloorCyoice, (int dunNumber, int deepFloors, Pointer<int> a2))
    {
        Frame<0x690> frame;
        Pointer<BtAtraFloorCyoiceFrame> btAtraFloorCyoiceFrame(frame + 0x0);
        World &w = world();
        if (dunNumber >= 6)
            return 0;
        CDngStatusData_GetMaxAtraNum(w.dunStatus, dunNumber, deepFloors);
        int splitFloors = CenterFloorTbl[dunNumber];
        CDngStatusData_SetCopyAtraList(w.dunStatus, dunNumber, deepFloors, a2);
        for (int kind = 0; turn(kind < 100); kind++)
        {
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            btAtraFloorCyoiceFrame->kinds[kind].id = dunStatus->atlaKinds[kind + dunNumber * 100].id;
            btAtraFloorCyoiceFrame->kinds[kind].floorSpec = dunStatus->atlaKinds[kind + dunNumber * 100].floorSpec;
            btAtraFloorCyoiceFrame->kinds[kind].left = dunStatus->atlaKinds[kind + dunNumber * 100].left;
        }
        int floorSpec = -1;
        if (splitFloors - 1 < deepFloors)
            floorSpec = -2;
        int i = 0;
        for (int i2 = 0; turn(i2 < 8); i2++)
        {
            int n = a2[i2];
            if (n >= 0)
                i++;
            else if (n == -2)
            {
                int flag = 0;
                while (turn(!flag))
                {
                    int kind = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                    if (btAtraFloorCyoiceFrame->kinds[kind].id != -1 && btAtraFloorCyoiceFrame->kinds[kind].left > 0 && floorSpec == btAtraFloorCyoiceFrame->kinds[kind].floorSpec)
                    {
                        a2[i2] = kind;
                        btAtraFloorCyoiceFrame->kinds[kind].left--;
                        flag = 1;
                    }
                }
                i++;
            }
        }
        for (int pick = 0; turn(pick < 8); pick++)
            btAtraFloorCyoiceFrame->picks[pick] = -1;
        int pick = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 8)
            {
                memcpy(a2, AddressOf(btAtraFloorCyoiceFrame, picks[0]), 32);
                return i;
            }
            loopTurned();
            int picks = a2[i2];
            if (picks >= 0)
            {
                btAtraFloorCyoiceFrame->picks[pick] = picks;
                pick++;
            }
            i2++;
        }
    }

    // chkAtraFloor(int, int): a leaf (no calls).
    DC_FUNCTION(0x1c0940, "chkAtraFloor__Fii", int, chkAtraFloor, (int dunNumber, int a1))
    {
        if (dunNumber >= 6)
            return 0;
        Pointer<int> words(noEntryTbl[dunNumber]);
        int i = 0;
        for (;;)
        {
            int n = words[i];
            if (n == -1)
                return 1;
            loopTurned();
            if (a1 == n)
                return 0;
            i++;
        }
    }

    // setCollisionData(CDungeonMap *, CCPoly *, float *, float, float): it calls sceVu0CopyVector, fptosi,
    // CFrame::SetRotation, CFrame::SetPosition, CFrame::PickUpNearPoly, CDungeonMap::CreateCollision,
    // CDranMapField::AddCollision.
    DC_FUNCTION(0x1c0fc0, "setCollisionData__FP11CDungeonMapP6CCPolyPfff", int, setCollisionData, (Pointer<DngMap> dngMap, int n1_Alloc, Pointer<FVector> vector, Float a3, Float a4))
    {
        Frame<0x110> frame;
        Pointer<SetCollisionDataFrame> setCollisionDataFrame(frame + 0x0);
        Pointer<BoxCorners> boxCorners(frame + 0x90);
        Pointer<FVector> position(frame + 0x100);
        int dunMoveCount = 0;
        boxCorners->maxX = vector->x + a3;
        Float f = a3 * a4;
        boxCorners->maxY = vector->y + f;
        boxCorners->maxZ = vector->z + a3;
        boxCorners->minX = vector->x - a3;
        boxCorners->minY = vector->y - f;
        boxCorners->minZ = vector->z - a3;
        copyBlock(AddressOf(setCollisionDataFrame, steps[0]), 0x279e60, 72, 16);
        if (dngMap->mapNumber != 1)
        {
            int mainTurns;
            for (int part = 0; turn(dngMap->parts[part].subFrames[0]); part++)
            {
                if (part != -1)
                {
                    Pointer<CFrame> mainFrame = dngMap->parts[part].mainFrame;
                    if (mainFrame)
                    {
                        sceVu0CopyVector(position, AddressOf(dngMap, parts[part].subOffsets[0]));
                        int subTurns = fptosi(dngMap->parts[part].subTurns[0]);
                        if (part == -1)
                            mainTurns = 0;
                        else
                            mainTurns = dngMap->parts[part].mainTurns;
                        int i = subTurns + mainTurns;
                        if (i >= 4)
                            i -= 3;
                        if (i == 3)
                            i = -1;
                        CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * Float(i)) / 180.0f, 0.0f);
                        CFrame_SetPosition(mainFrame, position);
                        dunMoveCount += CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners);
                    }
                }
            }
            int treasureBoxe = 0;
            for (;;)
            {
                if (treasureBoxe >= 24)
                {
                    int createCollision = CDungeonMap_CreateCollision(dngMap, n1_Alloc, boxCorners, dunMoveCount);
                    return CDranMapField_AddCollision(world().nowDranMapField, n1_Alloc, createCollision, boxCorners);
                }
                loopTurned();
                if (dngMap->treasureBoxes[treasureBoxe].used)
                {
                    Pointer<CFrame> treasureBoxCollision = dngMap->treasureBoxCollision;
                    CFrame_SetPosition(treasureBoxCollision, AddressOf(dngMap, treasureBoxes[treasureBoxe].posX));
                    dunMoveCount += CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc + dunMoveCount * 80, boxCorners);
                }
                treasureBoxe++;
            }
        }
        int mainTurns;
        for (int step = 0; turn(step < 9); step++)
        {
            int x = fptosi(vector->x / 160.0f);
            int z = fptosi(vector->z / 160.0f);
            int dx = x + setCollisionDataFrame->steps[step].dx;
            int dz = z + setCollisionDataFrame->steps[step].dz;
            if (dx >= 0 && dx < 20 && dz >= 0 && dz < 20)
            {
                int part = dngMap->cells[dx + dz * 20].part;
                if (part != -1)
                {
                    Pointer<CFrame> mainFrame = dngMap->parts[part].mainFrame;
                    if (mainFrame)
                    {
                        Float f2 = Float(dngMap->cells[dx + dz * 20].word04);
                        if (part == -1)
                            mainTurns = 0;
                        else
                            mainTurns = dngMap->parts[part].mainTurns;
                        Float f3 = f2 + Float(mainTurns);
                        if (f3 > 3.0f)
                            f3 -= 3.0f;
                        if (3.0f == f3)
                            f3 = -1.0f;
                        CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * f3) / 180.0f, 0.0f);
                        CFrame_SetPosition2(mainFrame, 160.0f * Float(dx), 0.0f, 160.0f * Float(dz));
                        dunMoveCount += CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners);
                    }
                }
            }
        }
        for (int treasureBoxe = 0; turn(treasureBoxe < 24); treasureBoxe++)
        {
            if (dngMap->treasureBoxes[treasureBoxe].used)
            {
                Pointer<CFrame> treasureBoxCollision = dngMap->treasureBoxCollision;
                CFrame_SetPosition(treasureBoxCollision, AddressOf(dngMap, treasureBoxes[treasureBoxe].posX));
                dunMoveCount += CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc + dunMoveCount * 80, boxCorners);
            }
        }
        return CDungeonMap_CreateCollision(dngMap, n1_Alloc, boxCorners, dunMoveCount);
    }

    // ClearGateKeyStack(): a leaf (no calls).
    DC_FUNCTION(0x1b5640, "ClearGateKeyStack__Fv", void, ClearGateKeyStack, ())
    {
        for (int key = 0; turn(key < 32); key++)
            gateKeyStack->keys[key] = -1;
    }

    // SetGateKeyStack(int): a leaf (no calls).
    DC_FUNCTION(0x1b5680, "SetGateKeyStack__Fi", int, SetGateKeyStack, (int keys))
    {
        if (keys == -1)
            return 0;
        for (int key = 0; turn(key < 32); key++)
        {
            if (keys == gateKeyStack->keys[key])
                return 0;
        }
        for (int key = 0; turn(key < 32); key++)
        {
            if (gateKeyStack->keys[key] == -1)
            {
                gateKeyStack->keys[key] = keys;
                return 1;
            }
        }
        return 0;
    }

    // NameExchg(char *, int): it calls strcpy, strcat.
    DC_FUNCTION(0x1b5740, "NameExchg__FPci", int, NameExchg, (Pointer<char> files, int a1))
    {
        strcpy(nameblock, *Pointer<uint32_t>(a1 * 8 + 0x2a1fbc));
        strcat(nameblock, files);
        return nameblock.address;
    }

    // CCollisionData::Set(float *, int, int, float, float, int, int, int, int): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1b57a0, "Set__14CCollisionDataFPfiiffiiii", int, CCollisionData_Set, (Pointer<CCollisionData> self, Pointer<Float> pos, int attack, int life, Float radius, Float vecScale, int targetMask, int hitKind, int attribute, int a9))
    {
        int entry = 0;
        for (;;)
        {
            if (entry >= 96)
                return 0;
            loopTurned();
            if (!self->used[entry])
                break;
            entry++;
        }
        self->used[entry] = 1;
        sceVu0CopyVector(AddressOf(self, entries[entry]), pos);
        self->entries[entry].vec10[2] = 0.0f;
        self->entries[entry].vec10[1] = 0.0f;
        self->entries[entry].vec10[0] = 0.0f;
        self->entries[entry].vec10[3] = 1.0f;
        self->entries[entry].vec20[2] = 0.0f;
        self->entries[entry].vec20[1] = 0.0f;
        self->entries[entry].vec20[0] = 0.0f;
        self->entries[entry].vec20[0] = 1.0f;
        self->entries[entry].word34 = attack;
        self->entries[entry].vecScale = vecScale;
        self->entries[entry].life = life;
        self->entries[entry].radius = radius;
        self->entries[entry].targetMask = targetMask;
        self->entries[entry].word4C = hitKind;
        self->entries[entry].attribute = attribute;
        self->entries[entry].word54 = a9;
        self->entries[entry].tagKind = -1;
        self->entries[entry].ownerUnit = -1;
        self->entries[entry].tagId = -1;
        self->entries[entry].word64 = 0;
        self->entries[entry].word6C = 1;
        self->entries[entry].word68 = -1;
        self->entries[entry].kickBackZ = 0.0f;
        self->entries[entry].kickBackY = 0.0f;
        self->entries[entry].kickBackX = 0.0f;
        self->entries[entry].word8C = 1.0f;
        self->entries[entry].word90 = 0.0f;
        self->entries[entry].word94 = 0.0f;
        self->entries[entry].kickBackKind = 0;
        self->entries[entry].hitInterval = 0;
        self->entries[entry].hitTimer = 0;
        self->lastSet = entry;
        return entry;
    }

    // CCollisionData::SetKickBack(float *, float, float, int): a leaf (no calls).
    DC_FUNCTION(0x1b5ae0, "SetKickBack__14CCollisionDataFPfffi", void, CCollisionData_SetKickBack, (Pointer<CCollisionData> self, Pointer<FVector> vector, Float a2, Float a3, int kickBackKind))
    {
        self->entries[self->lastSet].kickBackX = vector->x;
        self->entries[self->lastSet].kickBackY = vector->y;
        self->entries[self->lastSet].kickBackZ = vector->z;
        self->entries[self->lastSet].word90 = a2;
        self->entries[self->lastSet].word94 = a3;
        self->entries[self->lastSet].kickBackKind = kickBackKind;
    }

    // CDngMessageMan::SetStatus_Dry(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b5c30, "SetStatus_Dry__14CDngMessageManFfff", void, CDngMessageMan_SetStatus_Dry, (Pointer<CDngMessageMan> self, Float waterMax, Float water, Float water2))
    {
        Float f = 0.1f * waterMax;
        if (f < water2 && self->messageId == 170)
            self->messageId = -1;
        if (0.0f < water2 && self->messageId == 171)
            self->messageId = -1;
        if (f <= 0.5f + water && f > water2 - 0.5f && self->messageId == -1)
        {
            self->messageId = 170;
            self->framesLeft = 240;
            self->altWindow = 0;
        }
        if (water2 > 0.0f)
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
    DC_FUNCTION(0x1b6e80, "setCameraPassData__FP9CFrameVu1P7CCameraPcPc", void, setCameraPassData, (Pointer<CFrameVu1> frameVu1, Pointer<CCamera> camera2, Pointer<char> a2, Pointer<char> a3))
    {
        Frame<0x90> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x50);
        Pointer<FVector> pos(frame + 0x80);
        CFrame_GetLWMatrix(CFrame_SearchFrame(frameVu1, a3), lWMatrix);
        CCamera_SetRef(camera2, pos);
        CFrame_GetLWMatrix(CFrame_SearchFrame(frameVu1, a2), lWMatrix);
        CCamera_SetPos(camera2, pos);
    }

    // getFramePos(CFrameVu1 *, char *, float *): it calls CFrame::SearchFrame, CFrame::GetWorldPosition.
    DC_FUNCTION(0x1b6f30, "getFramePos__FP9CFrameVu1PcPf", void, getFramePos, (Pointer<CFrameVu1> frameVu1, Pointer<char> a1, Pointer<Float> out))
    {
        Frame<0x30> frame;
        Pointer<FVector> local(frame + 0x20);
        Pointer<CFrame> frame2 = CFrame_SearchFrame(frameVu1, a1);
        local->z = 0.0f;
        local->y = 0.0f;
        local->x = 0.0f;
        local->w = 0.0f;
        CFrame_GetWorldPosition(frame2, out, local);
    }

    // makeWeaponName(char *, int): it calls strcpy, strcat, sprintf.
    DC_FUNCTION(0x1b6f80, "makeWeaponName__FPci", void, makeWeaponName, (Pointer<char> a0, int transWepNo))
    {
        Frame<0x90> frame;
        Pointer<MakeWeaponNameFrame> makeWeaponNameFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x80);
        uint64_t chara45 = weaponNamePrefix().chara45;
        copyBytes(AddressOf(makeWeaponNameFrame, namePrefixes[0]), 0x26b1f0, 16);
        *AddressOf(makeWeaponNameFrame, namePrefixes[4]).as<uint64_t>() = chara45;
        uint64_t chara452 = weaponNameFirst().chara45;
        copyBytes(AddressOf(makeWeaponNameFrame, firstWeapons[0]), 0x26b210, 16);
        *AddressOf(makeWeaponNameFrame, firstWeapons[4]).as<uint64_t>() = chara452;
        int firstWeapon = 0;
        if (transWepNo >= 257)
        {
            if (transWepNo >= 299 && transWepNo < 314)
                firstWeapon = 1;
            if (transWepNo >= 314 && transWepNo < 331)
                firstWeapon = 2;
            if (transWepNo >= 331 && transWepNo < 347)
                firstWeapon = 3;
            if (transWepNo >= 347 && transWepNo < 363)
                firstWeapon = 4;
            if (transWepNo >= 363)
                firstWeapon = 5;
        }
        strcpy(a0, 0x29bbe0 /* "dun/item/main_wep/" */);
        strcat(a0, makeWeaponNameFrame->namePrefixes[firstWeapon]);
        int firstWeapons = transWepNo - makeWeaponNameFrame->firstWeapons[firstWeapon];
        if (firstWeapons < 10)
            sprintf(bytes, 0x29bbf8 /* "0%d" */, firstWeapons);
        else
            sprintf(bytes, 0x29bc00 /* "%2d" */, firstWeapons);
        strcat(a0, bytes);
    }

    // BtGetItemNamePath(char *, char *, int): it calls TransWepNo, makeWeaponName, strcpy, strcat, printf.
    DC_FUNCTION(0x1b7120, "BtGetItemNamePath__FPcPci", void, BtGetItemNamePath, (Pointer<char> a0, Pointer<char> a1, int item))
    {
        int transWepNo = TransWepNo(item);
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
    DC_FUNCTION(0x1b7250, "BtGetWeaponNamePath2__FPcPcii", int, BtGetWeaponNamePath2, (Pointer<char> a0, Pointer<char> a1, int pathPrefixe, int kind))
    {
        Frame<0x90> frame;
        Pointer<BtGetWeaponNamePath2Frame> btGetWeaponNamePath2Frame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x70);
        uint64_t chara45 = weaponPathPrefix().chara45;
        copyBytes(AddressOf(btGetWeaponNamePath2Frame, pathPrefixes[0]), 0x26b230, 16);
        *AddressOf(btGetWeaponNamePath2Frame, pathPrefixes[4]).as<uint64_t>() = chara45;
        int pathPrefixes = btGetWeaponNamePath2Frame->pathPrefixes[pathPrefixe];
        strcpy(nameWepBuff_mds, pathPrefixes);
        strcpy(nameWepBuff_img, pathPrefixes);
        if (kind < 10)
            sprintf(bytes, 0x29bbf8 /* "0%d" */, kind);
        else
            sprintf(bytes, 0x29bc00 /* "%2d" */, kind);
        strcat(nameWepBuff_mds, bytes);
        strcat(nameWepBuff_mds, 0x29bc50 /* ".chr" */);
        strcat(nameWepBuff_img, bytes);
        strcat(nameWepBuff_img, 0x29bc58 /* ".cfg" */);
        strcpy(a0, nameWepBuff_mds);
        return strcpy(a1, nameWepBuff_img);
    }

    // BtGetWeaponNamePath3(char *, char *, int): it calls GetWeaponData, printf, BtGetWeaponNamePath2.
    DC_FUNCTION(0x1b73b0, "BtGetWeaponNamePath3__FPcPci", void, BtGetWeaponNamePath3, (Pointer<char> a0, Pointer<char> a1, int item))
    {
        if (item < 257)
            return;
        Pointer<WeaponData> weaponData = GetWeaponData(item);
        if (!weaponData)
            return;
        int owner = weaponData->owner;
        int n = item - defWeapon_2[owner];
        printf(0x29bc60 /* "offset %d\n" */, n, item);
        BtGetWeaponNamePath2(a0, a1, owner, n);
    }

    // createAttachVolume(int, int): it calls rand, fptosi.
    DC_FUNCTION(0x1b7530, "createAttachVolume__Fii", int, createAttachVolume, (int item, int chara2))
    {
        if (item < 91 || item >= 95)
            return 0;
        int n = fptosi(50.0f * Float(rand()) / 2.1474836e+09f);
        int n2 = n + fptosi(50.0f * Float(rand()) / 2.1474836e+09f);
        int n3 = 1;
        if (n2 < 31)
            n3 = 2;
        if (n2 < 16)
            return 3;
        return n3;
    }

    // CCollisionData::CheckHitUser(float *, int, float): it calls sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x1b5920, "CheckHitUser__14CCollisionDataFPfif", int, CCollisionData_CheckHitUser, (Pointer<CCollisionData> self, Pointer<Float> a1, int a2, Float heights))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        sceVu0CopyVector(vector, a1);
        vector->y = 0.0f;
        Float f = a1[1];
        Float f2 = f + heights;
        for (int entry = 0; turn(entry < 96); entry++)
        {
            if (self->used[entry] && a2 & self->entries[entry].targetMask && self->entries[entry].hitTimer == self->entries[entry].hitInterval)
            {
                sceVu0CopyVector(vector2, AddressOf(self, entries[entry]));
                vector2->y = 0.0f;
                Float distVector = DistVector2(vector, vector2);
                Float radius = self->entries[entry].radius;
                if (distVector <= radius)
                {
                    int flag = 1;
                    Float posY = self->entries[entry].posY;
                    Float f3 = posY + radius;
                    Float f4 = posY - radius;
                    if (f3 >= f2 && f4 < f2)
                        flag = 0;
                    if (f3 >= f && f4 < f)
                        flag = 0;
                    if (f3 <= f2 && f4 > f)
                        flag = 0;
                    if ((f3 >= f2 && f4 < f) || !flag)
                        return entry;
                }
            }
        }
        return -1;
    }

    // LoadCollisionFilePack(unsigned int *, char *, CDataAlloc2<1> *): it calls GetPackFile, printf, exit,
    // LoadCollisionFile.
    DC_FUNCTION(0x1b6e00, "LoadCollisionFilePack__FPUiPcP14CDataAlloc2<1>", int, LoadCollisionFilePack, (Pointer<int> readBuffer, Pointer<char> a1, int dataAlloc))
    {
        Frame<0x50> frame;
        Pointer<int> packFile2(frame + 0x4c);
        int packFile = GetPackFile2(readBuffer, a1, packFile2);
        if (!packFile)
        {
            printf(0x29bb90 /* "Model NotFound!!%s\n" */, a1);
            game_exit2(-1);
        }
        return LoadCollisionFile2(packFile, dataAlloc);
    }
}
