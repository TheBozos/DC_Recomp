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
        if (self->deepestFloors[self->dungeon] >= deepestFloors)
            return;
        self->deepestFloors[self->dungeon] = deepestFloors;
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
        self->floorKills[self->floor + self->dungeon * 100]++;
    }

    // int CDngStatusData::ChkKills(int, int): a kill count.
    DC_FUNCTION(0x1bf740, "ChkKills__14CDngStatusDataFii", int, CDngStatusData_ChkKills, (Pointer<CDngStatusData> self, int dungeon, int counts))
    {
        return self->floorKills[counts + dungeon * 100];
    }

    // int CDngStatusData::GetLiveUnit(): the characters alive.
    DC_FUNCTION(0x1bdcf0, "GetLiveUnit__14CDngStatusDataFv", int, CDngStatusData_GetLiveUnit, (Pointer<CDngStatusData> self))
    {
        int count = 0;
        for (int partySize = 0; turn(partySize < self->partySize); partySize++)
        {
            if (self->hp[partySize] > 0)
                count++;
        }
        return count;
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
        int result = -1;
        if (unit >= 257 && unit < 299)
            result = 0;
        if (unit >= 299 && unit < 314)
            result = 1;
        if (unit >= 314 && unit < 331)
            result = 2;
        if (unit >= 331 && unit < 347)
            result = 3;
        if (unit >= 347 && unit < 363)
            result = 4;
        if (unit < 363)
            return result;
        if (unit < 377)
            return 5;
        return result;
    }

    // int CDngStatusData::CheckWeaponRot(int): a weapon's user's turn (CheckWeaponUser).
    DC_FUNCTION(0x1bdf90, "CheckWeaponRot__14CDngStatusDataFi", int, CDngStatusData_CheckWeaponRot, (Pointer<CDngStatusData> self, int unit))
    {
        int weaponUser = CDngStatusData_CheckWeaponUser(self, unit);
        if (weaponUser == -1)
            return -1;
        if (unit < 257)
            return -1;
        int count = 0;
        for (int weapon = 0; turn(weapon < 10); weapon++)
        {
            if (self->charaWeapons[weaponUser].weapons[weapon].weaponId >= 257)
                count++;
        }
        return count;
    }

    // int CDngStatusData::GetAtraNum(int, int): the Atlas got on a floor.
    DC_FUNCTION(0x1bf770, "GetAtraNum__14CDngStatusDataFii", int, CDngStatusData_GetAtraNum, (Pointer<CDngStatusData> self, int dungeon, int counts))
    {
        if (dungeon == 6)
            return 0;
        int count = 0;
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->atlaSlots[i + counts * 8 + dungeon * 320] == -3)
                count++;
        }
        return count;
    }

    // int CDngStatusData::GetMaxAtraNum(int, int): the Atlas on a floor.
    DC_FUNCTION(0x1bf7f0, "GetMaxAtraNum__14CDngStatusDataFii", int, CDngStatusData_GetMaxAtraNum, (Pointer<CDngStatusData> self, int dunNumber, int counts))
    {
        if (dunNumber == 6)
            return 0;
        int count = 0;
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->atlaSlots[i + counts * 8 + dunNumber * 320] != -1)
                count++;
        }
        return count;
    }

    // int CDngStatusData::SetGetAtra(int, int, int): an Atla marked got.
    DC_FUNCTION(0x1bf870, "SetGetAtra__14CDngStatusDataFiii", void, CDngStatusData_SetGetAtra, (Pointer<CDngStatusData> self, int dunNumber, int floorNo, int atlaSlots))
    {
        if (dunNumber == 6)
            return;
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->atlaSlots[i + floorNo * 8 + dunNumber * 320] == -1)
            {
                self->atlaSlots[i + floorNo * 8 + dunNumber * 320] = atlaSlots;
                return;
            }
        }
    }

    // void CDngStatusData::SetCopyAtraList(int, int, int *): a floor's Atla list copied.
    DC_FUNCTION(0x1bf8f0, "SetCopyAtraList__14CDngStatusDataFiiPi", void, CDngStatusData_SetCopyAtraList, (Pointer<CDngStatusData> self, int dunNumber, int deepFloors, Pointer<int> out))
    {
        if (dunNumber == 6)
            return;
        for (int i = 0; turn(i < 8); i++)
            out[i] = self->atlaSlots[i + deepFloors * 8 + dunNumber * 320];
    }

    // int CUserStatus::ChkEventFlag(int): a character's event flag (printed when out of range).
    DC_FUNCTION(0x1bdac0, "ChkEventFlag__11CUserStatusFi", int, CUserStatus_ChkEventFlag, (Pointer<CDngStatusData> self, int eventFlag))
    {
        if (eventFlag >= 0 || eventFlag < 51)
            return self->eventFlags[eventFlag];
        printf("err flag\n", eventFlag);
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
        uint64_t chara = charaFirstWeapon().chara45;
        copyBytes(AddressOf(dngStatusInitFrame, firstWeapons[0]), 0x26b550, 16);
        *AddressOf(dngStatusInitFrame, firstWeapons[4]).as<uint64_t>() = chara;
        uint64_t chara2 = charaStatusInit6().chara45;
        copyBytes(AddressOf(dngStatusInitFrame, startHp[0]), "F", 16);
        *AddressOf(dngStatusInitFrame, startHp[4]).as<uint64_t>() = chara2;
        uint64_t chara3 = charaStatusInit4348().chara45;
        copyBytes(AddressOf(dngStatusInitFrame, startDefense[0]), 0x26b590, 16);
        *AddressOf(dngStatusInitFrame, startDefense[4]).as<uint64_t>() = chara3;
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
            int pick = fptosi(15.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones = 10;
            else
                limitZones = 11;
            self->limitZones[pick + 25] = limitZones;
        }
        for (int i = 0; turn(i < 3); i++)
        {
            int pick = fptosi(16.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones = 10;
            else
                limitZones = 11;
            self->limitZones[pick + 50] = limitZones;
        }
        for (int i = 0; turn(i < 3); i++)
        {
            int pick = fptosi(16.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones = 10;
            else
                limitZones = 11;
            self->limitZones[pick + 75] = limitZones;
        }
        for (int i = 0; turn(i < 4); i++)
        {
            int pick = fptosi(14.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones = 10;
            else
                limitZones = 11;
            self->limitZones[pick + 100] = limitZones;
        }
        for (int i = 0; turn(i < 4); i++)
        {
            int pick = fptosi(23.0f * Float(rand()) / 2.1474836e+09f);
            if (fptosi(100.0f * Float(rand()) / 2.1474836e+09f) >= 50)
                limitZones = 10;
            else
                limitZones = 11;
            self->limitZones[pick + 125] = limitZones;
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
    DC_FUNCTION(0x1bdd40, "CheckItemGet__14CDngStatusDataFi", int, CDngStatusData_CheckItemGet, (Pointer<CDngStatusData> self, int itemNo))
    {
        if (uint32_t(itemNo - 233) < 2 || itemNo == 238)
            return 0;
        if (itemNo >= 132 && itemNo < 257)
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
        if (itemNo < 81)
            return 0;
        if (itemNo >= 132)
            return 0;
        int count = 0;
        for (int i = 0; turn(i < 40); i++)
        {
            int itemId = self->attachStock[i].itemId;
            if (itemId >= 81 && itemId < 132)
                count++;
        }
        if (count < 40)
            return 0;
        return 2;
    }

    // int CDngStatusData::GetItem(int, int): an item got: an item, weapon or attachment copied in (printed if none
    // fits).
    DC_FUNCTION(0x1be060, "GetItem__14CDngStatusDataFii", int, CDngStatusData_GetItem, (Pointer<CDngStatusData> self, int items, int btItemCount))
    {
        printf("GetITEM No === %d\n", items, btItemCount);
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
                int count = 0;
                for (int item2 = 0; turn(item2 < 103); item2++)
                {
                    if (self->items[item2] >= 132)
                        count++;
                }
                for (int slotCount = 0; turn(slotCount < 3); slotCount++)
                {
                    if (self->slotItems[slotCount] != -1)
                        count += self->slotCounts[slotCount];
                }
                if (self->packSize < count + 1)
                    self->stockFull = 1;
                int amount = ItemDataToHaveCopy(items);
                if (self->stockFull)
                {
                    for (int i = 0; turn(i < 3); i++)
                    {
                        if (self->items[self->packSize + i] == -1)
                        {
                            self->items[self->packSize + i] = items;
                            self->itemCounts[self->packSize + i] = amount;
                            return item;
                        }
                    }
                }
                else
                {
                    self->items[item] = items;
                    self->itemCounts[item] = amount;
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
                    int count = 0;
                    for (int i2 = 0; turn(i2 < 43); i2++)
                    {
                        int itemId = self->attachStock[i2].itemId;
                        if (itemId >= 81 && itemId < 132)
                            count++;
                    }
                    if (count >= 41)
                        self->stockFull++;
                    return i;
                }
            }
        }
        if (items >= 257)
        {
            printf("get weapon!! %d\n", items);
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
            int count = 0;
            for (int weapon2 = 0; turn(weapon2 < 10); weapon2++)
            {
                if (self->charaWeapons[charaWeapon].weapons[weapon2].weaponId >= 257)
                    count++;
            }
            if (count >= 10)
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
        self->standing = 0;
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
    DC_FUNCTION(0x1bea50, "Step__11CUserStatusFi", void, CUserStatus_Step, (Pointer<CDngStatusData> self, int stopped))
    {
        if (self->pickUpShown)
            return;
        Float dungeon = 0.003f * (1.0f + 0.2f * Float(self->dungeon));
        if (!self->standing && !stopped)
        {
            int chara = self->chara;
            if (self->water[chara] <= 0.0f)
                self->water[chara] = 0.0f;
            else
            {
                if (self->limitZone == 11)
                    dungeon = 5.0f * dungeon;
                int statusFlags = world().nowWeaponHave->statusFlags;
                if (statusFlags & 8)
                    dungeon *= 0.8f;
                if (statusFlags & 16)
                    dungeon *= 2.0f;
                if (!stopped)
                    self->water[chara] -= dungeon;
                if (self->water[self->chara] <= 0.0f)
                    self->water[self->chara] = 0.0f;
            }
            chara = self->chara;
            if (self->water[chara] <= 0.0f)
                self->thirst[chara] += 0.008333334f;
            if (self->thirst[self->chara] >= 1.0f)
            {
                self->thirst[self->chara] = 0.0f;
                CUserStatus_AddNowLife(self, self->chara, -1, 10.0f);
            }
        }
        for (int waterStep = 0; turn(waterStep < 6); waterStep++)
        {
            if (self->waterSteps[waterStep])
            {
                self->water[waterStep] += Float(self->waterSteps[waterStep]);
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
            if (self->lifeSteps[lifeStep])
            {
                self->hp[lifeStep] += self->lifeSteps[lifeStep];
                if (self->lifeSteps[lifeStep] < 0)
                {
                    if (self->nextLife[lifeStep] >= self->hp[lifeStep])
                    {
                        self->hp[lifeStep] = self->nextLife[lifeStep];
                        self->lifeSteps[lifeStep] = 0;
                    }
                }
                if (self->lifeSteps[lifeStep] > 0)
                {
                    if (self->hp[lifeStep] >= self->nextLife[lifeStep])
                    {
                        self->hp[lifeStep] = self->nextLife[lifeStep];
                        self->lifeSteps[lifeStep] = 0;
                    }
                }
            }
        }
    }

    // void CUserStatus::AddNowLife(int, short, float): life added or taken.
    DC_FUNCTION(0x1be710, "AddNowLife__11CUserStatusFisf", void, CUserStatus_AddNowLife, (Pointer<CDngStatusData> self, int lifeStep, int amounts, Float rate))
    {
        if (self->lifeSteps[lifeStep])
        {
            self->hp[lifeStep] = uint16_t(self->nextLife[lifeStep]);
            self->lifeSteps[lifeStep] = 0;
        }
        if (0.0f == rate)
        {
            self->hp[lifeStep] += amounts;
            if (self->hp[lifeStep] <= 0)
                self->hp[lifeStep] = 0;
            if (self->hp[lifeStep] < self->hpMax[lifeStep])
                return;
            self->hp[lifeStep] = self->hpMax[lifeStep];
            return;
        }
        self->nextLife[lifeStep] = self->hp[lifeStep] + amounts;
        if (self->nextLife[lifeStep] <= 0)
            self->nextLife[lifeStep] = 0;
        if (self->nextLife[lifeStep] >= self->hpMax[lifeStep])
            self->nextLife[lifeStep] = self->hpMax[lifeStep];
        self->lifeSteps[lifeStep] = fptosi(rate * (Float(self->nextLife[lifeStep] - self->hp[lifeStep]) / 100.0f));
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
    DC_FUNCTION(0x1be900, "SetNextLife__11CUserStatusFisf", void, CUserStatus_SetNextLife, (Pointer<CDngStatusData> self, int lifeStep, int hp, Float rate))
    {
        if (self->lifeSteps[lifeStep])
        {
            self->hp[lifeStep] = uint16_t(self->nextLife[lifeStep]);
            self->lifeSteps[lifeStep] = 0;
        }
        if (int16_t(hp) <= 0)
            hp = 0;
        if (int16_t(hp) >= self->hpMax[lifeStep])
            hp = int16_t(self->hpMax[lifeStep]);
        if (0.0f == rate)
        {
            self->hp[lifeStep] = hp;
            return;
        }
        self->nextLife[lifeStep] = hp;
        self->lifeSteps[lifeStep] = fptosi(rate * (Float(self->nextLife[lifeStep] - self->hp[lifeStep]) / 100.0f));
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
    DC_FUNCTION(0x1be510, "AddDrink__11CUserStatusFisf", void, CUserStatus_AddDrink, (Pointer<CDngStatusData> self, int waterStep, int amounts, Float rate))
    {
        if (self->waterSteps[waterStep])
        {
            self->water[waterStep] = Float(self->nextWater[waterStep]);
            self->waterSteps[waterStep] = 0;
        }
        if (0.0f == rate)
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
        self->waterSteps[waterStep] = fptosi(rate * ((Float(self->nextWater[waterStep]) - self->water[waterStep]) / 100.0f));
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
        printf("GET ATRA [%d] !!\n", btAtraShortMes, saveData, chara2, floor2);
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
        int atlaSlots = 0;
        int count = 0;
        int count2 = 0;
        for (; turn(lists[atlaSlots].id != -1); atlaSlots++)
        {
            int floorSpec = lists[atlaSlots].floorSpec;
            if (floorSpec == -1)
                count += lists[atlaSlots].left;
            if (floorSpec == -2)
                count2 += lists[atlaSlots].left;
            if (floorSpec != -1 && floorSpec != -2)
                CDngStatusData_SetGetAtra(w.dunStatus, dunNumber, floorSpec - 1, atlaSlots);
        }
        for (int i = 0; turn(i < count); i++)
        {
            int flag = 0;
            while (turn(!flag))
            {
                int count3 = fptosi(Float(splitFloors - 1) * Float(rand()) / 2.1474836e+09f);
                if (CDngStatusData_GetMaxAtraNum(w.dunStatus, dunNumber, count3) < 8 && chkAtraFloor(dunNumber, count3 + 1))
                {
                    CDngStatusData_SetGetAtra(w.dunStatus, dunNumber, count3, -2);
                    flag = 1;
                }
            }
        }
        for (int i = 0; turn(i < count2); i++)
        {
            int flag = 0;
            while (turn(!flag))
            {
                int count3 = fptosi(Float(int(endFloors - splitFloors - 1)) * Float(rand()) / 2.1474836e+09f) + splitFloors;
                if (CDngStatusData_GetMaxAtraNum(w.dunStatus, dunNumber, count3) < 8 && chkAtraFloor(dunNumber, count3 + 1))
                {
                    CDngStatusData_SetGetAtra(w.dunStatus, dunNumber, count3, -2);
                    flag = 1;
                }
            }
        }
        for (int i = 0; turn(i < atlaSlots); i++)
        {
            w.dunStatus->atlaKinds[i + dunNumber * 100].id = lists[i].id;
            w.dunStatus->atlaKinds[i + dunNumber * 100].floorSpec = lists[i].floorSpec;
            w.dunStatus->atlaKinds[i + dunNumber * 100].left = lists[i].left;
        }
    }

    // int BtAtraFloorCyoice(int, int, int *): the floors an Atla goes to picked (rand).
    DC_FUNCTION(0x1c0d20, "BtAtraFloorCyoice__FiiPi", int, BtAtraFloorCyoice, (int dunNumber, int deepFloors, Pointer<int> atlaNos))
    {
        Frame<0x690> frame;
        Pointer<BtAtraFloorCyoiceFrame> btAtraFloorCyoiceFrame(frame + 0x0);
        World &w = world();
        if (dunNumber >= 6)
            return 0;
        CDngStatusData_GetMaxAtraNum(w.dunStatus, dunNumber, deepFloors);
        int splitFloors = CenterFloorTbl[dunNumber];
        CDngStatusData_SetCopyAtraList(w.dunStatus, dunNumber, deepFloors, atlaNos);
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
        int count = 0;
        for (int i = 0; turn(i < 8); i++)
        {
            if (atlaNos[i] >= 0)
                count++;
            else if (atlaNos[i] == -2)
            {
                int flag = 0;
                while (turn(!flag))
                {
                    int kind = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                    if (btAtraFloorCyoiceFrame->kinds[kind].id != -1 && btAtraFloorCyoiceFrame->kinds[kind].left > 0 && floorSpec == btAtraFloorCyoiceFrame->kinds[kind].floorSpec)
                    {
                        atlaNos[i] = kind;
                        btAtraFloorCyoiceFrame->kinds[kind].left--;
                        flag = 1;
                    }
                }
                count++;
            }
        }
        for (int pick = 0; turn(pick < 8); pick++)
            btAtraFloorCyoiceFrame->picks[pick] = -1;
        int pick = 0;
        for (int i = 0; turn(i < 8); i++)
        {
            int picks = atlaNos[i];
            if (picks >= 0)
            {
                btAtraFloorCyoiceFrame->picks[pick] = picks;
                pick++;
            }
        }
        memcpy(atlaNos, AddressOf(btAtraFloorCyoiceFrame, picks[0]), 32);
        return count;
    }

    // chkAtraFloor(int, int): a leaf (no calls).
    DC_FUNCTION(0x1c0940, "chkAtraFloor__Fii", int, chkAtraFloor, (int dunNumber, int floorNo))
    {
        if (dunNumber >= 6)
            return 0;
        Pointer<int> words(noEntryTbl[dunNumber]);
        int i = 0;
        for (;;)
        {
            int atraFloor = words[i];
            if (atraFloor == -1)
                return 1;
            loopTurned();
            if (floorNo == atraFloor)
                return 0;
            i++;
        }
    }

    // setCollisionData(CDungeonMap *, CCPoly *, float *, float, float): it calls sceVu0CopyVector, fptosi,
    // CFrame::SetRotation, CFrame::SetPosition, CFrame::PickUpNearPoly, CDungeonMap::CreateCollision,
    // CDranMapField::AddCollision.
    DC_FUNCTION(0x1c0fc0, "setCollisionData__FP11CDungeonMapP6CCPolyPfff", int, setCollisionData, (Pointer<DngMap> dngMap, int n1_Alloc, Pointer<FVector> vector, Float radius, Float heightRate))
    {
        Frame<0x110> frame;
        Pointer<SetCollisionDataFrame> setCollisionDataFrame(frame + 0x0);
        Pointer<BoxCorners> boxCorners(frame + 0x90);
        Pointer<FVector> position(frame + 0x100);
        int dunMoveCount = 0;
        boxCorners->maxX = vector->x + radius;
        Float halfHeight = radius * heightRate;
        boxCorners->maxY = vector->y + halfHeight;
        boxCorners->maxZ = vector->z + radius;
        boxCorners->minX = vector->x - radius;
        boxCorners->minY = vector->y - halfHeight;
        boxCorners->minZ = vector->z - radius;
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
            for (int chest = 0; turn(chest < 24); chest++)
            {
                if (dngMap->treasureBoxes[chest].used)
                {
                    Pointer<CFrame> treasureBoxCollision = dngMap->treasureBoxCollision;
                    CFrame_SetPosition(treasureBoxCollision, AddressOf(dngMap, treasureBoxes[chest].posX));
                    dunMoveCount += CFrame_PickUpNearPoly(treasureBoxCollision, n1_Alloc + dunMoveCount * 80, boxCorners);
                }
            }
            int polyCount = CDungeonMap_CreateCollision(dngMap, n1_Alloc, boxCorners, dunMoveCount);
            return CDranMapField_AddCollision(world().nowDranMapField, n1_Alloc, polyCount, boxCorners);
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
                        halfHeight = Float(dngMap->cells[dx + dz * 20].turn);
                        if (part == -1)
                            mainTurns = 0;
                        else
                            mainTurns = dngMap->parts[part].mainTurns;
                        Float quarterTurns = halfHeight + Float(mainTurns);
                        if (quarterTurns > 3.0f)
                            quarterTurns -= 3.0f;
                        if (3.0f == quarterTurns)
                            quarterTurns = -1.0f;
                        CFrame_SetRotation(mainFrame, 0.0f, 3.1415927f * (-90.0f * quarterTurns) / 180.0f, 0.0f);
                        CFrame_SetPosition2(mainFrame, 160.0f * Float(dx), 0.0f, 160.0f * Float(dz));
                        dunMoveCount += CFrame_PickUpNearPoly(mainFrame, n1_Alloc + dunMoveCount * 80, boxCorners);
                    }
                }
            }
        }
        for (int chest = 0; turn(chest < 24); chest++)
        {
            if (dngMap->treasureBoxes[chest].used)
            {
                Pointer<CFrame> treasureBoxCollision = dngMap->treasureBoxCollision;
                CFrame_SetPosition(treasureBoxCollision, AddressOf(dngMap, treasureBoxes[chest].posX));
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
    DC_FUNCTION(0x1b5740, "NameExchg__FPci", int, NameExchg, (Pointer<char> files, int nameNo))
    {
        strcpy(nameblock, *Pointer<uint32_t>(nameNo * 8 + 0x2a1fbc));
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
        self->entries[entry].moveDirection[2] = 0.0f;
        self->entries[entry].moveDirection[1] = 0.0f;
        self->entries[entry].moveDirection[0] = 0.0f;
        self->entries[entry].moveDirection[3] = 1.0f;
        self->entries[entry].vec20[2] = 0.0f;
        self->entries[entry].vec20[1] = 0.0f;
        self->entries[entry].vec20[0] = 0.0f;
        self->entries[entry].vec20[0] = 1.0f;
        self->entries[entry].attack = attack;
        self->entries[entry].vecScale = vecScale;
        self->entries[entry].life = life;
        self->entries[entry].radius = radius;
        self->entries[entry].targetMask = targetMask;
        self->entries[entry].hitKind = hitKind;
        self->entries[entry].attribute = attribute;
        self->entries[entry].word54 = a9;
        self->entries[entry].tagKind = -1;
        self->entries[entry].ownerUnit = -1;
        self->entries[entry].tagId = -1;
        self->entries[entry].weapon = 0;
        self->entries[entry].weaponStatus = 1;
        self->entries[entry].onlyModelKind = -1;
        self->entries[entry].kickBackZ = 0.0f;
        self->entries[entry].kickBackY = 0.0f;
        self->entries[entry].kickBackX = 0.0f;
        self->entries[entry].word8C = 1.0f;
        self->entries[entry].pushSpeed = 0.0f;
        self->entries[entry].pushDecel = 0.0f;
        self->entries[entry].kickBackKind = 0;
        self->entries[entry].hitInterval = 0;
        self->entries[entry].hitTimer = 0;
        self->lastSet = entry;
        return entry;
    }

    // CCollisionData::SetKickBack(float *, float, float, int): a leaf (no calls).
    DC_FUNCTION(0x1b5ae0, "SetKickBack__14CCollisionDataFPfffi", void, CCollisionData_SetKickBack, (Pointer<CCollisionData> self, Pointer<FVector> vector, Float pushSpeed, Float pushDecel, int kickBackKind))
    {
        self->entries[self->lastSet].kickBackX = vector->x;
        self->entries[self->lastSet].kickBackY = vector->y;
        self->entries[self->lastSet].kickBackZ = vector->z;
        self->entries[self->lastSet].pushSpeed = pushSpeed;
        self->entries[self->lastSet].pushDecel = pushDecel;
        self->entries[self->lastSet].kickBackKind = kickBackKind;
    }

    // CDngMessageMan::SetStatus_Dry(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b5c30, "SetStatus_Dry__14CDngMessageManFfff", void, CDngMessageMan_SetStatus_Dry, (Pointer<CDngMessageMan> self, Float waterMax, Float water, Float water2))
    {
        Float dryLine = 0.1f * waterMax;
        if (dryLine < water2 && self->messageId == 170)
            self->messageId = -1;
        if (0.0f < water2 && self->messageId == 171)
            self->messageId = -1;
        if (dryLine <= 0.5f + water && dryLine > water2 - 0.5f && self->messageId == -1)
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
    DC_FUNCTION(0x1b6e80, "setCameraPassData__FP9CFrameVu1P7CCameraPcPc", void, setCameraPassData, (Pointer<CFrameVu1> frameVu1, Pointer<CCamera> camera2, Pointer<char> posFrameName, Pointer<char> refFrameName))
    {
        Frame<0x90> frame;
        Pointer<FMatrix> lWMatrix(frame + 0x50);
        Pointer<FVector> pos(frame + 0x80);
        CFrame_GetLWMatrix(CFrame_SearchFrame(frameVu1, refFrameName), lWMatrix);
        CCamera_SetRef(camera2, pos);
        CFrame_GetLWMatrix(CFrame_SearchFrame(frameVu1, posFrameName), lWMatrix);
        CCamera_SetPos(camera2, pos);
    }

    // getFramePos(CFrameVu1 *, char *, float *): it calls CFrame::SearchFrame, CFrame::GetWorldPosition.
    DC_FUNCTION(0x1b6f30, "getFramePos__FP9CFrameVu1PcPf", void, getFramePos, (Pointer<CFrameVu1> frameVu1, Pointer<char> frameName, Pointer<Float> out))
    {
        Frame<0x30> frame;
        Pointer<FVector> local(frame + 0x20);
        Pointer<CFrame> frame2 = CFrame_SearchFrame(frameVu1, frameName);
        local->z = 0.0f;
        local->y = 0.0f;
        local->x = 0.0f;
        local->w = 0.0f;
        CFrame_GetWorldPosition(frame2, out, local);
    }

    // makeWeaponName(char *, int): it calls strcpy, strcat, sprintf.
    DC_FUNCTION(0x1b6f80, "makeWeaponName__FPci", void, makeWeaponName, (Pointer<char> path, int transWepNo))
    {
        Frame<0x90> frame;
        Pointer<MakeWeaponNameFrame> makeWeaponNameFrame(frame + 0x0);
        Pointer<uint8_t> text(frame + 0x80);
        uint64_t chara = weaponNamePrefix().chara45;
        copyBytes(AddressOf(makeWeaponNameFrame, namePrefixes[0]), 0x26b1f0, 16);
        *AddressOf(makeWeaponNameFrame, namePrefixes[4]).as<uint64_t>() = chara;
        uint64_t chara2 = weaponNameFirst().chara45;
        copyBytes(AddressOf(makeWeaponNameFrame, firstWeapons[0]), 0x26b210, 16);
        *AddressOf(makeWeaponNameFrame, firstWeapons[4]).as<uint64_t>() = chara2;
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
        strcpy(path, "dun/item/main_wep/");
        strcat(path, makeWeaponNameFrame->namePrefixes[firstWeapon]);
        int firstWeapons = transWepNo - makeWeaponNameFrame->firstWeapons[firstWeapon];
        if (firstWeapons < 10)
            sprintf(text, "0%d", firstWeapons);
        else
            sprintf(text, "%2d", firstWeapons);
        strcat(path, text);
    }

    // BtGetItemNamePath(char *, char *, int): it calls TransWepNo, makeWeaponName, strcpy, strcat, printf.
    DC_FUNCTION(0x1b7120, "BtGetItemNamePath__FPcPci", void, BtGetItemNamePath, (Pointer<char> path, Pointer<char> imgPath, int item))
    {
        int weaponNo = TransWepNo(item);
        if (weaponNo >= 257)
            makeWeaponName(path, weaponNo);
        else
        {
            if (!*(ComItemInfo + (weaponNo * 4 + 2172)).as<uint32_t>())
                weaponNo = 145;
            strcpy(path, "dun/item/main_data/");
            strcat(path, *(ComItemInfo + (weaponNo * 4 + 2172)).as<uint32_t>());
        }
        strcpy(imgPath, path);
        strcat(path, ".mds");
        strcat(imgPath, ".img");
        printf("mds = %s\n", path);
        printf("img = %s\n", imgPath);
    }

    // BtGetWeaponNamePath2(char *, char *, int, int): it calls strcpy, sprintf, strcat.
    DC_FUNCTION(0x1b7250, "BtGetWeaponNamePath2__FPcPcii", int, BtGetWeaponNamePath2, (Pointer<char> mdsPath, Pointer<char> imgPath, int pathPrefixe, int kind))
    {
        Frame<0x90> frame;
        Pointer<BtGetWeaponNamePath2Frame> btGetWeaponNamePath2Frame(frame + 0x0);
        Pointer<uint8_t> text(frame + 0x70);
        uint64_t chara = weaponPathPrefix().chara45;
        copyBytes(AddressOf(btGetWeaponNamePath2Frame, pathPrefixes[0]), 0x26b230, 16);
        *AddressOf(btGetWeaponNamePath2Frame, pathPrefixes[4]).as<uint64_t>() = chara;
        int pathPrefixes = btGetWeaponNamePath2Frame->pathPrefixes[pathPrefixe];
        strcpy(nameWepBuff_mds, pathPrefixes);
        strcpy(nameWepBuff_img, pathPrefixes);
        if (kind < 10)
            sprintf(text, "0%d", kind);
        else
            sprintf(text, "%2d", kind);
        strcat(nameWepBuff_mds, text);
        strcat(nameWepBuff_mds, ".chr");
        strcat(nameWepBuff_img, text);
        strcat(nameWepBuff_img, ".cfg");
        strcpy(mdsPath, nameWepBuff_mds);
        return strcpy(imgPath, nameWepBuff_img);
    }

    // BtGetWeaponNamePath3(char *, char *, int): it calls GetWeaponData, printf, BtGetWeaponNamePath2.
    DC_FUNCTION(0x1b73b0, "BtGetWeaponNamePath3__FPcPci", void, BtGetWeaponNamePath3, (Pointer<char> text, Pointer<char> file, int item))
    {
        if (item < 257)
            return;
        Pointer<WeaponData> weaponData = GetWeaponData(item);
        if (!weaponData)
            return;
        int owner = weaponData->owner;
        int kind = item - defWeapon_2[owner];
        printf("offset %d\n", kind, item);
        BtGetWeaponNamePath2(text, file, owner, kind);
    }

    // createAttachVolume(int, int): it calls rand, fptosi.
    DC_FUNCTION(0x1b7530, "createAttachVolume__Fii", int, createAttachVolume, (int item, int chara2))
    {
        if (item < 91 || item >= 95)
            return 0;
        int roll = fptosi(50.0f * Float(rand()) / 2.1474836e+09f);
        roll = roll + fptosi(50.0f * Float(rand()) / 2.1474836e+09f);
        int result = 1;
        if (roll < 31)
            result = 2;
        if (roll < 16)
            return 3;
        return result;
    }

    // CCollisionData::CheckHitUser(float *, int, float): it calls sceVu0CopyVector, DistVector.
    DC_FUNCTION(0x1b5920, "CheckHitUser__14CCollisionDataFPfif", int, CCollisionData_CheckHitUser, (Pointer<CCollisionData> self, Pointer<Float> position, int userMask, Float heights))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> entries(frame + 0x70);
        sceVu0CopyVector(vector, position);
        vector->y = 0.0f;
        Float bottom = position[1];
        Float top = bottom + heights;
        for (int entry = 0; turn(entry < 96); entry++)
        {
            if (self->used[entry] && userMask & self->entries[entry].targetMask && self->entries[entry].hitTimer == self->entries[entry].hitInterval)
            {
                sceVu0CopyVector(entries, AddressOf(self, entries[entry]));
                entries->y = 0.0f;
                Float distance = DistVector2(vector, entries);
                Float radius = self->entries[entry].radius;
                if (distance <= radius)
                {
                    int flag = 1;
                    Float posY = self->entries[entry].posY;
                    Float sphereTop = posY + radius;
                    Float sphereBottom = posY - radius;
                    if (sphereTop >= top && sphereBottom < top)
                        flag = 0;
                    if (sphereTop >= bottom && sphereBottom < bottom)
                        flag = 0;
                    if (sphereTop <= top && sphereBottom > bottom)
                        flag = 0;
                    if ((sphereTop >= top && sphereBottom < bottom) || !flag)
                        return entry;
                }
            }
        }
        return -1;
    }

    // LoadCollisionFilePack(unsigned int *, char *, CDataAlloc2<1> *): it calls GetPackFile, printf, exit,
    // LoadCollisionFile.
    DC_FUNCTION(0x1b6e00, "LoadCollisionFilePack__FPUiPcP14CDataAlloc2<1>", int, LoadCollisionFilePack, (Pointer<int> readBuffer, Pointer<char> fileName, int dataAlloc))
    {
        Frame<0x50> frame;
        Pointer<int> packFile(frame + 0x4c);
        int packFile2 = GetPackFile2(readBuffer, fileName, packFile);
        if (!packFile2)
        {
            printf("Model NotFound!!%s\n", fileName);
            game_exit2(-1);
        }
        return LoadCollisionFile2(packFile2, dataAlloc);
    }
}
