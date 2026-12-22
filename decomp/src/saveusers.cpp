// The save data's users (CSaveData through its pointer, world.h: saveDataPtr): the Mardan sword and the fishing
// records, the game flags the menus check, the dungeon status's items (check, get, add, lose), the NPCs' talk, the Atla
// tips and messages, the characters' names, the town editor's load and save, the menus' cursors on exit, the default
// weapon.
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

    // int GetMardanGareyanFlag(): the Mardan sword's flag (a word of the save data).
    DC_FUNCTION(0x1f1270, "GetMardanGareyanFlag__Fv", int, GetMardanGareyanFlag, ())
    {
        World &w = world();
        return Field(CSaveData, mardanCatches, w.saveDataPtr.address);
    }

    // int AlreadyGetMardanWeapon(): whether the Mardan sword was got (a game flag and its own flag).
    DC_FUNCTION(0x1f13a0, "AlreadyGetMardanWeapon__Fv", int, AlreadyGetMardanWeapon, ())
    {
        int gameFlag = CSaveData_GetGameFlag(world().saveDataPtr, 202);
        if (!gameFlag)
        {
            if (GetMardanGareyanFlag() > 0)
                return 1;
            return 2;
        }
        if (gameFlag == 1)
            return 0;
        return gameFlag;
    }

    // void SetAlreadyGetMardanWeapon(int): the Mardan sword's game flag set.
    DC_FUNCTION(0x1f1290, "SetAlreadyGetMardanWeapon__Fi", void, SetAlreadyGetMardanWeapon, (int a0))
    {
        CSaveData_SetGameFlag(world().saveDataPtr, 202, a0);
    }

    // int GetFishMardanGarayanNum(): the Mardan Garayan fish count (an int flag).
    DC_FUNCTION(0x1f1340, "GetFishMardanGarayanNum__Fv", int, GetFishMardanGarayanNum, ())
    {
        return CSaveData_GetGameIntFlag(world().saveDataPtr, 20);
    }

    // void SetFishMardanGarayanNum(int): the Mardan Garayan fish count set (an int flag; printed).
    DC_FUNCTION(0x1f12c0, "SetFishMardanGarayanNum__Fi", void, SetFishMardanGarayanNum, (int a0))
    {
        int fishMardanGarayanNum = a0 + GetFishMardanGarayanNum();
        if (fishMardanGarayanNum < 0)
            fishMardanGarayanNum = 0;
        if (fishMardanGarayanNum >= 10001)
            fishMardanGarayanNum = 10000;
        CSaveData_SetGameIntFlag(world().saveDataPtr, 20, fishMardanGarayanNum);
        printf(0x29d3e0, GetFishMardanGarayanNum(), fishMardanGarayanNum);
    }

    // void ClearFishMardanGarayanNum(): the Mardan Garayan fish count cleared.
    DC_FUNCTION(0x1f1370, "ClearFishMardanGarayanNum__Fv", void, ClearFishMardanGarayanNum, ())
    {
        CSaveData_SetGameIntFlag(world().saveDataPtr, 20, 0);
    }

    // int GetFishingRankData(int): a fishing rank (GetFishingRank).
    DC_FUNCTION(0x1f2e50, "GetFishingRankData__Fi", Pointer<SaveFishRank>, GetFishingRankData, (int row))
    {
        World &w = world();
        return Pointer<SaveFishRank>(CSaveData_GetFishingRank(w.saveDataPtr, row));
    }

    // void ExitFishingExchange(): the fishing exchange left: the points saved, its textures freed, the pad back.
    DC_FUNCTION(0x1f2d30, "ExitFishingExchange__Fv", void, ExitFishingExchange, ())
    {
        World &w = world();
        commonMenuMes1().anchorMode = -1;
        CSaveData_SetFishingPoint(w.saveDataPtr, w.fishMenu.word08);
        CTextureManager_DeleteTextureBlock(TexManager, w.fishMenu.textureBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
    }

    // int GetMenuHebikiriFlag(): a game flag the menu checks.
    DC_FUNCTION(0x20bf80, "GetMenuHebikiriFlag__Fv", int, GetMenuHebikiriFlag, ())
    {
        return CSaveData_GetGameFlag(world().saveDataPtr, 48);
    }

    // int EastKingCheckComplete(): whether the east king's request is done (game flags).
    DC_FUNCTION(0x20eae0, "EastKingCheckComplete__Fv", int, EastKingCheckComplete, ())
    {
        World &w = world();
        if (!w.saveDataPtr)
            return 0;
        int flag = 1;
        for (int i = 0; turn(i < 12); i++)
        {
            if (!CSaveData_GetGameFlag(w.saveDataPtr, i + 230))
                flag = 0;
        }
        return flag;
    }

    // int GetGameFlagForManualMenu(): whether the manual menu shows (an item in the dungeon status).
    DC_FUNCTION(0x233560, "GetGameFlagForManualMenu__Fv", int, GetGameFlagForManualMenu, ())
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        if (!dngStatus)
            return 1;
        int flag = 0;
        if (CDngStatusData_SearchItemIndexNo(dngStatus, 253) >= 0)
            flag = 1;
        return flag;
    }

    // int AlreadyPeopleTalk(int, int): whether an NPC talked (GetGrdNPCData).
    DC_FUNCTION(0x2185a0, "AlreadyPeopleTalk__Fii", int, AlreadyPeopleTalk, (int village, int chipNo))
    {
        Pointer<SaveGrdNpc> grdNPCData = CSaveData_GetGrdNPCData(world().saveDataPtr, village, chipNo - 40);
        if (grdNPCData && chipNo - 40 >= 0)
            return grdNPCData->talkMes;
        return 1;
    }

    // int AtraTipCanDisplay(EDIT_CHIP_ATTACH_DATA *): whether an Atla tip can show (GetGrdNPCData).
    DC_FUNCTION(0x2188e0, "AtraTipCanDisplay__FP21EDIT_CHIP_ATTACH_DATA", int, AtraTipCanDisplay, (Pointer<EditChipAttachment> editChipAttachment))
    {
        if (!editChipAttachment)
            return 1;
        if (editChipAttachment->chipNo >= 40)
            return 1;
        int npcNo = editChipAttachment->npcNo;
        if (npcNo < 0)
            return 1;
        Pointer<SaveGrdNpc> grdNPCData = CSaveData_GetGrdNPCData(world().saveDataPtr, menuAtoraSel().village, npcNo);
        if (!(grdNPCData->flags & 2))
            return 0;
        return 1;
    }

    // int GetAtraMsgNo(int, int): an Atla's message number (its edit data, an int flag).
    DC_FUNCTION(0x218cc0, "GetAtraMsgNo__Fii", int, GetAtraMsgNo, (int mapNo, int a1))
    {
        if (a1 < 0 || a1 >= 100)
            return 999;
        Pointer<int> editAtraData = GetEditAtraData(mapNo, a1);
        int n = mapNo * 5;
        int i = editAtraData[1] + (n * 40 + 1000);
        if (mapNo == 2 && a1 == 1)
        {
            int gameIntFlag = CSaveData_GetGameIntFlag(world().saveDataPtr, 1);
            if (gameIntFlag > 0)
                i += gameIntFlag + 28;
        }
        if (a1 >= 40)
            i += 40;
        if (a1 >= 80)
            return i + 40;
        return i;
    }

    // int GetAtoraMaxVillage(): the last village with Atlas (VisitMap, QuestDungeon).
    DC_FUNCTION(0x22bc40, "GetAtoraMaxVillage__Fv", int, GetAtoraMaxVillage, ())
    {
        World &w = world();
        int n = 3;
        for (int i = 4; turn(i >= 0); i--)
        {
            if (CSaveData_VisitMap(w.saveDataPtr, i, 0) || CSaveData_QuestDungeon(w.saveDataPtr, i, 0))
            {
                n = i + 3;
                break;
            }
        }
        if (CSaveData_QuestDungeon(w.saveDataPtr, 5, 0))
            n = 8;
        if (n >= 3 && n < 9)
            return n;
        return 8;
    }

    // int GetMsgLengthCharaName(int): a character's name length (GetCharaName).
    DC_FUNCTION(0x23cde0, "GetMsgLengthCharaName__Fi", int, GetMsgLengthCharaName, (int chara2))
    {
        World &w = world();
        if (chara2 < 0 || chara2 >= 6)
            return 0;
        Pointer<uint16_t> charaName(CSaveData_GetCharaName(w.saveDataPtr, chara2));
        int i;
        for (i = 0; turn(*charaName && i < 10); i++)
            charaName++;
        return i;
    }

    // int ClsMes::GetNameLen(int): a character's name length for the messages (GetCharaName).
    DC_FUNCTION(0x14cbd0, "GetNameLen__6ClsMesFi", int, ClsMes_GetNameLen, (Pointer<ClsMes> self, int a1))
    {
        World &w = world();
        if (a1 < 0)
            return -1;
        if (a1 >= 6)
            return -1;
        Pointer<uint16_t> charaName(CSaveData_GetCharaName(w.saveDataPtr, a1));
        for (int i = 0; turn(i < 11); i++)
        {
            if (!charaName[i])
                return i;
        }
        return -1;
    }

    // void EdClearItemOverFlag(): the dungeon status's item-over flag cleared.
    DC_FUNCTION(0x173240, "EdClearItemOverFlag__Fv", void, EdClearItemOverFlag, ())
    {
        CSaveData_GetDngStatus(world().saveDataPtr)->stockFull = 0;
    }

    // int EdCheckItem(int): an item's index in the dungeon status (SearchItemIndexNo), -1 if none.
    DC_FUNCTION(0x173270, "EdCheckItem__Fi", int, EdCheckItem, (int a0))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int convertItemNo = ConvertItemNo(a0);
        if (convertItemNo >= 0)
            return CDngStatusData_SearchItemIndexNo(dngStatus, convertItemNo);
        return -1;
    }

    // int EdCheckGetItem(int): whether an item can be got (CheckItemGet).
    DC_FUNCTION(0x1732e0, "EdCheckGetItem__Fi", int, EdCheckGetItem, (int side))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int convertItemNo = ConvertItemNo(side);
        if (convertItemNo >= 0)
            return CDngStatusData_CheckItemGet(dngStatus, convertItemNo);
        return 0;
    }

    // void EdGetItem(int, int, int): an item got (CDngStatusData::GetItem).
    DC_FUNCTION(0x1730a0, "EdGetItem__Fiii", void, EdGetItem, (int side, int a1, int a2))
    {
        int n = a1;
        if (n < 0)
            n = 1;
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int convertItemNo = ConvertItemNo(side);
        if (convertItemNo < 0)
            return;
        for (int i = 0; turn(i < n); i++)
        {
            if (a2 > 0)
                CDngStatusData_GetItem(dngStatus, convertItemNo, a2);
            else
                CDngStatusData_GetItem(dngStatus, convertItemNo, 0);
        }
    }

    // void EdAddMaxItem(int): the dungeon status's item capacity raised.
    DC_FUNCTION(0x173180, "EdAddMaxItem__Fi", int, EdAddMaxItem, (int a0))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int item = dngStatus->packSize;
        int packSize = item + a0;
        if (packSize < 0)
            packSize = 0;
        if (packSize >= 101)
            packSize = 100;
        for (;;)
        {
            if (item >= packSize)
            {
                dngStatus->packSize = packSize;
                return packSize;
            }
            loopTurned();
            dngStatus->items[item] = -1;
            item++;
        }
    }

    // int PlayerAllItemCheck(int): an item's count over the bag and the stock (SearchItemIndexNo, SearchItem).
    DC_FUNCTION(0x225530, "PlayerAllItemCheck__Fi", int, PlayerAllItemCheck, (int a0))
    {
        World &w = world();
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        Pointer<CStockItem> stockItem = CSaveData_GetStockItem(w.saveDataPtr);
        int flag = 0;
        if (CDngStatusData_SearchItemIndexNo(dngStatus, a0) >= 0)
            flag = 1;
        if (CStockItem_SearchItem(stockItem, a0))
            return 1;
        return flag;
    }

    // void EquipDefaultWeapon(int): a character's default weapon equipped (GetDefaultWeaponNo).
    DC_FUNCTION(0x20bfb0, "EquipDefaultWeapon__Fi", void, EquipDefaultWeapon, (int charaWeapon))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int defaultWeaponNo = GetDefaultWeaponNo(charaWeapon);
        for (int weaponSlots = 0; turn(weaponSlots < 10); weaponSlots++)
        {
            int weaponId = dngStatus->charaWeapons[charaWeapon].weapons[weaponSlots].weaponId;
            if (defaultWeaponNo == weaponId || defaultWeaponNo + 1 == weaponId)
            {
                dngStatus->weaponSlots[charaWeapon] = weaponSlots;
                return;
            }
        }
    }

    // void SetWeaponAttachStatus(WEAPON_HAVE *): a weapon's values with its attachments (WeaponAllValueSet).
    DC_FUNCTION(0x225aa0, "SetWeaponAttachStatus__FP11WEAPON_HAVE", void, SetWeaponAttachStatus, (Pointer<WeaponHave> weaponHave))
    {
        if (!weaponHave)
            return;
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        if (!dngStatus)
        {
            printf(0x29ee50 /* "cdng is NULL!!!!\n" */);
            return;
        }
        int chara2 = dngStatus->chara;
        int weaponSlots = dngStatus->weaponSlots[chara2];
        Pointer<WeaponHave> weaponHave2 = AddressOf(dngStatus, charaWeapons[chara2].weapons[weaponSlots]);
        if (!weaponHave2)
        {
            printf(0x29ee70 /* "actwep is NULL\n" */, chara2);
            return;
        }
        WeaponAllValueSet(weaponHave2, weaponHave, 0);
    }

    // void EdDeleteE05RoboParts(): the E05 robot parts taken from the edit parts info.
    DC_FUNCTION(0x17ecf0, "EdDeleteE05RoboParts__Fv", void, EdDeleteE05RoboParts, ())
    {
        Frame<0x30> frame;
        Pointer<int> parts3(frame + 0x2c);
        World &w = world();
        for (int i = 0; turn(i < 14); i++)
        {
            Pointer<SavePartInfo> editPartsInfo2 = CSaveData_GetEditPartsInfo(w.saveDataPtr, 4, i);
            if (editPartsInfo2)
            {
                editPartsInfo2->inUse = 0;
                editPartsInfo2->placedCount = 0;
                editPartsInfo2->totalCount = 0;
            }
        }
        Pointer<uint16_t> elemData(CSaveData_GetElemData(w.saveDataPtr, 4));
        if (elemData)
        {
            for (int i = 0; turn(i < 128); i++)
            {
                *elemData = 65535;
                elemData++;
            }
        }
        Pointer<TownPartsRecord> parts2 = CSaveData_GetParts(w.saveDataPtr, 4, parts3);
        int i = 0;
        while (turn(i < *parts3))
        {
            parts2->partsNo = -1;
            i++;
            parts2++;
        }
    }

    // void EdSetMapFlag(int, int): a map flag set (SetMapFlag, with the map number).
    DC_FUNCTION(0x178090, "EdSetMapFlag__Fii", void, EdSetMapFlag, (int mapFlag, int a1))
    {
        World &w = world();
        if (mapFlag <= 0)
            return;
        CSaveData_SetMapFlag(w.saveDataPtr, w.mapNo, mapFlag, a1);
    }

    // void EditLoad(): the town editor's ground and parts loaded from the save data, the time from it.
    DC_FUNCTION(0x177c80, "EditLoad__Fv", void, EditLoad, ())
    {
        World &w = world();
        if (w.mapNo < 5)
        {
            CEditPartsInfo_Load(g_EditPartsInfo, w.edNowMap, w.saveDataPtr, 0);
            CEditGround_Load2(w.editGround, w.edNowMap, w.saveDataPtr);
        }
        EditPartsObjectOnOff();
        CEditGround_MakePartsBox(w.editGround);
        w.editNowTime = 0.01f * Float(fptosi(100.0f * CSaveData_GetNowTime(w.saveDataPtr)) % 1200);
    }

    // void EditSave(): the town editor's ground and parts saved to the save data, the time to it.
    DC_FUNCTION(0x177bf0, "EditSave__Fv", void, EditSave, ())
    {
        World &w = world();
        int mapNo = w.mapNo;
        if (mapNo < 5 && mapNo >= 0)
        {
            CEditGround_Save2(w.editGround, w.edNowMap, w.saveDataPtr);
            CEditPartsInfo_Save(g_EditPartsInfo, w.edNowMap, w.saveDataPtr);
        }
        Pointer<EditMapInfo> editMapList = w.editMapList;
        if (!editMapList)
            return;
        if (editMapList->timeStop)
            return;
        CSaveData_SetNowTime(w.saveDataPtr, w.editNowTime);
    }

    // void ExitItemSelect(): the item select left (its menu cursor kept).
    DC_FUNCTION(0x202420, "ExitItemSelect__Fv", void, ExitItemSelect, ())
    {
        commonMenuMes3().maxRows = 3;
        commonMenuMes3().shiftPunct = 0;
        commonMenuMes3().cellW = 11;
        atoraNameMes().fitToText = 0;
        atoraNameMes().anchorMode = -1;
        Pointer<CMenuCursor> menuCursor = CSaveData_GetMenuCursor(world().saveDataPtr);
        if (menuCursor->reset)
            return;
        menuCursor->cursor[0] = itemMenuMode().boardCursor;
        menuCursor->screen[0] = uint16_t(itemMenuMode().mode);
        menuCursor->itemCategory = itemMenuMode().itemCategory;
    }

    // void ExitAtoraSelect(): the Atla select left (its menu cursor kept, the message back).
    DC_FUNCTION(0x21a890, "ExitAtoraSelect__Fv", void, ExitAtoraSelect, ())
    {
        Pointer<CMenuCursor> menuCursor = CSaveData_GetMenuCursor(world().saveDataPtr);
        if (!menuCursor->reset)
        {
            menuCursor->screen[3] = menuAtoraSel().page;
            int page = menuAtoraSel().page;
            int part = 0;
            if (page != 1)
            {
                if (!page)
                    part = menuAtoraSel().part;
            }
            else
                part = menuAtoraSel().row;
            menuCursor->cursor[3] = part;
        }
        ClsMes_SetBuff(CommonMenuMes2, menuAtoraSel().savedMesBuff);
        commonMenuMes3().anchorMode = -1;
        ClsMes_Preset(CommonMenuMes3, 1);
        atoraNameMes().shiftPunct = 0;
    }

    // void ExitItemShop2(): the second shop left: the goods back, a game flag by an item.
    DC_FUNCTION(0x1eb980, "ExitItemShop2__Fv", void, ExitItemShop2, ())
    {
        World &w = world();
        ShopCancelGoodReturn2();
        ShopMenuExit();
        Pointer<CSaveData> saveData = w.saveDataPtr;
        if (!saveData)
            return;
        if (shopMenu().shopId != 1)
            return;
        if (CSaveData_GetGameFlag(saveData, 200))
            return;
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        if (!dngStatus)
            return;
        if (CDngStatusData_SearchItemIndexNo(dngStatus, 5) < 0)
            return;
        CSaveData_SetGameFlag(w.saveDataPtr, 200, 1);
    }

    // int SaveMenuKeySaveDecide(): the save menu's decision (the card's function, the config).
    DC_FUNCTION(0x2218a0, "SaveMenuKeySaveDecide__Fv", int, SaveMenuKeySaveDecide, ())
    {
        World &w = world();
        if (!CGamePad_Down(GamePad, 64))
        {
            if (!CGamePad_Down(GamePad, 32))
                return 1;
            w.saveMenu.step = 7;
            ComMenuSePlay(2);
            w.saveMenu.timer = 0;
            return 1;
        }
        CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
        int slot = w.saveMenu.slot;
        mcAccess().savedSlot = slot;
        CSaveData_GetConfigData(w.saveDataPtr)->cardSlot = slot;
        w.saveMenu.step = 10;
        ComMenuSePlay(1);
        return 1;
    }

    // void NameDefaultSet(int): a character's default name set (by the language).
    DC_FUNCTION(0x23c770, "NameDefaultSet__Fi", void, NameDefaultSet, (int chara2))
    {
        Frame<0x3d0> frame;
        Pointer<uint16_t> values(frame + 0x30);
        World &w = world();
        int menuLangFlag = GetMenuLangFlag();
        copyBlock(values, 0x295b50, 924, 16);
        Pointer<SaveCharaName> charaName(CSaveData_GetCharaName(w.saveDataPtr, chara2));
        int length = 0;
        for (;;)
        {
            int text = int16_t(*Pointer<uint16_t>(length * 2 + (chara2 * 22 + (menuLangFlag * 132 + (frame + 0))) + 48));
            if (!text || length >= 10)
                break;
            loopTurned();
            charaName->text[length] = text;
            length++;
        }
        w.nameSelect.length = length;
        while (turn(length < 32))
        {
            charaName->text[length] = 0;
            length++;
        }
    }

    // int SetAndGetNameRegistTbl(int): a character's name in the name entry's table (NameRegistCodeJtoE).
    DC_FUNCTION(0x14e580, "SetAndGetNameRegistTbl__Fi", Pointer<uint16_t>, SetAndGetNameRegistTbl, (int a0))
    {
        World &w = world();
        if (a0 < 0)
            return nullptr;
        if (a0 >= 6)
            return nullptr;
        for (int i = 0; turn(i < 11); i++)
            NameRegistTbl[i + a0 * 11] = 65280;
        Pointer<SaveCharaName> charaName(CSaveData_GetCharaName(w.saveDataPtr, a0));
        for (int i = 0; turn(i < 11); i++)
        {
            int text = uint16_t(charaName->text[i]);
            if (!text)
                NameRegistTbl[i + a0 * 11] = 65280;
            else
                NameRegistTbl[i + a0 * 11] = NameRegistCodeJtoE(text - 1);
        }
        return NameRegistTbl + a0 * 11;
    }

    // int ClsMes::GetNameWidth(int): a character's name's width for the messages.
    DC_FUNCTION(0x14cc60, "GetNameWidth__6ClsMesFi", int, ClsMes_GetNameWidth, (Pointer<ClsMes> self, int a1))
    {
        World &w = world();
        if (a1 < 0)
            return -1;
        if (a1 >= 6)
            return -1;
        Pointer<SaveCharaName> charaName(CSaveData_GetCharaName(w.saveDataPtr, a1));
        int i = 0;
        for (int i2 = 0; turn(i2 < 11); i2++)
        {
            int text = uint16_t(charaName->text[i2]);
            if (!text)
                return int16_t(i);
            int nameRegistCodeJtoE = NameRegistCodeJtoE(text - 1);
            if (nameRegistCodeJtoE >= -768 && nameRegistCodeJtoE < -610)
                i = int16_t(i + ClsMes_GetGaijiW(self, nameRegistCodeJtoE));
            else
                i = int16_t(i + int16_t(uint16_t(self->cellW)));
        }
        return -1;
    }

    // void EdInitMesParam(): the town's message parameters (the config's speed).
    DC_FUNCTION(0x1781d0, "EdInitMesParam__Fv", void, EdInitMesParam, ())
    {
        Pointer<CSaveData> configData = CSaveData_GetConfigData(world().saveDataPtr);
        Float textSpeed;
        if (configData->messageSpeed)
            textSpeed = 0.6f;
        else
            textSpeed = 0.3f;
        editMes1().maxCols = 21;
        editMes1().maxRows = 4;
        editMes1().textSpeed = textSpeed;
        editMes1().textSpeedNormal = textSpeed;
        editMes1().fontTexture = 26;
        editMes1().frameStyle = 0;
        editMes1().endCursor = 0;
        editMes1().centerText = 1;
        editMes1().fadeStep = 0.1f;
        editMes1().endCursor = 1;
        editEventMes1().maxCols = 21;
        editEventMes1().maxRows = 4;
        editEventMes1().textSpeed = textSpeed;
        editEventMes1().textSpeedNormal = textSpeed;
        editEventMes1().fontTexture = 26;
        editEventMes1().frameStyle = 0;
        editEventMes1().endCursor = 0;
        editEventMes1().centerText = 1;
        editEventMes1().fadeStep = 0.1f;
        editEventMes1().endCursor = 1;
        ClsMes_Preset(EditSystemMes, 1);
        editSystemMes().balloon = 0;
        editSystemMes().fitToText = 1;
        editSystemMes().textSpeed = 0.0f;
        editSystemMes().textSpeedNormal = 0.0f;
        editSystemMes().endCursor = 0;
        editSystemMes().fadeStep = 1.0f;
        editSystemMes().maxCols = 26;
        editSystemMes().maxRows = 1;
        editSystemMes().centerText = 0;
        editSystemMes().frameStyle = 3;
        ClsMes_Preset(EditNameMes, 4);
        editNameMes().fontTexture = 26;
        editNameMes().maxRows = 4;
        editNameMes().balloon = 0;
        editNameMes().fitToText = 0;
        editNameMes().frameStyle = 3;
    }

    // int GetNumHowManyItemsHave(int): how many of an item the party has.
    DC_FUNCTION(0x2101d0, "GetNumHowManyItemsHave__Fi", int, GetNumHowManyItemsHave, (int item))
    {
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
        if (!commonItemInfo)
            return 0;
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        if (!dngStatus)
            return 0;
        int i = 0;
        if (commonItemInfo->kind == 2)
        {
            Pointer<WeaponData> weaponData = GetWeaponData(item);
            if (weaponData)
            {
                Pointer<WeaponHave> weaponHave = AddressOf(dngStatus, charaWeapons[weaponData->owner].weapons[0]);
                for (int i2 = 0; turn(i2 < 10); i2++)
                {
                    if (item == weaponHave[i2].weaponId)
                        i++;
                }
            }
        }
        return i;
    }

    // int GetNowModeMaxNum(int, int *): the bag's capacity in a mode.
    DC_FUNCTION(0x232290, "GetNowModeMaxNum__FiPi", int, GetNowModeMaxNum, (int bagTab, Pointer<int> out))
    {
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int i = 0;
        if (bagTab == 2)
        {
            for (int i2 = 0; turn(i2 < 43); i2++)
            {
                if (dngStatus->attachStock[i2].itemId >= 81)
                    i++;
            }
            if (!out)
                return i;
            if (i < 41)
                return i;
            *out = 1;
            return i;
        }
        if (bagTab == 1)
        {
            for (int charaWeapon = 0; turn(charaWeapon < 6); charaWeapon++)
            {
                for (int weapon = 0; turn(weapon < 11); weapon++)
                {
                    if (dngStatus->charaWeapons[charaWeapon].weapons[weapon].weaponId >= 257)
                    {
                        i++;
                        if (weapon == 10 && out)
                            *out = charaWeapon + 1;
                    }
                }
            }
            return i;
        }
        if (bagTab)
            return 0;
        int item = 0;
        int packSize;
        for (;;)
        {
            packSize = dngStatus->packSize;
            if (item >= packSize + 3)
                break;
            loopTurned();
            if (dngStatus->items[item] >= 132)
                i++;
            item++;
        }
        for (int slotCount = 0; turn(slotCount < 3); slotCount++)
        {
            if (dngStatus->slotItems[slotCount] >= 132)
                i += dngStatus->slotCounts[slotCount];
        }
        if (!out)
            return i;
        if (packSize >= i)
            return i;
        *out = 1;
        return i;
    }

    // int SetAttachMentValue(int, int, short, ATTACH_LIST *): an attachment's values from its data.
    DC_FUNCTION(0x225f50, "SetAttachMentValue__FiisP11ATTACH_LIST", void, SetAttachMentValue, (int item, int a1, int btItemCount, Pointer<AttachList> a3))
    {
        int n = btItemCount;
        if (item < 81 || item >= 132)
            return;
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int attachData = GetAttachData(item);
        int itemId = dngStatus->attachStock[a1].itemId;
        if (itemId < 81 || itemId >= 132)
            return;
        memset(AddressOf(dngStatus, attachStock[a1]), 0, 32);
        dngStatus->attachStock[a1].itemId = itemId;
        memcpy(AddressOf(dngStatus, attachStock[a1]), attachData, 32);
        if (int16_t(n) <= 0)
            n = 1;
        if (int16_t(n) >= 4)
            n = 3;
        if (itemId >= 91 && itemId < 95)
            Element(AttachList, values, itemId * 2 + (a1 * 32 + dngStatus.address + 34044) - 174) += n;
    }

    // int GetAtraTipNowHave(int, int): the Atla tips had (the element data, the edit parts info).
    DC_FUNCTION(0x22aa40, "GetAtraTipNowHave__Fii", int, GetAtraTipNowHave, (int stackInt, int village))
    {
        World &w = world();
        int flag = 0;
        if (stackInt < 40)
        {
            Pointer<SavePartInfo> editPartsInfo2 = CSaveData_GetEditPartsInfo(w.saveDataPtr, village, stackInt);
            if (!editPartsInfo2)
                return 0;
            if (!editPartsInfo2->inUse)
                return 0;
            return 1;
        }
        Pointer<uint16_t> elemData(CSaveData_GetElemData(w.saveDataPtr, village));
        int i = 0;
        while (turn(i < 128))
        {
            if (int16_t(*elemData) == stackInt - 40)
            {
                flag = 1;
                break;
            }
            i++;
            elemData++;
        }
        if (flag)
            return flag;
        for (int partNo = 0; turn(partNo < 24); partNo++)
        {
            Pointer<SavePartInfo> editPartsInfo2 = CSaveData_GetEditPartsInfo(w.saveDataPtr, village, partNo);
            Pointer<int> editAtraPartsData(GetEditAtraPartsData(village, partNo));
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                int n = editAtraPartsData[i2 * 7 + 5];
                if (n >= 0 && n == stackInt - 40 && editPartsInfo2->piecesGot[i2])
                    flag = 1;
            }
        }
        return flag;
    }

    // int AtoraMsgNoGet(int, int, int): an Atla's message number (its chip and parts data, an int flag).
    DC_FUNCTION(0x218da0, "AtoraMsgNoGet__Fiii", int, AtoraMsgNoGet, (int village, int atla, int row))
    {
        Pointer<EditPartRecord> atoraInfo(SearchAtoraInfo(atla));
        if (!atoraInfo)
            return -1;
        Pointer<int> editAtraPartsData(GetEditAtraPartsData(village, atoraInfo->partNo));
        if (!editAtraPartsData)
            return -1;
        int i;
        if (row)
        {
            Pointer<int> editAtraChipData = GetEditAtraChipData(village, editAtraPartsData[row * 7 - 2]);
            int editAtraPartsData2 = GetEditAtraPartsData(menuAtoraSel().village, atoraInfo->partNo);
            int n = row - 1;
            int n2 = editAtraPartsData2 + n * 28 + 20;
            int n3 = village * 5;
            i = editAtraChipData[1] + (n3 * 40 + 40);
            if (editAtraPartsData[row * 7 - 2] >= 40)
                i += 40;
            if (!Member(EditPartRecord, pieces[0].got, row * 32 + atoraInfo.address + 12))
                i += 60;
            int word04 = Member(EditPartRecord, pieces[0].word04, row * 32 + atoraInfo.address + 8);
            if ((word04 >= 0 && !atoraInfo->pieces[word04].got) || !AtraTipCanDisplay(n2))
                i = -788;
        }
        else
        {
            int partNo = atoraInfo->partNo;
            if (partNo < 0)
                i = -1000;
            else
            {
                int n = village * 5;
                i = editAtraPartsData[3] + n * 40;
                if (village == 2 && partNo == 1)
                {
                    int gameIntFlag = CSaveData_GetGameIntFlag(world().saveDataPtr, 1);
                    if (gameIntFlag > 0)
                        i += gameIntFlag + 28;
                }
            }
        }
        return i;
    }

    // int CMenuIconAutoGet::IconAutoMove(): the menu icons placed by the bag's items.
    DC_FUNCTION(0x2381d0, "IconAutoMove__16CMenuIconAutoGetFv", void, CMenuIconAutoGet_IconAutoMove, (Pointer<CMenuIconAutoGet> self))
    {
        Frame<0x70> frame;
        Pointer<IconAutoMoveFrame> iconAutoMoveFrame(frame + 0x0);
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        Float slot2X = asFloat(iconAutoGetSlotX().slot2X);
        copyBytes(AddressOf(iconAutoMoveFrame, slotXs[0]), 0x2959a0, 8);
        iconAutoMoveFrame->slotXs[2] = slot2X.bits;
        for (int icon = 0; turn(icon < 3); icon++)
        {
            if (self->icons[icon].item > 0)
            {
                Float x = self->icons[icon].x;
                self->icons[icon].x = x + (Float(iconAutoMoveFrame->slotXs[self->icons[icon].target]) - x) / 4.0f;
                Float y = self->icons[icon].y;
                self->icons[icon].y = y + (105.0f - y) / 4.0f;
                int target = self->icons[icon].target;
                if (self->icons[icon].x - Float(iconAutoMoveFrame->slotXs[target]) < 4.0f)
                {
                    if (dngStatus->slotItems[target] <= 0)
                    {
                        dngStatus->slotItems[target] = uint16_t(self->icons[icon].item);
                        dngStatus->slotCounts[target] = 1;
                        dngStatus->activeItemUses[target] = self->icons[icon].uses;
                    }
                    else
                        dngStatus->slotCounts[target]++;
                    memset(AddressOf(self, icons[icon]), -1, 16);
                }
            }
        }
    }

    // void CMenuItemStep::CheckItemVolume(): the items' volumes checked in the menu.
    DC_FUNCTION(0x235720, "CheckItemVolume__13CMenuItemStepFv", void, CMenuItemStep_CheckItemVolume, (Pointer<CMenuItemStep> self))
    {
        Frame<0x210> frame;
        Pointer<CheckItemVolumeFrame> checkItemVolumeFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        int pendingSteps = self->pendingSteps;
        if (pendingSteps <= 0)
            return;
        memset(AddressOf(checkItemVolumeFrame, guard[0]), 0, 400);
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        self->half0E = 0;
        for (int item = 0; turn(item < dngStatus->packSize); item++)
        {
            int items = dngStatus->items[item];
            if (items == 245 || items == 246 || items == 247)
            {
                copyBytes(AddressOf(checkItemVolumeFrame, table[0]), 0x295830, 16);
                int n = item / 5;
                if (n)
                    Element(CheckItemVolumeFrame, guard, item * 4 + bytes.address + 92) += 100;
                if (n != dngStatus->packSize / 5)
                    checkItemVolumeFrame->guard[item + 5] += 100;
                int n2 = item % 5;
                if (n2)
                    Element(CheckItemVolumeFrame, guard, item * 4 + bytes.address + 108) += 100;
                if (n2 != 4)
                    checkItemVolumeFrame->guard[item + 1] += 100;
                dngStatus->itemCounts[item] -= pendingSteps;
                if (dngStatus->itemCounts[item] <= 0)
                {
                    dngStatus->items[item]++;
                    int items2 = dngStatus->items[item];
                    if (items2 >= 248)
                        dngStatus->items[item] = -1;
                    else
                    {
                        Pointer<UseItemData> itemData = GetItemData(items2);
                        dngStatus->itemCounts[item] = uint16_t(itemData->amounts[0]);
                    }
                }
            }
        }
        for (int item = 0; turn(item < dngStatus->packSize); item++)
        {
            if (dngStatus->items[item] == 226)
            {
                if (checkItemVolumeFrame->guard[item] >= 101)
                    checkItemVolumeFrame->guard[item] = 100;
                int guard = fptosi(Float(pendingSteps) * (100.0f - Float(checkItemVolumeFrame->guard[item])) / 100.0f);
                dngStatus->itemCounts[item] -= guard;
                if (dngStatus->itemCounts[item] <= 0)
                    dngStatus->items[item]++;
            }
        }
        if (int16_t(*Pointer<uint16_t>((self->half0E << 1) + self.address + 16)) >= 132)
            self->half0A = 1;
        self->pendingSteps = 0;
        self->frames = 0;
    }

    // void CHitValue::Draw(): the damage numbers drawn (if the config shows them).
    DC_FUNCTION(0x1b6560, "Draw__9CHitValueFv", void, CHitValue_Draw, (Pointer<CHitValue> self))
    {
        Frame<0xb0> frame;
        Pointer<int> values(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        Pointer<IntRect> intRect3(frame + 0x90);
        Pointer<IntRect> intRect4(frame + 0xa0);
        World &w = world();
        if (!self->active)
            return;
        if (self->kind == 2)
        {
            Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
            if (configData->damageNumbersA == 1)
                return;
        }
        int kind = self->kind;
        if (!kind || kind == -1)
        {
            Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
            if (configData->damageNumbersB == 1)
                return;
        }
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29bb18 /* "stayframe" */, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x29bb28 /* "itempack" */, -1);
        Pointer<CFrame> frame2 = self->frame;
        if (frame2)
        {
            sceVu0CopyVector(vector, AddressOf(frame2, posX));
            vector->x += self->posX;
            vector->y += self->posY;
            vector->z += self->posZ;
            vector->w = 1.0f;
        }
        else
            sceVu0CopyVector(vector, self);
        if (!MGRotTransPers2D(values, vector, 0))
            return;
        if (self->digit0 == -2)
        {
            int n = fptosi(48.0f * sinf(self->digitRise0));
            *intRect2 = {0, 128, 72, 24};
            int y = values[1] - n - 48;
            *intRect = {values[0], y, 72, 24};
            set2DSprite3(0, texture2, intRect, intRect2, fptoui(self->alpha));
            return;
        }
        for (int i = 0; turn(i < 5); i++)
        {
            if (*Pointer<uint32_t>(i * 4 + self.address + 40) != 0xffffffff)
            {
                int sinf2 = fptosi(48.0f * sinf(asFloat(*Pointer<uint32_t>(i * 4 + self.address + 20))));
                int digitHeight = self->digitHeight;
                int digitWidth = self->digitWidth;
                int digitV = self->digitV;
                intRect4->x = self->digitU + *Pointer<uint32_t>(i * 4 + self.address + 40) * digitWidth;
                intRect4->y = digitV;
                intRect4->w = digitWidth;
                intRect4->h = digitHeight;
                int digitHeight2 = self->digitHeight;
                int digitWidth2 = self->digitWidth;
                int y = values[1] - sinf2 - 48;
                *intRect3 = {values[0] - i * digitWidth2, y, digitWidth2, digitHeight2};
                set2DSprite3(0, texture, intRect3, intRect4, fptoui(self->alpha));
            }
        }
    }

    // int InitMenuOption(int, int, ...): the option menu set up: its config (menuOptionConfig), cursor, background.
    DC_FUNCTION(0x21e4d0, "InitMenuOption__FiiP1", void, InitMenuOption, (int helpOff, int textureBlock, int editMenuBuffer))
    {
        World &w = world();
        if (!editMenuBuffer)
            editMenuBuffer = w.readBuffer;
        int menuCalcBufAlignment = MenuCalcBufAlignment(editMenuBuffer);
        StartReadBG();
        if (LoadFileBGMenuData(0x29ead0 /* "option.pac" */, menuCalcBufAlignment) <= 0)
            return;
        optionMenu().helpOff = helpOff;
        optionMenu().textureBlock = textureBlock;
        if (!optionMenu().helpOff)
        {
            CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
            CGamePad_MenuModeOn(GamePad, 120);
        }
        optionMenu().loaded = 0;
        optionMenu().mode = 1;
        optionMenu().timer = 0;
        optionMenu().cursor = 10;
        int cursor = optionMenu().cursor % 10;
        int n = cursor * 7;
        optionMenu().cursorX = Float(n * 10 + 316);
        int cursor2 = (optionMenu().cursor - 10) / 10;
        optionMenu().cursorY = Float(cursor2 * 30 + 90);
        optionMenu().tableX = 136.0f;
        w.menuOptionConfig = CSaveData_GetConfigData(w.saveDataPtr);
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        Pointer<CMenuCursor> menuCursor = CSaveData_GetMenuCursor(w.saveDataPtr);
        optionMenu().menuCursorFlag = menuCursor->reset;
        Pointer<CSaveData> menuOptionConfig = w.menuOptionConfig;
        optionMenu().vibration = menuOptionConfig->vibration;
        optionMenu().messageSpeed = menuOptionConfig->messageSpeed;
        optionMenu().soundMode = menuOptionConfig->soundMode;
        optionMenu().clockOption = menuOptionConfig->clockOption;
        optionMenu().daySpeed = menuOptionConfig->daySpeed;
        optionMenu().minimapMode = dngStatus->minimapMode;
        optionMenu().damageNumbersB = menuOptionConfig->damageNumbersB;
        optionMenu().damageNumbersA = menuOptionConfig->damageNumbersA;
        optionMenu().targetLife = menuOptionConfig->targetLife;
        optionMenu().monsterNames = menuOptionConfig->monsterNames;
        optionMenu().depthOfField = menuOptionConfig->depthOfField;
        for (int i = 0; turn(i < 12); i++)
            g_OptionMenu->backup[i] = *Pointer<uint32_t>(i * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address);
    }

    // void ExitMenuOption(): the option menu left: its config kept, the sound's mode, the pad back.
    DC_FUNCTION(0x21e780, "ExitMenuOption__Fv", void, ExitMenuOption, ())
    {
        World &w = world();
        if (!optionMenu().helpOff)
        {
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
            CGamePad_SetAutoRepeat(GamePad, 20480, 30, 9);
            CGamePad_MenuModeOn(GamePad, 120);
        }
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        Pointer<CMenuCursor> menuCursor = CSaveData_GetMenuCursor(w.saveDataPtr);
        menuCursor->reset = optionMenu().menuCursorFlag;
        if (menuCursor->reset)
            CMenuCursor_InitPos(menuCursor);
        w.menuOptionConfig->vibration = optionMenu().vibration;
        w.menuOptionConfig->messageSpeed = optionMenu().messageSpeed;
        w.menuOptionConfig->soundMode = optionMenu().soundMode;
        int flag = 0;
        if (!w.menuOptionConfig->soundMode)
            flag = 1;
        CSound_SetStereoMode(CSnd, flag);
        w.menuOptionConfig->clockOption = optionMenu().clockOption;
        w.menuOptionConfig->daySpeed = optionMenu().daySpeed;
        dngStatus->minimapMode = optionMenu().minimapMode;
        w.menuOptionConfig->damageNumbersB = optionMenu().damageNumbersB;
        w.menuOptionConfig->damageNumbersA = optionMenu().damageNumbersA;
        w.menuOptionConfig->targetLife = optionMenu().targetLife;
        w.menuOptionConfig->monsterNames = optionMenu().monsterNames;
        w.menuOptionConfig->depthOfField = optionMenu().depthOfField;
    }

    // void ExitSaveSelect(): the save select left: the sound's mode, the pad back.
    DC_FUNCTION(0x21fd80, "ExitSaveSelect__Fv", void, ExitSaveSelect, ())
    {
        World &w = world();
        commonMenuMes2().fitToText = 0;
        commonMenuMes2().numberZero = 0;
        commonMenuMes2().numberSigned = 1;
        commonMenuMes2().anchorMode = -1;
        int mode = w.saveMenu.mode;
        if (mode == 2)
        {
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
        }
        else if (mode != 1 && !mode)
        {
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
            CGamePad_SetAutoRepeat(GamePad, 20480, 30, 9);
            CGamePad_MenuModeOn(GamePad, 120);
            if (w.saveMenu.newFile)
            {
                Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
                if (configData)
                {
                    if (configData->soundMode)
                        CSound_SetStereoMode(CSnd, 0);
                    else
                        CSound_SetStereoMode(CSnd, 1);
                }
            }
        }
        commonMenuMes2().cursorOnly = 0;
    }

    // void InitFishingExchange(...): the fishing exchange set up: its points, textures, background.
    DC_FUNCTION(0x1f1410, "InitFishingExchange__FP1Pii", void, InitFishingExchange, (int a0, Pointer<uint16_t> a1, int half10))
    {
        World &w = world();
        w.fishMenu.buffer = edMenuBuffer().base + (edMenuBuffer().used << 4);
        w.fishMenu.buffer = MenuCalcBufAlignment(w.fishMenu.buffer);
        w.fishMenu.textureBlock = *a1;
        w.fishMenu.half02 = a1[2];
        w.fishMenu.half10 = half10;
        StartReadBG();
        int n = (LoadFileBGMenuData(0x29d400 /* "fishmenu.pac" */, w.fishMenu.buffer) >> 4) << 4;
        w.fishMenu.buffer = w.fishMenu.buffer + n + 16;
        w.fishMenu.buffer = MenuCalcBufAlignment(w.fishMenu.buffer);
        w.fishMenu.loaded = 0;
        w.fishMenu.half12 = 1;
        w.fishMenu.half14 = 0;
        w.fishMenu.half18 = 0;
        w.fishMenu.half16 = 0;
        w.fishMenu.word20 = 0;
        Pointer<CSaveData> saveData = w.saveDataPtr;
        w.fishMenu.word08 = saveData->fishingPoints;
        if (w.fishMenu.word08 < 0)
        {
            CSaveData_SetFishingPoint(saveData, 0);
            w.fishMenu.word08 = w.saveDataPtr->fishingPoints;
        }
        if (w.fishMenu.word08 >= 10000)
            w.fishMenu.word08 = 9999;
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29d160 /* "stayframe" */, -1).address;
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
    }

    // int SaveMenuKeyCheckMc(): the save menu's card check.
    DC_FUNCTION(0x221260, "SaveMenuKeyCheckMc__Fv", int, SaveMenuKeyCheckMc, ())
    {
        World &w = world();
        printf(0x29eb80 /* "check end !!\n" */);
        int slot = mcAccess().slot;
        w.saveMenu.message = 0;
        if (!g_McAccess->cards[slot].present)
        {
            printf(0x29eb90 /* "not \n" */);
            w.saveMenu.message = 14;
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            return 0;
        }
        if (Member(MemoryCardInfo, cardType, uint32_t(AddressOf(g_McAccess, cards[slot].type).address)) != 2)
        {
            printf(0x29eba0 /* "type is not PS2\n" */);
            w.saveMenu.message = 14;
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            return 0;
        }
        int word1C = w.saveMenu.word1C;
        if ((word1C == 1 || w.saveMenu.mode == 2) && (!Member(MemoryCardInfo, gameDirFound, uint32_t(AddressOf(g_McAccess, cards[slot].gap00C[4]).address)) || !Member(MemoryCardInfo, formatted, uint32_t(AddressOf(g_McAccess, cards[slot].formatted).address))))
        {
            w.saveMenu.message = 12;
            w.saveMenu.step = 14;
            return 1;
        }
        if (word1C == 2 && !Member(MemoryCardInfo, gameDirFound, uint32_t(AddressOf(g_McAccess, cards[slot].gap00C[4]).address)) && Member(MemoryCardInfo, freeClusters, uint32_t(AddressOf(g_McAccess, cards[slot].gap00C[12]).address)) < 400 && Member(MemoryCardInfo, formatted, uint32_t(AddressOf(g_McAccess, cards[slot].formatted).address)))
        {
            w.saveMenu.message = 10;
            w.saveMenu.step = 14;
            return 1;
        }
        if (w.saveMenu.mode == 2)
            w.saveMenu.step = 23;
        else if (word1C == 1)
        {
            w.saveMenu.step = 6;
            CMemoryCardAccess_SetFuncNo(g_McAccess, 13);
        }
        else
        {
            CMemoryCardAccess_SetFuncNo(g_McAccess, 4);
            w.saveMenu.step = 7;
            Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
            w.saveMenu.slot = configData->cardSlot;
        }
        return 1;
    }

    // void CMemoryCardAccess::SetBuff(char *): the card's buffer filled from the save data (the config converted).
    DC_FUNCTION(0x213850, "SetBuff__17CMemoryCardAccessFPc", void, CMemoryCardAccess_SetBuff, (Pointer<CMemoryCardAccess> self, int size))
    {
        self->saveImage = Pointer<uint8_t>(((size >> 6) + 1) << 6);
        memcpy(self->saveImage, world().saveDataPtr, 0x131c0);
        CSaveData_ConvertConfig(self->saveImage, sys_config);
        int saveImage = int((self->saveImage + 78272).address);
        strcpy(saveImage, AddressOf(self, gap01C[0]));
        self->checksums = saveImage + 32;
        Pointer<uint8_t> saveImage2 = self->saveImage;
        int checksums = self->checksums;
        memset(checksums, 0, 1223);
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (uint32_t(i2) >= 0x131c0)
            {
                self->infoBuffer = Pointer<CSaveData>(((checksums >> 6) + 1) << 6);
                self->readBuffer = self->infoBuffer.as<uint8_t>();
                return;
            }
            loopTurned();
            i = int8_t(i + int8_t(*saveImage2));
            saveImage2++;
            int i3 = i2 & 63;
            if (i2 < 0 && i3)
                i3 -= 64;
            if (i3 == 63)
            {
                *Pointer<uint8_t>(checksums) = i;
                checksums++;
                i = 0;
            }
            i2++;
        }
    }

    // int CMemoryCardAccess::LoadSysConfig(): the system config read from the card into the save data.
    DC_FUNCTION(0x214330, "LoadSysConfig__17CMemoryCardAccessFv", int, CMemoryCardAccess_LoadSysConfig, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x30> frame;
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x28);
        Pointer<McSyncResult> mcSyncResult(frame + 0x2c);
        int port = self->port;
        switch (self->step)
        {
        case 0:
            if (sceMcOpen(port, 1, AddressOf(self, gap01C[32]), 1))
                return -1;
            self->step++;
            break;
        case 1:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 2 || (command == 2 && mcSyncResult->result < 0))
                    return -1;
                self->fd = mcSyncResult->result;
                self->totalBytes = 64;
                memset(sys_config, 0, self->totalBytes + 64);
                sysConfig().lastSave0 = 1;
                self->doneBytes = 0;
                if (sceMcRead(self->fd, sys_config.address, self->totalBytes))
                    return -1;
                self->step++;
            }
            break;
        case 2:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 5 || (command == 5 && mcSyncResult->result < 0))
                    return -1;
                self->doneBytes += mcSyncResult->result;
                if (self->doneBytes >= self->totalBytes)
                {
                    if (sceMcClose(self->fd))
                        return -1;
                    self->step++;
                }
            }
            break;
        case 3:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 3 || (command == 3 && mcSyncResult->result < 0))
                    return -1;
                if (CSaveData_InvertConfig(world().saveDataPtr, sys_config))
                {
                    for (int i = 0; turn(i < 12); i++)
                    {
                    }
                }
                return 1;
            }
            break;
        }
        return 0;
    }

    // int FishingExchangeKey(): the fishing exchange's keys: the list, the trade for an item or the Mardan sword.
    DC_FUNCTION(0x1f1880, "FishingExchangeKey__Fv", int, FishingExchangeKey, ())
    {
        World &w = world();
        int flag = 0;
        ReadBG();
        int alreadyGetMardanWeapon = AlreadyGetMardanWeapon();
        Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        int partySize = dngStatus->partySize;
        if (partySize <= 0)
            partySize = 1;
        int half14 = partySize + 25;
        int half18 = partySize + 22;
        if (alreadyGetMardanWeapon == 1)
        {
            half14++;
            half18++;
        }
        switch (w.fishMenu.half16)
        {
        case 0:
            FishMenuTextureLoad();
            w.fishMenu.word20++;
            if (w.fishMenu.loaded && w.fishMenu.word20 >= 33)
                w.fishMenu.half16 = 3;
            break;
        case 1:
            w.fishMenu.word20++;
            if (w.fishMenu.word20 >= 33)
                flag = 1;
            break;
        case 3:
        {
            int half142 = w.fishMenu.half14;
            int half182 = w.fishMenu.half18;
            if (CGamePad_Down(GamePad, 8202))
            {
                w.fishMenu.half18 += 5;
                w.fishMenu.half14 += 5;
            }
            if (CGamePad_Down(GamePad, 32773))
            {
                w.fishMenu.half18 -= 5;
                w.fishMenu.half14 -= 5;
                if (w.fishMenu.half14 < 0 || w.fishMenu.half18 < 0)
                {
                    w.fishMenu.half14 = 0;
                    w.fishMenu.half18 = 0;
                }
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                w.fishMenu.half14--;
                if (w.fishMenu.half14 < 0)
                    w.fishMenu.half14 = 0;
                int half183 = w.fishMenu.half18;
                if (w.fishMenu.half14 < half183)
                    w.fishMenu.half18 = half183 - 1;
                if (w.fishMenu.half18 < 0)
                {
                    w.fishMenu.half18 = 0;
                    w.fishMenu.half14 = 0;
                }
            }
            if (CGamePad_Down(GamePad, 16384))
            {
                w.fishMenu.half14++;
                if (half14 < w.fishMenu.half14)
                    w.fishMenu.half14 = half14;
                int half183 = w.fishMenu.half18;
                if (half183 < w.fishMenu.half14 - 4)
                {
                    w.fishMenu.half18 = half183 + 1;
                    if (half18 < w.fishMenu.half18)
                        w.fishMenu.half18 = half18 - 1;
                }
            }
            if (half14 < w.fishMenu.half14)
                w.fishMenu.half14 = half14;
            if (half18 < w.fishMenu.half18)
                w.fishMenu.half18 = half18 - 1;
            if (half142 != w.fishMenu.half14)
                ComMenuSePlay(0);
            Pointer<FishExchangeItem> exchangeItemList = GetExchangeItemList(w.fishMenu.half14);
            if (alreadyGetMardanWeapon == 1 && w.fishMenu.half14 == half14)
                exchangeItemList = GetExchangeItemList(32);
            if (exchangeItemList)
            {
                Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(exchangeItemList->item);
                if (commonItemInfo)
                {
                    int mesId = commonItemInfo->message + 500;
                    if (commonMenuMes2().mesId != mesId)
                        ClsMes_MakeMesWin(CommonMenuMes2, mesId);
                }
            }
            if (CGamePad_Down(GamePad, 64))
            {
                Pointer<CDngStatusData> dngStatus2 = CSaveData_GetDngStatus(w.saveDataPtr);
                int flag2 = 0;
                int whatIsKindofItem = WhatIsKindofItem(exchangeItemList->item);
                int i = 0;
                switch (whatIsKindofItem)
                {
                case 0:
                {
                    for (int slotCount = 0; turn(slotCount < 3); slotCount++)
                        i += dngStatus2->slotCounts[slotCount];
                    int item = 0;
                    int packSize;
                    for (;;)
                    {
                        packSize = dngStatus2->packSize;
                        if (item >= packSize)
                            break;
                        loopTurned();
                        if (dngStatus2->items[item] >= 132)
                            i++;
                        item++;
                    }
                    if (i >= packSize)
                        flag2 = 1;
                    break;
                }
                case 1:
                {
                    int whoIsWeaponEquip = WhoIsWeaponEquip(exchangeItemList->item);
                    int i2 = 0;
                    for (int weapon = 0; turn(weapon < 10); weapon++)
                    {
                        if (dngStatus2->charaWeapons[whoIsWeaponEquip].weapons[weapon].weaponId >= 257)
                            i2++;
                    }
                    if (i2 >= 10)
                        flag2 = 1;
                    break;
                }
                case 2:
                {
                    int i2 = 0;
                    while (turn(i < 40))
                    {
                        if (dngStatus2->attachStock[i].itemId >= 81)
                            i2++;
                        i++;
                    }
                    if (i2 >= 40)
                        flag2 = 1;
                    break;
                }
                }
                if (w.fishMenu.word08 < exchangeItemList->points)
                {
                    w.fishMenu.half16 = 5;
                    w.fishMenu.half06 = 14;
                    ComMenuSePlay(2);
                }
                else if (flag2)
                {
                    w.fishMenu.half06 = whatIsKindofItem;
                    w.fishMenu.half16 = 5;
                    ComMenuSePlay(2);
                }
                else
                {
                    w.fishMenu.half12 = 1;
                    int half12 = w.fishMenu.half12;
                    w.fishMenu.word0C = half12 * 36 + 258;
                    w.fishMenu.half16 = 4;
                    ComMenuSePlay(1);
                }
            }
            else if (CGamePad_Down(GamePad, 32))
            {
                w.fishMenu.half16 = 1;
                w.fishMenu.word20 = 0;
                ComMenuSePlay(2);
            }
            int half183 = w.fishMenu.half18;
            if (half182 != half183)
            {
                Pointer<FishExchangeItem> exchangeItemList2 = GetExchangeItemList(half183);
                for (int i = 0; turn(i < 5); i++)
                {
                    if (alreadyGetMardanWeapon == 1)
                    {
                        int half143 = w.fishMenu.half14;
                        if (half143 == w.fishMenu.half18 + i && half143 == half14)
                            exchangeItemList2 = GetExchangeItemList(32);
                    }
                    if (!exchangeItemList2)
                        printf(0x29d450 /* "getinfo is NULL\n" */);
                    else
                    {
                        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(exchangeItemList2->item);
                        if (commonItemInfo)
                        {
                            AtoraNameMes->textVars[i] = commonItemInfo->message + 100;
                            exchangeItemList2++;
                        }
                    }
                }
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(AtoraNameMes, 200);
            }
            break;
        }
        case 4:
        {
            if (CGamePad_Down(GamePad, 20480))
            {
                if (w.fishMenu.half12)
                    w.fishMenu.half12 = 0;
                else
                    w.fishMenu.half12 = 1;
                ComMenuSePlay(0);
            }
            if (CGamePad_Down(GamePad, 64))
            {
                int flag2 = 1;
                Pointer<FishExchangeItem> exchangeItemList = GetExchangeItemList(w.fishMenu.half14);
                if (alreadyGetMardanWeapon == 1 && w.fishMenu.half14 == half14)
                    exchangeItemList = GetExchangeItemList(32);
                if (!exchangeItemList)
                {
                    ComMenuSePlay(2);
                    break;
                }
                int points = exchangeItemList->points;
                if (w.fishMenu.word08 < points)
                    flag2 = 0;
                if (w.fishMenu.half12)
                    ComMenuSePlay(2);
                else if (!flag2)
                    ComMenuSePlay(2);
                else
                {
                    ComMenuSePlay(154);
                    Pointer<CDngStatusData> dngStatus2 = CSaveData_GetDngStatus(w.saveDataPtr);
                    CDngStatusData_GetItem(dngStatus2, exchangeItemList->item, 0);
                    w.fishMenu.word08 -= points;
                    if (exchangeItemList->item == 278)
                    {
                        SetAlreadyGetMardanWeapon(1);
                        ClearFishMardanGarayanNum();
                        w.fishMenu.half18--;
                        w.fishMenu.half14--;
                    }
                    if (w.fishMenu.word08 < 0)
                        w.fishMenu.word08 = 0;
                }
                int half = w.fishMenu.half14 - w.fishMenu.half18;
                w.fishMenu.word0C = half * 34 + 126;
                w.fishMenu.half16 = 3;
            }
            else if (CGamePad_Down(GamePad, 32))
            {
                ComMenuSePlay(2);
                w.fishMenu.half16 = 3;
            }
            Pointer<FishExchangeItem> exchangeItemList = GetExchangeItemList(w.fishMenu.half14);
            if (alreadyGetMardanWeapon == 1 && w.fishMenu.half14 == half14)
                exchangeItemList = GetExchangeItemList(32);
            if (exchangeItemList)
            {
                Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(exchangeItemList->item);
                if (commonItemInfo)
                {
                    int message = commonItemInfo->message;
                    if (commonMenuMes1().mesId != 202 || commonMenuMes1().textVars[0] != message + 100 || commonMenuMes1().numbers[0] != exchangeItemList->points)
                    {
                        commonMenuMes1().mesId = -1;
                        commonMenuMes1().textVars[0] = message + 100;
                        commonMenuMes1().numbers[0] = exchangeItemList->points;
                        ClsMes_MakeMesWin(CommonMenuMes1, 202);
                    }
                }
            }
            break;
        }
        case 5:
        {
            if (CGamePad_Down(GamePad, 96))
            {
                w.fishMenu.half16 = 3;
                ComMenuSePlay(2);
            }
            int mesId = w.fishMenu.half06 + 203;
            if (commonMenuMes1().mesId != mesId)
                ClsMes_MakeMesWin(CommonMenuMes1, mesId);
            break;
        }
        }
        w.cursorVibeCnt++;
        if (w.cursorVibeCnt < 0x66ff300)
            return flag;
        w.cursorVibeCnt = 0;
        return flag;
    }

    // int CMemoryCardAccess::LoadFromMc(int): a save read from the card into the save data (its version checked).
    DC_FUNCTION(0x216240, "LoadFromMc__17CMemoryCardAccessFi", int, CMemoryCardAccess_LoadFromMc, (Pointer<CMemoryCardAccess> self, int cardSlot))
    {
        Frame<0x120> frame;
        Pointer<uint8_t> bytes2(frame + 0x50);
        Pointer<uint8_t> value(frame + 0xd0);
        Pointer<uint8_t> value2(frame + 0xf0);
        Pointer<McSyncResult> mcSyncResult(frame + 0x118);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x11c);
        World &w = world();
        switch (self->step)
        {
        case 0:
            strcpy(bytes2, AddressOf(self, gap01C[64]));
            strcat(bytes2, 0x29e6a8 /* "%d" */);
            sprintf(bytes2, bytes2, cardSlot);
            if (sceMcOpen(self->port, 1, bytes2, 1))
                return -1;
            self->step++;
            break;
        case 1:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 2 || (command == 2 && mcSyncResult->result < 0))
                    return -1;
                self->fd = mcSyncResult->result;
                self->totalBytes = 0x136a7;
                memset(self->readBuffer, 0, self->totalBytes + 64);
                self->doneBytes = 0;
                if (sceMcRead(self->fd, self->readBuffer.address, self->totalBytes))
                    return -1;
                self->step++;
            }
            break;
        case 2:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 5 || (command == 5 && mcSyncResult->result < 0))
                    return -1;
                self->doneBytes += mcSyncResult->result;
                if (self->doneBytes >= self->totalBytes)
                {
                    if (sceMcClose(self->fd))
                        return -1;
                    self->step++;
                }
            }
            break;
        case 3:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 3 || (command == 3 && mcSyncResult->result < 0))
                    return -1;
                int flag = 1;
                int readBuffer = int((self->readBuffer + 78272).address);
                strcpy(value, CMemoryCardAccess_GetVersion(self));
                memcpy(value2, readBuffer, 32);
                if (int8_t(*value2) != int8_t(*value))
                {
                    flag = 0;
                    printf(0x29e848 /* "not load\n" */);
                }
                else if (!strcmp(value, value2))
                {
                    Pointer<uint8_t> bytes(readBuffer + 32);
                    Pointer<uint8_t> readBuffer2 = self->readBuffer;
                    int i = 0;
                    for (int i2 = 0; turn(uint32_t(i2) < 0x131c0); i2++)
                    {
                        i = int8_t(i + int8_t(*readBuffer2));
                        readBuffer2++;
                        int i3 = i2 & 63;
                        if (i2 < 0 && i3)
                            i3 -= 64;
                        if (i3 == 63)
                        {
                            if (int8_t(i) != int8_t(*bytes))
                            {
                                printf(0x29e830 /* "save data break!!!\n" */, i, i2);
                                flag = 0;
                                break;
                            }
                            bytes++;
                            i = 0;
                        }
                    }
                }
                if (!flag)
                    return -1;
                memcpy(w.saveDataPtr, self->readBuffer, 0x131c0);
                CSaveData_GetConfigData(w.saveDataPtr)->cardSlot = cardSlot;
                return 1;
            }
            break;
        }
        return 0;
    }

    // void InitSaveFileInfoTbl(): the save files' table cleared.
    DC_FUNCTION(0x2134c0, "InitSaveFileInfoTbl__Fv", void, InitSaveFileInfoTbl, ())
    {
        for (int i = 0; turn(i < 99); i++)
        {
            memset(SaveFileInfo + i * 64, 0, 64);
            SaveFileInfo[i * 64 + 32] = 0;
        }
    }

    // int SaveEnableCheck(): whether a save can be made (a card, room on it).
    DC_FUNCTION(0x223ac0, "SaveEnableCheck__Fv", int, SaveEnableCheck, ())
    {
        if (CMemoryCardAccess_InitForMC(g_McAccess))
            return 0;
        int flag = 0;
        int n = 0;
        for (int slot = 0; turn(slot < 2); slot++)
        {
            mcAccess().slot = slot;
            CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            int step;
            do
            {
                step = CMemoryCardAccess_Step(g_McAccess);
            } while (turn(!step));
            if (step >= 0)
            {
                int slot2 = mcAccess().slot;
                if (McCheckMCPs2(AddressOf(g_McAccess, cards[slot2])))
                {
                    flag = 1;
                    if (!Member(MemoryCardInfo, formatted, uint32_t(AddressOf(g_McAccess, cards[slot2].formatted).address)))
                        return 1;
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 2);
                    int step2;
                    do
                    {
                        step2 = CMemoryCardAccess_Step(g_McAccess);
                    } while (turn(!step2));
                    if (step2 >= 0)
                    {
                        if (Member(MemoryCardInfo, gameDirFound, uint32_t(AddressOf(g_McAccess, cards[slot2].gap00C[4]).address)))
                            return 1;
                        int freeClusters = Member(MemoryCardInfo, freeClusters, uint32_t(AddressOf(g_McAccess, cards[slot2].gap00C[12]).address));
                        if (n < freeClusters)
                            n = freeClusters;
                    }
                }
            }
        }
        if (!flag)
            return 0;
        if (n < 400)
            return -1;
        return 1;
    }

    // GetExchangeItemList(int): a leaf (no calls).
    DC_FUNCTION(0x1f1250, "GetExchangeItemList__Fi", Pointer<FishExchangeItem>, GetExchangeItemList, (int half))
    {
        return (exitemlst + half * 4).as<FishExchangeItem>();
    }

    // FishingExchangeDraw(): it calls setbilinear, FrameImageDraw, FishImageIconDraw, FishExchangeItemDraw.
    DC_FUNCTION(0x1f2c10, "FishingExchangeDraw__Fv", void, FishingExchangeDraw, ())
    {
        World &w = world();
        setbilinear(0);
        int n = 64;
        int n2 = 128;
        int half16 = w.fishMenu.half16;
        if (half16 != 1)
        {
            if (!half16)
            {
                int word20 = w.fishMenu.word20;
                n = 128 - (word20 << 1);
                n2 = word20 << 2;
            }
        }
        else
        {
            int word20 = w.fishMenu.word20;
            n = (word20 << 1) + 64;
            n2 = 128 - (word20 << 2);
        }
        if (n >= 129)
            n = 128;
        if (n < 64)
            n = 64;
        if (n2 >= 129)
            n2 = 128;
        if (n2 < 0)
            n2 = 0;
        FrameImageDraw(n, 128);
        if (!w.fishMenu.loaded)
            return;
        FishImageIconDraw(80, 50, 240, n2);
        FishExchangeItemDraw(156, 106, n2);
        setbilinear(1);
    }

    // FishingExchangeLoop(): it calls FishingExchangeKey, FishingExchangeDraw, ExitFishingExchange.
    DC_FUNCTION(0x1f2db0, "FishingExchangeLoop__Fv", int, FishingExchangeLoop, ())
    {
        int fishingExchangeKey = FishingExchangeKey();
        FishingExchangeDraw();
        if (!fishingExchangeKey)
            return 0;
        ExitFishingExchange();
        return 1;
    }

    // GetFishMsgNo(int): a leaf (no calls).
    DC_FUNCTION(0x1f2e10, "GetFishMsgNo__Fi", int, GetFishMsgNo, (int fish))
    {
        if (fish >= 0 && fish < 18)
            return int8_t(FishMsg[fish]) + 30;
        return 0;
    }

    // InitFishRecordView(P *, int, int): it calls MenuCalcBufAlignment, StartReadBG, LoadFileBGMenuData,
    // CTextureManager::GetTexture, CGamePad::SetAutoRepeat, CGamePad::MenuModeOn.
    DC_FUNCTION(0x1f2e80, "InitFishRecordView__FP1Pii", void, InitFishRecordView, (int a0, Pointer<int> a1, int argument))
    {
        World &w = world();
        int n = a0;
        if (!a0)
            n = edMenuBuffer().base + (edMenuBuffer().used << 4);
        int menuCalcBufAlignment = MenuCalcBufAlignment(n);
        w.fishRecord.textureBlock = *a1;
        w.fishRecord.word20 = a1[1];
        w.fishRecord.argument = argument;
        StartReadBG();
        LoadFileBGMenuData(0x29d468 /* "fishrec.pak" */, menuCalcBufAlignment);
        w.fishRecord.texturesEntered = 0;
        w.fishRecord.column = 0;
        w.fishRecord.row = 0;
        w.fishRecord.frames = 0;
        w.fishRecord.state = 0;
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29d160 /* "stayframe" */, -1).address;
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
    }

    // DrawMenuNothing(int, int, int, int, char *, int, int): it calls CTextureManager::GetTexture, DrawMenu2DSprite.
    DC_FUNCTION(0x20c070, "DrawMenuNothing__FiiiiPcii", void, DrawMenuNothing, (int x, int y, int a2, int a3, Pointer<char> name, int a5, int alpha))
    {
        Frame<0x1e0> frame;
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<IntRect> intRect2(frame + 0x160);
        Pointer<IntRect> intRect3(frame + 0x170);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        int w = a2 - 36;
        int h = a3 - 36;
        int x2 = 0;
        int y2 = 0;
        if (!a5)
        {
            x2 = 212;
            y2 = 345;
        }
        DrawMenu2DSprite(texture, Rect(x, y, 18, 18), Rect(x2, y2, 18, 18), alpha);
        DrawMenu2DSprite(texture, Rect(x + 18, y, w, 18), Rect(x2 + 16, y2, 4, 18), alpha);
        *intRect = {x2 + 18, y2, 18, 18};
        uint32_t x3 = x + 18 + w;
        DrawMenu2DSprite(texture, Rect(x3, y, 18, 18), intRect, alpha);
        DrawMenu2DSprite(texture, Rect(x, y + 18, 18, h), Rect(x2, y2 + 14, 18, 4), alpha);
        DrawMenu2DSprite(texture, Rect(x3, y + 18, 18, h), Rect(x2 + 18, y2 + 14, 18, 4), alpha);
        *intRect3 = {x2, y2 + 18, 18, 18};
        intRect2->x = x;
        int y3 = y + 18 + h;
        intRect2->y = y3;
        intRect2->w = 18;
        intRect2->h = 18;
        DrawMenu2DSprite(texture, intRect2, intRect3, alpha);
        DrawMenu2DSprite(texture, Rect(x + 18, y3, w, 18), Rect(x2 + 16, y2 + 18, 4, 18), alpha);
        DrawMenu2DSprite(texture, Rect(x3, y3, 18, 18), Rect(x2 + 18, y2 + 18, 18, 18), alpha);
        DrawMenu2DSprite(texture, Rect(x - 51 + (w >> 1), y - 1 + (h >> 1), 134, 34), Rect(250, 466, 134, 34), alpha);
    }

    // GetEditMenuMax(): it calls GetGameFlagForManualMenu.
    DC_FUNCTION(0x2102e0, "GetEditMenuMax__Fv", int, GetEditMenuMax, ())
    {
        if (!GetGameFlagForManualMenu())
            return 5;
        return 6;
    }

    // DrawMenuIcon(int): it calls GetMenuIconInfo, fptosi, DrawMainMenuIcon.
    DC_FUNCTION(0x210320, "DrawMenuIcon__Fi", void, DrawMenuIcon, (int place))
    {
        Pointer<MenuIconInfo> menuIconInfo = GetMenuIconInfo(int8_t(EditMenuIconID[place]));
        int x = fptosi(g_MenuIconPos->places[place].x - 6.0f);
        int y = fptosi(g_MenuIconPos->places[place].y - 4.0f);
        DrawMainMenuIcon(x, y, menuIconInfo->selectedIcon, 1, 128, 128);
    }

    // GetOpenAttribute(char *): it calls strcmp, printf.
    DC_FUNCTION(0x213540, "GetOpenAttribute__FPc", int, GetOpenAttribute, (Pointer<char> a0))
    {
        for (int i = 0; turn(i < 99); i++)
        {
            if (!strcmp(a0, SaveFileInfo + (i * 64 + 32)))
            {
                printf(0x29e4b0 /* "same file existed!!!!!!\n" */);
                return 1;
            }
        }
        return 0;
    }

    // CMemoryCardAccess::InitForMC(): it calls sceMcInit, CMemoryCardAccess::Initialize, InitSaveFileInfoTbl, printf.
    DC_FUNCTION(0x213750, "InitForMC__17CMemoryCardAccessFv", int, CMemoryCardAccess_InitForMC, (Pointer<CMemoryCardAccess> self))
    {
        int sceMcInit2 = sceMcInit();
        CMemoryCardAccess_Initialize(self);
        InitSaveFileInfoTbl();
        switch (sceMcInit2)
        {
        case -121:
            printf(0x29e5c0 /* "mcman.irx is old file \n" */);
            return 1;
        case -120:
            printf(0x29e5a0 /* "mcserv.irx is old file\n" */);
            return 1;
        case -101:
            printf(0x29e580 /* "Initialized Failed!!\n" */);
            return 1;
        }
        if (sceMcInit2)
            return 0;
        printf(0x29e550 /* "Memory Card Initialized Successed!!\n\n\n\n" */);
        return 0;
    }

    // CMemoryCardAccess::SetIconData(MC_ICON_DATA *): it calls memcpy.
    DC_FUNCTION(0x213990, "SetIconData__17CMemoryCardAccessFP12MC_ICON_DATA", int, CMemoryCardAccess_SetIconData, (Pointer<CMemoryCardAccess> self, int a1))
    {
        memcpy(AddressOf(self, files[0]), a1, 12);
        memcpy(AddressOf(self, files[1]), a1 + 12, 12);
        return memcpy(AddressOf(self, files[2]), a1 + 24, 12);
    }

    // CMemoryCardAccess::SaveSysConfig(): it calls sceMcOpen, sceMcSync, printf, sceMcWrite, sceMcFlush, sceMcClose.
    DC_FUNCTION(0x2145d0, "SaveSysConfig__17CMemoryCardAccessFv", int, CMemoryCardAccess_SaveSysConfig, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x40> frame;
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x38);
        Pointer<McSyncResult> mcSyncResult(frame + 0x3c);
        int port = self->port;
        switch (self->step)
        {
        case 0:
            if (sceMcOpen(port, 1, AddressOf(self, gap01C[32]), 2))
                return -1;
            self->step++;
            break;
        case 1:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 2 || (command == 2 && mcSyncResult->result < 0))
                    return -1;
                self->fd = mcSyncResult->result;
                self->fd = mcSyncResult->result;
                self->doneBytes = 0;
                self->totalBytes = 64;
                for (int i = 0; turn(i < 18); i++)
                    printf(0x29e650 /* "config%d = %d\n" */, i, sys_config->gap000[i]);
                if (sceMcWrite(self->fd, sys_config.address, self->totalBytes))
                    return -1;
                self->step++;
            }
            break;
        case 2:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 6 || (command == 6 && mcSyncResult->result < 0))
                    return -1;
                self->doneBytes += mcSyncResult->result;
                if (self->doneBytes >= self->totalBytes)
                {
                    if (sceMcFlush(self->fd))
                        return -1;
                    self->step++;
                }
            }
            break;
        case 3:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 10 || (command == 10 && mcSyncResult->result < 0))
                    return -1;
                if (sceMcClose(self->fd))
                    return -1;
                self->step++;
            }
            break;
        case 4:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command == 3 && (command != 3 || mcSyncResult->result >= 0))
                    return 1;
                return -1;
            }
            break;
        }
        return 0;
    }

    // CMemoryCardAccess::GetAllSaveFileInfo(): it calls sceMcSync, memset, CMemoryCardAccess::GetSaveFileInfoFromMc.
    DC_FUNCTION(0x215a30, "GetAllSaveFileInfo__17CMemoryCardAccessFv", int, CMemoryCardAccess_GetAllSaveFileInfo, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x40> frame;
        Pointer<uint8_t> bytes(frame + 0x3c);
        if (!self->step)
        {
            if (!sceMcSync(1, 0, bytes))
                return 0;
            self->step++;
            memset(self.address + 1308, 0, 672);
        }
        int errorFileNo = self->step - 1 >> 2;
        int saveFileInfoFromMc = CMemoryCardAccess_GetSaveFileInfoFromMc(self, errorFileNo);
        if (saveFileInfoFromMc == 1 && errorFileNo + 1 >= 12)
            return 1;
        if (saveFileInfoFromMc < 0)
            return -1;
        return 0;
    }

    // CMemoryCardAccess::CheckFileNo(int): it calls strcpy, strcat, sprintf, GetOpenAttribute.
    DC_FUNCTION(0x215b10, "CheckFileNo__17CMemoryCardAccessFi", int, CMemoryCardAccess_CheckFileNo, (Pointer<CMemoryCardAccess> self, int slot))
    {
        Frame<0x40> frame;
        Pointer<char> openAttribute(frame + 0x20);
        if (slot < 0)
            return 0;
        strcpy(openAttribute, AddressOf(self, gap01C[64]));
        strcat(openAttribute, 0x29e6a8 /* "%d" */);
        sprintf(openAttribute, openAttribute, slot);
        return GetOpenAttribute(openAttribute);
    }

    // CMemoryCardAccess::SaveToMc(int): it calls strcpy, strcat, sprintf, GetOpenAttribute, sceMcOpen, printf,
    // sceMcSync, sceMcWrite and others.
    DC_FUNCTION(0x215b90, "SaveToMc__17CMemoryCardAccessFi", int, CMemoryCardAccess_SaveToMc, (Pointer<CMemoryCardAccess> self, int lastSave0))
    {
        Frame<0xb0> frame;
        Pointer<char> openAttribute2(frame + 0x40);
        Pointer<uint8_t> bytes(frame + 0x60);
        Pointer<McSyncResult> mcSyncResult(frame + 0xa8);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0xac);
        strcpy(openAttribute2, AddressOf(self, gap01C[64]));
        strcat(openAttribute2, 0x29e6a8 /* "%d" */);
        sprintf(openAttribute2, openAttribute2, lastSave0);
        int step = self->step;
        if (uint32_t(step) < 11)
        {
            jumpTable();
            switch (step)
            {
            case 0:
            {
                sysConfig().lastSave0 = lastSave0;
                sysConfig().lastSave1 = lastSave0;
                sysConfig().lastSave2 = lastSave0;
                int openAttribute = GetOpenAttribute(openAttribute2);
                int n = 2;
                if (!openAttribute)
                    n = 514;
                mcSyncCommand->command = sceMcOpen(self->port, 1, openAttribute2, n);
                int command = mcSyncCommand->command;
                if (command)
                {
                    printf(0x29e7d8 /* "cmd = %d\n" */, command);
                    return -1;
                }
                self->step++;
                break;
            }
            case 1:
                if (sceMcSync(1, mcSyncCommand, mcSyncResult))
                {
                    if (mcSyncCommand->command != 2)
                        printf(0x29e7e8 /* "fd = %d\n" */, mcSyncResult->result);
                    else
                    {
                        int result = mcSyncResult->result;
                        if (result < 0)
                            return -1;
                        self->fd = result;
                        self->doneBytes = 0;
                        self->totalBytes = 0x136a7;
                        if (sceMcWrite(self->fd, self->saveImage.address, self->totalBytes))
                            return -1;
                        self->step++;
                    }
                }
                break;
            case 2:
                if (sceMcSync(1, mcSyncCommand, mcSyncResult))
                {
                    int command = mcSyncCommand->command;
                    if (command != 6 || (command == 6 && mcSyncResult->result < 0))
                        return -1;
                    self->doneBytes += mcSyncResult->result;
                    if (self->doneBytes >= self->totalBytes)
                    {
                        if (sceMcFlush(self->fd))
                            return -1;
                        self->step++;
                    }
                }
                break;
            case 3:
                if (sceMcSync(1, mcSyncCommand, mcSyncResult))
                {
                    int command = mcSyncCommand->command;
                    if (command != 10 || (command == 10 && mcSyncResult->result < 0))
                        return -1;
                    if (sceMcClose(self->fd))
                        return -1;
                    self->step++;
                }
                break;
            case 4:
                if (sceMcSync(1, mcSyncCommand, mcSyncResult))
                {
                    int command = mcSyncCommand->command;
                    if (command != 3 || (command == 3 && mcSyncResult->result < 0))
                        return -1;
                    strcpy(bytes, AddressOf(self, gap01C[64]));
                    strcat(bytes, 0x29e648);
                    if (sceMcGetDir(self->port, 1, bytes, 0, 15, SaveFileInfo))
                        return -1;
                    self->step++;
                }
                break;
            case 5:
                if (sceMcSync(1, mcSyncCommand, mcSyncResult))
                {
                    int command = mcSyncCommand->command;
                    if (command != 13 || (command == 13 && mcSyncResult->result < 0))
                        return -1;
                    *AddressOf(self, gap4D8[self->port * 36 + 12]).as<uint32_t>() = 1;
                    self->step++;
                }
                break;
            case 6:
                mcSyncCommand->command = sceMcOpen(self->port, 1, AddressOf(self, gap01C[32]), 2);
                if (mcSyncCommand->command)
                    return -1;
                self->step++;
                break;
            case 7:
                if (sceMcSync(1, mcSyncCommand, mcSyncResult))
                {
                    if (mcSyncCommand->command != 2)
                        return -1;
                    int result = mcSyncResult->result;
                    if (result < 0)
                        return -1;
                    self->fd = result;
                    self->doneBytes = 0;
                    self->totalBytes = 64;
                    for (int i = 0; turn(i < 12); i++)
                    {
                    }
                    if (sceMcWrite(self->fd, sys_config.address, self->totalBytes))
                        return -1;
                    self->step++;
                }
                break;
            case 8:
                if (sceMcSync(1, mcSyncCommand, mcSyncResult))
                {
                    int command = mcSyncCommand->command;
                    if (command != 6 || (command == 6 && mcSyncResult->result < 0))
                        return -1;
                    self->doneBytes += mcSyncResult->result;
                    if (self->doneBytes >= self->totalBytes)
                    {
                        if (sceMcFlush(self->fd))
                            return -1;
                        self->step++;
                    }
                }
                break;
            case 9:
                if (sceMcSync(1, mcSyncCommand, mcSyncResult))
                {
                    int command = mcSyncCommand->command;
                    if (command != 10 || (command == 10 && mcSyncResult->result < 0))
                        return -1;
                    if (sceMcClose(self->fd))
                        return -1;
                    self->step++;
                }
                break;
            default:
                if (sceMcSync(1, mcSyncCommand, mcSyncResult))
                {
                    int command = mcSyncCommand->command;
                    if (command == 3 && (command != 3 || mcSyncResult->result >= 0))
                        return 1;
                    return -1;
                }
                break;
            }
        }
        return 0;
    }

    // CMemoryCardAccess::FormatForMc(): it calls sceMcFormat, sceMcSync, printf, sceMcGetInfo.
    DC_FUNCTION(0x216650, "FormatForMc__17CMemoryCardAccessFv", int, CMemoryCardAccess_FormatForMc, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x50> frame;
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x48);
        Pointer<McSyncResult> mcSyncResult(frame + 0x4c);
        int flag = 0;
        int port = self->port;
        switch (self->step)
        {
        case 0:
            if (sceMcFormat(port, 1))
                return -1;
            self->step++;
            break;
        case 1:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult) && mcSyncCommand->command == 16)
            {
                if (mcSyncResult->result < 0)
                {
                    printf(0x29e858 /* "format failed\n" */);
                    return -1;
                }
                printf(0x29e870 /* "format finished\n" */);
                self->step++;
            }
            break;
        case 2:
            if (sceMcGetInfo(port, 1, self.address + port * 36 + 1240, AddressOf(self, gap4D8[port * 36 + 20]), AddressOf(self, gap4D8[port * 36 + 4])))
                return -1;
            self->step++;
            break;
        case 3:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                if (mcSyncCommand->command != 1)
                    return -1;
                *Pointer<uint32_t>(self.address + port * 36 + 1236) = 1;
                if (mcSyncResult->result < -9)
                    *Pointer<uint32_t>(self.address + port * 36 + 1236) = 0;
                *AddressOf(self, gap4D8[port * 36 + 28]).as<uint32_t>() = mcSyncResult->result;
                flag = 1;
            }
            break;
        }
        return flag;
    }

    // AtraBoardMaxNum(int): it calls GetEditAtraPartsData.
    DC_FUNCTION(0x218780, "AtraBoardMaxNum__Fi", int, AtraBoardMaxNum, (int village))
    {
        if (village < 0 || village >= 6)
            return 0;
        Pointer<int> editAtraPartsData(GetEditAtraPartsData(village, 0));
        if (!editAtraPartsData)
            return 0;
        int i;
        for (i = 0; turn(i < 40 && *editAtraPartsData > 0); i++)
            editAtraPartsData += 47;
        return i;
    }

    // AtoraTipStatusSearch(EDITPARTS_INFO *, int): a leaf (no calls).
    DC_FUNCTION(0x218810, "AtoraTipStatusSearch__FP14EDITPARTS_INFOi", int, AtoraTipStatusSearch, (Pointer<EditPartsInfo> editPartsInfo2, int piece))
    {
        if (!editPartsInfo2)
            return 0;
        if (AddressOf(editPartsInfo2, requests[piece * 8 + 8]).as<EditPartPiece>()->tipId < 0)
            return -1;
        int word04 = Member(EditPartPiece, word04, int(AddressOf(editPartsInfo2, requests[piece * 8 + 9]).address));
        if (word04 < 0 || Member(EditPartPiece, got, int(AddressOf(editPartsInfo2, requests[piece * 8 + 10]).address)))
            return 0;
        int i;
        if (word04 < 3 && piece >= 3)
            i = 2;
        else
            i = 1;
        if (!Member(EditPartPiece, got, int(AddressOf(editPartsInfo2, requests[word04 * 8 + 10]).address)))
            i += 10;
        int word042 = Member(EditPartPiece, word04, int(AddressOf(editPartsInfo2, requests[word04 * 8 + 9]).address));
        if (word042 < 0)
            return i;
        if (!Member(EditPartPiece, got, int(AddressOf(editPartsInfo2, requests[word042 * 8 + 10]).address)))
            return i + 10;
        return i;
    }

    // AtoraBoardEnableMovePos(int, int *): it calls SearchAtoraInfo.
    DC_FUNCTION(0x218b60, "AtoraBoardEnableMovePos__FiPi", void, AtoraBoardEnableMovePos, (int atla, Pointer<int> out))
    {
        int atoraInfo = SearchAtoraInfo(atla);
        if (!atoraInfo)
        {
            for (int i = 0; turn(i < 6); i++)
                out[i] = 0;
            return;
        }
        for (int i = 0; turn(i < 6); i++)
        {
            out[i] = 1;
            if (Pointer<EditPartPiece>(i * 32 + atoraInfo + 36)->tipId < 0)
                out[i] = 0;
            else
            {
                int word04 = Member(EditPartPiece, word04, uint32_t(i * 32 + atoraInfo + 40));
                if (word04 < 0)
                    out[i] = 1;
                else
                {
                    int word042 = Member(EditPartPiece, word04, uint32_t(word04 * 32 + atoraInfo + 40));
                    if (word042 < 0)
                        out[i] = 1;
                    else if (Member(EditPartPiece, got, uint32_t(word042 * 32 + atoraInfo + 44)))
                        out[i] = 1;
                    else
                        out[i] = 0;
                }
            }
        }
    }

    // AtoraBoardGoToPos(int *, int, int): a leaf (no calls).
    DC_FUNCTION(0x218c70, "AtoraBoardGoToPos__FPiii", int, AtoraBoardGoToPos, (Pointer<int> a0, int a1, int a2))
    {
        while (turn(a2 < a1))
        {
            if (a0[a1])
                return a1;
            a1--;
        }
        return a1;
    }

    // AtoraTipOnlyMsgNoGet(int, int): it calls GetEditAtraChipData.
    DC_FUNCTION(0x218fa0, "AtoraTipOnlyMsgNoGet__Fii", int, AtoraTipOnlyMsgNoGet, (int village, int chip))
    {
        Pointer<int> editAtraChipData = GetEditAtraChipData(village, chip);
        if (!editAtraChipData)
            return -1;
        int n = editAtraChipData[1] + 40;
        if (chip >= 40)
            return n + 40;
        return n;
    }

    // MenuSaveKey(): it calls SaveMenuTextureEnter, CMemoryCardAccess::GetFuncNo, CMemoryCardAccess::Step,
    // CMemoryCardAccess::SetFuncNo, CMemoryCardAccess::DmySync, EditLoad, ComMenuSePlay, GetSaveMenuMsgNo and others.
    DC_FUNCTION(0x21fed0, "MenuSaveKey__Fv", int, MenuSaveKey, ())
    {
        World &w = world();
        if (!w.saveMenu.on)
            w.saveMenu.on = SaveMenuTextureEnter();
        int funcNo = CMemoryCardAccess_GetFuncNo(g_McAccess);
        int step = CMemoryCardAccess_Step(g_McAccess);
        int funcNo2 = CMemoryCardAccess_GetFuncNo(g_McAccess);
        if (funcNo == funcNo2)
        {
            switch (funcNo2)
            {
            case 3:
            case 5:
                if (step >= 0)
                    break;
                w.saveMenu.step = 14;
                w.saveMenu.message = 8;
                CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
                break;
            case 6:
                if (step >= 0)
                    break;
                w.saveMenu.step = 14;
                w.saveMenu.message = 9;
                CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
                break;
            default:
                if (funcNo2 != 9 || step >= 0)
                    break;
                w.saveMenu.step = 14;
                w.saveMenu.message = 7;
                CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
                break;
            case 2:
                g_McAccess->result = 0;
                [[fallthrough]];
            case 4:
                if (step < 0)
                {
                    w.saveMenu.step = 14;
                    w.saveMenu.message = 6;
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
                }
                else
                {
                    int result = g_McAccess->result;
                    if (result != 4)
                    {
                        if (result != 3 && result != 2 && result == 1)
                        {
                            w.saveMenu.savedStep = w.saveMenu.step;
                            w.saveMenu.step = 19;
                            CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
                        }
                    }
                    else
                    {
                        w.saveMenu.step = 14;
                        w.saveMenu.message = 2;
                    }
                }
                break;
            }
        }
        else
        {
            switch (funcNo)
            {
            case 5:
                ComMenuSePlay(12);
                CMemoryCardAccess_SetFuncNo(g_McAccess, 4);
                break;
            case 6:
            {
                int mode = w.saveMenu.mode;
                if (mode != 2)
                {
                    if (mode != 1)
                    {
                        if (!mode)
                        {
                            w.saveMenu.step = 1;
                            w.saveMenu.newFile = 1;
                            CMemoryCardAccess_DmySync(g_McAccess);
                        }
                    }
                    else
                        EditLoad();
                }
                break;
            }
            case 7:
            {
                int result = g_McAccess->result;
                if (result)
                {
                    if (result == 1)
                    {
                        CMemoryCardAccess_SetFuncNo(g_McAccess, 4);
                        mcAccess().wordC4 = *AddressOf(g_McAccess, gap014[0]).as<uint32_t>();
                        int savedStep = w.saveMenu.savedStep;
                        if (savedStep >= 0)
                            w.saveMenu.step = savedStep;
                        if (mcAccess().wordC4 >= 50)
                            mcAccess().wordC4 = 0;
                        g_McAccess->result = 0;
                        *AddressOf(g_McAccess, gap014[4]).as<uint32_t>() = 0;
                    }
                }
                else
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 4);
                break;
            }
            }
        }
        if (CMemoryCardAccess_GetFuncNo(g_McAccess) == 1)
            callAt<void>(SaveMenuFunc[w.saveMenu.step], g_McAccess);
        int saveMenuMsgNo = GetSaveMenuMsgNo();
        if (commonMenuMes2().mesId == saveMenuMsgNo)
            return w.saveMenu.result;
        int number = w.saveMenu.slot + 1;
        int n = saveMenuMsgNo - 250;
        if (n == 30 || n == 29 || n == 17 || n == 7 || n == 6 || n == 3)
            number = mcAccess().slot + 1;
        commonMenuMes2().number = number;
        if (saveMenuMsgNo == 299)
            commonMenuMes2().number = mcAccess().messageNumber;
        printf(0x29eb60 /* "msgno = %d\n" */, saveMenuMsgNo);
        ClsMes_MakeMesWin(CommonMenuMes2, saveMenuMsgNo);
        return w.saveMenu.result;
    }

    // SaveMenuKeyFadeIn(): a leaf (no calls).
    DC_FUNCTION(0x220d90, "SaveMenuKeyFadeIn__Fv", int, SaveMenuKeyFadeIn, ())
    {
        World &w = world();
        if (w.saveMenu.timer < 15)
            return 1;
        w.saveMenu.step = 7;
        w.saveMenu.timer = 0;
        return 1;
    }

    // SaveMenuKeyFadeOut(): it calls ExitSaveSelect.
    DC_FUNCTION(0x220dd0, "SaveMenuKeyFadeOut__Fv", int, SaveMenuKeyFadeOut, ())
    {
        World &w = world();
        if (w.saveMenu.timer < 33)
            return 1;
        ExitSaveSelect();
        if (w.saveMenu.newFile)
        {
            w.saveMenu.result = 1;
            return 1;
        }
        w.saveMenu.result = 2;
        return 1;
    }

    // SaveMenuKeyModeSelect(): it calls CGamePad::Down, ComMenuSePlay, ExitSaveSelect.
    DC_FUNCTION(0x220e40, "SaveMenuKeyModeSelect__Fv", int, SaveMenuKeyModeSelect, ())
    {
        World &w = world();
        if (CGamePad_Down(GamePad, 20480))
        {
            if (w.saveMenu.slot)
                w.saveMenu.slot = 0;
            else
                w.saveMenu.slot = 1;
        }
        if (!CGamePad_Down(GamePad, 64))
        {
            if (!CGamePad_Down(GamePad, 32))
                return 1;
            w.saveMenu.step = 1;
            ExitSaveSelect();
            w.saveMenu.timer = 0;
            ComMenuSePlay(2);
            return 1;
        }
        if (w.saveMenu.slot)
            w.saveMenu.word1C = 1;
        else
            w.saveMenu.word1C = 2;
        w.saveMenu.step = 3;
        w.saveMenu.slot = 0;
        ComMenuSePlay(1);
        return 1;
    }

    // SaveMenuKeyMcSelect(): it calls CGamePad::Down, ComMenuSePlay, ExitSaveSelect, CMemoryCardAccess::SetFuncNo,
    // CGamePad::Down2.
    DC_FUNCTION(0x220f70, "SaveMenuKeyMcSelect__Fv", int, SaveMenuKeyMcSelect, ())
    {
        World &w = world();
        int slot = w.saveMenu.slot;
        if (CGamePad_Down(GamePad, 20480))
        {
            if (w.saveMenu.slot)
                w.saveMenu.slot = 0;
            else
                w.saveMenu.slot = 1;
        }
        if (slot != w.saveMenu.slot)
            ComMenuSePlay(0);
        if (!CGamePad_Down(GamePad, 32))
        {
            if (CGamePad_Down(GamePad, 64) && w.saveMenu.on)
            {
                w.saveMenu.step = 4;
                mcAccess().slot = w.saveMenu.slot;
                CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
                ComMenuSePlay(1);
                return 1;
            }
            if (CGamePad_Down2(GamePad, 64) && CGamePad_Down2(GamePad, 32))
            {
                w.saveMenu.step = 18;
                CMemoryCardAccess_SetFuncNo(g_McAccess, 10);
                mcAccess().slot = w.saveMenu.slot;
                ComMenuSePlay(1);
            }
            return 1;
        }
        int mode = w.saveMenu.mode;
        if (mode != 2)
        {
            if (mode != 1)
            {
                if (!mode)
                {
                    w.saveMenu.step = 1;
                    ExitSaveSelect();
                }
            }
            else
            {
                w.saveMenu.step = 1;
                commonMenuMes2().fitToText = 0;
            }
        }
        else
        {
            w.saveMenu.step = 1;
            ExitSaveSelect();
        }
        w.saveMenu.timer = 0;
        ComMenuSePlay(2);
        return 1;
    }

    // SaveMenuKeyCheckMcType(): it calls CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x2211a0, "SaveMenuKeyCheckMcType__Fv", int, SaveMenuKeyCheckMcType, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        if (!g_McAccess->cards[slot].present)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (g_McAccess->cards[slot].type != 2)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        CMemoryCardAccess_SetFuncNo(g_McAccess, 2);
        w.saveMenu.step = 5;
        return 1;
    }

    // SaveMenuKeySaveCheck(): it calls McCheckMCPs2, CMemoryCardAccess::SetFuncNo, CMemoryCardAccess::CheckFileNo.
    DC_FUNCTION(0x221730, "SaveMenuKeySaveCheck__Fv", int, SaveMenuKeySaveCheck, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        if (!McCheckMCPs2(AddressOf(g_McAccess, cards[slot])))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->result < 0 || AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->formatChanged)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (!AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->formatted)
        {
            w.saveMenu.step = 17;
            CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            return 1;
        }
        if (!AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->gameDirFound)
        {
            w.saveMenu.step = 16;
            return 1;
        }
        if (CMemoryCardAccess_CheckFileNo(g_McAccess, w.saveMenu.slot))
            w.saveMenu.step = 9;
        else
        {
            CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            w.saveMenu.step = 10;
        }
        return 1;
    }

    // SaveMenuKeySave(): it calls McCheckMCPs2, CMemoryCardAccess::CheckFileNo, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x221980, "SaveMenuKeySave__Fv", int, SaveMenuKeySave, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        if (!McCheckMCPs2(AddressOf(g_McAccess, cards[slot])))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->result < 0)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->freeClusters < 80 && !CMemoryCardAccess_CheckFileNo(g_McAccess, w.saveMenu.slot))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 11;
            return 1;
        }
        CMemoryCardAccess_SetFuncNo(g_McAccess, 5);
        mcAccess().savedSlot = w.saveMenu.slot;
        w.saveMenu.step = 11;
        return 1;
    }

    // SaveMenuKeyEndSave(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x221ab0, "SaveMenuKeyEndSave__Fv", int, SaveMenuKeyEndSave, ())
    {
        if (!CGamePad_Down(GamePad, 64) && !CGamePad_Down(GamePad, 32))
            return 1;
        CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
        world().saveMenu.step = 7;
        return 1;
    }

    // SaveMenuKeyLoadDecide(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo, ComMenuSePlay.
    DC_FUNCTION(0x221b30, "SaveMenuKeyLoadDecide__Fv", int, SaveMenuKeyLoadDecide, ())
    {
        World &w = world();
        if (!CGamePad_Down(GamePad, 64))
        {
            if (!CGamePad_Down(GamePad, 32))
                return 1;
            w.saveMenu.step = 7;
            ComMenuSePlay(2);
            return 1;
        }
        if (g_McAccess->files[w.saveMenu.slot].used)
        {
            CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            mcAccess().savedSlot = w.saveMenu.slot;
            w.saveMenu.step = 13;
            ComMenuSePlay(1);
        }
        else
            ComMenuSePlay(2);
        return 1;
    }

    // SaveMenuKeyLoad(): it calls McCheckMCPs2, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x221c30, "SaveMenuKeyLoad__Fv", int, SaveMenuKeyLoad, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        if (!McCheckMCPs2(AddressOf(g_McAccess, cards[slot])))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->result < 0)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        CMemoryCardAccess_SetFuncNo(g_McAccess, 6);
        mcAccess().savedSlot = w.saveMenu.slot;
        w.saveMenu.step = 7;
        return 1;
    }

    // SaveMenuKeyArart(): it calls CGamePad::Down, ComMenuSePlay.
    DC_FUNCTION(0x221d10, "SaveMenuKeyArart__Fv", int, SaveMenuKeyArart, ())
    {
        World &w = world();
        int message = w.saveMenu.message;
        if (message == 2)
        {
            if (!CGamePad_Down(GamePad, 96))
                return 1;
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            ComMenuSePlay(2);
            return 1;
        }
        if (message == 1)
        {
            if (!CGamePad_Down(GamePad, 96))
                return 1;
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            ComMenuSePlay(2);
            return 1;
        }
        if (!message)
            return 1;
        if (!CGamePad_Down(GamePad, 96))
            return 1;
        w.saveMenu.step = 3;
        w.saveMenu.slot = mcAccess().slot;
        ComMenuSePlay(2);
        return 1;
    }

    // SaveMenuKeyNewDirSelect(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo, ComMenuSePlay.
    DC_FUNCTION(0x221e40, "SaveMenuKeyNewDirSelect__Fv", int, SaveMenuKeyNewDirSelect, ())
    {
        World &w = world();
        if (CGamePad_Down(GamePad, 64))
        {
            CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            w.saveMenu.step = 15;
            ComMenuSePlay(1);
            return 1;
        }
        if (!CGamePad_Down(GamePad, 32))
            return 1;
        w.saveMenu.step = 3;
        w.saveMenu.slot = mcAccess().slot;
        w.saveMenu.timer = 0;
        ComMenuSePlay(2);
        return 1;
    }

    // SaveMenuKeyNewDir(): it calls McCheckMCPs2, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x221f10, "SaveMenuKeyNewDir__Fv", int, SaveMenuKeyNewDir, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        if (!McCheckMCPs2(AddressOf(g_McAccess, cards[slot])))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->result < 0 || !AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->formatted)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (AddressOf(g_McAccess, cards[slot]).as<MemoryCardInfo>()->freeClusters < 400)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 10;
            return 1;
        }
        int setFuncNo = CMemoryCardAccess_SetFuncNo(g_McAccess, 3);
        w.saveMenu.step = 10;
        return setFuncNo;
    }

    // InitExistData(): it calls CMemoryCardAccess::InitForMC, printf, CMemoryCardAccess::SetFuncNo,
    // CMemoryCardAccess::Step, McCheckMCPs2.
    DC_FUNCTION(0x223940, "InitExistData__Fv", int, InitExistData, ())
    {
        if (CMemoryCardAccess_InitForMC(g_McAccess))
        {
            printf(0x29ed00 /* "Memory Card Initialized Failed\n" */);
            return 0;
        }
        for (int slot = 0; turn(slot < 2); slot++)
        {
            mcAccess().slot = slot;
            CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            int step;
            do
            {
                step = CMemoryCardAccess_Step(g_McAccess);
            } while (turn(!step));
            if (step >= 0)
            {
                int slot2 = mcAccess().slot;
                if (McCheckMCPs2(AddressOf(g_McAccess, cards[slot2])) && Member(MemoryCardInfo, formatted, uint32_t(AddressOf(g_McAccess, cards[slot2].formatted).address)))
                {
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 2);
                    do
                    {
                    } while (turn(!CMemoryCardAccess_Step(g_McAccess)));
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 13);
                    int step2;
                    do
                    {
                        step2 = CMemoryCardAccess_Step(g_McAccess);
                    } while (turn(!step2));
                    if (step2 >= 0 && Member(MemoryCardInfo, gameDirFound, uint32_t(AddressOf(g_McAccess, cards[slot2].gap00C[4]).address)))
                        return 1;
                }
            }
        }
        return 0;
    }

    // DrawEventItemBoard(int, int, int, int, int, CTexture *): it calls MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x225420, "DrawEventItemBoard__FiiiiiP8CTexture", void, DrawEventItemBoard, (int a0, int y, int top, int bottom, int alpha, Pointer<CTexture> texture))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<MenuClipY> menuClipY(frame + 0x74);
        Pointer<MenuClipV> menuClipV(frame + 0x78);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x7c);
        if (y < top - 39)
            return;
        if (y >= bottom)
            return;
        int x = a0;
        menuClipY->y = y;
        menuClipV->v = 0;
        menuClipHeight->height = 40;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
        for (int i = 0; turn(i < 5); i++)
        {
            int height = menuClipHeight->height;
            int v = menuClipV->v;
            *intRect = {278, v, 40, height};
            int y2 = menuClipY->y + 1;
            DrawMenu2DSprite(texture, Rect(x, y2, 40, height), intRect, alpha);
            x += 42;
        }
    }

    // GetAddAttachItem(int): a leaf (no calls).
    DC_FUNCTION(0x2255d0, "GetAddAttachItem__Fi", int, GetAddAttachItem, (int item))
    {
        if (item < 91)
            return 0;
        if (item < 95)
            return 1;
        return 0;
    }

    // TransWepNo(int): a leaf (no calls).
    DC_FUNCTION(0x225600, "TransWepNo__Fi", int, TransWepNo, (int item))
    {
        if (item <= 0)
            return item;
        if (item > 0 && item < 21)
            return item + 256;
        if (item >= 21 && item < 33)
            return item + 278;
        if (item >= 33 && item < 46)
            return item + 281;
        if (item >= 46 && item < 58)
            return item + 285;
        if (item >= 58 && item < 70)
            return item + 289;
        if (item < 70)
            return item;
        if (item < 81)
            return item + 293;
        return item;
    }

    // GetWeaponAttachStatusUp(WEAPON_HAVE *, int): it calls GetWeaponData.
    DC_FUNCTION(0x225970, "GetWeaponAttachStatusUp__FP11WEAPON_HAVEi", int, GetWeaponAttachStatusUp, (Pointer<WeaponHave> weaponHave, int a1))
    {
        if (!GetWeaponData(weaponHave->weaponId).address || weaponHave->weaponId < 257)
            return 0;
        int i = 0;
        for (int attachByte = 0; turn(attachByte < 6); attachByte++)
        {
            if (weaponHave->attach[attachByte].itemId - 81 >= 0)
            {
                int n = 1;
                if (weaponHave->attachBytes[attachByte] == 3)
                    n = 2;
                if (a1 < 5)
                    i += weaponHave.as<AttachList>()->values[attachByte * 16 + a1 + 19] * n;
                else if (a1 >= 8 && a1 < 13)
                    i += Pointer<AttachList>(a1 + weaponHave.address + attachByte * 32)->elements[32] * n;
                else
                    i += weaponHave->attach[attachByte].gap007[a1] * n;
            }
        }
        return i;
    }

    // MenuCalcBufAlignment(...): a leaf (no calls).
    DC_FUNCTION(0x22bc00, "MenuCalcBufAlignment__FP1", int, MenuCalcBufAlignment, (int a0))
    {
        int i = a0 & 63;
        if (a0 < 0 && i)
            i -= 64;
        if (i)
            return ((a0 >> 6) + 1) << 6;
        return a0;
    }

    // GetNowMapTransAtraMap(int): it calls GetAtoraMaxVillage.
    DC_FUNCTION(0x22bd10, "GetNowMapTransAtraMap__Fi", int, GetNowMapTransAtraMap, (int mapNo))
    {
        Frame<0x70> frame;
        Pointer<uint16_t> values(frame + 0xa);
        Pointer<uint32_t> values2(frame + 0x20);
        int n = 0;
        copyBlock(values2, 0x294490, 64, 16);
        int n2 = int16_t(*Pointer<uint16_t>(0x2944d0 + 4));
        values2[16] = *Pointer<uint32_t>(0x2944d0);
        *Pointer<uint16_t>(frame + 0x60 + 4) = n2;
        if (mapNo < 5)
            n = mapNo;
        else if (mapNo >= 11 && mapNo < 41)
            n = int16_t(values[mapNo]);
        else if (mapNo >= 200)
            n = mapNo - 200;
        if (GetAtoraMaxVillage() - 3 < n)
            return GetAtoraMaxVillage() - 3;
        return n;
    }

    // MenuWorldTrans(CCamera *): it calls MGSetProjection, CCamera::GetCameraMatrix, CCamera::GetPos, sceVu0UnitMatrix,
    // sceVu0MulMatrix, MGSetViewMatrix.
    DC_FUNCTION(0x22bdf0, "MenuWorldTrans__FP7CCamera", void, MenuWorldTrans, (Pointer<CCamera> camera2))
    {
        Frame<0xf0> frame;
        Pointer<FMatrix> cameraMatrix(frame + 0x20);
        Pointer<FVector> pos(frame + 0x60);
        Pointer<FMatrix> matrix(frame + 0x70);
        Pointer<FMatrix> matrix2(frame + 0xb0);
        MGSetProjection(800.0f);
        CCamera_GetCameraMatrix(camera2, cameraMatrix);
        camera2->vtable->step(camera2, 1);
        CCamera_GetPos(camera2, pos);
        sceVu0UnitMatrix(matrix2);
        sceVu0MulMatrix(matrix, matrix2, cameraMatrix);
        MGSetViewMatrix2(matrix, pos);
    }

    // MenuPolygonDraw(int, void (*)() *): it calls CCamera::SetRef, CCamera::SetPos, MGGetPLight, MGGetAmbient,
    // sceVu0Normalize, MGSetPLight, MGSetAmbient.
    DC_FUNCTION(0x22be90, "MenuPolygonDraw__FiPFv_v", void, MenuPolygonDraw, (int alpha, int a1))
    {
        Frame<0x190> frame;
        Pointer<FVector> ref(frame + 0x30);
        Pointer<FVector> pos(frame + 0x40);
        Pointer<FMatrix> light2(frame + 0x50);
        Pointer<FMatrix> color2(frame + 0x90);
        Pointer<FVector> color3(frame + 0xd0);
        Pointer<FVector> color4(frame + 0xe0);
        Pointer<FMatrix> light3(frame + 0xf0);
        Pointer<FMatrix> color5(frame + 0x130);
        Pointer<FVector> vector(frame + 0x170);
        Pointer<FVector> direction(frame + 0x180);
        copyBytes(ref, 0x2944e0, 32);
        CCamera_SetRef(MenuCamera, ref);
        CCamera_SetPos(MenuCamera, pos);
        copyBlock(light2, 0x294500, 64, 16);
        copyBlock(color2, 0x294540, 64, 16);
        MGGetPLight(light3, color5);
        MGGetAmbient(color3);
        color4->z = 80.0f;
        color4->y = 80.0f;
        color4->x = 80.0f;
        color4->w = Float(alpha);
        copyBytes(vector, 0x294580, 16);
        sceVu0Normalize(direction, vector);
        light2->m00 = direction->x;
        light2->m10 = direction->y;
        light2->m20 = direction->z;
        MGSetPLight(light2, color2);
        MGSetAmbient(color4);
        callAt<void>(uint32_t(a1));
        MGSetPLight(light3, color5);
        MGSetAmbient(color3);
    }

    // ClsMes::AutoSetSub(CCharacter *, CCharacter *, int *): it calls GetScrPosFromChar.
    DC_FUNCTION(0x14cfe0, "AutoSetSub__6ClsMesFP10CCharacterP10CCharacterPi", void, ClsMes_AutoSetSub, (Pointer<ClsMes> self, Pointer<CCharacter> character2, Pointer<CCharacter> character3, Pointer<int> intVector))
    {
        GetScrPosFromChar(character2, intVector);
        GetScrPosFromChar(character3, intVector + 2);
    }

    // ClsMes::AutoSet(int *): it calls CheckPosInOutForRect, GetDisPosToRect, fptosi.
    DC_FUNCTION(0x14d030, "AutoSet__6ClsMesFPi", void, ClsMes_AutoSet, (Pointer<ClsMes> self, Pointer<int> a1))
    {
        Frame<0x1c0> frame;
        Pointer<ClsMesAutoSetFrame> clsMesAutoSetFrame(frame + 0x0);
        int point2X = *a1;
        int point2Y = a1[1];
        clsMesAutoSetFrame->point2X = a1[2];
        clsMesAutoSetFrame->point2Y = a1[3];
        int w = 202;
        int h = 138;
        int frameWidth = self->frameWidth;
        if (frameWidth >= 203)
            w = frameWidth;
        int frameHeight = self->frameHeight;
        if (frameHeight >= 139)
            h = frameHeight;
        for (int i = 0; turn(i < 3); i++)
        {
            for (int i2 = 0; turn(i2 < 3); i2++)
            {
                clsMesAutoSetFrame->places[i2 + i * 3].h = h;
                if (!i2)
                    clsMesAutoSetFrame->places[i2 + i * 3].x = 0;
                else
                {
                    clsMesAutoSetFrame->places[i2 + i * 3].x = (i2 * (608 - w)) >> 1;
                    clsMesAutoSetFrame->places[i2 + i * 3].x += 16;
                }
                if (!i)
                    clsMesAutoSetFrame->places[i2 + i * 3].y = 0;
                else
                {
                    clsMesAutoSetFrame->places[i2 + i * 3].y = (i * (416 - h)) >> 1;
                    clsMesAutoSetFrame->places[i2 + i * 3].y += 16;
                }
                if (i2 && i2 != 2)
                    clsMesAutoSetFrame->places[i2 + i * 3].w = w;
                else
                    clsMesAutoSetFrame->places[i2 + i * 3].w = w + 16;
                if (i && i != 2)
                    clsMesAutoSetFrame->places[i2 + i * 3].h = h;
                else
                    clsMesAutoSetFrame->places[i2 + i * 3].h = h + 16;
            }
        }
        int n = 0;
        int n2 = 0;
        int anchorMode = self->anchorMode;
        if (!anchorMode)
        {
            for (int i = 0; turn(i < 3); i++)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                {
                    Pointer<ScreenRect> screenRect = AddressOf(clsMesAutoSetFrame, places[i2 + i * 3]).as<ScreenRect>();
                    clsMesAutoSetFrame->holdsPoint[i * 3 + i2] = CheckPosInOutForRect(screenRect, point2X, point2Y);
                    if (!clsMesAutoSetFrame->holdsPoint[i * 3 + i2])
                        clsMesAutoSetFrame->holdsPoint[i * 3 + i2] = CheckPosInOutForRect(screenRect, clsMesAutoSetFrame->point2X, clsMesAutoSetFrame->point2Y);
                }
            }
            for (int i = 0; turn(i < 3); i++)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                {
                    if (clsMesAutoSetFrame->holdsPoint[i * 3 + i2])
                        clsMesAutoSetFrame->distance[i * 3 + i2] = -1.0f;
                    clsMesAutoSetFrame->place = int(AddressOf(clsMesAutoSetFrame, places[i2 + i * 3]).address);
                    clsMesAutoSetFrame->distance[i * 3 + i2] = GetDisPosToRect(clsMesAutoSetFrame->place, point2X, point2Y);
                    Float disPosToRect = GetDisPosToRect(clsMesAutoSetFrame->place, clsMesAutoSetFrame->point2X, clsMesAutoSetFrame->point2Y);
                    if (disPosToRect < clsMesAutoSetFrame->distance[i * 3 + i2])
                        clsMesAutoSetFrame->distance[i * 3 + i2] = disPosToRect;
                }
            }
            Float f = 0.0f;
            for (int i = 0; turn(i < 3); i++)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                {
                    Float distance = clsMesAutoSetFrame->distance[i * 3 + i2];
                    if (distance >= 0.0f && f < distance)
                    {
                        n = i2;
                        n2 = i;
                        f = distance;
                    }
                }
            }
        }
        else
        {
            int n3 = anchorMode - 1;
            n = n3 % 3;
            n2 = n3 / 3;
        }
        self->frameX = clsMesAutoSetFrame->places[n2 * 3 + n].x;
        self->frameY = clsMesAutoSetFrame->places[n2 * 3 + n].y;
        int frameWidth2 = self->frameWidth;
        if (frameWidth2 < 202)
            self->frameX += (202 - frameWidth2) >> 1;
        int frameHeight2 = self->frameHeight;
        if (frameHeight2 < 138)
            self->frameY += (138 - frameHeight2) >> 1;
        if (!n)
            self->frameX += 16;
        if (!n2)
            self->frameY += 16;
        int cellW = fptosi(5.0f * Float(self->cellW));
        self->x = self->frameX + cellW;
        int cellH = fptosi(1.5f * Float(self->cellH));
        self->y = self->frameY + cellH;
        if (self->tailOn)
        {
            self->tailTargetX = point2X;
            self->tailTargetY = point2Y;
        }
        self->centerX = self->frameX + (self->frameWidth >> 1);
        self->centerY = self->frameY + (self->frameHeight >> 1);
        if (!self->tailOn)
            return;
        int tailTargetX = self->tailTargetX;
        int frameWidth3 = self->frameWidth;
        int frameX = self->frameX;
        int tailBaseX = frameX + (frameWidth3 >> 2);
        if (tailBaseX >= tailTargetX)
            self->tailBaseX = tailBaseX;
        else
        {
            int tailBaseX2 = frameX + ((frameWidth3 * 3) >> 2);
            if (tailTargetX >= tailBaseX2)
                self->tailBaseX = tailBaseX2;
            else
                self->tailBaseX = tailTargetX;
        }
        int tailTargetY = self->tailTargetY;
        int frameHeight3 = self->frameHeight;
        int frameY = self->frameY;
        int tailBaseY = frameY + (frameHeight3 >> 2);
        if (tailBaseY >= tailTargetY)
        {
            self->tailBaseY = tailBaseY;
            return;
        }
        int tailBaseY2 = frameY + ((frameHeight3 * 3) >> 2);
        if (tailTargetY >= tailBaseY2)
        {
            self->tailBaseY = tailBaseY2;
            return;
        }
        self->tailBaseY = tailTargetY;
    }

    // EdGetItemFile(int, char *, char *): it calls BtGetItemNamePath.
    DC_FUNCTION(0x173350, "EdGetItemFile__FiPcPc", void, EdGetItemFile, (int item, Pointer<char> a1, Pointer<char> a2))
    {
        BtGetItemNamePath(a1, a2, item);
    }

    // EditExit(): it calls EditSave, MGSetBGColor, StopAllSound, ReadBGSync, SndAmbientStop, SndBgmFadeOutStop,
    // SndBgmStop, SndBgmInit and others.
    DC_FUNCTION(0x177d40, "EditExit__Fv", void, EditExit, ())
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        EditSave();
        MGSetBGColor2(0.0f, 0.0f, 0.0f, 128.0f);
        StopAllSound();
        do
        {
        } while (turn(ReadBGSync()));
        SndAmbientStop();
        if (edEventInfo().mapJumpBgmStop)
        {
            SndBgmFadeOutStop();
            SndBgmStop();
            SndBgmInit();
        }
        EdStopSoundSrc();
        SndStopAllSe();
        SndStep();
        MGScisioringForce(0);
        CGamePad_KeyLock(GamePad, 0);
        EdGetFadeColor(vector);
        MGSetBGColor(vector);
    }
    // It calls SndBgmFadeOutStop, which waits for vblanks (DC_WAITS): so does it.
    DC_WAITS(0x177d40);

    // HitValueEntry(CHitValue *, float *, int, int, CFrame *): it calls CHitValue::EntryValue.
    DC_FUNCTION(0x1b6300, "HitValueEntry__FP9CHitValuePfiiP6CFrame", void, HitValueEntry, (Pointer<CHitValue> hitValue, Pointer<Float> a1, int hitDmgVol, int kind, Pointer<CFrame> frame2))
    {
        for (int i = 0; turn(i < 32); i++)
        {
            if (!hitValue[i].active)
            {
                CHitValue_EntryValue(hitValue + i, a1, hitDmgVol, kind, frame2);
                return;
            }
        }
    }

    // CHitValue::EntryValue(float *, int, int, CFrame *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1b6370, "EntryValue__9CHitValueFPfiiP6CFrame", void, CHitValue_EntryValue, (Pointer<CHitValue> self, Pointer<Float> a1, int hitDmgVol, int kind, Pointer<CFrame> frame2))
    {
        int i = hitDmgVol;
        int n = 10000;
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            *Pointer<uint32_t>(i2 * 4 + self.address + 40) = -1;
            *Pointer<uint32_t>(i2 * 4 + self.address + 20) = 0xc0490fd8;
        }
        self->kind = kind;
        self->alpha = 0.0f;
        self->alphaStep = 3.0f;
        self->active = 1;
        self->frame = frame2;
        sceVu0CopyVector(self, a1);
        self->posW = 1.0f;
        if (kind == -1)
        {
            self->digit0 = -2;
            self->fadeDigit = 1;
            return;
        }
        int flag = 0;
        for (int fadeDigit = 4; turn(fadeDigit >= 0); fadeDigit--)
        {
            int n2 = i / n;
            if (n2 > 0)
                flag = 1;
            if (!fadeDigit || flag)
            {
                *Pointer<uint32_t>(fadeDigit * 4 + self.address + 40) = n2;
                i -= n2 * n;
                if (n < 9)
                    self->fadeDigit = fadeDigit;
            }
            n = n / 10;
        }
        if (kind == 2)
        {
            self->digitU = 0;
            self->digitV = 124;
            self->digitWidth = 12;
            self->digitHeight = 18;
            return;
        }
        if (kind == 1)
        {
            self->digitU = 0;
            self->digitV = 140;
            self->digitWidth = 12;
            self->digitHeight = 18;
            return;
        }
        if (kind)
            return;
        self->digitU = 0;
        self->digitV = 158;
        self->digitWidth = 12;
        self->digitHeight = 18;
    }

    // EastKingEventDraw(): it calls AllFadeForMenu, MenuTextureReload, CTextureManager::GetTexture,
    // DrawFullSizePicture, EastKingMsgDraw.
    DC_FUNCTION(0x233340, "EastKingEventDraw__Fv", void, EastKingEventDraw, ())
    {
        World &w = world();
        AllFadeForMenu(128);
        if (w.eastKing.ready)
        {
            MenuTextureReload(w.eastKing.argument);
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29f2a8 /* "st" */, w.eastKing.argument);
            if (w.eastKing.which == 2 && w.eastKingMsg.message == 303)
                texture = CTextureManager_GetTexture2(TexManager, 0x29f2b0 /* "st1" */, w.eastKing.argument);
            DrawFullSizePicture(texture, 0, 0, 128);
            EastKingMsgDraw();
        }
        int frames = 0;
        switch (w.eastKing.state)
        {
        case 0:
            frames = 128 - (w.eastKing.frames << 1);
            break;
        case 1:
            frames = w.eastKing.frames << 1;
            break;
        case 3:
            if (w.eastKing.which == 2 && w.eastKingMsg.message == 302)
            {
                int frames2 = w.eastKing.frames;
                frames = frames2 * 3;
            }
            break;
        case 4:
            if (w.eastKing.which == 2 && w.eastKingMsg.message == 303)
            {
                int frames2 = w.eastKing.frames;
                frames = 128 - frames2 * 3;
            }
            break;
        }
        if (frames < 0)
            frames = 0;
        if (frames >= 129)
            frames = 128;
        AllFadeForMenu(frames);
    }

    // GetNowManualPartTgaNum(): a leaf (no calls).
    DC_FUNCTION(0x233520, "GetNowManualPartTgaNum__Fv", int, GetNowManualPartTgaNum, ())
    {
        return int8_t(ManualTgaNum[manualMenu().page + manualMenu().part * 6]);
    }

    // ManualImgLoad(): it calls ReadBGSync, BreakReadBG, GetPathReadDifferntLang, strcat, sprintf,
    // MenuCalcBufAlignment, StartReadBG, LoadFileBG and others.
    DC_FUNCTION(0x2335d0, "ManualImgLoad__Fv", int, ManualImgLoad, ())
    {
        Frame<0x80> frame;
        Pointer<char> path(frame + 0x30);
        Pointer<FileSize> fileSize(frame + 0x7c);
        if (ReadBGSync() || manualMenu().imagesEntered)
            BreakReadBG();
        GetPathReadDifferntLang(path);
        strcat(path, 0x29f2b8 /* "manual/m%d.pac" */);
        int part = manualMenu().part + 1;
        int page = manualMenu().page + part * 10;
        sprintf(path, path, page);
        int menuCalcBufAlignment = MenuCalcBufAlignment(manualMenu().readBuffer);
        StartReadBG();
        LoadFileBG(path, menuCalcBufAlignment, fileSize);
        int menuCalcBufAlignment2 = MenuCalcBufAlignment(menuCalcBufAlignment + (((fileSize->size >> 4) + 1) << 4));
        if (uint32_t(page - 11) < 2 || uint32_t(page - 21) < 2 || page == 31 || page == 42)
        {
            GetPathReadDifferntLang(path);
            strcat(path, 0x29f2d0 /* "manual/m%db.pac" */);
            sprintf(path, path, page);
            LoadFileBG(path, menuCalcBufAlignment2, fileSize);
        }
        ReadBG();
        manualMenu().imageX = 0;
        manualMenu().word20 = 0;
        manualMenu().imagesEntered = 0;
        return manualMenu().imagesEntered;
    }

    // ManualImgEnter(): it calls ReadBGSync, GetReadBGFile, sprintf, GetPackFile, CTextureManager::DeleteTextureBlock,
    // CTextureManager::CleanUpTextureList, CTextureManager::LoadTextureBlockEX, GetNowManualPartTgaNum and others.
    DC_FUNCTION(0x233780, "ManualImgEnter__Fv", int, ManualImgEnter, ())
    {
        Frame<0x100> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x30);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x3c);
        Pointer<char> packFile(frame + 0x60);
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0x80);
        Pointer<TextureFileEntry> textureFileEntry4(frame + 0x8c);
        Pointer<char> packFile2(frame + 0xb0);
        Pointer<uint32_t> values(frame + 0xd0);
        Pointer<char> name(frame + 0xe0);
        if (manualMenu().imagesEntered)
            return manualMenu().imagesEntered;
        if (ReadBGSync())
            return manualMenu().imagesEntered;
        copyBlock(textureFileEntry, 0x2956f0, 36, 16);
        int textureBlock1 = manualMenu().textureBlock1;
        textureFileEntry->slot = textureBlock1;
        textureFileEntry2->slot = textureBlock1;
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        copyBytes(packFile, 0x295720 /* "%d_%d.img" */, 32);
        sprintf(packFile, packFile, manualMenu().part + 1, manualMenu().page + 1);
        textureFileEntry2->name = GetPackFile2(readBGFile->data, packFile, 0);
        CTextureManager_DeleteTextureBlock(TexManager, manualMenu().textureBlock1);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        Pointer<ReadBGRequest> readBGFile2 = GetReadBGFile(1);
        if (readBGFile2)
        {
            copyBlock(textureFileEntry3, 0x295740, 36, 16);
            int textureBlock2 = manualMenu().textureBlock2;
            textureFileEntry3->slot = textureBlock2;
            textureFileEntry4->slot = textureBlock2;
            copyBytes(packFile2, 0x295770 /* "%d_%db.img" */, 32);
            sprintf(packFile2, packFile2, manualMenu().part + 1, manualMenu().page + 1);
            textureFileEntry4->name = GetPackFile2(readBGFile2->data, packFile2, 0);
            CTextureManager_DeleteTextureBlock(TexManager, manualMenu().textureBlock2);
            CTextureManager_CleanUpTextureList(TexManager);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry3);
        }
        int nowManualPartTgaNum = GetNowManualPartTgaNum();
        int i = 0;
        for (;;)
        {
            if (i >= nowManualPartTgaNum)
            {
                manualMenu().image = 0;
                manualMenu().pictureIndex = 0;
                manualMenu().imagesEntered = 1;
                return manualMenu().imagesEntered;
            }
            loopTurned();
            copyBytes(values, 0x295790, 16);
            strcpy(name, values[manualMenu().part]);
            strcat(name, 0x29f318 /* "%d_%d" */);
            sprintf(name, name, manualMenu().page + 1, i + 1);
            Element(ManualTextures, textures, (ManualMenuTex + i).address) = CTextureManager_GetTexture2(TexManager, name, -1);
            i++;
        }
    }

    // BuildMenuCompVolume(char, char): a leaf (no calls).
    DC_FUNCTION(0x234fe0, "BuildMenuCompVolume__Fcc", int, BuildMenuCompVolume, (int elementValues, int elementValues2))
    {
        int n = int8_t(elementValues);
        if (n >= 0)
        {
            if (int8_t(elementValues2) >= n)
                return 1;
            return 0;
        }
        if (int8_t(0 - elementValues) < int8_t(elementValues2))
            return 0;
        return 1;
    }

    // BuildMenuCompVolume(short, short): a leaf (no calls).
    DC_FUNCTION(0x235050, "BuildMenuCompVolume__Fss", int, BuildMenuCompVolume2, (int have, int needed))
    {
        int n = int16_t(have);
        if (n >= 0)
        {
            if (int16_t(needed) >= n)
                return 1;
            return 0;
        }
        if (int16_t(0 - have) < int16_t(needed))
            return 0;
        return 1;
    }

    // CompareBuildUpModelData2(WEAPON_HAVE *, WEAPON_HAVE *): it calls WeaponAllValueSet, BuildMenuCompVolume.
    DC_FUNCTION(0x2350c0, "CompareBuildUpModelData2__FP11WEAPON_HAVEP11WEAPON_HAVE", int, CompareBuildUpModelData2, (Pointer<WeaponHave> weaponHave, Pointer<WeaponHave> weaponHave2))
    {
        Frame<0x120> frame;
        Pointer<CompareBuildUpModelData2Frame> compareBuildUpModelData2Frame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<WeaponHave> weaponHave3(frame + 0x20);
        WeaponAllValueSet(weaponHave2, weaponHave3, 1);
        *Pointer<uint32_t>(frame + 0x118) = *Pointer<uint32_t>(0x2a21c8);
        compareBuildUpModelData2Frame->needed[0] = uint16_t(weaponHave3->attack);
        compareBuildUpModelData2Frame->needed[1] = uint16_t(weaponHave3->magic);
        *Pointer<uint32_t>(frame + 0x11c) = *Pointer<uint32_t>(0x2a21cc);
        compareBuildUpModelData2Frame->have[0] = uint16_t(weaponHave->attack);
        compareBuildUpModelData2Frame->have[1] = uint16_t(weaponHave->magic);
        for (int i = 0; turn(i < 2); i++)
        {
            if (!BuildMenuCompVolume2(compareBuildUpModelData2Frame->have[i], compareBuildUpModelData2Frame->needed[i]))
                return 0;
        }
        for (int elementValue = 0; turn(elementValue < 5); elementValue++)
        {
            if (!BuildMenuCompVolume(weaponHave->elementValues[elementValue], Pointer<CompareBuildUpModelData2Frame>(elementValue + bytes.address)->summed.elementValues[0]))
                return 0;
        }
        for (int vsValue = 0; turn(vsValue < 10); vsValue++)
        {
            if (!BuildMenuCompVolume(weaponHave->vsValues[vsValue], Pointer<CompareBuildUpModelData2Frame>(vsValue + bytes.address)->summed.vsValues[0]))
                return 0;
        }
        return 1;
    }

    // IsLastWeapon(int): it calls TransWepNo.
    DC_FUNCTION(0x235210, "IsLastWeapon__Fi", int, IsLastWeapon, (int weaponIndex))
    {
        Frame<0x60> frame;
        Pointer<uint16_t> values(frame + 0x40);
        uint64_t weapons8To11 = lastWeaponTable().weapons8To11;
        Float weapons12To13 = asFloat(lastWeaponTable().weapons12To13);
        int weapon14 = lastWeaponTable().weapon14;
        copyBytes(values, 0x295810, 16);
        *Pointer<uint64_t>(values.address + 16) = weapons8To11;
        *Pointer<uint32_t>(values.address + 24) = weapons12To13.bits;
        values[14] = weapon14;
        int i = 0;
        do
        {
            int transWepNo = TransWepNo(int16_t(values[i]));
            if (weaponIndex == transWepNo)
                return 1;
            i++;
            if (transWepNo <= 0)
                return 0;
            if (i >= 15)
                return 0;
        } while (turn(true));
    }

    // IsNotBuildUpWeapon(int): it calls GetWeaponData.
    DC_FUNCTION(0x2352c0, "IsNotBuildUpWeapon__Fi", int, IsNotBuildUpWeapon, (int item))
    {
        if (item < 257)
            return 1;
        Pointer<WeaponData> weaponData = GetWeaponData(item);
        if (!weaponData->buildUpBits[0] && !weaponData->buildUpBits[1])
            return 1;
        return 0;
    }

    // SetWeaponBuildValue(WEAPON_HAVE *, int): it calls GetWeaponData.
    DC_FUNCTION(0x235320, "SetWeaponBuildValue__FP11WEAPON_HAVEi", void, SetWeaponBuildValue, (Pointer<WeaponHave> weaponHave, int item))
    {
        Pointer<WeaponData> weaponData = GetWeaponData(item);
        int endurance = weaponData->endurance;
        if (endurance >= weaponHave->endurance)
            weaponHave->endurance = endurance;
        int speed2 = weaponData->speed;
        if (speed2 >= weaponHave->speed)
            weaponHave->speed = speed2;
        int maxWhp = weaponData->maxWhp;
        if (weaponHave->maxWhp >= maxWhp)
            return;
        weaponHave->maxWhp = maxWhp;
    }

    // EnableBuildUpModelSpecial(WEP_BUILDUP_INFO *, WEAPON_HAVE *): it calls GetFishMardanGarayanNum.
    DC_FUNCTION(0x2353a0, "EnableBuildUpModelSpecial__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE", void, EnableBuildUpModelSpecial, (Pointer<WeaponBuildUpList> weaponBuildUpList, Pointer<WeaponHave> weaponHave))
    {
        Frame<0x50> frame;
        Pointer<uint32_t> values(frame + 0x48);
        if (!weaponHave)
            return;
        weaponBuildUpList->weaponNo = -1;
        weaponBuildUpList->buildable = 0;
        int weaponId = weaponHave->weaponId;
        if (weaponId == 279 || weaponId == 278)
        {
            weaponBuildUpList->buildable = 0;
            weaponBuildUpList->weaponNo = weaponHave->weaponId + 1;
            int fishMardanGarayanNum = GetFishMardanGarayanNum();
            copyBytes(values, 0x2a21d0, 8);
            if (fishMardanGarayanNum >= int(*Pointer<uint32_t>((weaponHave->weaponId << 2) + (frame + 0) - 1040)))
                weaponBuildUpList->buildable = 1;
        }
        weaponBuildUpList->nextWeaponNo = -1;
        weaponBuildUpList->nextBuildable = 0;
    }

    // EnableBuildUpModel(WEP_BUILDUP_INFO *, WEAPON_HAVE *): it calls EnableBuildUpModelSpecial, GetWeaponData, memcpy,
    // GetDefaultWeaponNo, WepDataListToHaveCopy, CompareBuildUpModelData2.
    DC_FUNCTION(0x235480, "EnableBuildUpModel__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE", void, EnableBuildUpModel, (Pointer<uint16_t> weaponBuildUpList, Pointer<WeaponHave> weaponHave))
    {
        Frame<0x290> frame;
        Pointer<uint8_t> bytes(frame + 0x90);
        Pointer<WeaponHave> weaponHave2(frame + 0x190);
        if (!weaponHave)
            return;
        int weaponId = weaponHave->weaponId;
        if (weaponId == 278 || weaponId == 279)
        {
            EnableBuildUpModelSpecial(weaponBuildUpList, weaponHave);
            return;
        }
        Pointer<WeaponData> weaponData = GetWeaponData(weaponId);
        memcpy(bytes, weaponHave, 248);
        int owner = weaponData->owner;
        int defaultWeaponNo = GetDefaultWeaponNo(owner);
        int n = int16_t(MenuCharaWeaponMax[owner]);
        int i = 0;
        int i2 = 2;
        for (;;)
        {
            if (n < i2)
            {
                weaponBuildUpList[i * 2] = 65535;
                return;
            }
            loopTurned();
            if ((i2 >= 21 || weaponData->buildUpBits[0] & (1 << (i2 & 31))) && (i2 < 21 || weaponData->buildUpBits[1] & (1 << ((i2 - 20) & 31))))
            {
                weaponBuildUpList[i * 2] = defaultWeaponNo + i2;
                WepDataListToHaveCopy(int16_t(weaponBuildUpList[i * 2]), weaponHave2);
                if (CompareBuildUpModelData2(weaponHave2, weaponHave))
                    weaponBuildUpList[i * 2 + 1] = 1;
                else
                    weaponBuildUpList[i * 2 + 1] = 0;
                i++;
            }
            i2++;
        }
    }

    // CMenuItemStep::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x235650, "Initialize__13CMenuItemStepFv", void, CMenuItemStep_Initialize, (Pointer<CMenuItemStep> self))
    {
        self->frames = 0;
        self->half08 = -1;
        self->word04 = -1;
        self->stepOn = 1;
        self->pendingSteps = 0;
        for (int i = 0; turn(i < 4); i++)
            *Pointer<uint16_t>(i * 2 + self.address + 16) = 0;
        for (int i = 0; turn(i < 4); i++)
        {
            *AddressOf(self, gap010[i * 2 + 8]).as<uint16_t>() = 65535;
            *AddressOf(self, gap010[i * 2 + 16]).as<uint16_t>() = 65535;
        }
    }

    // CMenuItemStep::LoopStep(int): a leaf (no calls).
    DC_FUNCTION(0x2356d0, "LoopStep__13CMenuItemStepFi", void, CMenuItemStep_LoopStep, (Pointer<CMenuItemStep> self, int frames))
    {
        if (!self->stepOn)
            return;
        if (frames < 0)
            frames = 60;
        self->frames++;
        if (self->frames < frames)
            return;
        self->pendingSteps++;
        self->frames = 0;
    }

    // AttachMentValuePlus(ATTACH_LIST *, ATTACH_LIST *, float): it calls GetWeaponData, fptosi.
    DC_FUNCTION(0x235a10, "AttachMentValuePlus__FP11ATTACH_LISTP11ATTACH_LISTf", void, AttachMentValuePlus, (Pointer<AttachList> attachList, Pointer<AttachList> attachList2, Float a2))
    {
        Frame<0x80> frame;
        Pointer<AttachMentValuePlusFrame> attachMentValuePlusFrame(frame + 0x0);
        Pointer<WeaponData> weaponData = GetWeaponData(attachList->weaponId);
        copyBytes(AddressOf(attachMentValuePlusFrame, caps[0]), 0x295840, 16);
        if (weaponData)
        {
            attachMentValuePlusFrame->caps[0] = weaponData->attackMax;
            attachMentValuePlusFrame->caps[3] = weaponData->magicMax;
        }
        for (int cap = 0; turn(cap < 4); cap++)
        {
            int n = int16_t(fptosi(Float(attachList2->values[cap]) * a2));
            int caps = attachList->values[cap] + n;
            if (caps >= attachMentValuePlusFrame->caps[cap])
                attachList->values[cap] = *AddressOf(attachMentValuePlusFrame, caps[cap]).as<uint16_t>();
            else
                attachList->values[cap] = caps;
        }
        for (int element = 0; turn(element < 5); element++)
        {
            int elements = attachList->elements[element] + fptosi(Float(attachList2->elements[element]) * a2);
            if (elements >= 99)
                attachList->elements[element] = 99;
            else
                attachList->elements[element] = elements;
        }
        for (int vsValue = 0; turn(vsValue < 10); vsValue++)
        {
            int vsValues = attachList->vsValues[vsValue] + fptosi(Float(attachList2->vsValues[vsValue]) * a2);
            if (vsValues >= 99)
                attachList->vsValues[vsValue] = 99;
            else
                attachList->vsValues[vsValue] = vsValues;
        }
    }

    // WeaponLevelUpValueCalc(WEAPON_HAVE *, WEAPON_HAVE *, int, int): it calls memset, GetWeaponData,
    // AttachMentValuePlus, memcpy, rand.
    DC_FUNCTION(0x235c00, "WeaponLevelUpValueCalc__FP11WEAPON_HAVEP11WEAPON_HAVEii", void, WeaponLevelUpValueCalc, (Pointer<WeaponHave> weaponHave, Pointer<WeaponHave> weaponHave2, int a2, int a3))
    {
        Frame<0xc0> frame;
        Pointer<WeaponLevelUpValueCalcFrame> weaponLevelUpValueCalcFrame(frame + 0x0);
        if (!weaponHave)
            return;
        memset(AddressOf(weaponLevelUpValueCalcFrame, total), 0, 32);
        memset(weaponHave2, 0, 248);
        int i = 0;
        int statusFlags = 1 | weaponHave->statusFlags;
        Pointer<WeaponData> weaponData = GetWeaponData(weaponHave->weaponId);
        int n = 0;
        for (;;)
        {
            if (n >= a2)
            {
                weaponHave2->statusFlags |= statusFlags;
                weaponHave2->starTotal += i;
                return;
            }
            loopTurned();
            for (int attachByte = 0; turn(attachByte < 6); attachByte++)
            {
                if (weaponData->slots[attachByte] > 0 && weaponHave->attach[attachByte].itemId >= 81)
                {
                    Float f = 1.0f;
                    if (weaponHave->attachBytes[attachByte] == 3)
                        f = 2.0f;
                    AttachMentValuePlus(AddressOf(weaponLevelUpValueCalcFrame, total), AddressOf(weaponHave, attach[attachByte]), f);
                    if (weaponHave->attach[attachByte].itemId == 90)
                    {
                        i++;
                        int statusFlags2 = weaponHave->attach[attachByte].statusFlags;
                        if (statusFlags2 && statusFlags2 != 1)
                            statusFlags = statusFlags | statusFlags2;
                    }
                }
            }
            memset(AddressOf(weaponHave2, attach[0]), 0, 192);
            memcpy(weaponHave2, weaponHave, 248);
            weaponHave2->attack += weaponLevelUpValueCalcFrame->total.values[0] + 1;
            int attackMax = weaponData->attackMax;
            if (attackMax < weaponHave2->attack)
                weaponHave2->attack = attackMax;
            weaponHave2->endurance += weaponLevelUpValueCalcFrame->total.values[1] + 1;
            if (weaponHave2->endurance >= 99)
                weaponHave2->endurance = 99;
            weaponHave2->speed += weaponLevelUpValueCalcFrame->total.values[2] + 1;
            if (weaponHave2->speed >= 99)
                weaponHave2->speed = 99;
            weaponHave2->magic += weaponLevelUpValueCalcFrame->total.values[3] + 1;
            int magicMax = weaponData->magicMax;
            if (weaponHave2->magic >= magicMax)
                weaponHave2->magic = magicMax;
            for (int elementValue = 0; turn(elementValue < 5); elementValue++)
            {
                int elementValues = weaponHave2->elementValues[elementValue] + weaponLevelUpValueCalcFrame->total.elements[elementValue];
                if (elementValues >= 99)
                    weaponHave2->elementValues[elementValue] = 99;
                else
                    weaponHave2->elementValues[elementValue] = elementValues;
            }
            int vsValue;
            for (vsValue = 0; turn(vsValue < 10); vsValue++)
            {
                int vsValues = weaponHave2->vsValues[vsValue] + weaponLevelUpValueCalcFrame->total.vsValues[vsValue];
                if (vsValues >= 99)
                    weaponHave2->vsValues[vsValue] = 99;
                else
                    weaponHave2->vsValues[vsValue] = vsValues;
            }
            int n2 = rand();
            weaponHave2->maxWhp = weaponHave->maxWhp + 1 + n2 % 3;
            if (weaponHave2->maxWhp >= 100)
                weaponHave2->maxWhp = 99;
            int flag = 0;
            for (int attachByte = 0; turn(attachByte < 6); attachByte++)
            {
                int slots = weaponData->slots[attachByte];
                if (slots > 0 && slots != 2)
                {
                    if (flag)
                        weaponHave2->attachBytes[attachByte] = 0;
                    else if (rand() % 50 == 5)
                    {
                        weaponHave2->attachBytes[attachByte] = 3;
                        flag = 1;
                    }
                    else
                        weaponHave2->attachBytes[attachByte] = 0;
                }
            }
            n = vsValue + 1;
        }
    }

    // CMenuIconAutoGet::IsMoveIcon(): a leaf (no calls).
    DC_FUNCTION(0x2380b0, "IsMoveIcon__16CMenuIconAutoGetFv", int, CMenuIconAutoGet_IsMoveIcon, (Pointer<CMenuIconAutoGet> self))
    {
        int flag = 0;
        for (int icon = 0; turn(icon < 3); icon++)
        {
            if (self->icons[icon].item > 0)
                flag = 1;
        }
        return flag;
    }

    // CMenuIconAutoGet::IsSameItem(int): a leaf (no calls).
    DC_FUNCTION(0x2380f0, "IsSameItem__16CMenuIconAutoGetFi", int, CMenuIconAutoGet_IsSameItem, (Pointer<CMenuIconAutoGet> self, int item))
    {
        int i = 0;
        for (int icon = 0; turn(icon < 3); icon++)
        {
            if (item == self->icons[icon].item)
                i++;
        }
        return i;
    }

    // CMenuIconAutoGet::GetMoveIconGole(int, int): a leaf (no calls).
    DC_FUNCTION(0x238130, "GetMoveIconGole__16CMenuIconAutoGetFii", int, CMenuIconAutoGet_GetMoveIconGole, (Pointer<CMenuIconAutoGet> self, int target, int item))
    {
        int i = 0;
        for (int icon = 0; turn(icon < 3); icon++)
        {
            if (target == self->icons[icon].target && item == self->icons[icon].item)
                i++;
        }
        return i;
    }

    // CMenuIconAutoGet::GetSpace(): a leaf (no calls).
    DC_FUNCTION(0x238180, "GetSpace__16CMenuIconAutoGetFv", int, CMenuIconAutoGet_GetSpace, (Pointer<CMenuIconAutoGet> self))
    {
        for (int icon = 0; turn(icon < 3); icon++)
        {
            if (self->icons[icon].item < 81)
                return icon;
        }
        return -1;
    }

    // GetFontLRTumeW(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x23c880, "GetFontLRTumeW__Fiii", int, GetFontLRTumeW, (int a0, int a1, int a2))
    {
        int n = 0;
        if (a2 >= 162 && a2 < 256)
            n = int8_t(*Pointer<uint8_t>(a2 * 2 + 0x295dac));
        if (a0 - 1 < 0)
            return n;
        if (a2 < 162)
            return n;
        if (a2 < 256)
            return n + int8_t(*Pointer<uint8_t>(a2 * 2 + 0x295dad));
        return n;
    }

    // CharaSelectNameDraw2(int, int, short *, CTexture **, int): it calls GetFontLRTumeW, GetNameTextureInfo,
    // DrawMenu2DSprite.
    DC_FUNCTION(0x23c900, "CharaSelectNameDraw2__FiiPsPP8CTexturei", void, CharaSelectNameDraw2, (int a0, int y, Pointer<int16_t> a2, int a3, int alpha))
    {
        Frame<0xf0> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<int> out(frame + 0xe8);
        Pointer<int> out2(frame + 0xec);
        uint32_t n = a3;
        if (!a2)
            return;
        int i;
        for (i = 9; turn(!a2[i] && i > 0); i--)
        {
        }
        int flag = 0;
        int n2 = i + 1;
        int i2 = n2 * 22;
        if (i2 >= 176)
            flag = 1;
        int i3 = 0;
        for (int i4 = i; turn(i4 >= 0); i4--)
            i3 += GetFontLRTumeW(i4, a2[i4 - 1], a2[i4]);
        if (flag)
            i2 -= i3;
        int x = a0 + 68 + (i2 >> 1) - ((i2 / (i + 1)) >> 1);
        while (turn(i >= 0))
        {
            Pointer<CTexture> nameTextureInfo = GetNameTextureInfo(n, a2[i], out, out2);
            int y2 = *out2;
            *intRect = {*out, y2, 22, 23};
            DrawMenu2DSprite2(nameTextureInfo, Rect(x + 2, y + 2, 22, 21), intRect, 10, 10, 10, alpha);
            DrawMenu2DSprite(nameTextureInfo, Rect(x, y, 22, 21), intRect, alpha);
            int fontLRTumeW = 0;
            if (i >= 0 && flag == 1)
                fontLRTumeW = GetFontLRTumeW(i, a2[i - 1], a2[i]);
            x -= 20 - fontLRTumeW;
            i--;
        }
    }

    // DrawSaveBoardCharaName2(int, int, short *, CTexture **, spRGBA, spRGBA): it calls GetFontLRTumeW,
    // GetNameTextureInfo, DrawMenu2DSprite.
    DC_FUNCTION(0x23cb50, "DrawSaveBoardCharaName2__FiiPsPP8CTexture6spRGBA6spRGBA", void, DrawSaveBoardCharaName2, (int a0, int y, Pointer<int16_t> a2, int a3, Pointer<SpriteRgba> spriteRgba, Pointer<SpriteRgba> spriteRgba2))
    {
        Frame<0xf0> frame;
        Pointer<DrawSaveBoardCharaName2Frame> drawSaveBoardCharaName2Frame(frame + 0x0);
        Pointer<SpriteRgba> spriteRgba3(frame + 0xa8);
        Pointer<SpriteRgba> spriteRgba4(frame + 0xac);
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<SpriteRgba> spriteRgba5(frame + 0xe0);
        Pointer<SpriteRgba> spriteRgba6(frame + 0xe4);
        *spriteRgba3.as<uint32_t>() = spriteRgba.address;
        *spriteRgba4.as<uint32_t>() = spriteRgba2.address;
        *spriteRgba5 = *Pointer<SpriteRgba>(0x2a2208 /* "\n\n\n" */);
        drawSaveBoardCharaName2Frame->shadow.alpha = drawSaveBoardCharaName2Frame->colour.alpha;
        *spriteRgba6 = *Pointer<SpriteRgba>(0x2a220c /* "\n\n\n" */);
        drawSaveBoardCharaName2Frame->shadow2.alpha = drawSaveBoardCharaName2Frame->colour2.alpha;
        int i;
        for (i = 9; turn(!a2[i] && i > 0); i--)
        {
        }
        int flag = 0;
        int n = i + 1;
        int i2 = n * 22;
        if (i2 >= 176)
            flag = 1;
        int i3 = 0;
        for (int i4 = i; turn(i4 >= 0); i4--)
            i3 += GetFontLRTumeW(i4, a2[i4 - 1], a2[i4]);
        if (flag == 1)
            i2 -= i3;
        int x = a0 + 54 + (i2 >> 1) - ((i2 / (i + 1)) >> 1);
        while (turn(i >= 0))
        {
            Pointer<CTexture> nameTextureInfo = GetNameTextureInfo(a3, a2[i], AddressOf(drawSaveBoardCharaName2Frame, texX), AddressOf(drawSaveBoardCharaName2Frame, texY));
            int texY = drawSaveBoardCharaName2Frame->texY;
            *intRect = {drawSaveBoardCharaName2Frame->texX, texY, 22, 23};
            DrawMenu2DSprite3(nameTextureInfo, Rect(x + 2, y + 2, 22, 21), intRect, spriteRgba5, spriteRgba5, spriteRgba6, spriteRgba6);
            DrawMenu2DSprite3(nameTextureInfo, Rect(x, y, 22, 21), intRect, spriteRgba3, spriteRgba3, spriteRgba4, spriteRgba4);
            int fontLRTumeW = 0;
            if (i >= 0 && flag == 1)
                fontLRTumeW = GetFontLRTumeW(i, a2[i - 1], a2[i]);
            x -= 20 - fontLRTumeW;
            i--;
        }
    }
}
