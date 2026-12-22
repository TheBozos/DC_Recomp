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
        int n = a0 + GetFishMardanGarayanNum();
        if (n < 0)
            n = 0;
        if (n >= 10001)
            n = 10000;
        CSaveData_SetGameIntFlag(world().saveDataPtr, 20, n);
        printf(int(0x29d3e0), int(GetFishMardanGarayanNum()), n);
    }

    // void ClearFishMardanGarayanNum(): the Mardan Garayan fish count cleared.
    DC_FUNCTION(0x1f1370, "ClearFishMardanGarayanNum__Fv", void, ClearFishMardanGarayanNum, ())
    {
        CSaveData_SetGameIntFlag(world().saveDataPtr, 20, 0);
    }

    // int GetFishingRankData(int): a fishing rank (GetFishingRank).
    DC_FUNCTION(0x1f2e50, "GetFishingRankData__Fi", int, GetFishingRankData, (int a0))
    {
        return CSaveData_GetFishingRank(world().saveDataPtr, a0);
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
        int n = 1;
        for (int i = 0; turn(i < 12); i++)
        {
            if (!CSaveData_GetGameFlag(w.saveDataPtr, i + 230))
                n = 0;
        }
        return n;
    }

    // int GetGameFlagForManualMenu(): whether the manual menu shows (an item in the dungeon status).
    DC_FUNCTION(0x233560, "GetGameFlagForManualMenu__Fv", int, GetGameFlagForManualMenu, ())
    {
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        if (!dngStatus)
            return 1;
        int n = 0;
        if (CDngStatusData_SearchItemIndexNo(dngStatus, 253) >= 0)
            n = 1;
        return n;
    }

    // int AlreadyPeopleTalk(int, int): whether an NPC talked (GetGrdNPCData).
    DC_FUNCTION(0x2185a0, "AlreadyPeopleTalk__Fii", int, AlreadyPeopleTalk, (int a0, int a1))
    {
        World &w = world();
        Pointer<SaveGrdNpc> grdNPCData(CSaveData_GetGrdNPCData(w.saveDataPtr, a0, a1 - 40));
        if (grdNPCData && a1 - 40 >= 0)
            return grdNPCData->talkMes;
        return 1;
    }

    // int AtraTipCanDisplay(EDIT_CHIP_ATTACH_DATA *): whether an Atla tip can show (GetGrdNPCData).
    DC_FUNCTION(0x2188e0, "AtraTipCanDisplay__FP21EDIT_CHIP_ATTACH_DATA", int, AtraTipCanDisplay, (Pointer<EditChipAttachment> a0))
    {
        World &w = world();
        if (!a0)
            return 1;
        if (a0->chipNo >= 40)
            return 1;
        int npcNo = a0->npcNo;
        if (npcNo < 0)
            return 1;
        Pointer<SaveGrdNpc> grdNPCData(CSaveData_GetGrdNPCData(w.saveDataPtr, menuAtoraSel().village, npcNo));
        if (!(grdNPCData->flags & 2))
            return 0;
        return 1;
    }

    // int GetAtraMsgNo(int, int): an Atla's message number (its edit data, an int flag).
    DC_FUNCTION(0x218cc0, "GetAtraMsgNo__Fii", int, GetAtraMsgNo, (int a0, int a1))
    {
        if (a1 < 0 || a1 >= 100)
            return 999;
        int editAtraData = GetEditAtraData(a0, a1);
        int n = a0 * 5;
        int i = *Pointer<uint32_t>(editAtraData + 4) + (n * 40 + 1000);
        if (a0 == 2 && a1 == 1)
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
    DC_FUNCTION(0x23cde0, "GetMsgLengthCharaName__Fi", int, GetMsgLengthCharaName, (int a0))
    {
        if (a0 < 0 || a0 >= 6)
            return 0;
        int charaName = CSaveData_GetCharaName(world().saveDataPtr, a0);
        int i;
        for (i = 0; turn(*Pointer<uint16_t>(charaName) && i < 10); i++)
            charaName += 2;
        return i;
    }

    // int ClsMes::GetNameLen(int): a character's name length for the messages (GetCharaName).
    DC_FUNCTION(0x14cbd0, "GetNameLen__6ClsMesFi", int, ClsMes_GetNameLen, (int self, int a1))
    {
        if (a1 < 0)
            return -1;
        if (a1 >= 6)
            return -1;
        int charaName = CSaveData_GetCharaName(world().saveDataPtr, a1);
        for (int i = 0; turn(i < 11); i++)
        {
            if (!*Pointer<uint16_t>(charaName + i * 2))
                return i;
        }
        return -1;
    }

    // void EdClearItemOverFlag(): the dungeon status's item-over flag cleared.
    DC_FUNCTION(0x173240, "EdClearItemOverFlag__Fv", void, EdClearItemOverFlag, ())
    {
        Pointer<CDngStatusData>(CSaveData_GetDngStatus(world().saveDataPtr))->stockFull = 0;
    }

    // int EdCheckItem(int): an item's index in the dungeon status (SearchItemIndexNo), -1 if none.
    DC_FUNCTION(0x173270, "EdCheckItem__Fi", int, EdCheckItem, (int a0))
    {
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int convertItemNo = ConvertItemNo(a0);
        if (convertItemNo >= 0)
            return CDngStatusData_SearchItemIndexNo(dngStatus, convertItemNo);
        return -1;
    }

    // int EdCheckGetItem(int): whether an item can be got (CheckItemGet).
    DC_FUNCTION(0x1732e0, "EdCheckGetItem__Fi", int, EdCheckGetItem, (int a0))
    {
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int convertItemNo = ConvertItemNo(a0);
        if (convertItemNo >= 0)
            return CDngStatusData_CheckItemGet(dngStatus, convertItemNo);
        return 0;
    }

    // void EdGetItem(int, int, int): an item got (CDngStatusData::GetItem).
    DC_FUNCTION(0x1730a0, "EdGetItem__Fiii", void, EdGetItem, (int a0, int a1, int a2))
    {
        int n = a1;
        if (n < 0)
            n = 1;
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int convertItemNo = ConvertItemNo(a0);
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
        World &w = world();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        int packSize = dngStatus->packSize;
        int n = packSize + a0;
        if (n < 0)
            n = 0;
        if (n >= 101)
            n = 100;
        for (;;)
        {
            if (packSize >= n)
            {
                dngStatus->packSize = n;
                return n;
            }
            loopTurned();
            dngStatus->items[packSize] = -1;
            packSize++;
        }
    }

    // int PlayerAllItemCheck(int): an item's count over the bag and the stock (SearchItemIndexNo, SearchItem).
    DC_FUNCTION(0x225530, "PlayerAllItemCheck__Fi", int, PlayerAllItemCheck, (int a0))
    {
        World &w = world();
        int dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
        int stockItem = CSaveData_GetStockItem(w.saveDataPtr);
        int n = 0;
        if (CDngStatusData_SearchItemIndexNo(dngStatus, a0) >= 0)
            n = 1;
        if (CStockItem_SearchItem(stockItem, a0))
            return 1;
        return n;
    }

    // void EquipDefaultWeapon(int): a character's default weapon equipped (GetDefaultWeaponNo).
    DC_FUNCTION(0x20bfb0, "EquipDefaultWeapon__Fi", void, EquipDefaultWeapon, (int a0))
    {
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int defaultWeaponNo = GetDefaultWeaponNo(a0);
        for (int i = 0; turn(i < 10); i++)
        {
            int weaponId = Pointer<WeaponHave>(dngStatus + a0 * 2728 + 17676 + i * 248)->weaponId;
            if (defaultWeaponNo == weaponId || defaultWeaponNo + 1 == weaponId)
            {
                Pointer<CDngStatusData>(a0 + dngStatus)->weaponSlots[0] = i;
                return;
            }
        }
    }

    // void SetWeaponAttachStatus(WEAPON_HAVE *): a weapon's values with its attachments (WeaponAllValueSet).
    DC_FUNCTION(0x225aa0, "SetWeaponAttachStatus__FP11WEAPON_HAVE", void, SetWeaponAttachStatus, (int a0))
    {
        World &w = world();
        if (!a0)
            return;
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        if (!dngStatus)
        {
            printf(int(0x29ee50 /* "cdng is NULL!!!!\n" */));
            return;
        }
        int chara2 = dngStatus->chara;
        int weaponSlots = Pointer<CDngStatusData>(chara2 + dngStatus.address)->weaponSlots[0];
        int n = int(AddressOf(dngStatus, charaWeapons[chara2].weapons[weaponSlots]).address);
        if (!n)
        {
            printf(int(0x29ee70 /* "actwep is NULL\n" */), chara2);
            return;
        }
        WeaponAllValueSet(n, a0, 0);
    }

    // void EdDeleteE05RoboParts(): the E05 robot parts taken from the edit parts info.
    DC_FUNCTION(0x17ecf0, "EdDeleteE05RoboParts__Fv", void, EdDeleteE05RoboParts, ())
    {
        Frame<0x30> frame;
        World &w = world();
        for (int i = 0; turn(i < 14); i++)
        {
            Pointer<SavePartInfo> editPartsInfo2(CSaveData_GetEditPartsInfo(w.saveDataPtr, 4, i));
            if (editPartsInfo2)
            {
                editPartsInfo2->inUse = 0;
                editPartsInfo2->placedCount = 0;
                editPartsInfo2->totalCount = 0;
            }
        }
        int elemData = CSaveData_GetElemData(w.saveDataPtr, 4);
        if (elemData)
        {
            for (int i = 0; turn(i < 128); i++)
            {
                *Pointer<uint16_t>(elemData) = 65535;
                elemData += 2;
            }
        }
        int parts2 = CSaveData_GetParts(w.saveDataPtr, 4, frame + 0x2c);
        int i = 0;
        while (turn(i < int(*Pointer<uint32_t>(frame + 0x2c))))
        {
            *Pointer<uint16_t>(parts2) = 65535;
            i++;
            parts2 += 16;
        }
    }

    // void EdSetMapFlag(int, int): a map flag set (SetMapFlag, with the map number).
    DC_FUNCTION(0x178090, "EdSetMapFlag__Fii", void, EdSetMapFlag, (int a0, int a1))
    {
        World &w = world();
        if (a0 <= 0)
            return;
        CSaveData_SetMapFlag(w.saveDataPtr, w.mapNo, a0, a1);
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
        World &w = world();
        commonMenuMes3().maxRows = 3;
        commonMenuMes3().shiftPunct = 0;
        commonMenuMes3().cellW = 11;
        atoraNameMes().fitToText = 0;
        atoraNameMes().anchorMode = -1;
        Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
        if (menuCursor->reset)
            return;
        menuCursor->cursor[0] = itemMenuMode().boardCursor;
        menuCursor->screen[0] = uint16_t(itemMenuMode().mode);
        menuCursor->itemCategory = itemMenuMode().itemCategory;
    }

    // void ExitAtoraSelect(): the Atla select left (its menu cursor kept, the message back).
    DC_FUNCTION(0x21a890, "ExitAtoraSelect__Fv", void, ExitAtoraSelect, ())
    {
        World &w = world();
        Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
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
        int saveData = w.saveDataPtr.address;
        if (!saveData)
            return;
        if (shopMenu().shopId != 1)
            return;
        if (CSaveData_GetGameFlag(saveData, 200))
            return;
        int dngStatus = CSaveData_GetDngStatus(w.saveDataPtr);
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
        Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr))->cardSlot = slot;
        w.saveMenu.step = 10;
        ComMenuSePlay(1);
        return 1;
    }

    // void NameDefaultSet(int): a character's default name set (by the language).
    DC_FUNCTION(0x23c770, "NameDefaultSet__Fi", void, NameDefaultSet, (int a0))
    {
        Frame<0x3d0> frame;
        World &w = world();
        int menuLangFlag = GetMenuLangFlag();
        int i = 0x295b50;
        int i2 = frame + 0x30;
        int i3 = 57;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f2.bits;
        Pointer<SaveCharaName> charaName(CSaveData_GetCharaName(w.saveDataPtr, a0));
        int i4 = 0;
        for (;;)
        {
            int n = int16_t(*Pointer<uint16_t>(i4 * 2 + (a0 * 22 + (menuLangFlag * 132 + (frame + 0))) + 48));
            if (!n || i4 >= 10)
                break;
            loopTurned();
            charaName->text[i4] = n;
            i4++;
        }
        w.nameSelect.length = i4;
        while (turn(i4 < 32))
        {
            charaName->text[i4] = 0;
            i4++;
        }
    }

    // int SetAndGetNameRegistTbl(int): a character's name in the name entry's table (NameRegistCodeJtoE).
    DC_FUNCTION(0x14e580, "SetAndGetNameRegistTbl__Fi", int, SetAndGetNameRegistTbl, (int a0))
    {
        World &w = world();
        if (a0 < 0)
            return 0;
        if (a0 >= 6)
            return 0;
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
        return (NameRegistTbl + a0 * 11).address;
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
        World &w = world();
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        Float f2;
        if (configData->messageSpeed)
            f2 = 0.6f;
        else
            f2 = 0.3f;
        editMes1().maxCols = 21;
        editMes1().maxRows = 4;
        editMes1().textSpeed = f2;
        editMes1().textSpeedNormal = f2;
        editMes1().fontTexture = 26;
        editMes1().frameStyle = 0;
        editMes1().endCursor = 0;
        editMes1().centerText = 1;
        editMes1().fadeStep = 0.1f;
        editMes1().endCursor = 1;
        editEventMes1().maxCols = 21;
        editEventMes1().maxRows = 4;
        editEventMes1().textSpeed = f2;
        editEventMes1().textSpeedNormal = f2;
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
    DC_FUNCTION(0x2101d0, "GetNumHowManyItemsHave__Fi", int, GetNumHowManyItemsHave, (int a0))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return 0;
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        if (!dngStatus)
            return 0;
        int i = 0;
        if (commonItemInfo->kind == 2)
        {
            Pointer<WeaponData> weaponData(GetWeaponData(a0));
            if (weaponData)
            {
                Pointer<WeaponHave> weaponHave(dngStatus + weaponData->owner * 2728 + 17676);
                for (int i2 = 0; turn(i2 < 10); i2++)
                {
                    if (a0 == weaponHave[i2].weaponId)
                        i++;
                }
            }
        }
        return i;
    }

    // int GetNowModeMaxNum(int, int *): the bag's capacity in a mode.
    DC_FUNCTION(0x232290, "GetNowModeMaxNum__FiPi", int, GetNowModeMaxNum, (int a0, int a1))
    {
        World &w = world();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        int i = 0;
        if (a0 == 2)
        {
            for (int i2 = 0; turn(i2 < 43); i2++)
            {
                if (dngStatus->attachStock[i2].itemId >= 81)
                    i++;
            }
            if (!a1)
                return i;
            if (i < 41)
                return i;
            *Pointer<uint32_t>(a1) = 1;
            return i;
        }
        if (a0 == 1)
        {
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                for (int i3 = 0; turn(i3 < 11); i3++)
                {
                    if (dngStatus->charaWeapons[i2].weapons[i3].weaponId >= 257)
                    {
                        i++;
                        if (i3 == 10 && a1)
                            *Pointer<uint32_t>(a1) = i2 + 1;
                    }
                }
            }
            return i;
        }
        if (a0)
            return 0;
        int i2 = 0;
        int packSize;
        for (;;)
        {
            packSize = dngStatus->packSize;
            if (i2 >= packSize + 3)
                break;
            loopTurned();
            if (dngStatus->items[i2] >= 132)
                i++;
            i2++;
        }
        for (int i3 = 0; turn(i3 < 3); i3++)
        {
            if (dngStatus->slotItems[i3] >= 132)
                i += dngStatus->slotCounts[i3];
        }
        if (!a1)
            return i;
        if (packSize >= i)
            return i;
        *Pointer<uint32_t>(a1) = 1;
        return i;
    }

    // int SetAttachMentValue(int, int, short, ATTACH_LIST *): an attachment's values from its data.
    DC_FUNCTION(0x225f50, "SetAttachMentValue__FiisP11ATTACH_LIST", void, SetAttachMentValue, (int a0, int a1, int a2, int a3))
    {
        World &w = world();
        int n = a2;
        if (a0 < 81 || a0 >= 132)
            return;
        Pointer<AttachList> attachList((a1 << 5) + CSaveData_GetDngStatus(w.saveDataPtr) + 34044);
        int attachData = GetAttachData(a0);
        int itemId = attachList->itemId;
        if (itemId < 81 || itemId >= 132)
            return;
        memset(attachList.address, 0, 32);
        attachList->itemId = itemId;
        memcpy(attachList.address, attachData, 32);
        if (int16_t(n) <= 0)
            n = 1;
        if (int16_t(n) >= 4)
            n = 3;
        if (itemId >= 91 && itemId < 95)
            Element(AttachList, values, itemId * 2 + attachList.address - 174) += n;
    }

    // int GetAtraTipNowHave(int, int): the Atla tips had (the element data, the edit parts info).
    DC_FUNCTION(0x22aa40, "GetAtraTipNowHave__Fii", int, GetAtraTipNowHave, (int a0, int a1))
    {
        World &w = world();
        int n = 0;
        if (a0 < 40)
        {
            Pointer<SavePartInfo> editPartsInfo2(CSaveData_GetEditPartsInfo(w.saveDataPtr, a1, a0));
            if (!editPartsInfo2)
                return 0;
            if (!editPartsInfo2->inUse)
                return 0;
            return 1;
        }
        int elemData = CSaveData_GetElemData(w.saveDataPtr, a1);
        int i = 0;
        while (turn(i < 128))
        {
            if (int16_t(*Pointer<uint16_t>(elemData)) == a0 - 40)
            {
                n = 1;
                break;
            }
            i++;
            elemData += 2;
        }
        if (n)
            return n;
        for (int i2 = 0; turn(i2 < 24); i2++)
        {
            Pointer<SavePartInfo> editPartsInfo2(CSaveData_GetEditPartsInfo(w.saveDataPtr, a1, i2));
            int editAtraPartsData = GetEditAtraPartsData(a1, i2);
            for (int i3 = 0; turn(i3 < 6); i3++)
            {
                int n2 = *Pointer<uint32_t>(editAtraPartsData + i3 * 28 + 20);
                if (n2 >= 0 && n2 == a0 - 40 && editPartsInfo2->piecesGot[i3])
                    n = 1;
            }
        }
        return n;
    }

    // int AtoraMsgNoGet(int, int, int): an Atla's message number (its chip and parts data, an int flag).
    DC_FUNCTION(0x218da0, "AtoraMsgNoGet__Fiii", int, AtoraMsgNoGet, (int a0, int a1, int a2))
    {
        Pointer<EditPartRecord> atoraInfo(SearchAtoraInfo(a1));
        if (!atoraInfo)
            return -1;
        int editAtraPartsData = GetEditAtraPartsData(a0, atoraInfo->partNo);
        if (!editAtraPartsData)
            return -1;
        int i;
        if (a2)
        {
            int editAtraChipData = GetEditAtraChipData(a0, *Pointer<uint32_t>(a2 * 28 + editAtraPartsData - 8));
            int editAtraPartsData2 = GetEditAtraPartsData(menuAtoraSel().village, atoraInfo->partNo);
            int n = a2 - 1;
            int n2 = editAtraPartsData2 + n * 28 + 20;
            int n3 = a0 * 5;
            i = *Pointer<uint32_t>(editAtraChipData + 4) + (n3 * 40 + 40);
            if (int(*Pointer<uint32_t>(a2 * 28 + editAtraPartsData - 8)) >= 40)
                i += 40;
            if (!Member(EditPartRecord, pieces[0].got, a2 * 32 + atoraInfo.address + 12))
                i += 60;
            int word04 = Member(EditPartRecord, pieces[0].word04, a2 * 32 + atoraInfo.address + 8);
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
                int n = a0 * 5;
                i = *Pointer<uint32_t>(editAtraPartsData + 12) + n * 40;
                if (a0 == 2 && partNo == 1)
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
    DC_FUNCTION(0x2381d0, "IconAutoMove__16CMenuIconAutoGetFv", void, CMenuIconAutoGet_IconAutoMove, (int self))
    {
        Frame<0x70> frame;
        Pointer<IconAutoMoveFrame> iconAutoMoveFrame(frame + 0x0);
        World &w = world();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        Float slot2X = asFloat(iconAutoGetSlotX().slot2X);
        *Pointer<uint64_t>(frame + 0x60) = *Pointer<uint64_t>(0x2959a0);
        iconAutoMoveFrame->slotXs[2] = slot2X.bits;
        for (int i = 0; turn(i < 3); i++)
        {
            if (Pointer<MenuIconMove>(i * 16 + self)->item > 0)
            {
                Float x4 = Pointer<MenuIconMove>(i * 16 + self)->x;
                Pointer<MenuIconMove>(i * 16 + self)->x = x4 + (Float(iconAutoMoveFrame->slotXs[Pointer<MenuIconMove>(i * 16 + self)->target]) - x4) / 4.0f;
                Float y4 = Pointer<MenuIconMove>(i * 16 + self)->y;
                Pointer<MenuIconMove>(i * 16 + self)->y = y4 + (105.0f - y4) / 4.0f;
                int target = Pointer<MenuIconMove>(i * 16 + self)->target;
                if (Pointer<MenuIconMove>(i * 16 + self)->x - Float(int(*Pointer<uint32_t>(target * 4 + iconAutoMoveFrame.address + 96))) < 4.0f)
                {
                    if (dngStatus->slotItems[target] <= 0)
                    {
                        dngStatus->slotItems[target] = uint16_t(Pointer<MenuIconMove>(i * 16 + self)->item);
                        dngStatus->slotCounts[target] = 1;
                        dngStatus->activeItemUses[target] = Pointer<MenuIconMove>(i * 16 + self)->uses;
                    }
                    else
                        dngStatus->slotCounts[target]++;
                    memset(i * 16 + self, -1, 16);
                }
            }
        }
    }

    // void CMenuItemStep::CheckItemVolume(): the items' volumes checked in the menu.
    DC_FUNCTION(0x235720, "CheckItemVolume__13CMenuItemStepFv", void, CMenuItemStep_CheckItemVolume, (Pointer<CMenuItemStep> self))
    {
        Frame<0x210> frame;
        Pointer<CheckItemVolumeFrame> checkItemVolumeFrame(frame + 0x0);
        int pendingSteps = self->pendingSteps;
        if (pendingSteps <= 0)
            return;
        memset(frame + 0x70, 0, 400);
        int n = CSaveData_GetDngStatus(world().saveDataPtr) + 17248;
        self->half0E = 0;
        for (int i = 0; turn(i < Member(CDngStatusData, packSize, uint32_t(n))); i++)
        {
            int items = Element(CDngStatusData, items, uint32_t(i * 2 + n + 14));
            if (items == 245 || items == 246 || items == 247)
            {
                *Pointer<Quad>(frame + 0x200) = *Pointer<Quad>(0x295830);
                int n2 = i / 5;
                if (n2)
                    Element(CheckItemVolumeFrame, guard, i * 4 + checkItemVolumeFrame.address + 92) += 100;
                if (n2 != Member(CDngStatusData, packSize, uint32_t(n)) / 5)
                    checkItemVolumeFrame->guard[i + 5] += 100;
                int n3 = i % 5;
                if (n3)
                    Element(CheckItemVolumeFrame, guard, i * 4 + checkItemVolumeFrame.address + 108) += 100;
                if (n3 != 4)
                    checkItemVolumeFrame->guard[i + 1] += 100;
                Element(CDngStatusData, itemCounts, uint32_t(i * 2 + n + 220)) -= pendingSteps;
                if (Element(CDngStatusData, itemCounts, uint32_t(i * 2 + n + 220)) <= 0)
                {
                    Element(CDngStatusData, items, uint32_t(i * 2 + n + 14))++;
                    int items2 = Element(CDngStatusData, items, uint32_t(i * 2 + n + 14));
                    if (items2 >= 248)
                        Element(CDngStatusData, items, uint32_t(i * 2 + n + 14)) = -1;
                    else
                    {
                        Pointer<UseItemData> itemData(GetItemData(items2));
                        Element(CDngStatusData, itemCounts, uint32_t(i * 2 + n + 220)) = uint16_t(itemData->amounts[0]);
                    }
                }
            }
        }
        for (int i = 0; turn(i < Member(CDngStatusData, packSize, uint32_t(n))); i++)
        {
            if (Element(CDngStatusData, items, uint32_t(i * 2 + n + 14)) == 226)
            {
                if (checkItemVolumeFrame->guard[i] >= 101)
                    checkItemVolumeFrame->guard[i] = 100;
                int fptosi2 = fptosi(Float(pendingSteps) * (100.0f - Float(checkItemVolumeFrame->guard[i])) / 100.0f);
                Element(CDngStatusData, itemCounts, uint32_t(i * 2 + n + 220)) -= fptosi2;
                if (Element(CDngStatusData, itemCounts, uint32_t(i * 2 + n + 220)) <= 0)
                    Element(CDngStatusData, items, uint32_t(i * 2 + n + 14))++;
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
            Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
            if (configData->damageNumbersA == 1)
                return;
        }
        int kind = self->kind;
        if (!kind || kind == -1)
        {
            Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
            if (configData->damageNumbersB == 1)
                return;
        }
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29bb18 /* "stayframe" */, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x29bb28 /* "itempack" */, -1);
        int frame2 = self->frame.address;
        if (frame2)
        {
            sceVu0CopyVector(vector.address, frame2 + 544);
            vector->x += self->posX;
            vector->y += self->posY;
            vector->z += self->posZ;
            vector->w = 1.0f;
        }
        else
            sceVu0CopyVector(vector.address, self.address);
        if (!MGRotTransPers2D(frame + 0x50, vector, 0))
            return;
        if (self->digit0 == -2)
        {
            int fptosi2 = fptosi(48.0f * sinf(self->digitRise0));
            intRect2->x = 0;
            intRect2->y = 128;
            intRect2->w = 72;
            intRect2->h = 24;
            int n = *Pointer<uint32_t>(frame + 0x54) - fptosi2 - 48;
            intRect->x = *Pointer<uint32_t>(frame + 0x50);
            intRect->y = n;
            intRect->w = 72;
            intRect->h = 24;
            set2DSprite3(0, texture22, intRect, intRect2, fptoui(self->alpha));
            return;
        }
        for (int i = 0; turn(i < 5); i++)
        {
            if (*Pointer<uint32_t>(i * 4 + self.address + 40) != 0xffffffff)
            {
                int fptosi2 = fptosi(48.0f * sinf(asFloat(*Pointer<uint32_t>(i * 4 + self.address + 20))));
                int digitHeight = self->digitHeight;
                int digitWidth = self->digitWidth;
                int digitV = self->digitV;
                intRect4->x = self->digitU + *Pointer<uint32_t>(i * 4 + self.address + 40) * digitWidth;
                intRect4->y = digitV;
                intRect4->w = digitWidth;
                intRect4->h = digitHeight;
                int digitHeight2 = self->digitHeight;
                int digitWidth2 = self->digitWidth;
                int n = *Pointer<uint32_t>(frame + 0x54) - fptosi2 - 48;
                intRect3->x = *Pointer<uint32_t>(frame + 0x50) - i * digitWidth2;
                intRect3->y = n;
                intRect3->w = digitWidth2;
                intRect3->h = digitHeight2;
                set2DSprite3(0, texture2, intRect3, intRect4, fptoui(self->alpha));
            }
        }
    }

    // int InitMenuOption(int, int, ...): the option menu set up: its config (menuOptionConfig), cursor, background.
    DC_FUNCTION(0x21e4d0, "InitMenuOption__FiiP1", void, InitMenuOption, (int a0, int a1, int a2))
    {
        World &w = world();
        if (!a2)
            a2 = w.readBuffer;
        int menuCalcBufAlignment = MenuCalcBufAlignment(a2);
        StartReadBG();
        if (LoadFileBGMenuData(0x29ead0 /* "option.pac" */, menuCalcBufAlignment) <= 0)
            return;
        optionMenu().helpOff = a0;
        optionMenu().textureBlock = a1;
        if (!optionMenu().helpOff)
        {
            CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
            CGamePad_MenuModeOn(GamePad, 120);
        }
        optionMenu().loaded = 0;
        optionMenu().mode = 1;
        optionMenu().timer = 0;
        optionMenu().cursor = 10;
        int n = optionMenu().cursor % 10;
        int n2 = n * 7;
        optionMenu().cursorX = Float(n2 * 10 + 316);
        int n3 = (optionMenu().cursor - 10) / 10;
        optionMenu().cursorY = Float(n3 * 30 + 90);
        optionMenu().tableX = 136.0f;
        w.menuOptionConfig = Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr));
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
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
            g_OptionMenu->backup[i] = *Pointer<uint32_t>(i * 4 + 0x1da8a64);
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
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
        menuCursor->reset = optionMenu().menuCursorFlag;
        if (menuCursor->reset)
            CMenuCursor_InitPos(menuCursor);
        w.menuOptionConfig->vibration = optionMenu().vibration;
        w.menuOptionConfig->messageSpeed = optionMenu().messageSpeed;
        w.menuOptionConfig->soundMode = optionMenu().soundMode;
        int n = 0;
        if (!w.menuOptionConfig->soundMode)
            n = 1;
        CSound_SetStereoMode(CSnd, n);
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
        int mode2 = w.saveMenu.mode;
        if (mode2 == 2)
        {
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
        }
        else if (mode2 != 1 && !mode2)
        {
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
            CGamePad_SetAutoRepeat(GamePad, 20480, 30, 9);
            CGamePad_MenuModeOn(GamePad, 120);
            if (w.saveMenu.newFile)
            {
                Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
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
    DC_FUNCTION(0x1f1410, "InitFishingExchange__FP1Pii", void, InitFishingExchange, (int a0, int a1, int a2))
    {
        World &w = world();
        w.fishMenu.buffer = edMenuBuffer().base + (edMenuBuffer().used << 4);
        w.fishMenu.buffer = MenuCalcBufAlignment(w.fishMenu.buffer);
        w.fishMenu.textureBlock = *Pointer<uint16_t>(a1);
        w.fishMenu.half02 = *Pointer<uint16_t>(a1 + 4);
        w.fishMenu.half10 = a2;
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
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29d160 /* "stayframe" */, -1);
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
    }

    // int SaveMenuKeyCheckMc(): the save menu's card check.
    DC_FUNCTION(0x221260, "SaveMenuKeyCheckMc__Fv", int, SaveMenuKeyCheckMc, ())
    {
        World &w = world();
        printf(int(0x29eb80 /* "check end !!\n" */));
        int slot = mcAccess().slot;
        w.saveMenu.message = 0;
        if (!g_McAccess->cards[slot].present)
        {
            printf(int(0x29eb90 /* "not \n" */));
            w.saveMenu.message = 14;
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            return 0;
        }
        if (Member(MemoryCardInfo, cardType, uint32_t(AddressOf(g_McAccess, cards[slot].type).address)) != 2)
        {
            printf(int(0x29eba0 /* "type is not PS2\n" */));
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
            Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
            w.saveMenu.slot = configData->cardSlot;
        }
        return 1;
    }

    // void CMemoryCardAccess::SetBuff(char *): the card's buffer filled from the save data (the config converted).
    DC_FUNCTION(0x213850, "SetBuff__17CMemoryCardAccessFPc", void, CMemoryCardAccess_SetBuff, (Pointer<CMemoryCardAccess> self, int a1))
    {
        self->saveImage = ((a1 >> 6) + 1) << 6;
        memcpy(self->saveImage, world().saveDataPtr.address, 0x131c0);
        CSaveData_ConvertConfig(self->saveImage, sys_config);
        int n = self->saveImage + 0x131c0;
        strcpy(n, int(AddressOf(self, gap01C[0]).address));
        self->checksums = n + 32;
        int saveImage = self->saveImage;
        int checksums = self->checksums;
        memset(checksums, 0, 1223);
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (uint32_t(i2) >= 0x131c0)
            {
                self->infoBuffer = Pointer<CSaveData>(((checksums >> 6) + 1) << 6);
                self->readBuffer = self->infoBuffer.address;
                return;
            }
            loopTurned();
            i = int8_t(i + int8_t(*Pointer<uint8_t>(saveImage)));
            saveImage++;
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
        int step2 = self->step;
        if (step2 == 3)
        {
            if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
        }
        else if (step2 != 2)
        {
            if (step2 != 1)
            {
                if (!step2)
                {
                    if (sceMcOpen(port, 1, int(AddressOf(self, gap01C[32]).address), 1))
                        return -1;
                    self->step++;
                }
            }
            else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
            {
                int command = mcSyncCommand->command;
                if (command != 2 || (command == 2 && mcSyncResult->result < 0))
                    return -1;
                self->fd = mcSyncResult->result;
                self->totalBytes = 64;
                memset(sys_config.address, 0, self->totalBytes + 64);
                sysConfig().lastSave0 = 1;
                self->doneBytes = 0;
                if (sceMcRead(self->fd, sys_config.address, self->totalBytes))
                    return -1;
                self->step++;
            }
        }
        else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
        return 0;
    }

    // int FishingExchangeKey(): the fishing exchange's keys: the list, the trade for an item or the Mardan sword.
    DC_FUNCTION(0x1f1880, "FishingExchangeKey__Fv", int, FishingExchangeKey, ())
    {
        World &w = world();
        int n = 0;
        ReadBG();
        int alreadyGetMardanWeapon = AlreadyGetMardanWeapon();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        int partySize = dngStatus->partySize;
        if (partySize <= 0)
            partySize = 1;
        int i = partySize + 25;
        int i2 = partySize + 22;
        if (alreadyGetMardanWeapon == 1)
        {
            i++;
            i2++;
        }
        int half16 = w.fishMenu.half16;
        if (half16 == 5)
        {
            if (CGamePad_Down(GamePad, 96))
            {
                w.fishMenu.half16 = 3;
                ComMenuSePlay(2);
            }
            int n2 = w.fishMenu.half06 + 203;
            if (commonMenuMes1().mesId != n2)
                ClsMes_MakeMesWin(CommonMenuMes1, n2);
        }
        else if (half16 == 4)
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
                int n2 = 1;
                Pointer<FishExchangeItem> exchangeItemList(GetExchangeItemList(w.fishMenu.half14));
                if (alreadyGetMardanWeapon == 1 && w.fishMenu.half14 == i)
                    exchangeItemList = Pointer<FishExchangeItem>(GetExchangeItemList(32));
                if (!exchangeItemList)
                {
                    ComMenuSePlay(2);
                    goto L1;
                }
                int points = exchangeItemList->points;
                if (w.fishMenu.word08 < points)
                    n2 = 0;
                if (w.fishMenu.half12)
                    ComMenuSePlay(2);
                else if (!n2)
                    ComMenuSePlay(2);
                else
                {
                    ComMenuSePlay(154);
                    int dngStatus2 = CSaveData_GetDngStatus(w.saveDataPtr);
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
                int n3 = w.fishMenu.half14 - w.fishMenu.half18;
                w.fishMenu.word0C = n3 * 34 + 126;
                w.fishMenu.half16 = 3;
            }
            else if (CGamePad_Down(GamePad, 32))
            {
                ComMenuSePlay(2);
                w.fishMenu.half16 = 3;
            }
            Pointer<FishExchangeItem> exchangeItemList(GetExchangeItemList(w.fishMenu.half14));
            if (alreadyGetMardanWeapon == 1 && w.fishMenu.half14 == i)
                exchangeItemList = Pointer<FishExchangeItem>(GetExchangeItemList(32));
            if (exchangeItemList)
            {
                Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(exchangeItemList->item));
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
        }
        else if (half16 != 3)
        {
            if (half16 != 1)
            {
                if (!half16)
                {
                    FishMenuTextureLoad();
                    w.fishMenu.word20++;
                    if (w.fishMenu.loaded && w.fishMenu.word20 >= 33)
                        w.fishMenu.half16 = 3;
                }
            }
            else
            {
                w.fishMenu.word20++;
                if (w.fishMenu.word20 >= 33)
                    n = 1;
            }
        }
        else
        {
            int half14 = w.fishMenu.half14;
            int half18 = w.fishMenu.half18;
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
                int half182 = w.fishMenu.half18;
                if (w.fishMenu.half14 < half182)
                    w.fishMenu.half18 = half182 - 1;
                if (w.fishMenu.half18 < 0)
                {
                    w.fishMenu.half18 = 0;
                    w.fishMenu.half14 = 0;
                }
            }
            if (CGamePad_Down(GamePad, 16384))
            {
                w.fishMenu.half14++;
                if (i < w.fishMenu.half14)
                    w.fishMenu.half14 = i;
                int half182 = w.fishMenu.half18;
                if (half182 < w.fishMenu.half14 - 4)
                {
                    w.fishMenu.half18 = half182 + 1;
                    if (i2 < w.fishMenu.half18)
                        w.fishMenu.half18 = i2 - 1;
                }
            }
            if (i < w.fishMenu.half14)
                w.fishMenu.half14 = i;
            if (i2 < w.fishMenu.half18)
                w.fishMenu.half18 = i2 - 1;
            if (half14 != w.fishMenu.half14)
                ComMenuSePlay(0);
            Pointer<FishExchangeItem> exchangeItemList(GetExchangeItemList(w.fishMenu.half14));
            if (alreadyGetMardanWeapon == 1 && w.fishMenu.half14 == i)
                exchangeItemList = Pointer<FishExchangeItem>(GetExchangeItemList(32));
            if (exchangeItemList)
            {
                Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(exchangeItemList->item));
                if (commonItemInfo)
                {
                    int n2 = commonItemInfo->message + 500;
                    if (commonMenuMes2().mesId != n2)
                        ClsMes_MakeMesWin(CommonMenuMes2, n2);
                }
            }
            if (CGamePad_Down(GamePad, 64))
            {
                Pointer<CDngStatusData> dngStatus2(CSaveData_GetDngStatus(w.saveDataPtr));
                int n2 = 0;
                int whatIsKindofItem = WhatIsKindofItem(exchangeItemList->item);
                int i3 = 0;
                if (whatIsKindofItem == 2)
                {
                    int i4 = 0;
                    while (turn(i3 < 40))
                    {
                        if (dngStatus2->attachStock[i3].itemId >= 81)
                            i4++;
                        i3++;
                    }
                    if (i4 >= 40)
                        n2 = 1;
                }
                else if (whatIsKindofItem != 1)
                {
                    if (!whatIsKindofItem)
                    {
                        for (int i4 = 0; turn(i4 < 3); i4++)
                            i3 += dngStatus2->slotCounts[i4];
                        int i4 = 0;
                        int packSize;
                        for (;;)
                        {
                            packSize = dngStatus2->packSize;
                            if (i4 >= packSize)
                                break;
                            loopTurned();
                            if (dngStatus2->items[i4] >= 132)
                                i3++;
                            i4++;
                        }
                        if (i3 >= packSize)
                            n2 = 1;
                    }
                }
                else
                {
                    int whoIsWeaponEquip = WhoIsWeaponEquip(exchangeItemList->item);
                    int i4 = 0;
                    for (int i5 = 0; turn(i5 < 10); i5++)
                    {
                        if (dngStatus2->charaWeapons[whoIsWeaponEquip].weapons[i5].weaponId >= 257)
                            i4++;
                    }
                    if (i4 >= 10)
                        n2 = 1;
                }
                if (w.fishMenu.word08 < exchangeItemList->points)
                {
                    w.fishMenu.half16 = 5;
                    w.fishMenu.half06 = 14;
                    ComMenuSePlay(2);
                }
                else if (n2)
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
            int half182 = w.fishMenu.half18;
            if (half18 != half182)
            {
                Pointer<FishExchangeItem> exchangeItemList2(GetExchangeItemList(half182));
                for (int i3 = 0; turn(i3 < 5); i3++)
                {
                    if (alreadyGetMardanWeapon == 1)
                    {
                        int half142 = w.fishMenu.half14;
                        if (half142 == w.fishMenu.half18 + i3 && half142 == i)
                            exchangeItemList2 = Pointer<FishExchangeItem>(GetExchangeItemList(32));
                    }
                    if (!exchangeItemList2)
                        printf(int(0x29d450 /* "getinfo is NULL\n" */));
                    else
                    {
                        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(exchangeItemList2->item));
                        if (commonItemInfo)
                        {
                            AtoraNameMes->textVars[i3] = commonItemInfo->message + 100;
                            exchangeItemList2 = Pointer<FishExchangeItem>(exchangeItemList2.address + 4);
                        }
                    }
                }
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(AtoraNameMes, 200);
            }
        }
    L1:
        w.cursorVibeCnt++;
        if (w.cursorVibeCnt < 0x66ff300)
            return n;
        w.cursorVibeCnt = 0;
        return n;
    }

    // int CMemoryCardAccess::LoadFromMc(int): a save read from the card into the save data (its version checked).
    DC_FUNCTION(0x216240, "LoadFromMc__17CMemoryCardAccessFi", int, CMemoryCardAccess_LoadFromMc, (Pointer<CMemoryCardAccess> self, int a1))
    {
        Frame<0x120> frame;
        Pointer<McSyncResult> mcSyncResult(frame + 0x118);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x11c);
        World &w = world();
        int step2 = self->step;
        if (step2 != 3)
        {
            if (step2 != 2)
            {
                if (step2 != 1)
                {
                    if (!step2)
                    {
                        strcpy(frame + 0x50, int(AddressOf(self, gap01C[64]).address));
                        strcat(frame + 0x50, 0x29e6a8 /* "%d" */);
                        sprintf(int(frame + 0x50), int(frame + 0x50), a1);
                        if (sceMcOpen(self->port, 1, frame + 0x50, 1))
                            return -1;
                        self->step++;
                    }
                }
                else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
                {
                    int command = mcSyncCommand->command;
                    if (command != 2 || (command == 2 && mcSyncResult->result < 0))
                        return -1;
                    self->fd = mcSyncResult->result;
                    self->totalBytes = 0x136a7;
                    memset(self->readBuffer, 0, self->totalBytes + 64);
                    self->doneBytes = 0;
                    if (sceMcRead(self->fd, self->readBuffer, self->totalBytes))
                        return -1;
                    self->step++;
                }
            }
            else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
        }
        else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
        {
            int command = mcSyncCommand->command;
            if (command != 3 || (command == 3 && mcSyncResult->result < 0))
                return -1;
            int n = 1;
            int n2 = self->readBuffer + 0x131c0;
            strcpy(frame + 0xd0, CMemoryCardAccess_GetVersion(self));
            memcpy(frame + 0xf0, n2, 32);
            if (int8_t(*Pointer<uint8_t>(frame + 0xf0)) != int8_t(*Pointer<uint8_t>(frame + 0xd0)))
            {
                n = 0;
                printf(int(0x29e848 /* "not load\n" */));
            }
            else if (!strcmp(frame + 0xd0, frame + 0xf0))
            {
                int i = n2 + 32;
                int readBuffer = self->readBuffer;
                int i2 = 0;
                for (int i3 = 0; turn(uint32_t(i3) < 0x131c0); i3++)
                {
                    i2 = int8_t(i2 + int8_t(*Pointer<uint8_t>(readBuffer)));
                    readBuffer++;
                    int i4 = i3 & 63;
                    if (i3 < 0 && i4)
                        i4 -= 64;
                    if (i4 == 63)
                    {
                        if (int8_t(i2) != int8_t(*Pointer<uint8_t>(i)))
                        {
                            printf(int(0x29e830 /* "save data break!!!\n" */), i2, i3);
                            n = 0;
                            break;
                        }
                        i++;
                        i2 = 0;
                    }
                }
            }
            if (!n)
                return -1;
            memcpy(w.saveDataPtr.address, self->readBuffer, 0x131c0);
            Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr))->cardSlot = a1;
            return 1;
        }
        return 0;
    }

    // void InitSaveFileInfoTbl(): the save files' table cleared.
    DC_FUNCTION(0x2134c0, "InitSaveFileInfoTbl__Fv", void, InitSaveFileInfoTbl, ())
    {
        for (int i = 0; turn(i < 99); i++)
        {
            memset((SaveFileInfo + i * 64).address, 0, 64);
            SaveFileInfo[i * 64 + 32] = 0;
        }
    }

    // int SaveEnableCheck(): whether a save can be made (a card, room on it).
    DC_FUNCTION(0x223ac0, "SaveEnableCheck__Fv", int, SaveEnableCheck, ())
    {
        if (CMemoryCardAccess_InitForMC(g_McAccess))
            return 0;
        int n = 0;
        int n2 = 0;
        for (int i = 0; turn(i < 2); i++)
        {
            mcAccess().slot = i;
            CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            int step2;
            do
            {
                step2 = CMemoryCardAccess_Step(g_McAccess);
            } while (turn(!step2));
            if (step2 >= 0)
            {
                int slot = mcAccess().slot;
                if (McCheckMCPs2(AddressOf(g_McAccess, cards[slot])))
                {
                    n = 1;
                    if (!Member(MemoryCardInfo, formatted, uint32_t(AddressOf(g_McAccess, cards[slot].formatted).address)))
                        return 1;
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 2);
                    int step3;
                    do
                    {
                        step3 = CMemoryCardAccess_Step(g_McAccess);
                    } while (turn(!step3));
                    if (step3 >= 0)
                    {
                        if (Member(MemoryCardInfo, gameDirFound, uint32_t(AddressOf(g_McAccess, cards[slot].gap00C[4]).address)))
                            return 1;
                        int freeClusters = Member(MemoryCardInfo, freeClusters, uint32_t(AddressOf(g_McAccess, cards[slot].gap00C[12]).address));
                        if (n2 < freeClusters)
                            n2 = freeClusters;
                    }
                }
            }
        }
        if (!n)
            return 0;
        if (n2 < 400)
            return -1;
        return 1;
    }

    // GetExchangeItemList(int): a leaf (no calls).
    DC_FUNCTION(0x1f1250, "GetExchangeItemList__Fi", int, GetExchangeItemList, (int a0))
    {
        return (exitemlst + a0 * 4).address;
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
    DC_FUNCTION(0x1f2e10, "GetFishMsgNo__Fi", int, GetFishMsgNo, (int a0))
    {
        if (a0 >= 0 && a0 < 18)
            return int8_t(FishMsg[a0]) + 30;
        return 0;
    }

    // InitFishRecordView(P *, int, int): it calls MenuCalcBufAlignment, StartReadBG, LoadFileBGMenuData,
    // CTextureManager::GetTexture, CGamePad::SetAutoRepeat, CGamePad::MenuModeOn.
    DC_FUNCTION(0x1f2e80, "InitFishRecordView__FP1Pii", void, InitFishRecordView, (int a0, int a1, int a2))
    {
        World &w = world();
        int n = a0;
        if (!a0)
            n = edMenuBuffer().base + (edMenuBuffer().used << 4);
        int menuCalcBufAlignment = MenuCalcBufAlignment(n);
        w.fishRecord.textureBlock = *Pointer<uint32_t>(a1);
        w.fishRecord.word20 = *Pointer<uint32_t>(a1 + 4);
        w.fishRecord.argument = a2;
        StartReadBG();
        LoadFileBGMenuData(0x29d468 /* "fishrec.pak" */, menuCalcBufAlignment);
        w.fishRecord.texturesEntered = 0;
        w.fishRecord.column = 0;
        w.fishRecord.row = 0;
        w.fishRecord.frames = 0;
        w.fishRecord.state = 0;
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29d160 /* "stayframe" */, -1);
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
    }

    // DrawMenuNothing(int, int, int, int, char *, int, int): it calls CTextureManager::GetTexture, DrawMenu2DSprite.
    DC_FUNCTION(0x20c070, "DrawMenuNothing__FiiiiPcii", void, DrawMenuNothing, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0x1e0> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<IntRect> intRect3(frame + 0xe0);
        Pointer<IntRect> intRect4(frame + 0xf0);
        Pointer<IntRect> intRect5(frame + 0x100);
        Pointer<IntRect> intRect6(frame + 0x110);
        Pointer<IntRect> intRect7(frame + 0x120);
        Pointer<IntRect> intRect8(frame + 0x130);
        Pointer<IntRect> intRect9(frame + 0x140);
        Pointer<IntRect> intRect10(frame + 0x150);
        Pointer<IntRect> intRect11(frame + 0x160);
        Pointer<IntRect> intRect12(frame + 0x170);
        Pointer<IntRect> intRect13(frame + 0x180);
        Pointer<IntRect> intRect14(frame + 0x190);
        Pointer<IntRect> intRect15(frame + 0x1a0);
        Pointer<IntRect> intRect16(frame + 0x1b0);
        Pointer<IntRect> intRect17(frame + 0x1c0);
        Pointer<IntRect> intRect18(frame + 0x1d0);
        int texture2 = CTextureManager_GetTexture2(TexManager, a4, -1);
        int n = a2 - 36;
        int n2 = a3 - 36;
        int n3 = 0;
        int n4 = 0;
        if (!a5)
        {
            n3 = 212;
            n4 = 345;
        }
        intRect2->x = n3;
        intRect2->y = n4;
        intRect2->w = 18;
        intRect2->h = 18;
        intRect->x = a0;
        intRect->y = a1;
        intRect->w = 18;
        intRect->h = 18;
        DrawMenu2DSprite(texture2, intRect, intRect2, a6);
        intRect4->x = n3 + 16;
        intRect4->y = n4;
        intRect4->w = 4;
        intRect4->h = 18;
        intRect3->x = a0 + 18;
        intRect3->y = a1;
        intRect3->w = n;
        intRect3->h = 18;
        DrawMenu2DSprite(texture2, intRect3, intRect4, a6);
        intRect6->x = n3 + 18;
        intRect6->y = n4;
        intRect6->w = 18;
        intRect6->h = 18;
        uint32_t n5 = a0 + 18 + n;
        intRect5->x = n5;
        intRect5->y = a1;
        intRect5->w = 18;
        intRect5->h = 18;
        DrawMenu2DSprite(texture2, intRect5, intRect6, a6);
        intRect8->x = n3;
        intRect8->y = n4 + 14;
        intRect8->w = 18;
        intRect8->h = 4;
        intRect7->x = a0;
        intRect7->y = a1 + 18;
        intRect7->w = 18;
        intRect7->h = n2;
        DrawMenu2DSprite(texture2, intRect7, intRect8, a6);
        intRect10->x = n3 + 18;
        intRect10->y = n4 + 14;
        intRect10->w = 18;
        intRect10->h = 4;
        intRect9->x = n5;
        intRect9->y = a1 + 18;
        intRect9->w = 18;
        intRect9->h = n2;
        DrawMenu2DSprite(texture2, intRect9, intRect10, a6);
        intRect12->x = n3;
        intRect12->y = n4 + 18;
        intRect12->w = 18;
        intRect12->h = 18;
        intRect11->x = a0;
        int n6 = a1 + 18 + n2;
        intRect11->y = n6;
        intRect11->w = 18;
        intRect11->h = 18;
        DrawMenu2DSprite(texture2, intRect11, intRect12, a6);
        intRect14->x = n3 + 16;
        intRect14->y = n4 + 18;
        intRect14->w = 4;
        intRect14->h = 18;
        intRect13->x = a0 + 18;
        intRect13->y = n6;
        intRect13->w = n;
        intRect13->h = 18;
        DrawMenu2DSprite(texture2, intRect13, intRect14, a6);
        intRect16->x = n3 + 18;
        intRect16->y = n4 + 18;
        intRect16->w = 18;
        intRect16->h = 18;
        intRect15->x = n5;
        intRect15->y = n6;
        intRect15->w = 18;
        intRect15->h = 18;
        DrawMenu2DSprite(texture2, intRect15, intRect16, a6);
        intRect18->x = 250;
        intRect18->y = 466;
        intRect18->w = 134;
        intRect18->h = 34;
        intRect17->x = a0 - 51 + (n >> 1);
        intRect17->y = a1 - 1 + (n2 >> 1);
        intRect17->w = 134;
        intRect17->h = 34;
        DrawMenu2DSprite(texture2, intRect17, intRect18, a6);
    }

    // GetEditMenuMax(): it calls GetGameFlagForManualMenu.
    DC_FUNCTION(0x2102e0, "GetEditMenuMax__Fv", int, GetEditMenuMax, ())
    {
        if (!GetGameFlagForManualMenu())
            return 5;
        return 6;
    }

    // DrawMenuIcon(int): it calls GetMenuIconInfo, fptosi, DrawMainMenuIcon.
    DC_FUNCTION(0x210320, "DrawMenuIcon__Fi", void, DrawMenuIcon, (int a0))
    {
        Pointer<MenuIconInfo> menuIconInfo(GetMenuIconInfo(int8_t(EditMenuIconID[a0])));
        int fptosi2 = fptosi(g_MenuIconPos->places[a0].x - 6.0f);
        int fptosi3 = fptosi(g_MenuIconPos->places[a0].y - 4.0f);
        DrawMainMenuIcon(fptosi2, fptosi3, menuIconInfo->selectedIcon, 1, 128, 128);
    }

    // GetOpenAttribute(char *): it calls strcmp, printf.
    DC_FUNCTION(0x213540, "GetOpenAttribute__FPc", int, GetOpenAttribute, (int a0))
    {
        for (int i = 0; turn(i < 99); i++)
        {
            if (!strcmp(a0, (SaveFileInfo + (i * 64 + 32)).address))
            {
                printf(int(0x29e4b0 /* "same file existed!!!!!!\n" */));
                return 1;
            }
        }
        return 0;
    }

    // CMemoryCardAccess::InitForMC(): it calls sceMcInit, CMemoryCardAccess::Initialize, InitSaveFileInfoTbl, printf.
    DC_FUNCTION(0x213750, "InitForMC__17CMemoryCardAccessFv", int, CMemoryCardAccess_InitForMC, (int self))
    {
        int sceMcInit2 = sceMcInit();
        CMemoryCardAccess_Initialize(self);
        InitSaveFileInfoTbl();
        if (sceMcInit2 == -121)
        {
            printf(int(0x29e5c0 /* "mcman.irx is old file \n" */));
            return 1;
        }
        if (sceMcInit2 == -120)
        {
            printf(int(0x29e5a0 /* "mcserv.irx is old file\n" */));
            return 1;
        }
        if (sceMcInit2 == -101)
        {
            printf(int(0x29e580 /* "Initialized Failed!!\n" */));
            return 1;
        }
        if (sceMcInit2)
            return 0;
        printf(int(0x29e550 /* "Memory Card Initialized Successed!!\n\n\n\n" */));
        return 0;
    }

    // CMemoryCardAccess::SetIconData(MC_ICON_DATA *): it calls memcpy.
    DC_FUNCTION(0x213990, "SetIconData__17CMemoryCardAccessFP12MC_ICON_DATA", int, CMemoryCardAccess_SetIconData, (int self, int a1))
    {
        memcpy(self + 1200, a1, 12);
        memcpy(self + 1212, a1 + 12, 12);
        return memcpy(self + 1224, a1 + 24, 12);
    }

    // CMemoryCardAccess::SaveSysConfig(): it calls sceMcOpen, sceMcSync, printf, sceMcWrite, sceMcFlush, sceMcClose.
    DC_FUNCTION(0x2145d0, "SaveSysConfig__17CMemoryCardAccessFv", int, CMemoryCardAccess_SaveSysConfig, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x40> frame;
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x38);
        Pointer<McSyncResult> mcSyncResult(frame + 0x3c);
        int port = self->port;
        int step2 = self->step;
        if (step2 == 4)
        {
            if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
            {
                int command = mcSyncCommand->command;
                if (command == 3 && (command != 3 || mcSyncResult->result >= 0))
                    return 1;
                return -1;
            }
        }
        else if (step2 == 3)
        {
            if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
            {
                int command = mcSyncCommand->command;
                if (command != 10 || (command == 10 && mcSyncResult->result < 0))
                    return -1;
                if (sceMcClose(self->fd))
                    return -1;
                self->step++;
            }
        }
        else if (step2 != 2)
        {
            if (step2 != 1)
            {
                if (!step2)
                {
                    if (sceMcOpen(port, 1, int(AddressOf(self, gap01C[32]).address), 2))
                        return -1;
                    self->step++;
                }
            }
            else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
            {
                int command = mcSyncCommand->command;
                if (command != 2 || (command == 2 && mcSyncResult->result < 0))
                    return -1;
                self->fd = mcSyncResult->result;
                self->fd = mcSyncResult->result;
                self->doneBytes = 0;
                self->totalBytes = 64;
                for (int i = 0; turn(i < 18); i++)
                    printf(int(0x29e650 /* "config%d = %d\n" */), i, int(int8_t(sys_config->gap000[i])));
                if (sceMcWrite(self->fd, sys_config.address, self->totalBytes))
                    return -1;
                self->step++;
            }
        }
        else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
        return 0;
    }

    // CMemoryCardAccess::GetAllSaveFileInfo(): it calls sceMcSync, memset, CMemoryCardAccess::GetSaveFileInfoFromMc.
    DC_FUNCTION(0x215a30, "GetAllSaveFileInfo__17CMemoryCardAccessFv", int, CMemoryCardAccess_GetAllSaveFileInfo, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x40> frame;
        if (!self->step)
        {
            if (!sceMcSync(1, 0, frame + 0x3c))
                return 0;
            self->step++;
            memset(self.address + 1308, 0, 672);
        }
        int n = self->step - 1 >> 2;
        int saveFileInfoFromMc = CMemoryCardAccess_GetSaveFileInfoFromMc(self, n);
        if (saveFileInfoFromMc == 1 && n + 1 >= 12)
            return 1;
        if (saveFileInfoFromMc < 0)
            return -1;
        return 0;
    }

    // CMemoryCardAccess::CheckFileNo(int): it calls strcpy, strcat, sprintf, GetOpenAttribute.
    DC_FUNCTION(0x215b10, "CheckFileNo__17CMemoryCardAccessFi", int, CMemoryCardAccess_CheckFileNo, (int self, int a1))
    {
        Frame<0x40> frame;
        if (a1 < 0)
            return 0;
        strcpy(frame + 0x20, self + 92);
        strcat(frame + 0x20, 0x29e6a8 /* "%d" */);
        sprintf(int(frame + 0x20), int(frame + 0x20), a1);
        return GetOpenAttribute(frame + 0x20);
    }

    // CMemoryCardAccess::SaveToMc(int): it calls strcpy, strcat, sprintf, GetOpenAttribute, sceMcOpen, printf,
    // sceMcSync, sceMcWrite and others.
    DC_FUNCTION(0x215b90, "SaveToMc__17CMemoryCardAccessFi", int, CMemoryCardAccess_SaveToMc, (Pointer<CMemoryCardAccess> self, int a1))
    {
        Frame<0xb0> frame;
        Pointer<McSyncResult> mcSyncResult(frame + 0xa8);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0xac);
        strcpy(frame + 0x40, int(AddressOf(self, gap01C[64]).address));
        strcat(frame + 0x40, 0x29e6a8 /* "%d" */);
        sprintf(int(frame + 0x40), int(frame + 0x40), a1);
        int step2 = self->step;
        if (uint32_t(step2) < 11)
        {
            jumpTable();
            switch (step2)
            {
            case 0:
            {
                sysConfig().lastSave0 = a1;
                sysConfig().lastSave1 = a1;
                sysConfig().lastSave2 = a1;
                int openAttribute = GetOpenAttribute(frame + 0x40);
                int n = 2;
                if (!openAttribute)
                    n = 514;
                mcSyncCommand->command = sceMcOpen(self->port, 1, frame + 0x40, n);
                int command = mcSyncCommand->command;
                if (command)
                {
                    printf(int(0x29e7d8 /* "cmd = %d\n" */), command);
                    return -1;
                }
                self->step++;
                break;
            }
            case 1:
                if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
                {
                    if (mcSyncCommand->command != 2)
                        printf(int(0x29e7e8 /* "fd = %d\n" */), int(mcSyncResult->result));
                    else
                    {
                        int result = mcSyncResult->result;
                        if (result < 0)
                            return -1;
                        self->fd = result;
                        self->doneBytes = 0;
                        self->totalBytes = 0x136a7;
                        if (sceMcWrite(self->fd, self->saveImage, self->totalBytes))
                            return -1;
                        self->step++;
                    }
                }
                break;
            case 2:
                if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
                if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
                if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
                {
                    int command = mcSyncCommand->command;
                    if (command != 3 || (command == 3 && mcSyncResult->result < 0))
                        return -1;
                    strcpy(frame + 0x60, int(AddressOf(self, gap01C[64]).address));
                    strcat(frame + 0x60, 0x29e648);
                    if (sceMcGetDir(self->port, 1, frame + 0x60, 0, 15, SaveFileInfo.address))
                        return -1;
                    self->step++;
                }
                break;
            case 5:
                if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
                {
                    int command = mcSyncCommand->command;
                    if (command != 13 || (command == 13 && mcSyncResult->result < 0))
                        return -1;
                    *Pointer<uint32_t>(int(AddressOf(self, gap4D8[self->port * 36 + 12]).address)) = 1;
                    self->step++;
                }
                break;
            case 6:
                mcSyncCommand->command = sceMcOpen(self->port, 1, int(AddressOf(self, gap01C[32]).address), 2);
                if (mcSyncCommand->command)
                    return -1;
                self->step++;
                break;
            case 7:
                if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
                if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
                if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
                if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
        int n = 0;
        int port = self->port;
        int step2 = self->step;
        if (step2 != 3)
        {
            if (step2 != 2)
            {
                if (step2 != 1)
                {
                    if (!step2)
                    {
                        if (sceMcFormat(port, 1))
                            return -1;
                        self->step++;
                    }
                }
                else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address) && mcSyncCommand->command == 16)
                {
                    if (mcSyncResult->result < 0)
                    {
                        printf(int(0x29e858 /* "format failed\n" */));
                        return -1;
                    }
                    printf(int(0x29e870 /* "format finished\n" */));
                    self->step++;
                }
            }
            else
            {
                if (sceMcGetInfo(port, 1, self.address + port * 36 + 1240, int(AddressOf(self, gap4D8[port * 36 + 20]).address), int(AddressOf(self, gap4D8[port * 36 + 4]).address)))
                    return -1;
                self->step++;
            }
        }
        else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
        {
            if (mcSyncCommand->command != 1)
                return -1;
            *Pointer<uint32_t>(self.address + port * 36 + 1236) = 1;
            if (mcSyncResult->result < -9)
                *Pointer<uint32_t>(self.address + port * 36 + 1236) = 0;
            *Pointer<uint32_t>(int(AddressOf(self, gap4D8[port * 36 + 28]).address)) = mcSyncResult->result;
            n = 1;
        }
        return n;
    }

    // AtraBoardMaxNum(int): it calls GetEditAtraPartsData.
    DC_FUNCTION(0x218780, "AtraBoardMaxNum__Fi", int, AtraBoardMaxNum, (int a0))
    {
        if (a0 < 0 || a0 >= 6)
            return 0;
        int editAtraPartsData = GetEditAtraPartsData(a0, 0);
        if (!editAtraPartsData)
            return 0;
        int i;
        for (i = 0; turn(i < 40 && int(*Pointer<uint32_t>(editAtraPartsData)) > 0); i++)
            editAtraPartsData += 188;
        return i;
    }

    // AtoraTipStatusSearch(EDITPARTS_INFO *, int): a leaf (no calls).
    DC_FUNCTION(0x218810, "AtoraTipStatusSearch__FP14EDITPARTS_INFOi", int, AtoraTipStatusSearch, (int a0, int a1))
    {
        if (!a0)
            return 0;
        if (Pointer<EditPartPiece>(a1 * 32 + a0 + 36)->tipId < 0)
            return -1;
        int word04 = Member(EditPartPiece, word04, uint32_t(a1 * 32 + a0 + 40));
        if (word04 < 0 || Member(EditPartPiece, got, uint32_t(a1 * 32 + a0 + 44)))
            return 0;
        int i;
        if (word04 < 3 && a1 >= 3)
            i = 2;
        else
            i = 1;
        if (!Member(EditPartPiece, got, uint32_t(word04 * 32 + a0 + 44)))
            i += 10;
        int word042 = Member(EditPartPiece, word04, uint32_t(word04 * 32 + a0 + 40));
        if (word042 < 0)
            return i;
        if (!Member(EditPartPiece, got, uint32_t(word042 * 32 + a0 + 44)))
            return i + 10;
        return i;
    }

    // AtoraBoardEnableMovePos(int, int *): it calls SearchAtoraInfo.
    DC_FUNCTION(0x218b60, "AtoraBoardEnableMovePos__FiPi", void, AtoraBoardEnableMovePos, (int a0, int a1))
    {
        int atoraInfo = SearchAtoraInfo(a0);
        if (!atoraInfo)
        {
            for (int i = 0; turn(i < 6); i++)
                *Pointer<uint32_t>(a1 + i * 4) = 0;
            return;
        }
        for (int i = 0; turn(i < 6); i++)
        {
            *Pointer<uint32_t>(a1 + i * 4) = 1;
            if (Pointer<EditPartPiece>(i * 32 + atoraInfo + 36)->tipId < 0)
                *Pointer<uint32_t>(a1 + i * 4) = 0;
            else
            {
                int word04 = Member(EditPartPiece, word04, uint32_t(i * 32 + atoraInfo + 40));
                if (word04 < 0)
                    *Pointer<uint32_t>(a1 + i * 4) = 1;
                else
                {
                    int word042 = Member(EditPartPiece, word04, uint32_t(word04 * 32 + atoraInfo + 40));
                    if (word042 < 0)
                        *Pointer<uint32_t>(a1 + i * 4) = 1;
                    else if (Member(EditPartPiece, got, uint32_t(word042 * 32 + atoraInfo + 44)))
                        *Pointer<uint32_t>(a1 + i * 4) = 1;
                    else
                        *Pointer<uint32_t>(a1 + i * 4) = 0;
                }
            }
        }
    }

    // AtoraBoardGoToPos(int *, int, int): a leaf (no calls).
    DC_FUNCTION(0x218c70, "AtoraBoardGoToPos__FPiii", int, AtoraBoardGoToPos, (int a0, int a1, int a2))
    {
        while (turn(a2 < a1))
        {
            if (*Pointer<uint32_t>(a0 + a1 * 4))
                return a1;
            a1--;
        }
        return a1;
    }

    // AtoraTipOnlyMsgNoGet(int, int): it calls GetEditAtraChipData.
    DC_FUNCTION(0x218fa0, "AtoraTipOnlyMsgNoGet__Fii", int, AtoraTipOnlyMsgNoGet, (int a0, int a1))
    {
        int editAtraChipData = GetEditAtraChipData(a0, a1);
        if (!editAtraChipData)
            return -1;
        int n = *Pointer<uint32_t>(editAtraChipData + 4) + 40;
        if (a1 >= 40)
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
        int step2 = CMemoryCardAccess_Step(g_McAccess);
        int funcNo2 = CMemoryCardAccess_GetFuncNo(g_McAccess);
        if (funcNo == funcNo2)
        {
            if (funcNo2 != 4)
            {
                if (funcNo2 != 2)
                {
                    if (funcNo2 == 6)
                    {
                        if (step2 >= 0)
                            goto L1;
                        w.saveMenu.step = 14;
                        w.saveMenu.message = 9;
                        CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
                        goto L1;
                    }
                    if (funcNo2 != 5 && funcNo2 != 3)
                    {
                        if (funcNo2 != 9 || step2 >= 0)
                            goto L1;
                        w.saveMenu.step = 14;
                        w.saveMenu.message = 7;
                        CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
                        goto L1;
                    }
                    if (step2 >= 0)
                        goto L1;
                    w.saveMenu.step = 14;
                    w.saveMenu.message = 8;
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 1);
                    goto L1;
                }
                g_McAccess->result = 0;
            }
            if (step2 < 0)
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
        }
        else if (funcNo != 5)
        {
            if (funcNo != 7)
            {
                if (funcNo == 6)
                {
                    int mode2 = w.saveMenu.mode;
                    if (mode2 != 2)
                    {
                        if (mode2 != 1)
                        {
                            if (!mode2)
                            {
                                w.saveMenu.step = 1;
                                w.saveMenu.newFile = 1;
                                CMemoryCardAccess_DmySync(g_McAccess);
                            }
                        }
                        else
                            EditLoad();
                    }
                }
            }
            else
            {
                int result = g_McAccess->result;
                if (result)
                {
                    if (result == 1)
                    {
                        CMemoryCardAccess_SetFuncNo(g_McAccess, 4);
                        mcAccess().wordC4 = *Pointer<uint32_t>(0x1da8294);
                        int savedStep = w.saveMenu.savedStep;
                        if (savedStep >= 0)
                            w.saveMenu.step = savedStep;
                        if (mcAccess().wordC4 >= 50)
                            mcAccess().wordC4 = 0;
                        g_McAccess->result = 0;
                        *Pointer<uint32_t>(0x1da8298) = 0;
                    }
                }
                else
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 4);
            }
        }
        else
        {
            ComMenuSePlay(12);
            CMemoryCardAccess_SetFuncNo(g_McAccess, 4);
        }
    L1:
        if (CMemoryCardAccess_GetFuncNo(g_McAccess) == 1)
            callAt<void>(SaveMenuFunc[w.saveMenu.step], int(g_McAccess.address));
        int saveMenuMsgNo = GetSaveMenuMsgNo();
        if (commonMenuMes2().mesId == saveMenuMsgNo)
            return w.saveMenu.result;
        int n = w.saveMenu.slot + 1;
        int n2 = saveMenuMsgNo - 250;
        if (n2 == 30 || n2 == 29 || n2 == 17 || n2 == 7 || n2 == 6 || n2 == 3)
            n = mcAccess().slot + 1;
        commonMenuMes2().number = n;
        if (saveMenuMsgNo == 299)
            commonMenuMes2().number = mcAccess().messageNumber;
        printf(int(0x29eb60 /* "msgno = %d\n" */), saveMenuMsgNo);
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
        int mode2 = w.saveMenu.mode;
        if (mode2 != 2)
        {
            if (mode2 != 1)
            {
                if (!mode2)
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
        if (Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->result < 0 || Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->formatChanged)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (!Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->formatted)
        {
            w.saveMenu.step = 17;
            CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            return 1;
        }
        if (!Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->gameDirFound)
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
        if (Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->result < 0)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->freeClusters < 80 && !CMemoryCardAccess_CheckFileNo(g_McAccess, w.saveMenu.slot))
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
        if (Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->result < 0)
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
        if (Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->result < 0 || !Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->formatted)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (Pointer<MemoryCardInfo>(AddressOf(g_McAccess, cards[slot]).address)->freeClusters < 400)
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
            printf(int(0x29ed00 /* "Memory Card Initialized Failed\n" */));
            return 0;
        }
        for (int i = 0; turn(i < 2); i++)
        {
            mcAccess().slot = i;
            CMemoryCardAccess_SetFuncNo(g_McAccess, 0);
            int step2;
            do
            {
                step2 = CMemoryCardAccess_Step(g_McAccess);
            } while (turn(!step2));
            if (step2 >= 0)
            {
                int slot = mcAccess().slot;
                if (McCheckMCPs2(AddressOf(g_McAccess, cards[slot])) && Member(MemoryCardInfo, formatted, uint32_t(AddressOf(g_McAccess, cards[slot].formatted).address)))
                {
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 2);
                    do
                    {
                    } while (turn(!CMemoryCardAccess_Step(g_McAccess)));
                    CMemoryCardAccess_SetFuncNo(g_McAccess, 13);
                    int step3;
                    do
                    {
                        step3 = CMemoryCardAccess_Step(g_McAccess);
                    } while (turn(!step3));
                    if (step3 >= 0 && Member(MemoryCardInfo, gameDirFound, uint32_t(AddressOf(g_McAccess, cards[slot].gap00C[4]).address)))
                        return 1;
                }
            }
        }
        return 0;
    }

    // DrawEventItemBoard(int, int, int, int, int, CTexture *): it calls MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x225420, "DrawEventItemBoard__FiiiiiP8CTexture", void, DrawEventItemBoard, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        Pointer<MenuClipY> menuClipY(frame + 0x74);
        Pointer<MenuClipV> menuClipV(frame + 0x78);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x7c);
        if (a1 < a2 - 39)
            return;
        if (a1 >= a3)
            return;
        int i = a0;
        menuClipY->y = a1;
        menuClipV->v = 0;
        menuClipHeight->height = 40;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a2, a3);
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            int height = menuClipHeight->height;
            int v = menuClipV->v;
            intRect2->x = 278;
            intRect2->y = v;
            intRect2->w = 40;
            intRect2->h = height;
            int n = menuClipY->y + 1;
            intRect->x = i;
            intRect->y = n;
            intRect->w = 40;
            intRect->h = height;
            DrawMenu2DSprite(a5, intRect, intRect2, a4);
            i += 42;
        }
    }

    // GetAddAttachItem(int): a leaf (no calls).
    DC_FUNCTION(0x2255d0, "GetAddAttachItem__Fi", int, GetAddAttachItem, (int a0))
    {
        if (a0 < 91)
            return 0;
        if (a0 < 95)
            return 1;
        return 0;
    }

    // TransWepNo(int): a leaf (no calls).
    DC_FUNCTION(0x225600, "TransWepNo__Fi", int, TransWepNo, (int a0))
    {
        if (a0 <= 0)
            return a0;
        if (a0 > 0 && a0 < 21)
            return a0 + 256;
        if (a0 >= 21 && a0 < 33)
            return a0 + 278;
        if (a0 >= 33 && a0 < 46)
            return a0 + 281;
        if (a0 >= 46 && a0 < 58)
            return a0 + 285;
        if (a0 >= 58 && a0 < 70)
            return a0 + 289;
        if (a0 < 70)
            return a0;
        if (a0 < 81)
            return a0 + 293;
        return a0;
    }

    // GetWeaponAttachStatusUp(WEAPON_HAVE *, int): it calls GetWeaponData.
    DC_FUNCTION(0x225970, "GetWeaponAttachStatusUp__FP11WEAPON_HAVEi", int, GetWeaponAttachStatusUp, (Pointer<WeaponHave> a0, int a1))
    {
        if (!GetWeaponData(a0->weaponId) || a0->weaponId < 257)
            return 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            if (a0->attach[i2].itemId - 81 >= 0)
            {
                int n = 1;
                if (Pointer<WeaponHave>(i2 + a0.address)->attachBytes[0] == 3)
                    n = 2;
                if (a1 < 5)
                    i += Pointer<AttachList>(a0.address)->values[i2 * 16 + a1 + 19] * n;
                else if (a1 >= 8 && a1 < 13)
                    i += Pointer<AttachList>(a1 + a0.address + i2 * 32)->elements[32] * n;
                else
                    i += a0->attach[i2].gap007[a1] * n;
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
    DC_FUNCTION(0x22bd10, "GetNowMapTransAtraMap__Fi", int, GetNowMapTransAtraMap, (int a0))
    {
        Frame<0x70> frame;
        int n = 0;
        int i = 0x294490;
        int i2 = frame + 0x20;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int n2 = int16_t(*Pointer<uint16_t>(i + 4));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        *Pointer<uint16_t>(i2 + 4) = n2;
        if (a0 < 5)
            n = a0;
        else if (a0 >= 11 && a0 < 41)
            n = int16_t(*Pointer<uint16_t>(a0 * 2 + (frame + 0) + 10));
        else if (a0 >= 200)
            n = a0 - 200;
        if (GetAtoraMaxVillage() - 3 < n)
            return GetAtoraMaxVillage() - 3;
        return n;
    }

    // MenuWorldTrans(CCamera *): it calls MGSetProjection, CCamera::GetCameraMatrix, CCamera::GetPos, sceVu0UnitMatrix,
    // sceVu0MulMatrix, MGSetViewMatrix.
    DC_FUNCTION(0x22bdf0, "MenuWorldTrans__FP7CCamera", void, MenuWorldTrans, (Pointer<decomp::CCamera> a0))
    {
        Frame<0xf0> frame;
        MGSetProjection(800.0f);
        CCamera_GetCameraMatrix(a0, frame + 0x20);
        callAt<void>(a0->vtable->step, int(a0.address), 1);
        CCamera_GetPos(a0, frame + 0x60);
        sceVu0UnitMatrix(frame + 0xb0);
        sceVu0MulMatrix(frame + 0x70, frame + 0xb0, frame + 0x20);
        MGSetViewMatrix2(frame + 0x70, frame + 0x60);
    }

    // MenuPolygonDraw(int, void (*)() *): it calls CCamera::SetRef, CCamera::SetPos, MGGetPLight, MGGetAmbient,
    // sceVu0Normalize, MGSetPLight, MGSetAmbient.
    DC_FUNCTION(0x22be90, "MenuPolygonDraw__FiPFv_v", void, MenuPolygonDraw, (int a0, int a1))
    {
        Frame<0x190> frame;
        Pointer<FMatrix> matrix(frame + 0x50);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0x180);
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x2944e0);
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x2944f0);
        CCamera_SetRef(MenuCamera, frame + 0x30);
        CCamera_SetPos(MenuCamera, frame + 0x40);
        int i = 0x294500;
        int i2 = matrix.address;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int i4 = 0x294540;
        int i5 = frame + 0x90;
        int i6 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        MGGetPLight(frame + 0xf0, frame + 0x130);
        MGGetAmbient(frame + 0xd0);
        vector->z = 80.0f;
        vector->y = 80.0f;
        vector->x = 80.0f;
        vector->w = Float(a0);
        *Pointer<Quad>(frame + 0x170) = *Pointer<Quad>(0x294580);
        sceVu0Normalize(vector2.address, frame + 0x170);
        matrix->m00 = vector2->x;
        matrix->m10 = vector2->y;
        matrix->m20 = vector2->z;
        MGSetPLight(matrix, frame + 0x90);
        MGSetAmbient(vector);
        callAt<void>(uint32_t(a1));
        MGSetPLight(frame + 0xf0, frame + 0x130);
        MGSetAmbient(frame + 0xd0);
    }

    // ClsMes::AutoSetSub(CCharacter *, CCharacter *, int *): it calls GetScrPosFromChar.
    DC_FUNCTION(0x14cfe0, "AutoSetSub__6ClsMesFP10CCharacterP10CCharacterPi", void, ClsMes_AutoSetSub, (int self, int a1, int a2, int a3))
    {
        GetScrPosFromChar(a1, a3);
        GetScrPosFromChar(a2, a3 + 8);
    }

    // ClsMes::AutoSet(int *): it calls CheckPosInOutForRect, GetDisPosToRect, fptosi.
    DC_FUNCTION(0x14d030, "AutoSet__6ClsMesFPi", void, ClsMes_AutoSet, (Pointer<ClsMes> self, int a1))
    {
        Frame<0x1c0> frame;
        Pointer<ClsMesAutoSetFrame> clsMesAutoSetFrame(frame + 0x0);
        int n = *Pointer<uint32_t>(a1);
        int n2 = *Pointer<uint32_t>(a1 + 4);
        clsMesAutoSetFrame->point2X = *Pointer<uint32_t>(a1 + 8);
        clsMesAutoSetFrame->point2Y = *Pointer<uint32_t>(a1 + 12);
        int n3 = 202;
        int n4 = 138;
        int frameWidth = self->frameWidth;
        if (frameWidth >= 203)
            n3 = frameWidth;
        int frameHeight = self->frameHeight;
        if (frameHeight >= 139)
            n4 = frameHeight;
        for (int i = 0; turn(i < 3); i++)
        {
            for (int i2 = 0; turn(i2 < 3); i2++)
            {
                *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 220) = n4;
                if (!i2)
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 208) = 0;
                else
                {
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 208) = (i2 * (608 - n3)) >> 1;
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 208) += 16;
                }
                if (!i)
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 212) = 0;
                else
                {
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 212) = (i * (416 - n4)) >> 1;
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 212) += 16;
                }
                if (i2 && i2 != 2)
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 216) = n3;
                else
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 216) = n3 + 16;
                if (i && i != 2)
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 220) = n4;
                else
                    *Pointer<uint32_t>(i2 * 16 + (i * 48 + clsMesAutoSetFrame.address) + 220) = n4 + 16;
            }
        }
        int n5 = 0;
        int n6 = 0;
        int anchorMode = self->anchorMode;
        if (!anchorMode)
        {
            for (int i = 0; turn(i < 3); i++)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                {
                    int n7 = (i2 << 4) + (i * 48 + clsMesAutoSetFrame.address) + 208;
                    clsMesAutoSetFrame->holdsPoint[i * 3 + i2] = CheckPosInOutForRect(n7, n, n2);
                    if (!clsMesAutoSetFrame->holdsPoint[i * 3 + i2])
                        clsMesAutoSetFrame->holdsPoint[i * 3 + i2] = CheckPosInOutForRect(n7, clsMesAutoSetFrame->point2X, clsMesAutoSetFrame->point2Y);
                }
            }
            for (int i = 0; turn(i < 3); i++)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                {
                    if (clsMesAutoSetFrame->holdsPoint[i * 3 + i2])
                        clsMesAutoSetFrame->distance[i * 3 + i2] = -1.0f;
                    clsMesAutoSetFrame->place = (i2 << 4) + (i * 48 + clsMesAutoSetFrame.address) + 208;
                    clsMesAutoSetFrame->distance[i * 3 + i2] = GetDisPosToRect(clsMesAutoSetFrame->place, n, n2);
                    Float disPosToRect = GetDisPosToRect(clsMesAutoSetFrame->place, clsMesAutoSetFrame->point2X, clsMesAutoSetFrame->point2Y);
                    if (disPosToRect < clsMesAutoSetFrame->distance[i * 3 + i2])
                        clsMesAutoSetFrame->distance[i * 3 + i2] = disPosToRect;
                }
            }
            Float f2 = 0.0f;
            for (int i = 0; turn(i < 3); i++)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                {
                    Float distance = clsMesAutoSetFrame->distance[i * 3 + i2];
                    if (distance >= 0.0f && f2 < distance)
                    {
                        n5 = i2;
                        n6 = i;
                        f2 = distance;
                    }
                }
            }
        }
        else
        {
            int n7 = anchorMode - 1;
            n5 = n7 % 3;
            n6 = n7 / 3;
        }
        self->frameX = clsMesAutoSetFrame->places[n6 * 3 + n5].x;
        self->frameY = clsMesAutoSetFrame->places[n6 * 3 + n5].y;
        int frameWidth2 = self->frameWidth;
        if (frameWidth2 < 202)
            self->frameX += (202 - frameWidth2) >> 1;
        int frameHeight2 = self->frameHeight;
        if (frameHeight2 < 138)
            self->frameY += (138 - frameHeight2) >> 1;
        if (!n5)
            self->frameX += 16;
        if (!n6)
            self->frameY += 16;
        int fptosi2 = fptosi(5.0f * Float(self->cellW));
        self->x = self->frameX + fptosi2;
        int fptosi3 = fptosi(1.5f * Float(self->cellH));
        self->y = self->frameY + fptosi3;
        if (self->tailOn)
        {
            self->tailTargetX = n;
            self->tailTargetY = n2;
        }
        self->centerX = self->frameX + (self->frameWidth >> 1);
        self->centerY = self->frameY + (self->frameHeight >> 1);
        if (!self->tailOn)
            return;
        int tailTargetX = self->tailTargetX;
        int frameWidth3 = self->frameWidth;
        int frameX = self->frameX;
        int n7 = frameX + (frameWidth3 >> 2);
        if (n7 >= tailTargetX)
            self->tailBaseX = n7;
        else
        {
            int n8 = frameX + ((frameWidth3 * 3) >> 2);
            if (tailTargetX >= n8)
                self->tailBaseX = n8;
            else
                self->tailBaseX = tailTargetX;
        }
        int tailTargetY = self->tailTargetY;
        int frameHeight3 = self->frameHeight;
        int frameY = self->frameY;
        int n8 = frameY + (frameHeight3 >> 2);
        if (n8 >= tailTargetY)
        {
            self->tailBaseY = n8;
            return;
        }
        int n9 = frameY + ((frameHeight3 * 3) >> 2);
        if (tailTargetY >= n9)
        {
            self->tailBaseY = n9;
            return;
        }
        self->tailBaseY = tailTargetY;
    }

    // EdGetItemFile(int, char *, char *): it calls BtGetItemNamePath.
    DC_FUNCTION(0x173350, "EdGetItemFile__FiPcPc", void, EdGetItemFile, (int a0, int a1, int a2))
    {
        BtGetItemNamePath(a1, a2, a0);
    }

    // EditExit(): it calls EditSave, MGSetBGColor, StopAllSound, ReadBGSync, SndAmbientStop, SndBgmFadeOutStop,
    // SndBgmStop, SndBgmInit and others.
    DC_FUNCTION(0x177d40, "EditExit__Fv", void, EditExit, ())
    {
        Frame<0x20> frame;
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
        EdGetFadeColor(frame + 0x10);
        MGSetBGColor(frame + 0x10);
    }
    // It calls SndBgmFadeOutStop, which waits for vblanks (DC_WAITS): so does it.
    DC_WAITS(0x177d40);

    // HitValueEntry(CHitValue *, float *, int, int, CFrame *): it calls CHitValue::EntryValue.
    DC_FUNCTION(0x1b6300, "HitValueEntry__FP9CHitValuePfiiP6CFrame", void, HitValueEntry, (int a0, int a1, int a2, int a3, int a4))
    {
        for (int i = 0; turn(i < 32); i++)
        {
            if (!*Pointer<uint32_t>(i * 96 + a0 + 92))
            {
                CHitValue_EntryValue(a0 + i * 96, a1, a2, a3, a4);
                return;
            }
        }
    }

    // CHitValue::EntryValue(float *, int, int, CFrame *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x1b6370, "EntryValue__9CHitValueFPfiiP6CFrame", void, CHitValue_EntryValue, (Pointer<CHitValue> self, int a1, int a2, int a3, int a4))
    {
        int i = a2;
        int n = 10000;
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            *Pointer<uint32_t>(i2 * 4 + self.address + 40) = -1;
            *Pointer<uint32_t>(i2 * 4 + self.address + 20) = 0xc0490fd8;
        }
        self->kind = a3;
        self->alpha = 0.0f;
        self->alphaStep = 3.0f;
        self->active = 1;
        self->frame = Pointer<CFrame>(a4);
        sceVu0CopyVector(self.address, a1);
        self->posW = 1.0f;
        if (a3 == -1)
        {
            self->digit0 = -2;
            self->fadeDigit = 1;
            return;
        }
        int n2 = 0;
        for (int i2 = 4; turn(i2 >= 0); i2--)
        {
            int n3 = i / n;
            if (n3 > 0)
                n2 = 1;
            if (!i2 || n2)
            {
                *Pointer<uint32_t>(i2 * 4 + self.address + 40) = n3;
                i -= n3 * n;
                if (n < 9)
                    self->fadeDigit = i2;
            }
            n = n / 10;
        }
        if (a3 == 2)
        {
            self->digitU = 0;
            self->digitV = 124;
            self->digitWidth = 12;
            self->digitHeight = 18;
            return;
        }
        if (a3 == 1)
        {
            self->digitU = 0;
            self->digitV = 140;
            self->digitWidth = 12;
            self->digitHeight = 18;
            return;
        }
        if (a3)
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
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x29f2a8 /* "st" */, w.eastKing.argument);
            if (w.eastKing.which == 2 && w.eastKingMsg.message == 303)
                texture2 = CTextureManager_GetTexture2(TexManager, 0x29f2b0 /* "st1" */, w.eastKing.argument);
            DrawFullSizePicture(texture2, 0, 0, 128);
            EastKingMsgDraw();
        }
        int n = 0;
        int state = w.eastKing.state;
        if (state == 4)
        {
            if (w.eastKing.which == 2 && w.eastKingMsg.message == 303)
            {
                int frames = w.eastKing.frames;
                n = 128 - frames * 3;
            }
        }
        else if (state != 3)
        {
            if (state != 1)
            {
                if (!state)
                    n = 128 - (w.eastKing.frames << 1);
            }
            else
                n = w.eastKing.frames << 1;
        }
        else if (w.eastKing.which == 2 && w.eastKingMsg.message == 302)
        {
            int frames = w.eastKing.frames;
            n = frames * 3;
        }
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        AllFadeForMenu(n);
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
        Pointer<FileSize> fileSize(frame + 0x7c);
        if (ReadBGSync() || manualMenu().imagesEntered)
            BreakReadBG();
        GetPathReadDifferntLang(frame + 0x30);
        strcat(frame + 0x30, 0x29f2b8 /* "manual/m%d.pac" */);
        int n = manualMenu().part + 1;
        int n2 = manualMenu().page + n * 10;
        sprintf(int(frame + 0x30), int(frame + 0x30), n2);
        int menuCalcBufAlignment = MenuCalcBufAlignment(manualMenu().readBuffer);
        StartReadBG();
        LoadFileBG(frame + 0x30, menuCalcBufAlignment, fileSize);
        int menuCalcBufAlignment2 = MenuCalcBufAlignment(menuCalcBufAlignment + (((fileSize->size >> 4) + 1) << 4));
        if (uint32_t(n2 - 11) < 2 || uint32_t(n2 - 21) < 2 || n2 == 31 || n2 == 42)
        {
            GetPathReadDifferntLang(frame + 0x30);
            strcat(frame + 0x30, 0x29f2d0 /* "manual/m%db.pac" */);
            sprintf(int(frame + 0x30), int(frame + 0x30), n2);
            LoadFileBG(frame + 0x30, menuCalcBufAlignment2, fileSize);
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
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0x80);
        Pointer<TextureFileEntry> textureFileEntry4(frame + 0x8c);
        if (manualMenu().imagesEntered)
            return manualMenu().imagesEntered;
        if (ReadBGSync())
            return manualMenu().imagesEntered;
        int i = 0x2956f0;
        int i2 = textureFileEntry.address;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        int textureBlock1 = manualMenu().textureBlock1;
        textureFileEntry->slot = textureBlock1;
        textureFileEntry2->slot = textureBlock1;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        Quad quad = *Pointer<Quad>(0x295730);
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x295720 /* "%d_%d.img" */);
        *Pointer<Quad>(frame + 0x60 + 16) = quad;
        sprintf(int(frame + 0x60), int(frame + 0x60), int(manualMenu().part + 1), int(manualMenu().page + 1));
        textureFileEntry2->name = GetPackFile2(readBGFile->data, frame + 0x60, 0);
        CTextureManager_DeleteTextureBlock(TexManager, manualMenu().textureBlock1);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        Pointer<ReadBGRequest> readBGFile2(GetReadBGFile(1));
        if (readBGFile2)
        {
            int i4 = 0x295740;
            int i5 = textureFileEntry3.address;
            int i6 = 2;
            do
            {
                Quad quad2 = *Pointer<Quad>(i4);
                i4 += 16;
                i6--;
                *Pointer<Quad>(i5) = quad2;
                i5 += 16;
            } while (turn(i6 > 0));
            *Pointer<uint32_t>(i5) = *Pointer<uint32_t>(i4);
            int textureBlock2 = manualMenu().textureBlock2;
            textureFileEntry3->slot = textureBlock2;
            textureFileEntry4->slot = textureBlock2;
            Quad quad2 = *Pointer<Quad>(0x295780);
            *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x295770 /* "%d_%db.img" */);
            *Pointer<Quad>(frame + 0xb0 + 16) = quad2;
            sprintf(int(frame + 0xb0), int(frame + 0xb0), int(manualMenu().part + 1), int(manualMenu().page + 1));
            textureFileEntry4->name = GetPackFile2(readBGFile2->data, frame + 0xb0, 0);
            CTextureManager_DeleteTextureBlock(TexManager, manualMenu().textureBlock2);
            CTextureManager_CleanUpTextureList(TexManager);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry3);
        }
        int nowManualPartTgaNum = GetNowManualPartTgaNum();
        int i4 = 0;
        for (;;)
        {
            if (i4 >= nowManualPartTgaNum)
            {
                manualMenu().image = 0;
                manualMenu().pictureIndex = 0;
                manualMenu().imagesEntered = 1;
                return manualMenu().imagesEntered;
            }
            loopTurned();
            *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x295790);
            strcpy(frame + 0xe0, *Pointer<uint32_t>((manualMenu().part << 2) + (frame + 0) + 208));
            strcat(frame + 0xe0, 0x29f318 /* "%d_%d" */);
            sprintf(int(frame + 0xe0), int(frame + 0xe0), int(manualMenu().page + 1), int(i4 + 1));
            Element(ManualTextures, textures, (ManualMenuTex + i4 * 4).address) = Pointer<CTexture>(CTextureManager_GetTexture2(TexManager, frame + 0xe0, -1));
            i4++;
        }
    }

    // BuildMenuCompVolume(char, char): a leaf (no calls).
    DC_FUNCTION(0x234fe0, "BuildMenuCompVolume__Fcc", int, BuildMenuCompVolume, (int a0, int a1))
    {
        int n = int8_t(a0);
        if (n >= 0)
        {
            if (int8_t(a1) >= n)
                return 1;
            return 0;
        }
        if (int8_t(0 - a0) < int8_t(a1))
            return 0;
        return 1;
    }

    // BuildMenuCompVolume(short, short): a leaf (no calls).
    DC_FUNCTION(0x235050, "BuildMenuCompVolume__Fss", int, BuildMenuCompVolume2, (int a0, int a1))
    {
        int n = int16_t(a0);
        if (n >= 0)
        {
            if (int16_t(a1) >= n)
                return 1;
            return 0;
        }
        if (int16_t(0 - a0) < int16_t(a1))
            return 0;
        return 1;
    }

    // CompareBuildUpModelData2(WEAPON_HAVE *, WEAPON_HAVE *): it calls WeaponAllValueSet, BuildMenuCompVolume.
    DC_FUNCTION(0x2350c0, "CompareBuildUpModelData2__FP11WEAPON_HAVEP11WEAPON_HAVE", int, CompareBuildUpModelData2, (Pointer<WeaponHave> a0, int a1))
    {
        Frame<0x120> frame;
        Pointer<CompareBuildUpModelData2Frame> compareBuildUpModelData2Frame(frame + 0x0);
        Pointer<WeaponHave> weaponHave(frame + 0x20);
        WeaponAllValueSet(a1, weaponHave, 1);
        *Pointer<uint32_t>(frame + 0x118) = *Pointer<uint32_t>(0x2a21c8);
        compareBuildUpModelData2Frame->needed[0] = uint16_t(weaponHave->attack);
        compareBuildUpModelData2Frame->needed[1] = uint16_t(weaponHave->magic);
        *Pointer<uint32_t>(frame + 0x11c) = *Pointer<uint32_t>(0x2a21cc);
        compareBuildUpModelData2Frame->have[0] = uint16_t(a0->attack);
        compareBuildUpModelData2Frame->have[1] = uint16_t(a0->magic);
        for (int i = 0; turn(i < 2); i++)
        {
            if (!BuildMenuCompVolume2(compareBuildUpModelData2Frame->have[i], compareBuildUpModelData2Frame->needed[i]))
                return 0;
        }
        for (int i = 0; turn(i < 5); i++)
        {
            if (!BuildMenuCompVolume(Pointer<WeaponHave>(i + a0.address)->elementValues[0], Pointer<CompareBuildUpModelData2Frame>(i + compareBuildUpModelData2Frame.address)->summed.elementValues[0]))
                return 0;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            if (!BuildMenuCompVolume(Pointer<WeaponHave>(i + a0.address)->vsValues[0], Pointer<CompareBuildUpModelData2Frame>(i + compareBuildUpModelData2Frame.address)->summed.vsValues[0]))
                return 0;
        }
        return 1;
    }

    // IsLastWeapon(int): it calls TransWepNo.
    DC_FUNCTION(0x235210, "IsLastWeapon__Fi", int, IsLastWeapon, (int a0))
    {
        Frame<0x60> frame;
        uint64_t weapons8To11 = lastWeaponTable().weapons8To11;
        Float weapons12To13 = asFloat(lastWeaponTable().weapons12To13);
        int weapon14 = lastWeaponTable().weapon14;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x295810);
        *Pointer<uint64_t>(frame + 0x40 + 16) = weapons8To11;
        *Pointer<uint32_t>(frame + 0x40 + 24) = weapons12To13.bits;
        *Pointer<uint16_t>(frame + 0x40 + 28) = weapon14;
        int i = 0;
        do
        {
            int transWepNo = TransWepNo(int16_t(*Pointer<uint16_t>(i * 2 + (frame + 0) + 64)));
            if (a0 == transWepNo)
                return 1;
            i++;
            if (transWepNo <= 0)
                return 0;
            if (i >= 15)
                return 0;
        } while (turn(true));
    }

    // IsNotBuildUpWeapon(int): it calls GetWeaponData.
    DC_FUNCTION(0x2352c0, "IsNotBuildUpWeapon__Fi", int, IsNotBuildUpWeapon, (int a0))
    {
        if (a0 < 257)
            return 1;
        Pointer<WeaponData> weaponData(GetWeaponData(a0));
        if (!weaponData->buildUpBits[0] && !weaponData->buildUpBits[1])
            return 1;
        return 0;
    }

    // SetWeaponBuildValue(WEAPON_HAVE *, int): it calls GetWeaponData.
    DC_FUNCTION(0x235320, "SetWeaponBuildValue__FP11WEAPON_HAVEi", void, SetWeaponBuildValue, (Pointer<WeaponHave> a0, int a1))
    {
        Pointer<WeaponData> weaponData(GetWeaponData(a1));
        int endurance = weaponData->endurance;
        if (endurance >= a0->endurance)
            a0->endurance = endurance;
        int speed2 = weaponData->speed;
        if (speed2 >= a0->speed)
            a0->speed = speed2;
        int maxWhp = weaponData->maxWhp;
        if (a0->maxWhp >= maxWhp)
            return;
        a0->maxWhp = maxWhp;
    }

    // EnableBuildUpModelSpecial(WEP_BUILDUP_INFO *, WEAPON_HAVE *): it calls GetFishMardanGarayanNum.
    DC_FUNCTION(0x2353a0, "EnableBuildUpModelSpecial__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE", void, EnableBuildUpModelSpecial, (Pointer<WeaponBuildUpList> a0, Pointer<WeaponHave> a1))
    {
        Frame<0x50> frame;
        if (!a1)
            return;
        a0->weaponNo = -1;
        a0->buildable = 0;
        int weaponId = a1->weaponId;
        if (weaponId == 279 || weaponId == 278)
        {
            a0->buildable = 0;
            a0->weaponNo = a1->weaponId + 1;
            int fishMardanGarayanNum = GetFishMardanGarayanNum();
            *Pointer<uint64_t>(frame + 0x48) = *Pointer<uint64_t>(0x2a21d0);
            if (fishMardanGarayanNum >= int(*Pointer<uint32_t>((a1->weaponId << 2) + (frame + 0) - 1040)))
                a0->buildable = 1;
        }
        a0->nextWeaponNo = -1;
        a0->nextBuildable = 0;
    }

    // EnableBuildUpModel(WEP_BUILDUP_INFO *, WEAPON_HAVE *): it calls EnableBuildUpModelSpecial, GetWeaponData, memcpy,
    // GetDefaultWeaponNo, WepDataListToHaveCopy, CompareBuildUpModelData2.
    DC_FUNCTION(0x235480, "EnableBuildUpModel__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE", void, EnableBuildUpModel, (int a0, Pointer<WeaponHave> a1))
    {
        Frame<0x290> frame;
        if (!a1)
            return;
        int weaponId = a1->weaponId;
        if (weaponId == 278 || weaponId == 279)
        {
            EnableBuildUpModelSpecial(a0, a1);
            return;
        }
        Pointer<WeaponData> weaponData(GetWeaponData(weaponId));
        memcpy(frame + 0x90, a1.address, 248);
        int owner = weaponData->owner;
        int defaultWeaponNo = GetDefaultWeaponNo(owner);
        int n = int16_t(MenuCharaWeaponMax[owner]);
        int i = 0;
        int i2 = 2;
        for (;;)
        {
            if (n < i2)
            {
                *Pointer<uint16_t>(a0 + i * 4) = 65535;
                return;
            }
            loopTurned();
            if ((i2 >= 21 || weaponData->buildUpBits[0] & (1 << (i2 & 31))) && (i2 < 21 || weaponData->buildUpBits[1] & (1 << ((i2 - 20) & 31))))
            {
                *Pointer<uint16_t>(a0 + i * 4) = defaultWeaponNo + i2;
                WepDataListToHaveCopy(int16_t(*Pointer<uint16_t>(a0 + i * 4)), frame + 0x190);
                if (CompareBuildUpModelData2(frame + 0x190, a1))
                    *Pointer<uint16_t>(i * 4 + a0 + 2) = 1;
                else
                    *Pointer<uint16_t>(i * 4 + a0 + 2) = 0;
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
            *Pointer<uint16_t>(int(AddressOf(self, gap010[i * 2 + 8]).address)) = 65535;
            *Pointer<uint16_t>(int(AddressOf(self, gap010[i * 2 + 16]).address)) = 65535;
        }
    }

    // CMenuItemStep::LoopStep(int): a leaf (no calls).
    DC_FUNCTION(0x2356d0, "LoopStep__13CMenuItemStepFi", void, CMenuItemStep_LoopStep, (Pointer<CMenuItemStep> self, int a1))
    {
        if (!self->stepOn)
            return;
        if (a1 < 0)
            a1 = 60;
        self->frames++;
        if (self->frames < a1)
            return;
        self->pendingSteps++;
        self->frames = 0;
    }

    // AttachMentValuePlus(ATTACH_LIST *, ATTACH_LIST *, float): it calls GetWeaponData, fptosi.
    DC_FUNCTION(0x235a10, "AttachMentValuePlus__FP11ATTACH_LISTP11ATTACH_LISTf", void, AttachMentValuePlus, (Pointer<AttachList> a0, Pointer<AttachList> a1, Float a2))
    {
        Frame<0x80> frame;
        Pointer<AttachMentValuePlusFrame> attachMentValuePlusFrame(frame + 0x0);
        Pointer<WeaponData> weaponData(GetWeaponData(a0->weaponId));
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x295840);
        if (weaponData)
        {
            attachMentValuePlusFrame->caps[0] = weaponData->attackMax;
            attachMentValuePlusFrame->caps[3] = weaponData->magicMax;
        }
        for (int i = 0; turn(i < 4); i++)
        {
            int fptosi2 = int16_t(fptosi(Float(a1->values[i]) * a2));
            int n = a0->values[i] + fptosi2;
            if (n >= attachMentValuePlusFrame->caps[i])
                a0->values[i] = *Pointer<uint16_t>(i * 4 + attachMentValuePlusFrame.address + 112);
            else
                a0->values[i] = n;
        }
        for (int i = 0; turn(i < 5); i++)
        {
            int n = Pointer<AttachList>(i + a0.address)->elements[0] + fptosi(Float(a1->elements[i]) * a2);
            if (n >= 99)
                Pointer<AttachList>(i + a0.address)->elements[0] = 99;
            else
                Pointer<AttachList>(i + a0.address)->elements[0] = n;
        }
        for (int i = 0; turn(i < 10); i++)
        {
            int n = Pointer<AttachList>(i + a0.address)->vsValues[0] + fptosi(Float(a1->vsValues[i]) * a2);
            if (n >= 99)
                Pointer<AttachList>(i + a0.address)->vsValues[0] = 99;
            else
                Pointer<AttachList>(i + a0.address)->vsValues[0] = n;
        }
    }

    // WeaponLevelUpValueCalc(WEAPON_HAVE *, WEAPON_HAVE *, int, int): it calls memset, GetWeaponData,
    // AttachMentValuePlus, memcpy, rand.
    DC_FUNCTION(0x235c00, "WeaponLevelUpValueCalc__FP11WEAPON_HAVEP11WEAPON_HAVEii", void, WeaponLevelUpValueCalc, (Pointer<WeaponHave> a0, Pointer<WeaponHave> a1, int a2, int a3))
    {
        Frame<0xc0> frame;
        Pointer<WeaponLevelUpValueCalcFrame> weaponLevelUpValueCalcFrame(frame + 0x0);
        if (!a0)
            return;
        memset(frame + 0xa0, 0, 32);
        memset(a1.address, 0, 248);
        int i = 0;
        int n = 1 | a0->statusFlags;
        Pointer<WeaponData> weaponData(GetWeaponData(a0->weaponId));
        int n2 = 0;
        for (;;)
        {
            if (n2 >= a2)
            {
                a1->statusFlags |= n;
                a1->starTotal += i;
                return;
            }
            loopTurned();
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                if (Pointer<WeaponData>(i2 + weaponData.address)->slots[0] > 0 && a0->attach[i2].itemId >= 81)
                {
                    Float f2 = 1.0f;
                    if (a0->attachBytes[i2] == 3)
                        f2 = 2.0f;
                    AttachMentValuePlus(frame + 0xa0, AddressOf(a0, attach[i2]), f2);
                    if (a0->attach[i2].itemId == 90)
                    {
                        i++;
                        int statusFlags = a0->attach[i2].statusFlags;
                        if (statusFlags && statusFlags != 1)
                            n = n | statusFlags;
                    }
                }
            }
            memset(int(AddressOf(a1, attach[0]).address), 0, 192);
            memcpy(a1.address, a0.address, 248);
            a1->attack += weaponLevelUpValueCalcFrame->total.values[0] + 1;
            int attackMax = weaponData->attackMax;
            if (attackMax < a1->attack)
                a1->attack = attackMax;
            a1->endurance += weaponLevelUpValueCalcFrame->total.values[1] + 1;
            if (a1->endurance >= 99)
                a1->endurance = 99;
            a1->speed += weaponLevelUpValueCalcFrame->total.values[2] + 1;
            if (a1->speed >= 99)
                a1->speed = 99;
            a1->magic += weaponLevelUpValueCalcFrame->total.values[3] + 1;
            int magicMax = weaponData->magicMax;
            if (a1->magic >= magicMax)
                a1->magic = magicMax;
            for (int i2 = 0; turn(i2 < 5); i2++)
            {
                int n3 = Pointer<WeaponHave>(i2 + a1.address)->elementValues[0] + int8_t(*Pointer<uint8_t>(i2 + weaponLevelUpValueCalcFrame.address + 176));
                if (n3 >= 99)
                    Pointer<WeaponHave>(i2 + a1.address)->elementValues[0] = 99;
                else
                    Pointer<WeaponHave>(i2 + a1.address)->elementValues[0] = n3;
            }
            int i2;
            for (i2 = 0; turn(i2 < 10); i2++)
            {
                int n3 = Pointer<WeaponHave>(i2 + a1.address)->vsValues[0] + int8_t(*Pointer<uint8_t>(i2 + weaponLevelUpValueCalcFrame.address + 181));
                if (n3 >= 99)
                    Pointer<WeaponHave>(i2 + a1.address)->vsValues[0] = 99;
                else
                    Pointer<WeaponHave>(i2 + a1.address)->vsValues[0] = n3;
            }
            int rand2 = rand();
            a1->maxWhp = a0->maxWhp + 1 + rand2 % 3;
            if (a1->maxWhp >= 100)
                a1->maxWhp = 99;
            int n3 = 0;
            for (int i3 = 0; turn(i3 < 6); i3++)
            {
                int slots = Pointer<WeaponData>(i3 + weaponData.address)->slots[0];
                if (slots > 0 && slots != 2)
                {
                    if (n3)
                        Pointer<WeaponHave>(i3 + a1.address)->attachBytes[0] = 0;
                    else if (rand() % 50 == 5)
                    {
                        Pointer<WeaponHave>(i3 + a1.address)->attachBytes[0] = 3;
                        n3 = 1;
                    }
                    else
                        Pointer<WeaponHave>(i3 + a1.address)->attachBytes[0] = 0;
                }
            }
            n2 = i2 + 1;
        }
    }

    // CMenuIconAutoGet::IsMoveIcon(): a leaf (no calls).
    DC_FUNCTION(0x2380b0, "IsMoveIcon__16CMenuIconAutoGetFv", int, CMenuIconAutoGet_IsMoveIcon, (int self))
    {
        int n = 0;
        for (int i = 0; turn(i < 3); i++)
        {
            if (Pointer<MenuIconMove>(i * 16 + self)->item > 0)
                n = 1;
        }
        return n;
    }

    // CMenuIconAutoGet::IsSameItem(int): a leaf (no calls).
    DC_FUNCTION(0x2380f0, "IsSameItem__16CMenuIconAutoGetFi", int, CMenuIconAutoGet_IsSameItem, (int self, int a1))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            if (a1 == Pointer<MenuIconMove>(i2 * 16 + self)->item)
                i++;
        }
        return i;
    }

    // CMenuIconAutoGet::GetMoveIconGole(int, int): a leaf (no calls).
    DC_FUNCTION(0x238130, "GetMoveIconGole__16CMenuIconAutoGetFii", int, CMenuIconAutoGet_GetMoveIconGole, (int self, int a1, int a2))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            if (a1 == Pointer<MenuIconMove>(i2 * 16 + self)->target && a2 == Pointer<MenuIconMove>(i2 * 16 + self)->item)
                i++;
        }
        return i;
    }

    // CMenuIconAutoGet::GetSpace(): a leaf (no calls).
    DC_FUNCTION(0x238180, "GetSpace__16CMenuIconAutoGetFv", int, CMenuIconAutoGet_GetSpace, (int self))
    {
        for (int i = 0; turn(i < 3); i++)
        {
            if (Pointer<MenuIconMove>(i * 16 + self)->item < 81)
                return i;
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
    DC_FUNCTION(0x23c900, "CharaSelectNameDraw2__FiiPsPP8CTexturei", void, CharaSelectNameDraw2, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        uint32_t n = a3;
        if (!a2)
            return;
        int i;
        for (i = 9; turn(!*Pointer<uint16_t>(a2 + i * 2) && i > 0); i--)
        {
        }
        int n2 = 0;
        int n3 = i + 1;
        int i2 = n3 * 22;
        if (i2 >= 176)
            n2 = 1;
        int i3 = 0;
        for (int i4 = i; turn(i4 >= 0); i4--)
            i3 += GetFontLRTumeW(i4, int16_t(*Pointer<uint16_t>(i4 * 2 + a2 - 2)), int16_t(*Pointer<uint16_t>(i4 * 2 + a2)));
        if (n2)
            i2 -= i3;
        int i4 = a0 + 68 + (i2 >> 1) - ((i2 / (i + 1)) >> 1);
        while (turn(i >= 0))
        {
            int nameTextureInfo = GetNameTextureInfo(n, int16_t(*Pointer<uint16_t>(a2 + i * 2)), frame + 0xe8, frame + 0xec);
            int n4 = *Pointer<uint32_t>(frame + 0xec);
            intRect->x = *Pointer<uint32_t>(frame + 0xe8);
            intRect->y = n4;
            intRect->w = 22;
            intRect->h = 23;
            intRect2->x = i4 + 2;
            intRect2->y = a1 + 2;
            intRect2->w = 22;
            intRect2->h = 21;
            DrawMenu2DSprite2(nameTextureInfo, intRect2, intRect, 10, 10, 10, a4);
            intRect3->x = i4;
            intRect3->y = a1;
            intRect3->w = 22;
            intRect3->h = 21;
            DrawMenu2DSprite(nameTextureInfo, intRect3, intRect, a4);
            int fontLRTumeW = 0;
            if (i >= 0 && n2 == 1)
                fontLRTumeW = GetFontLRTumeW(i, int16_t(*Pointer<uint16_t>(a2 + i * 2 - 2)), int16_t(*Pointer<uint16_t>(a2 + i * 2)));
            i4 -= 20 - fontLRTumeW;
            i--;
        }
    }

    // DrawSaveBoardCharaName2(int, int, short *, CTexture **, spRGBA, spRGBA): it calls GetFontLRTumeW,
    // GetNameTextureInfo, DrawMenu2DSprite.
    DC_FUNCTION(0x23cb50, "DrawSaveBoardCharaName2__FiiPsPP8CTexture6spRGBA6spRGBA", void, DrawSaveBoardCharaName2, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xf0> frame;
        Pointer<DrawSaveBoardCharaName2Frame> drawSaveBoardCharaName2Frame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        *Pointer<uint32_t>(frame + 0xa8) = a4;
        *Pointer<uint32_t>(frame + 0xac) = a5;
        *Pointer<uint32_t>(frame + 0xe0) = *Pointer<uint32_t>(0x2a2208 /* "\n\n\n" */);
        drawSaveBoardCharaName2Frame->shadow.alpha = drawSaveBoardCharaName2Frame->colour.alpha;
        *Pointer<uint32_t>(frame + 0xe4) = *Pointer<uint32_t>(0x2a220c /* "\n\n\n" */);
        drawSaveBoardCharaName2Frame->shadow2.alpha = drawSaveBoardCharaName2Frame->colour2.alpha;
        int i;
        for (i = 9; turn(!*Pointer<uint16_t>(a2 + i * 2) && i > 0); i--)
        {
        }
        int n = 0;
        int n2 = i + 1;
        int i2 = n2 * 22;
        if (i2 >= 176)
            n = 1;
        int i3 = 0;
        for (int i4 = i; turn(i4 >= 0); i4--)
            i3 += GetFontLRTumeW(i4, int16_t(*Pointer<uint16_t>(i4 * 2 + a2 - 2)), int16_t(*Pointer<uint16_t>(i4 * 2 + a2)));
        if (n == 1)
            i2 -= i3;
        int i4 = a0 + 54 + (i2 >> 1) - ((i2 / (i + 1)) >> 1);
        while (turn(i >= 0))
        {
            int nameTextureInfo = GetNameTextureInfo(a3, int16_t(*Pointer<uint16_t>(a2 + i * 2)), frame + 0xe8, frame + 0xec);
            int texY = drawSaveBoardCharaName2Frame->texY;
            intRect->x = drawSaveBoardCharaName2Frame->texX;
            intRect->y = texY;
            intRect->w = 22;
            intRect->h = 23;
            intRect2->x = i4 + 2;
            intRect2->y = a1 + 2;
            intRect2->w = 22;
            intRect2->h = 21;
            DrawMenu2DSprite3(nameTextureInfo, intRect2, intRect, frame + 0xe0, frame + 0xe0, frame + 0xe4, frame + 0xe4);
            intRect3->x = i4;
            intRect3->y = a1;
            intRect3->w = 22;
            intRect3->h = 21;
            DrawMenu2DSprite3(nameTextureInfo, intRect3, intRect, frame + 0xa8, frame + 0xa8, frame + 0xac, frame + 0xac);
            int fontLRTumeW = 0;
            if (i >= 0 && n == 1)
                fontLRTumeW = GetFontLRTumeW(i, int16_t(*Pointer<uint16_t>(a2 + i * 2 - 2)), int16_t(*Pointer<uint16_t>(a2 + i * 2)));
            i4 -= 20 - fontLRTumeW;
            i--;
        }
    }
}
